// cu_subs_tgt.cpp -- the game code of QuakeC's copper/cu_subs_tgt.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_subs_tgt.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_tgtcmp = 21846;
constexpr int cu_SUB_CopyTargets = 21847;
constexpr int cu_SUB_AddTarget = 21848;
constexpr int cu_SUB_MergeTargets = 21849;
constexpr int cu_DelayThink = 21850;
constexpr int cu_DelayThinkSilent = 21851;
constexpr int cu_DelayThinkRandom = 21852;
constexpr int cu_SUB_UseTargetsDelay = 21853;
constexpr int cu_SUB_PrintMessage = 21854;
constexpr int cu_SUB_UseNextTarget = 21855;
constexpr int cu_SUB_UseEntTargets = 21856;
constexpr int cu_SUB_UseTargetsAlt = 21857;
constexpr int cu_SUB_UseTargetsByField = 21858;
constexpr int cu_SUB_KillTargets = 21859;
constexpr int cu_SUB_UseCheck = 21860;
constexpr int cu_SUB_UseTargetsGo = 21861;
constexpr int cu_SUB_UseTargets = 21862;
constexpr int cu_SUB_UseTargetsSilent = 21863;
constexpr int cu_SUB_PlayerizeActivator = 21864;
constexpr int cu_SUB_UseRandomTarget = 21865;
constexpr int cu_SUB_CountTargets = 21866;
constexpr int cu_SUB_VerifyTrigger = 21867;
constexpr int cu_SUB_VerifyTriggerable = 21868;
constexpr int cu_SUB_Null = 21828;
constexpr int cu_SUB_regen = 21959;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_subs_tgt.qc:27
float cu_tgtcmp (Ent cu_n1, Ent cu_n2)
{
	QCPP_FN (cu_tgtcmp);
	if (QCPP_SEQ (E (cu_n1)->target, E (cu_n2)->targetname))
	{
		return 1.0f;
	}
	if (QCPP_SEQ (E (cu_n1)->cu_target2, E (cu_n2)->targetname))
	{
		return 1.0f;
	}
	if (QCPP_SEQ (E (cu_n1)->cu_target3, E (cu_n2)->targetname))
	{
		return 1.0f;
	}
	if (QCPP_SEQ (E (cu_n1)->cu_target4, E (cu_n2)->targetname))
	{
		return 1.0f;
	}
	if (QCPP_SEQ (E (cu_n2)->target, E (cu_n1)->targetname))
	{
		return -1.0f;
	}
	if (QCPP_SEQ (E (cu_n2)->cu_target2, E (cu_n1)->targetname))
	{
		return -1.0f;
	}
	if (QCPP_SEQ (E (cu_n2)->cu_target3, E (cu_n1)->targetname))
	{
		return -1.0f;
	}
	if (QCPP_SEQ (E (cu_n2)->cu_target4, E (cu_n1)->targetname))
	{
		return -1.0f;
	}
	return 0.0f;
}

// copper/cu_subs_tgt.qc:47
void cu_SUB_CopyTargets (Ent self, Ent cu_to)
{
	QCPP_FN (cu_SUB_CopyTargets);
	if (cu_to == G->world)
	{
		return;
	}
	cu_to.set (&qfields::target, self->target);
	cu_to.set (&qfields::cu_target2, self->cu_target2);
	cu_to.set (&qfields::cu_target3, self->cu_target3);
	cu_to.set (&qfields::cu_target4, self->cu_target4);
	cu_to.set (&qfields::killtarget, self->killtarget);
}

