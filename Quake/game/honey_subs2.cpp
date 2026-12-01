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
	float r, t0;
	// if(m == 0) objerror("Illegal op: mod(x, 0)!");
	if (m == 0.0f)
	{
		bi::objerror (qstr::illegal_op_mod_x_0);
	}
	// if(fabs(v) < m) return v;
	t0 = qbi::fabs (v) < m;
	if (QI (t0))
	{
		return v;
	}
	// if(v == m) return 0;
	if (v == m)
	{
		return 0.0f;
	}
	// r = floor(v / m) * m;
	r = qbi::floor (v / m) * m;
	// return v - r;
	return v - r;
}

// honey_subs2.qc:19
glm::vec3 modvec (glm::vec3 v, float m)
{
	const FnFrame frame (fnum::modvec);
	// v_x = mod(v_x, m);
	v.x = qc::mod (v.x, m);
	// v_y = mod(v_y, m);
	v.y = qc::mod (v.y, m);
	// v_z = mod(v_z, m);
	v.z = qc::mod (v.z, m);
	// return v;
	return v;
}

// honey_subs2.qc:28
float tween_f (float from, float to, float fraction)
{
	const FnFrame frame (fnum::tween_f);
	// return (from * (1 - fraction)) + (to * fraction);
	return (from * (1.0f - fraction)) + (to * fraction);
}

// honey_subs2.qc:33
glm::vec3 tween_v (glm::vec3 from, glm::vec3 to, float fraction)
{
	const FnFrame frame (fnum::tween_v);
	glm::vec3 res;
	// res_x = tween_f(from_x, to_x, fraction);
	res.x = qc::tween_f (from.x, to.x, fraction);
	// res_y = tween_f(from_y, to_y, fraction);
	res.y = qc::tween_f (from.y, to.y, fraction);
	// res_z = tween_f(from_z, to_z, fraction);
	res.z = qc::tween_f (from.z, to.z, fraction);
	// return res;
	return res;
}

// honey_subs2.qc:44
float tween_f_sq (float from, float to, float fraction)
{
	const FnFrame frame (fnum::tween_f_sq);
	// fraction = 1 - fraction;
	fraction = 1.0f - fraction;
	// fraction = fraction * fraction;
	fraction = fraction * fraction;
	// fraction = 1 - fraction;
	fraction = 1.0f - fraction;
	// return (to * (1 - fraction)) + (from * fraction);
	return (to * (1.0f - fraction)) + (from * fraction);
}

// honey_subs2.qc:54
glm::vec3 tween_v_sq (glm::vec3 from, glm::vec3 to, float fraction)
{
	const FnFrame frame (fnum::tween_v_sq);
	glm::vec3 res;
	// res_x = tween_f_sq(from_x, to_x, fraction);
	res.x = qc::tween_f_sq (from.x, to.x, fraction);
	// res_y = tween_f_sq(from_y, to_y, fraction);
	res.y = qc::tween_f_sq (from.y, to.y, fraction);
	// res_z = tween_f_sq(from_z, to_z, fraction);
	res.z = qc::tween_f_sq (from.z, to.z, fraction);
	// return res;
	return res;
}

// honey_subs2.qc:73
void stuffcmd_digit (Ent client, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd_digit);
	float d;
	// d = floor(f);
	d = qbi::floor (f);
	// d = mod(d, 10);
	d = qc::mod (d, 10.0f);
	// if(d == 0)
	if (d == 0.0f)
	{
		// stuffcmd(client, "0");
		qc::stuffcmd (client, qstr::n0);
		// }
		return;
	}
	// else if(d == 1)
	if (d == 1.0f)
	{
		// stuffcmd(client, "1");
		qc::stuffcmd (client, qstr::n1);
		// }
		return;
	}
	// else if(d == 2)
	if (d == 2.0f)
	{
		// stuffcmd(client, "2");
		qc::stuffcmd (client, qstr::n2);
		// }
		return;
	}
	// else if(d == 3)
	if (d == 3.0f)
	{
		// stuffcmd(client, "3");
		qc::stuffcmd (client, qstr::n3);
		// }
		return;
	}
	// else if(d == 4)
	if (d == 4.0f)
	{
		// stuffcmd(client, "4");
		qc::stuffcmd (client, qstr::n4);
		// }
		return;
	}
	// else if(d == 5)
	if (d == 5.0f)
	{
		// stuffcmd(client, "5");
		qc::stuffcmd (client, qstr::n5);
		// }
		return;
	}
	// else if(d == 6)
	if (d == 6.0f)
	{
		// stuffcmd(client, "6");
		qc::stuffcmd (client, qstr::n6);
		// }
		return;
	}
	// else if(d == 7)
	if (d == 7.0f)
	{
		// stuffcmd(client, "7");
		qc::stuffcmd (client, qstr::n7);
		// }
		return;
	}
	// else if(d == 8)
	if (d == 8.0f)
	{
		// stuffcmd(client, "8");
		qc::stuffcmd (client, qstr::n8);
		// }
		return;
	}
	// else if(d == 9)
	if (d == 9.0f)
	{
		// stuffcmd(client, "9");
		qc::stuffcmd (client, qstr::n9);
	}
	// }
}

