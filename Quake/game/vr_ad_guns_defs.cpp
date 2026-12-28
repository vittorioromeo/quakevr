// vr_ad_guns_defs.cpp -- the game code of QuakeC's vr_ad_guns_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ammo {53584}; // "ammo"
constexpr game::StrImm centurion {53562}; // "centurion"
constexpr game::StrImm centurion_s_plasma_gun {53571}; // "Centurion's Plasma Gun"
constexpr game::StrImm crossbow {53564}; // "crossbow"
constexpr game::StrImm crossbow_knight_s_crossbow {53573}; // "Crossbow Knight's Crossbow"
constexpr game::StrImm dagger {53600}; // "Dagger"
constexpr game::StrImm dark_prince_s_sword {53608}; // "Dark Prince's Sword"
constexpr game::StrImm death_fury_s_sword {53602}; // "Death Fury's Sword"
constexpr game::StrImm death_guard_s_sword {53605}; // "Death Guard's Sword"
constexpr game::StrImm death_knight_s_sword {53603}; // "Death Knight's Sword"
constexpr game::StrImm death_sergeant_s_flail {53611}; // "Death Sergeant's Flail"
constexpr game::StrImm defender {53561}; // "defender"
constexpr game::StrImm defender_s_shotgun {53570}; // "Defender's Shotgun"
constexpr game::StrImm fuel {53583}; // "fuel"
constexpr game::StrImm fumigator {53565}; // "fumigator"
constexpr game::StrImm fumigator_s_poison_sprayer {53574}; // "Fumigator's Poison Sprayer"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm grenade_soldier_s_launcher {53568}; // "Grenade Soldier's Launcher"
constexpr game::StrImm hunter_ogre_s_hammer {53606}; // "Hunter Ogre's Hammer"
constexpr game::StrImm hunter_ogre_s_mace {53612}; // "Hunter Ogre's Mace"
constexpr game::StrImm judicator_s_sword {53610}; // "Judicator's Sword"
constexpr game::StrImm justice_knight_s_sword {53609}; // "Justice Knight's Sword"
constexpr game::StrImm phantom_sword {53607}; // "Phantom Sword"
constexpr game::StrImm plasma {53560}; // "plasma"
constexpr game::StrImm plasma_soldier_s_rifle {53569}; // "Plasma Soldier's Rifle"
constexpr game::StrImm progs_sword_mdl {53587}; // "progs/sword.mdl"
constexpr game::StrImm progs_sword_mdl_melee {53588}; // "progs/sword.mdl#melee"
constexpr game::StrImm progs_v_dagger_mdl {53585}; // "progs/v_dagger.mdl"
constexpr game::StrImm progs_v_gruntgun_mdl_adv0 {53575}; // "progs/v_gruntgun.mdl#adv0"
constexpr game::StrImm progs_v_gruntgun_mdl_adv1 {53576}; // "progs/v_gruntgun.mdl#adv1"
constexpr game::StrImm progs_v_gruntgun_mdl_adv2 {53577}; // "progs/v_gruntgun.mdl#adv2"
constexpr game::StrImm progs_v_gruntgun_mdl_adv3 {53578}; // "progs/v_gruntgun.mdl#adv3"
constexpr game::StrImm progs_v_gruntgun_mdl_adv5 {53579}; // "progs/v_gruntgun.mdl#adv5"
constexpr game::StrImm progs_v_gruntgun_mdl_adv6 {53580}; // "progs/v_gruntgun.mdl#adv6"
constexpr game::StrImm progs_v_gruntgun_mdl_adv7 {53582}; // "progs/v_gruntgun.mdl#adv7"
constexpr game::StrImm progs_v_ksword_mdl {53589}; // "progs/v_ksword.mdl"
constexpr game::StrImm progs_v_spear_mdl {53586}; // "progs/v_spear.mdl"
constexpr game::StrImm progs_w_blueflail_mdl_melee {53598}; // "progs/w_blueflail.mdl#melee"
constexpr game::StrImm progs_w_dcrossbow_mdl_gun0 {53581}; // "progs/w_dcrossbow.mdl#gun0"
constexpr game::StrImm progs_w_dfurysword1_mdl_melee {53590}; // "progs/w_dfurysword1.mdl#melee"
constexpr game::StrImm progs_w_dguardsword_mdl_melee {53593}; // "progs/w_dguardsword.mdl#melee"
constexpr game::StrImm progs_w_dknightsword_mdl_melee {53591}; // "progs/w_dknightsword.mdl#melee"
constexpr game::StrImm progs_w_dprincesword_mdl_melee {53595}; // "progs/w_dprincesword.mdl#melee"
constexpr game::StrImm progs_w_judgesword_mdl_melee {53597}; // "progs/w_judgesword.mdl#melee"
constexpr game::StrImm progs_w_justicesword_mdl_melee {53596}; // "progs/w_justicesword.mdl#melee"
constexpr game::StrImm progs_w_ogreham_mdl_melee {53594}; // "progs/w_ogreham.mdl#melee"
constexpr game::StrImm progs_w_ogremac_mdl_melee {53599}; // "progs/w_ogremac.mdl#melee"
constexpr game::StrImm progs_w_zombiesword_mdl_melee {53592}; // "progs/w_zombiesword.mdl#melee"
constexpr game::StrImm pyro {53563}; // "pyro"
constexpr game::StrImm pyro_s_flamethrower {53572}; // "Pyro's Flamethrower"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm rocket_soldier_s_launcher {53567}; // "Rocket Soldier's Launcher"
constexpr game::StrImm spear {53601}; // "Spear"
constexpr game::StrImm vr_adgun_s_s {53566}; // "vr_adgun_%s_%s"
constexpr game::StrImm zombie_knight_s_sword {53604}; // "Zombie Knight's Sword"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ad_guns_defs.qc:15
float VR_IsADGun (float wid)
{
	const FnFrame frame (fnum::VR_IsADGun);
	// return wid >= WID_ADROCKET && wid <= WID_ADCROSSBOW;
	return (wid >= 20.0f) && (wid <= 28.0f);
}

