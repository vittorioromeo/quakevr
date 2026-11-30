// cu_subs_tgt.cpp -- the game code of QuakeC's copper/cu_subs_tgt.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_subs_tgt.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int nextent = 41;
constexpr int find = 17;
constexpr int dprint = 22;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_subs_tgt.qc:27
float cu_tgtcmp (int cu_n1, int cu_n2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tgtcmp, 4);
	// if (cu_n1.target == cu_n2.targetname) return 1;
	if (QCPP_SEQ(E(cu_n1)->target, E(cu_n2)->targetname))
	{
		return 1.0f;
	}
	// if (cu_n1.cu_target2 == cu_n2.targetname) return 1;
	if (QCPP_SEQ(E(cu_n1)->cu_target2, E(cu_n2)->targetname))
	{
		return 1.0f;
	}
	// if (cu_n1.cu_target3 == cu_n2.targetname) return 1;
	if (QCPP_SEQ(E(cu_n1)->cu_target3, E(cu_n2)->targetname))
	{
		return 1.0f;
	}
	// if (cu_n1.cu_target4 == cu_n2.targetname) return 1;
	if (QCPP_SEQ(E(cu_n1)->cu_target4, E(cu_n2)->targetname))
	{
		return 1.0f;
	}
	// if (cu_n2.target == cu_n1.targetname) return -1;
	if (QCPP_SEQ(E(cu_n2)->target, E(cu_n1)->targetname))
	{
		return -1.0f;
	}
	// if (cu_n2.cu_target2 == cu_n1.targetname) return -1;
	if (QCPP_SEQ(E(cu_n2)->cu_target2, E(cu_n1)->targetname))
	{
		return -1.0f;
	}
	// if (cu_n2.cu_target3 == cu_n1.targetname) return -1;
	if (QCPP_SEQ(E(cu_n2)->cu_target3, E(cu_n1)->targetname))
	{
		return -1.0f;
	}
	// if (cu_n2.cu_target4 == cu_n1.targetname) return -1;
	if (QCPP_SEQ(E(cu_n2)->cu_target4, E(cu_n1)->targetname))
	{
		return -1.0f;
	}
	// return 0;
	return 0.0f;
}

// copper/cu_subs_tgt.qc:47
void cu_SUB_CopyTargets (int cu_to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CopyTargets, 2);
	const Ent self = game::self ();
	// if (cu_to == world) return;
	if (cu_to == G->world.ofs ())
	{
		return;
	}
	// cu_to.target = self.target;
	Ent (cu_to).set (&qfields::target, self->target);
	// cu_to.cu_target2 = self.cu_target2;
	Ent (cu_to).set (&qfields::cu_target2, self->cu_target2);
	// cu_to.cu_target3 = self.cu_target3;
	Ent (cu_to).set (&qfields::cu_target3, self->cu_target3);
	// cu_to.cu_target4 = self.cu_target4;
	Ent (cu_to).set (&qfields::cu_target4, self->cu_target4);
	// cu_to.killtarget = self.killtarget;
	Ent (cu_to).set (&qfields::killtarget, self->killtarget);
	// }
}

// copper/cu_subs_tgt.qc:62
void cu_SUB_AddTarget (int cu_to, int cu_tname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_AddTarget, 2);
	// if (cu_to == world) return;
	if (cu_to == G->world.ofs ())
	{
		return;
	}
	// if (cu_to.target == cu_string_null)
	if (QCPP_SEQ(E(cu_to)->target, G->cu_string_null))
	{
		// cu_to.target = cu_tname;
		Ent (cu_to).set (&qfields::target, game::Str (cu_tname));
		// }
		return;
	}
	// else if (cu_to.cu_target2 == cu_string_null)
	if (QCPP_SEQ(E(cu_to)->cu_target2, G->cu_string_null))
	{
		// cu_to.cu_target2 = cu_tname;
		Ent (cu_to).set (&qfields::cu_target2, game::Str (cu_tname));
		// }
		return;
	}
	// else if (cu_to.cu_target3 == cu_string_null)
	if (QCPP_SEQ(E(cu_to)->cu_target3, G->cu_string_null))
	{
		// cu_to.cu_target3 = cu_tname;
		Ent (cu_to).set (&qfields::cu_target3, game::Str (cu_tname));
		// }
		return;
	}
	// else if (cu_to.cu_target4 == cu_string_null)
	if (QCPP_SEQ(E(cu_to)->cu_target4, G->cu_string_null))
	{
		// cu_to.cu_target4 = cu_tname;
		Ent (cu_to).set (&qfields::cu_target4, game::Str (cu_tname));
		// }
		return;
	}
	// cu_dprint3("\bwarning:\b no room to add target to ", cu_to.classname, "\n");
	qc::cu_dprint3(QSTR(75666, "........ no room to add target to "), QI(E(cu_to)->classname.bits ()), QSTR(53510, "\n"));
	// }
}

