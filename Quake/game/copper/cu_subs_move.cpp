// cu_subs_move.cpp -- the game code of QuakeC's copper/cu_subs_move.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int movedir = 96;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int cu_think1 = 4329;
constexpr int cu_finaldest = 4326;
constexpr int think = 44;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int state = 529;
constexpr int cu_lifetime_finished = 4342;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int cu_customflags = 4335;
constexpr int cu_cnt = 4334;
constexpr int speed = 470;
constexpr int speed2 = 1983;
constexpr int count = 527;
constexpr int avelocity = 22;
constexpr int cu_dest2 = 4323;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int objerror = 10;
constexpr int remove = 14;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_subs_move.qc:19
void cu_SetMovedir ()
{
	QCPP_ENTERF(21835, 3);
	glm::vec3 cu_t_angle;
	// if (self.movedir != cu_VEC_ORIGIN) return; // we already did
	if (qvne(E(G->self)->movedir, G->VEC_ORIGIN_))
	{
		QCPP_LEAVE(); return;
	}
	// cu_t_angle = '0 0 0';
	cu_t_angle = glm::vec3(0.0f, 0.0f, 0.0f);
	// if (self.mangle != '0 0 0')
	if (qvne(E(G->self)->mangle, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// cu_t_angle = self.angles;
		cu_t_angle = E(G->self)->angles;
		// if (cu_t_angle == '0 -1 0')
		if (qveq(cu_t_angle, glm::vec3(0.0f, -1.0f, 0.0f)))
		{
			// cu_t_angle = '0 -90 0';
			cu_t_angle = glm::vec3(0.0f, -90.0f, 0.0f);
			// else if (cu_t_angle == '0 -2 0')
		}
		else if (qveq(cu_t_angle, glm::vec3(0.0f, -2.0f, 0.0f)))
		{
			// cu_t_angle = '0 90 0';
			cu_t_angle = glm::vec3(0.0f, 90.0f, 0.0f);
		}
		// self.angles = cu_Vector(self.mangle_y,self.mangle_x,self.mangle_z);
		QSETV(OFS_RETURN, qc::cu_Vector(E(G->self)->mangle.y, E(G->self)->mangle.x, E(G->self)->mangle.z));
		QSETV3(G->self, fld::angles, 783857, QV(OFS_RETURN));
	}
	// if (self.angles == '0 -1 0')
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, -1.0f, 0.0f)))
	{
		// self.movedir = '0 0 1';
		QSETV3(G->self, fld::movedir, 783862, glm::vec3(0.0f, 0.0f, 1.0f));
		// else if (self.angles == '0 -2 0')
	}
	else if (qveq(E(G->self)->angles, glm::vec3(0.0f, -2.0f, 0.0f)))
	{
		// self.movedir = '0 0 -1';
		QSETV3(G->self, fld::movedir, 783868, glm::vec3(0.0f, 0.0f, -1.0f));
		// else
		// makevectors (self.angles);
	}
	else
	{
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.movedir = v_forward;
		QSETV3(G->self, fld::movedir, 783873, G->v_forward);
		// self.angles = cu_t_angle;
	}
	QSETV3(G->self, fld::angles, 783875, cu_t_angle);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:59
