// vr_rules_monsters.cpp -- the game code of QuakeC's vr_rules_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int MG_deferred = 1971;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int flags = 76;
constexpr int MG_monster_activator = 1982;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int MG_monster_start = 1981;
constexpr int MG_monster_model = 1972;
constexpr int MG_monster_mins = 1973;
constexpr int MG_monster_maxs = 1976;
constexpr int MG_monster_solid = 1979;
constexpr int MG_monster_move = 1980;
constexpr int use = 43;
constexpr int takedamage = 59;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int strcat = 9630;
constexpr int sprintf = 65;
constexpr int bprint = 21;
} // namespace qb
} // namespace

namespace qc
{

// vr_rules_monsters.qc:8
void VR_SF_MonsterRunStart ()
{
	QCPP_ENTERF(19479, 4);
	int oldact, t0;
	// entity oldact = activator;
	oldact = G->activator;
	// activator = self.MG_monster_activator;
	G->activator = E(G->self)->MG_monster_activator;
	// self.MG_monster_start();
	QCALLD(E(G->self)->MG_monster_start);
	// if(VR_SF_Has(self, VR_SF_MON_ANGRY)) monster_use();
	t0 = QI(qc::VR_SF_Has(G->self, G->VR_ATT_DAGGER_) != 0.0f);
	if (t0)
	{
		qc::monster_use();
	}
	// activator = oldact;
	G->activator = oldact;
	// };
	QCPP_LEAVE(); return;
}

// vr_rules_monsters.qc:19
void VR_SF_MonsterActivate ()
{
	QCPP_ENTERF(19480, 1);
	float t0;
	// AD_SyncActivator();
	qc::AD_SyncActivator();
	// if(!self.MG_deferred) return;
	if (!QI(E(G->self)->MG_deferred))
	{
		QCPP_LEAVE(); return;
	}
	// self.MG_deferred = FALSE;
	QSETF(G->self, fld::MG_deferred, 619051, 0.0f);
	// self.solid = self.MG_monster_solid;
	QSETF(G->self, fld::solid, 619054, E(G->self)->MG_monster_solid);
	// self.movetype = self.MG_monster_move;
	QSETF(G->self, fld::movetype, 619057, E(G->self)->MG_monster_move);
	// setmodel(self, self.MG_monster_model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->MG_monster_model));
	// setsize(self, self.MG_monster_mins, self.MG_monster_maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->MG_monster_mins, E(G->self)->MG_monster_maxs);
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 619068, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.MG_monster_activator = activator;
	QSETI(G->self, fld::MG_monster_activator, 619070, G->activator);
	// if(!VR_SF_Has(self, VR_SF_MON_NOTELEFRAG)) spawn_tdeath(self.origin, self);
	t0 = qc::VR_SF_Has(G->self, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	if (!QI(t0))
	{
		qc::spawn_tdeath(E(G->self)->origin, G->self);
	}
	// if(!VR_SF_Has(self, VR_SF_MON_NOSPAWNFX)) spawn_tfog(self.origin);
	t0 = qc::VR_SF_Has(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (!QI(t0))
	{
		qc::spawn_tfog(E(G->self)->origin);
	}
	// self.think = VR_SF_MonsterRunStart;
	QSETI(G->self, fld::think, 619087, G->VR_SF_MonsterRunStart);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 619090, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// vr_rules_monsters.qc:39
float VR_Rules_MonsterThCheck (int e)
{
	QCPP_ENTERF(19481, 3);
	int missing;
	// string missing = "";
	missing = QSTR(53425, "");
	// if(!e.th_stand) missing = strcat(missing, " th_stand");
	if (!E(e)->th_stand)
	{
		missing = QBUILTINI(qb::strcat, missing, QSTR(70392, " th_stand"));
	}
	// if(!e.th_walk) missing = strcat(missing, " th_walk");
	if (!E(e)->th_walk)
	{
		missing = QBUILTINI(qb::strcat, missing, QSTR(70393, " th_walk"));
	}
	// if(!e.th_run) missing = strcat(missing, " th_run");
	if (!E(e)->th_run)
	{
		missing = QBUILTINI(qb::strcat, missing, QSTR(70394, " th_run"));
	}
	// if(!e.th_die) missing = strcat(missing, " th_die");
	if (!E(e)->th_die)
	{
		missing = QBUILTINI(qb::strcat, missing, QSTR(70395, " th_die"));
	}
	// if(missing == "")
	if (QCPP_SEQ(missing, QSTR(53425, "")))
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// e.classname, e.origin, missing));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70396, "VR_Rules: QC error: %s at %v has no%s (its spawn function or..."), QF(E(e)->classname), E(e)->origin, missing));
	// return FALSE;
	return QRET(0.0f);
}

// vr_rules_monsters.qc:59
float VR_Rules_PathCornerTouch ()
{
	QCPP_ENTERF(19482, 4);
	float t0;
	// if(!(other.flags & FL_MONSTER) || AD_Run(other) || CU_Run(other))
	t0 = !(float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	if (!QI(t0))
	{
		F(OFS_RETURN) = qc::AD_Run(G->other);
	}
	if ((t0 || F(OFS_RETURN)) || qc::CU_Run(G->other))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// t_movetarget();
	qc::t_movetarget();
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_rules_monsters.qc:71
float VR_SF_MonsterPrepare (int start)
{
	QCPP_ENTERF(19483, 2);
	float t0;
	// VR_Rules_MonsterThCheck(self);
	qc::VR_Rules_MonsterThCheck(G->self);
	// VR_RN_MonsterNumbers(self); // the ruleset's health for our vanilla monster (vr_rules_numbers.qc)
	qc::VR_RN_MonsterNumbers(G->self);
	// if(!VR_SF_Bit(VR_Ruleset(), VR_SF_MON_DELAYED))
	F(OFS_PARM0) = qc::VR_Ruleset();
	F(OFS_PARM1) = G->TRUE_;
	QCPP_CALL(619151, 2, qct::VR_SF_Bit);
	if (!QI(F(OFS_RETURN)))
	{
		// return FALSE; // (Quake's and MG's rulesets: MG_MonsterPrepare's own)
		return QRET(0.0f);
	}
	// if(AD_Rules() && self.ad_nomonstercount)
	t0 = qc::AD_Rules();
	if (t0 && E(G->self)->ad_nomonstercount)
	{
		// total_monsters = total_monsters - 1;
		G->total_monsters = G->total_monsters - 1.0f;
	}
	// if(!VR_SF_Has(self, VR_SF_MON_DELAYED))
	t0 = qc::VR_SF_Has(G->self, G->TRUE_);
	if (!QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// self.MG_monster_start = start;
	QSETI(G->self, fld::MG_monster_start, 619168, start);
	// self.MG_monster_model = self.model;
	QSETI(G->self, fld::MG_monster_model, 619171, E(G->self)->model);
	// self.MG_monster_mins = self.mins;
	QSETV3(G->self, fld::MG_monster_mins, 619174, E(G->self)->mins);
	// self.MG_monster_maxs = self.maxs;
	QSETV3(G->self, fld::MG_monster_maxs, 619177, E(G->self)->maxs);
	// self.MG_monster_solid = self.solid;
	QSETF(G->self, fld::MG_monster_solid, 619180, E(G->self)->solid);
	// self.MG_monster_move = self.movetype;
	QSETF(G->self, fld::MG_monster_move, 619183, E(G->self)->movetype);
	// self.MG_deferred = TRUE;
	QSETF(G->self, fld::MG_deferred, 619185, G->TRUE_);
	// self.use = VR_SF_MonsterActivate;
	QSETI(G->self, fld::use, 619187, G->VR_SF_MonsterActivate);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 619189, 0.0f);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 619191, G->SUB_Null);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 619193, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 619195, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 619197, 0.0f);
	// self.flags = self.flags - (self.flags & FL_MONSTER);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
	QSETF(G->self, fld::flags, 619203, t0);
	// setmodel(self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// return TRUE;
	return QRET(G->TRUE_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SF_MonsterRunStart ()
{
	float *const qg = qcvm->globals;
	qc::VR_SF_MonsterRunStart ();
	QCPP_DONEG();
}
void VR_SF_MonsterActivate ()
{
	float *const qg = qcvm->globals;
	qc::VR_SF_MonsterActivate ();
	QCPP_DONEG();
}
void VR_Rules_MonsterThCheck ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Rules_MonsterThCheck (I(OFS_PARM0));
}
void VR_Rules_PathCornerTouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Rules_PathCornerTouch ();
}
void VR_SF_MonsterPrepare ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SF_MonsterPrepare (I(OFS_PARM0));
}
} // namespace qct
