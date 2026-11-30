// vr_ad_guns_defs.cpp -- the game code of QuakeC's vr_ad_guns_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/vr.h"
#include "gview/vr_ad_guns_defs.h"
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
constexpr int sprintf = 65;
constexpr int cvar = 38;
} // namespace qb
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
} // namespace

namespace qc
{

// vr_ad_guns_defs.qc:15
float VR_IsADGun (float wid)
{
	const FnFrame frame (fnum::VR_IsADGun, 4);
	// return wid >= WID_ADROCKET && wid <= WID_ADCROSSBOW;
	return (wid >= 20.0f) && (wid <= 28.0f);
}

// vr_ad_guns_defs.qc:22
float VR_ADGun_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Available, 2);
	float t0;
	// return cvar_hget(cvarh_vr_ad_mounted) != 0;
	t0 = qbi::cvar_hget(G->cvarh_vr_ad_mounted) != 0.0f;
	return t0;
}

// vr_ad_guns_defs.qc:28
int VR_ADGun_Key (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Key, 2);
	// if(wid == WID_ADROCKET)     { return "rocket"; }
	if (wid == 20.0f)
	{
		return QSTR(53558, "rocket");
	}
	// if(wid == WID_ADGRENADE)    { return "grenade"; }
	if (wid == 21.0f)
	{
		return QSTR(53559, "grenade");
	}
	// if(wid == WID_ADPLASMA)     { return "plasma"; }
	if (wid == 22.0f)
	{
		return QSTR(53560, "plasma");
	}
	// if(wid == WID_ADDEFENDER)   { return "defender"; }
	if (wid == 23.0f)
	{
		return QSTR(53561, "defender");
	}
	// if(wid == WID_ADCENTURION || wid == WID_ADELIMINATOR) { return "centurion"; } // (the eliminator's: VR_ADGun_LegacyIds)
	if ((wid == 25.0f) || (wid == 24.0f))
	{
		return QSTR(53562, "centurion");
	}
	// if(wid == WID_ADPYRO)       { return "pyro"; }
	if (wid == 26.0f)
	{
		return QSTR(53563, "pyro");
	}
	// if(wid == WID_ADCROSSBOW)   { return "crossbow"; }
	if (wid == 28.0f)
	{
		return QSTR(53564, "crossbow");
	}
	// return "fumigator";
	return QSTR(53565, "fumigator");
}

// vr_ad_guns_defs.qc:41
float VR_ADGun_Value (float wid, int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Value, 2);
	// return cvar(sprintf("vr_adgun_%s_%s", VR_ADGun_Key(wid), what));
	I(OFS_RETURN) = qc::VR_ADGun_Key(wid);
	return QBUILTINF(qb::cvar, QBUILTINF(qb::sprintf, QSTR(53566, "vr_adgun_%s_%s"), F(OFS_RETURN), what));
}

// vr_ad_guns_defs.qc:46
int VR_ADGun_Name (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Name, 2);
	// if(wid == WID_ADROCKET)     { return "Rocket Soldier's Launcher"; }
	if (wid == 20.0f)
	{
		return QSTR(53567, "Rocket Soldier's Launcher");
	}
	// if(wid == WID_ADGRENADE)    { return "Grenade Soldier's Launcher"; }
	if (wid == 21.0f)
	{
		return QSTR(53568, "Grenade Soldier's Launcher");
	}
	// if(wid == WID_ADPLASMA)     { return "Plasma Soldier's Rifle"; }
	if (wid == 22.0f)
	{
		return QSTR(53569, "Plasma Soldier's Rifle");
	}
	// if(wid == WID_ADDEFENDER)   { return "Defender's Shotgun"; }
	if (wid == 23.0f)
	{
		return QSTR(53570, "Defender's Shotgun");
	}
	// if(wid == WID_ADCENTURION || wid == WID_ADELIMINATOR) { return "Centurion's Plasma Gun"; }
	if ((wid == 25.0f) || (wid == 24.0f))
	{
		return QSTR(53571, "Centurion's Plasma Gun");
	}
	// if(wid == WID_ADPYRO)       { return "Pyro's Flamethrower"; }
	if (wid == 26.0f)
	{
		return QSTR(53572, "Pyro's Flamethrower");
	}
	// if(wid == WID_ADCROSSBOW)   { return "Crossbow Knight's Crossbow"; }
	if (wid == 28.0f)
	{
		return QSTR(53573, "Crossbow Knight's Crossbow");
	}
	// return "Fumigator's Poison Sprayer";
	return QSTR(53574, "Fumigator's Poison Sprayer");
}