// honey_subs2.qc:102
void stuffcmd_int (Ent client, float f, float numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd_int);
	float t0;
	// if(f == 0){
	if (f == 0.0f)
	{
		// stuffcmd(client, "0");
		qc::stuffcmd (client, qstr::n0);
		// return;
		return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// stuffcmd(client, "-");
		qc::stuffcmd (client, qstr::dash);
		// f = fabs(f);
		f = qbi::fabs (f);
	}
	// if(numdigits <= 0){
	if (numdigits <= 0.0f)
	{
		// tmp = f;
		t0 = f;
		// numdigits = 1;
		numdigits = 1.0f;
		// while(tmp >= 1){
		for (;;)
		{
			frame.loop ();
			if (!(t0 >= 1.0f))
				break;
			// tmp = tmp / 10;
			t0 = t0 / 10.0f;
			// numdigits = numdigits * 10;
			numdigits = numdigits * 10.0f;
		}
		// }
	}
	// while(numdigits > 1){
	for (;;)
	{
		frame.loop ();
		if (!(numdigits > 1.0f))
			break;
		// numdigits = numdigits / 10;
		numdigits = numdigits / 10.0f;
		// tmp = f / numdigits;
		// stuffcmd_digit(client, tmp);
		qc::stuffcmd_digit (client, f / numdigits);
	}
	// }
	// }
}

// honey_subs2.qc:142
void stuffcmd_float (Ent client, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::stuffcmd_float);
	float intpart, decpart, isNegative;
	// isNegative = FALSE;
	isNegative = G->cVR_OffHand;
	// if(f == 0){
	if (f == 0.0f)
	{
		// stuffcmd(client, "0");
		qc::stuffcmd (client, qstr::n0);
		// return;
		return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// isNegative = TRUE;
		isNegative = G->TRUE_;
		// f = fabs(f);
		f = qbi::fabs (f);
	}
	// intpart = floor(f);
	intpart = qbi::floor (f);
	// if(isNegative)
	if (isNegative != 0.0f)
	{
		// stuffcmd(client, "-");
		qc::stuffcmd (client, qstr::dash);
	}
	// stuffcmd_int(client, intpart, 0);
	qc::stuffcmd_int (client, intpart, 0.0f);
	// stuffcmd(client, ".");
	qc::stuffcmd (client, qstr::dot);
	// decpart = mod(f, 1);
	decpart = qc::mod (f, 1.0f);
	// decpart = decpart * 10000;
	decpart = decpart * 10000.0f;
	// stuffcmd_int(client, decpart, 10000);
	qc::stuffcmd_int (client, decpart, 10000.0f);
	// }
}

// honey_subs2.qc:185
void dprint_digit (float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_digit);
	float d;
	// d = floor(f);
	d = qbi::floor (f);
	// d = mod(d, 10);
	d = qc::mod (d, 10.0f);
	// if(d == 0)
	if (d == 0.0f)
	{
		// dprint("0");
		bi::dprint (qstr::n0);
		// }
		return;
	}
	// else if(d == 1)
	if (d == 1.0f)
	{
		// dprint("1");
		bi::dprint (qstr::n1);
		// }
		return;
	}
	// else if(d == 2)
	if (d == 2.0f)
	{
		// dprint("2");
		bi::dprint (qstr::n2);
		// }
		return;
	}
	// else if(d == 3)
	if (d == 3.0f)
	{
		// dprint("3");
		bi::dprint (qstr::n3);
		// }
		return;
	}
	// else if(d == 4)
	if (d == 4.0f)
	{
		// dprint("4");
		bi::dprint (qstr::n4);
		// }
		return;
	}
	// else if(d == 5)
	if (d == 5.0f)
	{
		// dprint("5");
		bi::dprint (qstr::n5);
		// }
		return;
	}
	// else if(d == 6)
	if (d == 6.0f)
	{
		// dprint("6");
		bi::dprint (qstr::n6);
		// }
		return;
	}
	// else if(d == 7)
	if (d == 7.0f)
	{
		// dprint("7");
		bi::dprint (qstr::n7);
		// }
		return;
	}
	// else if(d == 8)
	if (d == 8.0f)
	{
		// dprint("8");
		bi::dprint (qstr::n8);
		// }
		return;
	}
	// else if(d == 9)
	if (d == 9.0f)
	{
		// dprint("9");
		bi::dprint (qstr::n9);
	}
	// }
}

// honey_subs2.qc:214
void dprint_int (float f, float numdigits)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_int);
	float t0;
	// if(f == 0){
	if (f == 0.0f)
	{
		// dprint("0");
		bi::dprint (qstr::n0);
		// return;
		return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// dprint("-");
		bi::dprint (qstr::dash);
		// f = fabs(f);
		f = qbi::fabs (f);
	}
	// if(numdigits <= 0){
	if (numdigits <= 0.0f)
	{
		// tmp = f;
		t0 = f;
		// numdigits = 1;
		numdigits = 1.0f;
		// while(tmp >= 1){
		for (;;)
		{
			frame.loop ();
			if (!(t0 >= 1.0f))
				break;
			// tmp = tmp / 10;
			t0 = t0 / 10.0f;
			// numdigits = numdigits * 10;
			numdigits = numdigits * 10.0f;
		}
		// }
	}
	// while(numdigits > 1){
	for (;;)
	{
		frame.loop ();
		if (!(numdigits > 1.0f))
			break;
		// numdigits = numdigits / 10;
		numdigits = numdigits / 10.0f;
		// tmp = f / numdigits;
		// dprint_digit(tmp);
		qc::dprint_digit (f / numdigits);
	}
	// }
	// }
}

