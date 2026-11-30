// vr_humrepl.cpp -- the game code of QuakeC's vr_humrepl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int vr_agr = 975;
constexpr int vr_hum_variant = 982;
constexpr int weapon = 50;
constexpr int weaponflags = 124;
constexpr int weapon2 = 125;
constexpr int weaponflags2 = 128;
constexpr int health = 48;
constexpr int max_health = 79;
constexpr int vr_hum_look = 981;
} // namespace fld
namespace qb
{
} // namespace qb
} // namespace

namespace qc
{

// vr_humrepl.qc:40
float VR_HUM_Row (float v)
{
	QCPP_ENTERF(20517, 2);
	float ternary;
	// if(v == VR_HUM_V_CROSSBOW) { return VR_AM_DCROSSBOW; } // (adknights: in its own look; without AD's data the knight)
	if (v == G->FL_CLIENT_)
	{
		return QRET(G->AID_LAVA_NAILS_);
	}
	// if(v == VR_HUM_V_DGUARD)   { return VR_AM_DGUARD; }
	if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QRET(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// return v >= VR_HUM_V_DEFENDER ? VR_AM_ENFORCER : VR_AM_GRUNT;
	if (v >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		ternary = G->TRUE_;
		return QRET(ternary);
	}
	ternary = G->cVR_OffHand;
	return QRET(ternary);
}

// vr_humrepl.qc:48
float VR_HUM_Weapon (float v)
{
	QCPP_ENTERF(20518, 2);
	// if(v == VR_HUM_V_ROCKET)     { return WID_ADROCKET; }
	if (v == G->TRUE_)
	{
		return QRET(20.0f);
	}
	// if(v == VR_HUM_V_GRENADE)    { return WID_ADGRENADE; }
	if (v == G->VR_ATT_DAGGER_)
	{
		return QRET(21.0f);
	}
	// if(v == VR_HUM_V_PLASMA)     { return WID_ADPLASMA; }
	if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(22.0f);
	}
	// if(v == VR_HUM_V_DEFENDER)   { return WID_ADDEFENDER; }
	if (v == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(23.0f);
	}
	// if(v == VR_HUM_V_ELIMINATOR) { return WID_ADCENTURION; }
	if (v == G->AID_LAVA_NAILS_)
	{
		return QRET(25.0f);
	}
	// if(v == VR_HUM_V_PYRO)       { return WID_ADPYRO; }
	if (v == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(26.0f);
	}
	// if(v == VR_HUM_V_FUMIGATOR)  { return WID_ADFUMIGATOR; }
	if (v == G->AID_PLASMA_)
	{
		return QRET(27.0f);
	}
	// if(v == VR_HUM_V_DGUARD)     { return WID_SWORD; } // (the Death Guard's Sword: VR_HUM_Replace's flags)
	if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QRET(13.0f);
	}
	// return WID_ADCROSSBOW;
	return QRET(28.0f);
}

// vr_humrepl.qc:63
float VR_HUM_Health (float v)
{
	QCPP_ENTERF(20519, 2);
	// if(v == VR_HUM_V_ROCKET)     { return 45; }
	if (v == G->TRUE_)
	{
		return QRET(45.0f);
	}
	// if(v == VR_HUM_V_GRENADE)    { return 60; }
	if (v == G->VR_ATT_DAGGER_)
	{
		return QRET(60.0f);
	}
	// if(v == VR_HUM_V_PLASMA)     { return 75; }
	if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(75.0f);
	}
	// if(v == VR_HUM_V_ELIMINATOR) { return 120; }
	if (v == G->AID_LAVA_NAILS_)
	{
		return QRET(120.0f);
	}
	// if(v == VR_HUM_V_CROSSBOW)   { return 75; }
	if (v == G->FL_CLIENT_)
	{
		return QRET(75.0f);
	}
	// if(v == VR_HUM_V_DGUARD)     { return 30; } // (ad_mon_dguard.qc)
	if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QRET(30.0f);
	}
	// return 100; // (the defender, the pyro, the fumigator)
	return QRET(100.0f);
}

