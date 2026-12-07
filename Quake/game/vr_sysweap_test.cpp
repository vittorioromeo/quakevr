// vr_sysweap_test.cpp -- vr_systems_test 58 (sysweap, archive/ROUND26.md "sysweap"): the systems audit part B weapon fixes game code
// can check in one server frame, every field it touches put back. Any map's start (e1m1: the hands empty).
//   steady    a hand steadying its own weapon (weaponanygrip, its client's twohand::helpKind) is not free for a fresh
//             grab (VR_Hand_Free), unless the caller allows a busy hand; let go it is free again (B Dual 3)
//   bot2h     a bot's two-hand bit (VR_Bot_TwoHanded): the axe with the off hand free yes; a shotgun no; the axe with a gun
//             in the off hand no (B Dual 7)
//   pouchmag  the pouch's magazines hold the weapon's clip (VR_Reload_PouchMagCount), as the client draws them
//             (pouchitems::roundsPerMag) (B Reloading 5)
//   ammo      every weapon id's weapons.txt `ammo` (the ammo screen of a gun not in a hand) is the server's ammo id
//             (WeaponIdToAmmoId) (B Dual 14)
//   hold      a PvP disarm's share (VR_PD_HoldFactor): a light gun one-handed 1, steadied two-handed half, a heavy one
//             (its heft) less (B Dual 6)
//   flatswitch  flat play's weapon switch with a part-empty nailgun: in Immersive reloading it comes back with its clip,
//             the reserve untouched; in the hip holsters' mode it comes back full (B top 4)
// Ends on its verdict line ("sysweap: N passed, M failed"). Written on game_ent.h. A test file: built only with the tests
// (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_reload.h"
#include "gview/vr_sysweap_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cvar.h"
#include "decls/vr_util.h"
#include "../vr/vr_heldpose.hpp"
#include "../vr/vr_pouchitems.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float handOff = 0.0f; // QC cVR_OffHand
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float allowNone = 0.0f, allowBusy = 1.0f; // VR_HANDFREE_*
constexpr int bits2hAiming = 1 << 5; // QVR_VRBITS0_2H_AIMING
constexpr float widAxe = 2.0f, widShotgun = 4.0f, widRocket = 10.0f; // WID_AXE, WID_SHOTGUN, WID_ROCKET_LAUNCHER
constexpr float widCount = 32.0f; // WIDs 0..31 (VR_WROW_OK)
constexpr float secondaryAmmo = 1.0f; // QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr float allFlags[] = {0.0f, secondaryAmmo};

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

// The player's weapon fields, put back after a check that sets them.
struct Arms
{
	float weapon, weapon2, flags, flags2, bits;
	explicit Arms (const Ent p) :
	    weapon (p->weapon),
	    weapon2 (p->weapon2),
	    flags (p->weaponflags),
	    flags2 (p->weaponflags2),
	    bits (p->vrbits0)
	{
	}
	void restore (const Ent p) const
	{
		p.set (&qfields::weapon, weapon);
		p.set (&qfields::weapon2, weapon2);
		p.set (&qfields::weaponflags, flags);
		p.set (&qfields::weaponflags2, flags2);
		p.set (&qfields::vrbits0, bits);
	}
};

void steady (const Ent p)
{
	QCPP_VM ();
	auto* hand = const_cast<qvr::heldpose::Hand*> (qvr::heldpose::slotHand (p.ed (), 0));
	if (!hand || p->weapon2 != 0.0f)
	{
		check (false, va ("steady: the off hand's pose known and empty (pose %d, off %g)", hand != nullptr, p->weapon2));
		return;
	}
	const int kind0 = hand->helpKind;
	hand->helpKind = 0;
	const bool freeLoose = qc::VR_Hand_Free (p, handOff, allowNone) != 0.0f;
	hand->helpKind = 2; // (on the weapon the other hand holds: twohand::helpKind)
	const bool freeSteady = qc::VR_Hand_Free (p, handOff, allowNone) != 0.0f;
	const bool freeBusy = qc::VR_Hand_Free (p, handOff, allowBusy) != 0.0f;
	hand->helpKind = kind0;
	Con_Printf ("sysweap: steady: the off hand free %d; steadying %d, a busy hand allowed %d\n", freeLoose, freeSteady, freeBusy);
	check (freeLoose, "steady: the empty off hand is free (control)");
	check (!freeSteady, "steady: the off hand steadying its weapon is not free for a fresh grab");
	check (freeBusy, "steady: ... unless the caller allows a busy hand");
}