// honey_subs2.qc:254
void dprint_float (float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_float);
	float intpart, decpart, isNegative;
	// isNegative = FALSE;
	isNegative = G->cVR_OffHand;
	// if(f == 0){
	if (f == 0.0f)
	{
		// dprint("0");
		bi::dprint (qstr::n0);
		// return;
		return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// isNegative = TRUE;
		isNegative = G->TRUE_;
		// f = fabs(f);
		f = qbi::fabs (f);
	}
	// intpart = floor(f);
	intpart = qbi::floor (f);
	// if(isNegative)
	if (isNegative != 0.0f)
	{
		// dprint("-");
		bi::dprint (qstr::dash);
	}
	// dprint_int(intpart, 0);
	qc::dprint_int (intpart, 0.0f);
	// dprint(".");
	bi::dprint (qstr::dot);
	// decpart = mod(f, 1);
	decpart = qc::mod (f, 1.0f);
	// decpart = decpart * 10000;
	decpart = decpart * 10000.0f;
	// dprint_int(decpart, 10000);
	qc::dprint_int (decpart, 10000.0f);
	// }
}

// honey_subs2.qc:290
void dprint_str_f_str (Str s1, float f, Str s2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_str_f_str);
	// dprint(s1);
	bi::dprint (s1);
	// dprint_float(f);
	qc::dprint_float (f);
	// dprint(s2);
	bi::dprint (s2);
	// }
}

// honey_subs2.qc:297
void dprint_str_v_str (Str s1, glm::vec3 v, Str s2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dprint_str_v_str);
	// dprint(s1);
	// dprint("[");
	game::dprint (s1, qstr::lb);
	// dprint_float(v_x);
	qc::dprint_float (v.x);
	// dprint(", ");
	bi::dprint (qstr::comma_space);
	// dprint_float(v_y);
	qc::dprint_float (v.y);
	// dprint(", ");
	bi::dprint (qstr::comma_space);
	// dprint_float(v_z);
	qc::dprint_float (v.z);
	// dprint("]");
	// dprint(s2);
	game::dprint (qstr::rb, s2);
	// }
}

