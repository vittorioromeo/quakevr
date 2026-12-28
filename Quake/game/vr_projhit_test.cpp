// vr_projhit_test.cpp -- the game code of QuakeC's vr_projhit_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/ad_ai.h"
#include "decls/combat.h"
#include "decls/rogue.h"
#include "decls/vr_ad.h"
#include "decls/weapons.h"
#include "gview/vr_projhit_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ProjTest_Launch = 19764;
constexpr int VR_ProjTest_Way = 19765;
constexpr int VR_ProjTest_Report = 19766;
constexpr int VR_ProjTest_Fire = 19767;
constexpr int AD_ProjHitTest = 19768;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm damage {61478}; // "damage"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm limbs_g_moved_2f_gib_g {70984}; // " limbs %g moved %.2f gib %g proj-path %g\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm projhit_kind_g_case_g_no {70985}; // "projhit: kind %g case %g: no clear way to the part: FAIL\n"
constexpr game::StrImm projhit_kind_g_no_such_projectile {70979}; // "projhit: kind %g: no such projectile\n"
constexpr game::StrImm projhit_kind_g_s_case_g {70983}; // "projhit: kind %g (%s) case %g: health %g headless %g"
constexpr game::StrImm projhit_knocked_down_g_nl {70986}; // "projhit: knocked down %g\n"
constexpr game::StrImm vr_corpse_nogib {51768}; // "vr_corpse_nogib"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_projhit_test.qc:24
Ent VR_ProjTest_Launch (Ent self, float xKind, glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Launch);
	float speed, t, ternary, ternary_77510, t0;
	int m;
	glm::vec3 v0;
	// entity m = world;
	m = G->world.ofs ();
	// float speed = 800;
	speed = 800.0f;
	// if(xKind == 5)
	if (xKind == 5.0f)
	{
		// m = HIP_LaunchLaser(from, dir, '0 0 0', 0);
		m = qc::HIP_LaunchLaser (self, from, dir, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f).ofs ();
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
				ternary = qk::ad_CT_PROJ_BOLT1;
			}
			else
			{
				if (xKind == 8.0f)
				{
					ternary_77510 = qk::ad_CT_PROJ_NG;
				}
				else
				{
					ternary_77510 = qk::ad_CT_PROJ_LASER;
				}
				ternary = ternary_77510;
			}
			t = ternary;
			// ad_launch_projectile(from, dir, t, speed);
			qc::ad_launch_projectile (self, from, dir, t, speed);
			// m = ad_newmis;
			m = G->ad_newmis.ofs ();
			// if(xKind == 6)
			if (xKind == 6.0f)
			{
				// m.touch = VR_ADGun_BoltTouch;
				Ent (m).set (&qfields::touch, G->VR_ADGun_BoltTouch);
				// m.vr_adgun_wid = WID_ADCROSSBOW;
				Ent (m).set (&qfields::vr_adgun_wid, 28.0f);
				// m.vr_adgun_dmg = VR_ADGun_Value(WID_ADCROSSBOW, "damage");
				Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (28.0f, qstr::damage));
			}
			// else if(xKind == 7)
		}
		else
		{
			switch (qcpp_case (xKind))
			{
				case 7:
					// ad_launch_plasma(from, dir, ad_CT_MONARMYPLASMA, speed); // (the plasma soldier's dropped rifle's: VR_ADGun_FirePlasma)
					qc::ad_launch_plasma (self, from, dir, qk::ad_CT_MONARMYPLASMA, speed);
					// m = ad_newmis;
					m = G->ad_newmis.ofs ();
					// m.touch = VR_ADGun_PlasmaTouch;
					Ent (m).set (&qfields::touch, G->VR_ADGun_PlasmaTouch);
					// m.vr_adgun_wid = WID_ADPLASMA;
					Ent (m).set (&qfields::vr_adgun_wid, 22.0f);
					// m.vr_adgun_dmg = VR_ADGun_Value(WID_ADPLASMA, "damage");
					Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (22.0f, qstr::damage));
					// m.vr_adgun_splash = 0;
					Ent (m).set (&qfields::vr_adgun_splash, 0.0f);
					// else if(xKind == 9)
					break;
				case 9:
					// m = launch_lava_spike(from, dir);
					m = qc::launch_lava_spike (self, from, dir).ofs ();
					// else if(xKind == 12)
					break;
				case 12:
					// m = launch_plasma(from, dir);
					m = qc::launch_plasma (self, from, dir).ofs ();
					break;
			}
		}
		// if(m == world)
	}
	if (m == G->world.ofs ())
	{
		// bprint(sprintf("projhit: kind %g: no such projectile\n", xKind));
		bi::bprint (bi::sprintf (qstr::projhit_kind_g_no_such_projectile, xKind));
		// return world;
		return G->world;
	}
	// setorigin(m, from);
	bi::setorigin (Ent (m), from);
	// m.velocity = dir * max(speed, vlen(m.velocity));
	v0 = dir * qbi::max_ (speed, qbi::vlen (E (m)->velocity));
	Ent (m).set (&qfields::velocity, v0);
	// m.angles = vectoangles(m.velocity);
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	// return m;
	return Ent (m);
}

