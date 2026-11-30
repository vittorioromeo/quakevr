// vr_projhit_test.cpp -- the game code of QuakeC's vr_projhit_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/ad_ai.h"
#include "decls/combat.h"
#include "decls/rogue.h"
#include "decls/vr_ad.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int touch = 42;
constexpr int vr_adgun_wid = 3951;
constexpr int vr_adgun_dmg = 3949;
constexpr int vr_adgun_splash = 3950;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int netname = 74;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int frame = 30;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int takedamage = 59;
constexpr int nextthink2 = 123;
constexpr int think2 = 122;
constexpr int health = 48;
constexpr int th_pain = 467;
constexpr int owner = 95;
constexpr int weapon = 50;
constexpr int count = 527;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int limbplace = 186;
constexpr int ragdolllimbs = 184;
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int cvar_set = 49;
constexpr int canragdoll = 159;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// vr_projhit_test.qc:24
int VR_ProjTest_Launch (float xKind, glm::vec3 from, glm::vec3 dir)
{
	QCPP_ENTERF(19764, 4);
	float speed, t, ternary, ternary_77510, t0;
	int m;
	glm::vec3 v0;
	// entity m = world;
	m = G->world;
	// float speed = 800;
	speed = 800.0f;
	// if(xKind == 5)
	if (xKind == 5.0f)
	{
		// m = HIP_LaunchLaser(from, dir, '0 0 0', 0);
		m = qc::HIP_LaunchLaser(from, dir, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
		// else if(xKind == 6 || xKind == 8 || xKind == 11)
	}
	else
	{
		t0 = (xKind == 6.0f) || (xKind == 8.0f);
		if (t0 || (xKind == 11.0f))
		{
			// float t = xKind == 6 ? ad_CT_PROJ_BOLT1 : (xKind == 8 ? ad_CT_PROJ_NG : ad_CT_PROJ_LASER);
			if (xKind == 6.0f)
			{
				ternary = G->ad_CT_PROJ_BOLT1;
			}
			else
			{
				if (xKind == 8.0f)
				{
					ternary_77510 = G->ad_CT_PROJ_NG;
				}
				else
				{
					ternary_77510 = G->ad_CT_PROJ_LASER;
				}
				ternary = ternary_77510;
			}
			t = ternary;
			// ad_launch_projectile(from, dir, t, speed);
			qc::ad_launch_projectile(from, dir, t, speed);
			// m = ad_newmis;
			m = G->ad_newmis;
			// if(xKind == 6)
			if (xKind == 6.0f)
			{
				// m.touch = VR_ADGun_BoltTouch;
				QSETI(m, fld::touch, 641253, G->VR_ADGun_BoltTouch);
				// m.vr_adgun_wid = WID_ADCROSSBOW;
				QSETF(m, fld::vr_adgun_wid, 641255, 28.0f);
				// m.vr_adgun_dmg = VR_ADGun_Value(WID_ADCROSSBOW, "damage");
				F(OFS_RETURN) = qc::VR_ADGun_Value(28.0f, QSTR(61478, "damage"));
				QSETF(m, fld::vr_adgun_dmg, 641260, F(OFS_RETURN));
			}
			// else if(xKind == 7)
		}
		else if (xKind == 7.0f)
		{
			// ad_launch_plasma(from, dir, ad_CT_MONARMYPLASMA, speed); // (the plasma soldier's dropped rifle's: VR_ADGun_FirePlasma)
			qc::ad_launch_plasma(from, dir, G->ad_CT_MONARMYPLASMA, speed);
			// m = ad_newmis;
			m = G->ad_newmis;
			// m.touch = VR_ADGun_PlasmaTouch;
			QSETI(m, fld::touch, 641271, G->VR_ADGun_PlasmaTouch);
			// m.vr_adgun_wid = WID_ADPLASMA;
			QSETF(m, fld::vr_adgun_wid, 641273, 22.0f);
			// m.vr_adgun_dmg = VR_ADGun_Value(WID_ADPLASMA, "damage");
			F(OFS_RETURN) = qc::VR_ADGun_Value(22.0f, QSTR(61478, "damage"));
			QSETF(m, fld::vr_adgun_dmg, 641278, F(OFS_RETURN));
			// m.vr_adgun_splash = 0;
			QSETF(m, fld::vr_adgun_splash, 641280, 0.0f);
			// else if(xKind == 9)
		}
		else if (xKind == 9.0f)
		{
			// m = launch_lava_spike(from, dir);
			m = qc::launch_lava_spike(from, dir);
			// else if(xKind == 12)
		}
		else if (xKind == 12.0f)
		{
			// m = launch_plasma(from, dir);
			m = qc::launch_plasma(from, dir);
		}
		// if(m == world)
	}
	if (m == G->world)
	{
		// bprint(sprintf("projhit: kind %g: no such projectile\n", xKind));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70979, "projhit: kind %g: no such projectile\n"), xKind));
		// return world;
		return QRET(G->world);
	}
	// setorigin(m, from);
	QBUILTIN(qb::setorigin, m, from);
	// m.velocity = dir * max(speed, vlen(m.velocity));
	v0 = dir * qbi::max_(speed, qbi::vlen(E(m)->velocity));
	QSETV3(m, fld::velocity, 641313, v0);
	// m.angles = vectoangles(m.velocity);
	QBUILTIN(qb::vectoangles, E(m)->velocity);
	QSETV3(m, fld::angles, 641317, QV(OFS_RETURN));
	// return m;
	return QRET(m);
}

// vr_projhit_test.qc:77
float VR_ProjTest_Way (int g_, glm::vec3 xAt, float xPart, float xDist, int p)
{
	QCPP_ENTERF(19765, 1);
	float t1 = F(86936); // (read before written on a path: the VM's slot)
	float elevation, angle, head, limb;
	glm::vec3 trial, flight, v0;
	bool t0;
	// for(float elevation = 0; elevation < 3; elevation++)
	elevation = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(elevation < 3.0f)) break;
		// for(float angle = 0; angle < 16; angle++)
		angle = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(angle < 16.0f)) break;
			// makevectors('0 1 0' * angle * 22.5);
			QBUILTIN(qb::makevectors, (glm::vec3(0.0f, 1.0f, 0.0f) * angle) * 22.5f);
			// vector trial = xAt + normalize(v_forward + '0 0 0.6' * elevation) * xDist;
			v0 = qbi::normalize(G->v_forward + (glm::vec3(0.0f, 0.0f, 0.600000024f) * elevation)) * xDist;
			trial = xAt + v0;
			// vector flight = normalize(xAt - trial);
			flight = qbi::normalize(xAt - trial);
			// traceline(trial, xAt + flight * 8, MOVE_HITMODEL | MOVE_HITGIBS, p);
			QBUILTIN(qb::traceline, trial, xAt + (flight * 8.0f), 768.0f, p);
			// if(trace_ent != g || trace_startsolid)
			if ((G->trace_ent != g_) || G->trace_startsolid)
			{
				// continue;
				// float head = VR_Decap_OnHead(g, trace_endpos, flight);
			}
			else
			{
				head = qc::VR_Decap_OnHead(g_, G->trace_endpos, flight);
				// float limb = VR_Limb_At(g, trace_endpos);
				limb = qc::VR_Limb_At(g_, G->trace_endpos);
				// if((xPart == 0 && head) || (xPart > 0 && limb == xPart && !head) || (xPart < 0 && !head && limb < 0))
				t0 = (xPart == 0.0f) && head;
				if (!t0)
				{
					t1 = (xPart > 0.0f) && (limb == xPart);
					t1 = t1 && (!head);
				}
				t0 = t0 || t1;
				if (!t0)
				{
					t1 = (xPart < 0.0f) && (!head);
					t1 = t1 && (limb < 0.0f);
				}
				if (t0 || t1)
				{
					// vr_projtest_from = trial;
					G->vr_projtest_from = trial;
					// vr_projtest_dir = flight;
					G->vr_projtest_dir = flight;
					// return TRUE;
					return QRET(G->TRUE_);
				}
				// }
			}
			angle = angle + 1.0f;
		}
		// }
		elevation = elevation + 1.0f;
	}
	// return FALSE;
	return QRET(0.0f);
}

