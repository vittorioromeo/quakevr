// subs.cpp -- the game code of QuakeC's subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/base.h"
#include "decls/copper_cu.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg.h"
#include "gview/subs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
}

// subs.qc:4
void SUB_NullPain (Ent, float)
{
	const FnFrame frame (fnum::SUB_NullPain);
}

// subs.qc:6
void SUB_Remove (Ent self)
{
	QCPP_FN (SUB_Remove);
	bi::remove (self);
}

// subs.qc:14
void SetMovedir (Ent self)
{
	QCPP_FN (SetMovedir);
	if (qc::MG_ExplicitMoveDir (self) != 0.0f)
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
	}
	else
	{
		bi::makevectors (self->angles);
		self.set (&qfields::movedir, G->v_forward);
	}
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// subs.qc:35
void InitTrigger (Ent self)
{
	QCPP_FN (InitTrigger);
	if (qvne (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::SetMovedir (self);
	}
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// set size and link into world
	bi::setmodel (self, self->model);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::modelindex, 0.0f);
	self.set (&qfields::model, QS (""));
}

// subs.qc:66
void SUB_CalcMove (Ent self, glm::vec3 tdest, float tspeed, game::Fn func)
{
	QCPP_FN (SUB_CalcMove);
	if (!QI (tspeed))
	{
		bi::objerror (QS ("No speed is defined!"));
	}
	self.set (&qfields::think1, func);
	self.set (&qfields::finaldest, tdest);
	self.set (&qfields::think, game::Fn (fnum::SUB_CalcMoveDone));
	if (qveq (tdest, self->origin))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		return;
	}
	glm::vec3 vdestdelta = tdest - self->origin;
	float len = qbi::vlen (vdestdelta);
	float traveltime = len / tspeed;
	if (traveltime < 0.100000001f)
	{
		traveltime = 0.100000001f;
	}
	self.set (&qfields::nextthink, self->ltime + traveltime);
	// qcc won't take vec/float
	glm::vec3 v0 = vdestdelta * (1.0f / traveltime);
	self.set (&qfields::velocity, v0);
}

// subs.qc:114
void SUB_CalcMoveDone ()
{
	QCPP_FN (SUB_CalcMoveDone);
	bi::setorigin (G->self, E (G->self)->finaldest);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->think1)
	{
		QCALLD (E (G->self)->think1);
	}
}

// subs.qc:176
void SUB_CalcAngleMoveDone ()
{
	QCPP_FN (SUB_CalcAngleMoveDone);
	game::self ().set (&qfields::angles, E (G->self)->finalangle);
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->think1)
	{
		QCALLD (E (G->self)->think1);
	}
}

// subs.qc:191
void DelayThink ()
{
	QCPP_FN (DelayThink);
	const Ent self = game::self ();
	G->activator = self->enemy;
	qc::SUB_UseTargets ();
	if (!qc::MG_WorldCampaign () && (E (self->owner)->delayedThink == G->self))
	{
		self->owner.set (&qfields::delayedThink, G->world);
	}
	bi::remove (G->self);
}

// subs.qc:204
void Honey_KillTarget (Ent t)
{
	QCPP_FN (Honey_KillTarget);
	if (E (t)->delayedThink)
	{
		bi::remove (E (t)->delayedThink);
	}
	if (QCPP_SEQ (E (t)->classname, QS ("func_button")))
	{
		// Disableable button spawnflag
		if ((float)((int)E (t)->spawnflags & (int)1.0f) != 0.0f)
		{
			qc::button_disable (t);
			return;
		}
		bi::remove (t);
		return;
	}
	if (QCPP_SEQ (E (t)->classname, QS ("func_door_secret")))
	{
		if (qvne (E (t)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			qc::sound (t, qk::CHAN_VOICE, E (t)->noise3, 1.0f, qk::ATTN_NORM);
		}
		bi::remove (t);
		return;
	}
	if ((float)((int)E (t)->flags & (int)qk::FL_MONSTER) && (E (t)->health > 0.0f))
	{
		qc::Killed (t, G->activator);
		return;
	}
	bi::remove (t);
}

// subs.qc:226
void SUB_KillTarget (Ent t)
{
	const FnFrame frame (fnum::SUB_KillTarget);
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		qc::MG_KillTarget (t);
		return;
	}
	if (qc::CU_Rules () != 0.0f)
	{
		// (Copper's removes a monster, unseen, and takes it off the count; it doesn't kill it, which would fire its targets)
		qc::cu_RemoveTarget (game::self (), t);
		return;
	}
	qc::Honey_KillTarget (t);
}

