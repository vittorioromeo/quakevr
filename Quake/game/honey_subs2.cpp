// honey_subs2.cpp -- the game code of QuakeC's honey_subs2.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int think1 = 520;
constexpr int finaldest = 521;
constexpr int finalangle = 524;
constexpr int think = 44;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int avelocity = 22;
constexpr int nextthink = 46;
constexpr int think2 = 122;
constexpr int numTicks = 2890;
constexpr int currentTick = 2891;
constexpr int s_p0 = 2872;
constexpr int s_p1 = 2875;
constexpr int s_p3 = 2881;
constexpr int s_p2 = 2878;
constexpr int angle_ofs = 2884;
constexpr int s_finalangle = 2887;
constexpr int oldorigin = 13;
constexpr int enemy = 75;
constexpr int movetarget = 516;
} // namespace fld
namespace qb
{
constexpr int objerror = 10;
constexpr int dprint = 22;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// honey_subs2.qc:6
float mod (float v, float m)
{
	QCPP_ENTERF(8435, 2);
	float r, t0;
	// if(m == 0) objerror("Illegal op: mod(x, 0)!");
	if (m == 0.0f)
	{
		QBUILTIN(qb::objerror, QSTR(62969, "Illegal op: mod(x, 0)!"));
	}
	// if(fabs(v) < m) return v;
	t0 = qbi::fabs(v) < m;
	if (QI(t0))
	{
		return QRET(v);
	}
	// if(v == m) return 0;
	if (v == m)
	{
		return QRET(0.0f);
	}
	// r = floor(v / m) * m;
	r = qbi::floor(v / m) * m;
	// return v - r;
	return QRET(v - r);
}

// honey_subs2.qc:19
glm::vec3 modvec (glm::vec3 v, float m)
{
	QCPP_ENTERF(8436, 3);
	// v_x = mod(v_x, m);
	v.x = qc::mod(v.x, m);
	// v_y = mod(v_y, m);
	v.y = qc::mod(v.y, m);
	// v_z = mod(v_z, m);
	v.z = qc::mod(v.z, m);
	// return v;
	return QRET(v);
}

// honey_subs2.qc:28
float tween_f (float from, float to, float fraction)
{
	QCPP_ENTERF(8437, 5);
	// return (from * (1 - fraction)) + (to * fraction);
	return QRET((from * (1.0f - fraction)) + (to * fraction));
}

// honey_subs2.qc:33
glm::vec3 tween_v (glm::vec3 from, glm::vec3 to, float fraction)
{
	QCPP_ENTERF(8438, 4);
	glm::vec3 res;
	// res_x = tween_f(from_x, to_x, fraction);
	res.x = qc::tween_f(from.x, to.x, fraction);
	// res_y = tween_f(from_y, to_y, fraction);
	res.y = qc::tween_f(from.y, to.y, fraction);
	// res_z = tween_f(from_z, to_z, fraction);
	res.z = qc::tween_f(from.z, to.z, fraction);
	// return res;
	return QRET(res);
}

// honey_subs2.qc:44
float tween_f_sq (float from, float to, float fraction)
{
	QCPP_ENTERF(8439, 8);
	// fraction = 1 - fraction;
	fraction = 1.0f - fraction;
	// fraction = fraction * fraction;
	fraction = fraction * fraction;
	// fraction = 1 - fraction;
	fraction = 1.0f - fraction;
	// return (to * (1 - fraction)) + (from * fraction);
	return QRET((to * (1.0f - fraction)) + (from * fraction));
}

// honey_subs2.qc:54
glm::vec3 tween_v_sq (glm::vec3 from, glm::vec3 to, float fraction)
{
	QCPP_ENTERF(8440, 4);
	glm::vec3 res;
	// res_x = tween_f_sq(from_x, to_x, fraction);
	res.x = qc::tween_f_sq(from.x, to.x, fraction);
	// res_y = tween_f_sq(from_y, to_y, fraction);
	res.y = qc::tween_f_sq(from.y, to.y, fraction);
	// res_z = tween_f_sq(from_z, to_z, fraction);
	res.z = qc::tween_f_sq(from.z, to.z, fraction);
	// return res;
	return QRET(res);
}

// honey_subs2.qc:73
void stuffcmd_digit (int client, float f)
{
	QCPP_ENTERF(8441, 2);
	float d;
	// d = floor(f);
	d = qbi::floor(f);
	// d = mod(d, 10);
	d = qc::mod(d, 10.0f);
	// if(d == 0)
	if (d == 0.0f)
	{
		// stuffcmd(client, "0");
		qc::stuffcmd(client, QSTR(53525, "0"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 1)
	if (d == 1.0f)
	{
		// stuffcmd(client, "1");
		qc::stuffcmd(client, QSTR(54853, "1"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 2)
	if (d == 2.0f)
	{
		// stuffcmd(client, "2");
		qc::stuffcmd(client, QSTR(54925, "2"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 3)
	if (d == 3.0f)
	{
		// stuffcmd(client, "3");
		qc::stuffcmd(client, QSTR(54890, "3"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 4)
	if (d == 4.0f)
	{
		// stuffcmd(client, "4");
		qc::stuffcmd(client, QSTR(54990, "4"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 5)
	if (d == 5.0f)
	{
		// stuffcmd(client, "5");
		qc::stuffcmd(client, QSTR(60847, "5"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 6)
	if (d == 6.0f)
	{
		// stuffcmd(client, "6");
		qc::stuffcmd(client, QSTR(56385, "6"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 7)
	if (d == 7.0f)
	{
		// stuffcmd(client, "7");
		qc::stuffcmd(client, QSTR(58852, "7"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 8)
	if (d == 8.0f)
	{
		// stuffcmd(client, "8");
		qc::stuffcmd(client, QSTR(56223, "8"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 9)
	if (d == 9.0f)
	{
		// stuffcmd(client, "9");
		qc::stuffcmd(client, QSTR(62970, "9"));
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:102
void stuffcmd_int (int client, float f, float numdigits)
{
	QCPP_ENTERF(8442, 2);
	float t0;
	// if(f == 0){
	if (f == 0.0f)
	{
		// stuffcmd(client, "0");
		qc::stuffcmd(client, QSTR(53525, "0"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// stuffcmd(client, "-");
		qc::stuffcmd(client, QSTR(58150, "-"));
		// f = fabs(f);
		f = qbi::fabs(f);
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
			QCPP_LOOP(2);
			if (!(t0 >= 1.0f)) break;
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
		QCPP_LOOP(2);
		if (!(numdigits > 1.0f)) break;
		// numdigits = numdigits / 10;
		numdigits = numdigits / 10.0f;
		// tmp = f / numdigits;
		// stuffcmd_digit(client, tmp);
		qc::stuffcmd_digit(client, f / numdigits);
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:142
void stuffcmd_float (int client, float f)
{
	QCPP_ENTERF(8443, 3);
	float intpart, decpart, isNegative;
	// isNegative = FALSE;
	isNegative = G->cVR_OffHand;
	// if(f == 0){
	if (f == 0.0f)
	{
		// stuffcmd(client, "0");
		qc::stuffcmd(client, QSTR(53525, "0"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// isNegative = TRUE;
		isNegative = G->TRUE_;
		// f = fabs(f);
		f = qbi::fabs(f);
	}
	// intpart = floor(f);
	intpart = qbi::floor(f);
	// if(isNegative)
	if (isNegative != 0.0f)
	{
		// stuffcmd(client, "-");
		qc::stuffcmd(client, QSTR(58150, "-"));
	}
	// stuffcmd_int(client, intpart, 0);
	qc::stuffcmd_int(client, intpart, 0.0f);
	// stuffcmd(client, ".");
	qc::stuffcmd(client, QSTR(58847, "."));
	// decpart = mod(f, 1);
	decpart = qc::mod(f, 1.0f);
	// decpart = decpart * 10000;
	decpart = decpart * 10000.0f;
	// stuffcmd_int(client, decpart, 10000);
	qc::stuffcmd_int(client, decpart, 10000.0f);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:185
void dprint_digit (float f)
{
	QCPP_ENTERF(8444, 2);
	float d;
	// d = floor(f);
	d = qbi::floor(f);
	// d = mod(d, 10);
	d = qc::mod(d, 10.0f);
	// if(d == 0)
	if (d == 0.0f)
	{
		// dprint("0");
		QBUILTIN(qb::dprint, QSTR(53525, "0"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 1)
	if (d == 1.0f)
	{
		// dprint("1");
		QBUILTIN(qb::dprint, QSTR(54853, "1"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 2)
	if (d == 2.0f)
	{
		// dprint("2");
		QBUILTIN(qb::dprint, QSTR(54925, "2"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 3)
	if (d == 3.0f)
	{
		// dprint("3");
		QBUILTIN(qb::dprint, QSTR(54890, "3"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 4)
	if (d == 4.0f)
	{
		// dprint("4");
		QBUILTIN(qb::dprint, QSTR(54990, "4"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 5)
	if (d == 5.0f)
	{
		// dprint("5");
		QBUILTIN(qb::dprint, QSTR(60847, "5"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 6)
	if (d == 6.0f)
	{
		// dprint("6");
		QBUILTIN(qb::dprint, QSTR(56385, "6"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 7)
	if (d == 7.0f)
	{
		// dprint("7");
		QBUILTIN(qb::dprint, QSTR(58852, "7"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 8)
	if (d == 8.0f)
	{
		// dprint("8");
		QBUILTIN(qb::dprint, QSTR(56223, "8"));
		// }
		QCPP_LEAVE(); return;
	}
	// else if(d == 9)
	if (d == 9.0f)
	{
		// dprint("9");
		QBUILTIN(qb::dprint, QSTR(62970, "9"));
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:214
void dprint_int (float f, float numdigits)
{
	QCPP_ENTERF(8445, 2);
	float t0;
	// if(f == 0){
	if (f == 0.0f)
	{
		// dprint("0");
		QBUILTIN(qb::dprint, QSTR(53525, "0"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// dprint("-");
		QBUILTIN(qb::dprint, QSTR(58150, "-"));
		// f = fabs(f);
		f = qbi::fabs(f);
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
			QCPP_LOOP(2);
			if (!(t0 >= 1.0f)) break;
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
		QCPP_LOOP(2);
		if (!(numdigits > 1.0f)) break;
		// numdigits = numdigits / 10;
		numdigits = numdigits / 10.0f;
		// tmp = f / numdigits;
		// dprint_digit(tmp);
		qc::dprint_digit(f / numdigits);
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:254
void dprint_float (float f)
{
	QCPP_ENTERF(8446, 3);
	float intpart, decpart, isNegative;
	// isNegative = FALSE;
	isNegative = G->cVR_OffHand;
	// if(f == 0){
	if (f == 0.0f)
	{
		// dprint("0");
		QBUILTIN(qb::dprint, QSTR(53525, "0"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(f < 0){
	if (f < 0.0f)
	{
		// isNegative = TRUE;
		isNegative = G->TRUE_;
		// f = fabs(f);
		f = qbi::fabs(f);
	}
	// intpart = floor(f);
	intpart = qbi::floor(f);
	// if(isNegative)
	if (isNegative != 0.0f)
	{
		// dprint("-");
		QBUILTIN(qb::dprint, QSTR(58150, "-"));
	}
	// dprint_int(intpart, 0);
	qc::dprint_int(intpart, 0.0f);
	// dprint(".");
	QBUILTIN(qb::dprint, QSTR(58847, "."));
	// decpart = mod(f, 1);
	decpart = qc::mod(f, 1.0f);
	// decpart = decpart * 10000;
	decpart = decpart * 10000.0f;
	// dprint_int(decpart, 10000);
	qc::dprint_int(decpart, 10000.0f);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:290
void dprint_str_f_str (int s1, float f, int s2)
{
	QCPP_ENTERF(8447, 2);
	// dprint(s1);
	QBUILTIN(qb::dprint, s1);
	// dprint_float(f);
	qc::dprint_float(f);
	// dprint(s2);
	QBUILTIN(qb::dprint, s2);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:297
void dprint_str_v_str (int s1, glm::vec3 v, int s2)
{
	QCPP_ENTERF(8448, 2);
	// dprint(s1);
	QBUILTIN(qb::dprint, s1);
	// dprint("[");
	QBUILTIN(qb::dprint, QSTR(62971, "["));
	// dprint_float(v_x);
	qc::dprint_float(v.x);
	// dprint(", ");
	QBUILTIN(qb::dprint, QSTR(54021, ", "));
	// dprint_float(v_y);
	qc::dprint_float(v.y);
	// dprint(", ");
	QBUILTIN(qb::dprint, QSTR(54021, ", "));
	// dprint_float(v_z);
	qc::dprint_float(v.z);
	// dprint("]");
	QBUILTIN(qb::dprint, QSTR(62972, "]"));
	// dprint(s2);
	QBUILTIN(qb::dprint, s2);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:317
glm::vec3 SUB_RotatePoint (glm::vec3 point, glm::vec3 toAngles)
{
	QCPP_ENTERF(8449, 4);
	float oldZ;
	glm::vec3 ang, noZ;
	// dprint_str_v_str("rotating point ", point, " around angles");
	qc::dprint_str_v_str(QSTR(62973, "rotating point "), point, QSTR(62974, " around angles"));
	// dprint_str_v_str(" ", toAngles, "\n");
	qc::dprint_str_v_str(QSTR(53739, " "), toAngles, QSTR(53510, "\n"));
	// oldZ = point_z;
	oldZ = point.z;
	// noZ = point;
	noZ = point;
	// noZ_z = 0; //ignore Z-axis
	noZ.z = 0.0f;
	// toAngles_x = 0; //no pitching
	toAngles.x = 0.0f;
	// ang = vectoangles(noZ);
	ang = QBUILTINV(qb::vectoangles, noZ);
	// makevectors(toAngles + ang);
	QBUILTIN(qb::makevectors, toAngles + ang);
	// v_forward = normalize(v_forward);
	G->v_forward = qbi::normalize(G->v_forward);
	// noZ = v_forward * vlen(point);
	noZ = G->v_forward * qbi::vlen(point);
	// noZ_z = oldZ;
	noZ.z = oldZ;
	// dprint_str_v_str("Got ", noZ, "\n");
	qc::dprint_str_v_str(QSTR(62975, "Got "), noZ, QSTR(53510, "\n"));
	// return noZ;
	return QRET(noZ);
}

// honey_subs2.qc:356
void SUB_CalcMoveRotateEnt (int ent, glm::vec3 tdest, float tspeed, glm::vec3 tangle, int func)
{
	QCPP_ENTERF(8450, 7);
	int stemp;
	// stemp = self;
	stemp = G->self;
	// self = ent;
	G->self = ent;
	// SUB_CalcMoveRotate (tdest, tspeed, tangle, func);
	qc::SUB_CalcMoveRotate(tdest, tspeed, tangle, func);
	// self = stemp;
	G->self = stemp;
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:366
void SUB_CalcMoveRotateTimeEnt (int ent, glm::vec3 tdest, float ttime, glm::vec3 tangle, int func)
{
	QCPP_ENTERF(8451, 7);
	int stemp;
	// stemp = self;
	stemp = G->self;
	// self = ent;
	G->self = ent;
	// SUB_CalcMoveRotate (tdest, ttime, tangle, func);
	qc::SUB_CalcMoveRotate(tdest, ttime, tangle, func);
	// self = stemp;
	G->self = stemp;
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:376
void SUB_CalcMoveRotate (glm::vec3 tdest, float tspeed, glm::vec3 tangle, int func)
{
	QCPP_ENTERF(8452, 1);
	float len, traveltime;
	glm::vec3 vdestdelta, adestdelta, v0;
	// if(!tspeed)
	if (!QI(tspeed))
	{
		// objerror("No speed is defined!");
		QBUILTIN(qb::objerror, QSTR(54046, "No speed is defined!"));
	}
	// self.think1 = func;
	QSETI(G->self, fld::think1, 399643, func);
	// self.finaldest = tdest;
	QSETV3(G->self, fld::finaldest, 399645, tdest);
	// self.finalangle = tangle;
	QSETV3(G->self, fld::finalangle, 399647, tangle);
	// self.think = SUB_CalcMoveRotateDone;
	QSETI(G->self, fld::think, 399649, G->SUB_CalcMoveRotateDone);
	// if(tdest == self.origin)
	if (qveq(tdest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 399654, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = tangle;
		QSETV3(G->self, fld::angles, 399656, tangle);
		// self.avelocity = '0 0 0';
		QSETV3(G->self, fld::avelocity, 399658, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 399661, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// adestdelta = tangle - self.angles;
	adestdelta = tangle - E(G->self)->angles;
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
	vdestdelta = tdest - E(G->self)->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen(vdestdelta);
	// traveltime = len / tspeed;
	traveltime = len / tspeed;
	// if(traveltime < 0.1)
	if (traveltime < 0.100000001f)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 399695, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 399698, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + traveltime;
	QSETF(G->self, fld::nextthink, 399702, G->time + traveltime);
	// self.velocity = vdestdelta * (1/traveltime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / traveltime);
	QSETV3(G->self, fld::velocity, 399706, v0);
	// self.avelocity = adestdelta * (1 / traveltime);
	v0 = adestdelta * (1.0f / traveltime);
	QSETV3(G->self, fld::avelocity, 399710, v0);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:441
void SUB_CalcMoveRotateTime (glm::vec3 tdest, float ttime, glm::vec3 tangle, int func)
{
	QCPP_ENTERF(8453, 1);
	[[maybe_unused]] float travelspeed;
	float len;
	glm::vec3 vdestdelta, adestdelta, v0;
	// if(!ttime)
	if (!QI(ttime))
	{
		// objerror("No time is defined!");
		QBUILTIN(qb::objerror, QSTR(62968, "No time is defined!"));
	}
	// self.think1 = func;
	QSETI(G->self, fld::think1, 399716, func);
	// self.finaldest = tdest;
	QSETV3(G->self, fld::finaldest, 399718, tdest);
	// self.finalangle = tangle;
	QSETV3(G->self, fld::finalangle, 399720, tangle);
	// self.think = SUB_CalcMoveRotateDone;
	QSETI(G->self, fld::think, 399722, G->SUB_CalcMoveRotateDone);
	// if(tdest == self.origin)
	if (qveq(tdest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 399727, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.angles = tangle;
		QSETV3(G->self, fld::angles, 399729, tangle);
		// self.avelocity = '0 0 0';
		QSETV3(G->self, fld::avelocity, 399731, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 399734, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// adestdelta = self.finalangle - self.angles;
	adestdelta = E(G->self)->finalangle - E(G->self)->angles;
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
	vdestdelta = tdest - E(G->self)->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen(vdestdelta);
	// travelspeed = len / ttime;
	travelspeed = len / ttime;
	// self.nextthink = time + ttime;
	QSETF(G->self, fld::nextthink, 399768, G->time + ttime);
	// self.velocity = vdestdelta * (1/ttime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / ttime);
	QSETV3(G->self, fld::velocity, 399772, v0);
	// self.avelocity = adestdelta * (1 / ttime);
	v0 = adestdelta * (1.0f / ttime);
	QSETV3(G->self, fld::avelocity, 399776, v0);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:499
void SUB_CalcMoveTime (glm::vec3 tdest, float ttime, int func)
{
	QCPP_ENTERF(8454, 1);
	[[maybe_unused]] float travelspeed;
	float len;
	glm::vec3 vdestdelta, v0;
	// if(!ttime)
	if (!QI(ttime))
	{
		// objerror("No time is defined!");
		QBUILTIN(qb::objerror, QSTR(62968, "No time is defined!"));
	}
	// self.think1 = func;
	QSETI(G->self, fld::think1, 399782, func);
	// self.finaldest = tdest;
	QSETV3(G->self, fld::finaldest, 399784, tdest);
	// self.think = SUB_CalcMoveRotateDone;
	QSETI(G->self, fld::think, 399786, G->SUB_CalcMoveRotateDone);
	// if(tdest == self.origin)
	if (qveq(tdest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 399791, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 399794, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// vdestdelta = tdest - self.origin;
	vdestdelta = tdest - E(G->self)->origin;
	// len = vlen(vdestdelta);
	len = qbi::vlen(vdestdelta);
	// travelspeed = len / ttime;
	travelspeed = len / ttime;
	// self.nextthink = time + ttime;
	QSETF(G->self, fld::nextthink, 399804, G->time + ttime);
	// self.velocity = vdestdelta * (1/ttime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / ttime);
	QSETV3(G->self, fld::velocity, 399808, v0);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:542
void SUB_CalcMoveRotateDone ()
{
	QCPP_ENTERF(8455, 3);
	// setorigin(self, self.finaldest);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->finaldest);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 399814, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.angles = self.finalangle;
	QSETV3(G->self, fld::angles, 399817, E(G->self)->finalangle);
	// self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 399819, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 399821, -1.0f);
	// if(self.think1)
	if (E(G->self)->think1)
	{
		// self.think1();
		QCALLD(E(G->self)->think1);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:576
void SUB_CalcMoveSpline (glm::vec3 tdest, glm::vec3 tangle, float ttime, float cpOffset, glm::vec3 aOffset, int func)
{
	QCPP_ENTERF(8456, 1);
	glm::vec3 a;
	// if(!cpOffset) cpOffset = 128;
	if (!QI(cpOffset))
	{
		cpOffset = 128.0f;
	}
	// if(!ttime)
	if (!QI(ttime))
	{
		// objerror("No time is defined!");
		QBUILTIN(qb::objerror, QSTR(62968, "No time is defined!"));
	}
	// self.think2 = func; //What to do when done
	QSETI(G->self, fld::think2, 399833, func);
	// self.numTicks = ttime * 10; //Number of interpolation points
	QSETF(G->self, fld::numTicks, 399836, ttime * 10.0f);
	// self.currentTick = 0;
	QSETF(G->self, fld::currentTick, 399838, 0.0f);
	// self.s_p0 = self.origin; //First point
	QSETV3(G->self, fld::s_p0, 399841, E(G->self)->origin);
	// a = self.angles;
	a = E(G->self)->angles;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// tmp = v_forward * cpOffset;
	// self.s_p1 = self.s_p0 + tmp; //Second point
	QSETV3(G->self, fld::s_p1, 399850, E(G->self)->s_p0 + (G->v_forward * cpOffset));
	// self.s_p3 = tdest; //Final point
	QSETV3(G->self, fld::s_p3, 399852, tdest);
	// a = tangle;
	a = tangle;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// tmp = v_forward * cpOffset;
	// self.s_p2 = self.s_p3 - tmp; //Third point
	QSETV3(G->self, fld::s_p2, 399861, E(G->self)->s_p3 - (G->v_forward * cpOffset));
	// self.angle_ofs = aOffset;
	QSETV3(G->self, fld::angle_ofs, 399863, aOffset);
	// self.s_finalangle = tangle;
	QSETV3(G->self, fld::s_finalangle, 399865, tangle);
	// self.think = SUB_CalcMoveSplineTick;
	QSETI(G->self, fld::think, 399867, G->SUB_CalcMoveSplineTick);
	// SUB_CalcMoveSplineTick();
	qc::SUB_CalcMoveSplineTick();
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:620
void SUB_CalcMoveSpline_norotate (glm::vec3 tdest, glm::vec3 tangle, float ttime, float cpOffset, int func)
{
	QCPP_ENTERF(8457, 1);
	glm::vec3 a;
	// if(!cpOffset) cpOffset = 128;
	if (!QI(cpOffset))
	{
		cpOffset = 128.0f;
	}
	// if(!ttime)
	if (!QI(ttime))
	{
		// objerror("No time is defined!");
		QBUILTIN(qb::objerror, QSTR(62968, "No time is defined!"));
	}
	// self.think2 = func; //What to do when done
	QSETI(G->self, fld::think2, 399876, func);
	// self.numTicks = ttime * 10; //Number of interpolation points
	QSETF(G->self, fld::numTicks, 399879, ttime * 10.0f);
	// self.currentTick = 0;
	QSETF(G->self, fld::currentTick, 399881, 0.0f);
	// self.s_p0 = self.origin; //First point
	QSETV3(G->self, fld::s_p0, 399884, E(G->self)->origin);
	// a = self.oldorigin;
	a = E(G->self)->oldorigin;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// tmp = v_forward * cpOffset;
	// self.s_p1 = self.s_p0 + tmp; //Second point
	QSETV3(G->self, fld::s_p1, 399893, E(G->self)->s_p0 + (G->v_forward * cpOffset));
	// self.s_p3 = tdest; //Final point
	QSETV3(G->self, fld::s_p3, 399895, tdest);
	// a = tangle;
	a = tangle;
	// a_x = a_x * -1;
	a.x = a.x * -1.0f;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// tmp = v_forward * cpOffset;
	// self.s_p2 = self.s_p3 - tmp; //Third point
	QSETV3(G->self, fld::s_p2, 399904, E(G->self)->s_p3 - (G->v_forward * cpOffset));
	// self.s_finalangle = tangle;
	QSETV3(G->self, fld::s_finalangle, 399906, tangle);
	// self.think = SUB_CalcMoveSplineTick_norotate;
	QSETI(G->self, fld::think, 399908, G->SUB_CalcMoveSplineTick_norotate);
	// SUB_CalcMoveSplineTick_norotate();
	qc::SUB_CalcMoveSplineTick_norotate();
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:669
void SUB_CalcMoveSplineTick ()
{
	QCPP_ENTERF(8458, 8);
	glm::vec3 nextOrigin, nextAngle;
	// self.currentTick = self.currentTick + 1;
	QSETF(G->self, fld::currentTick, 399914, E(G->self)->currentTick + 1.0f);
	// if(self.currentTick < self.numTicks){
	if (E(G->self)->currentTick < E(G->self)->numTicks)
	{
		// nextOrigin = InterpolatePoint();
		nextOrigin = qc::InterpolatePoint();
		// nextAngle = InterpolateAngle();
		nextAngle = qc::InterpolateAngle();
		// SUB_CalcMoveRotateTime(nextOrigin, 0.1, nextAngle, SUB_CalcMoveSplineTick);
		qc::SUB_CalcMoveRotateTime(nextOrigin, 0.100000001f, nextAngle, G->SUB_CalcMoveSplineTick);
		// }
		QCPP_LEAVE(); return;
	}
	// nextOrigin = self.s_p3;
	nextOrigin = E(G->self)->s_p3;
	// nextAngle = self.s_finalangle;
	nextAngle = E(G->self)->s_finalangle;
	// SUB_CalcMoveRotateTime(nextOrigin, 0.1, nextAngle, SUB_CalcMoveSplineDone);
	qc::SUB_CalcMoveRotateTime(nextOrigin, 0.100000001f, nextAngle, G->SUB_CalcMoveSplineDone);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:690
void SUB_CalcMoveSplineTick_norotate ()
{
	QCPP_ENTERF(8459, 8);
	glm::vec3 nextOrigin;
	// self.currentTick = self.currentTick + 1;
	QSETF(G->self, fld::currentTick, 399940, E(G->self)->currentTick + 1.0f);
	// if(self.currentTick < self.numTicks){
	if (E(G->self)->currentTick < E(G->self)->numTicks)
	{
		// nextOrigin = InterpolatePoint();
		nextOrigin = qc::InterpolatePoint();
		// SUB_CalcMove_time(nextOrigin, 0.1, SUB_CalcMoveSplineTick_norotate);
		qc::SUB_CalcMove_time(nextOrigin, 0.100000001f, G->SUB_CalcMoveSplineTick_norotate);
		// }
		QCPP_LEAVE(); return;
	}
	// nextOrigin = self.s_p3;
	nextOrigin = E(G->self)->s_p3;
	// SUB_CalcMove_time(nextOrigin, 0.1, SUB_CalcMoveSplineDone_norotate);
	qc::SUB_CalcMove_time(nextOrigin, 0.100000001f, G->SUB_CalcMoveSplineDone_norotate);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:709
void SUB_CalcMoveSplineDone ()
{
	QCPP_ENTERF(8460, 3);
	int doIt;
	// setorigin(self, self.s_p3);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->s_p3);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 399962, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.angles = self.s_finalangle;
	QSETV3(G->self, fld::angles, 399965, E(G->self)->s_finalangle);
	// self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 399967, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 399969, -1.0f);
	// if(self.think2){
	if (E(G->self)->think2)
	{
		// doIt = self.think2;
		doIt = E(G->self)->think2;
		// self.think2 = SUB_Null;
		QSETI(G->self, fld::think2, 399974, G->SUB_Null);
		// doIt();
		QCALLD(doIt);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:725
void SUB_CalcMoveSplineDone_norotate ()
{
	QCPP_ENTERF(8461, 3);
	int doIt;
	// setorigin(self, self.s_p3);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->s_p3);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 399981, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.oldorigin = self.s_finalangle;
	QSETV3(G->self, fld::oldorigin, 399984, E(G->self)->s_finalangle);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 399986, -1.0f);
	// if(self.think2){
	if (E(G->self)->think2)
	{
		// doIt = self.think2;
		doIt = E(G->self)->think2;
		// self.think2 = SUB_Null;
		QSETI(G->self, fld::think2, 399991, G->SUB_Null);
		// doIt();
		QCALLD(doIt);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:743
float B1_ (float t)
{
	QCPP_ENTERF(8462, 3);
	// float(float t) B1 = { return t * t * t;}
	return QRET((t * t) * t);
}

// honey_subs2.qc:744
float B2_ (float t)
{
	QCPP_ENTERF(8463, 5);
	// float(float t) B2 = { return 3 * t * t * (1 - t);}
	return QRET(((3.0f * t) * t) * (1.0f - t));
}

// honey_subs2.qc:745
float B3_ (float t)
{
	QCPP_ENTERF(8464, 6);
	float t0;
	// float(float t) B3 = { return 3 * t * (1 - t) * (1 - t);}
	t0 = (3.0f * t) * (1.0f - t);
	return QRET(t0 * (1.0f - t));
}

// honey_subs2.qc:746
float B4_ (float t)
{
	QCPP_ENTERF(8465, 6);
	float t0;
	// float(float t) B4 = { return (1 - t) * (1 - t) * (1 - t);}
	t0 = (1.0f - t) * (1.0f - t);
	return QRET(t0 * (1.0f - t));
}

// honey_subs2.qc:749
glm::vec3 InterpolatePoint ()
{
	QCPP_ENTERF(8466, 7);
	float t;
	glm::vec3 ret, v0;
	// t = 1 - (self.currentTick / self.numTicks);
	t = 1.0f - (E(G->self)->currentTick / E(G->self)->numTicks);
	// ret = self.s_p0 * B1(t);
	v0 = E(G->self)->s_p0;
	ret = v0 * qc::B1_(t);
	// ret = ret + self.s_p1 * B2(t);
	v0 = E(G->self)->s_p1;
	v0 = v0 * qc::B2_(t);
	ret = ret + v0;
	// ret = ret + self.s_p2 * B3(t);
	v0 = E(G->self)->s_p2;
	v0 = v0 * qc::B3_(t);
	ret = ret + v0;
	// ret = ret + self.s_p3 * B4(t);
	v0 = E(G->self)->s_p3;
	v0 = v0 * qc::B4_(t);
	ret = ret + v0;
	// return ret;
	return QRET(ret);
}

// honey_subs2.qc:766
glm::vec3 InterpolateAngle ()
{
	QCPP_ENTERF(8467, 30);
	float t;
	glm::vec3 A_, B_, C_, AB_, BC_, DE_;
	// t = self.currentTick / self.numTicks;
	t = E(G->self)->currentTick / E(G->self)->numTicks;
	// vector A; A = self.s_p0 + (t * (self.s_p1 - self.s_p0));
	A_ = E(G->self)->s_p0 + (t * (E(G->self)->s_p1 - E(G->self)->s_p0));
	// vector B; B = self.s_p1 + (t * (self.s_p2 - self.s_p1));
	B_ = E(G->self)->s_p1 + (t * (E(G->self)->s_p2 - E(G->self)->s_p1));
	// vector C; C = self.s_p2 + (t * (self.s_p3 - self.s_p2));
	C_ = E(G->self)->s_p2 + (t * (E(G->self)->s_p3 - E(G->self)->s_p2));
	// vector AB; AB = B - A;
	AB_ = B_ - A_;
	// vector BC; BC = C - B;
	BC_ = C_ - B_;
	// vector DE; DE = (B + (BC * t)) - (A + (AB * t));
	DE_ = (B_ + (BC_ * t)) - (A_ + (AB_ * t));
	// DE = normalize(DE);
	DE_ = qbi::normalize(DE_);
	// DE = vectoangles(DE);
	DE_ = QBUILTINV(qb::vectoangles, DE_);
	// DE = DE + self.angle_ofs;
	DE_ = DE_ + E(G->self)->angle_ofs;
	// return DE;
	return QRET(DE_);
}

// honey_subs2.qc:802
void SUB_DoLater_think ()
{
	QCPP_ENTERF(8468, 6);
	int oself, oactivator;
	// oself = self;
	oself = G->self;
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// oactivator = activator;
	oactivator = G->activator;
	// activator = oself.movetarget;
	G->activator = E(oself)->movetarget;
	// oself.think1(); //this looks confusing because it looks like we're calling a method on the tmp entity,
	QCALLD(E(oself)->think1);
	// self = oself;
	G->self = oself;
	// activator = oactivator;
	G->activator = oactivator;
	// SUB_Remove();
	qc::SUB_Remove();
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:824
void SUB_DoLater (int func, float later)
{
	QCPP_ENTERF(8469, 2);
	int t0;
	// if(later <= 0){
	if (later <= 0.0f)
	{
		// func();
		QCALLD(func);
		// return;
		QCPP_LEAVE(); return;
	}
	// tmp = spawn();
	t0 = QBUILTINI(qb::spawn);
	// tmp.think1 = func;
	QSETI(t0, fld::think1, 400092, func);
	// tmp.enemy = self;
	QSETI(t0, fld::enemy, 400094, G->self);
	// tmp.movetarget = activator;
	QSETI(t0, fld::movetarget, 400096, G->activator);
	// tmp.think = SUB_DoLater_think;
	QSETI(t0, fld::think, 400098, G->SUB_DoLater_think);
	// tmp.nextthink = time + later;
	QSETF(t0, fld::nextthink, 400101, G->time + later);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:840
void SUB_DoLaterSelf_think ()
{
	QCPP_ENTERF(8470, 4);
	int oactivator;
	// oactivator = activator;
	oactivator = G->activator;
	// activator = self.movetarget;
	G->activator = E(G->self)->movetarget;
	// self.think1();
	QCALLD(E(G->self)->think1);
	// activator = oactivator;
	G->activator = oactivator;
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:852
void SUB_DoLaterSelf (int func, float later)
{
	QCPP_ENTERF(8471, 2);
	// if(later <= 0){
	if (later <= 0.0f)
	{
		// func();
		QCALLD(func);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think1 = func;
	QSETI(G->self, fld::think1, 400114, func);
	// self.movetarget = activator;
	QSETI(G->self, fld::movetarget, 400116, G->activator);
	// self.think = SUB_DoLaterSelf_think;
	QSETI(G->self, fld::think, 400118, G->SUB_DoLaterSelf_think);
	// self.nextthink = time + later;
	QSETF(G->self, fld::nextthink, 400121, G->time + later);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs2.qc:869
float sin_tbl (float v)
{
	QCPP_ENTERF(8472, 3);
	float r;
	// v = mod(v, 20);
	v = qc::mod(v, 20.0f);
	// if(v <=    1) r =  0;
	if (v <= 1.0f)
	{
		r = 0.0f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    2) r =  0.30901699437495;
	if (v <= 2.0f)
	{
		r = 0.309017003f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    3) r =  0.58778525229247;
	if (v <= 3.0f)
	{
		r = 0.587785244f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    4)    r =  0.80901699437495;
	if (v <= 4.0f)
	{
		r = 0.809017003f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    5)    r =  0.95105651629515;
	if (v <= 5.0f)
	{
		r = 0.95105654f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    6)    r =  1;
	if (v <= 6.0f)
	{
		r = 1.0f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    7)    r =  0.95105651629515;
	if (v <= 7.0f)
	{
		r = 0.95105654f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    8)    r =  0.80901699437495;
	if (v <= 8.0f)
	{
		r = 0.809017003f;
		// return r;
		return QRET(r);
	}
	// else if(v <=    9)    r =  0.58778525229247;
	if (v <= 9.0f)
	{
		r = 0.587785244f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   10)    r =  0.30901699437495;
	if (v <= 10.0f)
	{
		r = 0.309017003f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   11) r =  0;
	if (v <= 11.0f)
	{
		r = 0.0f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   12)    r = -0.30901699437495;
	if (v <= 12.0f)
	{
		r = -0.309017003f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   13)    r = -0.58778525229247;
	if (v <= 13.0f)
	{
		r = -0.587785244f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   14)    r = -0.80901699437495;
	if (v <= 14.0f)
	{
		r = -0.809017003f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   15)    r = -0.95105651629515;
	if (v <= 15.0f)
	{
		r = -0.95105654f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   16)    r = -1;
	if (v <= 16.0f)
	{
		r = -1.0f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   17)    r = -0.95105651629515;
	if (v <= 17.0f)
	{
		r = -0.95105654f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   18)    r = -0.80901699437495;
	if (v <= 18.0f)
	{
		r = -0.809017003f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   19)    r = -0.58778525229247;
	if (v <= 19.0f)
	{
		r = -0.587785244f;
		// return r;
		return QRET(r);
	}
	// else if(v <=   20)    r = -0.30901699437495;
	if (v <= 20.0f)
	{
		r = -0.309017003f;
		// return r;
		return QRET(r);
	}
	// else                r =  0;
	r = 0.0f;
	// return r;
	return QRET(r);
}

// honey_subs2.qc:922
float sin_interpolate (float v)
{
	QCPP_ENTERF(8473, 2);
	float y1, y2, frac;
	// y1 = sin_tbl(v);
	y1 = qc::sin_tbl(v);
	// y2 = sin_tbl(v+1);
	y2 = qc::sin_tbl(v + 1.0f);
	// frac = mod(v, 1);
	frac = qc::mod(v, 1.0f);
	// return tween_f (y1, y2, frac);
	return QRET(qc::tween_f(y1, y2, frac));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void mod ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::mod (F(OFS_PARM0), F(OFS_PARM1));
}
void modvec ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::modvec (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void tween_f ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::tween_f (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void tween_v ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::tween_v (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void tween_f_sq ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::tween_f_sq (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void tween_v_sq ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::tween_v_sq (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void stuffcmd_digit ()
{
	float *const qg = qcvm->globals;
	qc::stuffcmd_digit (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void stuffcmd_int ()
{
	float *const qg = qcvm->globals;
	qc::stuffcmd_int (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void stuffcmd_float ()
{
	float *const qg = qcvm->globals;
	qc::stuffcmd_float (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dprint_digit ()
{
	float *const qg = qcvm->globals;
	qc::dprint_digit (F(OFS_PARM0));
	QCPP_DONEG();
}
void dprint_int ()
{
	float *const qg = qcvm->globals;
	qc::dprint_int (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dprint_float ()
{
	float *const qg = qcvm->globals;
	qc::dprint_float (F(OFS_PARM0));
	QCPP_DONEG();
}
void dprint_str_f_str ()
{
	float *const qg = qcvm->globals;
	qc::dprint_str_f_str (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void dprint_str_v_str ()
{
	float *const qg = qcvm->globals;
	qc::dprint_str_v_str (I(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void SUB_RotatePoint ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::SUB_RotatePoint (QV(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void SUB_CalcMoveRotateEnt ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveRotateEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void SUB_CalcMoveRotateTimeEnt ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveRotateTimeEnt (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void SUB_CalcMoveRotate ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveRotate (QV(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void SUB_CalcMoveRotateTime ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveRotateTime (QV(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void SUB_CalcMoveTime ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveTime (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void SUB_CalcMoveRotateDone ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveRotateDone ();
	QCPP_DONEG();
}
void SUB_CalcMoveSpline ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveSpline (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void SUB_CalcMoveSpline_norotate ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveSpline_norotate (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
	QCPP_DONEG();
}
void SUB_CalcMoveSplineTick ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineTick ();
	QCPP_DONEG();
}
void SUB_CalcMoveSplineTick_norotate ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineTick_norotate ();
	QCPP_DONEG();
}
void SUB_CalcMoveSplineDone ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineDone ();
	QCPP_DONEG();
}
void SUB_CalcMoveSplineDone_norotate ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMoveSplineDone_norotate ();
	QCPP_DONEG();
}
void B1_ ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::B1_ (F(OFS_PARM0));
}
void B2_ ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::B2_ (F(OFS_PARM0));
}
void B3_ ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::B3_ (F(OFS_PARM0));
}
void B4_ ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::B4_ (F(OFS_PARM0));
}
void InterpolatePoint ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::InterpolatePoint ();
	QSETV(OFS_RETURN, r);
}
void InterpolateAngle ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::InterpolateAngle ();
	QSETV(OFS_RETURN, r);
}
void SUB_DoLater_think ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DoLater_think ();
	QCPP_DONEG();
}
void SUB_DoLater ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DoLater (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void SUB_DoLaterSelf_think ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DoLaterSelf_think ();
	QCPP_DONEG();
}
void SUB_DoLaterSelf ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DoLaterSelf (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void sin_tbl ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::sin_tbl (F(OFS_PARM0));
}
void sin_interpolate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::sin_interpolate (F(OFS_PARM0));
}
} // namespace qct