// copper/cu_subs_tgt.qc:82
void cu_SUB_MergeTargets (int cu_to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_MergeTargets, 2);
	const Ent self = game::self ();
	// if (cu_to == world) return;
	if (cu_to == G->world.ofs ())
	{
		return;
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(self->target, G->cu_string_null)))
	{
		// cu_SUB_AddTarget(cu_to, self.target);
		qc::cu_SUB_AddTarget(cu_to, QI(self->target.bits ()));
	}
	// if (self.cu_target2 != cu_string_null)
	if (QI(QCPP_SNE(self->cu_target2, G->cu_string_null)))
	{
		// cu_SUB_AddTarget(cu_to, self.cu_target2);
		qc::cu_SUB_AddTarget(cu_to, QI(self->cu_target2.bits ()));
	}
	// if (self.cu_target3 != cu_string_null)
	if (QI(QCPP_SNE(self->cu_target3, G->cu_string_null)))
	{
		// cu_SUB_AddTarget(cu_to, self.cu_target3);
		qc::cu_SUB_AddTarget(cu_to, QI(self->cu_target3.bits ()));
	}
	// if (self.cu_target4 != cu_string_null)
	if (QI(QCPP_SNE(self->cu_target4, G->cu_string_null)))
	{
		// cu_SUB_AddTarget(cu_to, self.cu_target4);
		qc::cu_SUB_AddTarget(cu_to, QI(self->cu_target4.bits ()));
	}
	// if (self.killtarget != cu_string_null)
	if (QI(QCPP_SNE(self->killtarget, G->cu_string_null)))
	{
		// if (cu_to.killtarget != cu_string_null)
		if (QI(QCPP_SNE(E(cu_to)->killtarget, G->cu_string_null)))
		{
			// cu_dprint3("\bwarning:\b no room to add killtarget to ", cu_to.classname, "\n");
			qc::cu_dprint3(QSTR(75667, "........ no room to add killtarget to "), QI(E(cu_to)->classname.bits ()), QSTR(53510, "\n"));
			// }
			return;
		}
		// cu_to.killtarget = self.killtarget;
		Ent (cu_to).set (&qfields::killtarget, self->killtarget);
	}
	// }
}

// copper/cu_subs_tgt.qc:108
void cu_DelayThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DelayThink, 2);
	const Ent self = game::self ();
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// cu_SUB_PrintMessage();
	QCPP_CALL(784281, 0, qct::cu_SUB_PrintMessage);
	// cu_SUB_UseTargetsGo();
	QCPP_CALL(784282, 0, qct::cu_SUB_UseTargetsGo);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(784284, 1, 14); // remove
	// }
}

// copper/cu_subs_tgt.qc:121
void cu_DelayThinkSilent ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DelayThinkSilent, 2);
	const Ent self = game::self ();
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// cu_SUB_UseTargetsGo();
	QCPP_CALL(784287, 0, qct::cu_SUB_UseTargetsGo);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(784289, 1, 14); // remove
	// }
}

// copper/cu_subs_tgt.qc:133
void cu_DelayThinkRandom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DelayThinkRandom, 2);
	const Ent self = game::self ();
	// cu_activator = self.enemy;
	G->cu_activator = self->enemy;
	// cu_SUB_UseRandomTarget ();
	QCPP_CALL(784292, 0, qct::cu_SUB_UseRandomTarget);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(784294, 1, 14); // remove
	// }
}

// copper/cu_subs_tgt.qc:145
int cu_SUB_UseTargetsDelay (int cu_delayedthink)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseTargetsDelay, 1);
	const Ent self = game::self ();
	int cu_t;
	// cu_t = spawn();
	cu_t = QBUILTINI(qb::spawn);
	// cu_t.classname = "DelayedUse";
	Ent (cu_t).set (&qfields::classname, game::Str (QSTR(54049, "DelayedUse")));
	// cu_t.nextthink = time + self.delay;
	Ent (cu_t).set (&qfields::nextthink, G->time + self->delay);
	// cu_t.think = cu_delayedthink;
	Ent (cu_t).set (&qfields::think, game::Fn (cu_delayedthink));
	// cu_t.enemy = cu_activator;
	Ent (cu_t).set (&qfields::enemy, G->cu_activator);
	// cu_t.message = self.message;
	Ent (cu_t).set (&qfields::message, self->message);
	// cu_t.noise = self.noise;
	Ent (cu_t).set (&qfields::noise, self->noise);
	// cu_SUB_CopyTargets(cu_t);
	qc::cu_SUB_CopyTargets(cu_t);
	// cu_t.cu_cnt = self.cu_cnt;
	Ent (cu_t).set (&qfields::cu_cnt, self->cu_cnt);
	// return cu_t;
	return cu_t;
}