// vr_ad_guns_defs.qc:22
float VR_ADGun_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Available);
	float t0;
	// return cvar_hget(cvarh_vr_ad_mounted) != 0;
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
	return t0;
}

// vr_ad_guns_defs.qc:28
game::Str VR_ADGun_Key (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Key);
	// if(wid == WID_ADROCKET)     { return "rocket"; }
	if (wid == 20.0f)
	{
		return qstr::rocket;
	}
	// if(wid == WID_ADGRENADE)    { return "grenade"; }
	if (wid == 21.0f)
	{
		return qstr::grenade;
	}
	// if(wid == WID_ADPLASMA)     { return "plasma"; }
	if (wid == 22.0f)
	{
		return qstr::plasma;
	}
	// if(wid == WID_ADDEFENDER)   { return "defender"; }
	if (wid == 23.0f)
	{
		return qstr::defender;
	}
	// if(wid == WID_ADCENTURION || wid == WID_ADELIMINATOR) { return "centurion"; } // (the eliminator's: VR_ADGun_LegacyIds)
	if ((wid == 25.0f) || (wid == 24.0f))
	{
		return qstr::centurion;
	}
	// if(wid == WID_ADPYRO)       { return "pyro"; }
	if (wid == 26.0f)
	{
		return qstr::pyro;
	}
	// if(wid == WID_ADCROSSBOW)   { return "crossbow"; }
	if (wid == 28.0f)
	{
		return qstr::crossbow;
	}
	// return "fumigator";
	return qstr::fumigator;
}

// vr_ad_guns_defs.qc:41
float VR_ADGun_Value (float wid, game::Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Value);
	// return cvar(sprintf("vr_adgun_%s_%s", VR_ADGun_Key(wid), what));
	return bi::cvar (bi::sprintf (qstr::vr_adgun_s_s, qc::VR_ADGun_Key (wid).bits (), what));
}

// vr_ad_guns_defs.qc:46
game::Str VR_ADGun_Name (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Name);
	// if(wid == WID_ADROCKET)     { return "Rocket Soldier's Launcher"; }
	if (wid == 20.0f)
	{
		return qstr::rocket_soldier_s_launcher;
	}
	// if(wid == WID_ADGRENADE)    { return "Grenade Soldier's Launcher"; }
	if (wid == 21.0f)
	{
		return qstr::grenade_soldier_s_launcher;
	}
	// if(wid == WID_ADPLASMA)     { return "Plasma Soldier's Rifle"; }
	if (wid == 22.0f)
	{
		return qstr::plasma_soldier_s_rifle;
	}
	// if(wid == WID_ADDEFENDER)   { return "Defender's Shotgun"; }
	if (wid == 23.0f)
	{
		return qstr::defender_s_shotgun;
	}
	// if(wid == WID_ADCENTURION || wid == WID_ADELIMINATOR) { return "Centurion's Plasma Gun"; }
	if ((wid == 25.0f) || (wid == 24.0f))
	{
		return qstr::centurion_s_plasma_gun;
	}
	// if(wid == WID_ADPYRO)       { return "Pyro's Flamethrower"; }
	if (wid == 26.0f)
	{
		return qstr::pyro_s_flamethrower;
	}
	// if(wid == WID_ADCROSSBOW)   { return "Crossbow Knight's Crossbow"; }
	if (wid == 28.0f)
	{
		return qstr::crossbow_knight_s_crossbow;
	}
	// return "Fumigator's Poison Sprayer";
	return qstr::fumigator_s_poison_sprayer;
}