// honey_subs2.qc:376
void SUB_CalcMoveRotate (Ent self, glm::vec3 tdest, float tspeed, glm::vec3 tangle, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveRotate);
	float len, traveltime;
	glm::vec3 vdestdelta, adestdelta, v0;
	// if(!tspeed)
	if (!QI (tspeed))
	{
		// objerror("No speed is defined!");
		bi::objerror (qstr::no_speed_is_defined);
	}
	// self.think1 = func;
	self.set (&qfields::think1, func);
	// self.finaldest = tdest;
	self.set (&qfields::finaldest, tdest);
	// self.finalangle = tangle;
	self.set (&qfields::finalangle, tangle);
	// self.think = SUB_CalcMoveRotateDone;
	self.set (&qfields::think, G->SUB_CalcMoveRotateDone);
	// if(tdest == self.origin)
	if (qveq (tdest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = tangle;
		self.set (&qfields::angles, tangle);
		// self.avelocity = '0 0 0';
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// adestdelta = tangle - self.angles;
	adestdelta = tangle - self->angles;
	// if(adestdelta_x > 180) adestdelta_x = adestdelta_x - 360;
	if (adestdelta.x > 180.0f)
	{
		adestdelta.x = adestdelta.x - 360.0f;
		// else if(adestdelta_x < -180) adestdelta_x = adestdelta_x + 360;
	}
	else if (adestdelta.x < -180.0f)
	{
		adestdelta.x = adestdelta.x + 360.0f;
	}
	// if(adestdelta_y > 180) adestdelta_y = adestdelta_y - 360;
	if (adestdelta.y > 180.0f)
	{
		adestdelta.y = adestdelta.y - 360.0f;
		// else if(adestdelta_y < -180) adestdelta_y = adestdelta_y + 360;
	}
	else if (adestdelta.y < -180.0f)
	{
		adestdelta.y = adestdelta.y + 360.0f;
	}
	// if(adestdelta_z > 180) adestdelta_z = adestdelta_z - 360;
	if (adestdelta.z > 180.0f)
	{
		adestdelta.z = adestdelta.z - 360.0f;
		// else if(adestdelta_z < -180) adestdelta_z = adestdelta_z + 360;
	}
	else if (adestdelta.z < -180.0f)
	{
		adestdelta.z = adestdelta.z + 360.0f;
	}
	// vdestdelta = tdest - self.origin;
	vdestdelta = tdest - self->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen (vdestdelta);
	// traveltime = len / tspeed;
	traveltime = len / tspeed;
	// if(traveltime < 0.1)
	if (traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// self.nextthink = time + traveltime;
	self.set (&qfields::nextthink, G->time + traveltime);
	// self.velocity = vdestdelta * (1/traveltime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / traveltime);
	self.set (&qfields::velocity, v0);
	// self.avelocity = adestdelta * (1 / traveltime);
	v0 = adestdelta * (1.0f / traveltime);
	self.set (&qfields::avelocity, v0);
	// }
}

// honey_subs2.qc:441
void SUB_CalcMoveRotateTime (Ent self, glm::vec3 tdest, float ttime, glm::vec3 tangle, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveRotateTime);
	[[maybe_unused]] float travelspeed;
	float len;
	glm::vec3 vdestdelta, adestdelta, v0;
	// if(!ttime)
	if (!QI (ttime))
	{
		// objerror("No time is defined!");
		bi::objerror (qstr::no_time_is_defined);
	}
	// self.think1 = func;
	self.set (&qfields::think1, func);
	// self.finaldest = tdest;
	self.set (&qfields::finaldest, tdest);
	// self.finalangle = tangle;
	self.set (&qfields::finalangle, tangle);
	// self.think = SUB_CalcMoveRotateDone;
	self.set (&qfields::think, G->SUB_CalcMoveRotateDone);
	// if(tdest == self.origin)
	if (qveq (tdest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.angles = tangle;
		self.set (&qfields::angles, tangle);
		// self.avelocity = '0 0 0';
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// adestdelta = self.finalangle - self.angles;
	adestdelta = self->finalangle - self->angles;
	// if(adestdelta_x > 180) adestdelta_x = adestdelta_x - 360;
	if (adestdelta.x > 180.0f)
	{
		adestdelta.x = adestdelta.x - 360.0f;
		// else if(adestdelta_x < -180) adestdelta_x = adestdelta_x + 360;
	}
	else if (adestdelta.x < -180.0f)
	{
		adestdelta.x = adestdelta.x + 360.0f;
	}
	// if(adestdelta_y > 180) adestdelta_y = adestdelta_y - 360;
	if (adestdelta.y > 180.0f)
	{
		adestdelta.y = adestdelta.y - 360.0f;
		// else if(adestdelta_y < -180) adestdelta_y = adestdelta_y + 360;
	}
	else if (adestdelta.y < -180.0f)
	{
		adestdelta.y = adestdelta.y + 360.0f;
	}
	// if(adestdelta_z > 180) adestdelta_z = adestdelta_z - 360;
	if (adestdelta.z > 180.0f)
	{
		adestdelta.z = adestdelta.z - 360.0f;
		// else if(adestdelta_z < -180) adestdelta_z = adestdelta_z + 360;
	}
	else if (adestdelta.z < -180.0f)
	{
		adestdelta.z = adestdelta.z + 360.0f;
	}
	// vdestdelta = tdest - self.origin;
	vdestdelta = tdest - self->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen (vdestdelta);
	// travelspeed = len / ttime;
	travelspeed = len / ttime;
	// self.nextthink = time + ttime;
	self.set (&qfields::nextthink, G->time + ttime);
	// self.velocity = vdestdelta * (1/ttime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / ttime);
	self.set (&qfields::velocity, v0);
	// self.avelocity = adestdelta * (1 / ttime);
	v0 = adestdelta * (1.0f / ttime);
	self.set (&qfields::avelocity, v0);
	// }
}

// honey_subs2.qc:542
void SUB_CalcMoveRotateDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveRotateDone);
	// setorigin(self, self.finaldest);
	bi::setorigin (G->self, E (G->self)->finaldest);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.angles = self.finalangle;
	game::self ().set (&qfields::angles, E (G->self)->finalangle);
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if(self.think1)
	if (E (G->self)->think1)
	{
		// self.think1();
		QCALLD (E (G->self)->think1);
	}
	// }
}

// honey_subs2.qc:576
void SUB_CalcMoveSpline (Ent self, glm::vec3 tdest, glm::vec3 tangle, float ttime, float cpOffset, glm::vec3 aOffset, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSpline);
	glm::vec3 a;
	// if(!cpOffset) cpOffset = 128;
	if (!QI (cpOffset))
	{
		cpOffset = 128.0f;
	}
	// if(!ttime)
	if (!QI (ttime))
	{
		// objerror("No time is defined!");
		bi::objerror (qstr::no_time_is_defined);
	}
	// self.think2 = func; //What to do when done
	self.set (&qfields::think2, func);
	// self.numTicks = ttime * 10; //Number of interpolation points
	self.set (&qfields::numTicks, ttime * 10.0f);
	// self.currentTick = 0;
	self.set (&qfields::currentTick, 0.0f);
	// self.s_p0 = self.origin; //First point
	self.set (&qfields::s_p0, self->origin);
	// a = self.angles;
	a = self->angles;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	bi::makevectors (a);
	// tmp = v_forward * cpOffset;
	// self.s_p1 = self.s_p0 + tmp; //Second point
	self.set (&qfields::s_p1, self->s_p0 + (G->v_forward * cpOffset));
	// self.s_p3 = tdest; //Final point
	self.set (&qfields::s_p3, tdest);
	// a = tangle;
	a = tangle;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	bi::makevectors (a);
	// tmp = v_forward * cpOffset;
	// self.s_p2 = self.s_p3 - tmp; //Third point
	self.set (&qfields::s_p2, self->s_p3 - (G->v_forward * cpOffset));
	// self.angle_ofs = aOffset;
	self.set (&qfields::angle_ofs, aOffset);
	// self.s_finalangle = tangle;
	self.set (&qfields::s_finalangle, tangle);
	// self.think = SUB_CalcMoveSplineTick;
	self.set (&qfields::think, G->SUB_CalcMoveSplineTick);
	// SUB_CalcMoveSplineTick();
	qc::SUB_CalcMoveSplineTick (self);
	// }
}

