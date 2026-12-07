// vr_sysbayonet_test.cpp -- vr_systems_test 79 (sysbayonet, the systems audit's bayonet items: archive notes in
// docs/vr-port/archive/ROUND26.md, "sysbayonet"). Synchronous, e1m1's start (the shotgun in the main hand, the off hand empty):
//   bot2h     a bot's two-hand bit (VR_Bot_TwoHanded) read from weapons.txt's `hands` key equals the old list's answer for
//             every weapon id and AD melee kind (pole weapons, the axe, Mjolnir, the chainsaw, the Super Axe, AD's heavy kinds)
//   heatable  VR_HotBlade_Heatable from weapons.txt's `heatable` key equals the old list (the axe, the sword, the crowbar,
//             the Super Axe, the chainsaw); every AD melee kind with its own model is heatable; the loose bayonet's prop is
//   record    a loose bayonet has its own record; fitted on the shotgun the record is kept on the gun's (.wi_attach_inst),
//             heated there it strikes hot (the bayonet gun); taken off, the bayonet in the other hand has the same record,
//             still hot (its blood's id and heat kept), and a hot carried bayonet strikes hot (B Embed 9, 12)
//   ammo      Dwell's Crystal Lance as a lance and Rotary Shotgun as a gauntlet: weapons.txt ammo is their weapon's
// Ends on its verdict line ("sysbayonet: N passed, M failed"). Written on game_ent.h. A test file: built only with the
// tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_sysbayonet_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"

#include <cstring>

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float handOff = 0.0f, handMain = 1.0f; // QC cVR_OffHand, cVR_MainHand
constexpr int widCount = 32; // WIDs 0..31
constexpr float widSword = 13.0f; // WID_SWORD (the AD melee kinds by its flags)
constexpr int adKindMost = 13; // VR_ADMELEE_* 1..11, the dagger 12, the spear 13
constexpr float attBayonet = 1.0f; // VR_ATT_BAYONET
constexpr float hotFor = 5.0f; // s a record is made hot for (wi_hot_end)

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

// The old rule (sysweap's list, before weapons.txt hands): pole weapons, the axe, Mjolnir, the chainsaw, the Super Axe,
// AD's heavy kinds; not Two-Handed: Not Allowed.
bool oldBot2h (float wid, float flags)
{
	bool two = qc::VR_PoleWeapon (wid, flags) != 0.0f;
	two = two || wid == 2.0f || wid == 3.0f || wid == 14.0f || wid == 18.0f;
	two = two || (wid == widSword && qc::VR_ADMelee_Heavy (qc::VR_ADMelee_Kind (flags)) != 0.0f);
	return two && bi::weaponvalue (qc::WeaponIdToModel (wid, flags), Str::engine ("2h_mode")) != 2.0f;
}

void bot2h ()
{
	QCPP_VM ();
	const Ent probe = bi::spawn ();
	int bad = 0, seen = 0;
	auto one = [&] (float wid, float flags)
	{
		probe.set (&qfields::weapon, wid);
		probe.set (&qfields::weaponflags, flags);
		const bool now = qc::VR_Bot_TwoHanded (probe) != 0.0f, was = oldBot2h (wid, flags);
		seen++;
		if (now != was)
		{
			bad++;
			Con_Printf ("sysbayonet: bot2h: wid %g flags %g: %d, the old list %d\n", wid, flags, now, was);
		}
	};
	for (int wid = 1; wid < widCount; wid++)
		one (static_cast<float> (wid), 0.0f);
	for (int k = 1; k <= adKindMost; k++)
	{
		const float flags = qc::VR_ADMelee_Flags (static_cast<float> (k));
		if (!qc::VR_ADMelee_Model (static_cast<float> (k)).empty () &&
		    strcmp (qc::WeaponIdToModel (widSword, flags).c_str (), "progs/v_ksword.mdl") != 0)
			one (widSword, flags); // (an AD kind drawn as the knight's sword, AD not mounted, has no kind of its own)
	}
	bi::remove (probe);
	Con_Printf ("sysbayonet: bot2h: %d weapons, %d differ\n", seen, bad);
	check (seen > 0 && bad == 0, "bot2h: a bot's two hands from weapons.txt hands equal the old list for every weapon");
}

void heatable ()
{
	QCPP_VM ();
	int bad = 0;
	for (int wid = 0; wid < widCount; wid++)
	{
		const bool was = wid == 2 || wid == 13 || wid == 17 || wid == 18 || wid == 14;
		const bool now = qc::VR_HotBlade_Heatable (static_cast<float> (wid)) != 0.0f;
		if (now != was)
		{
			bad++;
			Con_Printf ("sysbayonet: heatable: wid %d: %d, the old list %d\n", wid, now, was);
		}
	}
	for (int k = 1; k <= adKindMost; k++)
	{
		const Str model = qc::WeaponIdToModel (widSword, qc::VR_ADMelee_Flags (static_cast<float> (k)));
		if (!model.empty () && bi::weaponvalue (model, Str::engine ("heatable")) == 0.0f)
		{
			bad++;
			Con_Printf ("sysbayonet: heatable: AD melee kind %d (%s) not heatable\n", k, model.c_str ());
		}
	}
	check (bad == 0, "heatable: weapons.txt heatable equals the old list; every AD blade heatable");
}