void cu_SUB_CalcMoveDone ()
{
	QCPP_ENTERF(21836, 3);
	// setorigin(self, self.cu_finaldest);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->cu_finaldest);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 783881, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 783883, -1.0f);
	// if (self.cu_think1)
	if (E(G->self)->cu_think1)
	{
		// self.cu_think1();
		QCALLD(E(G->self)->cu_think1);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:77
void cu_SUB_CalcMove (glm::vec3 cu_tdest, float cu_tspeed, int cu_func)
{
	QCPP_ENTERF(21837, 2);
	float cu_len, cu_traveltime, cu_chron;
	glm::vec3 cu_vdestdelta, v0;
	// float cu_chron = cu_localtime(self);
	cu_chron = qc::cu_localtime(G->self);
	// if (!cu_tspeed)
	if (!QI(cu_tspeed))
	{
		// objerror( "No speed is defined!" );
		QBUILTIN(qb::objerror, QSTR(54046, "No speed is defined!"));
	}
	// self.cu_think1 = cu_func;
	QSETI(G->self, fld::cu_think1, 783896, cu_func);
	// self.cu_finaldest = cu_tdest;
	QSETV3(G->self, fld::cu_finaldest, 783898, cu_tdest);
	// self.think = cu_SUB_CalcMoveDone;
	QSETI(G->self, fld::think, 783900, G->cu_SUB_CalcMoveDone);
	// if (cu_tdest == self.origin)
	if (qveq(cu_tdest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 783905, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = cu_chron + 0.1;
		QSETF(G->self, fld::nextthink, 783908, cu_chron + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_vdestdelta = cu_tdest - self.origin;
	cu_vdestdelta = cu_tdest - E(G->self)->origin;
	// cu_len = vlen (cu_vdestdelta);
	cu_len = qbi::vlen(cu_vdestdelta);
	// cu_traveltime = cu_len / cu_tspeed;
	cu_traveltime = cu_len / cu_tspeed;
	// if (cu_traveltime < 0.1)
	if (cu_traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 783919, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = cu_chron + 0.1;
		QSETF(G->self, fld::nextthink, 783922, cu_chron + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = cu_chron + cu_traveltime;
	QSETF(G->self, fld::nextthink, 783926, cu_chron + cu_traveltime);
	// self.velocity = cu_vdestdelta * (1/cu_traveltime); // qcc won't take vec/float
	v0 = cu_vdestdelta * (1.0f / cu_traveltime);
	QSETV3(G->self, fld::velocity, 783930, v0);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:125
void cu_SUB_CalcMoveEnt (int cu_ent, glm::vec3 cu_tdest, float cu_tspeed, int cu_func)
{
	QCPP_ENTERF(21838, 6);
	int cu_stemp;
	// cu_stemp = self;
	cu_stemp = G->self;
	// self = cu_ent;
	G->self = cu_ent;
	// cu_SUB_CalcMove (cu_tdest, cu_tspeed, cu_func);
	qc::cu_SUB_CalcMove(cu_tdest, cu_tspeed, cu_func);
	// self = cu_stemp;
	G->self = cu_stemp;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:138
void cu_shadowmonitor_think ()
{
	QCPP_ENTERF(21839, 5);
	float cu_frac, t0;
	int cu_o, t1;
	// entity cu_o = self.owner;
	cu_o = E(G->self)->owner;
	// cu_frac = vlen(cu_o.origin - self.pos2) / vlen(self.pos2 - self.pos1);
	t0 = qbi::vlen(E(cu_o)->origin - E(G->self)->pos2);
	cu_frac = t0 / qbi::vlen(E(G->self)->pos2 - E(G->self)->pos1);
	// if (self.cu_customflags & cu_CFL_INVLIGHT)
	if ((float)((int)E(G->self)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_frac = 1 - cu_frac;
		cu_frac = 1.0f - cu_frac;
	}
	// cu_bmodel_lightstyle(cu_o, cu_frac);
	qc::cu_bmodel_lightstyle(cu_o, cu_frac);
	// self.nextthink = time + cu_min(0.05, (cu_o.nextthink - cu_localtime(cu_o)));
	t0 = E(cu_o)->nextthink;
	t0 = t0 - qc::cu_localtime(cu_o);
	F(OFS_RETURN) = qc::cu_min(0.0500000007f, t0);
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 783968);
	QCPP_STOREP(t1, QI(G->time + F(OFS_RETURN)));
	// if (self.nextthink <= time ||
	t0 = E(G->self)->nextthink <= G->time;
	if (!QI(t0))
	{
		// cu_localtime(cu_o) > self.cu_lifetime_finished ||
		F(OFS_RETURN) = qc::cu_localtime(cu_o);
		t1 = QI(F(OFS_RETURN) > E(G->self)->cu_lifetime_finished);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		// self.state != cu_o.state)
		t1 = QI(E(G->self)->state != E(cu_o)->state);
	}
	if (t0 || QF(t1))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:161
void cu_SUB_CalcMoveLight (glm::vec3 cu_tstart, glm::vec3 cu_tdest, float cu_tspeed, int cu_endfn, float cu_invert)
{
	QCPP_ENTERF(21840, 5);
	float t0, t1;
	int cu_mon;
	// if (self.style || self.cu_switchshadstyle)
	t0 = E(G->self)->style;
	if (t0 || E(G->self)->cu_switchshadstyle)
	{
		// entity cu_mon = spawn();
		cu_mon = QBUILTINI(qb::spawn);
		// cu_mon.classname = "shadowmonitor";
		QSETI(cu_mon, fld::classname, 783994, QSTR(75665, "shadowmonitor"));
		// cu_mon.owner = self;
		QSETI(cu_mon, fld::owner, 783996, G->self);
		// cu_mon.state = self.state; // removes self if these stop matching
		QSETF(cu_mon, fld::state, 783999, E(G->self)->state);
		// cu_mon.cu_lifetime_finished = cu_localtime(self) + vlen(cu_tdest - self.origin) / cu_tspeed;
		F(OFS_RETURN) = qc::cu_localtime(G->self);
		t0 = F(OFS_RETURN);
		t1 = qbi::vlen(cu_tdest - E(G->self)->origin) / cu_tspeed;
		t0 = t0 + t1;
		QSETF(cu_mon, fld::cu_lifetime_finished, 784009, t0);
		// cu_mon.think = cu_shadowmonitor_think;
		QSETI(cu_mon, fld::think, 784011, G->cu_shadowmonitor_think);
		// cu_mon.nextthink = time;
		QSETF(cu_mon, fld::nextthink, 784013, G->time);
		// cu_mon.pos1 = cu_tstart;
		QSETV3(cu_mon, fld::pos1, 784015, cu_tstart);
		// cu_mon.pos2 = cu_tdest;
		QSETV3(cu_mon, fld::pos2, 784017, cu_tdest);
		// if (cu_invert)
		if (cu_invert != 0.0f)
		{
			// cu_mon.cu_customflags |= cu_CFL_INVLIGHT;
			QSETF(cu_mon, fld::cu_customflags, 784023, (float)((int)E(cu_mon)->cu_customflags | (int)G->TRUE_));
		}
		// cu_SUB_CalcMove(cu_tdest, cu_tspeed, cu_endfn);
	}
	qc::cu_SUB_CalcMove(cu_tdest, cu_tspeed, cu_endfn);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:191
void cu_SUB_CalcMoveCurveSeg ()
{
	QCPP_ENTERF(21841, 2);
	float cu_chron, cu_t, cu_wishspeed, cu_traveltime;
	glm::vec3 cu_destdelta, v0;
	// float cu_chron = cu_localtime(self);
	cu_chron = qc::cu_localtime(G->self);
	// if (self.cu_cnt == self.count)
	if (E(G->self)->cu_cnt == E(G->self)->count)
	{
		// self.pos2 = cu_VEC_ORIGIN;
		QSETV3(G->self, fld::pos2, 784037, G->VEC_ORIGIN_);
		// cu_SUB_CalcMoveDone();
		qc::cu_SUB_CalcMoveDone();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.cu_cnt += 1;
	QSETF(G->self, fld::cu_cnt, 784043, E(G->self)->cu_cnt + 1.0f);
	// float cu_t = self.cu_cnt / self.count;
	cu_t = E(G->self)->cu_cnt / E(G->self)->count;
	// vector cu_destdelta = cu_bez(self.pos1, self.pos2, self.cu_finaldest, cu_t) - self.origin;
	QSETV(OFS_RETURN, qc::cu_bez(E(G->self)->pos1, E(G->self)->pos2, E(G->self)->cu_finaldest, cu_t));
	cu_destdelta = QV(OFS_RETURN) - E(G->self)->origin;
	// float cu_wishspeed = cu_lerp(self.speed, self.speed2, cu_t);
	cu_wishspeed = qc::cu_lerp(E(G->self)->speed, E(G->self)->speed2, cu_t);
	// float cu_traveltime = vlen(cu_destdelta) / cu_wishspeed;
	cu_traveltime = qbi::vlen(cu_destdelta) / cu_wishspeed;
	// if (cu_traveltime < 0.05)
	if (cu_traveltime < 0.0500000007f)
	{
		// self.velocity = cu_VEC_ORIGIN;
		QSETV3(G->self, fld::velocity, 784065, G->VEC_ORIGIN_);
		// self.nextthink = cu_chron + 0.05;
		QSETF(G->self, fld::nextthink, 784068, cu_chron + 0.0500000007f);
		// self.think = cu_SUB_CalcMoveDone;
		QSETI(G->self, fld::think, 784070, G->cu_SUB_CalcMoveDone);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.velocity = cu_destdelta * (1/cu_traveltime);
	v0 = cu_destdelta * (1.0f / cu_traveltime);
	QSETV3(G->self, fld::velocity, 784075, v0);
	// self.think = cu_SUB_CalcMoveCurveSeg;
	QSETI(G->self, fld::think, 784077, G->cu_SUB_CalcMoveCurveSeg);
	// self.nextthink = cu_chron + cu_traveltime;
	QSETF(G->self, fld::nextthink, 784080, cu_chron + cu_traveltime);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:222
void cu_SUB_CalcMoveCurve (glm::vec3 cu_end, glm::vec3 cu_ctrl, float cu_segs, float cu_speedStart, float cu_speedEnd, int cu_fnDone)
{
	QCPP_ENTERF(21842, 18);
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 784084, E(G->self)->origin);
	// self.pos2 = cu_ctrl;
	QSETV3(G->self, fld::pos2, 784086, cu_ctrl);
	// self.cu_finaldest = cu_end;
	QSETV3(G->self, fld::cu_finaldest, 784088, cu_end);
	// self.speed = cu_speedStart;
	QSETF(G->self, fld::speed, 784090, cu_speedStart);
	// self.speed2 = cu_speedEnd;
	QSETF(G->self, fld::speed2, 784092, cu_speedEnd);
	// self.cu_cnt = 0;
	QSETF(G->self, fld::cu_cnt, 784094, 0.0f);
	// self.count = cu_segs;
	QSETF(G->self, fld::count, 784096, cu_segs);
	// self.cu_think1 = cu_fnDone;
	QSETI(G->self, fld::cu_think1, 784098, cu_fnDone);
	// cu_SUB_CalcMoveCurveSeg();
	qc::cu_SUB_CalcMoveCurveSeg();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:247
void cu_SUB_CalcAngleMoveDone ()
{
	QCPP_ENTERF(21843, 9);
	// self.angles = self.cu_dest2;
	QSETV3(G->self, fld::angles, 784103, E(G->self)->cu_dest2);
	// self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 784105, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 784107, -1.0f);
	// if (self.cu_think1)
	if (E(G->self)->cu_think1)
	{
		// self.cu_think1();
		QCALLD(E(G->self)->cu_think1);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:267
void cu_SUB_CalcAngleMove (glm::vec3 cu_destangle, float cu_tspeed, int cu_func)
{
	QCPP_ENTERF(21844, 1);
	float cu_len, cu_traveltime;
	glm::vec3 cu_destdelta, v0;
	// if (!cu_tspeed)
	if (!QI(cu_tspeed))
	{
		// objerror( "No speed is defined!");
		QBUILTIN(qb::objerror, QSTR(54046, "No speed is defined!"));
	}
	// cu_destdelta = cu_destangle - self.angles;
	cu_destdelta = cu_destangle - E(G->self)->angles;
	// cu_len = vlen (cu_destdelta);
	cu_len = qbi::vlen(cu_destdelta);
	// cu_traveltime = cu_len / cu_tspeed;
	cu_traveltime = cu_len / cu_tspeed;
	// self.nextthink = self.ltime + cu_traveltime;
	QSETF(G->self, fld::nextthink, 784125, E(G->self)->ltime + cu_traveltime);
	// self.avelocity = cu_destdelta * (1 / cu_traveltime);
	v0 = cu_destdelta * (1.0f / cu_traveltime);
	QSETV3(G->self, fld::avelocity, 784129, v0);
	// self.cu_think1 = cu_func;
	QSETI(G->self, fld::cu_think1, 784131, cu_func);
	// self.cu_dest2 = cu_destangle;
	QSETV3(G->self, fld::cu_dest2, 784133, cu_destangle);
	// self.think = cu_SUB_CalcAngleMoveDone;
	QSETI(G->self, fld::think, 784135, G->cu_SUB_CalcAngleMoveDone);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_subs_move.qc:300
void cu_SUB_CalcAngleMoveEnt (int cu_ent, glm::vec3 cu_destangle, float cu_tspeed, int cu_func)
{
	QCPP_ENTERF(21845, 6);
	int cu_stemp;
	// cu_stemp = self;
	cu_stemp = G->self;
	// self = cu_ent;
	G->self = cu_ent;
	// cu_SUB_CalcAngleMove (cu_destangle, cu_tspeed, cu_func);
	qc::cu_SUB_CalcAngleMove(cu_destangle, cu_tspeed, cu_func);
	// self = cu_stemp;
	G->self = cu_stemp;
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SetMovedir ()
{
	float *const qg = qcvm->globals;
	qc::cu_SetMovedir ();
	QCPP_DONEG();
}
void cu_SUB_CalcMoveDone ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveDone ();
	QCPP_DONEG();
}
void cu_SUB_CalcMove ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcMove (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void cu_SUB_CalcMoveEnt ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void cu_shadowmonitor_think ()
{
	float *const qg = qcvm->globals;
	qc::cu_shadowmonitor_think ();
	QCPP_DONEG();
}
void cu_SUB_CalcMoveLight ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveLight (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void cu_SUB_CalcMoveCurveSeg ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveCurveSeg ();
	QCPP_DONEG();
}
void cu_SUB_CalcMoveCurve ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcMoveCurve (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void cu_SUB_CalcAngleMoveDone ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcAngleMoveDone ();
	QCPP_DONEG();
}
void cu_SUB_CalcAngleMove ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcAngleMove (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void cu_SUB_CalcAngleMoveEnt ()
{
	float *const qg = qcvm->globals;
	qc::cu_SUB_CalcAngleMoveEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
} // namespace qct