// honey_subs2.qc:620
void SUB_CalcMoveSpline_norotate (Ent self, glm::vec3 tdest, glm::vec3 tangle, float ttime, float cpOffset, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSpline_norotate);
	glm::vec3 a;
	// if(!cpOffset) cpOffset = 128;
	if (!QI (cpOffset))
	{
		cpOffset = 128.0f;
	}
	// if(!ttime)
	if (!QI (ttime))
	{
		// objerror("No time is defined!");
		bi::objerror (qstr::no_time_is_defined);
	}
	// self.think2 = func; //What to do when done
	self.set (&qfields::think2, func);
	// self.numTicks = ttime * 10; //Number of interpolation points
	self.set (&qfields::numTicks, ttime * 10.0f);
	// self.currentTick = 0;
	self.set (&qfields::currentTick, 0.0f);
	// self.s_p0 = self.origin; //First point
	self.set (&qfields::s_p0, self->origin);
	// a = self.oldorigin;
	a = self->oldorigin;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	bi::makevectors (a);
	// tmp = v_forward * cpOffset;
	// self.s_p1 = self.s_p0 + tmp; //Second point
	self.set (&qfields::s_p1, self->s_p0 + (G->v_forward * cpOffset));
	// self.s_p3 = tdest; //Final point
	self.set (&qfields::s_p3, tdest);
	// a = tangle;
	a = tangle;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	bi::makevectors (a);
	// tmp = v_forward * cpOffset;
	// self.s_p2 = self.s_p3 - tmp; //Third point
	self.set (&qfields::s_p2, self->s_p3 - (G->v_forward * cpOffset));
	// self.s_finalangle = tangle;
	self.set (&qfields::s_finalangle, tangle);
	// self.think = SUB_CalcMoveSplineTick_norotate;
	self.set (&qfields::think, G->SUB_CalcMoveSplineTick_norotate);
	// SUB_CalcMoveSplineTick_norotate();
	qc::SUB_CalcMoveSplineTick_norotate (self);
	// }
}

// honey_subs2.qc:669
void SUB_CalcMoveSplineTick (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineTick);
	glm::vec3 nextOrigin, nextAngle;
	// self.currentTick = self.currentTick + 1;
	self.set (&qfields::currentTick, self->currentTick + 1.0f);
	// if(self.currentTick < self.numTicks){
	if (self->currentTick < self->numTicks)
	{
		// nextOrigin = InterpolatePoint();
		nextOrigin = qc::InterpolatePoint (self);
		// nextAngle = InterpolateAngle();
		nextAngle = qc::InterpolateAngle (self);
		// SUB_CalcMoveRotateTime(nextOrigin, 0.1, nextAngle, SUB_CalcMoveSplineTick);
		qc::SUB_CalcMoveRotateTime (self, nextOrigin, 0.100000001f, nextAngle, G->SUB_CalcMoveSplineTick);
		// }
		return;
	}
	// nextOrigin = self.s_p3;
	nextOrigin = self->s_p3;
	// nextAngle = self.s_finalangle;
	nextAngle = self->s_finalangle;
	// SUB_CalcMoveRotateTime(nextOrigin, 0.1, nextAngle, SUB_CalcMoveSplineDone);
	qc::SUB_CalcMoveRotateTime (self, nextOrigin, 0.100000001f, nextAngle, G->SUB_CalcMoveSplineDone);
	// }
}

// honey_subs2.qc:690
void SUB_CalcMoveSplineTick_norotate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineTick_norotate);
	glm::vec3 nextOrigin;
	// self.currentTick = self.currentTick + 1;
	self.set (&qfields::currentTick, self->currentTick + 1.0f);
	// if(self.currentTick < self.numTicks){
	if (self->currentTick < self->numTicks)
	{
		// nextOrigin = InterpolatePoint();
		nextOrigin = qc::InterpolatePoint (self);
		// SUB_CalcMove_time(nextOrigin, 0.1, SUB_CalcMoveSplineTick_norotate);
		qc::SUB_CalcMove_time (self, nextOrigin, 0.100000001f, G->SUB_CalcMoveSplineTick_norotate);
		// }
		return;
	}
	// nextOrigin = self.s_p3;
	nextOrigin = self->s_p3;
	// SUB_CalcMove_time(nextOrigin, 0.1, SUB_CalcMoveSplineDone_norotate);
	qc::SUB_CalcMove_time (self, nextOrigin, 0.100000001f, G->SUB_CalcMoveSplineDone_norotate);
	// }
}