// vr_ad_guns_defs.qc:62
game::Str VR_ADGun_Model (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Model);
	// if(wid == WID_ADROCKET)     { return "progs/v_gruntgun.mdl#adv0"; }
	if (wid == 20.0f)
	{
		return qstr::progs_v_gruntgun_mdl_adv0;
	}
	// if(wid == WID_ADGRENADE)    { return "progs/v_gruntgun.mdl#adv1"; }
	if (wid == 21.0f)
	{
		return qstr::progs_v_gruntgun_mdl_adv1;
	}
	// if(wid == WID_ADPLASMA)     { return "progs/v_gruntgun.mdl#adv2"; }
	if (wid == 22.0f)
	{
		return qstr::progs_v_gruntgun_mdl_adv2;
	}
	// if(wid == WID_ADDEFENDER)   { return "progs/v_gruntgun.mdl#adv3"; }
	if (wid == 23.0f)
	{
		return qstr::progs_v_gruntgun_mdl_adv3;
	}
	// if(wid == WID_ADCENTURION || wid == WID_ADELIMINATOR) { return "progs/v_gruntgun.mdl#adv5"; }
	if ((wid == 25.0f) || (wid == 24.0f))
	{
		return qstr::progs_v_gruntgun_mdl_adv5;
	}
	// if(wid == WID_ADPYRO)       { return "progs/v_gruntgun.mdl#adv6"; }
	if (wid == 26.0f)
	{
		return qstr::progs_v_gruntgun_mdl_adv6;
	}
	// if(wid == WID_ADCROSSBOW)   { return "progs/w_dcrossbow.mdl#gun0"; } // (AD's own, its gibs': turned to face +x, vr_adguns.cpp)
	if (wid == 28.0f)
	{
		return qstr::progs_w_dcrossbow_mdl_gun0;
	}
	// return "progs/v_gruntgun.mdl#adv7";
	return qstr::progs_v_gruntgun_mdl_adv7;
}

// vr_ad_guns_defs.qc:76
float VR_ADGun_ClipSize (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_ClipSize);
	// if(wid == WID_ADPYRO || wid == WID_ADFUMIGATOR)
	if ((wid == 26.0f) || (wid == 27.0f))
	{
		// return max(1, rint(VR_ADGun_Value(wid, "fuel")));
		return qbi::max_ (1.0f, qbi::rint (qc::VR_ADGun_Value (wid, qstr::fuel)));
	}
	// return max(1, rint(VR_ADGun_Value(wid, "ammo")));
	return qbi::max_ (1.0f, qbi::rint (qc::VR_ADGun_Value (wid, qstr::ammo)));
}

// vr_ad_guns_defs.qc:120
float VR_SwordKind_DamageMult (float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SwordKind_DamageMult);
	float ternary, t0;
	// return VR_ADMelee_Kind(xFlags) == VR_SWORDKIND_DAGGER ? cvar_hget(cvarh_vr_dagger_damage) : 1;
	F (OFS_RETURN) = qc::VR_ADMelee_Kind (xFlags);
	if (F (OFS_RETURN) == qk::VR_SWORDKIND_DAGGER)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_dagger_damage);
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
	const FnFrame frame (fnum::VR_ADMelee_Kind);
	// return floor((xFlags & QVR_WPNFLAG_SWORD_KIND) / QVR_WPNFLAG_SWORD_KIND_UNIT);
	return qbi::floor ((float)((int)xFlags & (int)qk::QVR_WPNFLAG_SWORD_KIND) / qk::QVR_WPNFLAG_SWORD_KIND_UNIT);
}

// vr_ad_guns_defs.qc:133
float VR_ADMelee_Flags (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Flags);
	// return xKind * QVR_WPNFLAG_SWORD_KIND_UNIT;
	return xKind * qk::QVR_WPNFLAG_SWORD_KIND_UNIT;
}

// vr_ad_guns_defs.qc:139
float VR_ADMelee_Flail (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Flail);
	// return xKind == VR_ADMELEE_FLAIL;
	return xKind == qk::VR_ADMELEE_FLAIL;
}

