// cu_subs.cpp -- the game code of QuakeC's copper/cu_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_subs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
}

// copper/cu_subs.qc:22
void cu_SUB_Remove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_Remove);
	bi::remove (self);
}

// copper/cu_subs.qc:24
void cu_SUB_RemoveSoon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_RemoveSoon);
	self.set (&qfields::model, G->cu_string_null);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::touch, game::Fn (fnum::cu_SUB_Null));
	self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
	self.set (&qfields::think, game::Fn (fnum::cu_SUB_Remove));
	self.set (&qfields::nextthink, G->time);
}

// copper/cu_subs.qc:44
void cu_RemoveTarget (Ent self, Ent cu_victim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_RemoveTarget);
	// iw -- don't change kill count when removing a dead monster
	if ((float)((int)E (cu_victim)->flags & (int)qk::FL_MONSTER) && (E (cu_victim)->deadflag == qk::DEAD_NO))
	{
		qc::cu_addmonster (self, -1.0f);
	}
	else if ((float)((int)E (cu_victim)->cu_customflags & (int)qk::cu_CFL_SPAWNER) != 0.0f)
	{
		if (E (cu_victim)->count > 0.0f)
		{
			qc::cu_addmonster (self, -1.0f * E (cu_victim)->count);
		}
	}
	else if (E (cu_victim)->cu_trigger_field != G->world)
	{
		bi::remove (E (cu_victim)->cu_trigger_field);
	}
	qc::sound (cu_victim, qk::CHAN_VOICE, qstr::misc_null_wav, 1.0f, 1.0f);
	bi::remove (cu_victim);
}

// copper/cu_subs.qc:75
void cu_SUB_CallAsSelf (game::Fn cu_fun, Ent cu_newself)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CallAsSelf);
	const SelfScope selfScope (cu_newself);
	QCALLD (cu_fun);
}

// copper/cu_subs.qc:92
void cu_SUB_ChangeModel (Ent cu_ent, Str cu_mdl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_ChangeModel);
	glm::vec3 cu_sz = E (cu_ent)->size;
	glm::vec3 cu_smin = E (cu_ent)->mins;
	glm::vec3 cu_smax = E (cu_ent)->maxs;
	bi::setmodel (cu_ent, cu_mdl);
	if (qveq (cu_sz, qk::VEC_ORIGIN))
	{
		bi::setsize (cu_ent, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		return;
	}
	bi::setsize (cu_ent, cu_smin, cu_smax);
}

// copper/cu_subs.qc:122
float cu_SUB_ShouldSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_ShouldSpawn);
	if (self->worldtype && (self->worldtype <= 1.29999995f))
	{
		bi::remove (self);
		return 0.0f;
	}
	float t0 = (float)((int)self->spawnflags & (int)qk::cu_SPAWN_COOPONLY);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::cu_SPAWN_NOTCOOP);
	}
	if (t0 && t1)
	{
		bi::dprint (qstr::cooponly_and_notincoop_flags_both_set);
	}
	if (((float)((int)self->spawnflags & (int)qk::cu_SPAWN_NOTCOOP) && G->coop) ||
	    ((float)((int)self->spawnflags & (int)qk::cu_SPAWN_COOPONLY) && (!G->coop)))
	{
		bi::remove (self);
		return 0.0f;
	}
	if (self->impulse != 0.0f)
	{
		if (self->impulse >= 20.0f && self->impulse < 40.0f)
		{
			int cu_t = bi::spawn ().ofs ();
			Ent (cu_t).set (&qfields::owner, self);
			Ent (cu_t).set (&qfields::impulse, self->impulse);
			Ent (cu_t).set (&qfields::classname, qstr::tg_imp);
			self.set (&qfields::impulse, 0.0f);
			return 1.0f;
		}
		bi::ftos (self->impulse);
		qc::cu_dprint5 (qstr::dot_dot_dot_dot_dot_dot,
		                self->classname,
		                qstr::with_impulse,
		                Str (QI (F (OFS_RETURN))),
		                qstr::not_in_the_triggerable_range_20);
	}
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