// copper/cu_subs_tgt.qc:62
void cu_SUB_AddTarget (Ent cu_to, Str cu_tname)
{
	QCPP_FN (cu_SUB_AddTarget);
	if (cu_to == G->world)
	{
		return;
	}
	if (QCPP_SEQ (E (cu_to)->target, G->cu_string_null))
	{
		cu_to.set (&qfields::target, cu_tname);
		return;
	}
	if (QCPP_SEQ (E (cu_to)->cu_target2, G->cu_string_null))
	{
		cu_to.set (&qfields::cu_target2, cu_tname);
		return;
	}
	if (QCPP_SEQ (E (cu_to)->cu_target3, G->cu_string_null))
	{
		cu_to.set (&qfields::cu_target3, cu_tname);
		return;
	}
	if (QCPP_SEQ (E (cu_to)->cu_target4, G->cu_string_null))
	{
		cu_to.set (&qfields::cu_target4, cu_tname);
		return;
	}
	qc::cu_dprint3 (QS ("\367\341\362\356\351\356\347\272 no room to add target to "), E (cu_to)->classname, QS ("\n"));
}

// copper/cu_subs_tgt.qc:82
void cu_SUB_MergeTargets (Ent self, Ent cu_to)
{
	QCPP_FN (cu_SUB_MergeTargets);
	if (cu_to == G->world)
	{
		return;
	}
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		qc::cu_SUB_AddTarget (cu_to, self->target);
	}
	if (QI (QCPP_SNE (self->cu_target2, G->cu_string_null)))
	{
		qc::cu_SUB_AddTarget (cu_to, self->cu_target2);
	}
	if (QI (QCPP_SNE (self->cu_target3, G->cu_string_null)))
	{
		qc::cu_SUB_AddTarget (cu_to, self->cu_target3);
	}
	if (QI (QCPP_SNE (self->cu_target4, G->cu_string_null)))
	{
		qc::cu_SUB_AddTarget (cu_to, self->cu_target4);
	}
	if (QI (QCPP_SNE (self->killtarget, G->cu_string_null)))
	{
		if (QI (QCPP_SNE (E (cu_to)->killtarget, G->cu_string_null)))
		{
			qc::cu_dprint3 (QS ("\367\341\362\356\351\356\347\272 no room to add killtarget to "),
			                E (cu_to)->classname,
			                QS ("\n"));
			return;
		}
		cu_to.set (&qfields::killtarget, self->killtarget);
	}
}

// copper/cu_subs_tgt.qc:108
void cu_DelayThink ()
{
	QCPP_FN (cu_DelayThink);
	const Ent self = game::self ();
	G->cu_activator = self->enemy;
	qc::cu_SUB_PrintMessage (self);
	QCPP_CALL (784282, 0, qct::cu_SUB_UseTargetsGo);
	bi::remove (G->self);
}

// copper/cu_subs_tgt.qc:121
void cu_DelayThinkSilent ()
{
	QCPP_FN (cu_DelayThinkSilent);
	const Ent self = game::self ();
	G->cu_activator = self->enemy;
	QCPP_CALL (784287, 0, qct::cu_SUB_UseTargetsGo);
	bi::remove (G->self);
}

// copper/cu_subs_tgt.qc:133
void cu_DelayThinkRandom ()
{
	QCPP_FN (cu_DelayThinkRandom);
	const Ent self = game::self ();
	G->cu_activator = self->enemy;
	qc::cu_SUB_UseRandomTarget ();
	bi::remove (G->self);
}

// copper/cu_subs_tgt.qc:145
Ent cu_SUB_UseTargetsDelay (Ent self, game::Fn cu_delayedthink)
{
	QCPP_FN (cu_SUB_UseTargetsDelay);
	int cu_t = bi::spawn ().ofs ();
	Ent (cu_t).set (&qfields::classname, QS ("DelayedUse"));
	Ent (cu_t).set (&qfields::nextthink, G->time + self->delay);
	Ent (cu_t).set (&qfields::think, cu_delayedthink);
	Ent (cu_t).set (&qfields::enemy, G->cu_activator);
	Ent (cu_t).set (&qfields::message, self->message);
	Ent (cu_t).set (&qfields::noise, self->noise);
	qc::cu_SUB_CopyTargets (self, Ent (cu_t));
	Ent (cu_t).set (&qfields::cu_cnt, self->cu_cnt);
	return Ent (cu_t);
}

