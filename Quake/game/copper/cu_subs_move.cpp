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
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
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
	glm::vec3 cu_t_angle;
	// if (self.movedir != cu_VEC_ORIGIN) return; // we already did
	if (qvne (self->movedir, qk::VEC_ORIGIN))
	{
		return;
	}
	// cu_t_angle = '0 0 0';
	cu_t_angle = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if (self.mangle != '0 0 0')
	if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// cu_t_angle = self.angles;
		cu_t_angle = self->angles;
		// if (cu_t_angle == '0 -1 0')
		if (qveq (cu_t_angle, glm::vec3 (0.0f, -1.0f, 0.0f)))
		{
			// cu_t_angle = '0 -90 0';
			cu_t_angle = glm::vec3 (0.0f, -90.0f, 0.0f);
			// else if (cu_t_angle == '0 -2 0')
		}
		else if (qveq (cu_t_angle, glm::vec3 (0.0f, -2.0f, 0.0f)))
		{
			// cu_t_angle = '0 90 0';
			cu_t_angle = glm::vec3 (0.0f, 90.0f, 0.0f);
		}
		// self.angles = cu_Vector(self.mangle_y,self.mangle_x,self.mangle_z);
		self.set (&qfields::angles, qc::cu_Vector (self->mangle.y, self->mangle.x, self->mangle.z));
	}
	// if (self.angles == '0 -1 0')
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		// self.movedir = '0 0 1';
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
		// else if (self.angles == '0 -2 0')
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		// self.movedir = '0 0 -1';
		self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, -1.0f));
		// else
		// makevectors (self.angles);
	}
	else
	{
		bi::makevectors (self->angles);
		// self.movedir = v_forward;
		self.set (&qfields::movedir, G->v_forward);
		// self.angles = cu_t_angle;
	}
	self.set (&qfields::angles, cu_t_angle);
	// }
}

// copper/cu_subs_move.qc:59
void cu_SUB_CalcMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveDone);
	// setorigin(self, self.cu_finaldest);
	bi::setorigin (G->self, E (G->self)->cu_finaldest);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if (self.cu_think1)
	if (E (G->self)->cu_think1)
	{
		// self.cu_think1();
		QCALLD (E (G->self)->cu_think1);
	}
	// }
}

// copper/cu_subs_move.qc:77
void cu_SUB_CalcMove (Ent self, glm::vec3 cu_tdest, float cu_tspeed, game::Fn cu_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMove);
	float cu_len, cu_traveltime, cu_chron;
	glm::vec3 cu_vdestdelta, v0;
	// float cu_chron = cu_localtime(self);
	cu_chron = qc::cu_localtime (self);
	// if (!cu_tspeed)
	if (!QI (cu_tspeed))
	{
		// objerror( "No speed is defined!" );
		bi::objerror (qstr::no_speed_is_defined);
	}
	// self.cu_think1 = cu_func;
	self.set (&qfields::cu_think1, cu_func);
	// self.cu_finaldest = cu_tdest;
	self.set (&qfields::cu_finaldest, cu_tdest);
	// self.think = cu_SUB_CalcMoveDone;
	self.set (&qfields::think, G->cu_SUB_CalcMoveDone);
	// if (cu_tdest == self.origin)
	if (qveq (cu_tdest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.nextthink = cu_chron + 0.1;
		self.set (&qfields::nextthink, cu_chron + 0.100000001f);
		// return;
		return;
	}
	// cu_vdestdelta = cu_tdest - self.origin;
	cu_vdestdelta = cu_tdest - self->origin;
	// cu_len = vlen (cu_vdestdelta);
	cu_len = qbi::vlen (cu_vdestdelta);
	// cu_traveltime = cu_len / cu_tspeed;
	cu_traveltime = cu_len / cu_tspeed;
	// if (cu_traveltime < 0.1)
	if (cu_traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.nextthink = cu_chron + 0.1;
		self.set (&qfields::nextthink, cu_chron + 0.100000001f);
		// return;
		return;
	}
	// self.nextthink = cu_chron + cu_traveltime;
	self.set (&qfields::nextthink, cu_chron + cu_traveltime);
	// self.velocity = cu_vdestdelta * (1/cu_traveltime); // qcc won't take vec/float
	v0 = cu_vdestdelta * (1.0f / cu_traveltime);
	self.set (&qfields::velocity, v0);
	// }
}