// honey_subs2.qc:709
void SUB_CalcMoveSplineDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineDone);
	int doIt;
	// setorigin(self, self.s_p3);
	bi::setorigin (G->self, E (G->self)->s_p3);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.angles = self.s_finalangle;
	game::self ().set (&qfields::angles, E (G->self)->s_finalangle);
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if(self.think2){
	if (E (G->self)->think2)
	{
		// doIt = self.think2;
		doIt = E (G->self)->think2.num ();
		// self.think2 = SUB_Null;
		game::self ().set (&qfields::think2, G->SUB_Null);
		// doIt();
		QCALLD (doIt);
	}
	// }
}

// honey_subs2.qc:725
void SUB_CalcMoveSplineDone_norotate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMoveSplineDone_norotate);
	int doIt;
	// setorigin(self, self.s_p3);
	bi::setorigin (G->self, E (G->self)->s_p3);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.oldorigin = self.s_finalangle;
	game::self ().set (&qfields::oldorigin, E (G->self)->s_finalangle);
	// self.nextthink = -1;
	game::self ().set (&qfields::nextthink, -1.0f);
	// if(self.think2){
	if (E (G->self)->think2)
	{
		// doIt = self.think2;
		doIt = E (G->self)->think2.num ();
		// self.think2 = SUB_Null;
		game::self ().set (&qfields::think2, G->SUB_Null);
		// doIt();
		QCALLD (doIt);
	}
	// }
}

// honey_subs2.qc:743
float B1_ (float t)
{
	const FnFrame frame (fnum::B1);
	// float(float t) B1 = { return t * t * t;}
	return (t * t) * t;
}

// honey_subs2.qc:744
float B2_ (float t)
{
	const FnFrame frame (fnum::B2);
	// float(float t) B2 = { return 3 * t * t * (1 - t);}
	return ((3.0f * t) * t) * (1.0f - t);
}

// honey_subs2.qc:745
float B3_ (float t)
{
	const FnFrame frame (fnum::B3);
	float t0;
	// float(float t) B3 = { return 3 * t * (1 - t) * (1 - t);}
	t0 = (3.0f * t) * (1.0f - t);
	return t0 * (1.0f - t);
}

// honey_subs2.qc:746
float B4_ (float t)
{
	const FnFrame frame (fnum::B4);
	float t0;
	// float(float t) B4 = { return (1 - t) * (1 - t) * (1 - t);}
	t0 = (1.0f - t) * (1.0f - t);
	return t0 * (1.0f - t);
}

// honey_subs2.qc:749
glm::vec3 InterpolatePoint (Ent self)
{
	const FnFrame frame (fnum::InterpolatePoint);
	float t;
	glm::vec3 ret, v0;
	// t = 1 - (self.currentTick / self.numTicks);
	t = 1.0f - (self->currentTick / self->numTicks);
	// ret = self.s_p0 * B1(t);
	v0 = self->s_p0;
	ret = v0 * qc::B1_ (t);
	// ret = ret + self.s_p1 * B2(t);
	v0 = self->s_p1;
	v0 = v0 * qc::B2_ (t);
	ret = ret + v0;
	// ret = ret + self.s_p2 * B3(t);
	v0 = self->s_p2;
	v0 = v0 * qc::B3_ (t);
	ret = ret + v0;
	// ret = ret + self.s_p3 * B4(t);
	v0 = self->s_p3;
	v0 = v0 * qc::B4_ (t);
	ret = ret + v0;
	// return ret;
	return ret;
}

// honey_subs2.qc:766
glm::vec3 InterpolateAngle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::InterpolateAngle);
	float t;
	glm::vec3 A_, B_, C_, AB_, BC_, DE_;
	// t = self.currentTick / self.numTicks;
	t = self->currentTick / self->numTicks;
	// vector A; A = self.s_p0 + (t * (self.s_p1 - self.s_p0));
	A_ = self->s_p0 + (t * (self->s_p1 - self->s_p0));
	// vector B; B = self.s_p1 + (t * (self.s_p2 - self.s_p1));
	B_ = self->s_p1 + (t * (self->s_p2 - self->s_p1));
	// vector C; C = self.s_p2 + (t * (self.s_p3 - self.s_p2));
	C_ = self->s_p2 + (t * (self->s_p3 - self->s_p2));
	// vector AB; AB = B - A;
	AB_ = B_ - A_;
	// vector BC; BC = C - B;
	BC_ = C_ - B_;
	// vector DE; DE = (B + (BC * t)) - (A + (AB * t));
	DE_ = (B_ + (BC_ * t)) - (A_ + (AB_ * t));
	// DE = normalize(DE);
	DE_ = qbi::normalize (DE_);
	// DE = vectoangles(DE);
	DE_ = bi::vectoangles (DE_);
	// DE = DE + self.angle_ofs;
	DE_ = DE_ + self->angle_ofs;
	// return DE;
	return DE_;
}