// subs.qc:250
void SUB_UseTargets ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: SUB_UseTargets");
	QCPP_FN (SUB_UseTargets);
	int t;
	// AD support: AD's entities it fires read AD's activator (vr_ad_bridge.qc)
	qc::AD_ShareActivator ();
	// (... and Copper's Copper's)
	qc::VR_CU_ShareActivator ();
	const Ent source = game::self ();
	const bool more = qc::VR_CU_MoreTargets (source);
	if (E (G->self)->delay != 0.0f)
	{
		t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::classname, QS ("DelayedUse"));
		Ent (t).set (&qfields::nextthink, G->time + E (G->self)->delay);
		Ent (t).set (&qfields::think, game::Fn (fnum::DelayThink));
		Ent (t).set (&qfields::enemy, G->activator);
		Ent (t).set (&qfields::message, E (G->self)->message);
		Ent (t).set (&qfields::killtarget, E (G->self)->killtarget);
		Ent (t).set (&qfields::target, E (G->self)->target);
		if (more)
		{
			Ent (t).set (&qfields::cu_target2, source->cu_target2);
			Ent (t).set (&qfields::cu_target3, source->cu_target3);
			Ent (t).set (&qfields::cu_target4, source->cu_target4);
		}
		if (qc::MG_WorldCampaign () != 0.0f)
		{
			Ent (t).set (&qfields::targetname, E (G->self)->targetname);
			Ent (t).set (&qfields::spawnflags, E (G->self)->spawnflags);
			Ent (t).set (&qfields::use, game::Fn (fnum::SUB_Null));
			return;
		}
		Ent (t).set (&qfields::owner, G->self);
		game::self ().set (&qfields::delayedThink, Ent (t));
		return;
	}
	if ((QCPP_SEQ (E (G->activator)->classname, QS ("player")) || qc::MG_MessageAll (G->self)) &&
	    QCPP_SNE (E (G->self)->message, QS ("")))
	{
		if (qc::MG_MessageAll (G->self) != 0.0f)
		{
			qc::MG_PrintAll (game::Str (QI (E (G->self)->message.bits ())));
		}
		else
		{
			qc::centerprint (G->activator, game::Str (QI (E (G->self)->message.bits ())));
		}
		if (QCPP_SNOT (E (G->self)->noise))
		{
			qc::sound (G->activator, qk::CHAN_VOICE, QS ("misc/talk.wav"), 1.0f, qk::ATTN_NORM);
		}
	}
	if (QI (QCPP_SNE (E (G->self)->killtarget, I (616))))
	{
		t = bi::find (G->world, fld::targetname, E (G->self)->killtarget).ofs ();
		while (frame.turn () && t)
		{
			qc::SUB_KillTarget (Ent (t));
			t = bi::find (Ent (t), fld::targetname, E (G->self)->killtarget).ofs ();
		}
	}
	const auto fire = [&] (const game::Str& name)
	{
		if (!QI (QCPP_SNE (name, I (616))))
		{
			return;
		}
		int act = G->activator.ofs ();
		t = G->world.ofs ();
		while (frame.turn ())
		{
			t = bi::find (Ent (t), fld::targetname, name).ofs ();
			if (!t)
			{
				return;
			}
			int stemp = G->self.ofs ();
			int otemp = G->other.ofs ();
			G->self = Ent (t);
			G->other = Ent (stemp);
			if (E (G->self)->use != game::Fn (fnum::SUB_Null))
			{
				if (E (G->self)->use)
				{
					QCALLD (E (G->self)->use);
				}
			}
			G->self = Ent (stemp);
			G->other = Ent (otemp);
			G->activator = Ent (act);
			qc::VR_CU_ShareActivator ();
		}
	};
	// (Copper's others first noted: a target may remove the one that fires them. `target` is read again for each it
	// finds, as ever)
	const game::Str others[] = {source->cu_target2, source->cu_target3, source->cu_target4};
	fire (source->target);
	if (more)
	{
		for (const game::Str& other : others)
		{
			fire (other);
		}
	}
}

// subs.qc:350
void SUB_AttackFinished (Ent self, float normal)
{
	QCPP_FN (SUB_AttackFinished);
	if (!self->vr_ag && ((int)self->vr_attrs & (int)qk::VR_ATTR_ELITE))
		normal /= qbi::max_ (1.0f, qc::VR_Attr_Mult (self, qk::VR_ATTR_ST_AGGRESSION));
	// refire count for nightmare
	self.set (&qfields::cnt, 0.0f);
	if (G->skill != 3.0f)
	{
		self.set (&qfields::attack_finished, G->time + normal);
	}
}

// subs.qc:359
void SUB_CheckRefire (Ent self, game::Fn thinkst)
{
	QCPP_FN (SUB_CheckRefire);
	if (G->skill != 3.0f)
	{
		return;
	}
	if (self->cnt == 1.0f)
	{
		return;
	}
	if (!QI (qc::visible (self, self->enemy)))
	{
		return;
	}
	self.set (&qfields::cnt, 1.0f);
	self.set (&qfields::think, thinkst);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