// copper/cu_subs_tgt.qc:168
void cu_SUB_PrintMessage (Ent self)
{
	QCPP_FN (cu_SUB_PrintMessage);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		return;
	}
	int cu_client = G->world.ofs ();
	qc::cu_dprint5 (QS ("Printing message '"),
	                self->message,
	                QS ("' to "),
	                Str (QI (E (G->cu_activator)->classname.bits ())),
	                QS (" ...\n"));
	if (QCPP_SEQ (E (G->cu_activator)->classname, QS ("player")))
	{
		qc::cu_centerprintlocal (G->cu_activator, self->message);
		if (!(QCPP_SEQ (self->noise, G->cu_string_null) &&
		      ((self->solid == qk::SOLID_TRIGGER) || (self->solid == qk::SOLID_NOT)) && (self->sounds != -1.0f)))
		{
			return;
		}
		qc::sound (G->cu_activator, qk::CHAN_VOICE, QS ("misc/talk.wav"), 1.0f, qk::ATTN_NORM);
		return;
	}
	cu_client = bi::nextent (G->world).ofs ();
	while (frame.turn () && ((float)((int)E (cu_client)->flags & (int)qk::FL_CLIENT) != 0.0f))
	{
		qc::centerprint (Ent (cu_client), self->message);
		int t0 = QI (QCPP_SEQ (self->noise, G->cu_string_null));
		if (t0)
		{
			t1 = (self->solid == qk::SOLID_TRIGGER) || (self->solid == qk::SOLID_NOT);
		}
		if (QF (t0) && t1)
		{
			qc::sound (Ent (cu_client), qk::CHAN_VOICE, QS ("misc/talk.wav"), 1.0f, qk::ATTN_NORM);
		}
		if (!QI (G->coop))
		{
			return;
		}
		cu_client = bi::nextent (Ent (cu_client)).ofs ();
	}
}

// copper/cu_subs_tgt.qc:206
Ent cu_SUB_UseNextTarget (Ent cu_t, Str cu_tname)
{
	QCPP_FN (cu_SUB_UseNextTarget);
	cu_t = bi::find (cu_t, fld::targetname, cu_tname);
	if (!cu_t)
	{
		return G->world;
	}
	int cu_stemp = G->self.ofs ();
	int cu_otemp = G->other.ofs ();
	G->self = cu_t;
	G->other = Ent (cu_stemp);
	if (E (G->self)->use != game::Fn (fnum::cu_SUB_Null))
	{
		if (E (G->self)->use)
		{
			QCALLD (E (G->self)->use);
		}
	}
	G->self = Ent (cu_stemp);
	G->other = Ent (cu_otemp);
	return cu_t;
}

// copper/cu_subs_tgt.qc:229
void cu_SUB_UseEntTargets (Ent cu_t)
{
	QCPP_FN (cu_SUB_UseEntTargets);
	if (cu_t == G->world)
	{
		return;
	}
	const SelfScope selfScope (cu_t);
	qc::cu_SUB_UseTargets ();
}

// copper/cu_subs_tgt.qc:245
float cu_SUB_UseTargetsAlt (int cu_fld)
{
	QCPP_FN (cu_SUB_UseTargetsAlt);
	const Ent self = game::self ();
	if (!QI ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_ALT_TARG)))
	{
		return 0.0f;
	}
	if (QCPP_SEQ (QCPP_LOAD (G->self, cu_fld), G->cu_string_null))
	{
		return 1.0f;
	}
	if (!QI (self->delay))
	{
		qc::cu_SUB_UseTargetsByField (cu_fld);
		return 1.0f;
	}
	int cu_t = bi::spawn ().ofs ();
	Ent (cu_t).set (&qfields::classname, QS ("DelayedUse"));
	Ent (cu_t).set (&qfields::nextthink, G->time + self->delay);
	Ent (cu_t).set (&qfields::think, game::Fn (fnum::cu_SUB_UseTargetsGo));
	Ent (cu_t).set (&qfields::enemy, G->cu_activator);
	Ent (cu_t).set (&qfields::message, self->message);
	Ent (cu_t).set (&qfields::target, game::Str (QCPP_LOAD (G->self, cu_fld)));
	return 1.0f;
}

