// subs.cpp -- the game code of QuakeC's subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg.h"
#include "gview/subs.h"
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
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int SUB_Remove = 881;
constexpr int SetMovedir = 882;
constexpr int InitTrigger = 883;
constexpr int SUB_CalcMove = 885;
constexpr int SUB_CalcMoveDone = 886;
constexpr int SUB_CalcAngleMove = 888;
constexpr int SUB_CalcAngleMoveDone = 889;
constexpr int DelayThink = 890;
constexpr int Honey_KillTarget = 891;
constexpr int SUB_KillTarget = 892;
constexpr int SUB_UseTargets = 893;
constexpr int SUB_AttackFinished = 894;
constexpr int SUB_CheckRefire = 895;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm delayeduse {54049}; // "DelayedUse"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm func_door_secret {54048}; // "func_door_secret"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm no_speed_is_defined {54046}; // "No speed is defined!"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// subs.qc:3
void SUB_Null ()
{
	const FnFrame frame (fnum::SUB_Null);
	// void() SUB_Null = {};
}

// subs.qc:4
void SUB_NullPain (Ent, float)
{
	const FnFrame frame (fnum::SUB_NullPain);
	// void(entity attacker, float damage) SUB_NullPain = {};
}

// subs.qc:6
void SUB_Remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_Remove);
	// void() SUB_Remove = {remove(self);};
	bi::remove (self);
}

// subs.qc:14
void SetMovedir (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetMovedir);
	float t0;
	// if(MG_ExplicitMoveDir()) { self.angles = '0 0 0'; return; }
	t0 = qc::MG_ExplicitMoveDir (self) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	// if(self.angles == '0 -1 0')
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		// self.movedir = '0 0 1';
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
		// else if(self.angles == '0 -2 0')
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		// self.movedir = '0 0 -1';
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
		// else
		// makevectors(self.angles);
	}
	else
	{
		bi::makevectors (self->angles);
		// self.movedir = v_forward;
		self.set (&qfields::movedir, G->v_forward);
		// self.angles = '0 0 0';
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// subs.qc:35
void InitTrigger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::InitTrigger);
	// if(self.angles != '0 0 0')
	if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// SetMovedir();
		qc::SetMovedir (self);
	}
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// setmodel(self, self.model);    // set size and link into world
	bi::setmodel (self, self->model);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// };
}

// subs.qc:66
void SUB_CalcMove (Ent self, glm::vec3 tdest, float tspeed, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMove);
	float len, traveltime;
	glm::vec3 vdestdelta, v0;
	// if(!tspeed)
	if (!QI (tspeed))
	{
		// objerror("No speed is defined!");
		bi::objerror (qstr::no_speed_is_defined);
	}
	// self.think1 = func;
	self.set (&qfields::think1, func);
	// self.finaldest = tdest;
	self.set (&qfields::finaldest, tdest);
	// self.think = SUB_CalcMoveDone;
	self.set (&qfields::think, G->SUB_CalcMoveDone);
	// if(tdest == self.origin)
	if (qveq (tdest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.nextthink = self.ltime + 0.1;
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		// return;
		return;
	}
	// vdestdelta = tdest - self.origin;
	vdestdelta = tdest - self->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen (vdestdelta);
	// traveltime = len / tspeed;
	traveltime = len / tspeed;
	// if(traveltime < 0.1)
	if (traveltime < 0.100000001f)
	{
		// traveltime = 0.1;
		traveltime = 0.100000001f;
	}
	// self.nextthink = self.ltime + traveltime;
	self.set (&qfields::nextthink, self->ltime + traveltime);
	// self.velocity = vdestdelta * (1/traveltime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / traveltime);
	self.set (&qfields::velocity, v0);
	// };
}

// subs.qc:114
void SUB_CalcMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveDone);
	// setorigin(self, self.finaldest);
	bi::setorigin (G->self, E (G->self)->finaldest);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if(self.think1)
	if (E (G->self)->think1)
	{
		// self.think1();
		QCALLD (E (G->self)->think1);
	}
	// };
}

