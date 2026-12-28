// honey_subs2.cpp -- the game code of QuakeC's honey_subs2.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_subs2.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int mod = 8435;
constexpr int modvec = 8436;
constexpr int tween_f = 8437;
constexpr int tween_v = 8438;
constexpr int tween_f_sq = 8439;
constexpr int tween_v_sq = 8440;
constexpr int stuffcmd_digit = 8441;
constexpr int stuffcmd_int = 8442;
constexpr int stuffcmd_float = 8443;
constexpr int dprint_digit = 8444;
constexpr int dprint_int = 8445;
constexpr int dprint_float = 8446;
constexpr int dprint_str_f_str = 8447;
constexpr int dprint_str_v_str = 8448;
constexpr int SUB_CalcMoveRotate = 8452;
constexpr int SUB_CalcMoveRotateTime = 8453;
constexpr int SUB_CalcMoveRotateDone = 8455;
constexpr int SUB_CalcMoveSpline = 8456;
constexpr int SUB_CalcMoveSpline_norotate = 8457;
constexpr int SUB_CalcMoveSplineTick = 8458;
constexpr int SUB_CalcMoveSplineTick_norotate = 8459;
constexpr int SUB_CalcMoveSplineDone = 8460;
constexpr int SUB_CalcMoveSplineDone_norotate = 8461;
constexpr int B1 = 8462;
constexpr int B2 = 8463;
constexpr int B3 = 8464;
constexpr int B4 = 8465;
constexpr int InterpolatePoint = 8466;
constexpr int InterpolateAngle = 8467;
constexpr int SUB_DoLater_think = 8468;
constexpr int SUB_DoLater = 8469;
constexpr int SUB_DoLaterSelf_think = 8470;
constexpr int SUB_DoLaterSelf = 8471;
constexpr int sin_tbl = 8472;
constexpr int sin_interpolate = 8473;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm dot {58847}; // "."
constexpr game::StrImm illegal_op_mod_x_0 {62969}; // "Illegal op: mod(x, 0)!"
constexpr game::StrImm lb {62971}; // "["
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm n5 {60847}; // "5"
constexpr game::StrImm n6 {56385}; // "6"
constexpr game::StrImm n7 {58852}; // "7"
constexpr game::StrImm n8 {56223}; // "8"
constexpr game::StrImm n9 {62970}; // "9"
constexpr game::StrImm no_speed_is_defined {54046}; // "No speed is defined!"
constexpr game::StrImm no_time_is_defined {62968}; // "No time is defined!"
constexpr game::StrImm rb {62972}; // "]"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// honey_subs2.qc:6
float mod (float v, float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mod);
	if (m == 0.0f)
	{
		bi::objerror (qstr::illegal_op_mod_x_0);
	}
	if (qbi::fabs (v) < m)
	{
		return v;
	}
	if (v == m)
	{
		return 0.0f;
	}
	float r = qbi::floor (v / m) * m;
	return v - r;
}

// honey_subs2.qc:19
glm::vec3 modvec (glm::vec3 v, float m)
{
	const FnFrame frame (fnum::modvec);
	v.x = qc::mod (v.x, m);
	v.y = qc::mod (v.y, m);
	v.z = qc::mod (v.z, m);
	return v;
}

// honey_subs2.qc:28
float tween_f (float from, float to, float fraction)
{
	const FnFrame frame (fnum::tween_f);
	return (from * (1.0f - fraction)) + (to * fraction);
}

// honey_subs2.qc:33
glm::vec3 tween_v (glm::vec3 from, glm::vec3 to, float fraction)
{
	const FnFrame frame (fnum::tween_v);
	glm::vec3 res;
	res.x = qc::tween_f (from.x, to.x, fraction);
	res.y = qc::tween_f (from.y, to.y, fraction);
	res.z = qc::tween_f (from.z, to.z, fraction);
	return res;
}

// honey_subs2.qc:44
float tween_f_sq (float from, float to, float fraction)
{
	const FnFrame frame (fnum::tween_f_sq);
	fraction = 1.0f - fraction;
	fraction = fraction * fraction;
	fraction = 1.0f - fraction;
	return (to * (1.0f - fraction)) + (from * fraction);
}