// copper/cu_subs_tgt.qc:275
void cu_SUB_UseTargetsByField (int cu_fld)
{
	QCPP_FN (cu_SUB_UseTargetsByField);
	const Ent self = game::self ();
	int cu_t, cu_act;
	if (QCPP_SEQ (QCPP_LOAD (G->self, cu_fld), G->cu_string_null))
	{
		return;
	}
	qc::cu_dprint5 (Str (QI (E (G->cu_activator)->classname.bits ())),
	                QS (" caused "),
	                self->classname,
	                QS (" to fire target '"),
	                Str (QI (QCPP_LOADF (G->self, cu_fld))));
	bi::dprint (QS ("'\n"));
	cu_act = G->cu_activator.ofs ();
	cu_t = G->world.ofs ();
	if (QI (QCPP_SNE (G->cu_curTgt, QCPP_LOAD (G->self, cu_fld))))
	{
		G->cu_curTgt = game::Str (QCPP_LOAD (G->self, cu_fld));
		do
		{
			frame.loop ();
			cu_t = qc::cu_SUB_UseNextTarget (Ent (cu_t), Str (QI (QCPP_LOADF (G->self, cu_fld)))).ofs ();
			G->cu_activator = Ent (cu_act);
		} while (cu_t);
		G->cu_curTgt = G->cu_string_null;
		return;
	}
	qc::cu_dprint3 (QS ("\367\341\362\356\351\356\347\272 circular tname reference: "), G->cu_curTgt, QS (", skipping\n"));
	G->cu_curTgt = G->cu_string_null;
}

// copper/cu_subs_tgt.qc:305
void cu_SUB_KillTargets (Ent self, Str cu_tname)
{
	QCPP_FN (cu_SUB_KillTargets);
	if (QCPP_SEQ (cu_tname, G->cu_string_null))
	{
		return;
	}
	qc::cu_dprint5 (Str (QI (E (G->cu_activator)->classname.bits ())),
	                QS (" caused "),
	                self->classname,
	                QS (" to \353\351\354\354 target '"),
	                cu_tname);
	bi::dprint (QS ("'\n"));
	int cu_t = G->world.ofs ();
	while (frame.turn ())
	{
		cu_t = bi::find (Ent (cu_t), fld::targetname, cu_tname).ofs ();
		if (!cu_t)
		{
			return;
		}
		qc::cu_RemoveTarget (self, Ent (cu_t));
	}
}

// copper/cu_subs_tgt.qc:346
Ent cu_SUB_UseCheck (Ent self, float cu_hush)
{
	QCPP_FN (cu_SUB_UseCheck);
	int cu_dly = I (77323); // (read before written on a path: the VM's slot)
	if (G->cu_activator == G->world)
	{
		qc::cu_dprint3 (QS ("  \367\341\362\356\351\356\347\272  Activator was null!\n  user (self): "),
		                Str (QI (E (self)->classname.bits ())),
		                QS (", using player 1\n"));
		G->cu_activator = Ent (bi::nextent (G->world).ofs ());
	}
	if (E (self)->delay != 0.0f)
	{
		if (cu_hush != 0.0f)
		{
			cu_dly = qc::cu_SUB_UseTargetsDelay (self, game::Fn (fnum::cu_DelayThinkSilent)).ofs ();
			return Ent (cu_dly);
		}
		cu_dly = qc::cu_SUB_UseTargetsDelay (self, game::Fn (fnum::cu_DelayThink)).ofs ();
	}
	return Ent (cu_dly);
}

