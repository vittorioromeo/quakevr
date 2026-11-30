// vr_aimcone_test.cpp -- the game code of QuakeC's vr_aimcone_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "gview/vr_aimcone_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int vectoyaw = 12;
constexpr int anglemod = 283;
constexpr int nextent = 41;
constexpr int bprint = 21;
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int find = 17;
constexpr int cvar_set = 49;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AimConeTest_Place = 4793;
constexpr int VR_AimConeTest_Start = 4794;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_aimcone_test.qc:25
void VR_AimConeTest_Place (int m, int p, float angle, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimConeTest_Place, 4);
	float t0;
	// m.angles_y = anglemod(vectoyaw(p.origin - m.origin) + angle + m.yaw_speed);
	t0 = QBUILTINF(qb::vectoyaw, E(p)->origin - E(m)->origin) + angle;
	QBUILTIN(qb::anglemod, t0 + E(m)->yaw_speed);
	QSETF(m, fld::angles_y, 352078, F(OFS_RETURN));
	// };
}

// vr_aimcone_test.qc:30
void VR_AimConeTest_Start (int p, float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AimConeTest_Start, 2);
	float angle, dist, ternary, bestd, ad, t0, t1, t2;
	int best, e, oself;
	glm::vec3 d, ternary_77510, o;
	// float angle = request - floor(request / 1000) * 1000;
	t0 = qbi::floor(request / 1000.0f) * 1000.0f;
	angle = request - t0;
	// float dist = request >= 1000 ? floor(request / 1000) : 300;
	if (request >= 1000.0f)
	{
		t0 = qbi::floor(request / 1000.0f);
		ternary = t0;
	}
	else
	{
		ternary = 300.0f;
	}
	dist = ternary;
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 100000;
	bestd = 100000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if((e.flags & FL_MONSTER) && e.health > 0 && e.deadflag == DEAD_NO && vlen(e.origin - p.origin) < bestd)
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(e)->deadflag == G->cVR_OffHand;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = qbi::vlen(E(e)->origin - E(p)->origin) < bestd;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestd = vlen(e.origin - p.origin);
			bestd = qbi::vlen(E(e)->origin - E(p)->origin);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// if(!best)
	if (!best)
	{
		// bprint("aimcone: no monster: FAIL\n");
		QBUILTIN(qb::bprint, QSTR(61832, "aimcone: no monster: FAIL\n"));
		// return;
		return;
	}
	// vector d = best.origin - p.origin;
	d = E(best)->origin - E(p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// d = d == '0 0 0' ? '1 0 0' : normalize(d);
	if (qveq(d, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		ternary_77510 = glm::vec3(1.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary_77510 = qbi::normalize(d);
	}
	d = ternary_77510;
	// vector o = p.origin + d * dist;
	o = E(p)->origin + (d * dist);
	// o_z = best.origin_z;
	o.z = E(best)->origin.z;
	// setorigin(best, o);
	QBUILTIN(qb::setorigin, best, o);
	// best.angles_y = anglemod(vectoyaw(-1 * d));
	QBUILTIN(qb::anglemod, QBUILTINF(qb::vectoyaw, -1.0f * d));
	QSETF(best, fld::angles_y, 352156, F(OFS_RETURN));
	// best.ideal_yaw = best.angles_y;
	Ent (best).set (&qfields::ideal_yaw, E(best)->angles.y);
	// p.health = 1000;
	Ent (p).set (&qfields::health, 1000.0f);
	// p.armorvalue = 0;
	Ent (p).set (&qfields::armorvalue, 0.0f);
	// p.armortype = 0;
	Ent (p).set (&qfields::armortype, 0.0f);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = best;
	G->self = Ent (best);
	// float ad = AD_TestWake(p); // AD support: AD's monsters by AD's AI
	ad = qc::AD_TestWake(p);
	// if(!ad)
	if (!QI(ad))
	{
		// self.enemy = p;
		game::self ().set (&qfields::enemy, Ent (p));
		// FoundTarget();
		qc::FoundTarget();
	}
	// self.angles_y = anglemod(vectoyaw(-1 * d)); // (as set: waking may turn it)
	QBUILTIN(qb::anglemod, QBUILTINF(qb::vectoyaw, -1.0f * d));
	QSETF(G->self, fld::angles_y, 352180, F(OFS_RETURN));
	// if(ad && AD_HasMissile(self))
	if (ad != 0.0f)
	{
		F(OFS_RETURN) = qc::AD_HasMissile(G->self.ofs ());
	}
	if (ad && F(OFS_RETURN))
	{
		// self.ad_th_missile();
		QCALLD(E(G->self)->ad_th_missile);
		// else if(self.th_missile)
	}
	else if (E(G->self)->th_missile)
	{
		// self.th_missile();
		QCALLD(E(G->self)->th_missile);
		// else
		// bprint(sprintf("aimcone: %s has no ranged attack: FAIL\n", self.classname));
	}
	else
	{
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61833, "aimcone: %s has no ranged attack: FAIL\n"), E(G->self)->classname.bits ()));
		// self = oself;
	}
	G->self = Ent (oself);
	// vr_act_mon = best;
	G->vr_act_mon = Ent (best);
	// vr_act_angle = angle;
	G->vr_act_angle = angle;
	// vr_act_dist = dist;
	G->vr_act_dist = dist;
	// vr_act_start = time;
	G->vr_act_start = G->time;
	// vr_act_hits = vr_act_dmg = vr_act_shots = 0;
	G->vr_act_shots = 0.0f;
	G->vr_act_dmg = 0.0f;
	G->vr_act_hits = 0.0f;
	// vr_act_first = vr_act_first_off = vr_act_first_bent = -1;
	G->vr_act_first_bent = -1.0f;
	G->vr_act_first_off = -1.0f;
	G->vr_act_first = -1.0f;
	// vr_act_shottime = vr_aimcone_last_time;
	G->vr_act_shottime = G->vr_aimcone_last_time;
	// vr_act_waits0 = vr_aimcone_waits;
	G->vr_act_waits0 = G->vr_aimcone_waits;
	// VR_AimConeTest_Place(best, p, angle, dist);
	qc::VR_AimConeTest_Place(best, p, angle, dist);
	// cvar_hget(cvarh_vr_enemy_aim_cone), cvar_hget(cvarh_vr_enemy_aim_angle), cvar_hget(cvarh_vr_enemy_aim_fire), cvar_hget(cvarh_vr_enemy_aim_delay)));
	t0 = qbi::cvar_hget(G->cvarh_vr_enemy_aim_cone);
	t1 = qbi::cvar_hget(G->cvarh_vr_enemy_aim_angle);
	t2 = qbi::cvar_hget(G->cvarh_vr_enemy_aim_fire);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_enemy_aim_delay);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61834, "aimcone: start %s angle %g dist %g on %g (aim %g fire %g del..."), E(best)->classname.bits (), angle, dist, t0, t1, t2, F(OFS_RETURN)));
	// };
}

