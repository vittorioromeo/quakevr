// subs.cpp -- the game code of QuakeC's subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int movedir = 96;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int think1 = 520;
constexpr int finaldest = 521;
constexpr int think = 44;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int avelocity = 22;
constexpr int finalangle = 524;
constexpr int delayedThink = 1094;
constexpr int classname = 28;
constexpr int enemy = 75;
constexpr int message = 99;
constexpr int killtarget = 459;
constexpr int target = 90;
constexpr int targetname = 91;
constexpr int spawnflags = 89;
constexpr int use = 43;
constexpr int owner = 95;
constexpr int cnt = 519;
constexpr int attack_finished = 475;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int objerror = 10;
constexpr int setorigin = 3;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// subs.qc:3
void SUB_Null ()
{
	QCPP_ENTERF(879, 1);
	// void() SUB_Null = {};
	QCPP_LEAVE(); return;
}

// subs.qc:4
void SUB_NullPain (int, float)
{
	QCPP_ENTERF(880, 1);
	// void(entity attacker, float damage) SUB_NullPain = {};
	QCPP_LEAVE(); return;
}

// subs.qc:6
void SUB_Remove ()
{
	QCPP_ENTERF(881, 2);
	// void() SUB_Remove = {remove(self);};
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(101115, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// subs.qc:14
void SetMovedir ()
{
	QCPP_ENTERF(882, 1);
	float t0;
	// if(MG_ExplicitMoveDir()) { self.angles = '0 0 0'; return; }
	t0 = qc::MG_ExplicitMoveDir() != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::angles, 101120, glm::vec3(0.0f, 0.0f, 0.0f));
		QCPP_LEAVE(); return;
	}
	// if(self.angles == '0 -1 0')
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		// self.movedir = '0 0 1';
		QSETV3(G->self, fld::movedir, 101126, glm::vec3(0.0f, 0.0f, 1.0f));
		// else if(self.angles == '0 -2 0')
	}
	else if (qveq(E(G->self)->angles, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		// self.movedir = '0 0 -1';
		QSETV3(G->self, fld::movedir, 101132, glm::vec3(0.0f, 0.0f, -1.0f));
		// else
		// makevectors(self.angles);
	}
	else
	{
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.movedir = v_forward;
		QSETV3(G->self, fld::movedir, 101137, G->v_forward);
		// self.angles = '0 0 0';
	}
	QSETV3(G->self, fld::angles, 101139, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:35
void InitTrigger ()
{
	QCPP_ENTERF(883, 3);
	// if(self.angles != '0 0 0')
	if (qvne(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// SetMovedir();
		qc::SetMovedir();
	}
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 101146, G->TRUE_);
	// setmodel(self, self.model);    // set size and link into world
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 101151, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 101153, 0.0f);
	// self.model = "";
	QSETI(G->self, fld::model, 101155, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:56
void SUB_CalcMoveEnt (int ent, glm::vec3 tdest, float tspeed, int func)
{
	QCPP_ENTERF(884, 6);
	int stemp;
	// stemp = self;
	stemp = G->self;
	// self = ent;
	G->self = ent;
	// SUB_CalcMove (tdest, tspeed, func);
	qc::SUB_CalcMove(tdest, tspeed, func);
	// self = stemp;
	G->self = stemp;
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:66
void SUB_CalcMove (glm::vec3 tdest, float tspeed, int func)
{
	QCPP_ENTERF(885, 1);
	float len, traveltime;
	glm::vec3 vdestdelta, v0;
	// if(!tspeed)
	if (!QI(tspeed))
	{
		// objerror("No speed is defined!");
		QBUILTIN(qb::objerror, QSTR(54046, "No speed is defined!"));
	}
	// self.think1 = func;
	QSETI(G->self, fld::think1, 101169, func);
	// self.finaldest = tdest;
	QSETV3(G->self, fld::finaldest, 101171, tdest);
	// self.think = SUB_CalcMoveDone;
	QSETI(G->self, fld::think, 101173, G->SUB_CalcMoveDone);
	// if(tdest == self.origin)
	if (qveq(tdest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 101178, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = self.ltime + 0.1;
		QSETF(G->self, fld::nextthink, 101182, E(G->self)->ltime + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// vdestdelta = tdest - self.origin;
	vdestdelta = tdest - E(G->self)->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen(vdestdelta);
	// traveltime = len / tspeed;
	traveltime = len / tspeed;
	// if(traveltime < 0.1)
	if (traveltime < 0.100000001f)
	{
		// traveltime = 0.1;
		traveltime = 0.100000001f;
	}
	// self.nextthink = self.ltime + traveltime;
	QSETF(G->self, fld::nextthink, 101196, E(G->self)->ltime + traveltime);
	// self.velocity = vdestdelta * (1/traveltime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / traveltime);
	QSETV3(G->self, fld::velocity, 101200, v0);
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:114
void SUB_CalcMoveDone ()
{
	QCPP_ENTERF(886, 3);
	// setorigin(self, self.finaldest);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->finaldest);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 101206, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 101208, -1.0f);
	// if(self.think1)
	if (E(G->self)->think1)
	{
		// self.think1();
		QCALLD(E(G->self)->think1);
	}
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:134
void SUB_CalcAngleMoveEnt (int ent, glm::vec3 destangle, float tspeed, int func)
{
	QCPP_ENTERF(887, 6);
	int stemp;
	// stemp = self;
	stemp = G->self;
	// self = ent;
	G->self = ent;
	// SUB_CalcAngleMove (destangle, tspeed, func);
	qc::SUB_CalcAngleMove(destangle, tspeed, func);
	// self = stemp;
	G->self = stemp;
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:143
void SUB_CalcAngleMove (glm::vec3 destangle, float tspeed, int func)
{
	QCPP_ENTERF(888, 1);
	float len, traveltime;
	glm::vec3 destdelta, v0;
	// if(!tspeed)
	if (!QI(tspeed))
	{
		// objerror("No speed is defined!");
		QBUILTIN(qb::objerror, QSTR(54046, "No speed is defined!"));
	}
	// destdelta = destangle - self.angles;
	destdelta = destangle - E(G->self)->angles;
	// len = vlen(destdelta);
	len = qbi::vlen(destdelta);
	// traveltime = len / tspeed;
	traveltime = len / tspeed;
	// self.nextthink = self.ltime + traveltime;
	QSETF(G->self, fld::nextthink, 101234, E(G->self)->ltime + traveltime);
	// self.avelocity = destdelta * (1 / traveltime);
	v0 = destdelta * (1.0f / traveltime);
	QSETV3(G->self, fld::avelocity, 101238, v0);
	// self.think1 = func;
	QSETI(G->self, fld::think1, 101240, func);
	// self.finalangle = destangle;
	QSETV3(G->self, fld::finalangle, 101242, destangle);
	// self.think = SUB_CalcAngleMoveDone;
	QSETI(G->self, fld::think, 101244, G->SUB_CalcAngleMoveDone);
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:176
void SUB_CalcAngleMoveDone ()
{
	QCPP_ENTERF(889, 9);
	// self.angles = self.finalangle;
	QSETV3(G->self, fld::angles, 101248, E(G->self)->finalangle);
	// self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 101250, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 101252, -1.0f);
	// if(self.think1)
	if (E(G->self)->think1)
	{
		// self.think1();
		QCALLD(E(G->self)->think1);
	}
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:191
void DelayThink ()
{
	QCPP_ENTERF(890, 2);
	float t0;
	int t1 = I(78229); // (read before written on a path: the VM's slot)
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// if(!MG_WorldCampaign() && self.owner.delayedThink == self) self.owner.delayedThink = world;
	t0 = !qc::MG_WorldCampaign();
	if (QI(t0))
	{
		t1 = QI(E(E(G->self)->owner)->delayedThink == G->self);
	}
	if (t0 && QF(t1))
	{
		QSETI(E(G->self)->owner, fld::delayedThink, 101270, G->world);
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:204
void Honey_KillTarget (int t)
{
	QCPP_ENTERF(891, 2);
	float t1;
	int t0;
	// if(t.delayedThink) remove(t.delayedThink);
	if (E(t)->delayedThink)
	{
		QBUILTIN(qb::remove, QF(E(t)->delayedThink));
	}
	// if(t.classname == "func_button"){
	if (QCPP_SEQ(E(t)->classname, QSTR(54047, "func_button")))
	{
		// if(t.spawnflags & 1){ //Disableable button spawnflag
		if ((float)((int)E(t)->spawnflags & (int)1.0f) != 0.0f)
		{
			// button_disable(t);
			qc::button_disable(t);
			// }else{
			goto s101321;
		}
		// remove(t);
		QBUILTIN(qb::remove, t);
		// };
		QCPP_LEAVE(); return;
	}
	// }else if(t.classname == "func_door_secret"){
	if (QCPP_SEQ(E(t)->classname, QSTR(54048, "func_door_secret")))
	{
		// if(t.velocity != '0 0 0')
		if (qvne(E(t)->velocity, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// sound(t, CHAN_VOICE, t.noise3, 1, ATTN_NORM);
			qc::sound(t, G->VR_ATT_DAGGER_, QI(QF(E(t)->noise3)), 1.0f, G->TRUE_);
		}
		// remove(t);
		QBUILTIN(qb::remove, t);
		// };
		QCPP_LEAVE(); return;
	}
	// }else if(t.flags & FL_MONSTER && t.health > 0){
	t0 = QI((float)((int)E(t)->flags & (int)G->FL_MONSTER_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = E(t)->health > 0.0f;
	}
	if (QF(t0) && t1)
	{
		// Killed (t, activator);
		qc::Killed(t, G->activator);
		// };
		QCPP_LEAVE(); return;
	}
	// remove (t);
	QBUILTIN(qb::remove, t);
	// };
s101321:
	QCPP_LEAVE(); return;
}

// subs.qc:226
void SUB_KillTarget (int t)
{
	QCPP_ENTERF(892, 1);
	bool t0;
	// if(MG_WorldCampaign()) MG_KillTarget(t); else Honey_KillTarget(t);
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (t0)
	{
		qc::MG_KillTarget(t);
		// };
		QCPP_LEAVE(); return;
	}
	// if(MG_WorldCampaign()) MG_KillTarget(t); else Honey_KillTarget(t);
	qc::Honey_KillTarget(t);
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:250
void SUB_UseTargets ()
{
	QCPP_ENTERF(893, 1);
	float t0;
	int t1 = I(78229); // (read before written on a path: the VM's slot)
	int t, stemp, otemp, act;
	// AD_ShareActivator(); // AD support: AD's entities it fires read AD's activator (vr_ad_bridge.qc)
	qc::AD_ShareActivator();
	// if(self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.classname = "DelayedUse";
		QSETI(t, fld::classname, 101337, QSTR(54049, "DelayedUse"));
		// t.nextthink = time + self.delay;
		QSETF(t, fld::nextthink, 101341, G->time + E(G->self)->delay);
		// t.think = DelayThink;
		QSETI(t, fld::think, 101343, G->DelayThink);
		// t.enemy = activator;
		QSETI(t, fld::enemy, 101345, G->activator);
		// t.message = self.message;
		QSETI(t, fld::message, 101348, E(G->self)->message);
		// t.killtarget = self.killtarget;
		QSETI(t, fld::killtarget, 101351, E(G->self)->killtarget);
		// t.target = self.target;
		QSETI(t, fld::target, 101354, E(G->self)->target);
		// if(MG_WorldCampaign()) {
		t0 = qc::MG_WorldCampaign() != 0.0f;
		if (QI(t0))
		{
			// t.targetname = self.targetname;
			QSETI(t, fld::targetname, 101360, E(G->self)->targetname);
			// t.spawnflags = self.spawnflags;
			QSETF(t, fld::spawnflags, 101363, E(G->self)->spawnflags);
			// t.use = SUB_Null;
			QSETI(t, fld::use, 101365, G->SUB_Null);
			// return;
			QCPP_LEAVE(); return;
		}
		// t.owner = self;
		QSETI(t, fld::owner, 101368, G->self);
		// self.delayedThink = t;
		QSETI(G->self, fld::delayedThink, 101370, t);
		// return;
		QCPP_LEAVE(); return;
	}
	// if((activator.classname == "player" || MG_MessageAll(self)) && self.message != "")
	t0 = QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player")) || qc::MG_MessageAll(G->self);
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->message, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// if(MG_MessageAll(self)) MG_PrintAll(self.message);
		t0 = qc::MG_MessageAll(G->self) != 0.0f;
		if (QI(t0))
		{
			qc::MG_PrintAll(QI(QF(E(G->self)->message)));
			// else centerprint(activator, self.message);
		}
		else
		{
			qc::centerprint(G->activator, QI(QF(E(G->self)->message)));
			// if(!self.noise)
		}
		if (QCPP_SNOT(E(G->self)->noise))
		{
			// sound(activator, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
			qc::sound(G->activator, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
		}
		// if(self.killtarget != NULLSTR)
	}
	if (QI(QCPP_SNE(E(G->self)->killtarget, I(616))))
	{
		// t = find(world, targetname, self.killtarget);
		t = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->killtarget));
		// while(t)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!t) break;
			// SUB_KillTarget(t);
			qc::SUB_KillTarget(t);
			// t = find(t, targetname, self.killtarget);
			t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->killtarget));
		}
		// }
	}
	// if(self.target != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->target, I(616))))
	{
		// act = activator;
		act = G->activator;
		// t = world;
		t = G->world;
		// t = find(t, targetname, self.target);
		for (;;)
		{
			QCPP_LOOP(4);
			t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->target));
			// if(!t)
			if (!t)
			{
				// };
				QCPP_LEAVE(); return;
			}
			// stemp = self;
			stemp = G->self;
			// otemp = other;
			otemp = G->other;
			// self = t;
			G->self = t;
			// other = stemp;
			G->other = stemp;
			// if(self.use != SUB_Null)
			if (E(G->self)->use != G->SUB_Null)
			{
				// if(self.use)
				if (E(G->self)->use)
				{
					// self.use();
					QCALLD(E(G->self)->use);
				}
				// self = stemp;
			}
			G->self = stemp;
			// other = otemp;
			G->other = otemp;
			// activator = act;
			G->activator = act;
		}
		// } while(1);
	}
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:350
void SUB_AttackFinished (float normal)
{
	QCPP_ENTERF(894, 4);
	// self.cnt = 0;        // refire count for nightmare
	QSETF(G->self, fld::cnt, 101448, 0.0f);
	// if(skill != 3)
	if (G->skill != 3.0f)
	{
		// self.attack_finished = time + normal;
		QSETF(G->self, fld::attack_finished, 101453, G->time + normal);
	}
	// };
	QCPP_LEAVE(); return;
}

// subs.qc:359
void SUB_CheckRefire (int thinkst)
{
	QCPP_ENTERF(895, 2);
	float t0;
	// if(skill != 3)
	if (G->skill != 3.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.cnt == 1)
	if (E(G->self)->cnt == 1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!visible (self.enemy))
	t0 = qc::visible(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cnt = 1;
	QSETF(G->self, fld::cnt, 101468, 1.0f);
	// self.think = thinkst;
	QSETI(G->self, fld::think, 101470, thinkst);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void SUB_Null ()
{
	float *const qg = qcvm->globals;
	qc::SUB_Null ();
	QCPP_DONEG();
}
void SUB_NullPain ()
{
	float *const qg = qcvm->globals;
	qc::SUB_NullPain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void SUB_Remove ()
{
	float *const qg = qcvm->globals;
	qc::SUB_Remove ();
	QCPP_DONEG();
}
void SetMovedir ()
{
	float *const qg = qcvm->globals;
	qc::SetMovedir ();
	QCPP_DONEG();
}
void InitTrigger ()
{
	float *const qg = qcvm->globals;
	qc::InitTrigger ();
	QCPP_DONEG();
}
void SUB_CalcMoveEnt ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void SUB_CalcMove ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMove (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void SUB_CalcMoveDone ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveDone ();
	QCPP_DONEG();
}
void SUB_CalcAngleMoveEnt ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcAngleMoveEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void SUB_CalcAngleMove ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcAngleMove (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void SUB_CalcAngleMoveDone ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcAngleMoveDone ();
	QCPP_DONEG();
}
void DelayThink ()
{
	float *const qg = qcvm->globals;
	qc::DelayThink ();
	QCPP_DONEG();
}
void Honey_KillTarget ()
{
	float *const qg = qcvm->globals;
	qc::Honey_KillTarget (I(OFS_PARM0));
	QCPP_DONEG();
}
void SUB_KillTarget ()
{
	float *const qg = qcvm->globals;
	qc::SUB_KillTarget (I(OFS_PARM0));
	QCPP_DONEG();
}
void SUB_UseTargets ()
{
	float *const qg = qcvm->globals;
	qc::SUB_UseTargets ();
	QCPP_DONEG();
}
void SUB_AttackFinished ()
{
	float *const qg = qcvm->globals;
	qc::SUB_AttackFinished (F(OFS_PARM0));
	QCPP_DONEG();
}
void SUB_CheckRefire ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CheckRefire (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