// vr_projhit_test.qc:77
float VR_ProjTest_Way (Ent g_, glm::vec3 xAt, float xPart, float xDist, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Way);
	float t1 = F (86936); // (read before written on a path: the VM's slot)
	float elevation, angle, head, limb;
	glm::vec3 trial, flight, v0;
	bool t0;
	// for(float elevation = 0; elevation < 3; elevation++)
	elevation = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(elevation < 3.0f))
			break;
		// for(float angle = 0; angle < 16; angle++)
		angle = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(angle < 16.0f))
				break;
			// makevectors('0 1 0' * angle * 22.5);
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * angle) * 22.5f);
			// vector trial = xAt + normalize(v_forward + '0 0 0.6' * elevation) * xDist;
			v0 = qbi::normalize (G->v_forward + (glm::vec3 (0.0f, 0.0f, 0.600000024f) * elevation)) * xDist;
			trial = xAt + v0;
			// vector flight = normalize(xAt - trial);
			flight = qbi::normalize (xAt - trial);
			// traceline(trial, xAt + flight * 8, MOVE_HITMODEL | MOVE_HITGIBS, p);
			bi::traceline (trial, xAt + (flight * 8.0f), 768.0f, p);
			// if(trace_ent != g || trace_startsolid)
			if ((G->trace_ent != g_) || G->trace_startsolid)
			{
				// continue;
				// float head = VR_Decap_OnHead(g, trace_endpos, flight);
			}
			else
			{
				head = qc::VR_Decap_OnHead (g_, G->trace_endpos, flight);
				// float limb = VR_Limb_At(g, trace_endpos);
				limb = qc::VR_Limb_At (g_, G->trace_endpos);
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
					return 1.0f;
				}
				// }
			}
			angle = angle + 1.0f;
		}
		// }
		elevation = elevation + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_projhit_test.qc:104
void VR_ProjTest_Report (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Report);
	float moved, t0;
	int g_;
	// entity g = vr_projtest_g;
	g_ = G->vr_projtest_g.ofs ();
	// float moved = vlen(limbplace(g, 1, 3) - vr_projtest_mark);
	bi::limbplace (Ent (g_), 1.0f, 3.0f);
	moved = qbi::vlen (QV (OFS_RETURN) - G->vr_projtest_mark);
	// g.health, g.vr_headless));
	bi::bprint (bi::sprintf (qstr::projhit_kind_g_s_case_g,
	                         self->weapon,
	                         self->netname.bits (),
	                         self->count,
	                         E (g_)->health,
	                         E (g_)->vr_headless));
	// bprint(sprintf(" limbs %g moved %.2f gib %g proj-path %g\n", (ragdolllimbs(g, 2) & 2047), moved, g.vr_gib,
	t0 = (float)((int)bi::ragdolllimbs (Ent (g_), 2.0f) & (int)2047.0f);
	// vr_proj_hits - vr_projtest_hits0));
	bi::bprint (
	    bi::sprintf (qstr::limbs_g_moved_2f_gib_g, t0, moved, E (g_)->vr_gib, G->vr_proj_hits - G->vr_projtest_hits0));
	// remove(self);
	bi::remove (self);
	// };
}

