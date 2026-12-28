// vr_humrepl.cpp -- the game code of QuakeC's vr_humrepl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_consts.h"
#include "vr_armedkinds.h"
#include "vr_ogrevariants.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_humrepl.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/cvars/vr_cvars_misc_a.hpp"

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
constexpr int VR_HUM_Row = 20517;
constexpr int VR_HUM_Weapon = 20518;
constexpr int VR_HUM_Health = 20519;
constexpr int VR_HUM_ClassName = 20520;
constexpr int VR_HUM_On = 20521;
constexpr int VR_HUM_Replace = 20522;
constexpr int VR_HUM_Category = 20523;
constexpr int VR_HUM_Look = 20524;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_army_grenade {57085}; // "monster_army_grenade"
constexpr game::StrImm monster_army_plasma {57090}; // "monster_army_plasma"
constexpr game::StrImm monster_army_rocket {57089}; // "monster_army_rocket"
constexpr game::StrImm monster_dcrossbow {57078}; // "monster_dcrossbow"
constexpr game::StrImm monster_defender {57086}; // "monster_defender"
constexpr game::StrImm monster_dguard {57079}; // "monster_dguard"
constexpr game::StrImm monster_eliminator {57091}; // "monster_eliminator"
constexpr game::StrImm monster_fumigator {57115}; // "monster_fumigator"
constexpr game::StrImm monster_pyro {57092}; // "monster_pyro"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;

// The add-ons' ogres (vr_ogrevariants.h).
constexpr int hammerCode = 115; // (VR_AG_CODE_ADMELEE + VR_ADMELEE_HAMMER, + VR_ADMELEE_MACE)
constexpr int maceCode = 116;
// clang-format off
constexpr armed::OgreVariant ogres[] = {
    {armed::ogreCleaver,  "monster_hogre",         WID_AXE,           0,                    true,  200.0f, 2.0f, " was blown up by an Ogre Hunter\n"},
    {armed::ogreHammer,   "monster_hogreham",      hammerCode,        0,                    false, 300.0f, 4.0f, " was pulverized by a Hammer Ogre\n"},
    {armed::ogreMace,     "monster_hogremac",      maceCode,          0,                    false, 200.0f, 2.0f, " was smashed by a Mace Ogre\n"},
    {armed::ogreFlak,     "monster_ogre_flak",     WID_SUPER_NAILGUN, 0,                    false, 200.0f, 2.0f, ""},
    {armed::ogreAd,       "monster_ogre",          WID_CHAINSAW,      WID_GRENADE_LAUNCHER, false, 200.0f, 2.0f, ""},
    {armed::ogreMarksman, "monster_ogre_marksman", WID_CHAINSAW,      WID_GRENADE_LAUNCHER, false, 0.0f,   2.0f, ""},
    {armed::ogreRocket,   "monster_ogre_rocket",   WID_CHAINSAW,      WID_ROCKET_LAUNCHER,  false, 0.0f,   2.0f, ""}, // (its line: .vr_mg3_mon's)
    {armed::ogreBoss,     "monster_ogre",          WID_CHAINSAW,      WID_GRENADE_LAUNCHER, false, 0.0f,   2.0f, ""},
};
// clang-format on
constexpr int adToughFlag = 4; // AD's ogres' spawnflag: the green or metal skin (not the armed ogre's), more health
constexpr float adToughHealth = 50.0f;
constexpr int triggerSpawnFlags = 49152; // SPAWNFLAG_TRIGGER_SPAWN, SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE
} // namespace

const armed::OgreVariant* armed::ogreVariant (float v)
{
	for (const OgreVariant& o : ogres)
	{
		if (o.variant == v)
		{
			return &o;
		}
	}
	return nullptr;
}

namespace qc
{

// vr_humrepl.qc:40
float VR_HUM_Row (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Row);
	float ternary;
	if (armed::ogreVariant (v))
	{
		return armed::ogre;
	}
	// if(v == VR_HUM_V_CROSSBOW) { return VR_AM_DCROSSBOW; } // (adknights: in its own look; without AD's data the knight)
	if (v == qk::VR_HUM_V_CROSSBOW)
	{
		return qk::VR_AM_DCROSSBOW;
	}
	// if(v == VR_HUM_V_DGUARD)   { return VR_AM_DGUARD; }
	if (v == qk::VR_HUM_V_DGUARD)
	{
		return qk::VR_AM_DGUARD;
	}
	// return v >= VR_HUM_V_DEFENDER ? VR_AM_ENFORCER : VR_AM_GRUNT;
	if (v >= qk::VR_HUM_V_DEFENDER)
	{
		ternary = qk::VR_AM_ENFORCER;
		return ternary;
	}
	ternary = qk::VR_AM_GRUNT;
	return ternary;
}