// copper/cu_subs_move.qc:138
void cu_shadowmonitor_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shadowmonitor_think);
	float cu_frac, t0;
	int cu_o, t1;
	// entity cu_o = self.owner;
	cu_o = self->owner.ofs ();
	// cu_frac = vlen(cu_o.origin - self.pos2) / vlen(self.pos2 - self.pos1);
	t0 = qbi::vlen (E (cu_o)->origin - self->pos2);
	cu_frac = t0 / qbi::vlen (self->pos2 - self->pos1);
	// if (self.cu_customflags & cu_CFL_INVLIGHT)
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_INVLIGHT) != 0.0f)
	{
		// cu_frac = 1 - cu_frac;
		cu_frac = 1.0f - cu_frac;
	}
	// cu_bmodel_lightstyle(cu_o, cu_frac);
	qc::cu_bmodel_lightstyle (Ent (cu_o), cu_frac);
	// self.nextthink = time + cu_min(0.05, (cu_o.nextthink - cu_localtime(cu_o)));
	t0 = E (cu_o)->nextthink;
	t0 = t0 - qc::cu_localtime (Ent (cu_o));
	F (OFS_RETURN) = qc::cu_min (0.0500000007f, t0);
	t1 = QCPP_ADDRESS (self, fld::nextthink, 783968);
	QCPP_STOREP (t1, QI (G->time + F (OFS_RETURN)));
	// if (self.nextthink <= time ||
	t0 = self->nextthink <= G->time;
	if (!QI (t0))
	{
		// cu_localtime(cu_o) > self.cu_lifetime_finished ||
		F (OFS_RETURN) = qc::cu_localtime (Ent (cu_o));
		t1 = QI (F (OFS_RETURN) > self->cu_lifetime_finished);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// self.state != cu_o.state)
		t1 = QI (self->state != E (cu_o)->state);
	}
	if (t0 || QF (t1))
	{
		// remove(self);
		bi::remove (self);
	}
	// }
}

// copper/cu_subs_move.qc:161
void cu_SUB_CalcMoveLight (Ent self, glm::vec3 cu_tstart, glm::vec3 cu_tdest, float cu_tspeed, game::Fn cu_endfn, float cu_invert)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveLight);
	float t0, t1;
	int cu_mon;
	// if (self.style || self.cu_switchshadstyle)
	t0 = self->style;
	if (t0 || self->cu_switchshadstyle)
	{
		// entity cu_mon = spawn();
		cu_mon = bi::spawn ().ofs ();
		// cu_mon.classname = "shadowmonitor";
		Ent (cu_mon).set (&qfields::classname, qstr::shadowmonitor);
		// cu_mon.owner = self;
		Ent (cu_mon).set (&qfields::owner, self);
		// cu_mon.state = self.state; // removes self if these stop matching
		Ent (cu_mon).set (&qfields::state, self->state);
		// cu_mon.cu_lifetime_finished = cu_localtime(self) + vlen(cu_tdest - self.origin) / cu_tspeed;
		t0 = qc::cu_localtime (self);
		t1 = qbi::vlen (cu_tdest - self->origin) / cu_tspeed;
		t0 = t0 + t1;
		Ent (cu_mon).set (&qfields::cu_lifetime_finished, t0);
		// cu_mon.think = cu_shadowmonitor_think;
		Ent (cu_mon).set (&qfields::think, G->cu_shadowmonitor_think);
		// cu_mon.nextthink = time;
		Ent (cu_mon).set (&qfields::nextthink, G->time);
		// cu_mon.pos1 = cu_tstart;
		Ent (cu_mon).set (&qfields::pos1, cu_tstart);
		// cu_mon.pos2 = cu_tdest;
		Ent (cu_mon).set (&qfields::pos2, cu_tdest);
		// if (cu_invert)
		if (cu_invert != 0.0f)
		{
			// cu_mon.cu_customflags |= cu_CFL_INVLIGHT;
			Ent (cu_mon).set (&qfields::cu_customflags, (float)((int)E (cu_mon)->cu_customflags | (int)qk::cu_CFL_INVLIGHT));
		}
		// cu_SUB_CalcMove(cu_tdest, cu_tspeed, cu_endfn);
	}
	qc::cu_SUB_CalcMove (self, cu_tdest, cu_tspeed, cu_endfn);
	// }
}