// honey_subs2.qc:54
glm::vec3 tween_v_sq (glm::vec3 from, glm::vec3 to, float fraction)
{
	const FnFrame frame (fnum::tween_v_sq);
	glm::vec3 res;
	res.x = qc::tween_f_sq (from.x, to.x, fraction);
	res.y = qc::tween_f_sq (from.y, to.y, fraction);
	res.z = qc::tween_f_sq (from.z, to.z, fraction);
	return res;
}

// honey_subs2.qc:73
void stuffcmd_digit (Ent client, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd_digit);
	float d = qbi::floor (f);
	d = qc::mod (d, 10.0f);
	if (d == 0.0f)
	{
		qc::stuffcmd (client, qstr::n0);
		return;
	}
	if (d == 1.0f)
	{
		qc::stuffcmd (client, qstr::n1);
		return;
	}
	if (d == 2.0f)
	{
		qc::stuffcmd (client, qstr::n2);
		return;
	}
	if (d == 3.0f)
	{
		qc::stuffcmd (client, qstr::n3);
		return;
	}
	if (d == 4.0f)
	{
		qc::stuffcmd (client, qstr::n4);
		return;
	}
	if (d == 5.0f)
	{
		qc::stuffcmd (client, qstr::n5);
		return;
	}
	if (d == 6.0f)
	{
		qc::stuffcmd (client, qstr::n6);
		return;
	}
	if (d == 7.0f)
	{
		qc::stuffcmd (client, qstr::n7);
		return;
	}
	if (d == 8.0f)
	{
		qc::stuffcmd (client, qstr::n8);
		return;
	}
	if (d == 9.0f)
	{
		qc::stuffcmd (client, qstr::n9);
	}
}

// honey_subs2.qc:102
void stuffcmd_int (Ent client, float f, float numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd_int);
	if (f == 0.0f)
	{
		qc::stuffcmd (client, qstr::n0);
		return;
	}
	if (f < 0.0f)
	{
		qc::stuffcmd (client, qstr::dash);
		f = qbi::fabs (f);
	}
	if (numdigits <= 0.0f)
	{
		float t0 = f;
		numdigits = 1.0f;
		while (frame.turn () && (t0 >= 1.0f))
		{
			t0 = t0 / 10.0f;
			numdigits = numdigits * 10.0f;
		}
	}
	while (frame.turn () && (numdigits > 1.0f))
	{
		numdigits = numdigits / 10.0f;
		qc::stuffcmd_digit (client, f / numdigits);
	}
}

// honey_subs2.qc:142
void stuffcmd_float (Ent client, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd_float);
	float isNegative = 0.0f;
	if (f == 0.0f)
	{
		qc::stuffcmd (client, qstr::n0);
		return;
	}
	if (f < 0.0f)
	{
		isNegative = 1.0f;
		f = qbi::fabs (f);
	}
	float intpart = qbi::floor (f);
	if (isNegative != 0.0f)
	{
		qc::stuffcmd (client, qstr::dash);
	}
	qc::stuffcmd_int (client, intpart, 0.0f);
	qc::stuffcmd (client, qstr::dot);
	float decpart = qc::mod (f, 1.0f);
	decpart = decpart * 10000.0f;
	qc::stuffcmd_int (client, decpart, 10000.0f);
}

// honey_subs2.qc:185
void dprint_digit (float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_digit);
	float d = qbi::floor (f);
	d = qc::mod (d, 10.0f);
	if (d == 0.0f)
	{
		bi::dprint (qstr::n0);
		return;
	}
	if (d == 1.0f)
	{
		bi::dprint (qstr::n1);
		return;
	}
	if (d == 2.0f)
	{
		bi::dprint (qstr::n2);
		return;
	}
	if (d == 3.0f)
	{
		bi::dprint (qstr::n3);
		return;
	}
	if (d == 4.0f)
	{
		bi::dprint (qstr::n4);
		return;
	}
	if (d == 5.0f)
	{
		bi::dprint (qstr::n5);
		return;
	}
	if (d == 6.0f)
	{
		bi::dprint (qstr::n6);
		return;
	}
	if (d == 7.0f)
	{
		bi::dprint (qstr::n7);
		return;
	}
	if (d == 8.0f)
	{
		bi::dprint (qstr::n8);
		return;
	}
	if (d == 9.0f)
	{
		bi::dprint (qstr::n9);
	}
}