// vr_humrepl.qc:48
float VR_HUM_Weapon (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Weapon);
	if (const armed::OgreVariant* const o = armed::ogreVariant (v))
	{
		return static_cast<float> (o->code);
	}
	// if(v == VR_HUM_V_ROCKET)     { return WID_ADROCKET; }
	if (v == qk::VR_HUM_V_ROCKET)
	{
		return 20.0f;
	}
	// if(v == VR_HUM_V_GRENADE)    { return WID_ADGRENADE; }
	if (v == qk::VR_HUM_V_GRENADE)
	{
		return 21.0f;
	}
	// if(v == VR_HUM_V_PLASMA)     { return WID_ADPLASMA; }
	if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return 22.0f;
	}
	// if(v == VR_HUM_V_DEFENDER)   { return WID_ADDEFENDER; }
	if (v == qk::VR_HUM_V_DEFENDER)
	{
		return 23.0f;
	}
	// if(v == VR_HUM_V_ELIMINATOR) { return WID_ADCENTURION; }
	if (v == qk::VR_HUM_V_ELIMINATOR)
	{
		return 25.0f;
	}
	// if(v == VR_HUM_V_PYRO)       { return WID_ADPYRO; }
	if (v == qk::VR_HUM_V_PYRO)
	{
		return 26.0f;
	}
	// if(v == VR_HUM_V_FUMIGATOR)  { return WID_ADFUMIGATOR; }
	if (v == qk::VR_HUM_V_FUMIGATOR)
	{
		return 27.0f;
	}
	// if(v == VR_HUM_V_DGUARD)     { return WID_SWORD; } // (the Death Guard's Sword: VR_HUM_Replace's flags)
	if (v == qk::VR_HUM_V_DGUARD)
	{
		return 13.0f;
	}
	// return WID_ADCROSSBOW;
	return 28.0f;
}

// vr_humrepl.qc:63
float VR_HUM_Health (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Health);
	if (const armed::OgreVariant* const o = armed::ogreVariant (v))
	{
		return o->health;
	}
	// if(v == VR_HUM_V_ROCKET)     { return 45; }
	if (v == qk::VR_HUM_V_ROCKET)
	{
		return 45.0f;
	}
	// if(v == VR_HUM_V_GRENADE)    { return 60; }
	if (v == qk::VR_HUM_V_GRENADE)
	{
		return 60.0f;
	}
	// if(v == VR_HUM_V_PLASMA)     { return 75; }
	if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return 75.0f;
	}
	// if(v == VR_HUM_V_ELIMINATOR) { return 120; }
	if (v == qk::VR_HUM_V_ELIMINATOR)
	{
		return 120.0f;
	}
	// if(v == VR_HUM_V_CROSSBOW)   { return 75; }
	if (v == qk::VR_HUM_V_CROSSBOW)
	{
		return 75.0f;
	}
	// if(v == VR_HUM_V_DGUARD)     { return 30; } // (ad_mon_dguard.qc)
	if (v == qk::VR_HUM_V_DGUARD)
	{
		return 30.0f;
	}
	// return 100; // (the defender, the pyro, the fumigator)
	return 100.0f;
}

