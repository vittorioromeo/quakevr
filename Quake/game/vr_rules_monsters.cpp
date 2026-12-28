// vr_rules_monsters.cpp -- the game code of QuakeC's vr_rules_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "gview/vr_rules_monsters.h"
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
constexpr int VR_SF_MonsterRunStart = 19479;
constexpr int VR_SF_MonsterActivate = 19480;
constexpr int VR_Rules_MonsterThCheck = 19481;
constexpr int VR_Rules_PathCornerTouch = 19482;
constexpr int VR_SF_MonsterPrepare = 19483;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm th_die {70395}; // " th_die"
constexpr game::StrImm th_run {70394}; // " th_run"
constexpr game::StrImm th_stand {70392}; // " th_stand"
constexpr game::StrImm th_walk {70393}; // " th_walk"
constexpr game::StrImm vr_rules_qc_error_s_at {70396}; // "VR_Rules: QC error: %s at %v has no%s (its spawn function..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_rules_monsters.qc:8
void VR_SF_MonsterRunStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SF_MonsterRunStart);
	int oldact, t0;
	// entity oldact = activator;
	oldact = G->activator.ofs ();
	// activator = self.MG_monster_activator;
	G->activator = E (G->self)->MG_monster_activator;
	// self.MG_monster_start();
	QCALLD (E (G->self)->MG_monster_start);
	// if(VR_SF_Has(self, VR_SF_MON_ANGRY)) monster_use();
	t0 = QI (qc::VR_SF_Has (G->self, qk::VR_SF_MON_ANGRY) != 0.0f);
	if (t0)
	{
		qc::monster_use (game::self ());
	}
	// activator = oldact;
	G->activator = Ent (oldact);
	// };
}

// vr_rules_monsters.qc:19
void VR_SF_MonsterActivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SF_MonsterActivate);
	float t0;
	// AD_SyncActivator();
	qc::AD_SyncActivator ();
	// if(!self.MG_deferred) return;
	if (!QI (self->MG_deferred))
	{
		return;
	}
	// self.MG_deferred = FALSE;
	self.set (&qfields::MG_deferred, 0.0f);
	// self.solid = self.MG_monster_solid;
	self.set (&qfields::solid, self->MG_monster_solid);
	// self.movetype = self.MG_monster_move;
	self.set (&qfields::movetype, self->MG_monster_move);
	// setmodel(self, self.MG_monster_model);
	bi::setmodel (self, self->MG_monster_model);
	// setsize(self, self.MG_monster_mins, self.MG_monster_maxs);
	bi::setsize (self, self->MG_monster_mins, self->MG_monster_maxs);
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	// self.MG_monster_activator = activator;
	self.set (&qfields::MG_monster_activator, G->activator);
	// if(!VR_SF_Has(self, VR_SF_MON_NOTELEFRAG)) spawn_tdeath(self.origin, self);
	t0 = qc::VR_SF_Has (self, qk::VR_SF_MON_NOTELEFRAG);
	if (!QI (t0))
	{
		qc::spawn_tdeath (self->origin, self);
	}
	// if(!VR_SF_Has(self, VR_SF_MON_NOSPAWNFX)) spawn_tfog(self.origin);
	t0 = qc::VR_SF_Has (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (!QI (t0))
	{
		qc::spawn_tfog (self->origin);
	}
	// self.think = VR_SF_MonsterRunStart;
	self.set (&qfields::think, G->VR_SF_MonsterRunStart);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_rules_monsters.qc:39
float VR_Rules_MonsterThCheck (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_MonsterThCheck);
	int missing;
	// string missing = "";
	missing = qstr::empty.id ();
	// if(!e.th_stand) missing = strcat(missing, " th_stand");
	if (!E (e)->th_stand)
	{
		missing = bi::strcat (Str (missing), qstr::th_stand).id ();
	}
	// if(!e.th_walk) missing = strcat(missing, " th_walk");
	if (!E (e)->th_walk)
	{
		missing = bi::strcat (Str (missing), qstr::th_walk).id ();
	}
	// if(!e.th_run) missing = strcat(missing, " th_run");
	if (!E (e)->th_run)
	{
		missing = bi::strcat (Str (missing), qstr::th_run).id ();
	}
	// if(!e.th_die) missing = strcat(missing, " th_die");
	if (!E (e)->th_die)
	{
		missing = bi::strcat (Str (missing), qstr::th_die).id ();
	}
	// if(missing == "")
	if (QCPP_SEQ (missing, qstr::empty))
	{
		// return TRUE;
		return 1.0f;
	}
	// e.classname, e.origin, missing));
	bi::bprint (bi::sprintf (qstr::vr_rules_qc_error_s_at, E (e)->classname.bits (), E (e)->origin, missing));
	// return FALSE;
	return 0.0f;
}