// copper/cu_subs_move.qc:191
void cu_SUB_CalcMoveCurveSeg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveCurveSeg);
	float cu_chron, cu_t, cu_wishspeed, cu_traveltime;
	glm::vec3 cu_destdelta, v0;
	// float cu_chron = cu_localtime(self);
	cu_chron = qc::cu_localtime (G->self);
	// if (self.cu_cnt == self.count)
	if (E (G->self)->cu_cnt == E (G->self)->count)
	{
		// self.pos2 = cu_VEC_ORIGIN;
		game::self ().set (&qfields::pos2, qk::VEC_ORIGIN);
		// cu_SUB_CalcMoveDone();
		qc::cu_SUB_CalcMoveDone ();
		// return;
		return;
	}
	// self.cu_cnt += 1;
	game::self ().set (&qfields::cu_cnt, E (G->self)->cu_cnt + 1.0f);
	// float cu_t = self.cu_cnt / self.count;
	cu_t = E (G->self)->cu_cnt / E (G->self)->count;
	// vector cu_destdelta = cu_bez(self.pos1, self.pos2, self.cu_finaldest, cu_t) - self.origin;
	QSETV (OFS_RETURN, qc::cu_bez (E (G->self)->pos1, E (G->self)->pos2, E (G->self)->cu_finaldest, cu_t));
	cu_destdelta = QV (OFS_RETURN) - E (G->self)->origin;
	// float cu_wishspeed = cu_lerp(self.speed, self.speed2, cu_t);
	cu_wishspeed = qc::cu_lerp (E (G->self)->speed, E (G->self)->speed2, cu_t);
	// float cu_traveltime = vlen(cu_destdelta) / cu_wishspeed;
	cu_traveltime = qbi::vlen (cu_destdelta) / cu_wishspeed;
	// if (cu_traveltime < 0.05)
	if (cu_traveltime < 0.0500000007f)
	{
		// self.velocity = cu_VEC_ORIGIN;
		game::self ().set (&qfields::velocity, qk::VEC_ORIGIN);
		// self.nextthink = cu_chron + 0.05;
		game::self ().set (&qfields::nextthink, cu_chron + 0.0500000007f);
		// self.think = cu_SUB_CalcMoveDone;
		game::self ().set (&qfields::think, G->cu_SUB_CalcMoveDone);
		// return;
		return;
	}
	// self.velocity = cu_destdelta * (1/cu_traveltime);
	v0 = cu_destdelta * (1.0f / cu_traveltime);
	game::self ().set (&qfields::velocity, v0);
	// self.think = cu_SUB_CalcMoveCurveSeg;
	game::self ().set (&qfields::think, G->cu_SUB_CalcMoveCurveSeg);
	// self.nextthink = cu_chron + cu_traveltime;
	game::self ().set (&qfields::nextthink, cu_chron + cu_traveltime);
	// }
}