// vr_humrepl.qc:74
int VR_HUM_ClassName (float v)
{
	QCPP_ENTERF(20520, 2);
	// if(v == VR_HUM_V_ROCKET)     { return "monster_army_rocket"; }
	if (v == G->TRUE_)
	{
		return QRET(QSTR(57089, "monster_army_rocket"));
	}
	// if(v == VR_HUM_V_GRENADE)    { return "monster_army_grenade"; }
	if (v == G->VR_ATT_DAGGER_)
	{
		return QRET(QSTR(57085, "monster_army_grenade"));
	}
	// if(v == VR_HUM_V_PLASMA)     { return "monster_army_plasma"; }
	if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(QSTR(57090, "monster_army_plasma"));
	}
	// if(v == VR_HUM_V_DEFENDER)   { return "monster_defender"; }
	if (v == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(QSTR(57086, "monster_defender"));
	}
	// if(v == VR_HUM_V_ELIMINATOR) { return "monster_eliminator"; }
	if (v == G->AID_LAVA_NAILS_)
	{
		return QRET(QSTR(57091, "monster_eliminator"));
	}
	// if(v == VR_HUM_V_PYRO)       { return "monster_pyro"; }
	if (v == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(QSTR(57092, "monster_pyro"));
	}
	// if(v == VR_HUM_V_FUMIGATOR)  { return "monster_fumigator"; }
	if (v == G->AID_PLASMA_)
	{
		return QRET(QSTR(57115, "monster_fumigator"));
	}
	// if(v == VR_HUM_V_DGUARD)     { return "monster_dguard"; }
	if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return QRET(QSTR(57079, "monster_dguard"));
	}
	// return "monster_dcrossbow";
	return QRET(QSTR(57078, "monster_dcrossbow"));
}

// vr_humrepl.qc:90
float VR_HUM_On (float v)
{
	QCPP_ENTERF(20521, 2);
	float t1 = F(87669); // (read before written on a path: the VM's slot)
	float t0;
	// if(!cvar_hget(cvarh_vr_agrunt_repl_variants) || !cvar_hget(cvarh_vr_agrunt_repl) || !VR_AGR_InScope())
	t0 = !qbi::cvar_hget(G->cvarh_vr_agrunt_repl_variants);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_agrunt_repl);
	}
	if ((t0 || t1) || !qc::VR_AGR_InScope())
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(v == VR_HUM_V_CROSSBOW && !cvar_hget(cvarh_vr_agrunt_repl_crossbow))
	if (v == G->FL_CLIENT_ && !qbi::cvar_hget(G->cvarh_vr_agrunt_repl_crossbow))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(v == VR_HUM_V_DGUARD && !cvar_hget(cvarh_vr_agrunt_repl_dguard))
	if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_ && !qbi::cvar_hget(G->cvarh_vr_agrunt_repl_dguard))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return !VR_AKN_IsKnight(VR_HUM_Row(v)) || cvar_hget(cvarh_vr_agknight);
	t0 = !qc::VR_AKN_IsKnight(qc::VR_HUM_Row(v));
	if (!QI(t0))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agknight);
	}
	return QRET(t0 || F(OFS_RETURN));
}