// copper/cu_subs_tgt.qc:168
void cu_SUB_PrintMessage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_PrintMessage, 3);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t2 = F(87873); // (read before written on a path: the VM's slot)
	int cu_client, t0;
	// if (self.message == cu_string_null)
	if (QCPP_SEQ(self->message, G->cu_string_null))
	{
		// return;
		return;
	}
	// entity cu_client = world;
	cu_client = G->world.ofs ();
	// cu_dprint5("Printing message '",self.message,"' to ",cu_activator.classname," ...\n");
	qc::cu_dprint5(QSTR(75668, "Printing message '"), QI(self->message.bits ()), QSTR(75669, "' to "), QI(E(G->cu_activator)->classname.bits ()), QSTR(75670, " ...\n"));
	// if (cu_activator.classname == "player")
	if (QCPP_SEQ(E(G->cu_activator)->classname, QSTR(53483, "player")))
	{
		// cu_centerprintlocal(cu_activator, self.message);
		qc::cu_centerprintlocal(G->cu_activator.ofs (), QI(self->message.bits ()));
		// if (self.noise == cu_string_null && (self.solid == cu_SOLID_TRIGGER || self.solid == cu_SOLID_NOT) && self.sounds != -1)
		t0 = QI(QCPP_SEQ(self->noise, G->cu_string_null));
		if (t0)
		{
			t1 = self->solid == G->TRUE_;
			if (!QI(t1))
			{
				t2 = self->solid == G->cVR_OffHand;
			}
			t1 = t1 || t2;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = self->sounds != -1.0f;
		}
		if (!(QF(t0) && t1)) goto s784392;
		// sound (cu_activator, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
		qc::sound(G->cu_activator.ofs (), G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
		// }
		return;
	}
	// cu_client = nextent(world);
	cu_client = QBUILTINI(qb::nextent, G->world);
	// while (cu_client.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop (4);
		if (!((float)((int)E(cu_client)->flags & (int)G->FL_CLIENT_) != 0.0f)) break;
		// centerprint (cu_client, self.message);
		qc::centerprint(cu_client, QI(self->message.bits ()));
		// if (self.noise == cu_string_null && (self.solid == cu_SOLID_TRIGGER || self.solid == cu_SOLID_NOT))
		t0 = QI(QCPP_SEQ(self->noise, G->cu_string_null));
		if (t0)
		{
			t1 = self->solid == G->TRUE_;
			if (!QI(t1))
			{
				t2 = self->solid == G->cVR_OffHand;
			}
			t1 = t1 || t2;
		}
		if (QF(t0) && t1)
		{
			// sound (cu_client, cu_CHAN_VOICE, "misc/talk.wav", 1, cu_ATTN_NORM);
			qc::sound(cu_client, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
		}
		// if (!coop) break;
		if (!QI(G->coop))
		{
			// }
			return;
		}
		// cu_client = nextent(cu_client);
		cu_client = QBUILTINI(qb::nextent, cu_client);
	}
	// }
	// }
s784392:
}

// copper/cu_subs_tgt.qc:206
int cu_SUB_UseNextTarget (int cu_t, int cu_tname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseNextTarget, 4);
	int cu_otemp, cu_stemp;
	// cu_t = find (cu_t, targetname, cu_tname);
	cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, cu_tname);
	// if (!cu_t) return world;
	if (!cu_t)
	{
		return G->world.ofs ();
	}
	// cu_stemp = self;
	cu_stemp = G->self.ofs ();
	// cu_otemp = other;
	cu_otemp = G->other.ofs ();
	// self = cu_t;
	G->self = Ent (cu_t);
	// other = cu_stemp;
	G->other = Ent (cu_stemp);
	// if (self.use != cu_SUB_Null)
	if (E(G->self)->use != G->cu_SUB_Null)
	{
		// if (self.use) self.use ();
		if (E(G->self)->use)
		{
			QCALLD(E(G->self)->use);
		}
		// self = cu_stemp;
	}
	G->self = Ent (cu_stemp);
	// other = cu_otemp;
	G->other = Ent (cu_otemp);
	// return cu_t;
	return cu_t;
}

// copper/cu_subs_tgt.qc:229
void cu_SUB_UseEntTargets (int cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseEntTargets, 2);
	int cu_oself;
	// if (cu_t == world) return;
	if (cu_t == G->world.ofs ())
	{
		return;
	}
	// entity cu_oself = self;
	cu_oself = G->self.ofs ();
	// self = cu_t;
	G->self = Ent (cu_t);
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// self = cu_oself;
	G->self = Ent (cu_oself);
	// }
}