// vr_projhit_test.qc:104
void VR_ProjTest_Report ()
{
	QCPP_ENTERF(19766, 5);
	float moved, t0;
	int g_;
	// entity g = vr_projtest_g;
	g_ = G->vr_projtest_g;
	// float moved = vlen(limbplace(g, 1, 3) - vr_projtest_mark);
	QBUILTIN(qb::limbplace, g_, 1.0f, 3.0f);
	moved = qbi::vlen(QV(OFS_RETURN) - G->vr_projtest_mark);
	// g.health, g.vr_headless));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70983, "projhit: kind %g (%s) case %g: health %g headless %g"), E(G->self)->weapon, QF(E(G->self)->netname), E(G->self)->count, E(g_)->health, E(g_)->vr_headless));
	// bprint(sprintf(" limbs %g moved %.2f gib %g proj-path %g\n", (ragdolllimbs(g, 2) & 2047), moved, g.vr_gib,
	t0 = (float)((int)QBUILTINF(qb::ragdolllimbs, g_, 2.0f) & (int)2047.0f);
	// vr_proj_hits - vr_projtest_hits0));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70984, " limbs %g moved %.2f gib %g proj-path %g\n"), t0, moved, E(g_)->vr_gib, G->vr_proj_hits - G->vr_projtest_hits0));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_projhit_test.qc:115
void VR_ProjTest_Fire ()
{
	QCPP_ENTERF(19767, 6);
	float part, ternary, ternary_77504, ternary_77508, t0;
	int report, p, g_;
	glm::vec3 at, v0;
	// entity report = self, p = self.owner, g = vr_projtest_g;
	report = G->self;
	p = E(G->self)->owner;
	g_ = G->vr_projtest_g;
	// float part = report.count == 0 ? 0 : (report.count == 1 ? 5 : -1);
	if (E(report)->count == 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (E(report)->count == 1.0f)
		{
			ternary_77504 = 5.0f;
		}
		else
		{
			ternary_77504 = -1.0f;
		}
		ternary = ternary_77504;
	}
	part = ternary;
	// if(report.count == 0)
	if (E(report)->count == 0.0f)
	{
		// VR_Decap_HeadZone(g);
		qc::VR_Decap_HeadZone(g_);
		// makevectors(g.angles);
		QBUILTIN(qb::makevectors, E(g_)->angles);
		// at = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E(g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide(G->v_forward);
		at = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * G->xHeadUp);
		// else
		// at = limbplace(g, part > 0 ? part : 1, 3);
	}
	else
	{
		if (part > 0.0f)
		{
			ternary_77508 = part;
		}
		else
		{
			ternary_77508 = 1.0f;
		}
		at = QBUILTINV(qb::limbplace, g_, ternary_77508, 3.0f);
		// self = p;
	}
	G->self = p;
	// if(!VR_ProjTest_Way(g, at, part, 48, p))
	t0 = qc::VR_ProjTest_Way(g_, at, part, 48.0f, p);
	if (!QI(t0))
	{
		// bprint(sprintf("projhit: kind %g case %g: no clear way to the part: FAIL\n", report.weapon, report.count));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70985, "projhit: kind %g case %g: no clear way to the part: FAIL\n"), E(report)->weapon, E(report)->count));
		// self = report;
		G->self = report;
		// remove(report);
		QBUILTIN(qb::remove, report);
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_projtest_mark = limbplace(g, 1, 3);
	G->vr_projtest_mark = QBUILTINV(qb::limbplace, g_, 1.0f, 3.0f);
	// vr_projtest_hits0 = vr_proj_hits;
	G->vr_projtest_hits0 = G->vr_proj_hits;
	// vr_projtest_m = VR_Test_FireFrom(report.weapon, vr_projtest_from, vr_projtest_dir);
	G->vr_projtest_m = qc::VR_Test_FireFrom(E(report)->weapon, G->vr_projtest_from, G->vr_projtest_dir);
	// report.netname = vr_projtest_m.classname;
	QSETI(report, fld::netname, 641488, E(G->vr_projtest_m)->classname);
	// self = report;
	G->self = report;
	// report.think = VR_ProjTest_Report;
	QSETI(report, fld::think, 641491, G->VR_ProjTest_Report);
	// report.nextthink = time + 0.6;
	QSETF(report, fld::nextthink, 641494, G->time + 0.600000024f);
	// };
	QCPP_LEAVE(); return;
}

// vr_projhit_test.qc:147
void AD_ProjHitTest (float, int p)
{
	QCPP_ENTERF(19768, 2);
	float t1 = F(86936); // (read before written on a path: the VM's slot)
	float kind, scenario, ternary, wait, down, t0;
	int os, g_, ternary_77507, r;
	// float kind = cvar_hget(cvarh_scratch1);
	kind = qbi::cvar_hget(G->cvarh_scratch1);
	// float scenario = cvar_hget(cvarh_scratch2);
	scenario = qbi::cvar_hget(G->cvarh_scratch2);
	// entity os = self;
	os = G->self;
	// if(vr_projtest_g != world && !vr_projtest_g.vr_gib && vr_projtest_g.classname == "monster_army")
	t0 = G->vr_projtest_g != G->world;
	if (QI(t0))
	{
		t1 = !E(G->vr_projtest_g)->vr_gib;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(E(G->vr_projtest_g)->classname, QSTR(53651, "monster_army"));
	}
	if (t0 && t1)
	{
		// VR_Knockdown_RemoveBody(vr_projtest_g); // (the last case's body out of the way)
		qc::VR_Knockdown_RemoveBody(G->vr_projtest_g);
	}
	// self = p;
	G->self = p;
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// entity g = AD_TestSpawn("monster_army", monster_army, p.origin + v_forward * 160 + '0 0 8');
	g_ = qc::AD_TestSpawn(QSTR(53651, "monster_army"), G->monster_army, (E(p)->origin + (G->v_forward * 160.0f)) + glm::vec3(0.0f, 0.0f, 8.0f));
	// self = os;
	G->self = os;
	// if(g.mdl != "")
	if (QI(QCPP_SNE(E(g_)->mdl, QSTR(53425, ""))))
	{
		// setmodel(g, g.mdl);
		QBUILTIN(qb::setmodel, g_, QF(E(g_)->mdl));
	}
	// setsize(g, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, g_, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// g.flags = g.flags | FL_MONSTER | FL_ONGROUND;
	QSETF(g_, fld::flags, 641542, (float)((int)(float)((int)E(g_)->flags | (int)G->FL_MONSTER_) | (int)G->FL_ONGROUND_));
	// g.angles = '0 0 0';
	QSETV3(g_, fld::angles, 641544, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.frame = 0;
	QSETF(g_, fld::frame, 641546, 0.0f);
	// g.solid = SOLID_SLIDEBOX;
	QSETF(g_, fld::solid, 641548, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// g.movetype = MOVETYPE_STEP;
	QSETF(g_, fld::movetype, 641550, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// g.takedamage = DAMAGE_AIM;
	QSETF(g_, fld::takedamage, 641552, G->VR_ATT_DAGGER_);
	// g.nextthink2 = 0;
	QSETF(g_, fld::nextthink2, 641554, 0.0f);
	// g.think2 = SUB_Null;
	QSETI(g_, fld::think2, 641556, G->SUB_Null);
	// setorigin(g, g.origin);
	QBUILTIN(qb::setorigin, g_, E(g_)->origin);
	// g.health = scenario == 0 ? 1 : 100;
	if (scenario == 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 100.0f;
	}
	QSETF(g_, fld::health, 641566, ternary);
	// g.think = SUB_Null;
	QSETI(g_, fld::think, 641568, G->SUB_Null);
	// g.nextthink = -1;
	QSETF(g_, fld::nextthink, 641570, -1.0f);
	// g.th_pain = AD_ShotsPain;
	QSETI(g_, fld::th_pain, 641572, G->AD_ShotsPain);
	// vr_projtest_g = g;
	G->vr_projtest_g = g_;
	// float wait = 0.1;
	wait = 0.100000001f;
	// cvar_set("vr_corpse_nogib", scenario == 2 ? "1" : "0"); // (the push's corpse kept whole: its motion measured)
	if (scenario == 2.0f)
	{
		ternary_77507 = QSTR(54853, "1");
	}
	else
	{
		ternary_77507 = QSTR(53525, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(51768, "vr_corpse_nogib"), ternary_77507);
	// if(scenario == 1 || scenario == 2)
	if ((scenario == 1.0f) || (scenario == 2.0f))
	{
		// T_Damage(g, g, p, g.health + 1); // (a corpse: a ragdoll in a moment)
		qc::T_Damage(g_, g_, p, E(g_)->health + 1.0f);
		// wait = 2.5;
		wait = 2.5f;
		// else if(scenario == 3)
	}
	else if (scenario == 3.0f)
	{
		// self = p;
		G->self = p;
		// float down = (canragdoll(g) && VR_Knockdown_Start(g));
		t0 = QBUILTINF(qb::canragdoll, g_);
		if (t0 != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_Knockdown_Start(g_);
		}
		down = t0 && F(OFS_RETURN);
		// self = os;
		G->self = os;
		// bprint(sprintf("projhit: knocked down %g\n", down));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(70986, "projhit: knocked down %g\n"), down));
		// wait = 1.0;
		wait = 1.0f;
	}
	// entity r = spawn();
	r = QBUILTINI(qb::spawn);
	// r.owner = p;
	QSETI(r, fld::owner, 641617, p);
	// r.weapon = kind;
	QSETF(r, fld::weapon, 641619, kind);
	// r.count = scenario;
	QSETF(r, fld::count, 641621, scenario);
	// r.think = VR_ProjTest_Fire;
	QSETI(r, fld::think, 641623, G->VR_ProjTest_Fire);
	// r.nextthink = time + wait;
	QSETF(r, fld::nextthink, 641626, G->time + wait);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ProjTest_Launch ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ProjTest_Launch (F(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void VR_ProjTest_Way ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ProjTest_Way (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), I(OFS_PARM4));
}
void VR_ProjTest_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_ProjTest_Report ();
	QCPP_DONEG();
}
void VR_ProjTest_Fire ()
{
	float *const qg = qcvm->globals;
	qc::VR_ProjTest_Fire ();
	QCPP_DONEG();
}
void AD_ProjHitTest ()
{
	float *const qg = qcvm->globals;
	qc::AD_ProjHitTest (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