// vr_ad_guns_defs.qc:146
float VR_ADMelee_Heavy (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Heavy);
	float t0;
	// return xKind == VR_ADMELEE_HAMMER || xKind == VR_ADMELEE_MACE || xKind == VR_ADMELEE_PHANTOM;
	t0 = (xKind == qk::VR_ADMELEE_HAMMER) || (xKind == qk::VR_ADMELEE_MACE);
	return t0 || (xKind == qk::VR_ADMELEE_PHANTOM);
}

// vr_ad_guns_defs.qc:153
float VR_ADMelee_Blunt (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Blunt);
	// return xKind == VR_ADMELEE_HAMMER || xKind == VR_ADMELEE_MACE;
	return (xKind == qk::VR_ADMELEE_HAMMER) || (xKind == qk::VR_ADMELEE_MACE);
}

// vr_ad_guns_defs.qc:161
float VR_ADMelee_Holsterable (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Holsterable);
	float t0;
	// return xKind != VR_ADMELEE_HAMMER && xKind != VR_ADMELEE_MACE && xKind != VR_ADMELEE_PHANTOM &&
	t0 = (xKind != qk::VR_ADMELEE_HAMMER) && (xKind != qk::VR_ADMELEE_MACE);
	t0 = t0 && (xKind != qk::VR_ADMELEE_PHANTOM);
	// xKind != VR_ADMELEE_JUDGE && xKind != VR_ADMELEE_FLAIL;
	t0 = t0 && (xKind != qk::VR_ADMELEE_JUDGE);
	return t0 && (xKind != qk::VR_ADMELEE_FLAIL);
}

