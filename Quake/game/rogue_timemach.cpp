// rogue_timemach.cpp -- the game code of QuakeC's rogue_timemach.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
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
	int timeChunk;
	glm::vec3 v0;
	// timeChunk = spawn();
	timeChunk = bi::spawn ().ofs ();
	// setmodel(timeChunk, "progs/timegib.mdl");
	bi::setmodel (Ent (timeChunk), qstr::progs_timegib_mdl);
	// timeChunk.solid = SOLID_NOT;
	Ent (timeChunk).set (&qfields::solid, 0.0f);
	// timeChunk.movetype = MOVETYPE_TOSS;
	Ent (timeChunk).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// makevectors(self.owner.angles);
	bi::makevectors (E (self->owner)->angles);
	// setorigin(timeChunk, self.owner.origin + v_forward*84 - v_up * 136);
	v0 = E (self->owner)->origin + (G->v_forward * 84.0f);
	bi::setorigin (Ent (timeChunk), v0 - (G->v_up * 136.0f));
	// timeChunk.velocity = v_up * -50;
	Ent (timeChunk).set (&qfields::velocity, G->v_up * -50.0f);
	// timeChunk.avelocity = '300 300 300';
	Ent (timeChunk).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// timeChunk.angles = self.owner.angles;
	v0 = E (self->owner)->angles;
	Ent (timeChunk).set (&qfields::angles, v0);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NONE);
	qc::sound (self, G->TRUE_, qstr::weapons_r_exp3_wav, 1.0f, G->cVR_OffHand);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, timeChunk.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (timeChunk)->origin);
	// self.owner.frame = 1;
	self->owner.set (&qfields::frame, 1.0f);
	// timeChunk.think = SUB_Remove;
	Ent (timeChunk).set (&qfields::think, G->SUB_Remove);
	// timeChunk.nextthink = time + 5;
	Ent (timeChunk).set (&qfields::nextthink, G->time + 5.0f);
	// };
}

// rogue_timemach.qc:34
void time_stop_shake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_stop_shake);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// rogue_timemach.qc:40
void time_boom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_boom);
	const Ent self = game::self ();
	int t1 = I (86367); // (read before written on a path: the VM's slot)
	int stopShakeEnt, t0;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// if(self.owner.health < 1250 && self.owner.frame > 0)
	t0 = QI (E (self->owner)->health < 1250.0f);
	if (t0)
	{
		t1 = QI (E (self->owner)->frame > 0.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// if(self.owner.skin < 2)
		if (E (self->owner)->skin < 2.0f)
		{
			// self.owner.frame = 2;
			self->owner.set (&qfields::frame, 2.0f);
			// self.owner.skin = 2;
			self->owner.set (&qfields::skin, 2.0f);
		}
		// else if(self.owner.health < 1500)
	}
	else if (E (self->owner)->health < 1500.0f)
	{
		// if(self.owner.frame == 0)
		if (E (self->owner)->frame == 0.0f)
		{
			// time_chunk();
			qc::time_chunk (self);
			// self.owner.frame = 1;
			self->owner.set (&qfields::frame, 1.0f);
			// self.owner.skin = 1;
			self->owner.set (&qfields::skin, 1.0f);
		}
		// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NONE);
	}
	qc::sound (G->self, G->TRUE_, qstr::weapons_r_exp3_wav, 1.0f, G->cVR_OffHand);
	// if(random() < 0.5)
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), self->origin);
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
		qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), self->origin);
		// WriteByte(MSG_BROADCAST, 244);
		qc::WriteByte (to::everyoneLossy (), 244.0f);
		// WriteByte(MSG_BROADCAST, 3);
		qc::WriteByte (to::everyoneLossy (), 3.0f);
		// BecomeExplosion();
	}
	qc::BecomeExplosion (self);
	// stopShakeEnt = spawn();
	stopShakeEnt = bi::spawn ().ofs ();
	// stopShakeEnt.target = self.target;
	Ent (stopShakeEnt).set (&qfields::target, self->target);
	// stopShakeEnt.think = time_stop_shake;
	Ent (stopShakeEnt).set (&qfields::think, G->time_stop_shake);
	// stopShakeEnt.nextthink = time + 0.7;
	Ent (stopShakeEnt).set (&qfields::nextthink, G->time + 0.699999988f);
	// };
}

