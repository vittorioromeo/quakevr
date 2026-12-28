// vr_rules_monsters.cpp -- the game code of QuakeC's vr_rules_monsters.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "gview/vr_rules_monsters.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SF_MonsterRunStart = 19479;
constexpr int VR_SF_MonsterActivate = 19480;
constexpr int VR_Rules_MonsterThCheck = 19481;
constexpr int VR_Rules_PathCornerTouch = 19482;
constexpr int VR_SF_MonsterPrepare = 19483;
constexpr int SUB_Null = 879;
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
	int oldact = G->activator.ofs ();
	G->activator = E (G->self)->MG_monster_activator;
	QCALLD (E (G->self)->MG_monster_start);
	if (qc::VR_SF_Has (G->self, qk::VR_SF_MON_ANGRY) != 0.0f)
	{
		qc::monster_use (game::self ());
	}
	G->activator = Ent (oldact);
}

// vr_rules_monsters.qc:19
void VR_SF_MonsterActivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SF_MonsterActivate);
	qc::AD_SyncActivator ();
	if (!QI (self->MG_deferred))
	{
		return;
	}
	self.set (&qfields::MG_deferred, 0.0f);
	self.set (&qfields::solid, self->MG_monster_solid);
	self.set (&qfields::movetype, self->MG_monster_move);
	bi::setmodel (self, self->MG_monster_model);
	bi::setsize (self, self->MG_monster_mins, self->MG_monster_maxs);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::MG_monster_activator, G->activator);
	if (!QI (qc::VR_SF_Has (self, qk::VR_SF_MON_NOTELEFRAG)))
	{
		qc::spawn_tdeath (self->origin, self);
	}
	if (!QI (qc::VR_SF_Has (self, qk::VR_SF_MON_NOSPAWNFX)))
	{
		qc::spawn_tfog (self->origin);
	}
	self.set (&qfields::think, game::Fn (fnum::VR_SF_MonsterRunStart));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_rules_monsters.qc:39
float VR_Rules_MonsterThCheck (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_MonsterThCheck);
	int missing = qstr::empty.id ();
	if (!E (e)->th_stand)
	{
		missing = bi::strcat (Str (missing), qstr::th_stand).id ();
	}
	if (!E (e)->th_walk)
	{
		missing = bi::strcat (Str (missing), qstr::th_walk).id ();
	}
	if (!E (e)->th_run)
	{
		missing = bi::strcat (Str (missing), qstr::th_run).id ();
	}
	if (!E (e)->th_die)
	{
		missing = bi::strcat (Str (missing), qstr::th_die).id ();
	}
	if (QCPP_SEQ (missing, qstr::empty))
	{
		return 1.0f;
	}
	bi::bprint (bi::sprintf (qstr::vr_rules_qc_error_s_at, E (e)->classname.bits (), E (e)->origin, missing));
	return 0.0f;
}

// vr_rules_monsters.qc:59
float VR_Rules_PathCornerTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rules_PathCornerTouch);
	float t0 = !(float)((int)E (G->other)->flags & (int)qk::FL_MONSTER);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::AD_Run (G->other);
	}
	if ((t0 || F (OFS_RETURN)) || qc::CU_Run (G->other))
	{
		return 0.0f;
	}
	qc::t_movetarget ();
	return 1.0f;
}

// vr_rules_monsters.qc:71
float VR_SF_MonsterPrepare (Ent self, game::Fn start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SF_MonsterPrepare);
	qc::VR_Rules_MonsterThCheck (self);
	// the ruleset's health for our vanilla monster (vr_rules_numbers.qc)
	qc::VR_RN_MonsterNumbers (self);
	F (OFS_PARM0) = qc::VR_Ruleset ();
	F (OFS_PARM1) = qk::VR_SF_MON_DELAYED;
	QCPP_CALL (619151, 2, game::entry<qc::VR_SF_Bit>);
	if (!QI (F (OFS_RETURN)))
	{
		// (Quake's and MG's rulesets: MG_MonsterPrepare's own)
		return 0.0f;
	}
	if (qc::AD_Rules () && self->ad_nomonstercount)
	{
		G->total_monsters = G->total_monsters - 1.0f;
	}
	if (!QI (qc::VR_SF_Has (self, qk::VR_SF_MON_DELAYED)))
	{
		return 0.0f;
	}
	self.set (&qfields::MG_monster_start, start);
	self.set (&qfields::MG_monster_model, self->model);
	self.set (&qfields::MG_monster_mins, self->mins);
	self.set (&qfields::MG_monster_maxs, self->maxs);
	self.set (&qfields::MG_monster_solid, self->solid);
	self.set (&qfields::MG_monster_move, self->movetype);
	self.set (&qfields::MG_deferred, 1.0f);
	self.set (&qfields::use, game::Fn (fnum::VR_SF_MonsterActivate));
	self.set (&qfields::nextthink, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_MONSTER));
	bi::setmodel (self, qstr::empty);
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