// vr_ad_guns_defs.qc:62
int VR_ADGun_Model (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Model, 2);
	// if(wid == WID_ADROCKET)     { return "progs/v_gruntgun.mdl#adv0"; }
	if (wid == 20.0f)
	{
		return QSTR(53575, "progs/v_gruntgun.mdl#adv0");
	}
	// if(wid == WID_ADGRENADE)    { return "progs/v_gruntgun.mdl#adv1"; }
	if (wid == 21.0f)
	{
		return QSTR(53576, "progs/v_gruntgun.mdl#adv1");
	}
	// if(wid == WID_ADPLASMA)     { return "progs/v_gruntgun.mdl#adv2"; }
	if (wid == 22.0f)
	{
		return QSTR(53577, "progs/v_gruntgun.mdl#adv2");
	}
	// if(wid == WID_ADDEFENDER)   { return "progs/v_gruntgun.mdl#adv3"; }
	if (wid == 23.0f)
	{
		return QSTR(53578, "progs/v_gruntgun.mdl#adv3");
	}
	// if(wid == WID_ADCENTURION || wid == WID_ADELIMINATOR) { return "progs/v_gruntgun.mdl#adv5"; }
	if ((wid == 25.0f) || (wid == 24.0f))
	{
		return QSTR(53579, "progs/v_gruntgun.mdl#adv5");
	}
	// if(wid == WID_ADPYRO)       { return "progs/v_gruntgun.mdl#adv6"; }
	if (wid == 26.0f)
	{
		return QSTR(53580, "progs/v_gruntgun.mdl#adv6");
	}
	// if(wid == WID_ADCROSSBOW)   { return "progs/w_dcrossbow.mdl#gun0"; } // (AD's own, its gibs': turned to face +x, vr_adguns.cpp)
	if (wid == 28.0f)
	{
		return QSTR(53581, "progs/w_dcrossbow.mdl#gun0");
	}
	// return "progs/v_gruntgun.mdl#adv7";
	return QSTR(53582, "progs/v_gruntgun.mdl#adv7");
}

// vr_ad_guns_defs.qc:76
float VR_ADGun_ClipSize (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_ClipSize, 4);
	// if(wid == WID_ADPYRO || wid == WID_ADFUMIGATOR)
	if ((wid == 26.0f) || (wid == 27.0f))
	{
		// return max(1, rint(VR_ADGun_Value(wid, "fuel")));
		F(OFS_RETURN) = qbi::rint(qc::VR_ADGun_Value(wid, QSTR(53583, "fuel")));
		return qbi::max_(1.0f, F(OFS_RETURN));
	}
	// return max(1, rint(VR_ADGun_Value(wid, "ammo")));
	F(OFS_RETURN) = qbi::rint(qc::VR_ADGun_Value(wid, QSTR(53584, "ammo")));
	return qbi::max_(1.0f, F(OFS_RETURN));
}

// vr_ad_guns_defs.qc:120
float VR_SwordKind_DamageMult (float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SwordKind_DamageMult, 2);
	float ternary, t0;
	// return VR_ADMelee_Kind(xFlags) == VR_SWORDKIND_DAGGER ? cvar_hget(cvarh_vr_dagger_damage) : 1;
	F(OFS_RETURN) = qc::VR_ADMelee_Kind(xFlags);
	if (F(OFS_RETURN) == G->IID_EMPATHY_SHIELDS_)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_dagger_damage);
		ternary = t0;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_ad_guns_defs.qc:127
float VR_ADMelee_Kind (float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Kind, 3);
	// return floor((xFlags & QVR_WPNFLAG_SWORD_KIND) / QVR_WPNFLAG_SWORD_KIND_UNIT);
	return qbi::floor((float)((int)xFlags & (int)G->QVR_WPNFLAG_SWORD_KIND_) / G->QVR_VRBITS0_MAINHAND_RELOADING_);
}

// vr_ad_guns_defs.qc:133
float VR_ADMelee_Flags (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Flags, 2);
	// return xKind * QVR_WPNFLAG_SWORD_KIND_UNIT;
	return xKind * G->QVR_VRBITS0_MAINHAND_RELOADING_;
}

// vr_ad_guns_defs.qc:139
float VR_ADMelee_Flail (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Flail, 2);
	// return xKind == VR_ADMELEE_FLAIL;
	return xKind == G->IID_WETSUIT_;
}