// vr_projhit_test.qc:115
void VR_ProjTest_Fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ProjTest_Fire);
	float part, ternary, ternary_77504, ternary_77508, t0;
	int report, p, g_;
	glm::vec3 at, v0;
	// entity report = self, p = self.owner, g = vr_projtest_g;
	report = G->self.ofs ();
	p = E (G->self)->owner.ofs ();
	g_ = G->vr_projtest_g.ofs ();
	// float part = report.count == 0 ? 0 : (report.count == 1 ? 5 : -1);
	if (E (report)->count == 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (E (report)->count == 1.0f)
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
	if (E (report)->count == 0.0f)
	{
		// VR_Decap_HeadZone(g);
		qc::VR_Decap_HeadZone (Ent (g_));
		// makevectors(g.angles);
		bi::makevectors (E (g_)->angles);
		// at = g.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E (g_)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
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
		at = bi::limbplace (Ent (g_), ternary_77508, 3.0f);
		// self = p;
	}
	G->self = Ent (p);
	// if(!VR_ProjTest_Way(g, at, part, 48, p))
	t0 = qc::VR_ProjTest_Way (Ent (g_), at, part, 48.0f, Ent (p));
	if (!QI (t0))
	{
		// bprint(sprintf("projhit: kind %g case %g: no clear way to the part: FAIL\n", report.weapon, report.count));
		bi::bprint (bi::sprintf (qstr::projhit_kind_g_case_g_no, E (report)->weapon, E (report)->count));
		// self = report;
		G->self = Ent (report);
		// remove(report);
		bi::remove (Ent (report));
		// return;
		return;
	}
	// vr_projtest_mark = limbplace(g, 1, 3);
	G->vr_projtest_mark = bi::limbplace (Ent (g_), 1.0f, 3.0f);
	// vr_projtest_hits0 = vr_proj_hits;
	G->vr_projtest_hits0 = G->vr_proj_hits;
	// vr_projtest_m = VR_Test_FireFrom(report.weapon, vr_projtest_from, vr_projtest_dir);
	G->vr_projtest_m = qc::VR_Test_FireFrom (E (report)->weapon, G->vr_projtest_from, G->vr_projtest_dir);
	// report.netname = vr_projtest_m.classname;
	Ent (report).set (&qfields::netname, E (G->vr_projtest_m)->classname);
	// self = report;
	G->self = Ent (report);
	// report.think = VR_ProjTest_Report;
	Ent (report).set (&qfields::think, G->VR_ProjTest_Report);
	// report.nextthink = time + 0.6;
	Ent (report).set (&qfields::nextthink, G->time + 0.600000024f);
	// };
}