// vr_ad_guns_defs.qc:169
game::Str VR_ADMelee_Model (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Model);
	float t0;
	int ternary;
	// if(xKind == VR_SWORDKIND_DAGGER)
	if (xKind == qk::VR_SWORDKIND_DAGGER)
	{
		// return "progs/v_dagger.mdl"; // (Quake VR's own: every campaign)
		return qstr::progs_v_dagger_mdl;
	}
	// if(xKind == VR_SWORDKIND_SPEAR)
	if (xKind == qk::VR_SWORDKIND_SPEAR)
	{
		// return "progs/v_spear.mdl"; // (Quake VR's own: every campaign)
		return qstr::progs_v_spear_mdl;
	}
	// if(xKind == VR_ADMELEE_PHANTOM)
	if (xKind == qk::VR_ADMELEE_PHANTOM)
	{
		// return VR_Has("progs/sword.mdl") ? "progs/sword.mdl#melee" : "progs/v_ksword.mdl";
		t0 = qc::VR_Has (qstr::progs_sword_mdl) != 0.0f;
		if (QI (t0))
		{
			ternary = qstr::progs_sword_mdl_melee.id ();
			return game::Str (ternary);
		}
		ternary = qstr::progs_v_ksword_mdl.id ();
		return game::Str (ternary);
	}
	// if(!cvar_hget(cvarh_vr_ad_mounted))
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
	if (!QI (t0))
	{
		// return "progs/v_ksword.mdl";
		return qstr::progs_v_ksword_mdl;
	}
	// if(xKind == VR_ADMELEE_FURY)     { return "progs/w_dfurysword1.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_FURY)
	{
		return qstr::progs_w_dfurysword1_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_DKNIGHT)  { return "progs/w_dknightsword.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_DKNIGHT)
	{
		return qstr::progs_w_dknightsword_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_ZKNIGHT)  { return "progs/w_zombiesword.mdl#melee"; }
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::progs_w_zombiesword_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_DGUARD)   { return "progs/w_dguardsword.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_DGUARD)
	{
		return qstr::progs_w_dguardsword_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_HAMMER)   { return "progs/w_ogreham.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_HAMMER)
	{
		return qstr::progs_w_ogreham_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_DPRINCE)  { return "progs/w_dprincesword.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_DPRINCE)
	{
		return qstr::progs_w_dprincesword_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_JUSTICE)  { return "progs/w_justicesword.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_JUSTICE)
	{
		return qstr::progs_w_justicesword_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_JUDGE)    { return "progs/w_judgesword.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_JUDGE)
	{
		return qstr::progs_w_judgesword_mdl_melee;
	}
	// if(xKind == VR_ADMELEE_FLAIL)    { return "progs/w_blueflail.mdl#melee"; }
	if (xKind == qk::VR_ADMELEE_FLAIL)
	{
		return qstr::progs_w_blueflail_mdl_melee;
	}
	// return "progs/w_ogremac.mdl#melee";
	return qstr::progs_w_ogremac_mdl_melee;
}

// vr_ad_guns_defs.qc:199
game::Str VR_ADMelee_Name (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_Name);
	// if(xKind == VR_SWORDKIND_DAGGER) { return "Dagger"; }
	if (xKind == qk::VR_SWORDKIND_DAGGER)
	{
		return qstr::dagger;
	}
	// if(xKind == VR_SWORDKIND_SPEAR)  { return "Spear"; }
	if (xKind == qk::VR_SWORDKIND_SPEAR)
	{
		return qstr::spear;
	}
	// if(xKind == VR_ADMELEE_FURY)     { return "Death Fury's Sword"; }
	if (xKind == qk::VR_ADMELEE_FURY)
	{
		return qstr::death_fury_s_sword;
	}
	// if(xKind == VR_ADMELEE_DKNIGHT)  { return "Death Knight's Sword"; }
	if (xKind == qk::VR_ADMELEE_DKNIGHT)
	{
		return qstr::death_knight_s_sword;
	}
	// if(xKind == VR_ADMELEE_ZKNIGHT)  { return "Zombie Knight's Sword"; }
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::zombie_knight_s_sword;
	}
	// if(xKind == VR_ADMELEE_DGUARD)   { return "Death Guard's Sword"; }
	if (xKind == qk::VR_ADMELEE_DGUARD)
	{
		return qstr::death_guard_s_sword;
	}
	// if(xKind == VR_ADMELEE_HAMMER)   { return "Hunter Ogre's Hammer"; }
	if (xKind == qk::VR_ADMELEE_HAMMER)
	{
		return qstr::hunter_ogre_s_hammer;
	}
	// if(xKind == VR_ADMELEE_PHANTOM)  { return "Phantom Sword"; }
	if (xKind == qk::VR_ADMELEE_PHANTOM)
	{
		return qstr::phantom_sword;
	}
	// if(xKind == VR_ADMELEE_DPRINCE)  { return "Dark Prince's Sword"; }
	if (xKind == qk::VR_ADMELEE_DPRINCE)
	{
		return qstr::dark_prince_s_sword;
	}
	// if(xKind == VR_ADMELEE_JUSTICE)  { return "Justice Knight's Sword"; }
	if (xKind == qk::VR_ADMELEE_JUSTICE)
	{
		return qstr::justice_knight_s_sword;
	}
	// if(xKind == VR_ADMELEE_JUDGE)    { return "Judicator's Sword"; }
	if (xKind == qk::VR_ADMELEE_JUDGE)
	{
		return qstr::judicator_s_sword;
	}
	// if(xKind == VR_ADMELEE_FLAIL)    { return "Death Sergeant's Flail"; }
	if (xKind == qk::VR_ADMELEE_FLAIL)
	{
		return qstr::death_sergeant_s_flail;
	}
	// return "Hunter Ogre's Mace";
	return qstr::hunter_ogre_s_mace;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_IsADGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_IsADGun (F (OFS_PARM0));
}
void VR_ADGun_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_Available ();
}
void VR_ADGun_Key ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ADGun_Key (F (OFS_PARM0)).id ();
}
void VR_ADGun_Value ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_Value (F (OFS_PARM0), game::Str (I (OFS_PARM1)));
}
void VR_ADGun_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ADGun_Name (F (OFS_PARM0)).id ();
}
void VR_ADGun_Model ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ADGun_Model (F (OFS_PARM0)).id ();
}
void VR_ADGun_ClipSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_ClipSize (F (OFS_PARM0));
}
void VR_SwordKind_DamageMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SwordKind_DamageMult (F (OFS_PARM0));
}
void VR_ADMelee_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADMelee_Kind (F (OFS_PARM0));
}
void VR_ADMelee_Flags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADMelee_Flags (F (OFS_PARM0));
}
void VR_ADMelee_Flail ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADMelee_Flail (F (OFS_PARM0));
}
void VR_ADMelee_Heavy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADMelee_Heavy (F (OFS_PARM0));
}
void VR_ADMelee_Blunt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADMelee_Blunt (F (OFS_PARM0));
}
void VR_ADMelee_Holsterable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADMelee_Holsterable (F (OFS_PARM0));
}
void VR_ADMelee_Model ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ADMelee_Model (F (OFS_PARM0)).id ();
}
void VR_ADMelee_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ADMelee_Name (F (OFS_PARM0)).id ();
}
} // namespace qct