// honey_subs2.qc:802
void SUB_DoLater_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLater_think);
	int oself, oactivator;
	// oself = self;
	oself = G->self.ofs ();
	// self = self.enemy;
	G->self = E (G->self)->enemy;
	// oactivator = activator;
	oactivator = G->activator.ofs ();
	// activator = oself.movetarget;
	G->activator = E (oself)->movetarget;
	// oself.think1(); //this looks confusing because it looks like we're calling a method on the tmp entity,
	QCALLD (E (oself)->think1);
	// self = oself;
	G->self = Ent (oself);
	// activator = oactivator;
	G->activator = Ent (oactivator);
	// SUB_Remove();
	qc::SUB_Remove (game::self ());
	// }
}

// honey_subs2.qc:824
void SUB_DoLater (game::Fn func, float later)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLater);
	int t0;
	// if(later <= 0){
	if (later <= 0.0f)
	{
		// func();
		QCALLD (func);
		// return;
		return;
	}
	// tmp = spawn();
	t0 = bi::spawn ().ofs ();
	// tmp.think1 = func;
	Ent (t0).set (&qfields::think1, func);
	// tmp.enemy = self;
	Ent (t0).set (&qfields::enemy, G->self);
	// tmp.movetarget = activator;
	Ent (t0).set (&qfields::movetarget, G->activator);
	// tmp.think = SUB_DoLater_think;
	Ent (t0).set (&qfields::think, G->SUB_DoLater_think);
	// tmp.nextthink = time + later;
	Ent (t0).set (&qfields::nextthink, G->time + later);
	// }
}

// honey_subs2.qc:840
void SUB_DoLaterSelf_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLaterSelf_think);
	int oactivator;
	// oactivator = activator;
	oactivator = G->activator.ofs ();
	// activator = self.movetarget;
	G->activator = E (G->self)->movetarget;
	// self.think1();
	QCALLD (E (G->self)->think1);
	// activator = oactivator;
	G->activator = Ent (oactivator);
	// }
}

// honey_subs2.qc:852
void SUB_DoLaterSelf (game::Fn func, float later)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_DoLaterSelf);
	// if(later <= 0){
	if (later <= 0.0f)
	{
		// func();
		QCALLD (func);
		// return;
		return;
	}
	// self.think1 = func;
	game::self ().set (&qfields::think1, func);
	// self.movetarget = activator;
	game::self ().set (&qfields::movetarget, G->activator);
	// self.think = SUB_DoLaterSelf_think;
	game::self ().set (&qfields::think, G->SUB_DoLaterSelf_think);
	// self.nextthink = time + later;
	game::self ().set (&qfields::nextthink, G->time + later);
	// }
}

// honey_subs2.qc:869
float sin_tbl (float v)
{
	const FnFrame frame (fnum::sin_tbl);
	float r;
	// v = mod(v, 20);
	v = qc::mod (v, 20.0f);
	// if(v <=    1) r =  0;
	if (v <= 1.0f)
	{
		r = 0.0f;
		// return r;
		return r;
	}
	// else if(v <=    2) r =  0.30901699437495;
	if (v <= 2.0f)
	{
		r = 0.309017003f;
		// return r;
		return r;
	}
	// else if(v <=    3) r =  0.58778525229247;
	if (v <= 3.0f)
	{
		r = 0.587785244f;
		// return r;
		return r;
	}
	// else if(v <=    4)    r =  0.80901699437495;
	if (v <= 4.0f)
	{
		r = 0.809017003f;
		// return r;
		return r;
	}
	// else if(v <=    5)    r =  0.95105651629515;
	if (v <= 5.0f)
	{
		r = 0.95105654f;
		// return r;
		return r;
	}
	// else if(v <=    6)    r =  1;
	if (v <= 6.0f)
	{
		r = 1.0f;
		// return r;
		return r;
	}
	// else if(v <=    7)    r =  0.95105651629515;
	if (v <= 7.0f)
	{
		r = 0.95105654f;
		// return r;
		return r;
	}
	// else if(v <=    8)    r =  0.80901699437495;
	if (v <= 8.0f)
	{
		r = 0.809017003f;
		// return r;
		return r;
	}
	// else if(v <=    9)    r =  0.58778525229247;
	if (v <= 9.0f)
	{
		r = 0.587785244f;
		// return r;
		return r;
	}
	// else if(v <=   10)    r =  0.30901699437495;
	if (v <= 10.0f)
	{
		r = 0.309017003f;
		// return r;
		return r;
	}
	// else if(v <=   11) r =  0;
	if (v <= 11.0f)
	{
		r = 0.0f;
		// return r;
		return r;
	}
	// else if(v <=   12)    r = -0.30901699437495;
	if (v <= 12.0f)
	{
		r = -0.309017003f;
		// return r;
		return r;
	}
	// else if(v <=   13)    r = -0.58778525229247;
	if (v <= 13.0f)
	{
		r = -0.587785244f;
		// return r;
		return r;
	}
	// else if(v <=   14)    r = -0.80901699437495;
	if (v <= 14.0f)
	{
		r = -0.809017003f;
		// return r;
		return r;
	}
	// else if(v <=   15)    r = -0.95105651629515;
	if (v <= 15.0f)
	{
		r = -0.95105654f;
		// return r;
		return r;
	}
	// else if(v <=   16)    r = -1;
	if (v <= 16.0f)
	{
		r = -1.0f;
		// return r;
		return r;
	}
	// else if(v <=   17)    r = -0.95105651629515;
	if (v <= 17.0f)
	{
		r = -0.95105654f;
		// return r;
		return r;
	}
	// else if(v <=   18)    r = -0.80901699437495;
	if (v <= 18.0f)
	{
		r = -0.809017003f;
		// return r;
		return r;
	}
	// else if(v <=   19)    r = -0.58778525229247;
	if (v <= 19.0f)
	{
		r = -0.587785244f;
		// return r;
		return r;
	}
	// else if(v <=   20)    r = -0.30901699437495;
	if (v <= 20.0f)
	{
		r = -0.309017003f;
		// return r;
		return r;
	}
	// else                r =  0;
	r = 0.0f;
	// return r;
	return r;
}

