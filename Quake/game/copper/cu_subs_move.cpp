// cu_subs_move.cpp -- the game code of QuakeC's copper/cu_subs_move.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "gview/copper/cu_subs_move.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_SetMovedir = 21835;
constexpr int cu_SUB_CalcMoveDone = 21836;
constexpr int cu_SUB_CalcMove = 21837;
constexpr int cu_shadowmonitor_think = 21839;
constexpr int cu_SUB_CalcMoveLight = 21840;
constexpr int cu_SUB_CalcMoveCurveSeg = 21841;
constexpr int cu_SUB_CalcMoveCurve = 21842;
constexpr int cu_SUB_CalcAngleMoveDone = 21843;
constexpr int cu_SUB_CalcAngleMove = 21844;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm no_speed_is_defined {54046}; // "No speed is defined!"
constexpr game::StrImm shadowmonitor {75665}; // "shadowmonitor"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_subs_move.qc:19
void cu_SetMovedir (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SetMovedir);
	// we already did
	if (qvne (self->movedir, qk::VEC_ORIGIN))
	{
		return;
	}
	glm::vec3 cu_t_angle = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		cu_t_angle = self->angles;
		if (qveq (cu_t_angle, glm::vec3 (0.0f, -1.0f, 0.0f)))
		{
			cu_t_angle = glm::vec3 (0.0f, -90.0f, 0.0f);
		}
		else if (qveq (cu_t_angle, glm::vec3 (0.0f, -2.0f, 0.0f)))
		{
			cu_t_angle = glm::vec3 (0.0f, 90.0f, 0.0f);
		}
		self.set (&qfields::angles, qc::cu_Vector (self->mangle.y, self->mangle.x, self->mangle.z));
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
	self.set (&qfields::angles, cu_t_angle);
}

// copper/cu_subs_move.qc:59
void cu_SUB_CalcMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveDone);
	bi::setorigin (G->self, E (G->self)->cu_finaldest);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->cu_think1)
	{
		QCALLD (E (G->self)->cu_think1);
	}
}

// copper/cu_subs_move.qc:77
void cu_SUB_CalcMove (Ent self, glm::vec3 cu_tdest, float cu_tspeed, game::Fn cu_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMove);
	float cu_chron = qc::cu_localtime (self);
	if (!QI (cu_tspeed))
	{
		bi::objerror (qstr::no_speed_is_defined);
	}
	self.set (&qfields::cu_think1, cu_func);
	self.set (&qfields::cu_finaldest, cu_tdest);
	self.set (&qfields::think, game::Fn (fnum::cu_SUB_CalcMoveDone));
	if (qveq (cu_tdest, self->origin))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::nextthink, cu_chron + 0.100000001f);
		return;
	}
	glm::vec3 cu_vdestdelta = cu_tdest - self->origin;
	float cu_len = qbi::vlen (cu_vdestdelta);
	float cu_traveltime = cu_len / cu_tspeed;
	if (cu_traveltime < 0.100000001f)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::nextthink, cu_chron + 0.100000001f);
		return;
	}
	self.set (&qfields::nextthink, cu_chron + cu_traveltime);
	// qcc won't take vec/float
	glm::vec3 v0 = cu_vdestdelta * (1.0f / cu_traveltime);
	self.set (&qfields::velocity, v0);
}

// copper/cu_subs_move.qc:138
void cu_shadowmonitor_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shadowmonitor_think);
	int cu_o = self->owner.ofs ();
	float cu_frac = qbi::vlen (E (cu_o)->origin - self->pos2) / qbi::vlen (self->pos2 - self->pos1);
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_INVLIGHT) != 0.0f)
	{
		cu_frac = 1.0f - cu_frac;
	}
	qc::cu_bmodel_lightstyle (Ent (cu_o), cu_frac);
	float t0 = E (cu_o)->nextthink;
	t0 = t0 - qc::cu_localtime (Ent (cu_o));
	F (OFS_RETURN) = qc::cu_min (0.0500000007f, t0);
	int t1 = QCPP_ADDRESS (self, fld::nextthink, 783968);
	QCPP_STOREP (t1, QI (G->time + F (OFS_RETURN)));
	t0 = self->nextthink <= G->time;
	if (!QI (t0))
	{
		float t90 = qc::cu_localtime (Ent (cu_o));
		t1 = QI (t90 > self->cu_lifetime_finished);
	}
	if (t0 || QF (t1) || (self->state != E (cu_o)->state))
	{
		bi::remove (self);
	}
}

