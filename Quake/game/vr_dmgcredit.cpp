// vr_dmgcredit.cpp -- the game code of QuakeC's vr_dmgcredit.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_dmgcredit.h"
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
constexpr int WeaponIdToDamageCredit = 560;
constexpr int VR_DamageCredit_SetWeapon = 561;
constexpr int VR_DamageCredit_FromHand = 562;
constexpr int VR_DamageCredit_Inherit = 563;
constexpr int VR_DamageCredit_Accepts = 564;
} // namespace fnum
using game::Ent;
using game::FnFrame;
} // namespace

namespace qc
{

// vr_dmgcredit.qc:17
float WeaponIdToDamageCredit (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToDamageCredit);
	bool t0;
	// if(wid == WID_SHOTGUN || wid == WID_GRUNTGUN || wid == WID_REVOLVER)             { return IT_SHOTGUN; }
	t0 = (wid == 4.0f) || (wid == 15.0f);
	if (t0 || (wid == 31.0f))
	{
		return G->TRUE_;
	}
	// if(wid == WID_SUPER_SHOTGUN || wid == WID_ADDEFENDER)                            { return IT_SUPER_SHOTGUN; }
	if ((wid == 5.0f) || (wid == 23.0f))
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(wid == WID_NAILGUN || wid == WID_NAILPISTOL)                                  { return IT_NAILGUN; }
	if ((wid == 6.0f) || (wid == 29.0f))
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(wid == WID_SUPER_NAILGUN)                                                     { return IT_SUPER_NAILGUN; }
	if (wid == 7.0f)
	{
		return G->FL_CLIENT_;
	}
	// if(wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADGRENADE) { return IT_GRENADE_LAUNCHER; }
	t0 = (wid == 8.0f) || (wid == 9.0f);
	if (t0 || (wid == 21.0f))
	{
		return G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	}
	// if(wid == WID_ROCKET_LAUNCHER || wid == WID_ADROCKET)                            { return IT_ROCKET_LAUNCHER; }
	if ((wid == 10.0f) || (wid == 20.0f))
	{
		return G->FL_MONSTER_;
	}
	// if(wid == WID_LIGHTNING || wid == WID_ADPLASMA || wid == WID_ADELIMINATOR || wid == WID_ADCENTURION)
	t0 = (wid == 11.0f) || (wid == 22.0f);
	t0 = t0 || (wid == 24.0f);
	if (t0 || (wid == 25.0f))
	{
		// { return IT_LIGHTNING; }
		return G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// if(wid == WID_LASER_CANNON || wid == WID_ENFRIFLE)                               { return IT_LASER_CANNON; }
	if ((wid == 12.0f) || (wid == 16.0f))
	{
		return G->IT_LASER_CANNON_;
	}
	// if(wid == WID_MJOLNIR)                                                           { return IT_MJOLNIR; }
	if (wid == 3.0f)
	{
		return G->VR_HANDGUARD_MAIN_;
	}
	// if(wid == WID_AXE || wid == WID_SWORD || wid == WID_CHAINSAW || wid == WID_CROWBAR || wid == WID_SUPERAXE)
	t0 = (wid == 2.0f) || (wid == 13.0f);
	t0 = t0 || (wid == 14.0f);
	t0 = t0 || (wid == 17.0f);
	if (t0 || (wid == 18.0f))
	{
		// { return IT_AXE; }
		return G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// return 0;
	return 0.0f;
}

// vr_dmgcredit.qc:35
void VR_DamageCredit_SetWeapon (Ent xDealer, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DamageCredit_SetWeapon);
	// xDealer.damage_weapon = WeaponIdToDamageCredit(wid);
	xDealer.set (&qfields::damage_weapon, qc::WeaponIdToDamageCredit (wid));
	// };
}

// vr_dmgcredit.qc:42
void VR_DamageCredit_FromHand (Ent xDealer, Ent xShooter, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DamageCredit_FromHand);
	// VR_DamageCredit_SetWeapon(xDealer, VRGetEntWeapon(xShooter, xHand));
	qc::VR_DamageCredit_SetWeapon (xDealer,
	                               (E (xShooter)->weapon * (xHand != G->cVR_OffHand)) +
	                                   (E (xShooter)->weapon2 * (xHand == G->cVR_OffHand)));
	// };
}

// vr_dmgcredit.qc:48
void VR_DamageCredit_Inherit (Ent xDealer, Ent xFrom)
{
	const FnFrame frame (fnum::VR_DamageCredit_Inherit);
	// xDealer.damage_weapon = xFrom.damage_weapon;
	xDealer.set (&qfields::damage_weapon, E (xFrom)->damage_weapon);
	// };
}

// vr_dmgcredit.qc:55
float VR_DamageCredit_Accepts (Ent xTarget, Ent xInflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DamageCredit_Accepts);
	// if(!(xTarget.flags & FL_SPECIFICDAMAGE))
	if (!QI ((float)((int)E (xTarget)->flags & (int)G->QVR_VRBITS0_HANDSTRACKED_)))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return (xInflictor.damage_weapon & xTarget.items) != 0;
	return (float)((int)E (xInflictor)->damage_weapon & (int)E (xTarget)->items) != 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void WeaponIdToDamageCredit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToDamageCredit (F (OFS_PARM0));
}
void VR_DamageCredit_SetWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VR_DamageCredit_SetWeapon (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DamageCredit_FromHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_DamageCredit_FromHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_DamageCredit_Inherit ()
{
	float* const qg = qcvm->globals;
	qc::VR_DamageCredit_Inherit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_DamageCredit_Accepts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DamageCredit_Accepts (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
} // namespace qct