// subs.qc:143
void SUB_CalcAngleMove (Ent self, glm::vec3 destangle, float tspeed, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcAngleMove);
	float len, traveltime;
	glm::vec3 destdelta, v0;
	// if(!tspeed)
	if (!QI (tspeed))
	{
		// objerror("No speed is defined!");
		bi::objerror (qstr::no_speed_is_defined);
	}
	// destdelta = destangle - self.angles;
	destdelta = destangle - self->angles;
	// len = vlen(destdelta);
	len = qbi::vlen (destdelta);
	// traveltime = len / tspeed;
	traveltime = len / tspeed;
	// self.nextthink = self.ltime + traveltime;
	self.set (&qfields::nextthink, self->ltime + traveltime);
	// self.avelocity = destdelta * (1 / traveltime);
	v0 = destdelta * (1.0f / traveltime);
	self.set (&qfields::avelocity, v0);
	// self.think1 = func;
	self.set (&qfields::think1, func);
	// self.finalangle = destangle;
	self.set (&qfields::finalangle, destangle);
	// self.think = SUB_CalcAngleMoveDone;
	self.set (&qfields::think, G->SUB_CalcAngleMoveDone);
	// };
}

// subs.qc:176
void SUB_CalcAngleMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcAngleMoveDone);
	// self.angles = self.finalangle;
	game::self ().set (&qfields::angles, E (G->self)->finalangle);
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if(self.think1)
	if (E (G->self)->think1)
	{
		// self.think1();
		QCALLD (E (G->self)->think1);
	}
	// };
}

// subs.qc:191
void DelayThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DelayThink);
	const Ent self = game::self ();
	float t0;
	int t1 = I (78229); // (read before written on a path: the VM's slot)
	// activator = self.enemy;
	G->activator = self->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// if(!MG_WorldCampaign() && self.owner.delayedThink == self) self.owner.delayedThink = world;
	t0 = !qc::MG_WorldCampaign ();
	if (QI (t0))
	{
		t1 = QI (E (self->owner)->delayedThink == G->self);
	}
	if (t0 && QF (t1))
	{
		self->owner.set (&qfields::delayedThink, G->world);
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// subs.qc:204
void Honey_KillTarget (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Honey_KillTarget);
	float t1;
	int t0;
	// if(t.delayedThink) remove(t.delayedThink);
	if (E (t)->delayedThink)
	{
		bi::remove (E (t)->delayedThink);
	}
	// if(t.classname == "func_button"){
	if (QCPP_SEQ (E (t)->classname, qstr::func_button))
	{
		// if(t.spawnflags & 1){ //Disableable button spawnflag
		if ((float)((int)E (t)->spawnflags & (int)1.0f) != 0.0f)
		{
			// button_disable(t);
			qc::button_disable (t);
			// }else{
			return;
		}
		// remove(t);
		bi::remove (t);
		// };
		return;
	}
	// }else if(t.classname == "func_door_secret"){
	if (QCPP_SEQ (E (t)->classname, qstr::func_door_secret))
	{
		// if(t.velocity != '0 0 0')
		if (qvne (E (t)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// sound(t, CHAN_VOICE, t.noise3, 1, ATTN_NORM);
			qc::sound (t, qk::CHAN_VOICE, E (t)->noise3, 1.0f, qk::ATTN_NORM);
		}
		// remove(t);
		bi::remove (t);
		// };
		return;
	}
	// }else if(t.flags & FL_MONSTER && t.health > 0){
	t0 = QI ((float)((int)E (t)->flags & (int)qk::FL_MONSTER));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = E (t)->health > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// Killed (t, activator);
		qc::Killed (t, G->activator);
		// };
		return;
	}
	// remove (t);
	bi::remove (t);
	// };
}