// copper/cu_subs_move.qc:161
void cu_SUB_CalcMoveLight (Ent self, glm::vec3 cu_tstart, glm::vec3 cu_tdest, float cu_tspeed, game::Fn cu_endfn, float cu_invert)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveLight);
	if (self->style || self->cu_switchshadstyle)
	{
		int cu_mon = bi::spawn ().ofs ();
		Ent (cu_mon).set (&qfields::classname, qstr::shadowmonitor);
		Ent (cu_mon).set (&qfields::owner, self);
		// removes self if these stop matching
		Ent (cu_mon).set (&qfields::state, self->state);
		float t0 = qc::cu_localtime (self);
		Ent (cu_mon).set (&qfields::cu_lifetime_finished, t0 + (qbi::vlen (cu_tdest - self->origin) / cu_tspeed));
		Ent (cu_mon).set (&qfields::think, game::Fn (fnum::cu_shadowmonitor_think));
		Ent (cu_mon).set (&qfields::nextthink, G->time);
		Ent (cu_mon).set (&qfields::pos1, cu_tstart);
		Ent (cu_mon).set (&qfields::pos2, cu_tdest);
		if (cu_invert != 0.0f)
		{
			Ent (cu_mon).set (&qfields::cu_customflags, (float)((int)E (cu_mon)->cu_customflags | (int)qk::cu_CFL_INVLIGHT));
		}
	}
	qc::cu_SUB_CalcMove (self, cu_tdest, cu_tspeed, cu_endfn);
}

// copper/cu_subs_move.qc:191
void cu_SUB_CalcMoveCurveSeg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveCurveSeg);
	float cu_chron = qc::cu_localtime (G->self);
	if (E (G->self)->cu_cnt == E (G->self)->count)
	{
		game::self ().set (&qfields::pos2, qk::VEC_ORIGIN);
		qc::cu_SUB_CalcMoveDone ();
		return;
	}
	game::self ().set (&qfields::cu_cnt, E (G->self)->cu_cnt + 1.0f);
	float cu_t = E (G->self)->cu_cnt / E (G->self)->count;
	QSETV (OFS_RETURN, qc::cu_bez (E (G->self)->pos1, E (G->self)->pos2, E (G->self)->cu_finaldest, cu_t));
	glm::vec3 cu_destdelta = QV (OFS_RETURN) - E (G->self)->origin;
	float cu_wishspeed = qc::cu_lerp (E (G->self)->speed, E (G->self)->speed2, cu_t);
	float cu_traveltime = qbi::vlen (cu_destdelta) / cu_wishspeed;
	if (cu_traveltime < 0.0500000007f)
	{
		game::self ().set (&qfields::velocity, qk::VEC_ORIGIN);
		game::self ().set (&qfields::nextthink, cu_chron + 0.0500000007f);
		game::self ().set (&qfields::think, game::Fn (fnum::cu_SUB_CalcMoveDone));
		return;
	}
	glm::vec3 v0 = cu_destdelta * (1.0f / cu_traveltime);
	game::self ().set (&qfields::velocity, v0);
	game::self ().set (&qfields::think, game::Fn (fnum::cu_SUB_CalcMoveCurveSeg));
	game::self ().set (&qfields::nextthink, cu_chron + cu_traveltime);
}

// copper/cu_subs_move.qc:222
void cu_SUB_CalcMoveCurve (glm::vec3 cu_end, glm::vec3 cu_ctrl, float cu_segs, float cu_speedStart, float cu_speedEnd, game::Fn cu_fnDone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveCurve);
	game::self ().set (&qfields::pos1, E (G->self)->origin);
	game::self ().set (&qfields::pos2, cu_ctrl);
	game::self ().set (&qfields::cu_finaldest, cu_end);
	game::self ().set (&qfields::speed, cu_speedStart);
	game::self ().set (&qfields::speed2, cu_speedEnd);
	game::self ().set (&qfields::cu_cnt, 0.0f);
	game::self ().set (&qfields::count, cu_segs);
	game::self ().set (&qfields::cu_think1, cu_fnDone);
	qc::cu_SUB_CalcMoveCurveSeg ();
}

// copper/cu_subs_move.qc:247
void cu_SUB_CalcAngleMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcAngleMoveDone);
	game::self ().set (&qfields::angles, E (G->self)->cu_dest2);
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->cu_think1)
	{
		QCALLD (E (G->self)->cu_think1);
	}
}

// copper/cu_subs_move.qc:267
void cu_SUB_CalcAngleMove (Ent self, glm::vec3 cu_destangle, float cu_tspeed, game::Fn cu_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcAngleMove);
	if (!QI (cu_tspeed))
	{
		bi::objerror (qstr::no_speed_is_defined);
	}
	glm::vec3 cu_destdelta = cu_destangle - self->angles;
	float cu_len = qbi::vlen (cu_destdelta);
	float cu_traveltime = cu_len / cu_tspeed;
	self.set (&qfields::nextthink, self->ltime + cu_traveltime);
	glm::vec3 v0 = cu_destdelta * (1.0f / cu_traveltime);
	self.set (&qfields::avelocity, v0);
	self.set (&qfields::cu_think1, cu_func);
	self.set (&qfields::cu_dest2, cu_destangle);
	self.set (&qfields::think, game::Fn (fnum::cu_SUB_CalcAngleMoveDone));
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