// honey_subs2.qc:922
float sin_interpolate (float v)
{
	const FnFrame frame (fnum::sin_interpolate);
	float y1, y2, frac;
	// y1 = sin_tbl(v);
	y1 = qc::sin_tbl (v);
	// y2 = sin_tbl(v+1);
	y2 = qc::sin_tbl (v + 1.0f);
	// frac = mod(v, 1);
	frac = qc::mod (v, 1.0f);
	// return tween_f (y1, y2, frac);
	return qc::tween_f (y1, y2, frac);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void mod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::mod (F (OFS_PARM0), F (OFS_PARM1));
}
void modvec ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::modvec (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void tween_f ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::tween_f (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void tween_v ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::tween_v (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void tween_f_sq ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::tween_f_sq (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void tween_v_sq ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::tween_v_sq (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void stuffcmd_digit ()
{
	float* const qg = qcvm->globals;
	qc::stuffcmd_digit (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void stuffcmd_int ()
{
	float* const qg = qcvm->globals;
	qc::stuffcmd_int (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void stuffcmd_float ()
{
	float* const qg = qcvm->globals;
	qc::stuffcmd_float (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dprint_digit ()
{
	float* const qg = qcvm->globals;
	qc::dprint_digit (F (OFS_PARM0));
	QCPP_DONEG ();
}
void dprint_int ()
{
	float* const qg = qcvm->globals;
	qc::dprint_int (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dprint_float ()
{
	float* const qg = qcvm->globals;
	qc::dprint_float (F (OFS_PARM0));
	QCPP_DONEG ();
}
void dprint_str_f_str ()
{
	float* const qg = qcvm->globals;
	qc::dprint_str_f_str (Str (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void dprint_str_v_str ()
{
	float* const qg = qcvm->globals;
	qc::dprint_str_v_str (Str (I (OFS_PARM0)), QV (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void SUB_CalcMoveRotate ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveRotate (game::self (), QV (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), game::Fn (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void SUB_CalcMoveRotateTime ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveRotateTime (game::self (), QV (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), game::Fn (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void SUB_CalcMoveRotateDone ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveRotateDone ();
	QCPP_DONEG ();
}
void SUB_CalcMoveSpline ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveSpline (game::self (),
	                        QV (OFS_PARM0),
	                        QV (OFS_PARM1),
	                        F (OFS_PARM2),
	                        F (OFS_PARM3),
	                        QV (OFS_PARM4),
	                        game::Fn (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void SUB_CalcMoveSpline_norotate ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveSpline_norotate (game::self (),
	                                 QV (OFS_PARM0),
	                                 QV (OFS_PARM1),
	                                 F (OFS_PARM2),
	                                 F (OFS_PARM3),
	                                 game::Fn (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void SUB_CalcMoveSplineTick ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineTick (game::self ());
	QCPP_DONEG ();
}
void SUB_CalcMoveSplineTick_norotate ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineTick_norotate (game::self ());
	QCPP_DONEG ();
}
void SUB_CalcMoveSplineDone ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineDone ();
	QCPP_DONEG ();
}
void SUB_CalcMoveSplineDone_norotate ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineDone_norotate ();
	QCPP_DONEG ();
}
void B1_ ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::B1_ (F (OFS_PARM0));
}
void B2_ ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::B2_ (F (OFS_PARM0));
}
void B3_ ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::B3_ (F (OFS_PARM0));
}
void B4_ ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::B4_ (F (OFS_PARM0));
}
void InterpolatePoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::InterpolatePoint (game::self ());
	QSETV (OFS_RETURN, r);
}
void InterpolateAngle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::InterpolateAngle (game::self ());
	QSETV (OFS_RETURN, r);
}
void SUB_DoLater_think ()
{
	float* const qg = qcvm->globals;
	qc::SUB_DoLater_think ();
	QCPP_DONEG ();
}
void SUB_DoLater ()
{
	float* const qg = qcvm->globals;
	qc::SUB_DoLater (game::Fn (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void SUB_DoLaterSelf_think ()
{
	float* const qg = qcvm->globals;
	qc::SUB_DoLaterSelf_think ();
	QCPP_DONEG ();
}
void SUB_DoLaterSelf ()
{
	float* const qg = qcvm->globals;
	qc::SUB_DoLaterSelf (game::Fn (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void sin_tbl ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::sin_tbl (F (OFS_PARM0));
}
void sin_interpolate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::sin_interpolate (F (OFS_PARM0));
}
} // namespace qct
