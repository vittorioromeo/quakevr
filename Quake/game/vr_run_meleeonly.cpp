// vr_run_meleeonly.cpp -- the game code of QuakeC's vr_run_meleeonly.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_reload.h"
#include "gview/vr_run_meleeonly.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RunMeleeOnly_IsGun = 2958;
constexpr int VR_RunMeleeOnly_Refuses = 2959;
constexpr int VR_RunMeleeOnly_RefusesEnt = 2960;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_meleeonly.qc:24
float VR_RunMeleeOnly_IsGun (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunMeleeOnly_IsGun);
	float t0;
	// if(wid == WID_MJOLNIR || wid == WID_CHAINSAW) return FALSE;
	if ((wid == 3.0f) || (wid == 14.0f))
	{
		return 0.0f;
	}
	// return (WeaponIdToAmmoId(wid, 0) != AID_NONE) || VR_IsEnemyGun(wid) || wid == WID_FLAREGUN;
	F (OFS_RETURN) = qc::WeaponIdToAmmoId (wid, 0.0f);
	t0 = F (OFS_RETURN) != G->cVR_OffHand;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_IsEnemyGun (wid);
	}
	return (t0 || F (OFS_RETURN)) || (wid == 30.0f);
}

// vr_run_meleeonly.qc:31
float VR_RunMeleeOnly_Refuses (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunMeleeOnly_Refuses);
	float t0;
	// return cvar_hget(cvarh_vr_run_meleeonly) && VR_RunMeleeOnly_IsGun(wid);
	t0 = qbi::cvar_hget (G->cvarh_vr_run_meleeonly);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_RunMeleeOnly_IsGun (wid);
	}
	return t0 && F (OFS_RETURN);
}

// vr_run_meleeonly.qc:37
float VR_RunMeleeOnly_RefusesEnt (game::Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunMeleeOnly_RefusesEnt);
	float t0, t1;
	// if(!cvar_hget(cvarh_vr_run_meleeonly) || e == world)
	t0 = !qbi::cvar_hget (G->cvarh_vr_run_meleeonly);
	t1 = e == G->world;
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.classname == "thrown_weapon" || e.classname == "vr_ag_weapon" || e.handtouch == weapon_touch ||
	t0 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->classname, qstr::vr_ag_weapon);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->handtouch == G->weapon_touch;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.th_die == weapon_touch)
		t1 = E (e)->th_die == G->weapon_touch;
	}
	if (t0 || t1)
	{
		// return VR_RunMeleeOnly_Refuses(e.weapon);
		return qc::VR_RunMeleeOnly_Refuses (E (e)->weapon);
	}
	// if(e.handtouch == BackpackTouch || e.carry_use == BackpackTouch || e.ad_touch2 == ad_BackpackTouch)
	t0 = E (e)->handtouch == G->BackpackTouch;
	if (!QI (t0))
	{
		t1 = E (e)->carry_use == G->BackpackTouch;
	}
	if ((t0 || t1) || E (e)->ad_touch2 == G->ad_BackpackTouch)
	{
		// return Backpack_HasAmmo(e);
		return qc::Backpack_HasAmmo (e);
	}
	// return VR_Reload_IsAmmoBox(e) || e.handtouch == ammo_touch || e.th_die == ammo_touch || e.ad_touch2 == ad_ammo_touch;
	t0 = qc::VR_Reload_IsAmmoBox (e);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (e)->handtouch == G->ammo_touch;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->th_die == G->ammo_touch;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->ad_touch2 == G->ad_ammo_touch;
	}
	return t0 || t1;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunMeleeOnly_IsGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunMeleeOnly_IsGun (F (OFS_PARM0));
}
void VR_RunMeleeOnly_Refuses ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunMeleeOnly_Refuses (F (OFS_PARM0));
}
void VR_RunMeleeOnly_RefusesEnt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunMeleeOnly_RefusesEnt (game::Ent (I (OFS_PARM0)));
}
} // namespace qct