// rogue_timemach.qc:88
void time_fall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_fall);
	float t0;
	// if(!self.pain_finished)
	if (!QI (self->pain_finished))
	{
		// if(self.origin_z < -20)
		if (self->origin.z < -20.0f)
		{
			// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
			qc::WriteByte (to::everyoneLossy (), G->MOVETYPE_BOUNCE_);
			// WriteCoord(MSG_BROADCAST, self.origin_x);
			qc::WriteCoord (to::everyoneLossy (), self->origin.x);
			// WriteCoord(MSG_BROADCAST, self.origin_y);
			qc::WriteCoord (to::everyoneLossy (), self->origin.y);
			// WriteCoord(MSG_BROADCAST, self.origin_z - 80);
			qc::WriteCoord (to::everyoneLossy (), self->origin.z - 80.0f);
			// self.pain_finished = 1;
			self.set (&qfields::pain_finished, 1.0f);
			// else if(random() < 0.3)
		}
		else
		{
			t0 = qbi::random () < 0.300000012f;
			if (QI (t0))
			{
				// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
				qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
				// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
				qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// WriteVec3(MSG_BROADCAST, self.origin);
				qc::WriteVec3 (to::everyoneLossy (), self->origin);
			}
			// self.velocity_z = self.velocity_z - 5;
		}
	}
	QSETF (self, fld::velocity_z, 393712, self->velocity.z - 5.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = time_fall;
	self.set (&qfields::think, G->time_fall);
	// };
}

// rogue_timemach.qc:114
void time_crash_impl ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_crash_impl);
	const Ent self = game::self ();
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.movetype = MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.velocity = '0 0 -50';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -50.0f));
	// self.avelocity = '15 0 5';
	self.set (&qfields::avelocity, glm::vec3 (15.0f, 0.0f, 5.0f));
	// setsize(self, '0 0 0', '0 0 0');
	bi::setsize (G->self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.think = time_fall;
	self.set (&qfields::think, G->time_fall);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.target = "timeramp";
	self.set (&qfields::target, qstr::timeramp);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// };
}

// rogue_timemach.qc:129
void time_crash_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_crash_think);
	// time_crash_impl();
	qc::time_crash_impl ();
	// }
}

// rogue_timemach.qc:134
void time_crash_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_crash_die);
	// time_crash_impl();
	qc::time_crash_impl ();
	// }
}

// rogue_timemach.qc:139
void time_crash_pain (Ent, float)
{
	const FnFrame frame (fnum::time_crash_pain);
	// time_crash_impl();
	qc::time_crash_impl ();
	// }
}

// rogue_timemach.qc:144
void time_pain_impl (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_pain_impl);
	float painRnd, t0;
	int painEnt, t1;
	glm::vec3 v0;
	// if(self.health > 1100)
	if (self->health > 1100.0f)
	{
		// if(self.pain_finished > time)
		if (self->pain_finished > G->time)
		{
			// return;
			return;
		}
		// painRnd = random();
	}
	painRnd = qbi::random ();
	// if(painRnd < 0.4)
	if (painRnd < 0.400000006f)
	{
		// self.pain_finished = time + 2;
		self.set (&qfields::pain_finished, G->time + 2.0f);
		// painRnd = random();
		painRnd = qbi::random ();
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// painEnt = spawn();
		painEnt = bi::spawn ().ofs ();
		// if(painRnd < 0.33)
		if (painRnd < 0.330000013f)
		{
			// painEnt.origin = self.origin + v_forward*80 - v_up*64;
			v0 = self->origin + (G->v_forward * 80.0f);
			Ent (painEnt).set (&qfields::origin, v0 - (G->v_up * 64.0f));
			// else if(painRnd < 0.66)
		}
		else if (painRnd < 0.660000026f)
		{
			// painEnt.origin = self.origin + v_right*80 - v_up*24;
			v0 = self->origin + (G->v_right * 80.0f);
			Ent (painEnt).set (&qfields::origin, v0 - (G->v_up * 24.0f));
			// else
			// painEnt.origin = self.origin + v_forward*64 - v_up*48 - v_right*48;
		}
		else
		{
			v0 = self->origin + (G->v_forward * 64.0f);
			v0 = v0 - (G->v_up * 48.0f);
			Ent (painEnt).set (&qfields::origin, v0 - (G->v_right * 48.0f));
			// painEnt.target = self.target;
		}
		Ent (painEnt).set (&qfields::target, self->target);
		// painEnt.owner = self;
		Ent (painEnt).set (&qfields::owner, self);
		// painEnt.think = time_boom;
		Ent (painEnt).set (&qfields::think, G->time_boom);
		// painEnt.nextthink = time + 0.2 + random() * 0.3;
		t0 = G->time + 0.200000003f;
		t1 = QI (qbi::random () * 0.300000012f);
		t0 = t0 + QF (t1);
		Ent (painEnt).set (&qfields::nextthink, t0);
	}
	// if(self.health < 1000)
	if (self->health < 1000.0f)
	{
		// self.pain_finished = 0;
		self.set (&qfields::pain_finished, 0.0f);
		// self.th_pain = SUB_NullPain;
		self.set (&qfields::th_pain, G->SUB_NullPain);
		// self.th_die = SUB_Null;
		self.set (&qfields::th_die, G->SUB_Null);
		// cutscene_running = 1;
		G->cutscene_running = 1.0f;
		// return;
		return;
	}
	// }
}