// subs.qc:226
void SUB_KillTarget (Ent t)
{
	const FnFrame frame (fnum::SUB_KillTarget);
	bool t0;
	// if(MG_WorldCampaign()) MG_KillTarget(t); else Honey_KillTarget(t);
	t0 = qc::MG_WorldCampaign () != 0.0f;
	if (t0)
	{
		qc::MG_KillTarget (t);
		// };
		return;
	}
	// if(MG_WorldCampaign()) MG_KillTarget(t); else Honey_KillTarget(t);
	qc::Honey_KillTarget (t);
	// };
}

// subs.qc:250
void SUB_UseTargets ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: SUB_UseTargets");
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_UseTargets);
	float t0;
	int t1 = I (78229); // (read before written on a path: the VM's slot)
	int t, stemp, otemp, act;
	// AD_ShareActivator(); // AD support: AD's entities it fires read AD's activator (vr_ad_bridge.qc)
	qc::AD_ShareActivator ();
	// if(self.delay)
	if (E (G->self)->delay != 0.0f)
	{
		// t = spawn();
		t = bi::spawn ().ofs ();
		// t.classname = "DelayedUse";
		Ent (t).set (&qfields::classname, qstr::delayeduse);
		// t.nextthink = time + self.delay;
		Ent (t).set (&qfields::nextthink, G->time + E (G->self)->delay);
		// t.think = DelayThink;
		Ent (t).set (&qfields::think, G->DelayThink);
		// t.enemy = activator;
		Ent (t).set (&qfields::enemy, G->activator);
		// t.message = self.message;
		Ent (t).set (&qfields::message, E (G->self)->message);
		// t.killtarget = self.killtarget;
		Ent (t).set (&qfields::killtarget, E (G->self)->killtarget);
		// t.target = self.target;
		Ent (t).set (&qfields::target, E (G->self)->target);
		// if(MG_WorldCampaign()) {
		t0 = qc::MG_WorldCampaign () != 0.0f;
		if (QI (t0))
		{
			// t.targetname = self.targetname;
			Ent (t).set (&qfields::targetname, E (G->self)->targetname);
			// t.spawnflags = self.spawnflags;
			Ent (t).set (&qfields::spawnflags, E (G->self)->spawnflags);
			// t.use = SUB_Null;
			Ent (t).set (&qfields::use, G->SUB_Null);
			// return;
			return;
		}
		// t.owner = self;
		Ent (t).set (&qfields::owner, G->self);
		// self.delayedThink = t;
		game::self ().set (&qfields::delayedThink, Ent (t));
		// return;
		return;
	}
	// if((activator.classname == "player" || MG_MessageAll(self)) && self.message != "")
	t0 = QCPP_SEQ (E (G->activator)->classname, qstr::player) || qc::MG_MessageAll (G->self);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->self)->message, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// if(MG_MessageAll(self)) MG_PrintAll(self.message);
		t0 = qc::MG_MessageAll (G->self) != 0.0f;
		if (QI (t0))
		{
			qc::MG_PrintAll (game::Str (QI (E (G->self)->message.bits ())));
			// else centerprint(activator, self.message);
		}
		else
		{
			qc::centerprint (G->activator, game::Str (QI (E (G->self)->message.bits ())));
			// if(!self.noise)
		}
		if (QCPP_SNOT (E (G->self)->noise))
		{
			// sound(activator, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
			qc::sound (G->activator, qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
		}
		// if(self.killtarget != NULLSTR)
	}
	if (QI (QCPP_SNE (E (G->self)->killtarget, I (616))))
	{
		// t = find(world, targetname, self.killtarget);
		t = bi::find (G->world, fld::targetname, E (G->self)->killtarget).ofs ();
		// while(t)
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// SUB_KillTarget(t);
			qc::SUB_KillTarget (Ent (t));
			// t = find(t, targetname, self.killtarget);
			t = bi::find (Ent (t), fld::targetname, E (G->self)->killtarget).ofs ();
		}
		// }
	}
	// if(self.target != NULLSTR)
	if (QI (QCPP_SNE (E (G->self)->target, I (616))))
	{
		// act = activator;
		act = G->activator.ofs ();
		// t = world;
		t = G->world.ofs ();
		// t = find(t, targetname, self.target);
		for (;;)
		{
			frame.loop ();
			t = bi::find (Ent (t), fld::targetname, E (G->self)->target).ofs ();
			// if(!t)
			if (!t)
			{
				// };
				return;
			}
			// stemp = self;
			stemp = G->self.ofs ();
			// otemp = other;
			otemp = G->other.ofs ();
			// self = t;
			G->self = Ent (t);
			// other = stemp;
			G->other = Ent (stemp);
			// if(self.use != SUB_Null)
			if (E (G->self)->use != G->SUB_Null)
			{
				// if(self.use)
				if (E (G->self)->use)
				{
					// self.use();
					QCALLD (E (G->self)->use);
				}
				// self = stemp;
			}
			G->self = Ent (stemp);
			// other = otemp;
			G->other = Ent (otemp);
			// activator = act;
			G->activator = Ent (act);
		}
		// } while(1);
	}
	// };
}