// vr_ad_guns_defs.qc:146
float VR_ADMelee_Heavy (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Heavy, 6);
	float t0;
	// return xKind == VR_ADMELEE_HAMMER || xKind == VR_ADMELEE_MACE || xKind == VR_ADMELEE_PHANTOM;
	t0 = (xKind == G->AID_LAVA_NAILS_) || (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	return t0 || (xKind == G->AID_PLASMA_);
}

// vr_ad_guns_defs.qc:153
float VR_ADMelee_Blunt (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Blunt, 4);
	// return xKind == VR_ADMELEE_HAMMER || xKind == VR_ADMELEE_MACE;
	return (xKind == G->AID_LAVA_NAILS_) || (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_);
}

// vr_ad_guns_defs.qc:161
float VR_ADMelee_Holsterable (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Holsterable, 10);
	float t0;
	// return xKind != VR_ADMELEE_HAMMER && xKind != VR_ADMELEE_MACE && xKind != VR_ADMELEE_PHANTOM &&
	t0 = (xKind != G->AID_LAVA_NAILS_) && (xKind != G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t0 = t0 && (xKind != G->AID_PLASMA_);
	// xKind != VR_ADMELEE_JUDGE && xKind != VR_ADMELEE_FLAIL;
	t0 = t0 && (xKind != G->MOVETYPE_BOUNCE_);
	return t0 && (xKind != G->IID_WETSUIT_);
}