// copper/cu_subs_tgt.qc:245
float cu_SUB_UseTargetsAlt (int cu_fld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseTargetsAlt, 3);
	const Ent self = game::self ();
	int cu_t;
	// if (!(self.spawnflags & cu_SPAWN_ALT_TARG))
	if (!QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.cu_fld == cu_string_null)
	if (QCPP_SEQ(QCPP_LOAD(G->self, cu_fld), G->cu_string_null))
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (!self.delay)
	if (!QI(self->delay))
	{
		// cu_SUB_UseTargetsByField(cu_fld);
		qc::cu_SUB_UseTargetsByField(cu_fld);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_t = spawn();
	cu_t = QBUILTINI(qb::spawn);
	// cu_t.classname = "DelayedUse";
	Ent (cu_t).set (&qfields::classname, game::Str (QSTR(54049, "DelayedUse")));
	// cu_t.nextthink = time + self.delay;
	Ent (cu_t).set (&qfields::nextthink, G->time + self->delay);
	// cu_t.think = cu_SUB_UseTargetsGo;
	Ent (cu_t).set (&qfields::think, G->cu_SUB_UseTargetsGo);
	// cu_t.enemy = cu_activator;
	Ent (cu_t).set (&qfields::enemy, G->cu_activator);
	// cu_t.message = self.message;
	Ent (cu_t).set (&qfields::message, self->message);
	// cu_t.target = self.cu_fld;
	Ent (cu_t).set (&qfields::target, game::Str (QCPP_LOAD(G->self, cu_fld)));
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_subs_tgt.qc:275
void cu_SUB_UseTargetsByField (int cu_fld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseTargetsByField, 3);
	const Ent self = game::self ();
	int cu_t, cu_act;
	// if (self.cu_fld == cu_string_null) return;
	if (QCPP_SEQ(QCPP_LOAD(G->self, cu_fld), G->cu_string_null))
	{
		return;
	}
	// cu_dprint5(cu_activator.classname," caused ",self.classname," to fire target '",self.cu_fld);
	qc::cu_dprint5(QI(E(G->cu_activator)->classname.bits ()), QSTR(75671, " caused "), QI(self->classname.bits ()), QSTR(75672, " to fire target '"), QI(QCPP_LOADF(G->self, cu_fld)));
	// dprint("'\n");
	QBUILTIN(qb::dprint, QSTR(54074, "'\n"));
	// cu_act = cu_activator;
	cu_act = G->cu_activator.ofs ();
	// cu_t = world;
	cu_t = G->world.ofs ();
	// if (cu_curTgt != self.cu_fld)
	if (QI(QCPP_SNE(G->cu_curTgt, QCPP_LOAD(G->self, cu_fld))))
	{
		// cu_curTgt = self.cu_fld;
		G->cu_curTgt = game::Str (QCPP_LOAD(G->self, cu_fld));
		// cu_t = cu_SUB_UseNextTarget( cu_t, self.cu_fld );
s784472:
		frame.loop (3);
		cu_t = qc::cu_SUB_UseNextTarget(cu_t, QI(QCPP_LOADF(G->self, cu_fld)));
		// cu_activator = cu_act;
		G->cu_activator = Ent (cu_act);
		// if (!cu_t)
		if (cu_t) goto s784472;
		// cu_curTgt = cu_string_null;
		G->cu_curTgt = G->cu_string_null;
		// return;
		return;
	}
	// cu_dprint3("\bwarning:\b circular tname reference: ", cu_curTgt, ", skipping\n");
	qc::cu_dprint3(QSTR(75673, "........ circular tname reference: "), G->cu_curTgt.id (), QSTR(75674, ", skipping\n"));
	// cu_curTgt = cu_string_null;
	G->cu_curTgt = G->cu_string_null;
	// }
}

// copper/cu_subs_tgt.qc:305
void cu_SUB_KillTargets (int cu_tname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_KillTargets, 2);
	const Ent self = game::self ();
	int cu_t;
	// if (cu_tname == cu_string_null)
	if (QCPP_SEQ(cu_tname, G->cu_string_null))
	{
		// return;
		return;
	}
	// cu_dprint5(cu_activator.classname," caused ",self.classname," to \bkill\b target '",cu_tname);
	qc::cu_dprint5(QI(E(G->cu_activator)->classname.bits ()), QSTR(75671, " caused "), QI(self->classname.bits ()), QSTR(75675, " to .... target '"), cu_tname);
	// dprint("'\n");
	QBUILTIN(qb::dprint, QSTR(54074, "'\n"));
	// entity cu_t = world;
	cu_t = G->world.ofs ();
	// cu_t = find (cu_t, targetname, cu_tname);
	for (;;)
	{
		frame.loop (4);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, cu_tname);
		// if (!cu_t)
		if (!cu_t)
		{
			// }
			return;
		}
		// cu_RemoveTarget (cu_t);
		qc::cu_RemoveTarget(cu_t);
	}
	// } while ( 1 );
}

// copper/cu_subs_tgt.qc:346
int cu_SUB_UseCheck (float cu_hush)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseCheck, 2);
	int cu_dly = I(77323); // (read before written on a path: the VM's slot)
	// if (cu_activator == world)
	if (G->cu_activator == G->world)
	{
		// cu_dprint3("  \bwarning:\b  Activator was null!\n  user (self): ", self.classname, ", using player 1\n");
		qc::cu_dprint3(QSTR(75676, "  ........  Activator was null!\n  user (self): "), QI(E(G->self)->classname.bits ()), QSTR(75677, ", using player 1\n"));
		// cu_activator = nextent(world);
		G->cu_activator = Ent (QBUILTINI(qb::nextent, G->world));
	}
	// if (self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// if (cu_hush)
		if (cu_hush != 0.0f)
		{
			// cu_dly = cu_SUB_UseTargetsDelay(cu_DelayThinkSilent);
			cu_dly = qc::cu_SUB_UseTargetsDelay(G->cu_DelayThinkSilent.num ());
			// return cu_dly;
			return cu_dly;
		}
		// cu_dly = cu_SUB_UseTargetsDelay(cu_DelayThink);
		cu_dly = qc::cu_SUB_UseTargetsDelay(G->cu_DelayThink.num ());
	}
	// return cu_dly;
	return cu_dly;
}

