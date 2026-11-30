// rogue_timemach.cpp -- the game code of QuakeC's rogue_timemach.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int skin = 31;
constexpr int target = 90;
constexpr int pain_finished = 476;
constexpr int velocity_z = 18;
constexpr int takedamage = 59;
constexpr int origin = 10;
constexpr int owner = 95;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int health = 48;
constexpr int view_ofs = 62;
constexpr int flags = 76;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int WriteVec3 = 273;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// rogue_timemach.qc:9
void time_chunk ()
{
	QCPP_ENTERF(8180, 1);
	int timeChunk;
	glm::vec3 v0;
	// timeChunk = spawn();
	timeChunk = QBUILTINI(qb::spawn);
	// setmodel(timeChunk, "progs/timegib.mdl");
	QBUILTIN(qb::setmodel, timeChunk, QSTR(62789, "progs/timegib.mdl"));
	// timeChunk.solid = SOLID_NOT;
	QSETF(timeChunk, fld::solid, 393538, 0.0f);
	// timeChunk.movetype = MOVETYPE_TOSS;
	QSETF(timeChunk, fld::movetype, 393540, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// makevectors(self.owner.angles);
	QBUILTIN(qb::makevectors, E(E(G->self)->owner)->angles);
	// setorigin(timeChunk, self.owner.origin + v_forward*84 - v_up * 136);
	v0 = E(E(G->self)->owner)->origin + (G->v_forward * 84.0f);
	QBUILTIN(qb::setorigin, timeChunk, v0 - (G->v_up * 136.0f));
	// timeChunk.velocity = v_up * -50;
	QSETV3(timeChunk, fld::velocity, 393555, G->v_up * -50.0f);
	// timeChunk.avelocity = '300 300 300';
	QSETV3(timeChunk, fld::avelocity, 393557, glm::vec3(300.0f, 300.0f, 300.0f));
	// timeChunk.angles = self.owner.angles;
	v0 = E(E(G->self)->owner)->angles;
	QSETV3(timeChunk, fld::angles, 393561, v0);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NONE);
	qc::sound(G->self, G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->cVR_OffHand);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, timeChunk.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(timeChunk)->origin);
	// self.owner.frame = 1;
	QSETF(E(G->self)->owner, fld::frame, 393579, 1.0f);
	// timeChunk.think = SUB_Remove;
	QSETI(timeChunk, fld::think, 393581, G->SUB_Remove);
	// timeChunk.nextthink = time + 5;
	QSETF(timeChunk, fld::nextthink, 393584, G->time + 5.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:34
void time_stop_shake ()
{
	QCPP_ENTERF(8181, 1);
	// SUB_UseTargets();
	QCPP_CALL(393587, 0, qct::SUB_UseTargets);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(393589, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:40
void time_boom ()
{
	QCPP_ENTERF(8182, 1);
	int t1 = I(86367); // (read before written on a path: the VM's slot)
	int stopShakeEnt, t0;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// if(self.owner.health < 1250 && self.owner.frame > 0)
	t0 = QI(E(E(G->self)->owner)->health < 1250.0f);
	if (t0)
	{
		t1 = QI(E(E(G->self)->owner)->frame > 0.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// if(self.owner.skin < 2)
		if (E(E(G->self)->owner)->skin < 2.0f)
		{
			// self.owner.frame = 2;
			QSETF(E(G->self)->owner, fld::frame, 393606, 2.0f);
			// self.owner.skin = 2;
			QSETF(E(G->self)->owner, fld::skin, 393609, 2.0f);
		}
		// else if(self.owner.health < 1500)
	}
	else if (E(E(G->self)->owner)->health < 1500.0f)
	{
		// if(self.owner.frame == 0)
		if (E(E(G->self)->owner)->frame == 0.0f)
		{
			// time_chunk();
			qc::time_chunk();
			// self.owner.frame = 1;
			QSETF(E(G->self)->owner, fld::frame, 393622, 1.0f);
			// self.owner.skin = 1;
			QSETF(E(G->self)->owner, fld::skin, 393625, 1.0f);
		}
		// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NONE);
	}
	qc::sound(G->self, G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->cVR_OffHand);
	// if(random() < 0.5)
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION2);
		qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// WriteByte(MSG_BROADCAST, 244);
		qc::WriteByte(G->cVR_OffHand, 244.0f);
		// WriteByte(MSG_BROADCAST, 3);
		qc::WriteByte(G->cVR_OffHand, 3.0f);
		// BecomeExplosion();
	}
	qc::BecomeExplosion();
	// stopShakeEnt = spawn();
	stopShakeEnt = QBUILTINI(qb::spawn);
	// stopShakeEnt.target = self.target;
	QSETI(stopShakeEnt, fld::target, 393665, E(G->self)->target);
	// stopShakeEnt.think = time_stop_shake;
	QSETI(stopShakeEnt, fld::think, 393667, G->time_stop_shake);
	// stopShakeEnt.nextthink = time + 0.7;
	QSETF(stopShakeEnt, fld::nextthink, 393670, G->time + 0.699999988f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:88
void time_fall ()
{
	QCPP_ENTERF(8183, 2);
	float t0;
	// if(!self.pain_finished)
	if (!QI(E(G->self)->pain_finished))
	{
		// if(self.origin_z < -20)
		if (E(G->self)->origin.z < -20.0f)
		{
			// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
			qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
			// WriteCoord(MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord(MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord(MSG_BROADCAST, self.origin_z - 80);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z - 80.0f);
			// self.pain_finished = 1;
			QSETF(G->self, fld::pain_finished, 393695, 1.0f);
			// else if(random() < 0.3)
		}
		else
		{
			t0 = qbi::random() < 0.300000012f;
			if (QI(t0))
			{
				// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
				qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
				// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
				qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// WriteVec3(MSG_BROADCAST, self.origin);
				QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
			}
			// self.velocity_z = self.velocity_z - 5;
		}
	}
	QSETF(G->self, fld::velocity_z, 393712, E(G->self)->velocity.z - 5.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 393715, G->time + 0.100000001f);
	// self.think = time_fall;
	QSETI(G->self, fld::think, 393717, G->time_fall);
	// };
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:114
void time_crash_impl ()
{
	QCPP_ENTERF(8184, 14);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 393720, 0.0f);
	// self.movetype = MOVETYPE_FLY;
	QSETF(G->self, fld::movetype, 393722, G->AID_LAVA_NAILS_);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 393724, 0.0f);
	// self.velocity = '0 0 -50';
	QSETV3(G->self, fld::velocity, 393726, glm::vec3(0.0f, 0.0f, -50.0f));
	// self.avelocity = '15 0 5';
	QSETV3(G->self, fld::avelocity, 393728, glm::vec3(15.0f, 0.0f, 5.0f));
	// setsize(self, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// self.think = time_fall;
	QSETI(G->self, fld::think, 393734, G->time_fall);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 393737, G->time + 0.100000001f);
	// self.target = "timeramp";
	QSETI(G->self, fld::target, 393739, QSTR(62796, "timeramp"));
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// };
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:129
void time_crash_think ()
{
	QCPP_ENTERF(8185, 1);
	// time_crash_impl();
	QCPP_CALL(393743, 0, qct::time_crash_impl);
	// }
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:134
void time_crash_die ()
{
	QCPP_ENTERF(8186, 1);
	// time_crash_impl();
	QCPP_CALL(393745, 0, qct::time_crash_impl);
	// }
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:139
void time_crash_pain (int, float)
{
	QCPP_ENTERF(8187, 1);
	// time_crash_impl();
	qc::time_crash_impl();
	// }
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:144
void time_pain_impl ()
{
	QCPP_ENTERF(8188, 3);
	float painRnd, t0;
	int painEnt, t1;
	glm::vec3 v0;
	// if(self.health > 1100)
	if (E(G->self)->health > 1100.0f)
	{
		// if(self.pain_finished > time)
		if (E(G->self)->pain_finished > G->time)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// painRnd = random();
	}
	painRnd = qbi::random();
	// if(painRnd < 0.4)
	if (painRnd < 0.400000006f)
	{
		// self.pain_finished = time + 2;
		QSETF(G->self, fld::pain_finished, 393761, G->time + 2.0f);
		// painRnd = random();
		painRnd = qbi::random();
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// painEnt = spawn();
		painEnt = QBUILTINI(qb::spawn);
		// if(painRnd < 0.33)
		if (painRnd < 0.330000013f)
		{
			// painEnt.origin = self.origin + v_forward*80 - v_up*64;
			v0 = E(G->self)->origin + (G->v_forward * 80.0f);
			QSETV3(painEnt, fld::origin, 393776, v0 - (G->v_up * 64.0f));
			// else if(painRnd < 0.66)
		}
		else if (painRnd < 0.660000026f)
		{
			// painEnt.origin = self.origin + v_right*80 - v_up*24;
			v0 = E(G->self)->origin + (G->v_right * 80.0f);
			QSETV3(painEnt, fld::origin, 393786, v0 - (G->v_up * 24.0f));
			// else
			// painEnt.origin = self.origin + v_forward*64 - v_up*48 - v_right*48;
		}
		else
		{
			v0 = E(G->self)->origin + (G->v_forward * 64.0f);
			v0 = v0 - (G->v_up * 48.0f);
			QSETV3(painEnt, fld::origin, 393796, v0 - (G->v_right * 48.0f));
			// painEnt.target = self.target;
		}
		QSETI(painEnt, fld::target, 393799, E(G->self)->target);
		// painEnt.owner = self;
		QSETI(painEnt, fld::owner, 393801, G->self);
		// painEnt.think = time_boom;
		QSETI(painEnt, fld::think, 393803, G->time_boom);
		// painEnt.nextthink = time + 0.2 + random() * 0.3;
		t0 = G->time + 0.200000003f;
		t1 = QI(qbi::random() * 0.300000012f);
		t0 = t0 + QF(t1);
		QSETF(painEnt, fld::nextthink, 393809, t0);
	}
	// if(self.health < 1000)
	if (E(G->self)->health < 1000.0f)
	{
		// self.pain_finished = 0;
		QSETF(G->self, fld::pain_finished, 393814, 0.0f);
		// self.th_pain = SUB_NullPain;
		QSETI(G->self, fld::th_pain, 393816, G->SUB_NullPain);
		// self.th_die = SUB_Null;
		QSETI(G->self, fld::th_die, 393818, G->SUB_Null);
		// cutscene_running = 1;
		G->cutscene_running = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// }
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:181
void time_pain (int, float)
{
	QCPP_ENTERF(8189, 1);
	// time_pain_impl();
	qc::time_pain_impl();
	// };
	QCPP_LEAVE(); return;
}

// rogue_timemach.qc:186
void time_pain_die ()
{
	QCPP_ENTERF(8190, 1);
	// time_pain_impl();
	QCPP_CALL(393825, 0, qct::time_pain_impl);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_time_machine (1 1 0) (-64 -64 -144) (64 64 0)
*/
// rogue_timemach.qc:194
void item_time_machine ()
{
	QCPP_ENTERF(8191, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/timegib.mdl", "progs/timemach.mdl", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62789, "progs/timegib.mdl"), QSTR(62797, "progs/timemach.mdl"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/timemach.mdl");
	QBUILTIN(qb::precache_model, QSTR(62797, "progs/timemach.mdl"));
	// precache_model("progs/timegib.mdl");
	QBUILTIN(qb::precache_model, QSTR(62789, "progs/timegib.mdl"));
	// setmodel(self, "progs/timemach.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62797, "progs/timemach.mdl"));
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 393850, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 393852, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.health = 1600;
	QSETF(G->self, fld::health, 393854, 1600.0f);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 393856, G->TRUE_);
	// self.view_ofs = '0 0 25';
	QSETV3(G->self, fld::view_ofs, 393858, glm::vec3(0.0f, 0.0f, 25.0f));
	// self.movetype = MOVETYPE_FLY;
	QSETF(G->self, fld::movetype, 393860, G->AID_LAVA_NAILS_);
	// setsize(self, '-64 -64 -144', '64 64 0');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-64.0f, -64.0f, -144.0f), glm::vec3(64.0f, 64.0f, 0.0f));
	// self.avelocity = '0 60 0';
	QSETV3(G->self, fld::avelocity, 393866, glm::vec3(0.0f, 60.0f, 0.0f));
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 393870, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.th_stand = SUB_Null;
	QSETI(G->self, fld::th_stand, 393872, G->SUB_Null);
	// self.th_walk = SUB_Null;
	QSETI(G->self, fld::th_walk, 393874, G->SUB_Null);
	// self.th_run = SUB_Null;
	QSETI(G->self, fld::th_run, 393876, G->SUB_Null);
	// self.th_die = time_pain_die;
	QSETI(G->self, fld::th_die, 393878, G->time_pain_die);
	// self.th_missile = SUB_Null;
	QSETI(G->self, fld::th_missile, 393880, G->SUB_Null);
	// self.th_pain = time_pain;
	QSETI(G->self, fld::th_pain, 393882, G->time_pain);
	// theMachine = self;
	G->theMachine = G->self;
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_time_core (1 0 0) (-8 -8 -8) (8 8 8)
*/
// rogue_timemach.qc:229
void item_time_core ()
{
	QCPP_ENTERF(8192, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/timecore.mdl", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62804, "progs/timecore.mdl"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/timecore.mdl");
	QBUILTIN(qb::precache_model, QSTR(62804, "progs/timecore.mdl"));
	// setmodel(self, "progs/timecore.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62804, "progs/timecore.mdl"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 393907, 0.0f);
	// self.movetype = MOVETYPE_FLY;
	QSETF(G->self, fld::movetype, 393909, G->AID_LAVA_NAILS_);
	// self.avelocity = '60 60 60';
	QSETV3(G->self, fld::avelocity, 393911, glm::vec3(60.0f, 60.0f, 60.0f));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void time_chunk ()
{
	float *const qg = qcvm->globals;
	qc::time_chunk ();
	QCPP_DONEG();
}
void time_stop_shake ()
{
	float *const qg = qcvm->globals;
	qc::time_stop_shake ();
	QCPP_DONEG();
}
void time_boom ()
{
	float *const qg = qcvm->globals;
	qc::time_boom ();
	QCPP_DONEG();
}
void time_fall ()
{
	float *const qg = qcvm->globals;
	qc::time_fall ();
	QCPP_DONEG();
}
void time_crash_impl ()
{
	float *const qg = qcvm->globals;
	qc::time_crash_impl ();
	QCPP_DONEG();
}
void time_crash_think ()
{
	float *const qg = qcvm->globals;
	qc::time_crash_think ();
	QCPP_DONEG();
}
void time_crash_die ()
{
	float *const qg = qcvm->globals;
	qc::time_crash_die ();
	QCPP_DONEG();
}
void time_crash_pain ()
{
	float *const qg = qcvm->globals;
	qc::time_crash_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void time_pain_impl ()
{
	float *const qg = qcvm->globals;
	qc::time_pain_impl ();
	QCPP_DONEG();
}
void time_pain ()
{
	float *const qg = qcvm->globals;
	qc::time_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void time_pain_die ()
{
	float *const qg = qcvm->globals;
	qc::time_pain_die ();
	QCPP_DONEG();
}
void item_time_machine ()
{
	float *const qg = qcvm->globals;
	qc::item_time_machine ();
	QCPP_DONEG();
}
void item_time_core ()
{
	float *const qg = qcvm->globals;
	qc::item_time_core ();
	QCPP_DONEG();
}
} // namespace qct