// vr_humrepl.qc:109
float VR_HUM_Replace (float v)
{
	QCPP_ENTERF(20522, 10);
	float kind, hp, ternary, ternary_77503, t0, t1;
	int me;
	// if(vr_am_spawning || vr_agr_hold > 0 || self.vr_mg3_infected || v < 1 || v >= VR_HUM_V_COUNT || !VR_HUM_On(v))
	t0 = (G->vr_am_spawning || (G->vr_agr_hold > 0.0f)) || E(G->self)->vr_mg3_infected;
	t0 = t0 || (v < 1.0f);
	t1 = v >= G->MOVETYPE_BOUNCE_;
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !qc::VR_HUM_On(v);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float kind = VR_HUM_Row(v);
	kind = qc::VR_HUM_Row(v);
	// float hp = self.health > 0 ? self.health : VR_HUM_Health(v); // (the map's "health", as AD reads it)
	if (E(G->self)->health > 0.0f)
	{
		ternary = E(G->self)->health;
	}
	else
	{
		ternary = qc::VR_HUM_Health(v);
	}
	hp = ternary;
	// VR_AM_Row(kind);
	qc::VR_AM_Row(kind);
	// self.classname = vr_am_classname; // (its row's monster from now on: monster_army, monster_enforcer, monster_knight)
	QSETI(G->self, fld::classname, 689795, G->vr_am_classname);
	// self.vr_agr = 1;                  // (a replacement: its map's trigger-spawn keys kept, VR_AM_Spawn)
	QSETF(G->self, fld::vr_agr, 689797, 1.0f);
	// self.vr_hum_variant = v;
	QSETF(G->self, fld::vr_hum_variant, 689799, v);
	// self.weapon = VR_HUM_Weapon(v);
	F(OFS_RETURN) = qc::VR_HUM_Weapon(v);
	QSETF(G->self, fld::weapon, 689803, F(OFS_RETURN));
	// self.weaponflags = v == VR_HUM_V_DGUARD ? VR_ADMelee_Flags(VR_ADMELEE_DGUARD) : 0;
	if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		t0 = qc::VR_ADMelee_Flags(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		ternary_77503 = t0;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	QSETF(G->self, fld::weaponflags, 689813, ternary_77503);
	// self.weapon2 = 0;
	QSETF(G->self, fld::weapon2, 689815, 0.0f);
	// self.weaponflags2 = 0;
	QSETF(G->self, fld::weaponflags2, 689817, 0.0f);
	// entity me = self;
	me = G->self;
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn(kind);
	// if(me.vr_ag)
	if (E(me)->vr_ag != 0.0f)
	{
		// me.health = hp;
		QSETF(me, fld::health, 689825, hp);
		// if(me.max_health > 0)
		if (E(me)->max_health > 0.0f)
		{
			// me.max_health = hp;
			QSETF(me, fld::max_health, 689830, hp);
		}
		// vr_hum_made = vr_hum_made + 1;
		G->vr_hum_made = G->vr_hum_made + 1.0f;
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_humrepl.qc:140
float VR_HUM_Category (int e, float wid, float fl)
{
	QCPP_ENTERF(20523, 2);
	float c;
	int ternary;
	bool t0, t1;
	// if(wid < 0)
	if (wid < 0.0f)
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(wid == WID_LIGHTNING || wid == WID_LASER_CANNON || wid == WID_MJOLNIR || wid == WID_ADPLASMA ||
	t0 = (wid == 11.0f) || (wid == 12.0f);
	t0 = t0 || (wid == 3.0f);
	t0 = t0 || (wid == 22.0f);
	// wid == WID_ADCENTURION || wid == WID_ADELIMINATOR || wid == WID_ENFRIFLE)
	t0 = t0 || (wid == 25.0f);
	t0 = t0 || (wid == 24.0f);
	t1 = wid == 16.0f;
	if (t0 || t1)
	{
		// return VR_HUM_CAT_ENERGY;
		return QRET(G->VR_ATT_DAGGER_);
	}
	// if(VR_AKN_IsKnight(e.vr_ag_kind) ? wid == WID_SWORD && VR_ADMelee_Kind(fl) == 0 : wid == VR_AGR_NativeOf(e.vr_ag_kind))
	t0 = qc::VR_AKN_IsKnight(E(e)->vr_ag_kind) != 0.0f;
	if (t0)
	{
		t0 = wid == 13.0f;
		if (t0)
		{
			t1 = qc::VR_ADMelee_Kind(fl) == 0.0f;
		}
		ternary = QI(t0 && t1);
	}
	else
	{
		ternary = QI(wid == qc::VR_AGR_NativeOf(E(e)->vr_ag_kind));
	}
	if (ternary)
	{
		// return VR_HUM_CAT_OWN;
		return QRET(G->FL_CLIENT_);
	}
	// if(wid == WID_ROCKET_LAUNCHER || wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADROCKET ||
	t0 = (wid == 10.0f) || (wid == 8.0f);
	t0 = t0 || (wid == 9.0f);
	t0 = t0 || (wid == 20.0f);
	// wid == WID_ADGRENADE)
	if (t0 || (wid == 21.0f))
	{
		// return VR_HUM_CAT_EXPLOSIVE;
		return QRET(G->TRUE_);
	}
	// if(wid == WID_ADPYRO || wid == WID_FLAREGUN)
	if ((wid == 26.0f) || (wid == 30.0f))
	{
		// return VR_HUM_CAT_FLAME;
		return QRET(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// if(wid == WID_ADFUMIGATOR)
	if (wid == 27.0f)
	{
		// return VR_HUM_CAT_POISON;
		return QRET(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if(wid == WID_NAILGUN || wid == WID_SUPER_NAILGUN || wid == WID_NAILPISTOL)
	t0 = (wid == 6.0f) || (wid == 7.0f);
	if (t0 || (wid == 29.0f))
	{
		// return VR_HUM_CAT_NAILS;
		return QRET(G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class(wid);
	// if(c == VR_AG_CLASS_MELEE || c == VR_AG_CLASS_FISTS)
	if ((c == 1.0f) || (c == 0.0f))
	{
		// return VR_HUM_CAT_MELEE;
		return QRET(G->AID_PLASMA_);
	}
	// return VR_HUM_CAT_SHELLS; // (the shotguns, the grunt's rifle, the defender's, the revolver, the crossbow)
	return QRET(G->AID_LAVA_NAILS_);
}

// vr_humrepl.qc:184
void VR_HUM_Look (int e)
{
	QCPP_ENTERF(20524, 2);
	float t1 = F(87669); // (read before written on a path: the VM's slot)
	float c1, ternary, c2, ternary_77503, c, ternary_77505;
	int t0;
	// float c1 = e.vr_ag_prop ? VR_HUM_Category(e, e.vr_ag_wid, e.vr_ag_wflags) : 0;
	if (E(e)->vr_ag_prop)
	{
		t0 = QI(qc::VR_HUM_Category(e, E(e)->vr_ag_wid, E(e)->vr_ag_wflags));
		ternary = QF(t0);
	}
	else
	{
		ternary = 0.0f;
	}
	c1 = ternary;
	// float c2 = e.vr_ag_prop2 ? VR_HUM_Category(e, e.vr_ag_wid2, e.vr_ag_wflags2) : 0;
	if (E(e)->vr_ag_prop2)
	{
		t0 = QI(qc::VR_HUM_Category(e, E(e)->vr_ag_wid2, E(e)->vr_ag_wflags2));
		ternary_77503 = QF(t0);
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	c2 = ternary_77503;
	// float c = c1;
	c = c1;
	// if(c == 0 || (c == VR_HUM_CAT_MELEE && c2 != 0 && c2 != VR_HUM_CAT_MELEE))
	t0 = QI(c == 0.0f);
	if (!t0)
	{
		t1 = (c == G->AID_PLASMA_) && (c2 != 0.0f);
		t1 = t1 && (c2 != G->AID_PLASMA_);
	}
	if (QF(t0) || t1)
	{
		// c = c2;
		c = c2;
	}
	// e.vr_hum_look = (c > 0 && e.vr_ag_kind < VR_AM_DGUARD) ? e.vr_ag_kind * 16 + c : 0; // (AD's armed knights: AD's skins as they are)
	t0 = QI(c > 0.0f);
	if (t0)
	{
		t1 = E(e)->vr_ag_kind < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (QF(t0) && t1)
	{
		ternary_77505 = (E(e)->vr_ag_kind * 16.0f) + c;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	QSETF(e, fld::vr_hum_look, 689947, ternary_77505);
	// VR_Attr_Look(e); // (an elite's bit kept: vr_attrs.qc)
	qc::VR_Attr_Look(e);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HUM_Row ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUM_Row (F(OFS_PARM0));
}
void VR_HUM_Weapon ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUM_Weapon (F(OFS_PARM0));
}
void VR_HUM_Health ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUM_Health (F(OFS_PARM0));
}
void VR_HUM_ClassName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_HUM_ClassName (F(OFS_PARM0));
}
void VR_HUM_On ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUM_On (F(OFS_PARM0));
}
void VR_HUM_Replace ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUM_Replace (F(OFS_PARM0));
}
void VR_HUM_Category ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HUM_Category (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_HUM_Look ()
{
	float *const qg = qcvm->globals;
	qc::VR_HUM_Look (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