// copper/cu_subs_tgt.qc:368
void cu_SUB_UseTargetsGo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseTargetsGo, 3);
	const Ent self = game::self ();
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.target == cu_string_null &&
	t0 = QI(QCPP_SEQ(self->target, G->cu_string_null));
	if (t0)
	{
		// self.cu_target2 == cu_string_null &&
		t1 = QI(QCPP_SEQ(self->cu_target2, G->cu_string_null));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		// self.cu_target3 == cu_string_null &&
		t1 = QI(QCPP_SEQ(self->cu_target3, G->cu_string_null));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		// self.cu_target4 == cu_string_null &&
		t1 = QI(QCPP_SEQ(self->cu_target4, G->cu_string_null));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		// self.killtarget == cu_string_null )
		t1 = QI(QCPP_SEQ(self->killtarget, G->cu_string_null));
	}
	if (QF(t0) && QF(t1))
	{
		// return cu_FALSE;
		I(OFS_RETURN) = I(616); return;
	}
	// if (self.killtarget != cu_string_null)
	if (QI(QCPP_SNE(self->killtarget, G->cu_string_null)))
	{
		// if (self.killtarget == self.targetname)
		if (QCPP_SEQ(self->killtarget, self->targetname))
		{
			// cu_dprint5("\bwarning:\b ", self.classname, " killtargets itself! (", self.killtarget, ")\n");
			qc::cu_dprint5(QSTR(75659, "........ "), QI(self->classname.bits ()), QSTR(75678, " killtargets itself! ("), QI(self->killtarget.bits ()), QSTR(62831, ")\n"));
		}
		// if (self.killtarget == self.target ||
		t1 = self->target.id ();
		t0 = QI(QCPP_SEQ(self->killtarget, t1));
		if (!t0)
		{
			// self.killtarget == self.cu_target2 ||
			t1 = QI(QCPP_SEQ(self->killtarget, self->cu_target2));
		}
		t0 = QI(QF(t0) || QF(t1));
		if (!t0)
		{
			// self.killtarget == self.cu_target3 ||
			t1 = QI(QCPP_SEQ(self->killtarget, self->cu_target3));
		}
		t0 = QI(QF(t0) || QF(t1));
		if (!t0)
		{
			// self.killtarget == self.cu_target4 )
			t1 = QI(QCPP_SEQ(self->killtarget, self->cu_target4));
		}
		if (QF(t0) || QF(t1))
		{
			// cu_dprint5("\bwarning:\b ", self.classname, " targets and killtargets the same targetname (", self.killtarget, ")\n");
			qc::cu_dprint5(QSTR(75659, "........ "), QI(self->classname.bits ()), QSTR(75679, " targets and killtargets the same targetname ("), QI(self->killtarget.bits ()), QSTR(62831, ")\n"));
		}
		// cu_SUB_KillTargets(self.killtarget);
	}
	qc::cu_SUB_KillTargets(QI(self->killtarget.bits ()));
	// cu_SUB_UseTargetsByField(target);
	qc::cu_SUB_UseTargetsByField(fld::target);
	// cu_SUB_UseTargetsByField(cu_target2);
	qc::cu_SUB_UseTargetsByField(fld::cu_target2);
	// cu_SUB_UseTargetsByField(cu_target3);
	qc::cu_SUB_UseTargetsByField(fld::cu_target3);
	// cu_SUB_UseTargetsByField(cu_target4);
	qc::cu_SUB_UseTargetsByField(fld::cu_target4);
	// }
	QCPP_DONE(); return;
}

// copper/cu_subs_tgt.qc:398
int cu_SUB_UseTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseTargets, 2);
	int cu_dly;
	// entity cu_dly = cu_SUB_UseCheck(cu_FALSE);
	cu_dly = qc::cu_SUB_UseCheck(G->cVR_OffHand);
	// if (cu_dly)
	if (cu_dly)
	{
		// return cu_dly;
		return cu_dly;
	}
	// cu_SUB_PrintMessage();
	qc::cu_SUB_PrintMessage();
	// cu_SUB_UseTargetsGo();
	qc::cu_SUB_UseTargetsGo();
	// return world;
	return G->world.ofs ();
}

// copper/cu_subs_tgt.qc:408
void cu_SUB_UseTargetsSilent ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseTargetsSilent, 2);
	float t0;
	// if (!cu_SUB_UseCheck(cu_TRUE))
	t0 = QF(qc::cu_SUB_UseCheck(G->TRUE_));
	if (!QI(t0))
	{
		// cu_SUB_UseTargetsGo();
		qc::cu_SUB_UseTargetsGo();
	}
	// }
}

// copper/cu_subs_tgt.qc:415
int cu_SUB_PlayerizeActivator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_PlayerizeActivator, 3);
	// if (cu_activator.classname == "player")
	if (QCPP_SEQ(E(G->cu_activator)->classname, QSTR(53483, "player")))
	{
		// return cu_activator;
		return G->cu_activator.ofs ();
	}
	// if (cu_activator.flags & cu_FL_MONSTER)
	if ((float)((int)E(G->cu_activator)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (cu_activator.enemy.classname == "player")
		if (QCPP_SEQ(E(E(G->cu_activator)->enemy)->classname, QSTR(53483, "player")))
		{
			// return cu_activator.enemy;
			return E(G->cu_activator)->enemy.ofs ();
		}
		// if (cu_activator.cu_oldenemy.classname == "player")
		if (QCPP_SEQ(E(E(G->cu_activator)->cu_oldenemy)->classname, QSTR(53483, "player")))
		{
			// return cu_activator.cu_oldenemy;
			return E(G->cu_activator)->cu_oldenemy.ofs ();
		}
		// return world;
	}
	return G->world.ofs ();
}

