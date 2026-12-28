// vr_ad_guns_defs.cpp -- the game code of QuakeC's vr_ad_guns_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/vr.h"
#include "gview/vr_ad_guns_defs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_IsADGun = 580;
constexpr int VR_ADGun_Available = 581;
constexpr int VR_ADGun_Key = 582;
constexpr int VR_ADGun_Value = 583;
constexpr int VR_ADGun_Name = 584;
constexpr int VR_ADGun_Model = 585;
constexpr int VR_ADGun_ClipSize = 586;
constexpr int VR_SwordKind_DamageMult = 587;
constexpr int VR_ADMelee_Kind = 588;
constexpr int VR_ADMelee_Flags = 589;
constexpr int VR_ADMelee_Flail = 590;
constexpr int VR_ADMelee_Heavy = 591;
constexpr int VR_ADMelee_Blunt = 592;
constexpr int VR_ADMelee_Holsterable = 593;
constexpr int VR_ADMelee_Model = 594;
constexpr int VR_ADMelee_Name = 595;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ad_guns_defs.qc:15
float VR_IsADGun (float wid)
{
	const FnFrame frame (fnum::VR_IsADGun);
	return (wid >= WID_ADROCKET) && (wid <= WID_ADCROSSBOW);
}

// vr_ad_guns_defs.qc:22
float VR_ADGun_Available ()
{
	QCPP_FN (VR_ADGun_Available);
	return float (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f);
}

// vr_ad_guns_defs.qc:28
game::Str VR_ADGun_Key (float wid)
{
	QCPP_FN (VR_ADGun_Key);
	if (wid == WID_ADROCKET)
	{
		return QS ("rocket");
	}
	if (wid == WID_ADGRENADE)
	{
		return QS ("grenade");
	}
	if (wid == WID_ADPLASMA)
	{
		return QS ("plasma");
	}
	if (wid == WID_ADDEFENDER)
	{
		return QS ("defender");
	}
	// (the eliminator's: VR_ADGun_LegacyIds)
	if ((wid == WID_ADCENTURION) || (wid == WID_ADELIMINATOR))
	{
		return QS ("centurion");
	}
	if (wid == WID_ADPYRO)
	{
		return QS ("pyro");
	}
	if (wid == WID_ADCROSSBOW)
	{
		return QS ("crossbow");
	}
	return QS ("fumigator");
}

// vr_ad_guns_defs.qc:41
float VR_ADGun_Value (float wid, game::Str what)
{
	QCPP_FN (VR_ADGun_Value);
	return bi::cvar (bi::sprintf (QS ("vr_adgun_%s_%s"), qc::VR_ADGun_Key (wid).bits (), what));
}

// vr_ad_guns_defs.qc:46
game::Str VR_ADGun_Name (float wid)
{
	QCPP_FN (VR_ADGun_Name);
	if (wid == WID_ADROCKET)
	{
		return QS ("Rocket Soldier's Launcher");
	}
	if (wid == WID_ADGRENADE)
	{
		return QS ("Grenade Soldier's Launcher");
	}
	if (wid == WID_ADPLASMA)
	{
		return QS ("Plasma Soldier's Rifle");
	}
	if (wid == WID_ADDEFENDER)
	{
		return QS ("Defender's Shotgun");
	}
	if ((wid == WID_ADCENTURION) || (wid == WID_ADELIMINATOR))
	{
		return QS ("Centurion's Plasma Gun");
	}
	if (wid == WID_ADPYRO)
	{
		return QS ("Pyro's Flamethrower");
	}
	if (wid == WID_ADCROSSBOW)
	{
		return QS ("Crossbow Knight's Crossbow");
	}
	return QS ("Fumigator's Poison Sprayer");
}

// vr_ad_guns_defs.qc:62
game::Str VR_ADGun_Model (float wid)
{
	QCPP_FN (VR_ADGun_Model);
	if (wid == WID_ADROCKET)
	{
		return QS ("progs/v_gruntgun.mdl#adv0");
	}
	if (wid == WID_ADGRENADE)
	{
		return QS ("progs/v_gruntgun.mdl#adv1");
	}
	if (wid == WID_ADPLASMA)
	{
		return QS ("progs/v_gruntgun.mdl#adv2");
	}
	if (wid == WID_ADDEFENDER)
	{
		return QS ("progs/v_gruntgun.mdl#adv3");
	}
	if ((wid == WID_ADCENTURION) || (wid == WID_ADELIMINATOR))
	{
		return QS ("progs/v_gruntgun.mdl#adv5");
	}
	if (wid == WID_ADPYRO)
	{
		return QS ("progs/v_gruntgun.mdl#adv6");
	}
	// (AD's own, its gibs': turned to face +x, vr_adguns.cpp)
	if (wid == WID_ADCROSSBOW)
	{
		return QS ("progs/w_dcrossbow.mdl#gun0");
	}
	return QS ("progs/v_gruntgun.mdl#adv7");
}

// vr_ad_guns_defs.qc:76
float VR_ADGun_ClipSize (float wid)
{
	QCPP_FN (VR_ADGun_ClipSize);
	if ((wid == WID_ADPYRO) || (wid == WID_ADFUMIGATOR))
	{
		return qbi::max_ (1.0f, qbi::rint (qc::VR_ADGun_Value (wid, QS ("fuel"))));
	}
	return qbi::max_ (1.0f, qbi::rint (qc::VR_ADGun_Value (wid, QS ("ammo"))));
}

// vr_ad_guns_defs.qc:120
float VR_SwordKind_DamageMult (float xFlags)
{
	QCPP_FN (VR_SwordKind_DamageMult);
	if (qc::VR_ADMelee_Kind (xFlags) == qk::VR_SWORDKIND_DAGGER)
	{
		return qbi::cvar_hget (G->cvarh_vr_dagger_damage);
	}
	return 1.0f;
}