// vr_rules_monsters.qc:59
float VR_Rules_PathCornerTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_PathCornerTouch);
	float t0;
	// if(!(other.flags & FL_MONSTER) || AD_Run(other) || CU_Run(other))
	t0 = !(float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::AD_Run (G->other);
	}
	if ((t0 || F (OFS_RETURN)) || qc::CU_Run (G->other))
	{
		// return FALSE;
		return 0.0f;
	}
	// t_movetarget();
	qc::t_movetarget ();
	// return TRUE;
	return 1.0f;
}

// vr_rules_monsters.qc:71
float VR_SF_MonsterPrepare (Ent self, game::Fn start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SF_MonsterPrepare);
	float t0;
	// VR_Rules_MonsterThCheck(self);
	qc::VR_Rules_MonsterThCheck (self);
	// VR_RN_MonsterNumbers(self); // the ruleset's health for our vanilla monster (vr_rules_numbers.qc)
	qc::VR_RN_MonsterNumbers (self);
	// if(!VR_SF_Bit(VR_Ruleset(), VR_SF_MON_DELAYED))
	F (OFS_PARM0) = qc::VR_Ruleset ();
	F (OFS_PARM1) = qk::VR_SF_MON_DELAYED;
	QCPP_CALL (619151, 2, qct::VR_SF_Bit);
	if (!QI (F (OFS_RETURN)))
	{
		// return FALSE; // (Quake's and MG's rulesets: MG_MonsterPrepare's own)
		return 0.0f;
	}
	// if(AD_Rules() && self.ad_nomonstercount)
	t0 = qc::AD_Rules ();
	if (t0 && self->ad_nomonstercount)
	{
		// total_monsters = total_monsters - 1;
		G->total_monsters = G->total_monsters - 1.0f;
	}
	// if(!VR_SF_Has(self, VR_SF_MON_DELAYED))
	t0 = qc::VR_SF_Has (self, qk::VR_SF_MON_DELAYED);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// self.MG_monster_start = start;
	self.set (&qfields::MG_monster_start, start);
	// self.MG_monster_model = self.model;
	self.set (&qfields::MG_monster_model, self->model);
	// self.MG_monster_mins = self.mins;
	self.set (&qfields::MG_monster_mins, self->mins);
	// self.MG_monster_maxs = self.maxs;
	self.set (&qfields::MG_monster_maxs, self->maxs);
	// self.MG_monster_solid = self.solid;
	self.set (&qfields::MG_monster_solid, self->solid);
	// self.MG_monster_move = self.movetype;
	self.set (&qfields::MG_monster_move, self->movetype);
	// self.MG_deferred = TRUE;
	self.set (&qfields::MG_deferred, 1.0f);
	// self.use = VR_SF_MonsterActivate;
	self.set (&qfields::use, G->VR_SF_MonsterActivate);
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.flags = self.flags - (self.flags & FL_MONSTER);
	t0 = self->flags - (float)((int)self->flags & (int)qk::FL_MONSTER);
	self.set (&qfields::flags, t0);
	// setmodel(self, "");
	bi::setmodel (self, qstr::empty);
	// return TRUE;
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SF_MonsterRunStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_SF_MonsterRunStart ();
	QCPP_DONEG ();
}
void VR_SF_MonsterActivate ()
{
	float* const qg = qcvm->globals;
	qc::VR_SF_MonsterActivate (game::self ());
	QCPP_DONEG ();
}
void VR_Rules_MonsterThCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Rules_MonsterThCheck (Ent (I (OFS_PARM0)));
}
void VR_Rules_PathCornerTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Rules_PathCornerTouch ();
}
void VR_SF_MonsterPrepare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SF_MonsterPrepare (game::self (), game::Fn (I (OFS_PARM0)));
}
} // namespace qct
