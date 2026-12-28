// vr_dmgcredit.cpp -- the game code of QuakeC's vr_dmgcredit.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_consts.h"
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

// sysdmg (systems audit A Damage 14): a weapon's damage credit (the item bit a FL_SPECIFICDAMAGE target takes: a
// button only a weapon opens) is its row's column in this table, by weapon id; every weapon has its row. A weapon with
// no item of its own (a fist, the toolgun, AD's enemy guns, the flare gun) credits none: a specific target takes none of
// their hits, as none of a kick's or a prop's (T_Damage_VRMelee sets your blow's credit from what struck)
namespace
{
struct CreditRow
{
	int wid;
	float credit;
};
constexpr float itShotgun = 1.0f, itSuperShotgun = 2.0f, itNailgun = 4.0f, itSuperNailgun = 8.0f, itGrenade = 16.0f,
                itRocket = 32.0f, itLightning = 64.0f, itMjolnir = 128.0f, itAxe = 4096.0f, itLaserCannon = 8388608.0f;
constexpr CreditRow creditRows[] = {
    {0, 0.0f}, // WID_FIST
    {1, 0.0f}, // (none)
    {2, itAxe}, // WID_AXE
    {3, itMjolnir}, // WID_MJOLNIR
    {4, itShotgun}, // WID_SHOTGUN
    {5, itSuperShotgun}, // WID_SUPER_SHOTGUN
    {6, itNailgun}, // WID_NAILGUN
    {7, itSuperNailgun}, // WID_SUPER_NAILGUN
    {8, itGrenade}, // WID_GRENADE_LAUNCHER
    {9, itGrenade}, // WID_PROXIMITY_GUN
    {10, itRocket}, // WID_ROCKET_LAUNCHER
    {11, itLightning}, // WID_LIGHTNING
    {12, itLaserCannon}, // WID_LASER_CANNON
    {13, itAxe}, // WID_SWORD
    {14, itAxe}, // WID_CHAINSAW
    {15, itShotgun}, // WID_GRUNTGUN
    {16, itLaserCannon}, // WID_ENFRIFLE
    {17, itAxe}, // WID_CROWBAR
    {18, itAxe}, // WID_SUPERAXE
    {19, 0.0f}, // WID_TOOLGUN
    {20, itRocket}, // WID_ADROCKET
    {21, itGrenade}, // WID_ADGRENADE
    {22, itLightning}, // WID_ADPLASMA
    {23, itSuperShotgun}, // WID_ADDEFENDER
    {24, itLightning}, // WID_ADELIMINATOR
    {25, itLightning}, // WID_ADCENTURION
    {26, 0.0f}, // WID_ADPYRO (an enemy's gun: no item of its own)
    {27, 0.0f}, // WID_ADFUMIGATOR (the same)
    {28, 0.0f}, // WID_ADCROSSBOW (the same)
    {29, itNailgun}, // WID_NAILPISTOL
    {30, 0.0f}, // WID_FLAREGUN
    {31, itShotgun}, // WID_REVOLVER
};
static_assert (sizeof (creditRows) / sizeof (creditRows[0]) == 32, "a row for every weapon id (WID_LAST 31)");
} // namespace

float WeaponIdToDamageCredit (float wid)
{
	const FnFrame frame (fnum::WeaponIdToDamageCredit);
	for (const CreditRow& r : creditRows)
	{
		if ((float)r.wid == wid)
		{
			return r.credit;
		}
	}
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
	                               (E (xShooter)->weapon * (xHand != qk::cVR_OffHand)) +
	                                   (E (xShooter)->weapon2 * (xHand == qk::cVR_OffHand)));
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
	if (!QI ((float)((int)E (xTarget)->flags & (int)qk::FL_SPECIFICDAMAGE)))
	{
		// return TRUE;
		return 1.0f;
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
