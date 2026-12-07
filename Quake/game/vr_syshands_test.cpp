// vr_syshands_test.cpp -- vr_systems_test 71 (syshands, the systems audit's 1.2 hands items: archive notes in
// docs/vr-port/archive/ROUND26.md, "syshands"). Synchronous, any map with a player: every weapon id's (and every AD melee
// kind's) answers to "how many hands" (the grunts' one-handed / big / dual gun / pairable, flat play's melee-ness, a
// stuck blade's two-hand join, the headset's Two-Handed: Not Allowed) as one table, compared with the table the lists
// gave before weapons.txt's `hands` and `melee` keys replaced them; then the key read live (the shotgun made Two
// Required: no grunt pairs it).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_syshands_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#include <cstring>

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;

constexpr int widCount = 32;     // VR_WROW_OK: 0..31
constexpr int widSword = 13;     // WID_SWORD (the AD melee kinds by its flags)
constexpr int adKindMost = 13;   // (the AD melee kinds: VR_ADMELEE_* 1..11, the dagger 12, the spear 13)

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

// The table the lists gave before the keys (2026-12-04, e1m1, id1): one letter a weapon id 0..31, then one an AD melee
// kind 1..13 (traits()). Without AD's models mounted an AD kind is drawn as the knight's sword (VR_ADMelee_Model) and
// reads that slot's keys: such a kind is compared only when it has its own model (no grunt carries one outside AD).
constexpr const char* tableBefore = R"(p\Ib\\\\\\R\Rib\\iB\R\\\\\RR\\P\iiiibbbiiiiI`)";

// One weapon's answers as a letter ('0' + bits): bit 0 one-handed, 1 big, 2 dual gun, 3 pairable (the grunts'), 4 melee
// (flat play's stance; the grunts' pairing), 5 a stuck blade joins two-handed, 6 one hand only (the headset's Two-Handed:
// Not Allowed).
char traits (Ent probe, float wid, float flags)
{
	const Str model = qc::WeaponIdToModel (wid, flags);
	probe.set (&qfields::weapon, wid);
	probe.set (&qfields::weaponflags, flags);
	probe.set (&qfields::model, model);
	int t = 0;
	t |= qc::VR_AG_OneHanded (wid, flags) != 0.0f ? 1 : 0;
	t |= qc::VR_AG_Big (wid, flags) != 0.0f ? 2 : 0;
	t |= qc::VR_AG_DualGun (wid, flags) != 0.0f ? 4 : 0;
	t |= qc::VR_AG_Pairable (wid, flags) != 0.0f ? 8 : 0;
	t |= qc::VR_AG_Swung (wid, flags) != 0.0f ? 16 : 0;
	t |= qc::VR_Embed_CanTwoHand (probe, probe) != 0.0f ? 32 : 0;
	t |= qc::VR_AG_Hands (wid, flags) == 1.0f ? 64 : 0;
	return static_cast<char> ('0' + t);
}
} // namespace

namespace qc
{
void VR_SysHandsTest_Start ()
{
	qc::VR_Test_BeginFlags (Str::engine ("syshands_test"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent probe = bi::spawn ();
	char table[widCount + adKindMost + 1] = {};
	int n = 0;
	for (int wid = 0; wid < widCount; wid++)
	{
		table[n++] = traits (probe, static_cast<float> (wid), 0.0f);
	}
	for (int k = 1; k <= adKindMost; k++)
	{
		const float flags = qc::VR_ADMelee_Flags (static_cast<float> (k));
		table[n++] = qc::VR_ADMelee_Model (static_cast<float> (k)).empty () ? '-' : traits (probe, widSword, flags);
	}
	table[n] = 0;
	Con_Printf ("syshands_test: table %s\n", table);
	int wrong = 0;
	for (int i = 0; i < n; i++)
	{
		const bool stand = i >= widCount && i < widCount + 11 &&
		                   !strcmp (qc::VR_ADMelee_Model (static_cast<float> (i - widCount + 1)).c_str (),
		                            "progs/v_ksword.mdl");
		if (table[i] == tableBefore[i] || stand)
		{
			continue;
		}
		wrong++;
		Con_Printf ("syshands_test: %s %d: %c, before %c\n",
		            i < widCount ? "wid" : "AD melee kind",
		            i < widCount ? i : i - widCount + 1,
		            table[i],
		            tableBefore[i]);
	}
	check (n == static_cast<int> (strlen (tableBefore)) && wrong == 0,
	       "table: every weapon's hands answers from weapons.txt equal the old lists'");

	// The key read live (vr_wofs_hands_02: the shotgun's slot, 1): Two Required, no grunt pairs it; back to Pairable.
	const float shotgun = 4.0f; // WID_SHOTGUN
	bi::cvar_set (Str::engine ("vr_wofs_hands_02"), Str::engine ("2"));
	const bool twoPairs = qc::VR_AG_Pairable (shotgun, 0.0f) != 0.0f ||
	                      qc::VR_AG_Pairs (shotgun, 0.0f, shotgun, 0.0f) != 0.0f;
	const bool twoBig = qc::VR_AG_Big (shotgun, 0.0f) != 0.0f;
	bi::cvar_set (Str::engine ("vr_wofs_hands_02"), Str::engine ("3"));
	const bool backPairs = qc::VR_AG_Pairs (shotgun, 0.0f, shotgun, 0.0f) != 0.0f;
	check (!twoPairs && twoBig && backPairs, "live: the shotgun set Two Required is never paired; Pairable again pairs");
	// Melee pairs with melee only (the axe with the crowbar, never with a shotgun).
	check (qc::VR_AG_Pairs (2.0f, 0.0f, 17.0f, 0.0f) != 0.0f && qc::VR_AG_Pairs (2.0f, 0.0f, shotgun, 0.0f) == 0.0f,
	       "pairs: blades with blades, never a blade with a gun");
	bi::remove (probe);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
