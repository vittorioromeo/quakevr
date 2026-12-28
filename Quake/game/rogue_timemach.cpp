// rogue_timemach.cpp -- the game code of QuakeC's rogue_timemach.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_timemach.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int velocity_z = 18;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int time_chunk = 8180;
constexpr int time_stop_shake = 8181;
constexpr int time_boom = 8182;
constexpr int time_fall = 8183;
constexpr int time_crash_impl = 8184;
constexpr int time_crash_think = 8185;
constexpr int time_crash_die = 8186;
constexpr int time_crash_pain = 8187;
constexpr int time_pain_impl = 8188;
constexpr int time_pain = 8189;
constexpr int time_pain_die = 8190;
constexpr int item_time_machine = 8191;
constexpr int item_time_core = 8192;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_timecore_mdl {62804}; // "progs/timecore.mdl"
constexpr game::StrImm progs_timegib_mdl {62789}; // "progs/timegib.mdl"
constexpr game::StrImm progs_timemach_mdl {62797}; // "progs/timemach.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm timeramp {62796}; // "timeramp"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_timemach.qc:9
void time_chunk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_chunk);
	int timeChunk = bi::spawn ().ofs ();
	bi::setmodel (Ent (timeChunk), qstr::progs_timegib_mdl);
	Ent (timeChunk).set (&qfields::solid, qk::SOLID_NOT);
	Ent (timeChunk).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::makevectors (E (self->owner)->angles);
	glm::vec3 v0 = E (self->owner)->origin + (G->v_forward * 84.0f);
	bi::setorigin (Ent (timeChunk), v0 - (G->v_up * 136.0f));
	Ent (timeChunk).set (&qfields::velocity, G->v_up * -50.0f);
	Ent (timeChunk).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	v0 = E (self->owner)->angles;
	Ent (timeChunk).set (&qfields::angles, v0);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_r_exp3_wav, 1.0f, qk::ATTN_NONE);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (timeChunk)->origin);
	self->owner.set (&qfields::frame, 1.0f);
	Ent (timeChunk).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (timeChunk).set (&qfields::nextthink, G->time + 5.0f);
}

// rogue_timemach.qc:34
void time_stop_shake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_stop_shake);
	qc::SUB_UseTargets ();
	bi::remove (G->self);
}

// rogue_timemach.qc:40
void time_boom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_boom);
	const Ent self = game::self ();
	qc::SUB_UseTargets ();
	if ((E (self->owner)->health < 1250.0f) && (E (self->owner)->frame > 0.0f))
	{
		if (E (self->owner)->skin < 2.0f)
		{
			self->owner.set (&qfields::frame, 2.0f);
			self->owner.set (&qfields::skin, 2.0f);
		}
	}
	else if (E (self->owner)->health < 1500.0f)
	{
		if (E (self->owner)->frame == 0.0f)
		{
			qc::time_chunk (self);
			self->owner.set (&qfields::frame, 1.0f);
			self->owner.set (&qfields::skin, 1.0f);
		}
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_r_exp3_wav, 1.0f, qk::ATTN_NONE);
	if (qbi::random () < 0.5f)
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
		qc::WriteVec3 (to::everyoneLossy (), self->origin);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION2);
		qc::WriteVec3 (to::everyoneLossy (), self->origin);
		qc::WriteByte (to::everyoneLossy (), 244.0f);
		qc::WriteByte (to::everyoneLossy (), 3.0f);
	}
	qc::BecomeExplosion (self);
	int stopShakeEnt = bi::spawn ().ofs ();
	Ent (stopShakeEnt).set (&qfields::target, self->target);
	Ent (stopShakeEnt).set (&qfields::think, game::Fn (fnum::time_stop_shake));
	Ent (stopShakeEnt).set (&qfields::nextthink, G->time + 0.699999988f);
}

// rogue_timemach.qc:88
void time_fall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_fall);
	if (!QI (self->pain_finished))
	{
		if (self->origin.z < -20.0f)
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_LAVASPLASH);
			qc::WriteCoord (to::everyoneLossy (), self->origin.x);
			qc::WriteCoord (to::everyoneLossy (), self->origin.y);
			qc::WriteCoord (to::everyoneLossy (), self->origin.z - 80.0f);
			self.set (&qfields::pain_finished, 1.0f);
		}
		else
		{
			if (qbi::random () < 0.300000012f)
			{
				qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
				qc::WriteVec3 (to::everyoneLossy (), self->origin);
			}
		}
	}
	QSETF (self, fld::velocity_z, 393712, self->velocity.z - 5.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::time_fall));
}

