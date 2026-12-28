// vr_mg_model.cpp -- the game code of QuakeC's vr_mg_model.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "gview/vr_mg_model.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int spawnflags = 89;
constexpr int solid = 9;
constexpr int count = 527;
constexpr int use = 43;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_misc_model_think_loop = 1766;
constexpr int MG_misc_model_use_loop = 1767;
constexpr int MG_misc_model_think_once = 1768;
constexpr int MG_misc_model_use_once = 1769;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_model_with_invalid_frame_range {55456}; // "misc_model with invalid frame range (cnt < frame)"
constexpr game::StrImm misc_model_with_no_model_specified {55455}; // "misc_model with no model specified"
constexpr game::StrImm misc_model_with_no_targetname {55457}; // "misc_model with no targetname"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_model.qc:29
void MG_misc_model_think_loop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_think_loop);
	// self.frame += 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if(self.frame == self.cnt)
	if (self->frame == self->cnt)
	{
		// self.frame = self.count; // Back to start
		self.set (&qfields::frame, self->count);
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// vr_mg_model.qc:38
void MG_misc_model_use_loop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_use_loop);
	float t0;
	// if(self.spawnflags & MISC_MODEL_ANIMATED_START_OFF)
	if ((float)((int)self->spawnflags & (int)qk::MISC_MODEL_ANIMATED_START_OFF) != 0.0f)
	{
		// self.spawnflags (-) MISC_MODEL_ANIMATED_START_OFF;
		t0 = self->spawnflags;
		t0 = t0 - (float)((int)t0 & (int)qk::MISC_MODEL_ANIMATED_START_OFF);
		self.set (&qfields::spawnflags, t0);
		// self.think = MG_misc_model_think_loop;
		self.set (&qfields::think, G->MG_misc_model_think_loop);
		// MG_misc_model_think_loop();
		qc::MG_misc_model_think_loop (self);
		// }
		return;
	}
	// self.spawnflags (+) MISC_MODEL_ANIMATED_START_OFF;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::MISC_MODEL_ANIMATED_START_OFF));
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// }
}

// vr_mg_model.qc:58
void MG_misc_model_think_once (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_think_once);
	// self.frame += 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if(self.frame < self.cnt)
	if (self->frame < self->cnt)
	{
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// vr_mg_model.qc:66
void MG_misc_model_use_once (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_use_once);
	// self.frame = self.count;
	self.set (&qfields::frame, self->count);
	// self.think = MG_misc_model_think_once;
	self.set (&qfields::think, G->MG_misc_model_think_once);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// vr_mg_model.qc:74
void misc_model (Ent self)
{
	QCPP_ENTERF (1770);
	float t0, t1;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		QCPP_LEAVE ();
		return;
	}
	// if(self.model == "") { objerror("misc_model with no model specified"); }
	if (QCPP_SEQ (E (self)->model, qstr::empty))
	{
		bi::objerror (qstr::misc_model_with_no_model_specified);
	}
	// precache_model(self.model);
	bi::precache_model (E (self)->model);
	// setmodel(self, self.model);
	bi::setmodel (self, E (self)->model);
	// setorigin(self, self.origin);
	bi::setorigin (self, E (self)->origin);
	// self.solid = SOLID_NOT;
	QSETF (self, fld::solid, 149869, 0.0f);
	// if(self.spawnflags == 0)
	if (E (self)->spawnflags == 0.0f)
	{
		// makestatic(self);
		bi::makestatic (self);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(self.cnt < self.frame) { objerror("misc_model with invalid frame range (cnt < frame)"); }
	if (E (self)->cnt < E (self)->frame)
	{
		bi::objerror (qstr::misc_model_with_invalid_frame_range);
	}
	// if(self.targetname == "") { objerror("misc_model with no targetname"); }
	if (QCPP_SEQ (E (self)->targetname, qstr::empty))
	{
		bi::objerror (qstr::misc_model_with_no_targetname);
	}
	// self.count = self.frame;
	QSETF (self, fld::count, 149889, E (self)->frame);
	// if(self.spawnflags & MISC_MODEL_ANIMATED_ONCE)
	if ((float)((int)E (self)->spawnflags & (int)qk::MISC_MODEL_ANIMATED_ONCE) != 0.0f)
	{
		// self.use = MG_misc_model_use_once;
		QSETI (self, fld::use, 149895, G->MG_misc_model_use_once);
		// }
		QCPP_LEAVE ();
		return;
	}
	// else if(self.spawnflags & (MISC_MODEL_ANIMATED | MISC_MODEL_ANIMATED_START_OFF))
	if ((float)((int)E (self)->spawnflags & (int)5.0f) != 0.0f)
	{
		// self.use = MG_misc_model_use_loop;
		QSETI (self, fld::use, 149902, G->MG_misc_model_use_loop);
		// self.spawnflags ^= MISC_MODEL_ANIMATED_START_OFF;
		t0 = E (self)->spawnflags;
		t1 = (float)((int)t0 & (int)-5.0f);
		t0 = (float)((int)t1 | (int)(float)((int)qk::MISC_MODEL_ANIMATED_START_OFF & (int)(-1.0f - t0)));
		QSETF (self, fld::spawnflags, 149909, t0);
		// MG_misc_model_use_loop();
		qc::MG_misc_model_use_loop (self);
	}
	// }
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_misc_model_think_loop ()
{
	float* const qg = qcvm->globals;
	qc::MG_misc_model_think_loop (game::self ());
	QCPP_DONEG ();
}
void MG_misc_model_use_loop ()
{
	float* const qg = qcvm->globals;
	qc::MG_misc_model_use_loop (game::self ());
	QCPP_DONEG ();
}
void MG_misc_model_think_once ()
{
	float* const qg = qcvm->globals;
	qc::MG_misc_model_think_once (game::self ());
	QCPP_DONEG ();
}
void MG_misc_model_use_once ()
{
	float* const qg = qcvm->globals;
	qc::MG_misc_model_use_once (game::self ());
	QCPP_DONEG ();
}
void misc_model ()
{
	float* const qg = qcvm->globals;
	qc::misc_model (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