// honey_subs2.qc:214
void dprint_int (float f, float numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_int);
	if (f == 0.0f)
	{
		bi::dprint (qstr::n0);
		return;
	}
	if (f < 0.0f)
	{
		bi::dprint (qstr::dash);
		f = qbi::fabs (f);
	}
	if (numdigits <= 0.0f)
	{
		float t0 = f;
		numdigits = 1.0f;
		while (frame.turn () && (t0 >= 1.0f))
		{
			t0 = t0 / 10.0f;
			numdigits = numdigits * 10.0f;
		}
	}
	while (frame.turn () && (numdigits > 1.0f))
	{
		numdigits = numdigits / 10.0f;
		qc::dprint_digit (f / numdigits);
	}
}

// honey_subs2.qc:254
void dprint_float (float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_float);
	float isNegative = 0.0f;
	if (f == 0.0f)
	{
		bi::dprint (qstr::n0);
		return;
	}
	if (f < 0.0f)
	{
		isNegative = 1.0f;
		f = qbi::fabs (f);
	}
	float intpart = qbi::floor (f);
	if (isNegative != 0.0f)
	{
		bi::dprint (qstr::dash);
	}
	qc::dprint_int (intpart, 0.0f);
	bi::dprint (qstr::dot);
	float decpart = qc::mod (f, 1.0f);
	decpart = decpart * 10000.0f;
	qc::dprint_int (decpart, 10000.0f);
}

// honey_subs2.qc:290
void dprint_str_f_str (Str s1, float f, Str s2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_str_f_str);
	bi::dprint (s1);
	qc::dprint_float (f);
	bi::dprint (s2);
}

// honey_subs2.qc:297
void dprint_str_v_str (Str s1, glm::vec3 v, Str s2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_str_v_str);
	game::dprint (s1, qstr::lb);
	qc::dprint_float (v.x);
	bi::dprint (qstr::comma_space);
	qc::dprint_float (v.y);
	bi::dprint (qstr::comma_space);
	qc::dprint_float (v.z);
	game::dprint (qstr::rb, s2);
}

// honey_subs2.qc:376
void SUB_CalcMoveRotate (Ent self, glm::vec3 tdest, float tspeed, glm::vec3 tangle, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveRotate);
	if (!QI (tspeed))
	{
		bi::objerror (qstr::no_speed_is_defined);
	}
	self.set (&qfields::think1, func);
	self.set (&qfields::finaldest, tdest);
	self.set (&qfields::finalangle, tangle);
	self.set (&qfields::think, game::Fn (fnum::SUB_CalcMoveRotateDone));
	if (qveq (tdest, self->origin))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, tangle);
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	glm::vec3 adestdelta = tangle - self->angles;
	if (adestdelta.x > 180.0f)
	{
		adestdelta.x = adestdelta.x - 360.0f;
	}
	else if (adestdelta.x < -180.0f)
	{
		adestdelta.x = adestdelta.x + 360.0f;
	}
	if (adestdelta.y > 180.0f)
	{
		adestdelta.y = adestdelta.y - 360.0f;
	}
	else if (adestdelta.y < -180.0f)
	{
		adestdelta.y = adestdelta.y + 360.0f;
	}
	if (adestdelta.z > 180.0f)
	{
		adestdelta.z = adestdelta.z - 360.0f;
	}
	else if (adestdelta.z < -180.0f)
	{
		adestdelta.z = adestdelta.z + 360.0f;
	}
	glm::vec3 vdestdelta = tdest - self->origin;
	float len = qbi::vlen (vdestdelta);
	float traveltime = len / tspeed;
	if (traveltime < 0.100000001f)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	self.set (&qfields::nextthink, G->time + traveltime);
	// qcc won't take vec/float
	glm::vec3 v0 = vdestdelta * (1.0f / traveltime);
	self.set (&qfields::velocity, v0);
	v0 = adestdelta * (1.0f / traveltime);
	self.set (&qfields::avelocity, v0);
}