void bot2h (const Ent p)
{
	QCPP_VM ();
	const Arms arms (p);
	const float punch = p->vr_botpunch;
	p.set (&qfields::vr_botpunch, 0.0f);
	p.set (&qfields::weapon, widAxe);
	p.set (&qfields::weaponflags, 0.0f);
	p.set (&qfields::weapon2, 0.0f);
	const bool axe = qc::VR_Bot_TwoHanded (p) != 0.0f;
	p.set (&qfields::weapon, widShotgun);
	const bool shotgun = qc::VR_Bot_TwoHanded (p) != 0.0f;
	p.set (&qfields::weapon, widAxe);
	p.set (&qfields::weapon2, widShotgun);
	const bool axeAndGun = qc::VR_Bot_TwoHanded (p) != 0.0f;
	arms.restore (p);
	p.set (&qfields::vr_botpunch, punch);
	Con_Printf ("sysweap: bot2h: the axe %d, a shotgun %d, the axe with a gun in the off hand %d\n", axe, shotgun, axeAndGun);
	check (axe && !shotgun && !axeAndGun,
	       "bot2h: a bot holds the axe two-handed with its off hand free, not a shotgun, not with a gun in the other hand");
}

void pouchMag ()
{
	QCPP_VM ();
	struct Gun
	{
		float wid;
		int kind; // vr_pouch_kind (vr_pouchitems.cpp)
	};
	constexpr Gun guns[] = {{6.0f, 2}, {7.0f, 3}, {11.0f, 4}, {29.0f, 2 + 16}}; // nailgun, super nailgun, lightning, nail pistol
	bool ok = true;
	for (const Gun& g : guns)
	{
		const float clip = qc::WeaponIdToBaseClipSize (g.wid);
		const float one = qc::VR_Reload_PouchMagCount (g.wid, clip);
		const float two = qc::VR_Reload_PouchMagCount (g.wid, clip + 1.0f);
		const int drawn = qvr::pouchitems::roundsPerMag (g.kind);
		Con_Printf ("sysweap: pouchmag: wid %g clip %g: %g magazine(s) for a clip, %g for one more; drawn %d a magazine\n",
		            g.wid,
		            clip,
		            one,
		            two,
		            drawn);
		ok = ok && one == 1.0f && (two == 2.0f || qbi::cvar_hget (G->cvarh_vr_ammo_pouch_mags_max) < 2.0f) &&
		     (float)drawn == clip;
	}
	check (ok, "pouchmag: a pouch magazine holds the weapon's clip, as the client draws it");
}

void ammo ()
{
	QCPP_VM ();
	int bad = 0, seen = 0;
	for (float wid = 1.0f; wid < widCount; wid++)
	{
		for (const float flags : allFlags)
		{
			const Str model = qc::WeaponIdToModel (wid, flags);
			const char* name = model.c_str ();
			if (!name || !name[0])
				continue; // (no model: no weapons.txt row)
			seen++;
			const float key = bi::weaponvalue (model, Str::engine ("ammo"));
			const float aid = qc::WeaponIdToAmmoId (wid, flags);
			if (key != aid)
			{
				bad++;
				Con_Printf ("sysweap: ammo: wid %g flags %g (%s): weapons.txt ammo %g, the server's %g\n",
				            wid,
				            flags,
				            name,
				            key,
				            aid);
			}
		}
	}
	Con_Printf ("sysweap: ammo: %d weapon rows, %d differ\n", seen, bad);
	check (seen > 0 && bad == 0, "ammo: every weapon's weapons.txt ammo is the server's ammo id (the idle ammo screen's)");
}

void hold (const Ent p)
{
	QCPP_VM ();
	const Arms arms (p);
	p.set (&qfields::weapon, widShotgun);
	p.set (&qfields::weaponflags, 0.0f);
	p.set (&qfields::weapon2, 0.0f);
	p.set (&qfields::vrbits0, (float)((int)arms.bits & ~bits2hAiming));
	const float one = qc::VR_PD_HoldFactor (p, handMain);
	p.set (&qfields::vrbits0, (float)((int)arms.bits | bits2hAiming));
	const float two = qc::VR_PD_HoldFactor (p, handMain);
	p.set (&qfields::vrbits0, (float)((int)arms.bits & ~bits2hAiming));
	p.set (&qfields::weapon, widRocket);
	const float heavy = qc::VR_PD_HoldFactor (p, handMain);
	arms.restore (p);
	Con_Printf ("sysweap: hold: a shotgun one-handed %.2f, two-handed %.2f; the rocket launcher one-handed %.2f\n",
	            one,
	            two,
	            heavy);
	check (one == 1.0f, "hold: a light gun held one-handed: the disarm's share as before");
	check (two == 0.5f, "hold: steadied with the other hand: half");
	check (heavy < 1.0f && heavy >= 0.5f, "hold: a heavy gun (its heft) holds firmer");
}

