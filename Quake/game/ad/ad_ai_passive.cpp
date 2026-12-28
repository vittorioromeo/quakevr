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
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if (!(ad_targ.flags & ad_FL_MONSTER)) return ad_TRUE;
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER)))
	{
		return 1.0f;
	}
	// if (ad_targ.health < 1) return ad_TRUE;
	if (E (ad_targ)->health < 1.0f)
	{
		return 1.0f;
	}
	// if (ad_targ.spawnflags & ad_MON_SPAWN_ANGRY) return ad_TRUE;
	if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_MON_SPAWN_ANGRY) != 0.0f)
	{
		return 1.0f;
	}
	// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_NEVER) return ad_TRUE;
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_NEVER)
	{
		return 1.0f;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_passive.qc:38
void ad_setup_passivestate_boss (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_passivestate_boss);
	// if (!ad_targ.ad_bossflag) return;
	if (!QI (E (ad_targ)->ad_bossflag))
	{
		return;
	}
	// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_NEVER;
	ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_NEVER);
	// ad_targ.ad_passive_mode = ad_MON_PASSIVESTATE_NEVER;
	ad_targ.set (&qfields::ad_passive_mode, qk::ad_MON_PASSIVESTATE_NEVER);
	// };
}

// ad/ad_ai_passive.qc:48
void ad_setup_passivestate (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_passivestate);
	float t0;
	// if (ad_check_passivestate_exception(ad_targ)) return;
	t0 = qc::ad_check_passivestate_exception (ad_targ) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_map_passivestate || ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON) {
	t0 = G->ad_map_passivestate != 0.0f;
	if (!QI (t0))
	{
		t0 = E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON;
	}
	if (G->ad_map_passivestate || t0)
	{
		// ad_targ.ad_passive_mode = ad_TRUE;
		ad_targ.set (&qfields::ad_passive_mode, 1.0f);
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
		// if (ad_targ.ad_passive_resettimer < 1) ad_targ.ad_passive_resettimer = ad_LARGE_TIMER;
		if (E (ad_targ)->ad_passive_resettimer < 1.0f)
		{
			ad_targ.set (&qfields::ad_passive_resettimer, qk::ad_LARGE_TIMER);
		}
		// if (!ad_targ.ad_passive_resethp) ad_targ.ad_passive_resethp = ad_FALSE;
		if (!QI (E (ad_targ)->ad_passive_resethp))
		{
			ad_targ.set (&qfields::ad_passive_resethp, 0.0f);
		}
		// };
	}
}

// ad/ad_ai_passive.qc:65
void ad_trigger_passivestate_event (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_passivestate_event);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (ad_targ.ad_passive_eventon != "" && ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON)
	t0 = QI (QCPP_SNE (E (ad_targ)->ad_passive_eventon, qstr::empty));
	if (t0)
	{
		t1 = E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON;
	}
	if (QF (t0) && t1)
	{
		// ad_trigger_strs(ad_targ.ad_passive_eventon, world);
		qc::ad_trigger_strs (E (ad_targ)->ad_passive_eventon, G->world);
		// };
		return;
	}
	// else if (ad_targ.ad_passive_eventoff != "" && ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_OFF)
	t0 = QI (QCPP_SNE (E (ad_targ)->ad_passive_eventoff, qstr::empty));
	if (t0)
	{
		t1 = E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_OFF;
	}
	if (QF (t0) && t1)
	{
		// ad_trigger_strs(ad_targ.ad_passive_eventoff, world);
		qc::ad_trigger_strs (E (ad_targ)->ad_passive_eventoff, G->world);
	}
	// };
}

// ad/ad_ai_passive.qc:76
float ad_check_passivestate_switch (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_passivestate_switch);
	// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON) {
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON)
	{
		// if (ad_sight_entity_time >= time - 0.1 && !(ad_targ.spawnflags & ad_MON_AMBUSH) )
		if (G->ad_sight_entity_time >= (G->time - 0.100000001f) &&
		    !(float)((int)E (ad_targ)->spawnflags & (int)qk::ad_MON_AMBUSH))
		{
			// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
			ad_targ.set (&qfields::ad_passive_state, 0.0f);
			// return ad_FALSE;
			return 0.0f;
		}
		// if (!ad_targ.enemy) return ad_TRUE;
		if (!E (ad_targ)->enemy)
		{
			return 1.0f;
		}
		// else ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
		ad_targ.set (&qfields::ad_passive_state, 0.0f);
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_passive.qc:95
float ad_check_passivestate_system (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_passivestate_system);
	float t0;
	// if (ad_check_passivestate_exception(ad_targ)) return ad_FALSE;
	t0 = qc::ad_check_passivestate_exception (ad_targ) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON) {
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_ON)
	{
		// if (ad_enemy_vis) ad_targ.ad_passive_timer = time + ad_targ.ad_passive_resettimer;
		if (G->ad_enemy_vis != 0.0f)
		{
			ad_targ.set (&qfields::ad_passive_timer, G->time + E (ad_targ)->ad_passive_resettimer);
		}
		// if (time > ad_targ.ad_passive_timer)
		if (G->time > E (ad_targ)->ad_passive_timer)
		{
			// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
			ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_RESET);
		}
		// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_RESET) {
	}
	if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_RESET)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
		// if (ad_targ.ad_passive_resethp) {
		if (E (ad_targ)->ad_passive_resethp != 0.0f)
		{
			// dprint("\b[MONSTER]\b Passive HP reset!\n");
			bi::dprint (qstr::passive_hp_reset_nl);
			// ad_targ.health = ad_targ.max_health;
			ad_targ.set (&qfields::health, E (ad_targ)->max_health);
		}
		// ad_trigger_passivestate_event(ad_targ);
		qc::ad_trigger_passivestate_event (ad_targ);
		// ad_targ.ad_tetherlock = ad_FALSE;
		ad_targ.set (&qfields::ad_tetherlock, 0.0f);
		// ad_SUB_removeEnemyTarget(ad_targ);
		qc::ad_SUB_removeEnemyTarget (ad_targ);
		// ad_targ.enemy = ad_targ.goalentity = ad_targ.ad_movetarget = world;
		ad_targ.set (&qfields::ad_movetarget, G->world);
		ad_targ.set (&qfields::goalentity, G->world);
		ad_targ.set (&qfields::enemy, G->world);
		// if (ad_targ.target != "")
		if (QI (QCPP_SNE (E (ad_targ)->target, qstr::empty)))
		{
			// ad_targ.ad_movetarget = find(world, targetname, ad_targ.target);
			ad_targ.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, E (ad_targ)->target));
		}
		// if (ad_targ.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
		if (E (E (ad_targ)->ad_movetarget)->ad_classtype == qk::ad_CT_PATHCORNER)
		{
			// ad_targ.goalentity = ad_targ.ad_movetarget;
			ad_targ.set (&qfields::goalentity, E (ad_targ)->ad_movetarget);
			// ad_targ.think = ad_targ.ad_th_walk;
			ad_targ.set (&qfields::think, E (ad_targ)->ad_th_walk);
			// return ad_TRUE;
			return 1.0f;
		}
		// else ad_targ.think = ad_targ.ad_th_stand;
		ad_targ.set (&qfields::think, E (ad_targ)->ad_th_stand);
		// return ad_TRUE;
		return 1.0f;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_passive.qc:143
