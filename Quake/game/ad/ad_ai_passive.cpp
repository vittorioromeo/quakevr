// ad_ai_passive.cpp -- the game code of QuakeC's ad/ad_ai_passive.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_passive_state = 3835;
constexpr int ad_passive_mode = 3834;
constexpr int ad_passive_resettimer = 3837;
constexpr int ad_passive_resethp = 3838;
constexpr int ad_passive_timer = 3836;
constexpr int health = 48;
constexpr int ad_tetherlock = 3090;
constexpr int ad_movetarget = 3064;
constexpr int goalentity = 88;
constexpr int enemy = 75;
constexpr int targetname = 91;
constexpr int think = 44;
constexpr int ad_estate = 3338;
constexpr int ad_classtype = 3226;
constexpr int state = 529;
constexpr int use = 43;
constexpr int ad_estate_use = 3342;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_ai_passive.qc:26
float ad_check_passivestate_exception (int ad_targ)
{
	QCPP_ENTERF(10102, 3);
	// if (!(ad_targ.flags & ad_FL_MONSTER)) return ad_TRUE;
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_)))
	{
		return QRET(G->TRUE_);
	}
	// if (ad_targ.health < 1) return ad_TRUE;
	if (E(ad_targ)->health < 1.0f)
	{
		return QRET(G->TRUE_);
	}
	// if (ad_targ.spawnflags & ad_MON_SPAWN_ANGRY) return ad_TRUE;
	if ((float)((int)E(ad_targ)->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return QRET(G->TRUE_);
	}
	// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_NEVER) return ad_TRUE;
	if (E(ad_targ)->ad_passive_state == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_passive.qc:38
void ad_setup_passivestate_boss (int ad_targ)
{
	QCPP_ENTERF(10103, 2);
	// if (!ad_targ.ad_bossflag) return;
	if (!QI(E(ad_targ)->ad_bossflag))
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_NEVER;
	QSETF(ad_targ, fld::ad_passive_state, 467443, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_targ.ad_passive_mode = ad_MON_PASSIVESTATE_NEVER;
	QSETF(ad_targ, fld::ad_passive_mode, 467445, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_passive.qc:48
void ad_setup_passivestate (int ad_targ)
{
	QCPP_ENTERF(10104, 2);
	float t0;
	// if (ad_check_passivestate_exception(ad_targ)) return;
	t0 = qc::ad_check_passivestate_exception(ad_targ) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_map_passivestate || ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON) {
	t0 = G->ad_map_passivestate != 0.0f;
	if (!QI(t0))
	{
		t0 = E(ad_targ)->ad_passive_state == G->TRUE_;
	}
	if (G->ad_map_passivestate || t0)
	{
		// ad_targ.ad_passive_mode = ad_TRUE;
		QSETF(ad_targ, fld::ad_passive_mode, 467459, G->TRUE_);
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
		QSETF(ad_targ, fld::ad_passive_state, 467461, G->TRUE_);
		// if (ad_targ.ad_passive_resettimer < 1) ad_targ.ad_passive_resettimer = ad_LARGE_TIMER;
		if (E(ad_targ)->ad_passive_resettimer < 1.0f)
		{
			QSETF(ad_targ, fld::ad_passive_resettimer, 467466, G->ad_LARGE_TIMER);
		}
		// if (!ad_targ.ad_passive_resethp) ad_targ.ad_passive_resethp = ad_FALSE;
		if (!QI(E(ad_targ)->ad_passive_resethp))
		{
			QSETF(ad_targ, fld::ad_passive_resethp, 467470, 0.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_ai_passive.qc:65
void ad_trigger_passivestate_event (int ad_targ)
{
	QCPP_ENTERF(10105, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (ad_targ.ad_passive_eventon != "" && ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON)
	t0 = QI(QCPP_SNE(E(ad_targ)->ad_passive_eventon, QSTR(53425, "")));
	if (t0)
	{
		t1 = E(ad_targ)->ad_passive_state == G->TRUE_;
	}
	if (QF(t0) && t1)
	{
		// ad_trigger_strs(ad_targ.ad_passive_eventon, world);
		qc::ad_trigger_strs(QI(QF(E(ad_targ)->ad_passive_eventon)), G->world);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_passive_eventoff != "" && ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_OFF)
	t0 = QI(QCPP_SNE(E(ad_targ)->ad_passive_eventoff, QSTR(53425, "")));
	if (t0)
	{
		t1 = E(ad_targ)->ad_passive_state == G->cVR_OffHand;
	}
	if (QF(t0) && t1)
	{
		// ad_trigger_strs(ad_targ.ad_passive_eventoff, world);
		qc::ad_trigger_strs(QI(QF(E(ad_targ)->ad_passive_eventoff)), G->world);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_passive.qc:76
float ad_check_passivestate_switch (int ad_targ)
{
	QCPP_ENTERF(10106, 3);
	// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON) {
	if (E(ad_targ)->ad_passive_state == G->TRUE_)
	{
		// if (ad_sight_entity_time >= time - 0.1 && !(ad_targ.spawnflags & ad_MON_AMBUSH) )
		if (G->ad_sight_entity_time >= (G->time - 0.100000001f) && !(float)((int)E(ad_targ)->spawnflags & (int)G->TRUE_))
		{
			// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
			QSETF(ad_targ, fld::ad_passive_state, 467506, 0.0f);
			// return ad_FALSE;
			return QRET(0.0f);
		}
		// if (!ad_targ.enemy) return ad_TRUE;
		if (!E(ad_targ)->enemy)
		{
			return QRET(G->TRUE_);
		}
		// else ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
		QSETF(ad_targ, fld::ad_passive_state, 467512, 0.0f);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_passive.qc:95
float ad_check_passivestate_system (int ad_targ)
{
	QCPP_ENTERF(10107, 2);
	float t0;
	// if (ad_check_passivestate_exception(ad_targ)) return ad_FALSE;
	t0 = qc::ad_check_passivestate_exception(ad_targ) != 0.0f;
	if (QI(t0))
	{
		return QRET(0.0f);
	}
	// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_ON) {
	if (E(ad_targ)->ad_passive_state == G->TRUE_)
	{
		// if (ad_enemy_vis) ad_targ.ad_passive_timer = time + ad_targ.ad_passive_resettimer;
		if (G->ad_enemy_vis != 0.0f)
		{
			QSETF(ad_targ, fld::ad_passive_timer, 467527, G->time + E(ad_targ)->ad_passive_resettimer);
		}
		// if (time > ad_targ.ad_passive_timer)
		if (G->time > E(ad_targ)->ad_passive_timer)
		{
			// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
			QSETF(ad_targ, fld::ad_passive_state, 467532, G->AID_LAVA_NAILS_);
		}
		// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_RESET) {
	}
	if (E(ad_targ)->ad_passive_state == G->AID_LAVA_NAILS_)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
		QSETF(ad_targ, fld::ad_passive_state, 467537, G->TRUE_);
		// if (ad_targ.ad_passive_resethp) {
		if (E(ad_targ)->ad_passive_resethp != 0.0f)
		{
			// dprint("\b[MONSTER]\b Passive HP reset!\n");
			QBUILTIN(qb::dprint, QSTR(67577, "......... Passive HP reset!\n"));
			// ad_targ.health = ad_targ.max_health;
			QSETF(ad_targ, fld::health, 467545, E(ad_targ)->max_health);
		}
		// ad_trigger_passivestate_event(ad_targ);
		qc::ad_trigger_passivestate_event(ad_targ);
		// ad_targ.ad_tetherlock = ad_FALSE;
		QSETF(ad_targ, fld::ad_tetherlock, 467549, 0.0f);
		// ad_SUB_removeEnemyTarget(ad_targ);
		qc::ad_SUB_removeEnemyTarget(ad_targ);
		// ad_targ.enemy = ad_targ.goalentity = ad_targ.ad_movetarget = world;
		QSETI(ad_targ, fld::ad_movetarget, 467553, G->world);
		QSETI(ad_targ, fld::goalentity, 467555, G->world);
		QSETI(ad_targ, fld::enemy, 467557, G->world);
		// if (ad_targ.target != "")
		if (QI(QCPP_SNE(E(ad_targ)->target, QSTR(53425, ""))))
		{
			// ad_targ.ad_movetarget = find(world, targetname, ad_targ.target);
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(ad_targ)->target));
			QSETI(ad_targ, fld::ad_movetarget, 467566, I(OFS_RETURN));
		}
		// if (ad_targ.ad_movetarget.ad_classtype == ad_CT_PATHCORNER) {
		if (E(E(ad_targ)->ad_movetarget)->ad_classtype == G->ad_PARTICLE_STYLE_BLASTBELT)
		{
			// ad_targ.goalentity = ad_targ.ad_movetarget;
			QSETI(ad_targ, fld::goalentity, 467573, E(ad_targ)->ad_movetarget);
			// ad_targ.think = ad_targ.ad_th_walk;
			QSETI(ad_targ, fld::think, 467576, E(ad_targ)->ad_th_walk);
			// return ad_TRUE;
			return QRET(G->TRUE_);
		}
		// else ad_targ.think = ad_targ.ad_th_stand;
		QSETI(ad_targ, fld::think, 467580, E(ad_targ)->ad_th_stand);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_ai_passive.qc:143
void ad_change_passivestate (int ad_targ, float ad_targstate)
{
	QCPP_ENTERF(10108, 2);
	float t0;
	// if (ad_check_passivestate_exception(ad_targ)) return;
	t0 = qc::ad_check_passivestate_exception(ad_targ) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.enemy)
	if (E(ad_targ)->enemy)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_RESET;
		QSETF(ad_targ, fld::ad_passive_state, 467591, G->AID_LAVA_NAILS_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_targstate == ad_MON_PASSIVESTATE_TOGGLE) {
	if (ad_targstate == G->VR_ATT_DAGGER_)
	{
		// if (ad_targ.ad_passive_state == ad_MON_PASSIVESTATE_OFF)
		if (E(ad_targ)->ad_passive_state == G->cVR_OffHand)
		{
			// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
			QSETF(ad_targ, fld::ad_passive_state, 467599, G->TRUE_);
			// else ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
		}
		else
		{
			QSETF(ad_targ, fld::ad_passive_state, 467602, 0.0f);
			// else if (ad_targstate == ad_MON_PASSIVESTATE_OFF)
		}
	}
	else if (ad_targstate == G->cVR_OffHand)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
		QSETF(ad_targ, fld::ad_passive_state, 467607, 0.0f);
		// else if (ad_targstate == ad_MON_PASSIVESTATE_ON)
	}
	else if (ad_targstate == G->TRUE_)
	{
		// ad_targ.ad_passive_state = ad_MON_PASSIVESTATE_ON;
		QSETF(ad_targ, fld::ad_passive_state, 467612, G->TRUE_);
		// else return;
	}
	else
	{
		QCPP_LEAVE(); return;
		// ad_trigger_passivestate_event(ad_targ);
	}
	qc::ad_trigger_passivestate_event(ad_targ);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_passive.qc:186
void ad_trigger_monsterpassivestate_use ()
{
	QCPP_ENTERF(10109, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::enemy, 467628, I(OFS_RETURN));
	// while(self.enemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->enemy) break;
		// ad_change_passivestate(self.enemy, self.state);
		qc::ad_change_passivestate(QI(QF(E(G->self)->enemy)), E(G->self)->state);
		// self.enemy = find (self.enemy, targetname, self.target);
		QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 467639, I(OFS_RETURN));
	}
	// }
	// if (self.wait < 0) self.ad_estate = ad_ESTATE_OFF;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 467645, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_ai_passive.qc:204
void ad_trigger_monsterpassivestate ()
{
	QCPP_ENTERF(10110, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGMONATTACK;
	QSETF(G->self, fld::ad_classtype, 467648, G->ad_CT_TRIGMONATTACK);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[MON_PASSIVESTATE]\b No target set, removing\n");
		QBUILTIN(qb::dprint, QSTR(67578, ".................. No target set, removing\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// if (self.state < -1 || self.state > 1) self.state = 0;
	t0 = QI(E(G->self)->state < -1.0f);
	if (!t0)
	{
		t1 = E(G->self)->state > 1.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::state, 467664, 0.0f);
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 467677, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monsterpassivestate_use;
	QSETI(G->self, fld::ad_estate_use, 467679, G->ad_trigger_monsterpassivestate_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 467681, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_check_passivestate_exception ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_passivestate_exception (I(OFS_PARM0));
}
void ad_setup_passivestate_boss ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_passivestate_boss (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_setup_passivestate ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_passivestate (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_trigger_passivestate_event ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_passivestate_event (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_check_passivestate_switch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_passivestate_switch (I(OFS_PARM0));
}
void ad_check_passivestate_system ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_passivestate_system (I(OFS_PARM0));
}
void ad_change_passivestate ()
{
	float *const qg = qcvm->globals;
	qc::ad_change_passivestate (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_trigger_monsterpassivestate_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterpassivestate_use ();
	QCPP_DONEG();
}
void ad_trigger_monsterpassivestate ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterpassivestate ();
	QCPP_DONEG();
}
} // namespace qct