// rogue_timemach.qc:181
void time_pain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::time_pain);
	// time_pain_impl();
	qc::time_pain_impl (self);
	// };
}

// rogue_timemach.qc:186
void time_pain_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::time_pain_die);
	// time_pain_impl();
	qc::time_pain_impl (self);
	// };
}

/*QUAKED item_time_machine (1 1 0) (-64 -64 -144) (64 64 0)
*/
// rogue_timemach.qc:194
void item_time_machine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_time_machine);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/timegib.mdl", "progs/timemach.mdl", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::progs_timegib_mdl, qstr::progs_timemach_mdl, qstr::empty, qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/timemach.mdl");
	bi::precache_model (qstr::progs_timemach_mdl);
	// precache_model("progs/timegib.mdl");
	bi::precache_model (qstr::progs_timegib_mdl);
	// setmodel(self, "progs/timemach.mdl");
	bi::setmodel (self, qstr::progs_timemach_mdl);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.health = 1600;
	self.set (&qfields::health, 1600.0f);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.view_ofs = '0 0 25';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// self.movetype = MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// setsize(self, '-64 -64 -144', '64 64 0');
	bi::setsize (self, glm::vec3 (-64.0f, -64.0f, -144.0f), glm::vec3 (64.0f, 64.0f, 0.0f));
	// self.avelocity = '0 60 0';
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 60.0f, 0.0f));
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.th_stand = SUB_Null;
	self.set (&qfields::th_stand, G->SUB_Null);
	// self.th_walk = SUB_Null;
	self.set (&qfields::th_walk, G->SUB_Null);
	// self.th_run = SUB_Null;
	self.set (&qfields::th_run, G->SUB_Null);
	// self.th_die = time_pain_die;
	self.set (&qfields::th_die, G->time_pain_die);
	// self.th_missile = SUB_Null;
	self.set (&qfields::th_missile, G->SUB_Null);
	// self.th_pain = time_pain;
	self.set (&qfields::th_pain, G->time_pain);
	// theMachine = self;
	G->theMachine = self;
	// };
}

/*QUAKED item_time_core (1 0 0) (-8 -8 -8) (8 8 8)
*/
// rogue_timemach.qc:229
void item_time_core (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_time_core);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/timecore.mdl", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::progs_timecore_mdl, qstr::empty, qstr::empty, qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/timecore.mdl");
	bi::precache_model (qstr::progs_timecore_mdl);
	// setmodel(self, "progs/timecore.mdl");
	bi::setmodel (self, qstr::progs_timecore_mdl);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.avelocity = '60 60 60';
	self.set (&qfields::avelocity, glm::vec3 (60.0f, 60.0f, 60.0f));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void time_chunk ()
{
	float* const qg = qcvm->globals;
	qc::time_chunk (game::self ());
	QCPP_DONEG ();
}
void time_stop_shake ()
{
	float* const qg = qcvm->globals;
	qc::time_stop_shake ();
	QCPP_DONEG ();
}
void time_boom ()
{
	float* const qg = qcvm->globals;
	qc::time_boom ();
	QCPP_DONEG ();
}
void time_fall ()
{
	float* const qg = qcvm->globals;
	qc::time_fall (game::self ());
	QCPP_DONEG ();
}
void time_crash_impl ()
{
	float* const qg = qcvm->globals;
	qc::time_crash_impl ();
	QCPP_DONEG ();
}
void time_crash_think ()
{
	float* const qg = qcvm->globals;
	qc::time_crash_think ();
	QCPP_DONEG ();
}
void time_crash_die ()
{
	float* const qg = qcvm->globals;
	qc::time_crash_die ();
	QCPP_DONEG ();
}
void time_crash_pain ()
{
	float* const qg = qcvm->globals;
	qc::time_crash_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void time_pain_impl ()
{
	float* const qg = qcvm->globals;
	qc::time_pain_impl (game::self ());
	QCPP_DONEG ();
}
void time_pain ()
{
	float* const qg = qcvm->globals;
	qc::time_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void time_pain_die ()
{
	float* const qg = qcvm->globals;
	qc::time_pain_die (game::self ());
	QCPP_DONEG ();
}
void item_time_machine ()
{
	float* const qg = qcvm->globals;
	qc::item_time_machine (game::self ());
	QCPP_DONEG ();
}
void item_time_core ()
{
	float* const qg = qcvm->globals;
	qc::item_time_core (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