void ad_change_passivestate (Ent ad_targ, float ad_targstate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_change_passivestate);
	float t0;
	// if (ad_check_passivestate_exception(ad_targ)) return;
	t0 = qc::ad_check_passivestate_exception (ad_targ) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_targ.enemy)
	if (E (ad_targ)->enemy)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_RESET);
		// };
		return;
	}
	// if (ad_targstate == ad_MON_PASSIVESTATE_TOGGLE) {
	if (ad_targstate == qk::ad_MON_PASSIVESTATE_TOGGLE)
	{
		// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_OFF)
		if (E (ad_targ)->ad_passive_state == qk::ad_MON_PASSIVESTATE_OFF)
		{
			// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
			ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
			// else ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
		}
		else
		{
			ad_targ.set (&qfields::ad_passive_state, 0.0f);
			// else if (ad_targstate == ad_MON_PASSIVESTATE_OFF)
		}
	}
	else if (ad_targstate == qk::ad_MON_PASSIVESTATE_OFF)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
		ad_targ.set (&qfields::ad_passive_state, 0.0f);
		// else if (ad_targstate == ad_MON_PASSIVESTATE_ON)
	}
	else if (ad_targstate == qk::ad_MON_PASSIVESTATE_ON)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
		ad_targ.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_ON);
		// else return;
	}
	else
	{
		return;
		// ad_trigger_passivestate_event(ad_targ);
	}
	qc::ad_trigger_passivestate_event (ad_targ);
	// };
}

// ad/ad_ai_passive.qc:186
void ad_trigger_monsterpassivestate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterpassivestate_use);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	// self.enemy = find (world, targetname, self.target);
	self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
	// while(self.enemy) {
	for (;;)
	{
		frame.loop ();
		if (!self->enemy)
			break;
		// ad_change_passivestate(self.enemy, self.state);
		qc::ad_change_passivestate (self->enemy, self->state);
		// self.enemy = find (self.enemy, targetname, self.target);
		self.set (&qfields::enemy, bi::find (self->enemy, fld::targetname, self->target));
	}
	// }
	// if (self.wait < 0) self.ad_estate = ad_ESTATE_OFF;
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	}
	// };
}

// ad/ad_ai_passive.qc:204
void ad_trigger_monsterpassivestate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterpassivestate);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGMONATTACK;
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGMONATTACK);
	// if (self.target == "") {
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		// dprint("\b[MON_PASSIVESTATE]\b No target set, removing\n");
		bi::dprint (qstr::no_target_set_removing_nl);
		// remove(self);
		bi::remove (self);
	}
	// if (self.state < -1 || self.state > 1) self.state = 0;
	t0 = QI (self->state < -1.0f);
	if (!t0)
	{
		t1 = self->state > 1.0f;
	}
	if (QF (t0) || t1)
	{
		self.set (&qfields::state, 0.0f);
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_nightmare (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_coop (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monsterpassivestate_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_monsterpassivestate_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_check_passivestate_exception ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_passivestate_exception (Ent (I (OFS_PARM0)));
}
void ad_setup_passivestate_boss ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_passivestate_boss (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_setup_passivestate ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_passivestate (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_trigger_passivestate_event ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_passivestate_event (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_check_passivestate_switch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_passivestate_switch (Ent (I (OFS_PARM0)));
}
void ad_check_passivestate_system ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_passivestate_system (Ent (I (OFS_PARM0)));
}
void ad_change_passivestate ()
{
	float* const qg = qcvm->globals;
	qc::ad_change_passivestate (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_trigger_monsterpassivestate_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_monsterpassivestate_use ();
	QCPP_DONEG ();
}
void ad_trigger_monsterpassivestate ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_monsterpassivestate (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