void record (const Ent p)
{
	QCPP_VM ();
	// (the hands as the test needs them: a shotgun of its own record in the main hand, the off hand empty; put back after)
	const float w0 = p->weapon, f0 = p->weaponflags, w1 = p->weapon2, f1 = p->weaponflags2;
	const Ent i0 = qc::VRGetEntWeaponInst (p, handMain), i1 = qc::VRGetEntWeaponInst (p, handOff);
	const Ent gun = qc::WeaponInst_New (0.0f);
	qc::VRSetEntWeapon (p, handMain, 4.0f); // WID_SHOTGUN
	qc::VRSetEntWeaponFlags (p, handMain, 0.0f);
	qc::VRSetEntWeaponInst (p, handMain, gun);
	qc::VRSetHandEmpty (p, handOff);
	const auto restore = [&] ()
	{
		qc::VRSetEntWeapon (p, handMain, w0);
		qc::VRSetEntWeaponFlags (p, handMain, f0);
		qc::VRSetEntWeaponInst (p, handMain, i0);
		qc::VRSetEntWeapon (p, handOff, w1);
		qc::VRSetEntWeaponFlags (p, handOff, f1);
		qc::VRSetEntWeaponInst (p, handOff, i1);
		bi::remove (gun);
	};
	if (qc::VR_Carry_Held (p, handOff) != G->world || p->weapon2 != 0.0f)
	{
		check (false, "record: the off hand empty");
		restore ();
		return;
	}
	const Ent b = bi::spawn ();
	{
		const game::SelfScope selfScope {b};
		qc::vr_bayonet (b);
	}
	const Ent rec = b->weaponinst;
	const bool own = rec != G->world && rec->wi_uid > 0.0f;
	check (own, "record: a loose bayonet has its own record (an id for its blood, its heat)");
	const float uid = own ? rec->wi_uid : 0.0f;
	qc::VR_Attach_Put (p, handMain, b);
	const bool kept = gun->wi_attach == attBayonet && gun->wi_attach_inst == rec;
	Con_Printf ("sysbayonet: record: fitted: kind %g, the gun's attachment record #%g (the bayonet's #%g)\n",
	            gun->wi_attach,
	            gun->wi_attach_inst != G->world ? gun->wi_attach_inst->wi_uid : 0.0f,
	            uid);
	check (kept, "record: fitted, the bayonet's record is kept on the gun's");
	// heated on the gun: the bayonet gun strikes hot, by the bayonet's record
	const float hot0 = bi::cvar (Str::engine ("vr_hotblade"));
	bi::cvar_set (Str::engine ("vr_hotblade"), Str::engine ("1"));
	if (own)
		rec.set (&qfields::wi_hot_end, G->time + hotFor);
	check (own && qc::VR_HotBlade_HotIn (p, handMain) == rec,
	       "heat: the bayonet on the gun hot: the gun strikes hot (its record)");
	qc::VR_Attach_TakeOff (p, handOff, 1.0f);
	const Ent loose = qc::VR_Carry_Held (p, handOff);
	const bool back = loose != G->world && loose->weaponinst == rec && own && rec->wi_uid == uid;
	Con_Printf ("sysbayonet: record: taken off: carried %d, its record #%g, the gun's attachment %g\n",
	            loose != G->world,
	            loose != G->world && loose->weaponinst != G->world ? loose->weaponinst->wi_uid : 0.0f,
	            gun->wi_attach);
	check (back && gun->wi_attach == 0.0f && gun->wi_attach_inst == G->world,
	       "record: taken off, the bayonet in the hand has its own record back (blood's id, heat), none left on the gun");
	check (back && qc::VR_HotBlade_HotIn (p, handOff) == rec && qc::VR_HotBlade_ThingHot (loose) != 0.0f,
	       "heat: still hot off the gun: the carried bayonet strikes hot, thrown it is hot");
	check (qc::VR_HotBlade_HotIn (p, handMain) == G->world, "heat: the bare shotgun is not hot");
	if (own)
		qc::VR_HotBlade_Cool (rec);
	bi::cvar_set (Str::engine ("vr_hotblade"), Str::engine (va ("%g", hot0)));
	if (loose != G->world)
	{
		qc::VR_Carry_Forget (loose);
		bi::remove (loose);
	}
	if (own)
		bi::remove (rec);
	restore ();
}

void ammo ()
{
	QCPP_VM ();
	const float lance = bi::weaponvalue (Str::engine ("progs/dw_lance.mdl#vr"), Str::engine ("ammo"));
	const float rotary = bi::weaponvalue (Str::engine ("progs/dw_rotary.mdl#vr"), Str::engine ("ammo"));
	const float cells = qc::WeaponIdToAmmoId (11.0f, 0.0f),
	            shells = qc::WeaponIdToAmmoId (5.0f, 0.0f); // the lightning gun's, the SSG's
	Con_Printf ("sysbayonet: ammo: the lance %g (the lightning gun's %g), the rotary %g (the super shotgun's %g)\n",
	            lance,
	            cells,
	            rotary,
	            shells);
	check (lance == cells && rotary == shells && cells > 0.0f && shells > 0.0f,
	       "ammo: Dwell's lance and rotary variants show their weapons' ammo");
}
} // namespace

namespace qc
{
void VR_SysBayonetTest_Start ()
{
	qc::VR_Test_BeginFlags (Str::engine ("sysbayonet"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (!p)
	{
		check (false, "a player in the game");
		qc::VR_Test_Verdict ();
		return;
	}
	bot2h ();
	heatable ();
	record (p);
	ammo ();
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