// The main hand's nailgun (clip `clip`, the reserve `nails`) put away and taken out again in flat play (the weapon switch:
// VR_FlatReload_CycleOut, _CycleIn) with vr_reload_mode `mode`: its clip and the reserve after.
void cycled (const Ent p, float mode, float clip, float nails, float& clipAfter, float& nailsAfter)
{
	QCPP_VM ();
	const game::SelfScope as {p};
	Cvar_SetValue ("vr_reload_mode", mode);
	qc::VRSetEntWeaponClip (p, handMain, clip);
	p.set (&qfields::ammo_nails, nails);
	qc::VR_FlatReload_CycleOut (p, handMain, p->weapon, p->weaponflags);
	qc::VR_FlatReload_CycleIn (p, handMain);
	clipAfter = qc::VRGetEntWeaponClip (p, handMain);
	nailsAfter = p->ammo_nails;
}

void flatSwitch (const Ent p)
{
	QCPP_VM ();
	constexpr float nailgunWid = 6.0f, modeHip = 2.0f, modeImmersive = 3.0f; // WID_NAILGUN, QVR_RELOADMODE_*
	constexpr float clip0 = 5.0f, nails0 = 100.0f;
	const Arms arms (p);
	const float flat0 = p->vr_flatscreen, nailsHad = p->ammo_nails;
	const float reload0 = Cvar_VariableValue ("vr_reload_mode"), holster0 = Cvar_VariableValue ("vr_holster_mode");
	const float flatReload0 = Cvar_VariableValue ("vr_flat_reload");
	Cvar_SetValue ("vr_holster_mode", 0.0f); // (the immersive weapon mode: reloading on)
	Cvar_SetValue ("vr_flat_reload", 1.0f);
	p.set (&qfields::vr_flatscreen, 1.0f);
	if (p->weapon != nailgunWid)
	{
		const game::SelfScope as {p};
		qc::VR_WeaponUtil_EntAddWeapon (p, nailgunWid);
		qc::VRGiveEntWeapon (p, handMain, nailgunWid, 0.0f, clip0);
	}
	float immClip = 0.0f, immNails = 0.0f, hipClip = 0.0f, hipNails = 0.0f;
	cycled (p, modeImmersive, clip0, nails0, immClip, immNails);
	const float size = qc::VR_ClipSizeIn (p, handMain);
	cycled (p, modeHip, clip0, nails0, hipClip, hipNails);
	Cvar_SetValue ("vr_reload_mode", reload0);
	Cvar_SetValue ("vr_holster_mode", holster0);
	Cvar_SetValue ("vr_flat_reload", flatReload0);
	p.set (&qfields::vr_flatscreen, flat0);
	p.set (&qfields::ammo_nails, nailsHad);
	arms.restore (p);
	Con_Printf ("sysweap: flatswitch: immersive: clip %g reserve %g; hip holsters: clip %g reserve %g (from %g, %g; size %g)\n",
	            immClip,
	            immNails,
	            hipClip,
	            hipNails,
	            clip0,
	            nails0,
	            size);
	check (immClip == clip0 && immNails == nails0,
	       "flatswitch: Immersive: a gun switched away and back keeps its clip, no free reload");
	check (hipClip == size && hipNails == nails0 + clip0 - size,
	       "flatswitch: the hip holsters' mode: switched away and back it reloads (that mode's rule, control)");
}
} // namespace

namespace qc
{
void VR_SysWeapTest_Start ()
{
	qc::VR_Test_BeginFlags (Str::engine ("sysweap"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (!p)
	{
		check (false, "a player in the game");
		qc::VR_Test_Verdict ();
		return;
	}
	steady (p);
	bot2h (p);
	pouchMag ();
	ammo ();
	hold (p);
	flatSwitch (p);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