// copper/cu_subs_tgt.qc:436
void cu_SUB_UseRandomTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_UseRandomTarget, 3);
	float cu_randy, t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_t, cu_act, cu_otemp, cu_stemp;
	// if (self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// cu_SUB_UseTargetsDelay(cu_DelayThinkRandom);
		qc::cu_SUB_UseTargetsDelay(G->cu_DelayThinkRandom.num ());
		// return;
		return;
	}
	// if (self.cu_cnt) // set by SUB_CountTargets
	if (E(G->self)->cu_cnt != 0.0f)
	{
		// cu_randy = ceil( random() * self.cu_cnt );
		F(OFS_RETURN) = qbi::random();
		cu_randy = qbi::ceil(F(OFS_RETURN) * E(G->self)->cu_cnt);
		// cu_act = cu_activator;
		cu_act = G->cu_activator.ofs ();
		// cu_t = world;
		cu_t = G->world.ofs ();
		// if (self.target != cu_string_null) while ( cu_randy > 0 )
		if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
		{
			for (;;)
			{
				frame.loop (2);
				if (!(cu_randy > 0.0f)) break;
				// cu_t = find (cu_t, targetname, self.target);
				cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, E(G->self)->target.bits ());
				// if (!cu_t) break;
				if (!cu_t)
				{
					break;
				}
				// cu_randy = cu_randy - 1;
				cu_randy = cu_randy - 1.0f;
			}
			// }
		}
		// if (!cu_t && self.cu_target2 != cu_string_null) while ( cu_randy > 0 )
		t0 = QCPP_ENOT(cu_t);
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(G->self)->cu_target2, G->cu_string_null));
		}
		if (t0 && QF(t1))
		{
			for (;;)
			{
				frame.loop (2);
				if (!(cu_randy > 0.0f)) break;
				// cu_t = find (cu_t, targetname, self.cu_target2);
				cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, E(G->self)->cu_target2.bits ());
				// if (!cu_t) break;
				if (!cu_t)
				{
					break;
				}
				// cu_randy = cu_randy - 1;
				cu_randy = cu_randy - 1.0f;
			}
			// }
		}
		// if (!cu_t && self.cu_target3 != cu_string_null) while ( cu_randy > 0 )
		t0 = QCPP_ENOT(cu_t);
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(G->self)->cu_target3, G->cu_string_null));
		}
		if (t0 && QF(t1))
		{
			for (;;)
			{
				frame.loop (2);
				if (!(cu_randy > 0.0f)) break;
				// cu_t = find (cu_t, targetname, self.cu_target3);
				cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, E(G->self)->cu_target3.bits ());
				// if (!cu_t) break;
				if (!cu_t)
				{
					break;
				}
				// cu_randy = cu_randy - 1;
				cu_randy = cu_randy - 1.0f;
			}
			// }
		}
		// if (!cu_t && self.cu_target4 != cu_string_null) while ( cu_randy > 0 )
		t0 = QCPP_ENOT(cu_t);
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(G->self)->cu_target4, G->cu_string_null));
		}
		if (t0 && QF(t1))
		{
			for (;;)
			{
				frame.loop (2);
				if (!(cu_randy > 0.0f)) break;
				// cu_t = find (cu_t, targetname, self.cu_target4);
				cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, E(G->self)->cu_target4.bits ());
				// if (!cu_t) break;
				if (!cu_t)
				{
					break;
				}
				// cu_randy = cu_randy - 1;
				cu_randy = cu_randy - 1.0f;
			}
			// }
		}
		// cu_stemp = self;
		cu_stemp = G->self.ofs ();
		// cu_otemp = other;
		cu_otemp = G->other.ofs ();
		// self = cu_t;
		G->self = Ent (cu_t);
		// other = cu_stemp;
		G->other = Ent (cu_stemp);
		// if (self.use != cu_SUB_Null) {
		if (E(G->self)->use != G->cu_SUB_Null)
		{
			// if (self.use) self.use ();
			if (E(G->self)->use)
			{
				QCALLD(E(G->self)->use);
			}
			// self = cu_stemp;
		}
		G->self = Ent (cu_stemp);
		// other = cu_otemp;
		G->other = Ent (cu_otemp);
		// cu_activator = cu_act;
		G->cu_activator = Ent (cu_act);
	}
	// if (self.frags) // set by SUB_CountTargets
	if (E(G->self)->frags != 0.0f)
	{
		// cu_randy = ceil( random() * self.frags );
		F(OFS_RETURN) = qbi::random();
		cu_randy = qbi::ceil(F(OFS_RETURN) * E(G->self)->frags);
		// cu_t = world;
		cu_t = G->world.ofs ();
		// cu_t = find (cu_t, targetname, self.killtarget);
s784740:
		frame.loop (4);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, E(G->self)->killtarget.bits ());
		// cu_randy = cu_randy - 1;
		cu_randy = cu_randy - 1.0f;
		// if (!cu_t) break;
		if (!cu_t)
		{
			// } while ( cu_randy > 0 );
		}
		else
		{
			if (cu_randy > 0.0f) goto s784740;
			// cu_RemoveTarget(cu_t);
		}
		qc::cu_RemoveTarget(cu_t);
	}
	// }
}