// vr_aimcone_test.qc:95
void VR_AimConeTest_Frame ()
{
	QCPP_ENTERF(4795, 2);
	float request, ternary_77506, t0, t1, t3;
	int p, m, ternary;
	glm::vec3 d;
	// float request = cvar_hget(cvarh_vr_test_aimcone);
	request = qbi::cvar_hget(G->cvarh_vr_test_aimcone);
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(request)
	if (request != 0.0f)
	{
		// cvar_set("vr_test_aimcone", "0");
		QBUILTIN(qb::cvar_set, QSTR(53273, "vr_test_aimcone"), QSTR(53525, "0"));
		// if(p)
		if (p)
		{
			// VR_AimConeTest_Start(p, request);
			qc::VR_AimConeTest_Start(p, request);
		}
		// if(!vr_act_mon || !p)
	}
	t1 = QCPP_ENOT(p);
	if (QCPP_ENOT(G->vr_act_mon) || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity m = vr_act_mon;
	m = G->vr_act_mon.ofs ();
	// if(vr_aimcone_last_time != vr_act_shottime)
	if (G->vr_aimcone_last_time != G->vr_act_shottime)
	{
		// vr_act_shottime = vr_aimcone_last_time;
		G->vr_act_shottime = G->vr_aimcone_last_time;
		// vr_act_shots++;
		G->vr_act_shots = G->vr_act_shots + 1.0f;
		// if(cvar_hget(cvarh_vr_enemy_aim_debug))
		t0 = qbi::cvar_hget(G->cvarh_vr_enemy_aim_debug) != 0.0f;
		if (QI(t0))
		{
			// vector d = p.origin - m.origin;
			d = E(p)->origin - E(m)->origin;
			// time - vr_act_start, fabs(VR_AimCone_Yaw(m, d)), vlen(d), m.think == VR_AimCone_HoldThink ? "hold" : "frame"));
			t0 = G->time - G->vr_act_start;
			F(OFS_RETURN) = qbi::fabs(qc::VR_AimCone_Yaw(m, d));
			t1 = F(OFS_RETURN);
			t3 = qbi::vlen(d);
			if (E(m)->think == G->VR_AimCone_HoldThink)
			{
				ternary = QSTR(61836, "hold");
			}
			else
			{
				ternary = QSTR(61837, "frame");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61835, "aimcone: test shot at %.2f: he is %.0f deg off its facing no..."), t0, t1, t3, ternary));
		}
		// if(vr_act_first < 0)
		if (G->vr_act_first < 0.0f)
		{
			// vr_act_first = time - vr_act_start;
			G->vr_act_first = G->time - G->vr_act_start;
			// vr_act_first_off = vr_aimcone_last_off;
			G->vr_act_first_off = G->vr_aimcone_last_off;
			// vr_act_first_bent = vr_aimcone_last_bent;
			G->vr_act_first_bent = G->vr_aimcone_last_bent;
		}
		// if(p.health < 1000)
	}
	if (E(p)->health < 1000.0f)
	{
		// vr_act_hits++;
		G->vr_act_hits = G->vr_act_hits + 1.0f;
		// vr_act_dmg += 1000 - p.health;
		G->vr_act_dmg = G->vr_act_dmg + (1000.0f - E(p)->health);
		// p.health = 1000;
		QSETF(p, fld::health, 352312, 1000.0f);
	}
	// if(time - vr_act_start >= 2.5 || m.health <= 0)
	t0 = (G->time - G->vr_act_start) >= 2.5f;
	if (!QI(t0))
	{
		t1 = E(m)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// vr_act_angle, vr_act_dist, cvar_hget(cvarh_vr_enemy_aim_cone), vr_act_shots, vr_act_first, vr_act_first_off));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_enemy_aim_cone);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61838, "aimcone: result %s angle %g dist %g on %g: shots %g first %...."), E(m)->classname.bits (), G->vr_act_angle, G->vr_act_dist, F(OFS_RETURN), G->vr_act_shots, G->vr_act_first, G->vr_act_first_off));
		// vr_aimcone_waits - vr_act_waits0,
		t0 = G->vr_aimcone_waits - G->vr_act_waits0;
		// vr_aimcone_waits > vr_act_waits0 ? vr_aimcone_last_wait : 0, vr_act_hits, vr_act_dmg));
		if (G->vr_aimcone_waits > G->vr_act_waits0)
		{
			ternary_77506 = G->vr_aimcone_last_wait;
		}
		else
		{
			ternary_77506 = 0.0f;
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61839, " bent %.0f waits %g (last %.2f s) hits %g dmg %.0f\n"), G->vr_act_first_bent, t0, ternary_77506, G->vr_act_hits, G->vr_act_dmg));
		// vr_act_mon = world;
		G->vr_act_mon = G->world;
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_AimConeTest_Place(m, p, vr_act_angle, vr_act_dist);
	qc::VR_AimConeTest_Place(m, p, G->vr_act_angle, G->vr_act_dist);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AimConeTest_Place ()
{
	float *const qg = qcvm->globals;
	qc::VR_AimConeTest_Place (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_AimConeTest_Start ()
{
	float *const qg = qcvm->globals;
	qc::VR_AimConeTest_Start (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AimConeTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AimConeTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