// copper/cu_subs_tgt.qc:368
void cu_SUB_UseTargetsGo ()
{
	QCPP_FN (cu_SUB_UseTargetsGo);
	const Ent self = game::self ();
	if (QCPP_SEQ (self->target, G->cu_string_null) && QCPP_SEQ (self->cu_target2, G->cu_string_null) &&
	    QCPP_SEQ (self->cu_target3, G->cu_string_null) && QCPP_SEQ (self->cu_target4, G->cu_string_null) &&
	    QCPP_SEQ (self->killtarget, G->cu_string_null))
	{
		return;
	}
	if (QI (QCPP_SNE (self->killtarget, G->cu_string_null)))
	{
		if (QCPP_SEQ (self->killtarget, self->targetname))
		{
			qc::cu_dprint5 (QS ("\367\341\362\356\351\356\347\272 "),
			                self->classname,
			                QS (" killtargets itself! ("),
			                self->killtarget,
			                QS (")\n"));
		}
		if (QCPP_SEQ (self->killtarget, self->target.id ()) || QCPP_SEQ (self->killtarget, self->cu_target2) ||
		    QCPP_SEQ (self->killtarget, self->cu_target3) || QCPP_SEQ (self->killtarget, self->cu_target4))
		{
			qc::cu_dprint5 (QS ("\367\341\362\356\351\356\347\272 "),
			                self->classname,
			                QS (" targets and killtargets the same targetname ("),
			                self->killtarget,
			                QS (")\n"));
		}
	}
	qc::cu_SUB_KillTargets (self, self->killtarget);
	qc::cu_SUB_UseTargetsByField (fld::target);
	qc::cu_SUB_UseTargetsByField (fld::cu_target2);
	qc::cu_SUB_UseTargetsByField (fld::cu_target3);
	qc::cu_SUB_UseTargetsByField (fld::cu_target4);
	QCPP_DONE ();
	return;
}

// copper/cu_subs_tgt.qc:398
Ent cu_SUB_UseTargets ()
{
	QCPP_FN (cu_SUB_UseTargets);
	int cu_dly = qc::cu_SUB_UseCheck (game::self (), 0.0f).ofs ();
	if (cu_dly)
	{
		return Ent (cu_dly);
	}
	qc::cu_SUB_PrintMessage (game::self ());
	qc::cu_SUB_UseTargetsGo ();
	return G->world;
}

// copper/cu_subs_tgt.qc:408
void cu_SUB_UseTargetsSilent ()
{
	QCPP_FN (cu_SUB_UseTargetsSilent);
	if (!QI (qc::cu_SUB_UseCheck (game::self (), 1.0f).bits ()))
	{
		qc::cu_SUB_UseTargetsGo ();
	}
}

