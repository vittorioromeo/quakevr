// vr_mg_model.cpp -- the game code of QuakeC's vr_mg_model.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int objerror = 10;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int makestatic = 47;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_misc_model_think_loop = 1766;
constexpr int MG_misc_model_use_loop = 1767;
constexpr int MG_misc_model_think_once = 1768;
constexpr int MG_misc_model_use_once = 1769;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg_model.qc:29
void MG_misc_model_think_loop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_think_loop, 8);
	const Ent self = game::self ();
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
void MG_misc_model_use_loop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_use_loop, 4);
	const Ent self = game::self ();
	float t0;
	// if(self.spawnflags & MISC_MODEL_ANIMATED_START_OFF)
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags (-) MISC_MODEL_ANIMATED_START_OFF;
		t0 = self->spawnflags;
		t0 = t0 - (float)((int)t0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		self.set (&qfields::spawnflags, t0);
		// self.think = MG_misc_model_think_loop;
		self.set (&qfields::think, G->MG_misc_model_think_loop);
		// MG_misc_model_think_loop();
		qc::MG_misc_model_think_loop();
		// }
		return;
	}
	// self.spawnflags (+) MISC_MODEL_ANIMATED_START_OFF;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// }
}

// vr_mg_model.qc:58
void MG_misc_model_think_once ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_think_once, 8);
	const Ent self = game::self ();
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
void MG_misc_model_use_once ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_use_once, 9);
	const Ent self = game::self ();
	// self.frame = self.count;
	self.set (&qfields::frame, self->count);
	// self.think = MG_misc_model_think_once;
	self.set (&qfields::think, G->MG_misc_model_think_once);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// vr_mg_model.qc:74
void misc_model ()
{
	QCPP_ENTERF(1770, 1);
	float t0, t1;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.model == "") { objerror("misc_model with no model specified"); }
	if (QCPP_SEQ(E(G->self)->model, QSTR(53425, "")))
	{
		QBUILTIN(qb::objerror, QSTR(55455, "misc_model with no model specified"));
	}
	// precache_model(self.model);
	QBUILTIN(qb::precache_model, E(G->self)->model.bits ());
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, E(G->self)->model.bits ());
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 149869, 0.0f);
	// if(self.spawnflags == 0)
	if (E(G->self)->spawnflags == 0.0f)
	{
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.cnt < self.frame) { objerror("misc_model with invalid frame range (cnt < frame)"); }
	if (E(G->self)->cnt < E(G->self)->frame)
	{
		QBUILTIN(qb::objerror, QSTR(55456, "misc_model with invalid frame range (cnt < frame)"));
	}
	// if(self.targetname == "") { objerror("misc_model with no targetname"); }
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		QBUILTIN(qb::objerror, QSTR(55457, "misc_model with no targetname"));
	}
	// self.count = self.frame;
	QSETF(G->self, fld::count, 149889, E(G->self)->frame);
	// if(self.spawnflags & MISC_MODEL_ANIMATED_ONCE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.use = MG_misc_model_use_once;
		QSETI(G->self, fld::use, 149895, G->MG_misc_model_use_once);
		// }
		QCPP_LEAVE(); return;
	}
	// else if(self.spawnflags & (MISC_MODEL_ANIMATED | MISC_MODEL_ANIMATED_START_OFF))
	if ((float)((int)E(G->self)->spawnflags & (int)5.0f) != 0.0f)
	{
		// self.use = MG_misc_model_use_loop;
		QSETI(G->self, fld::use, 149902, G->MG_misc_model_use_loop);
		// self.spawnflags ^= MISC_MODEL_ANIMATED_START_OFF;
		t0 = E(G->self)->spawnflags;
		t1 = (float)((int)t0 & (int)-5.0f);
		t0 = (float)((int)t1 | (int)(float)((int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ & (int)(-1.0f - t0)));
		QSETF(G->self, fld::spawnflags, 149909, t0);
		// MG_misc_model_use_loop();
		qc::MG_misc_model_use_loop();
	}
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_misc_model_think_loop ()
{
	float *const qg = qcvm->globals;
	qc::MG_misc_model_think_loop ();
	QCPP_DONEG();
}
void MG_misc_model_use_loop ()
{
	float *const qg = qcvm->globals;
	qc::MG_misc_model_use_loop ();
	QCPP_DONEG();
}
void MG_misc_model_think_once ()
{
	float *const qg = qcvm->globals;
	qc::MG_misc_model_think_once ();
	QCPP_DONEG();
}
void MG_misc_model_use_once ()
{
	float *const qg = qcvm->globals;
	qc::MG_misc_model_use_once ();
	QCPP_DONEG();
}
void misc_model ()
{
	float *const qg = qcvm->globals;
	qc::misc_model ();
	QCPP_DONEG();
}
} // namespace qct