// vr_projhit_test.qc:147
void AD_ProjHitTest (float, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ProjHitTest);
	float t1 = F (86936); // (read before written on a path: the VM's slot)
	float kind, scenario, ternary, wait, down, t0;
	int os, g_, ternary_77507, r;
	// float kind = cvar_hget(cvarh_scratch1);
	kind = qbi::cvar_hget (G->cvarh_scratch1);
	// float scenario = cvar_hget(cvarh_scratch2);
	scenario = qbi::cvar_hget (G->cvarh_scratch2);
	// entity os = self;
	os = G->self.ofs ();
	// if(vr_projtest_g != world && !vr_projtest_g.vr_gib && vr_projtest_g.classname == "monster_army")
	t0 = G->vr_projtest_g != G->world;
	if (QI (t0))
	{
		t1 = !E (G->vr_projtest_g)->vr_gib;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (G->vr_projtest_g)->classname, qstr::monster_army);
	}
	if (t0 && t1)
	{
		// VR_Knockdown_RemoveBody(vr_projtest_g); // (the last case's body out of the way)
		qc::VR_Knockdown_RemoveBody (G->vr_projtest_g);
	}
	// self = p;
	G->self = p;
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// entity g = AD_TestSpawn("monster_army", monster_army, p.origin + v_forward * 160 + '0 0 8');
	g_ = qc::AD_TestSpawn (qstr::monster_army,
	                       G->monster_army,
	                       (E (p)->origin + (G->v_forward * 160.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f))
	         .ofs ();
	// self = os;
	G->self = Ent (os);
	// if(g.mdl != "")
	if (QI (QCPP_SNE (E (g_)->mdl, qstr::empty)))
	{
		// setmodel(g, g.mdl);
		bi::setmodel (Ent (g_), E (g_)->mdl);
	}
	// setsize(g, '-16 -16 -24', '16 16 32');
	bi::setsize (Ent (g_), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// g.flags = g.flags | FL_MONSTER | FL_ONGROUND;
	Ent (g_).set (&qfields::flags, (float)((int)(float)((int)E (g_)->flags | (int)qk::FL_MONSTER) | (int)qk::FL_ONGROUND));
	// g.angles = '0 0 0';
	Ent (g_).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.frame = 0;
	Ent (g_).set (&qfields::frame, 0.0f);
	// g.solid = SOLID_SLIDEBOX;
	Ent (g_).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// g.movetype = MOVETYPE_STEP;
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_STEP);
	// g.takedamage = DAMAGE_AIM;
	Ent (g_).set (&qfields::takedamage, qk::DAMAGE_AIM);
	// g.nextthink2 = 0;
	Ent (g_).set (&qfields::nextthink2, 0.0f);
	// g.think2 = SUB_Null;
	Ent (g_).set (&qfields::think2, G->SUB_Null);
	// setorigin(g, g.origin);
	bi::setorigin (Ent (g_), E (g_)->origin);
	// g.health = scenario == 0 ? 1 : 100;
	if (scenario == 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 100.0f;
	}
	Ent (g_).set (&qfields::health, ternary);
	// g.think = SUB_Null;
	Ent (g_).set (&qfields::think, G->SUB_Null);
	// g.nextthink = -1;
	Ent (g_).set (&qfields::nextthink, -1.0f);
	// g.th_pain = AD_ShotsPain;
	Ent (g_).set (&qfields::th_pain, G->AD_ShotsPain);
	// vr_projtest_g = g;
	G->vr_projtest_g = Ent (g_);
	// float wait = 0.1;
	wait = 0.100000001f;
	// cvar_set("vr_corpse_nogib", scenario == 2 ? "1" : "0"); // (the push's corpse kept whole: its motion measured)
	if (scenario == 2.0f)
	{
		ternary_77507 = qstr::n1.id ();
	}
	else
	{
		ternary_77507 = qstr::n0.id ();
	}
	bi::cvar_set (qstr::vr_corpse_nogib, Str (ternary_77507));
	// if(scenario == 1 || scenario == 2)
	if ((scenario == 1.0f) || (scenario == 2.0f))
	{
		// T_Damage(g, g, p, g.health + 1); // (a corpse: a ragdoll in a moment)
		qc::T_Damage (Ent (g_), Ent (g_), p, E (g_)->health + 1.0f);
		// wait = 2.5;
		wait = 2.5f;
		// else if(scenario == 3)
	}
	else if (scenario == 3.0f)
	{
		// self = p;
		G->self = p;
		// float down = (canragdoll(g) && VR_Knockdown_Start(g));
		t0 = bi::canragdoll (Ent (g_));
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Knockdown_Start (Ent (g_));
		}
		down = t0 && F (OFS_RETURN);
		// self = os;
		G->self = Ent (os);
		// bprint(sprintf("projhit: knocked down %g\n", down));
		bi::bprint (bi::sprintf (qstr::projhit_knocked_down_g_nl, down));
		// wait = 1.0;
		wait = 1.0f;
	}
	// entity r = spawn();
	r = bi::spawn ().ofs ();
	// r.owner = p;
	Ent (r).set (&qfields::owner, p);
	// r.weapon = kind;
	Ent (r).set (&qfields::weapon, kind);
	// r.count = scenario;
	Ent (r).set (&qfields::count, scenario);
	// r.think = VR_ProjTest_Fire;
	Ent (r).set (&qfields::think, G->VR_ProjTest_Fire);
	// r.nextthink = time + wait;
	Ent (r).set (&qfields::nextthink, G->time + wait);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ProjTest_Launch ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ProjTest_Launch (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_ProjTest_Way ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ProjTest_Way (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), Ent (I (OFS_PARM4)));
}
void VR_ProjTest_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_ProjTest_Report (game::self ());
	QCPP_DONEG ();
}
void VR_ProjTest_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_ProjTest_Fire ();
	QCPP_DONEG ();
}
void AD_ProjHitTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_ProjHitTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