// copper/cu_subs_tgt.qc:415
Ent cu_SUB_PlayerizeActivator ()
{
	QCPP_FN (cu_SUB_PlayerizeActivator);
	if (QCPP_SEQ (E (G->cu_activator)->classname, QS ("player")))
	{
		return G->cu_activator;
	}
	if ((float)((int)E (G->cu_activator)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if (QCPP_SEQ (E (E (G->cu_activator)->enemy)->classname, QS ("player")))
		{
			return E (G->cu_activator)->enemy;
		}
		if (QCPP_SEQ (E (E (G->cu_activator)->cu_oldenemy)->classname, QS ("player")))
		{
			return E (G->cu_activator)->cu_oldenemy;
		}
	}
	return G->world;
}

// copper/cu_subs_tgt.qc:436
void cu_SUB_UseRandomTarget ()
{
	QCPP_FN (cu_SUB_UseRandomTarget);
	float cu_randy, t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_t, cu_act, cu_otemp, cu_stemp;
	if (E (G->self)->delay != 0.0f)
	{
		qc::cu_SUB_UseTargetsDelay (game::self (), game::Fn (fnum::cu_DelayThinkRandom));
		return;
	}
	// set by SUB_CountTargets
	if (E (G->self)->cu_cnt != 0.0f)
	{
		F (OFS_RETURN) = qbi::random ();
		cu_randy = qbi::ceil (F (OFS_RETURN) * E (G->self)->cu_cnt);
		cu_act = G->cu_activator.ofs ();
		cu_t = G->world.ofs ();
		if (QI (QCPP_SNE (E (G->self)->target, G->cu_string_null)))
		{
			for (;;)
			{
				frame.loop ();
				if (!(cu_randy > 0.0f))
					break;
				cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->target).ofs ();
				if (!cu_t)
				{
					break;
				}
				cu_randy = cu_randy - 1.0f;
			}
		}
		t0 = QCPP_ENOT (cu_t);
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target2, G->cu_string_null));
		}
		if (t0 && QF (t1))
		{
			for (;;)
			{
				frame.loop ();
				if (!(cu_randy > 0.0f))
					break;
				cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target2).ofs ();
				if (!cu_t)
				{
					break;
				}
				cu_randy = cu_randy - 1.0f;
			}
		}
		t0 = QCPP_ENOT (cu_t);
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target3, G->cu_string_null));
		}
		if (t0 && QF (t1))
		{
			for (;;)
			{
				frame.loop ();
				if (!(cu_randy > 0.0f))
					break;
				cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target3).ofs ();
				if (!cu_t)
				{
					break;
				}
				cu_randy = cu_randy - 1.0f;
			}
		}
		t0 = QCPP_ENOT (cu_t);
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (G->self)->cu_target4, G->cu_string_null));
		}
		if (t0 && QF (t1))
		{
			for (;;)
			{
				frame.loop ();
				if (!(cu_randy > 0.0f))
					break;
				cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->cu_target4).ofs ();
				if (!cu_t)
				{
					break;
				}
				cu_randy = cu_randy - 1.0f;
			}
		}
		cu_stemp = G->self.ofs ();
		cu_otemp = G->other.ofs ();
		G->self = Ent (cu_t);
		G->other = Ent (cu_stemp);
		if (E (G->self)->use != game::Fn (fnum::cu_SUB_Null))
		{
			if (E (G->self)->use)
			{
				QCALLD (E (G->self)->use);
			}
		}
		G->self = Ent (cu_stemp);
		G->other = Ent (cu_otemp);
		G->cu_activator = Ent (cu_act);
	}
	// set by SUB_CountTargets
	if (E (G->self)->frags != 0.0f)
	{
		F (OFS_RETURN) = qbi::random ();
		cu_randy = qbi::ceil (F (OFS_RETURN) * E (G->self)->frags);
		cu_t = G->world.ofs ();
	s784740:
		frame.loop ();
		cu_t = bi::find (Ent (cu_t), fld::targetname, E (G->self)->killtarget).ofs ();
		cu_randy = cu_randy - 1.0f;
		if (!cu_t)
		{
		}
		else
		{
			if (cu_randy > 0.0f)
				goto s784740;
		}
		qc::cu_RemoveTarget (game::self (), Ent (cu_t));
	}
}