// copper/cu_subs_move.qc:222
void cu_SUB_CalcMoveCurve (glm::vec3 cu_end, glm::vec3 cu_ctrl, float cu_segs, float cu_speedStart, float cu_speedEnd, game::Fn cu_fnDone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcMoveCurve);
	// self.pos1 = self.origin;
	game::self ().set (&qfields::pos1, E (G->self)->origin);
	// self.pos2 = cu_ctrl;
	game::self ().set (&qfields::pos2, cu_ctrl);
	// self.cu_finaldest = cu_end;
	game::self ().set (&qfields::cu_finaldest, cu_end);
	// self.speed = cu_speedStart;
	game::self ().set (&qfields::speed, cu_speedStart);
	// self.speed2 = cu_speedEnd;
	game::self ().set (&qfields::speed2, cu_speedEnd);
	// self.cu_cnt = 0;
	game::self ().set (&qfields::cu_cnt, 0.0f);
	// self.count = cu_segs;
	game::self ().set (&qfields::count, cu_segs);
	// self.cu_think1 = cu_fnDone;
	game::self ().set (&qfields::cu_think1, cu_fnDone);
	// cu_SUB_CalcMoveCurveSeg();
	qc::cu_SUB_CalcMoveCurveSeg ();
	// }
}

// copper/cu_subs_move.qc:247
void cu_SUB_CalcAngleMoveDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcAngleMoveDone);
	// self.angles = self.cu_dest2;
	game::self ().set (&qfields::angles, E (G->self)->cu_dest2);
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if (self.cu_think1)
	if (E (G->self)->cu_think1)
	{
		// self.cu_think1();
		QCALLD (E (G->self)->cu_think1);
	}
	// }
}

// copper/cu_subs_move.qc:267
void cu_SUB_CalcAngleMove (Ent self, glm::vec3 cu_destangle, float cu_tspeed, game::Fn cu_func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SUB_CalcAngleMove);
	float cu_len, cu_traveltime;
	glm::vec3 cu_destdelta, v0;
	// if (!cu_tspeed)
	if (!QI (cu_tspeed))
	{
		// objerror( "No speed is defined!");
		bi::objerror (qstr::no_speed_is_defined);
	}
	// cu_destdelta = cu_destangle - self.angles;
	cu_destdelta = cu_destangle - self->angles;
	// cu_len = vlen (cu_destdelta);
	cu_len = qbi::vlen (cu_destdelta);
	// cu_traveltime = cu_len / cu_tspeed;
	cu_traveltime = cu_len / cu_tspeed;
	// self.nextthink = self.ltime + cu_traveltime;
	self.set (&qfields::nextthink, self->ltime + cu_traveltime);
	// self.avelocity = cu_destdelta * (1 / cu_traveltime);
	v0 = cu_destdelta * (1.0f / cu_traveltime);
	self.set (&qfields::avelocity, v0);
	// self.cu_think1 = cu_func;
	self.set (&qfields::cu_think1, cu_func);
	// self.cu_dest2 = cu_destangle;
	self.set (&qfields::cu_dest2, cu_destangle);
	// self.think = cu_SUB_CalcAngleMoveDone;
	self.set (&qfields::think, G->cu_SUB_CalcAngleMoveDone);
	// }
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SetMovedir ()
{
	float* const qg = qcvm->globals;
	qc::cu_SetMovedir (game::self ());
	QCPP_DONEG ();
}
void cu_SUB_CalcMoveDone ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveDone ();
	QCPP_DONEG ();
}
void cu_SUB_CalcMove ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CalcMove (game::self (), QV (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void cu_shadowmonitor_think ()
{
	float* const qg = qcvm->globals;
	qc::cu_shadowmonitor_think (game::self ());
	QCPP_DONEG ();
}
void cu_SUB_CalcMoveLight ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveLight (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), game::Fn (I (OFS_PARM3)), F (OFS_PARM4));
	QCPP_DONEG ();
}
void cu_SUB_CalcMoveCurveSeg ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveCurveSeg ();
	QCPP_DONEG ();
}
void cu_SUB_CalcMoveCurve ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveCurve (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), game::Fn (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void cu_SUB_CalcAngleMoveDone ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CalcAngleMoveDone ();
	QCPP_DONEG ();
}
void cu_SUB_CalcAngleMove ()
{
	float* const qg = qcvm->globals;
	qc::cu_SUB_CalcAngleMove (game::self (), QV (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
} // namespace qct