// rogue_timemach.qc:114
void time_crash_impl ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_crash_impl);
	const Ent self = game::self ();
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -50.0f));
	self.set (&qfields::avelocity, glm::vec3 (15.0f, 0.0f, 5.0f));
	bi::setsize (G->self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::think, game::Fn (fnum::time_fall));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::target, qstr::timeramp);
	qc::SUB_UseTargets ();
}

// rogue_timemach.qc:129
void time_crash_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_crash_think);
	qc::time_crash_impl ();
}

// rogue_timemach.qc:134
void time_crash_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_crash_die);
	qc::time_crash_impl ();
}

// rogue_timemach.qc:139
void time_crash_pain (Ent, float)
{
	const FnFrame frame (fnum::time_crash_pain);
	qc::time_crash_impl ();
}

// rogue_timemach.qc:144
void time_pain_impl (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_pain_impl);
	if (self->health > 1100.0f)
	{
		if (self->pain_finished > G->time)
		{
			return;
		}
	}
	float painRnd = qbi::random ();
	if (painRnd < 0.400000006f)
	{
		self.set (&qfields::pain_finished, G->time + 2.0f);
		painRnd = qbi::random ();
		bi::makevectors (self->angles);
		int painEnt = bi::spawn ().ofs ();
		if (painRnd < 0.330000013f)
		{
			Ent (painEnt).set (&qfields::origin, (self->origin + (G->v_forward * 80.0f)) - (G->v_up * 64.0f));
		}
		else if (painRnd < 0.660000026f)
		{
			Ent (painEnt).set (&qfields::origin, (self->origin + (G->v_right * 80.0f)) - (G->v_up * 24.0f));
		}
		else
		{
			Ent (painEnt).set (&qfields::origin,
			                   ((self->origin + (G->v_forward * 64.0f)) - (G->v_up * 48.0f)) - (G->v_right * 48.0f));
		}
		Ent (painEnt).set (&qfields::target, self->target);
		Ent (painEnt).set (&qfields::owner, self);
		Ent (painEnt).set (&qfields::think, game::Fn (fnum::time_boom));
		Ent (painEnt).set (&qfields::nextthink, (G->time + 0.200000003f) + (qbi::random () * 0.300000012f));
	}
	if (self->health < 1000.0f)
	{
		self.set (&qfields::pain_finished, 0.0f);
		self.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
		self.set (&qfields::th_die, game::Fn (fnum::SUB_Null));
		G->cutscene_running = 1.0f;
		return;
	}
}

// rogue_timemach.qc:181
void time_pain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::time_pain);
	qc::time_pain_impl (self);
}

// rogue_timemach.qc:186
void time_pain_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_pain_die);
	qc::time_pain_impl (self);
}

/*QUAKED item_time_machine (1 1 0) (-64 -64 -144) (64 64 0)
*/
// rogue_timemach.qc:194
void item_time_machine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_time_machine);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_timegib_mdl, qstr::progs_timemach_mdl, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_timemach_mdl);
	bi::precache_model (qstr::progs_timegib_mdl);
	bi::setmodel (self, qstr::progs_timemach_mdl);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self.set (&qfields::health, 1600.0f);
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	bi::setsize (self, glm::vec3 (-64.0f, -64.0f, -144.0f), glm::vec3 (64.0f, 64.0f, 0.0f));
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 60.0f, 0.0f));
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_MONSTER));
	self.set (&qfields::th_stand, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_walk, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_run, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_die, game::Fn (fnum::time_pain_die));
	self.set (&qfields::th_missile, game::Fn (fnum::SUB_Null));
	self.set (&qfields::th_pain, game::Fn (fnum::time_pain));
	G->theMachine = self;
}

/*QUAKED item_time_core (1 0 0) (-8 -8 -8) (8 8 8)
*/
// rogue_timemach.qc:229
void item_time_core (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_time_core);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_timecore_mdl, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_timecore_mdl);
	bi::setmodel (self, qstr::progs_timecore_mdl);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	self.set (&qfields::avelocity, glm::vec3 (60.0f, 60.0f, 60.0f));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