// subs.qc:350
void SUB_AttackFinished (Ent self, float normal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_AttackFinished);
	// self.cnt = 0;        // refire count for nightmare
	self.set (&qfields::cnt, 0.0f);
	// if(skill != 3)
	if (G->skill != 3.0f)
	{
		// self.attack_finished = time + normal;
		self.set (&qfields::attack_finished, G->time + normal);
	}
	// };
}

// subs.qc:359
void SUB_CheckRefire (Ent self, game::Fn thinkst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CheckRefire);
	float t0;
	// if(skill != 3)
	if (G->skill != 3.0f)
	{
		// return;
		return;
	}
	// if(self.cnt == 1)
	if (self->cnt == 1.0f)
	{
		// return;
		return;
	}
	// if(!visible (self.enemy))
	t0 = qc::visible (self, self->enemy);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// self.cnt = 1;
	self.set (&qfields::cnt, 1.0f);
	// self.think = thinkst;
	self.set (&qfields::think, thinkst);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void SUB_Null ()
{
	float* const qg = qcvm->globals;
	qc::SUB_Null ();
	QCPP_DONEG ();
}
void SUB_NullPain ()
{
	float* const qg = qcvm->globals;
	qc::SUB_NullPain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void SUB_Remove ()
{
	float* const qg = qcvm->globals;
	qc::SUB_Remove (game::self ());
	QCPP_DONEG ();
}
void SetMovedir ()
{
	float* const qg = qcvm->globals;
	qc::SetMovedir (game::self ());
	QCPP_DONEG ();
}
void InitTrigger ()
{
	float* const qg = qcvm->globals;
	qc::InitTrigger (game::self ());
	QCPP_DONEG ();
}
void SUB_CalcMove ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMove (game::self (), QV (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void SUB_CalcMoveDone ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveDone ();
	QCPP_DONEG ();
}
void SUB_CalcAngleMove ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcAngleMove (game::self (), QV (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void SUB_CalcAngleMoveDone ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcAngleMoveDone ();
	QCPP_DONEG ();
}
void DelayThink ()
{
	float* const qg = qcvm->globals;
	qc::DelayThink ();
	QCPP_DONEG ();
}
void Honey_KillTarget ()
{
	float* const qg = qcvm->globals;
	qc::Honey_KillTarget (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void SUB_KillTarget ()
{
	float* const qg = qcvm->globals;
	qc::SUB_KillTarget (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void SUB_UseTargets ()
{
	float* const qg = qcvm->globals;
	qc::SUB_UseTargets ();
	QCPP_DONEG ();
}
void SUB_AttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::SUB_AttackFinished (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void SUB_CheckRefire ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CheckRefire (game::self (), game::Fn (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