// vr_humrepl.qc:74
game::Str VR_HUM_ClassName (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_ClassName);
	if (const armed::OgreVariant* const o = armed::ogreVariant (v))
	{
		return game::Str::engine (o->classname);
	}
	// if(v == VR_HUM_V_ROCKET)     { return "monster_army_rocket"; }
	if (v == qk::VR_HUM_V_ROCKET)
	{
		return qstr::monster_army_rocket;
	}
	// if(v == VR_HUM_V_GRENADE)    { return "monster_army_grenade"; }
	if (v == qk::VR_HUM_V_GRENADE)
	{
		return qstr::monster_army_grenade;
	}
	// if(v == VR_HUM_V_PLASMA)     { return "monster_army_plasma"; }
	if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::monster_army_plasma;
	}
	// if(v == VR_HUM_V_DEFENDER)   { return "monster_defender"; }
	if (v == qk::VR_HUM_V_DEFENDER)
	{
		return qstr::monster_defender;
	}
	// if(v == VR_HUM_V_ELIMINATOR) { return "monster_eliminator"; }
	if (v == qk::VR_HUM_V_ELIMINATOR)
	{
		return qstr::monster_eliminator;
	}
	// if(v == VR_HUM_V_PYRO)       { return "monster_pyro"; }
	if (v == qk::VR_HUM_V_PYRO)
	{
		return qstr::monster_pyro;
	}
	// if(v == VR_HUM_V_FUMIGATOR)  { return "monster_fumigator"; }
	if (v == qk::VR_HUM_V_FUMIGATOR)
	{
		return qstr::monster_fumigator;
	}
	// if(v == VR_HUM_V_DGUARD)     { return "monster_dguard"; }
	if (v == qk::VR_HUM_V_DGUARD)
	{
		return qstr::monster_dguard;
	}
	// return "monster_dcrossbow";
	return qstr::monster_dcrossbow;
}

// vr_humrepl.qc:90
float VR_HUM_On (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_On);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	if (armed::ogreVariant (v))
	{
		return qvr::vr_agogre.value != 0.0f && qc::VR_AGR_InScope () != 0.0f ? 1.0f : 0.0f;
	}
	// if(!cvar_hget(cvarh_vr_agrunt_repl_variants) || !cvar_hget(cvarh_vr_agrunt_repl) || !VR_AGR_InScope())
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_repl_variants);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_agrunt_repl);
	}
	if ((t0 || t1) || !qc::VR_AGR_InScope ())
	{
		// return FALSE;
		return 0.0f;
	}
	// if(v == VR_HUM_V_CROSSBOW && !cvar_hget(cvarh_vr_agrunt_repl_crossbow))
	if (v == qk::VR_HUM_V_CROSSBOW && !qbi::cvar_hget (G->cvarh_vr_agrunt_repl_crossbow))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(v == VR_HUM_V_DGUARD && !cvar_hget(cvarh_vr_agrunt_repl_dguard))
	if (v == qk::VR_HUM_V_DGUARD && !qbi::cvar_hget (G->cvarh_vr_agrunt_repl_dguard))
	{
		// return FALSE;
		return 0.0f;
	}
	// return !VR_AKN_IsKnight(VR_HUM_Row(v)) || cvar_hget(cvarh_vr_agknight);
	t0 = !qc::VR_AKN_IsKnight (qc::VR_HUM_Row (v));
	if (!QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agknight);
	}
	return t0 || F (OFS_RETURN);
}

