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
namespace fld
{
constexpr int spawnflags = 89;
constexpr int solid = 9;
constexpr int count = 527;
constexpr int use = 43;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_misc_model_think_loop = 1766;
constexpr int MG_misc_model_use_loop = 1767;
constexpr int MG_misc_model_think_once = 1768;
constexpr int MG_misc_model_use_once = 1769;
constexpr int SUB_Null = 879;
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
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame == self->cnt)
	{
		// Back to start
		self.set (&qfields::frame, self->count);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg_model.qc:38
void MG_misc_model_use_loop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_use_loop);
	if ((float)((int)self->spawnflags & (int)qk::MISC_MODEL_ANIMATED_START_OFF) != 0.0f)
	{
		float t0 = self->spawnflags;
		self.set (&qfields::spawnflags, t0 - (float)((int)t0 & (int)qk::MISC_MODEL_ANIMATED_START_OFF));
		self.set (&qfields::think, game::Fn (fnum::MG_misc_model_think_loop));
		qc::MG_misc_model_think_loop (self);
		return;
	}
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::MISC_MODEL_ANIMATED_START_OFF));
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, -1.0f);
}

// vr_mg_model.qc:58
void MG_misc_model_think_once (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_think_once);
	self.set (&qfields::frame, self->frame + 1.0f);
	if (self->frame < self->cnt)
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// vr_mg_model.qc:66
void MG_misc_model_use_once (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_model_use_once);
	self.set (&qfields::frame, self->count);
	self.set (&qfields::think, game::Fn (fnum::MG_misc_model_think_once));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg_model.qc:74
void misc_model (Ent self)
{
	QCPP_ENTERF (1770);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		QCPP_LEAVE ();
		return;
	}
	if (QCPP_SEQ (E (self)->model, qstr::empty))
	{
		bi::objerror (qstr::misc_model_with_no_model_specified);
	}
	bi::precache_model (E (self)->model);
	bi::setmodel (self, E (self)->model);
	bi::setorigin (self, E (self)->origin);
	QSETF (self, fld::solid, 149869, qk::SOLID_NOT);
	if (E (self)->spawnflags == 0.0f)
	{
		bi::makestatic (self);
		QCPP_LEAVE ();
		return;
	}
	if (E (self)->cnt < E (self)->frame)
	{
		bi::objerror (qstr::misc_model_with_invalid_frame_range);
	}
	if (QCPP_SEQ (E (self)->targetname, qstr::empty))
	{
		bi::objerror (qstr::misc_model_with_no_targetname);
	}
	QSETF (self, fld::count, 149889, E (self)->frame);
	if ((float)((int)E (self)->spawnflags & (int)qk::MISC_MODEL_ANIMATED_ONCE) != 0.0f)
	{
		QSETI (self, fld::use, 149895, game::Fn (fnum::MG_misc_model_use_once));
		QCPP_LEAVE ();
		return;
	}
	if ((float)((int)E (self)->spawnflags & ((int)qk::MISC_MODEL_ANIMATED | (int)qk::MISC_MODEL_ANIMATED_START_OFF)) != 0.0f)
	{
		QSETI (self, fld::use, 149902, game::Fn (fnum::MG_misc_model_use_loop));
		float t0 = E (self)->spawnflags;
		t0 = (float)((int)((float)((int)t0 & (int)-5.0f)) |
		             (int)(float)((int)qk::MISC_MODEL_ANIMATED_START_OFF & (int)(-1.0f - t0)));
		QSETF (self, fld::spawnflags, 149909, t0);
		qc::MG_misc_model_use_loop (self);
	}
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