// honey_subs2.qc:441
void SUB_CalcMoveRotateTime (Ent self, glm::vec3 tdest, float ttime, glm::vec3 tangle, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveRotateTime);
	[[maybe_unused]] float travelspeed;
	if (!QI (ttime))
	{
		bi::objerror (qstr::no_time_is_defined);
	}
	self.set (&qfields::think1, func);
	self.set (&qfields::finaldest, tdest);
	self.set (&qfields::finalangle, tangle);
	self.set (&qfields::think, game::Fn (fnum::SUB_CalcMoveRotateDone));
	if (qveq (tdest, self->origin))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::angles, tangle);
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	glm::vec3 adestdelta = self->finalangle - self->angles;
	if (adestdelta.x > 180.0f)
	{
		adestdelta.x = adestdelta.x - 360.0f;
	}
	else if (adestdelta.x < -180.0f)
	{
		adestdelta.x = adestdelta.x + 360.0f;
	}
	if (adestdelta.y > 180.0f)
	{
		adestdelta.y = adestdelta.y - 360.0f;
	}
	else if (adestdelta.y < -180.0f)
	{
		adestdelta.y = adestdelta.y + 360.0f;
	}
	if (adestdelta.z > 180.0f)
	{
		adestdelta.z = adestdelta.z - 360.0f;
	}
	else if (adestdelta.z < -180.0f)
	{
		adestdelta.z = adestdelta.z + 360.0f;
	}
	glm::vec3 vdestdelta = tdest - self->origin;
	float len = qbi::vlen (vdestdelta);
	travelspeed = len / ttime;
	self.set (&qfields::nextthink, G->time + ttime);
	// qcc won't take vec/float
	glm::vec3 v0 = vdestdelta * (1.0f / ttime);
	self.set (&qfields::velocity, v0);
	v0 = adestdelta * (1.0f / ttime);
	self.set (&qfields::avelocity, v0);
}

// honey_subs2.qc:542
void SUB_CalcMoveRotateDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveRotateDone);
	bi::setorigin (G->self, E (G->self)->finaldest);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::angles, E (G->self)->finalangle);
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->think1)
	{
		QCALLD (E (G->self)->think1);
	}
}

// honey_subs2.qc:576
void SUB_CalcMoveSpline (Ent self, glm::vec3 tdest, glm::vec3 tangle, float ttime, float cpOffset, glm::vec3 aOffset, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSpline);
	if (!QI (cpOffset))
	{
		cpOffset = 128.0f;
	}
	if (!QI (ttime))
	{
		bi::objerror (qstr::no_time_is_defined);
	}
	// What to do when done
	self.set (&qfields::think2, func);
	// Number of interpolation points
	self.set (&qfields::numTicks, ttime * 10.0f);
	self.set (&qfields::currentTick, 0.0f);
	// First point
	self.set (&qfields::s_p0, self->origin);
	glm::vec3 a = self->angles;
	a.x = a.x * -1.0f;
	bi::makevectors (a);
	// Second point
	self.set (&qfields::s_p1, self->s_p0 + (G->v_forward * cpOffset));
	// Final point
	self.set (&qfields::s_p3, tdest);
	a = tangle;
	a.x = a.x * -1.0f;
	bi::makevectors (a);
	// Third point
	self.set (&qfields::s_p2, self->s_p3 - (G->v_forward * cpOffset));
	self.set (&qfields::angle_ofs, aOffset);
	self.set (&qfields::s_finalangle, tangle);
	self.set (&qfields::think, game::Fn (fnum::SUB_CalcMoveSplineTick));
	qc::SUB_CalcMoveSplineTick (self);
}

// honey_subs2.qc:620
void SUB_CalcMoveSpline_norotate (Ent self, glm::vec3 tdest, glm::vec3 tangle, float ttime, float cpOffset, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSpline_norotate);
	if (!QI (cpOffset))
	{
		cpOffset = 128.0f;
	}
	if (!QI (ttime))
	{
		bi::objerror (qstr::no_time_is_defined);
	}
	// What to do when done
	self.set (&qfields::think2, func);
	// Number of interpolation points
	self.set (&qfields::numTicks, ttime * 10.0f);
	self.set (&qfields::currentTick, 0.0f);
	// First point
	self.set (&qfields::s_p0, self->origin);
	glm::vec3 a = self->oldorigin;
	a.x = a.x * -1.0f;
	bi::makevectors (a);
	// Second point
	self.set (&qfields::s_p1, self->s_p0 + (G->v_forward * cpOffset));
	// Final point
	self.set (&qfields::s_p3, tdest);
	a = tangle;
	a.x = a.x * -1.0f;
	bi::makevectors (a);
	// Third point
	self.set (&qfields::s_p2, self->s_p3 - (G->v_forward * cpOffset));
	self.set (&qfields::s_finalangle, tangle);
	self.set (&qfields::think, game::Fn (fnum::SUB_CalcMoveSplineTick_norotate));
	qc::SUB_CalcMoveSplineTick_norotate (self);
}