// vr_humrepl.qc:109
float VR_HUM_Replace (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Replace);
	float kind, hp, ternary, ternary_77503, t0, t1;
	int me;
	const armed::OgreVariant* const ogre = armed::ogreVariant (v);
	// if(vr_am_spawning || vr_agr_hold > 0 || self.vr_mg3_infected || v < 1 || v >= VR_HUM_V_COUNT || !VR_HUM_On(v))
	t0 = (G->vr_am_spawning || (G->vr_agr_hold > 0.0f)) || E (G->self)->vr_mg3_infected;
	t0 = t0 || (v < 1.0f);
	t1 = v >= qk::VR_HUM_V_COUNT && !ogre;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_HUM_On (v);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	if (ogre && !qc::VR_OtherFlags () && (static_cast<int> (E (G->self)->spawnflags) & triggerSpawnFlags) != 0)
	{
		return 0.0f; // (a trigger's copies: their maker keeps its own spawn, as VR_AKN_Replace's)
	}
	// float kind = VR_HUM_Row(v);
	kind = qc::VR_HUM_Row (v);
	// float hp = self.health > 0 ? self.health : VR_HUM_Health(v); // (the map's "health", as AD reads it)
	if (E (G->self)->health > 0.0f)
	{
		ternary = E (G->self)->health;
	}
	else
	{
		ternary = qc::VR_HUM_Health (v);
	}
	hp = ternary;
	if (ogre)
	{
		// (AD's sturdier ones, whatever their health; id's family's: their own spawn's)
		hp = ogre->health <= 0.0f ? 0.0f
		     : (static_cast<int> (E (G->self)->spawnflags) & adToughFlag) != 0
		         ? hp + adToughHealth
		         : hp;
		game::self ().set (&qfields::ad_deathstring, game::Str::engine (ogre->death));
	}
	// VR_AM_Row(kind);
	qc::VR_AM_Row (kind);
	// self.classname = vr_am_classname; // (its row's monster from now on: monster_army, monster_enforcer, monster_knight)
	game::self ().set (&qfields::classname, G->vr_am_classname);
	const bool mapArmed = E (G->self)->weapon != 0.0f || E (G->self)->weapon2 != 0.0f;
	// self.vr_agr = 1;                  // (a replacement: its map's trigger-spawn keys kept, VR_AM_Spawn)
	game::self ().set (&qfields::vr_agr, 1.0f);
	// self.vr_hum_variant = v;
	game::self ().set (&qfields::vr_hum_variant, v);
	// self.weapon = VR_HUM_Weapon(v);
	F (OFS_RETURN) = qc::VR_HUM_Weapon (v);
	game::self ().set (&qfields::weapon, F (OFS_RETURN));
	// self.weaponflags = v == VR_HUM_V_DGUARD ? VR_ADMelee_Flags(VR_ADMELEE_DGUARD) : 0;
	if (v == qk::VR_HUM_V_DGUARD)
	{
		t0 = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_DGUARD);
		ternary_77503 = t0;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	game::self ().set (&qfields::weaponflags, ternary_77503);
	// self.weapon2 = 0;
	game::self ().set (&qfields::weapon2, ogre ? static_cast<float> (ogre->code2) : 0.0f);
	// self.weaponflags2 = 0;
	game::self ().set (&qfields::weaponflags2, 0.0f);
	// (the loadout rules: AD's two knights are kinds of their own, any other variant keeps its own gun)
	// (... but an ogre whose left hand its own weapon leaves empty: that hand only)
	if (ogre ? ogre->rollsLeft : !mapArmed && (kind == qk::VR_AM_DGUARD || kind == qk::VR_AM_DCROSSBOW))
	{
		(void)qc::VR_AGR_RollRules (G->self, kind);
	}
	// entity me = self;
	me = G->self.ofs ();
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn (kind);
	// if(me.vr_ag)
	if (E (me)->vr_ag != 0.0f)
	{
		if (ogre)
		{
			qc::VR_AM_OgreOwn (Ent (me)); // (its grenade launcher is id's ogre's)
		}
		// me.health = hp;
		if (hp > 0.0f)
		{
			Ent (me).set (&qfields::health, hp);
		}
		// if(me.max_health > 0)
		if (hp > 0.0f && E (me)->max_health > 0.0f)
		{
			// me.max_health = hp;
			Ent (me).set (&qfields::max_health, hp);
		}
		// vr_hum_made = vr_hum_made + 1;
		G->vr_hum_made = G->vr_hum_made + 1.0f;
	}
	// return TRUE;
	return 1.0f;
}