// copper/cu_subs_tgt.qc:513
void cu_SUB_CountTargets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CountTargets, 2);
	const Ent self = game::self ();
	float cu_i;
	int cu_t;
	// cu_i = 0;
	cu_i = 0.0f;
	// cu_t = world;
	cu_t = G->world.ofs ();
	// while (self.target != cu_string_null)
	for (;;)
	{
		frame.loop (3);
		if (!QI(QCPP_SNE(self->target, G->cu_string_null))) break;
		// cu_t = find(cu_t, targetname, self.target);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, self->target.bits ());
		// if (!cu_t) break;
		if (!cu_t)
		{
			break;
		}
		// cu_i = cu_i + 1;
		cu_i = cu_i + 1.0f;
	}
	// }
	// cu_t = world;
	cu_t = G->world.ofs ();
	// while (self.cu_target2 != cu_string_null)
	for (;;)
	{
		frame.loop (3);
		if (!QI(QCPP_SNE(self->cu_target2, G->cu_string_null))) break;
		// cu_t = find(cu_t, targetname, self.cu_target2);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, self->cu_target2.bits ());
		// if (!cu_t) break;
		if (!cu_t)
		{
			break;
		}
		// cu_i = cu_i + 1;
		cu_i = cu_i + 1.0f;
	}
	// }
	// cu_t = world;
	cu_t = G->world.ofs ();
	// while (self.cu_target3 != cu_string_null)
	for (;;)
	{
		frame.loop (3);
		if (!QI(QCPP_SNE(self->cu_target3, G->cu_string_null))) break;
		// cu_t = find(cu_t, targetname, self.cu_target3);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, self->cu_target3.bits ());
		// if (!cu_t) break;
		if (!cu_t)
		{
			break;
		}
		// cu_i = cu_i + 1;
		cu_i = cu_i + 1.0f;
	}
	// }
	// cu_t = world;
	cu_t = G->world.ofs ();
	// while (self.cu_target4 != cu_string_null)
	for (;;)
	{
		frame.loop (3);
		if (!QI(QCPP_SNE(self->cu_target4, G->cu_string_null))) break;
		// cu_t = find(cu_t, targetname, self.cu_target4);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, self->cu_target4.bits ());
		// if (!cu_t) break;
		if (!cu_t)
		{
			break;
		}
		// cu_i = cu_i + 1;
		cu_i = cu_i + 1.0f;
	}
	// }
	// self.cu_cnt = cu_i;
	self.set (&qfields::cu_cnt, cu_i);
	// self.frags = 0;
	self.set (&qfields::frags, 0.0f);
	// cu_t = world;
	cu_t = G->world.ofs ();
	// while (self.killtarget != cu_string_null)
	for (;;)
	{
		frame.loop (3);
		if (!QI(QCPP_SNE(self->killtarget, G->cu_string_null))) break;
		// cu_t = find(cu_t, targetname, self.killtarget);
		cu_t = QBUILTINI(qb::find, cu_t, fld::targetname, self->killtarget.bits ());
		// if (!cu_t) break;
		if (!cu_t)
		{
			// }
			return;
		}
		// self.frags += 1;
		self.set (&qfields::frags, self->frags + 1.0f);
	}
	// }
	// }
}