// vr_ad_guns_defs.qc:169
int VR_ADMelee_Model (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Model, 2);
	float t0;
	int ternary;
	// if(xKind == VR_SWORDKIND_DAGGER)
	if (xKind == G->IID_EMPATHY_SHIELDS_)
	{
		// return "progs/v_dagger.mdl"; // (Quake VR's own: every campaign)
		return QSTR(53585, "progs/v_dagger.mdl");
	}
	// if(xKind == VR_SWORDKIND_SPEAR)
	if (xKind == G->IID_HORN_OF_CONJURING_)
	{
		// return "progs/v_spear.mdl"; // (Quake VR's own: every campaign)
		return QSTR(53586, "progs/v_spear.mdl");
	}
	// if(xKind == VR_ADMELEE_PHANTOM)
	if (xKind == G->AID_PLASMA_)
	{
		// return VR_Has("progs/sword.mdl") ? "progs/sword.mdl#melee" : "progs/v_ksword.mdl";
		t0 = qc::VR_Has(QSTR(53587, "progs/sword.mdl")) != 0.0f;
		if (QI(t0))
		{
			ternary = QSTR(53588, "progs/sword.mdl#melee");
			return ternary;
		}
		ternary = QSTR(53589, "progs/v_ksword.mdl");
		return ternary;
	}
	// if(!cvar_hget(cvarh_vr_ad_mounted))
	t0 = qbi::cvar_hget(G->cvarh_vr_ad_mounted);
	if (!QI(t0))
	{
		// return "progs/v_ksword.mdl";
		return QSTR(53589, "progs/v_ksword.mdl");
	}
	// if(xKind == VR_ADMELEE_FURY)     { return "progs/w_dfurysword1.mdl#melee"; }
	if (xKind == G->TRUE_)
	{
		return QSTR(53590, "progs/w_dfurysword1.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_DKNIGHT)  { return "progs/w_dknightsword.mdl#melee"; }
	if (xKind == G->VR_ATT_DAGGER_)
	{
		return QSTR(53591, "progs/w_dknightsword.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_ZKNIGHT)  { return "progs/w_zombiesword.mdl#melee"; }
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QSTR(53592, "progs/w_zombiesword.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_DGUARD)   { return "progs/w_dguardsword.mdl#melee"; }
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QSTR(53593, "progs/w_dguardsword.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_HAMMER)   { return "progs/w_ogreham.mdl#melee"; }
	if (xKind == G->AID_LAVA_NAILS_)
	{
		return QSTR(53594, "progs/w_ogreham.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_DPRINCE)  { return "progs/w_dprincesword.mdl#melee"; }
	if (xKind == G->FL_CLIENT_)
	{
		return QSTR(53595, "progs/w_dprincesword.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_JUSTICE)  { return "progs/w_justicesword.mdl#melee"; }
	if (xKind == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QSTR(53596, "progs/w_justicesword.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_JUDGE)    { return "progs/w_judgesword.mdl#melee"; }
	if (xKind == G->MOVETYPE_BOUNCE_)
	{
		return QSTR(53597, "progs/w_judgesword.mdl#melee");
	}
	// if(xKind == VR_ADMELEE_FLAIL)    { return "progs/w_blueflail.mdl#melee"; }
	if (xKind == G->IID_WETSUIT_)
	{
		return QSTR(53598, "progs/w_blueflail.mdl#melee");
	}
	// return "progs/w_ogremac.mdl#melee";
	return QSTR(53599, "progs/w_ogremac.mdl#melee");
}

// vr_ad_guns_defs.qc:199
int VR_ADMelee_Name (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Name, 2);
	// if(xKind == VR_SWORDKIND_DAGGER) { return "Dagger"; }
	if (xKind == G->IID_EMPATHY_SHIELDS_)
	{
		return QSTR(53600, "Dagger");
	}
	// if(xKind == VR_SWORDKIND_SPEAR)  { return "Spear"; }
	if (xKind == G->IID_HORN_OF_CONJURING_)
	{
		return QSTR(53601, "Spear");
	}
	// if(xKind == VR_ADMELEE_FURY)     { return "Death Fury's Sword"; }
	if (xKind == G->TRUE_)
	{
		return QSTR(53602, "Death Fury's Sword");
	}
	// if(xKind == VR_ADMELEE_DKNIGHT)  { return "Death Knight's Sword"; }
	if (xKind == G->VR_ATT_DAGGER_)
	{
		return QSTR(53603, "Death Knight's Sword");
	}
	// if(xKind == VR_ADMELEE_ZKNIGHT)  { return "Zombie Knight's Sword"; }
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QSTR(53604, "Zombie Knight's Sword");
	}
	// if(xKind == VR_ADMELEE_DGUARD)   { return "Death Guard's Sword"; }
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QSTR(53605, "Death Guard's Sword");
	}
	// if(xKind == VR_ADMELEE_HAMMER)   { return "Hunter Ogre's Hammer"; }
	if (xKind == G->AID_LAVA_NAILS_)
	{
		return QSTR(53606, "Hunter Ogre's Hammer");
	}
	// if(xKind == VR_ADMELEE_PHANTOM)  { return "Phantom Sword"; }
	if (xKind == G->AID_PLASMA_)
	{
		return QSTR(53607, "Phantom Sword");
	}
	// if(xKind == VR_ADMELEE_DPRINCE)  { return "Dark Prince's Sword"; }
	if (xKind == G->FL_CLIENT_)
	{
		return QSTR(53608, "Dark Prince's Sword");
	}
	// if(xKind == VR_ADMELEE_JUSTICE)  { return "Justice Knight's Sword"; }
	if (xKind == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QSTR(53609, "Justice Knight's Sword");
	}
	// if(xKind == VR_ADMELEE_JUDGE)    { return "Judicator's Sword"; }
	if (xKind == G->MOVETYPE_BOUNCE_)
	{
		return QSTR(53610, "Judicator's Sword");
	}
	// if(xKind == VR_ADMELEE_FLAIL)    { return "Death Sergeant's Flail"; }
	if (xKind == G->IID_WETSUIT_)
	{
		return QSTR(53611, "Death Sergeant's Flail");
	}
	// return "Hunter Ogre's Mace";
	return QSTR(53612, "Hunter Ogre's Mace");
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_IsADGun ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_IsADGun (F(OFS_PARM0));
}
void VR_ADGun_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADGun_Available ();
}
void VR_ADGun_Key ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ADGun_Key (F(OFS_PARM0));
}
void VR_ADGun_Value ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADGun_Value (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_ADGun_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ADGun_Name (F(OFS_PARM0));
}
void VR_ADGun_Model ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ADGun_Model (F(OFS_PARM0));
}
void VR_ADGun_ClipSize ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADGun_ClipSize (F(OFS_PARM0));
}
void VR_SwordKind_DamageMult ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SwordKind_DamageMult (F(OFS_PARM0));
}
void VR_ADMelee_Kind ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Kind (F(OFS_PARM0));
}
void VR_ADMelee_Flags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Flags (F(OFS_PARM0));
}
void VR_ADMelee_Flail ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Flail (F(OFS_PARM0));
}
void VR_ADMelee_Heavy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Heavy (F(OFS_PARM0));
}
void VR_ADMelee_Blunt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Blunt (F(OFS_PARM0));
}
void VR_ADMelee_Holsterable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADMelee_Holsterable (F(OFS_PARM0));
}
void VR_ADMelee_Model ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ADMelee_Model (F(OFS_PARM0));
}
void VR_ADMelee_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ADMelee_Name (F(OFS_PARM0));
}
} // namespace qct