// vr_ad_guns_defs.qc:127
float VR_ADMelee_Kind (float xFlags)
{
	QCPP_FN (VR_ADMelee_Kind);
	return qbi::floor ((float)((int)xFlags & (int)qk::QVR_WPNFLAG_SWORD_KIND) / qk::QVR_WPNFLAG_SWORD_KIND_UNIT);
}

// vr_ad_guns_defs.qc:133
float VR_ADMelee_Flags (float xKind)
{
	QCPP_FN (VR_ADMelee_Flags);
	return xKind * qk::QVR_WPNFLAG_SWORD_KIND_UNIT;
}

// vr_ad_guns_defs.qc:139
float VR_ADMelee_Flail (float xKind)
{
	QCPP_FN (VR_ADMelee_Flail);
	return xKind == qk::VR_ADMELEE_FLAIL;
}

// vr_ad_guns_defs.qc:146
float VR_ADMelee_Heavy (float xKind)
{
	QCPP_FN (VR_ADMelee_Heavy);
	return (xKind == qk::VR_ADMELEE_HAMMER) || (xKind == qk::VR_ADMELEE_MACE) || (xKind == qk::VR_ADMELEE_PHANTOM);
}

// vr_ad_guns_defs.qc:153
float VR_ADMelee_Blunt (float xKind)
{
	QCPP_FN (VR_ADMelee_Blunt);
	return (xKind == qk::VR_ADMELEE_HAMMER) || (xKind == qk::VR_ADMELEE_MACE);
}

// vr_ad_guns_defs.qc:161
float VR_ADMelee_Holsterable (float xKind)
{
	QCPP_FN (VR_ADMelee_Holsterable);
	return (xKind != qk::VR_ADMELEE_HAMMER) && (xKind != qk::VR_ADMELEE_MACE) && (xKind != qk::VR_ADMELEE_PHANTOM) &&
	       (xKind != qk::VR_ADMELEE_JUDGE) && (xKind != qk::VR_ADMELEE_FLAIL);
}

// vr_ad_guns_defs.qc:169
game::Str VR_ADMelee_Model (float xKind)
{
	QCPP_FN (VR_ADMelee_Model);
	int ternary;
	if (xKind == qk::VR_SWORDKIND_DAGGER)
	{
		// (Quake VR's own: every campaign)
		return QS ("progs/v_dagger.mdl");
	}
	if (xKind == qk::VR_SWORDKIND_SPEAR)
	{
		// (Quake VR's own: every campaign)
		return QS ("progs/v_spear.mdl");
	}
	if (xKind == qk::VR_ADMELEE_PHANTOM)
	{
		if (qc::VR_Has (QS ("progs/sword.mdl")) != 0.0f)
		{
			ternary = QS ("progs/sword.mdl#melee").id ();
			return game::Str (ternary);
		}
		ternary = QS ("progs/v_ksword.mdl").id ();
		return game::Str (ternary);
	}
	if (!QI (qbi::cvar_hget (G->cvarh_vr_ad_mounted)))
	{
		return QS ("progs/v_ksword.mdl");
	}
	if (xKind == qk::VR_ADMELEE_FURY)
	{
		return QS ("progs/w_dfurysword1.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_DKNIGHT)
	{
		return QS ("progs/w_dknightsword.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_ZKNIGHT)
	{
		return QS ("progs/w_zombiesword.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_DGUARD)
	{
		return QS ("progs/w_dguardsword.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_HAMMER)
	{
		return QS ("progs/w_ogreham.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_DPRINCE)
	{
		return QS ("progs/w_dprincesword.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_JUSTICE)
	{
		return QS ("progs/w_justicesword.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_JUDGE)
	{
		return QS ("progs/w_judgesword.mdl#melee");
	}
	if (xKind == qk::VR_ADMELEE_FLAIL)
	{
		return QS ("progs/w_blueflail.mdl#melee");
	}
	return QS ("progs/w_ogremac.mdl#melee");
}

// vr_ad_guns_defs.qc:199
game::Str VR_ADMelee_Name (float xKind)
{
	QCPP_FN (VR_ADMelee_Name);
	if (xKind == qk::VR_SWORDKIND_DAGGER)
	{
		return QS ("Dagger");
	}
	if (xKind == qk::VR_SWORDKIND_SPEAR)
	{
		return QS ("Spear");
	}
	if (xKind == qk::VR_ADMELEE_FURY)
	{
		return QS ("Death Fury's Sword");
	}
	if (xKind == qk::VR_ADMELEE_DKNIGHT)
	{
		return QS ("Death Knight's Sword");
	}
	if (xKind == qk::VR_ADMELEE_ZKNIGHT)
	{
		return QS ("Zombie Knight's Sword");
	}
	if (xKind == qk::VR_ADMELEE_DGUARD)
	{
		return QS ("Death Guard's Sword");
	}
	if (xKind == qk::VR_ADMELEE_HAMMER)
	{
		return QS ("Hunter Ogre's Hammer");
	}
	if (xKind == qk::VR_ADMELEE_PHANTOM)
	{
		return QS ("Phantom Sword");
	}
	if (xKind == qk::VR_ADMELEE_DPRINCE)
	{
		return QS ("Dark Prince's Sword");
	}
	if (xKind == qk::VR_ADMELEE_JUSTICE)
	{
		return QS ("Justice Knight's Sword");
	}
	if (xKind == qk::VR_ADMELEE_JUDGE)
	{
		return QS ("Judicator's Sword");
	}
	if (xKind == qk::VR_ADMELEE_FLAIL)
	{
		return QS ("Death Sergeant's Flail");
	}
	return QS ("Hunter Ogre's Mace");
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
