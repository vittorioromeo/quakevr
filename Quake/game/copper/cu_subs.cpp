// cu_subs.cpp -- the game code of QuakeC's copper/cu_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_subs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_SUB_Null = 21828;
constexpr int cu_SUB_Remove = 21829;
constexpr int cu_SUB_RemoveSoon = 21830;
constexpr int cu_RemoveTarget = 21831;
constexpr int cu_SUB_CallAsSelf = 21832;
constexpr int cu_SUB_ChangeModel = 21833;
constexpr int cu_SUB_ShouldSpawn = 21834;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cooponly_and_notincoop_flags_both_set {75657}; // "........ cooponly and notincoop flags both set on the sam..."
constexpr game::StrImm dot_dot_dot_dot_dot_dot {75659}; // "........ "
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm not_in_the_triggerable_range_20 {75661}; // "not in the triggerable range (20-39)\n"
constexpr game::StrImm tg_imp {75658}; // "tg_imp"
constexpr game::StrImm with_impulse {75660}; // " with impulse "
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_subs.qc:13
void cu_SUB_Null ()
{
	const FnFrame frame (fnum::cu_SUB_Null);
	// void() cu_SUB_Null = {}
}

// copper/cu_subs.qc:22
void cu_SUB_Remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_Remove);
	// void() cu_SUB_Remove = { remove(self); }
	bi::remove (self);
}

// copper/cu_subs.qc:24
void cu_SUB_RemoveSoon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_RemoveSoon);
	// self.model = cu_string_null;
	self.set (&qfields::model, G->cu_string_null);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// self.use = cu_SUB_Null;
	self.set (&qfields::use, G->cu_SUB_Null);
	// self.think = cu_SUB_Remove;
	self.set (&qfields::think, G->cu_SUB_Remove);
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// }
}

// copper/cu_subs.qc:44
void cu_RemoveTarget (Ent self, Ent cu_victim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_RemoveTarget);
	float t0, t1;
	// if (cu_victim.flags & cu_FL_MONSTER && cu_victim.deadflag == cu_DEAD_NO) // iw -- don't change kill count when removing a dead monster
	t0 = (float)((int)E (cu_victim)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (cu_victim)->deadflag == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// cu_addmonster(-1);
		qc::cu_addmonster (self, -1.0f);
		// else if (cu_victim.cu_customflags & cu_CFL_SPAWNER)
	}
	else if ((float)((int)E (cu_victim)->cu_customflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// if (cu_victim.count > 0)
		if (E (cu_victim)->count > 0.0f)
		{
			// cu_addmonster(-1 * cu_victim.count);
			qc::cu_addmonster (self, -1.0f * E (cu_victim)->count);
		}
		// else if (cu_victim.cu_trigger_field != world)
	}
	else if (E (cu_victim)->cu_trigger_field != G->world)
	{
		// remove(cu_victim.cu_trigger_field);
		bi::remove (E (cu_victim)->cu_trigger_field);
	}
	// sound(cu_victim, cu_CHAN_VOICE, "misc/null.wav", 1, 1);
	qc::sound (cu_victim, G->VR_ATT_DAGGER_, qstr::misc_null_wav, 1.0f, 1.0f);
	// remove (cu_victim);
	bi::remove (cu_victim);
	// }
}

// copper/cu_subs.qc:75
void cu_SUB_CallAsSelf (game::Fn cu_fun, Ent cu_newself)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CallAsSelf);
	// cu_oself = self;
	// self = cu_newself;
	const SelfScope selfScope (cu_newself);
	// cu_fun();
	QCALLD (cu_fun);
	// self = cu_oself;
	// }
}

// copper/cu_subs.qc:92
void cu_SUB_ChangeModel (Ent cu_ent, Str cu_mdl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_ChangeModel);
	glm::vec3 cu_sz, cu_smin, cu_smax;
	// cu_sz = cu_ent.size;
	cu_sz = E (cu_ent)->size;
	// cu_smin = cu_ent.mins;
	cu_smin = E (cu_ent)->mins;
	// cu_smax = cu_ent.maxs;
	cu_smax = E (cu_ent)->maxs;
	// setmodel(cu_ent, cu_mdl);
	bi::setmodel (cu_ent, cu_mdl);
	// if (cu_sz == cu_VEC_ORIGIN)
	if (qveq (cu_sz, G->VEC_ORIGIN_))
	{
		// setsize(cu_ent, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
		bi::setsize (cu_ent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// }
		return;
	}
	// setsize(cu_ent, cu_smin, cu_smax);
	bi::setsize (cu_ent, cu_smin, cu_smax);
	// }
}

// copper/cu_subs.qc:122
float cu_SUB_ShouldSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_ShouldSpawn);
	float t0, t1;
	int cu_t;
	// if (self.cu_version && self.cu_version <= cu_version_f)
	t0 = self->worldtype;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->worldtype <= G->VR_MELEE_GUN_BUTT_;
	}
	if (t0 && t1)
	{
		// remove(self);
		bi::remove (self);
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.spawnflags & cu_SPAWN_COOPONLY && self.spawnflags & cu_SPAWN_NOTCOOP)
	t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	if (t0 && t1)
	{
		// dprint("\bwarning:\b cooponly and notincoop flags both set on the same entity");
		bi::dprint (qstr::cooponly_and_notincoop_flags_both_set);
	}
	// if ( ((self.spawnflags & cu_SPAWN_NOTCOOP) && coop) || ((self.spawnflags & cu_SPAWN_COOPONLY) && !(coop)) )
	t0 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	t1 = t0 != 0.0f;
	t0 = t0 && G->coop;
	if (!QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		t1 = t1 && (!G->coop);
	}
	if (t0 || t1)
	{
		// remove(self);
		bi::remove (self);
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.impulse)
	if (self->impulse != 0.0f)
	{
		// if (self.impulse >= 20 && self.impulse < 40)
		if (self->impulse >= 20.0f && self->impulse < 40.0f)
		{
			// entity cu_t = spawn();
			cu_t = bi::spawn ().ofs ();
			// cu_t.owner = self;
			Ent (cu_t).set (&qfields::owner, self);
			// cu_t.impulse = self.impulse;
			Ent (cu_t).set (&qfields::impulse, self->impulse);
			// cu_t.classname = "tg_imp";
			Ent (cu_t).set (&qfields::classname, qstr::tg_imp);
			// self.impulse = 0;
			self.set (&qfields::impulse, 0.0f);
			// return cu_TRUE;
			return G->TRUE_;
		}
		// else cu_dprint5("\bwarning:\b ", self.classname," with impulse ", ftos(self.impulse), "not in the triggerable range (20-39)\n");
		bi::ftos (self->impulse);
		qc::cu_dprint5 (qstr::dot_dot_dot_dot_dot_dot,
		                self->classname,
		                qstr::with_impulse,
		                Str (QI (F (OFS_RETURN))),
		                qstr::not_in_the_triggerable_range_20);
	}
	// return cu_TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SUB_Null ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_Null ();
	QCPP_DONEG ();
}
void cu_SUB_Remove ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_Remove (game::self ());
	QCPP_DONEG ();
}
void cu_SUB_RemoveSoon ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_RemoveSoon (game::self ());
	QCPP_DONEG ();
}
void cu_RemoveTarget ()
{
	float* const qg = qcvm->globals;
	qc::cu_RemoveTarget (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_SUB_CallAsSelf ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CallAsSelf (game::Fn (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void cu_SUB_ChangeModel ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_ChangeModel (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void cu_SUB_ShouldSpawn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_SUB_ShouldSpawn (game::self ());
}
} // namespace qct