// honey_subs2.qc:669
void SUB_CalcMoveSplineTick (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineTick);
	glm::vec3 nextOrigin, nextAngle;
	self.set (&qfields::currentTick, self->currentTick + 1.0f);
	if (self->currentTick < self->numTicks)
	{
		nextOrigin = qc::InterpolatePoint (self);
		nextAngle = qc::InterpolateAngle (self);
		qc::SUB_CalcMoveRotateTime (self, nextOrigin, 0.100000001f, nextAngle, game::Fn (fnum::SUB_CalcMoveSplineTick));
		return;
	}
	nextOrigin = self->s_p3;
	nextAngle = self->s_finalangle;
	qc::SUB_CalcMoveRotateTime (self, nextOrigin, 0.100000001f, nextAngle, game::Fn (fnum::SUB_CalcMoveSplineDone));
}

// honey_subs2.qc:690
void SUB_CalcMoveSplineTick_norotate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineTick_norotate);
	glm::vec3 nextOrigin;
	self.set (&qfields::currentTick, self->currentTick + 1.0f);
	if (self->currentTick < self->numTicks)
	{
		nextOrigin = qc::InterpolatePoint (self);
		qc::SUB_CalcMove_time (self, nextOrigin, 0.100000001f, game::Fn (fnum::SUB_CalcMoveSplineTick_norotate));
		return;
	}
	nextOrigin = self->s_p3;
	qc::SUB_CalcMove_time (self, nextOrigin, 0.100000001f, game::Fn (fnum::SUB_CalcMoveSplineDone_norotate));
}

// honey_subs2.qc:709
void SUB_CalcMoveSplineDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineDone);
	bi::setorigin (G->self, E (G->self)->s_p3);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::angles, E (G->self)->s_finalangle);
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->think2)
	{
		int doIt = E (G->self)->think2.num ();
		game::self ().set (&qfields::think2, game::Fn (fnum::SUB_Null));
		QCALLD (doIt);
	}
}

// honey_subs2.qc:725
void SUB_CalcMoveSplineDone_norotate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineDone_norotate);
	bi::setorigin (G->self, E (G->self)->s_p3);
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::oldorigin, E (G->self)->s_finalangle);
	game::self ().set (&qfields::nextthink, -1.0f);
	if (E (G->self)->think2)
	{
		int doIt = E (G->self)->think2.num ();
		game::self ().set (&qfields::think2, game::Fn (fnum::SUB_Null));
		QCALLD (doIt);
	}
}

// honey_subs2.qc:743
float B1_ (float t)
{
	const FnFrame frame (fnum::B1);
	return (t * t) * t;
}

// honey_subs2.qc:744
float B2_ (float t)
{
	const FnFrame frame (fnum::B2);
	return ((3.0f * t) * t) * (1.0f - t);
}

// honey_subs2.qc:745
float B3_ (float t)
{
	const FnFrame frame (fnum::B3);
	return ((3.0f * t) * (1.0f - t)) * (1.0f - t);
}

// honey_subs2.qc:746
float B4_ (float t)
{
	const FnFrame frame (fnum::B4);
	return ((1.0f - t) * (1.0f - t)) * (1.0f - t);
}

// honey_subs2.qc:749
glm::vec3 InterpolatePoint (Ent self)
{
	const FnFrame frame (fnum::InterpolatePoint);
	float t = 1.0f - (self->currentTick / self->numTicks);
	glm::vec3 v0 = self->s_p0;
	glm::vec3 ret = v0 * qc::B1_ (t);
	v0 = self->s_p1;
	v0 = v0 * qc::B2_ (t);
	ret = ret + v0;
	v0 = self->s_p2;
	v0 = v0 * qc::B3_ (t);
	ret = ret + v0;
	v0 = self->s_p3;
	v0 = v0 * qc::B4_ (t);
	ret = ret + v0;
	return ret;
}

// honey_subs2.qc:766
glm::vec3 InterpolateAngle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::InterpolateAngle);
	float t = self->currentTick / self->numTicks;
	glm::vec3 A_ = self->s_p0 + (t * (self->s_p1 - self->s_p0));
	glm::vec3 B_ = self->s_p1 + (t * (self->s_p2 - self->s_p1));
	glm::vec3 C_ = self->s_p2 + (t * (self->s_p3 - self->s_p2));
	glm::vec3 AB_ = B_ - A_;
	glm::vec3 BC_ = C_ - B_;
	glm::vec3 DE_ = (B_ + (BC_ * t)) - (A_ + (AB_ * t));
	DE_ = qbi::normalize (DE_);
	DE_ = bi::vectoangles (DE_);
	DE_ = DE_ + self->angle_ofs;
	return DE_;
}