// vr_humrepl.qc:140
float VR_HUM_Category (Ent e, float wid, float fl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Category);
	float c;
	int ternary;
	bool t0, t1;
	// if(wid < 0)
	if (wid < 0.0f)
	{
		// return 0;
		return 0.0f;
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
		return qk::VR_HUM_CAT_ENERGY;
	}
	// if(VR_AKN_IsKnight(e.vr_ag_kind) ? wid == WID_SWORD && VR_ADMelee_Kind(fl) == 0 : wid == VR_AGR_NativeOf(e.vr_ag_kind))
	t0 = qc::VR_AKN_IsKnight (E (e)->vr_ag_kind) != 0.0f;
	if (t0)
	{
		t0 = wid == 13.0f;
		if (t0)
		{
			t1 = qc::VR_ADMelee_Kind (fl) == 0.0f;
		}
		ternary = QI (t0 && t1);
	}
	else
	{
		ternary = QI (wid == qc::VR_AGR_NativeOf (E (e)->vr_ag_kind));
	}
	if (ternary)
	{
		// return VR_HUM_CAT_OWN;
		return qk::VR_HUM_CAT_OWN;
	}
	// if(wid == WID_ROCKET_LAUNCHER || wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADROCKET ||
	t0 = (wid == 10.0f) || (wid == 8.0f);
	t0 = t0 || (wid == 9.0f);
	t0 = t0 || (wid == 20.0f);
	// wid == WID_ADGRENADE)
	if (t0 || (wid == 21.0f))
	{
		// return VR_HUM_CAT_EXPLOSIVE;
		return qk::VR_HUM_CAT_EXPLOSIVE;
	}
	// if(wid == WID_ADPYRO || wid == WID_FLAREGUN)
	if ((wid == 26.0f) || (wid == 30.0f))
	{
		// return VR_HUM_CAT_FLAME;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(wid == WID_ADFUMIGATOR)
	if (wid == 27.0f)
	{
		// return VR_HUM_CAT_POISON;
		return qk::VR_HUM_CAT_POISON;
	}
	// if(wid == WID_NAILGUN || wid == WID_SUPER_NAILGUN || wid == WID_NAILPISTOL)
	t0 = (wid == 6.0f) || (wid == 7.0f);
	if (t0 || (wid == 29.0f))
	{
		// return VR_HUM_CAT_NAILS;
		return qk::VR_HUM_CAT_NAILS;
	}
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class (wid);
	// if(c == VR_AG_CLASS_MELEE || c == VR_AG_CLASS_FISTS)
	if ((c == 1.0f) || (c == 0.0f))
	{
		// return VR_HUM_CAT_MELEE;
		return qk::VR_HUM_CAT_MELEE;
	}
	// return VR_HUM_CAT_SHELLS; // (the shotguns, the grunt's rifle, the defender's, the revolver, the crossbow)
	return qk::VR_HUM_CAT_SHELLS;
}

// vr_humrepl.qc:184
void VR_HUM_Look (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Look);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float c1, ternary, c2, ternary_77503, c, ternary_77505;
	int t0;
	// float c1 = e.vr_ag_prop ? VR_HUM_Category(e, e.vr_ag_wid, e.vr_ag_wflags) : 0;
	if (E (e)->vr_ag_prop)
	{
		t0 = QI (qc::VR_HUM_Category (e, E (e)->vr_ag_wid, E (e)->vr_ag_wflags));
		ternary = QF (t0);
	}
	else
	{
		ternary = 0.0f;
	}
	c1 = ternary;
	// float c2 = e.vr_ag_prop2 ? VR_HUM_Category(e, e.vr_ag_wid2, e.vr_ag_wflags2) : 0;
	if (E (e)->vr_ag_prop2)
	{
		t0 = QI (qc::VR_HUM_Category (e, E (e)->vr_ag_wid2, E (e)->vr_ag_wflags2));
		ternary_77503 = QF (t0);
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	c2 = ternary_77503;
	// float c = c1;
	c = c1;
	// if(c == 0 || (c == VR_HUM_CAT_MELEE && c2 != 0 && c2 != VR_HUM_CAT_MELEE))
	t0 = QI (c == 0.0f);
	if (!t0)
	{
		t1 = (c == qk::VR_HUM_CAT_MELEE) && (c2 != 0.0f);
		t1 = t1 && (c2 != qk::VR_HUM_CAT_MELEE);
	}
	if (QF (t0) || t1)
	{
		// c = c2;
		c = c2;
	}
	// e.vr_hum_look = c > 0 ? e.vr_ag_kind * 16 + c : 0; // (AD's armed knights too: the Texture Studio edits them; humlook.txt has no rows of theirs as shipped: AD's skins as they are)
	t0 = QI (c > 0.0f);
	if (t0)
	{
		ternary_77505 = (E (e)->vr_ag_kind * 16.0f) + c;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	e.set (&qfields::vr_hum_look, ternary_77505);
	// VR_Attr_Look(e); // (an elite's bit kept: vr_attrs.qc)
	qc::VR_Attr_Look (e);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HUM_Row ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUM_Row (F (OFS_PARM0));
}
void VR_HUM_Weapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUM_Weapon (F (OFS_PARM0));
}
void VR_HUM_Health ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUM_Health (F (OFS_PARM0));
}
void VR_HUM_ClassName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HUM_ClassName (F (OFS_PARM0)).id ();
}
void VR_HUM_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUM_On (F (OFS_PARM0));
}
void VR_HUM_Replace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUM_Replace (F (OFS_PARM0));
}
void VR_HUM_Category ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUM_Category (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_HUM_Look ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_Look (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