// copper/cu_subs_tgt.qc:513
void cu_SUB_CountTargets (Ent self)
{
	QCPP_FN (cu_SUB_CountTargets);
	float cu_i = 0.0f;
	int cu_t = G->world.ofs ();
	while (frame.turn () && QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		cu_t = bi::find (Ent (cu_t), fld::targetname, self->target).ofs ();
		if (!cu_t)
		{
			break;
		}
		cu_i = cu_i + 1.0f;
	}
	cu_t = G->world.ofs ();
	while (frame.turn () && QI (QCPP_SNE (self->cu_target2, G->cu_string_null)))
	{
		cu_t = bi::find (Ent (cu_t), fld::targetname, self->cu_target2).ofs ();
		if (!cu_t)
		{
			break;
		}
		cu_i = cu_i + 1.0f;
	}
	cu_t = G->world.ofs ();
	while (frame.turn () && QI (QCPP_SNE (self->cu_target3, G->cu_string_null)))
	{
		cu_t = bi::find (Ent (cu_t), fld::targetname, self->cu_target3).ofs ();
		if (!cu_t)
		{
			break;
		}
		cu_i = cu_i + 1.0f;
	}
	cu_t = G->world.ofs ();
	while (frame.turn () && QI (QCPP_SNE (self->cu_target4, G->cu_string_null)))
	{
		cu_t = bi::find (Ent (cu_t), fld::targetname, self->cu_target4).ofs ();
		if (!cu_t)
		{
			break;
		}
		cu_i = cu_i + 1.0f;
	}
	self.set (&qfields::cu_cnt, cu_i);
	self.set (&qfields::frags, 0.0f);
	cu_t = G->world.ofs ();
	while (frame.turn () && QI (QCPP_SNE (self->killtarget, G->cu_string_null)))
	{
		cu_t = bi::find (Ent (cu_t), fld::targetname, self->killtarget).ofs ();
		if (!cu_t)
		{
			return;
		}
		self.set (&qfields::frags, self->frags + 1.0f);
	}
}

// copper/cu_subs_tgt.qc:569
float cu_SUB_VerifyTrigger (Ent self, Ent cu_tg)
{
	QCPP_FN (cu_SUB_VerifyTrigger);
	if (QCPP_SEQ (E (cu_tg)->classname, QS ("light")) || QCPP_SEQ (E (cu_tg)->classname, QS ("trap_shooter")) ||
	    QCPP_SEQ (E (cu_tg)->classname, QS ("target_drop")) || QCPP_SEQ (E (cu_tg)->classname, QS ("target_fade")) ||
	    QCPP_SEQ (E (cu_tg)->classname, QS ("trap_spikeshooter")))
	{
		return 0.0f;
	}
	// id1 'killtarget must target' protection
	if (QCPP_SEQ (E (cu_tg)->killtarget, self->targetname))
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_subs_tgt.qc:590
float cu_SUB_VerifyTriggerable (Ent self)
{
	QCPP_FN (cu_SUB_VerifyTriggerable);
	if (QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		return 0.0f;
	}
	if ((self->use == game::Fn (fnum::cu_SUB_regen)) || QCPP_SEQ (self->classname, QS ("info_notnull")))
	{
		return 0.0f;
	}
	float cu_validTriggerers = 0.0f;
	int cu_tg = G->world.ofs ();
	while (frame.turn ())
	{
		cu_tg = bi::find (Ent (cu_tg), fld::target, self->targetname).ofs ();
		if (!cu_tg)
		{
			break;
		}
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger (self, Ent (cu_tg)));
	}
	cu_tg = G->world.ofs ();
	while (frame.turn ())
	{
		cu_tg = bi::find (Ent (cu_tg), fld::cu_target2, self->targetname).ofs ();
		if (!cu_tg)
		{
			break;
		}
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger (self, Ent (cu_tg)));
	}
	cu_tg = G->world.ofs ();
	while (frame.turn ())
	{
		cu_tg = bi::find (Ent (cu_tg), fld::cu_target3, self->targetname).ofs ();
		if (!cu_tg)
		{
			break;
		}
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger (self, Ent (cu_tg)));
	}
	cu_tg = G->world.ofs ();
	for (;;)
	{
		frame.loop ();
		cu_tg = bi::find (Ent (cu_tg), fld::cu_target4, self->targetname).ofs ();
		if (!cu_tg)
		{
			return cu_validTriggerers;
		}
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger (self, Ent (cu_tg)));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SUB_UseTargetsGo ()
{
	qc::cu_SUB_UseTargetsGo ();
}
} // namespace qct