// copper/cu_subs_tgt.qc:569
float cu_SUB_VerifyTrigger (int cu_tg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_VerifyTrigger, 3);
	const Ent self = game::self ();
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (cu_tg.classname == "light" ||
	t0 = QI(QCPP_SEQ(E(cu_tg)->classname, QSTR(56715, "light")));
	if (!t0)
	{
		// cu_tg.classname == "trap_shooter" ||
		t1 = QI(QCPP_SEQ(E(cu_tg)->classname, QSTR(56606, "trap_shooter")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// cu_tg.classname == "target_drop" ||
		t1 = QI(QCPP_SEQ(E(cu_tg)->classname, QSTR(75680, "target_drop")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// cu_tg.classname == "target_fade" ||
		t1 = QI(QCPP_SEQ(E(cu_tg)->classname, QSTR(75681, "target_fade")));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// cu_tg.classname == "trap_spikeshooter")
		t1 = QI(QCPP_SEQ(E(cu_tg)->classname, QSTR(56608, "trap_spikeshooter")));
	}
	if (QF(t0) || QF(t1))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_tg.killtarget == self.targetname) // id1 'killtarget must target' protection
	if (QCPP_SEQ(E(cu_tg)->killtarget, self->targetname))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_subs_tgt.qc:590
float cu_SUB_VerifyTriggerable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_VerifyTriggerable, 3);
	const Ent self = game::self ();
	float cu_validTriggerers;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	int cu_tg, t0;
	// if (self.targetname == cu_string_null) return cu_FALSE;
	if (QCPP_SEQ(self->targetname, G->cu_string_null))
	{
		return 0.0f;
	}
	// if (self.use == cu_SUB_regen || self.classname == "info_notnull") return cu_FALSE;
	t0 = QI(self->use == G->cu_SUB_regen);
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(self->classname, QSTR(75682, "info_notnull")));
	}
	if (QF(t0) || QF(t1))
	{
		return 0.0f;
	}
	// cu_validTriggerers = cu_FALSE;
	cu_validTriggerers = G->cVR_OffHand;
	// cu_tg = world;
	cu_tg = G->world.ofs ();
	// cu_tg = find(cu_tg, target, self.targetname);
	for (;;)
	{
		frame.loop (4);
		cu_tg = QBUILTINI(qb::find, cu_tg, fld::target, self->targetname.bits ());
		// if (!cu_tg) break;
		if (!cu_tg)
		{
			break;
		}
		// cu_validTriggerers |= cu_SUB_VerifyTrigger(cu_tg);
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger(cu_tg));
	}
	// }
	// cu_tg = world;
	cu_tg = G->world.ofs ();
	// cu_tg = find(cu_tg, cu_target2, self.targetname);
	for (;;)
	{
		frame.loop (4);
		cu_tg = QBUILTINI(qb::find, cu_tg, fld::cu_target2, self->targetname.bits ());
		// if (!cu_tg) break;
		if (!cu_tg)
		{
			break;
		}
		// cu_validTriggerers |= cu_SUB_VerifyTrigger(cu_tg);
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger(cu_tg));
	}
	// }
	// cu_tg = world;
	cu_tg = G->world.ofs ();
	// cu_tg = find(cu_tg, cu_target3, self.targetname);
	for (;;)
	{
		frame.loop (4);
		cu_tg = QBUILTINI(qb::find, cu_tg, fld::cu_target3, self->targetname.bits ());
		// if (!cu_tg) break;
		if (!cu_tg)
		{
			break;
		}
		// cu_validTriggerers |= cu_SUB_VerifyTrigger(cu_tg);
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger(cu_tg));
	}
	// }
	// cu_tg = world;
	cu_tg = G->world.ofs ();
	// cu_tg = find(cu_tg, cu_target4, self.targetname);
	for (;;)
	{
		frame.loop (4);
		cu_tg = QBUILTINI(qb::find, cu_tg, fld::cu_target4, self->targetname.bits ());
		// if (!cu_tg) break;
		if (!cu_tg)
		{
			// return cu_validTriggerers;
			return cu_validTriggerers;
		}
		// cu_validTriggerers |= cu_SUB_VerifyTrigger(cu_tg);
		cu_validTriggerers = (float)((int)cu_validTriggerers | (int)qc::cu_SUB_VerifyTrigger(cu_tg));
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_tgtcmp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_tgtcmp (I(OFS_PARM0), I(OFS_PARM1));
}
void cu_SUB_CopyTargets ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CopyTargets (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_SUB_AddTarget ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_AddTarget (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_SUB_MergeTargets ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_MergeTargets (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_DelayThink ()
{
	float *const qg = qcvm->globals;
	qc::cu_DelayThink ();
	QCPP_DONEG();
}
void cu_DelayThinkSilent ()
{
	float *const qg = qcvm->globals;
	qc::cu_DelayThinkSilent ();
	QCPP_DONEG();
}
void cu_DelayThinkRandom ()
{
	float *const qg = qcvm->globals;
	qc::cu_DelayThinkRandom ();
	QCPP_DONEG();
}
void cu_SUB_UseTargetsDelay ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_SUB_UseTargetsDelay (I(OFS_PARM0));
}
void cu_SUB_PrintMessage ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_PrintMessage ();
	QCPP_DONEG();
}
void cu_SUB_UseNextTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_SUB_UseNextTarget (I(OFS_PARM0), I(OFS_PARM1));
}
void cu_SUB_UseEntTargets ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_UseEntTargets (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_SUB_UseTargetsAlt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_SUB_UseTargetsAlt (I(OFS_PARM0));
}
void cu_SUB_UseTargetsByField ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_UseTargetsByField (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_SUB_KillTargets ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_KillTargets (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_SUB_UseCheck ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_SUB_UseCheck (F(OFS_PARM0));
}
void cu_SUB_UseTargetsGo ()
{
	qc::cu_SUB_UseTargetsGo ();
}
void cu_SUB_UseTargets ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_SUB_UseTargets ();
}
void cu_SUB_UseTargetsSilent ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_UseTargetsSilent ();
	QCPP_DONEG();
}
void cu_SUB_PlayerizeActivator ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_SUB_PlayerizeActivator ();
}
void cu_SUB_UseRandomTarget ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_UseRandomTarget ();
	QCPP_DONEG();
}
void cu_SUB_CountTargets ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CountTargets ();
	QCPP_DONEG();
}
void cu_SUB_VerifyTrigger ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_SUB_VerifyTrigger (I(OFS_PARM0));
}
void cu_SUB_VerifyTriggerable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_SUB_VerifyTriggerable ();
}
} // namespace qct
