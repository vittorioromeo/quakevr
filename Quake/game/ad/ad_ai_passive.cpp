// ad_ai_passive.cpp -- the game code of QuakeC's ad/ad_ai_passive.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "gview/ad/ad_ai_passive.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_check_passivestate_exception = 10102;
constexpr int ad_setup_passivestate_boss = 10103;
constexpr int ad_setup_passivestate = 10104;
constexpr int ad_trigger_passivestate_event = 10105;
constexpr int ad_check_passivestate_switch = 10106;
constexpr int ad_check_passivestate_system = 10107;
constexpr int ad_change_passivestate = 10108;
constexpr int ad_trigger_monsterpassivestate_use = 10109;
constexpr int ad_trigger_monsterpassivestate = 10110;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm no_target_set_removing_nl {67578}; // ".................. No target set, removing\n"
constexpr game::StrImm passive_hp_reset_nl {67577}; // "......... Passive HP reset!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_passive.qc:26
float ad_check_passivestate_exception (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_passivestate_exception);
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER)))
	{
		return 1.0f;
	}
	if (E (ad_targ)->health < 1.0f)
	{
		return 1.0f;
	}
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_MON_SPAWN_ANGRY) != 0.0f)
	{
		return 1.0f;
	}
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_NEVER)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_passive.qc:38
void ad_setup_passivestate_boss (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_passivestate_boss);
	if (!QI (E (ad_targ)->ad_bossflag))
	{
		return;
	}
	ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_NEVER);
	ad_targ.set (&qfields::ad_passive_mode, qk::ad_MON_PASSIVESTATE_NEVER);
}

// ad/ad_ai_passive.qc:48
void ad_setup_passivestate (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_passivestate);
	if (qc::ad_check_passivestate_exception (ad_targ) != 0.0f)
	{
		return;
	}
	if (G->ad_map_passivestate || (G->ad_map_passivestate != 0.0f) ||
	    (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON))
	{
		ad_targ.set (&qfields::ad_passive_mode, 1.0f);
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
		if (E (ad_targ)->ad_passive_resettimer < 1.0f)
		{
			ad_targ.set (&qfields::ad_passive_resettimer, qk::ad_LARGE_TIMER);
		}
		if (!QI (E (ad_targ)->ad_passive_resethp))
		{
			ad_targ.set (&qfields::ad_passive_resethp, 0.0f);
		}
	}
}

// ad/ad_ai_passive.qc:65
void ad_trigger_passivestate_event (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_passivestate_event);
	if (QCPP_SNE (E (ad_targ)->ad_passive_eventon, qstr::empty) &&
	    (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON))
	{
		qc::ad_trigger_strs (E (ad_targ)->ad_passive_eventon, G->world);
		return;
	}
	if (QCPP_SNE (E (ad_targ)->ad_passive_eventoff, qstr::empty) &&
	    (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_OFF))
	{
		qc::ad_trigger_strs (E (ad_targ)->ad_passive_eventoff, G->world);
	}
}

// ad/ad_ai_passive.qc:76
float ad_check_passivestate_switch (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_passivestate_switch);
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON)
	{
		if (G->ad_sight_entity_time >= (G->time - 0.100000001f) &&
		    !(float)((int)E (ad_targ)->spawnflags & (int)qk::ad_MON_AMBUSH))
		{
			ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_OFF);
			return 0.0f;
		}
		if (!E (ad_targ)->enemy)
		{
			return 1.0f;
		}
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_OFF);
	}
	return 0.0f;
}

// ad/ad_ai_passive.qc:95
float ad_check_passivestate_system (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_passivestate_system);
	if (qc::ad_check_passivestate_exception (ad_targ) != 0.0f)
	{
		return 0.0f;
	}
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON)
	{
		if (G->ad_enemy_vis != 0.0f)
		{
			ad_targ.set (&qfields::ad_passive_timer, G->time + E (ad_targ)->ad_passive_resettimer);
		}
		if (G->time > E (ad_targ)->ad_passive_timer)
		{
			ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_RESET);
		}
	}
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_RESET)
	{
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
		if (E (ad_targ)->ad_passive_resethp != 0.0f)
		{
			bi::dprint (qstr::passive_hp_reset_nl);
			ad_targ.set (&qfields::health, E (ad_targ)->max_health);
		}
		qc::ad_trigger_passivestate_event (ad_targ);
		ad_targ.set (&qfields::ad_tetherlock, 0.0f);
		qc::ad_SUB_removeEnemyTarget (ad_targ);
		ad_targ.set (&qfields::ad_movetarget, G->world);
		ad_targ.set (&qfields::goalentity, G->world);
		ad_targ.set (&qfields::enemy, G->world);
		if (QI (QCPP_SNE (E (ad_targ)->target, qstr::empty)))
		{
			ad_targ.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (ad_targ)->target));
		}
		if (E (E (ad_targ)->ad_movetarget)->ad_classtype == qk::ad_CT_PATHCORNER)
		{
			ad_targ.set (&qfields::goalentity, E (ad_targ)->ad_movetarget);
			ad_targ.set (&qfields::think, E (ad_targ)->ad_th_walk);
			return 1.0f;
		}
		ad_targ.set (&qfields::think, E (ad_targ)->ad_th_stand);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_passive.qc:143
void ad_change_passivestate (Ent ad_targ, float ad_targstate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_change_passivestate);
	if (qc::ad_check_passivestate_exception (ad_targ) != 0.0f)
	{
		return;
	}
	if (E (ad_targ)->enemy)
	{
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_RESET);
		return;
	}
	if (ad_targstate == qk::ad_MON_PASSIVESTATE_TOGGLE)
	{
		if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_OFF)
		{
			ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
		}
		else
		{
			ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_OFF);
		}
	}
	else if (ad_targstate == qk::ad_MON_PASSIVESTATE_OFF)
	{
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_OFF);
	}
	else if (ad_targstate == qk::ad_MON_PASSIVESTATE_ON)
	{
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
	}
	else
	{
		return;
	}
	qc::ad_trigger_passivestate_event (ad_targ);
}

// ad/ad_ai_passive.qc:186
void ad_trigger_monsterpassivestate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterpassivestate_use);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
	while (frame.turn () && self->enemy)
	{
		qc::ad_change_passivestate (self->enemy, self->state);
		self.set (&qfields::enemy, bi::find (self->enemy, fld::targetname, self->target));
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	}
}

// ad/ad_ai_passive.qc:204
void ad_trigger_monsterpassivestate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterpassivestate);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGMONATTACK);
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::no_target_set_removing_nl);
		bi::remove (self);
	}
	if ((self->state < -1.0f) || (self->state > 1.0f))
	{
		self.set (&qfields::state, 0.0f);
	}
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_monsterpassivestate_use));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