// honey_subs2.qc:802
void SUB_DoLater_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLater_think);
	int oself = G->self.ofs ();
	G->self = E (G->self)->enemy;
	int oactivator = G->activator.ofs ();
	G->activator = E (oself)->movetarget;
	// this looks confusing because it looks like we're calling a method on the tmp entity,
	QCALLD (E (oself)->think1);
	G->self = Ent (oself);
	G->activator = Ent (oactivator);
	qc::SUB_Remove (game::self ());
}

// honey_subs2.qc:824
void SUB_DoLater (game::Fn func, float later)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLater);
	if (later <= 0.0f)
	{
		QCALLD (func);
		return;
	}
	int t0 = bi::spawn ().ofs ();
	Ent (t0).set (&qfields::think1, func);
	Ent (t0).set (&qfields::enemy, G->self);
	Ent (t0).set (&qfields::movetarget, G->activator);
	Ent (t0).set (&qfields::think, game::Fn (fnum::SUB_DoLater_think));
	Ent (t0).set (&qfields::nextthink, G->time + later);
}

// honey_subs2.qc:840
void SUB_DoLaterSelf_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLaterSelf_think);
	int oactivator = G->activator.ofs ();
	G->activator = E (G->self)->movetarget;
	QCALLD (E (G->self)->think1);
	G->activator = Ent (oactivator);
}

// honey_subs2.qc:852
void SUB_DoLaterSelf (game::Fn func, float later)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLaterSelf);
	if (later <= 0.0f)
	{
		QCALLD (func);
		return;
	}
	game::self ().set (&qfields::think1, func);
	game::self ().set (&qfields::movetarget, G->activator);
	game::self ().set (&qfields::think, game::Fn (fnum::SUB_DoLaterSelf_think));
	game::self ().set (&qfields::nextthink, G->time + later);
}

// honey_subs2.qc:869
float sin_tbl (float v)
{
	const FnFrame frame (fnum::sin_tbl);
	float r;
	v = qc::mod (v, 20.0f);
	if (v <= 1.0f)
	{
		r = 0.0f;
		return r;
	}
	if (v <= 2.0f)
	{
		r = 0.309017003f;
		return r;
	}
	if (v <= 3.0f)
	{
		r = 0.587785244f;
		return r;
	}
	if (v <= 4.0f)
	{
		r = 0.809017003f;
		return r;
	}
	if (v <= 5.0f)
	{
		r = 0.95105654f;
		return r;
	}
	if (v <= 6.0f)
	{
		r = 1.0f;
		return r;
	}
	if (v <= 7.0f)
	{
		r = 0.95105654f;
		return r;
	}
	if (v <= 8.0f)
	{
		r = 0.809017003f;
		return r;
	}
	if (v <= 9.0f)
	{
		r = 0.587785244f;
		return r;
	}
	if (v <= 10.0f)
	{
		r = 0.309017003f;
		return r;
	}
	if (v <= 11.0f)
	{
		r = 0.0f;
		return r;
	}
	if (v <= 12.0f)
	{
		r = -0.309017003f;
		return r;
	}
	if (v <= 13.0f)
	{
		r = -0.587785244f;
		return r;
	}
	if (v <= 14.0f)
	{
		r = -0.809017003f;
		return r;
	}
	if (v <= 15.0f)
	{
		r = -0.95105654f;
		return r;
	}
	if (v <= 16.0f)
	{
		r = -1.0f;
		return r;
	}
	if (v <= 17.0f)
	{
		r = -0.95105654f;
		return r;
	}
	if (v <= 18.0f)
	{
		r = -0.809017003f;
		return r;
	}
	if (v <= 19.0f)
	{
		r = -0.587785244f;
		return r;
	}
	if (v <= 20.0f)
	{
		r = -0.309017003f;
		return r;
	}
	r = 0.0f;
	return r;
}

// honey_subs2.qc:922
float sin_interpolate (float v)
{
	const FnFrame frame (fnum::sin_interpolate);
	float y1 = qc::sin_tbl (v);
	float y2 = qc::sin_tbl (v + 1.0f);
	float frac = qc::mod (v, 1.0f);
	return qc::tween_f (y1, y2, frac);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
