// vr_stealth_test.cpp -- the game code of QuakeC's vr_stealth_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_stealth.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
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
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int oldenemy = 469;
constexpr int enemy = 75;
constexpr int stl_state = 732;
constexpr int stl_phase = 733;
constexpr int stl_meter = 734;
constexpr int stl_wary = 753;
constexpr int stl_lit = 768;
constexpr int stl_settle = 752;
constexpr int stl_body = 767;
constexpr int health = 48;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int ideal_yaw = 85;
constexpr int attack_finished = 475;
constexpr int pain_finished = 476;
constexpr int flags = 76;
constexpr int classname = 28;
constexpr int ad_classtype = 3226;
constexpr int stl_notice = 807;
constexpr int think = 44;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int setorigin = 3;
constexpr int anglemod = 283;
constexpr int droptofloor = 30;
constexpr int cvar_set = 49;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int pointcontents = 36;
constexpr int find = 17;
constexpr int findflags = 304;
constexpr int vectoyaw = 12;
constexpr int stealthlight = 276;
constexpr int pvsvisible = 281;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int flashlightbeam = 277;
constexpr int nextent = 41;
constexpr int physicsblast = 117;
} // namespace qb
} // namespace

namespace qc
{

// vr_stealth_test.qc:25
void VR_STT_Report (int xName, float xPass, int xInfo)
{
	QCPP_ENTERF(2233, 1);
	int ternary;
	// if(!xPass)
	if (!QI(xPass))
	{
		// stt_fails = stt_fails + 1;
		G->stt_fails = G->stt_fails + 1.0f;
	}
	// bprint(sprintf("stealthtest: %s %s %s\n", xName, xPass ? "PASS" : "FAIL", xInfo));
	if (xPass != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(55990, "stealthtest: %s %s %s\n"), xName, ternary, xInfo));
	// };
	QCPP_LEAVE(); return;
}

// vr_stealth_test.qc:35
void VR_STT_Reset (float xAway)
{
	QCPP_ENTERF(2234, 30);
	float ternary;
	int m, os, t0;
	// entity m = stt_m;
	m = G->stt_m;
	// m.enemy = m.oldenemy = m.goalentity = m.movetarget = world;
	QSETI(m, fld::movetarget, 174831, G->world);
	QSETI(m, fld::goalentity, 174833, G->world);
	QSETI(m, fld::oldenemy, 174835, G->world);
	QSETI(m, fld::enemy, 174837, G->world);
	// m.stl_state = STL_IDLE;
	QSETF(m, fld::stl_state, 174839, 0.0f);
	// m.stl_phase = 0;
	QSETF(m, fld::stl_phase, 174841, 0.0f);
	// m.stl_meter = 0;
	QSETF(m, fld::stl_meter, 174843, 0.0f);
	// m.stl_wary = 0;
	QSETF(m, fld::stl_wary, 174845, 0.0f);
	// m.stl_lit = 0;
	QSETF(m, fld::stl_lit, 174847, 0.0f);
	// m.stl_settle = 0;
	QSETF(m, fld::stl_settle, 174849, 0.0f);
	// m.stl_body = world;
	QSETI(m, fld::stl_body, 174851, G->world);
	// m.health = 500;
	QSETF(m, fld::health, 174853, 500.0f);
	// m.velocity = '0 0 0';
	QSETV3(m, fld::velocity, 174855, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(m, stt_home);
	QBUILTIN(qb::setorigin, m, G->stt_home);
	// m.angles = '0 1 0' * (xAway ? anglemod(stt_yaw + 180) : stt_yaw);
	if (xAway != 0.0f)
	{
		t0 = QI(QBUILTINF(qb::anglemod, G->stt_yaw + 180.0f));
		ternary = QF(t0);
	}
	else
	{
		ternary = G->stt_yaw;
	}
	QSETV3(m, fld::angles, 174869, glm::vec3(0.0f, 1.0f, 0.0f) * ternary);
	// m.ideal_yaw = m.angles_y;
	QSETF(m, fld::ideal_yaw, 174872, E(m)->angles.y);
	// m.attack_finished = time + 1;
	QSETF(m, fld::attack_finished, 174875, G->time + 1.0f);
	// m.pain_finished = 0;
	QSETF(m, fld::pain_finished, 174877, 0.0f);
	// entity os = self;
	os = G->self;
	// self = m;
	G->self = m;
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// self.flags = self.flags | FL_ONGROUND;
	QSETF(G->self, fld::flags, 174884, (float)((int)E(G->self)->flags | (int)G->FL_ONGROUND_));
	// VR_Stealth_Anim(m, FALSE); // (its stand, paused for good: AD's monsters' too)
	qc::VR_Stealth_Anim(m, G->cVR_OffHand);
	// self = os;
	G->self = os;
	// stt_p.velocity = '0 0 0';
	QSETV3(G->stt_p, fld::velocity, 174890, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(stt_p, stt_phome);
	QBUILTIN(qb::setorigin, G->stt_p, G->stt_phome);
	// sight_entity = world;
	G->sight_entity = G->world;
	// sight_entity_time = -100;
	G->sight_entity_time = -100.0f;
	// VR_AD_StealthTestReset(m); // AD support: AD's own enemy, path and sight relay
	qc::VR_AD_StealthTestReset(m);
	// cvar_set("vr_stealth_light_force", "0");
	QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(53525, "0"));
	// };
	QCPP_LEAVE(); return;
}

// vr_stealth_test.qc:67
void VR_STT_Stage (float xStage)
{
	QCPP_ENTERF(2235, 3);
	// stt_stage = xStage;
	G->stt_stage = xStage;
	// stt_t0 = time;
	G->stt_t0 = G->time;
	// };
	QCPP_LEAVE(); return;
}

// vr_stealth_test.qc:73
void VR_STT_Next (float xStep)
{
	QCPP_ENTERF(2236, 3);
	// stt_step = xStep;
	G->stt_step = xStep;
	// VR_STT_Stage(0);
	qc::VR_STT_Stage(0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_stealth_test.qc:81
float VR_STT_FindWalled ()
{
	QCPP_ENTERF(2237, 4);
	float a;
	glm::vec3 eye, p;
	// vector eye = stt_m.origin + stt_m.view_ofs;
	eye = E(G->stt_m)->origin + E(G->stt_m)->view_ofs;
	// for(float a = 0; a < 360; a = a + 22.5)
	a = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(a < 360.0f)) break;
		// makevectors('0 1 0' * a);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * a);
		// traceline(eye, eye + v_forward * stt_v, TRUE, stt_m);
		QBUILTIN(qb::traceline, eye, eye + (G->v_forward * G->stt_v), G->TRUE_, G->stt_m);
		// if(trace_fraction >= 1 || trace_fraction * stt_v > stt_v - 40)
		if (G->trace_fraction >= 1.0f || (G->trace_fraction * G->stt_v) > (G->stt_v - 40.0f))
		{
			// continue;
			// vector p = eye + v_forward * stt_v;
		}
		else
		{
			p = eye + (G->v_forward * G->stt_v);
			// if(pointcontents(p) != CONTENT_EMPTY)
			QBUILTIN(qb::pointcontents, p);
			if (F(OFS_RETURN) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
			{
				// continue;
				// stt_at = p;
			}
			else
			{
				G->stt_at = p;
				// return TRUE;
				return QRET(G->TRUE_);
				// }
			}
		}
		a = a + 22.5f;
	}
	// return FALSE;
	return QRET(0.0f);
}

// vr_stealth_test.qc:103
void VR_Stealth_TestFrame ()
{
	QCPP_ENTERF(2238, 2);
	float t1 = F(77560); // (read before written on a path: the VM's slot)
	float t8 = F(80715); // (read before written on a path: the VM's slot)
	float ask, nearest, ternary, ternary_77503, t, walled, pvs, adclass, h0, sneak, plain, ternary_77525, d2, b0, b1, b2, b3, b4, b5, b6, b7, nall, l, t0;
	int e, m, p, os, ternary_77508, os6, g_, hide, it, h;
	glm::vec3 open, d0, d, c, hv, bm, v0, v1, v2;
	// float ask = cvar_hget(cvarh_vr_stealth_test);
	ask = qbi::cvar_hget(G->cvarh_vr_stealth_test);
	// if(ask >= 100)
	if (ask >= 100.0f)
	{
		// cvar_set("vr_stealth_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(53252, "vr_stealth_test"), QSTR(53525, "0"));
		// VR_STT2_Start(ask); // (the further scenes: vr_stealth_test2.qc)
		qc::VR_STT2_Start(ask);
		// ask = 0;
		ask = 0.0f;
	}
	// if(stt2_step)
	if (G->stt2_step != 0.0f)
	{
		// VR_STT2_Frame();
		qc::VR_STT2_Frame();
	}
	// if(ask > 0)
	if (ask > 0.0f)
	{
		// cvar_set("vr_stealth_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(53252, "vr_stealth_test"), QSTR(53525, "0"));
		// stt_p = VR_Player();
		G->stt_p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// stt_m = world;
		G->stt_m = G->world;
		// float nearest = 1000;
		nearest = 1000.0f;
		// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
		e = QBUILTINI(qb::findflags, G->world, fld::flags, G->FL_MONSTER_);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!e) break;
			// if(e.health > 0 && vlen(e.origin - stt_p.origin) < nearest)
			t0 = E(e)->health > 0.0f;
			if (QI(t0))
			{
				t1 = qbi::vlen(E(e)->origin - E(G->stt_p)->origin) < nearest;
			}
			if (t0 && t1)
			{
				// nearest = vlen(e.origin - stt_p.origin);
				nearest = qbi::vlen(E(e)->origin - E(G->stt_p)->origin);
				// stt_m = e;
				G->stt_m = e;
			}
			// }
			e = QBUILTINI(qb::findflags, e, fld::flags, G->FL_MONSTER_);
		}
		// if(stt_m == world)
		if (G->stt_m == G->world)
		{
			// bprint("stealthtest: no monster near\n");
			QBUILTIN(qb::bprint, QSTR(56347, "stealthtest: no monster near\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// stt_home = stt_m.origin;
		G->stt_home = E(G->stt_m)->origin;
		// stt_phome = stt_p.origin;
		G->stt_phome = E(G->stt_p)->origin;
		// stt_yaw = vectoyaw(stt_p.origin - stt_m.origin);
		G->stt_yaw = QBUILTINF(qb::vectoyaw, E(G->stt_p)->origin - E(G->stt_m)->origin);
		// stt_fails = 0;
		G->stt_fails = 0.0f;
		// stt_p.origin, nearest, stealthlight(stt_p.origin)));
		QBUILTIN(qb::stealthlight, E(G->stt_p)->origin);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56348, "stealthtest: %s at %v, player at %v (%.0f units), light ther..."), QF(E(G->stt_m)->classname), E(G->stt_m)->origin, E(G->stt_p)->origin, nearest, F(OFS_RETURN)));
		// VR_STT_Next(ask == 2 ? 60 : (ask >= 3 ? ask - 2 : 1));
		if (ask == 2.0f)
		{
			ternary = 60.0f;
		}
		else
		{
			if (ask >= 3.0f)
			{
				ternary_77503 = ask - 2.0f;
			}
			else
			{
				ternary_77503 = 1.0f;
			}
			ternary = ternary_77503;
		}
		qc::VR_STT_Next(ternary);
	}
	// if(!stt_step || stt_m == world)
	t1 = G->stt_m == G->world;
	if ((!G->stt_step) || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity m = stt_m;
	m = G->stt_m;
	// entity p = stt_p;
	p = G->stt_p;
	// float t = time - stt_t0;
	t = G->time - G->stt_t0;
	// entity os = self;
	os = G->self;
	// if(stt_step == 1)
	if (G->stt_step == 1.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(FALSE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->cVR_OffHand);
			qc::VR_STT_Stage(1.0f);
			QCPP_LEAVE(); return;
		}
		// if(t < 4) { return; }
		if (t < 4.0f)
		{
			QCPP_LEAVE(); return;
		}
		// VR_STT_Report("dark_in_front", m.enemy == world && m.stl_meter == 0, sprintf("enemy %s meter %.2f state %g", m.enemy.classname, m.stl_meter, m.stl_state));
		t0 = E(m)->enemy == G->world;
		if (QI(t0))
		{
			t1 = E(m)->stl_meter == 0.0f;
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(56350, "enemy %s meter %.2f state %g"), QF(E(E(m)->enemy)->classname), E(m)->stl_meter, E(m)->stl_state);
		qc::VR_STT_Report(QSTR(56349, "dark_in_front"), t0, QI(F(OFS_RETURN)));
		// VR_STT_Next(2);
		qc::VR_STT_Next(2.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 2)
	if (G->stt_step == 2.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(FALSE); cvar_set("vr_stealth_light_force", "128"); VR_STT_Stage(1); stt_v = -1; return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->cVR_OffHand);
			QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(56062, "128"));
			qc::VR_STT_Stage(1.0f);
			G->stt_v = -1.0f;
			QCPP_LEAVE(); return;
		}
		// if(m.enemy == p && stt_v < 0) { stt_v = t; }
		if ((E(m)->enemy == p) && (G->stt_v < 0.0f))
		{
			G->stt_v = t;
		}
		// if(t < 4) { return; }
		if (t < 4.0f)
		{
			QCPP_LEAVE(); return;
		}
		// VR_STT_Report("lit_in_front", m.enemy == p, sprintf("hostile after %.2f s", stt_v));
		t0 = E(m)->enemy == p;
		QBUILTIN(qb::sprintf, QSTR(56352, "hostile after %.2f s"), G->stt_v);
		qc::VR_STT_Report(QSTR(56351, "lit_in_front"), t0, QI(F(OFS_RETURN)));
		// VR_STT_Next(3);
		qc::VR_STT_Next(3.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 3)
	if (G->stt_step == 3.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(FALSE); cvar_set("vr_stealth_light_force", "45"); VR_STT_Stage(1); stt_v = -1; return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->cVR_OffHand);
			QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(56353, "45"));
			qc::VR_STT_Stage(1.0f);
			G->stt_v = -1.0f;
			QCPP_LEAVE(); return;
		}
		// if(m.stl_state == STL_ALERT && stt_v < 0) { stt_v = t; }
		if ((E(m)->stl_state == G->TRUE_) && (G->stt_v < 0.0f))
		{
			G->stt_v = t;
		}
		// if(t < 6) { return; }
		if (t < 6.0f)
		{
			QCPP_LEAVE(); return;
		}
		// VR_STT_Report("half_lit_glimpse", stt_v >= 0, sprintf("alert after %.2f s, then %s (meter %.2f)", stt_v, m.enemy == p ? "hostile" : "not hostile", m.stl_meter))
		t0 = G->stt_v >= 0.0f;
		if (E(m)->enemy == p)
		{
			ternary_77508 = QSTR(55958, "hostile");
		}
		else
		{
			ternary_77508 = QSTR(56356, "not hostile");
		}
		QBUILTIN(qb::sprintf, QSTR(56355, "alert after %.2f s, then %s (meter %.2f)"), G->stt_v, ternary_77508, E(m)->stl_meter);
		qc::VR_STT_Report(QSTR(56354, "half_lit_glimpse"), t0, QI(F(OFS_RETURN)));
		// VR_STT_Next(4);
		qc::VR_STT_Next(4.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 4)
	if (G->stt_step == 4.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->TRUE_);
			qc::VR_STT_Stage(1.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 0.5) { VR_Stealth_Noise(p.origin, cvar_hget(cvarh_vr_stealth_noise_run), p, STL_N_STEP); VR_STT_Stage(2); return; }
		if ((G->stt_stage == 1.0f) && (t > 0.5f))
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_stealth_noise_run);
			qc::VR_Stealth_Noise(E(p)->origin, F(OFS_RETURN), p, G->TRUE_);
			qc::VR_STT_Stage(2.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && t > 1)
		if ((G->stt_stage == 2.0f) && (t > 1.0f))
		{
			// VR_STT_Report("run_noise_behind", m.enemy == p, sprintf("enemy %s", m.enemy.classname));
			t0 = E(m)->enemy == p;
			QBUILTIN(qb::sprintf, QSTR(56358, "enemy %s"), QF(E(E(m)->enemy)->classname));
			qc::VR_STT_Report(QSTR(56357, "run_noise_behind"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Next(5);
			qc::VR_STT_Next(5.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 5)
	if (G->stt_step == 5.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// stt_v = 300;
			G->stt_v = 300.0f;
			// if(!VR_STT_FindWalled()) { VR_STT_Report("noise_wall", FALSE, "no walled point found"); VR_STT_Next(6); return; }
			t0 = qc::VR_STT_FindWalled();
			if (!QI(t0))
			{
				qc::VR_STT_Report(QSTR(56359, "noise_wall"), G->cVR_OffHand, QSTR(56360, "no walled point found"));
				qc::VR_STT_Next(6.0f);
				QCPP_LEAVE(); return;
			}
			// VR_Stealth_Noise(stt_at, 400, world, STL_N_PROP);
			qc::VR_Stealth_Noise(G->stt_at, 400.0f, G->world, G->VR_ATT_DAGGER_);
			// VR_STT_Stage(1);
			qc::VR_STT_Stage(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 1)
		if ((G->stt_stage == 1.0f) && (t > 1.0f))
		{
			// float walled = m.stl_state;
			walled = E(m)->stl_state;
			// float pvs = pvsvisible(m.origin + m.view_ofs, stt_at);
			pvs = QBUILTINF(qb::pvsvisible, E(m)->origin + E(m)->view_ofs, G->stt_at);
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// vector open = m.origin + m.view_ofs + v_forward * 300;
			v0 = E(m)->origin + E(m)->view_ofs;
			open = v0 + (G->v_forward * 300.0f);
			// traceline(m.origin + m.view_ofs, open, TRUE, m);
			QBUILTIN(qb::traceline, E(m)->origin + E(m)->view_ofs, open, G->TRUE_, m);
			// stt_at = trace_endpos;
			G->stt_at = G->trace_endpos;
			// VR_Stealth_Noise(stt_at, 400, world, STL_N_PROP);
			qc::VR_Stealth_Noise(G->stt_at, 400.0f, G->world, G->VR_ATT_DAGGER_);
			// stt_n = walled;
			G->stt_n = walled;
			// stt_v = pvs;
			G->stt_v = pvs;
			// VR_STT_Stage(2);
			qc::VR_STT_Stage(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && t > 1)
		t1 = t > 1.0f;
		if ((G->stt_stage == 2.0f) && t1)
		{
			// VR_STT_Report("noise_wall", stt_n == STL_IDLE && m.stl_state == STL_ALERT, sprintf("behind the wall: state %g (pvs %g); in the open (%.0f units): state %g",
			t0 = G->stt_n == G->cVR_OffHand;
			if (QI(t0))
			{
				t1 = E(m)->stl_state == G->TRUE_;
			}
			t0 = t0 && t1;
			// stt_n, stt_v, vlen(stt_at - m.origin), m.stl_state));
			F(OFS_RETURN) = qbi::vlen(G->stt_at - E(m)->origin);
			QBUILTIN(qb::sprintf, QSTR(56361, "behind the wall: state %g (pvs %g); in the open (%.0f units)..."), G->stt_n, G->stt_v, F(OFS_RETURN), E(m)->stl_state);
			qc::VR_STT_Report(QSTR(56359, "noise_wall"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Next(6);
			qc::VR_STT_Next(6.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 6)
	if (G->stt_step == 6.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); cvar_set("vr_stealth_contact", "0"); VR_STT_Stage(10); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->TRUE_);
			QBUILTIN(qb::cvar_set, QSTR(53209, "vr_stealth_contact"), QSTR(53525, "0"));
			qc::VR_STT_Stage(10.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 10 && t > 0.3)
		if ((G->stt_stage == 10.0f) && (t > 0.300000012f))
		{
			// vector d0 = normalize(stt_phome - m.origin);
			d0 = qbi::normalize(G->stt_phome - E(m)->origin);
			// d0_z = 0;
			d0.z = 0.0f;
			// setorigin(p, m.origin + normalize(d0) * (m.maxs_x - p.mins_x + 2) + '0 0 1' * (p.origin_z - m.origin_z));
			v0 = E(m)->origin;
			QSETV(OFS_RETURN, qbi::normalize(d0));
			v0 = v0 + (QV(OFS_RETURN) * ((E(m)->maxs.x - E(p)->mins.x) + 2.0f));
			QBUILTIN(qb::setorigin, p, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(p)->origin.z - E(m)->origin.z)));
			// VR_STT_Stage(11);
			qc::VR_STT_Stage(11.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 11 && t > 0.5)
		if ((G->stt_stage == 11.0f) && (t > 0.5f))
		{
			// VR_STT_Report("touch unnoticed (contact off)", m.enemy != p, sprintf("enemy %s", m.enemy.classname));
			t0 = E(m)->enemy != p;
			QBUILTIN(qb::sprintf, QSTR(56358, "enemy %s"), QF(E(E(m)->enemy)->classname));
			qc::VR_STT_Report(QSTR(56362, "touch unnoticed (contact off)"), t0, QI(F(OFS_RETURN)));
			// entity os6 = self;
			os6 = G->self;
			// self = p;
			G->self = p;
			// VR_FoeGrab_Taken(m, cVR_MainHand, 0);
			qc::VR_FoeGrab_Taken(m, G->TRUE_, 0.0f);
			// self = os6;
			G->self = os6;
			// VR_STT_Stage(12);
			qc::VR_STT_Stage(12.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 12 && t > 0.2)
		if ((G->stt_stage == 12.0f) && (t > 0.200000003f))
		{
			// VR_STT_Report("grabbed: spotted (contact off)", m.enemy == p, sprintf("enemy %s", m.enemy.classname));
			t0 = E(m)->enemy == p;
			QBUILTIN(qb::sprintf, QSTR(56358, "enemy %s"), QF(E(E(m)->enemy)->classname));
			qc::VR_STT_Report(QSTR(56363, "grabbed: spotted (contact off)"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Reset(TRUE);
			qc::VR_STT_Reset(G->TRUE_);
			// cvar_set("vr_stealth_contact", "1");
			QBUILTIN(qb::cvar_set, QSTR(53209, "vr_stealth_contact"), QSTR(54853, "1"));
			// VR_STT_Stage(1);
			qc::VR_STT_Stage(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 0.3)
		if ((G->stt_stage == 1.0f) && (t > 0.300000012f))
		{
			// vector d = normalize(stt_phome - m.origin);
			d = qbi::normalize(G->stt_phome - E(m)->origin);
			// d_z = 0;
			d.z = 0.0f;
			// setorigin(p, m.origin + normalize(d) * (m.maxs_x - p.mins_x + 2) + '0 0 1' * (p.origin_z - m.origin_z));
			v0 = E(m)->origin;
			QSETV(OFS_RETURN, qbi::normalize(d));
			v0 = v0 + (QV(OFS_RETURN) * ((E(m)->maxs.x - E(p)->mins.x) + 2.0f));
			QBUILTIN(qb::setorigin, p, v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(p)->origin.z - E(m)->origin.z)));
			// VR_STT_Stage(2);
			qc::VR_STT_Stage(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && t > 0.5)
		if ((G->stt_stage == 2.0f) && (t > 0.5f))
		{
			// VR_STT_Report("touch (contact on)", m.enemy == p, sprintf("enemy %s, %.0f units apart", m.enemy.classname, vlen(p.origin - m.origin)));
			t0 = E(m)->enemy == p;
			t1 = QF(E(m)->enemy);
			F(OFS_RETURN) = qbi::vlen(E(p)->origin - E(m)->origin);
			QBUILTIN(qb::sprintf, QSTR(56365, "enemy %s, %.0f units apart"), QF(E(QI(t1))->classname), F(OFS_RETURN));
			qc::VR_STT_Report(QSTR(56364, "touch (contact on)"), t0, QI(F(OFS_RETURN)));
			// cvar_set("vr_stealth_contact", "0");
			QBUILTIN(qb::cvar_set, QSTR(53209, "vr_stealth_contact"), QSTR(53525, "0"));
			// VR_STT_Next(7);
			qc::VR_STT_Next(7.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 7)
	if (G->stt_step == 7.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->TRUE_);
			qc::VR_STT_Stage(1.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 0.3)
		if ((G->stt_stage == 1.0f) && (t > 0.300000012f))
		{
			// self = m;
			G->self = m;
			// activator = p;
			G->activator = p;
			// if(VR_Stealth_AD(m))
			t0 = qc::VR_Stealth_AD(m) != 0.0f;
			if (QI(t0))
			{
				// float adclass = p.ad_classtype;
				adclass = E(p)->ad_classtype;
				// p.ad_classtype = ad_CT_PLAYER;
				QSETF(p, fld::ad_classtype, 175439, G->AID_PLASMA_);
				// VR_AD_StealthTestUse();
				qc::VR_AD_StealthTestUse();
				// p.ad_classtype = adclass;
				QSETF(p, fld::ad_classtype, 175442, adclass);
				// else
				// monster_use();
			}
			else
			{
				qc::monster_use();
				// self = os;
			}
			G->self = os;
			// VR_STT_Stage(2);
			qc::VR_STT_Stage(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && t > 0.4)
		if ((G->stt_stage == 2.0f) && (t > 0.400000006f))
		{
			// VR_STT_Report("map_trigger_wakes", m.enemy == p, sprintf("enemy %s", m.enemy.classname));
			t0 = E(m)->enemy == p;
			QBUILTIN(qb::sprintf, QSTR(56358, "enemy %s"), QF(E(E(m)->enemy)->classname));
			qc::VR_STT_Report(QSTR(56366, "map_trigger_wakes"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Next(8);
			qc::VR_STT_Next(8.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 8)
	if (G->stt_step == 8.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->TRUE_);
			qc::VR_STT_Stage(1.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 0.3)
		t1 = t > 0.300000012f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			// float h0 = m.health;
			h0 = E(m)->health;
			// T_Damage(m, p, p, 20);
			qc::T_Damage(m, p, p, 20.0f);
			// float sneak = h0 - m.health;
			sneak = h0 - E(m)->health;
			// h0 = m.health;
			h0 = E(m)->health;
			// T_Damage(m, p, p, 20);
			qc::T_Damage(m, p, p, 20.0f);
			// float plain = h0 - m.health;
			plain = h0 - E(m)->health;
			// VR_STT_Report("sneak_attack", plain > 0 && fabs(sneak / plain - cvar_hget(cvarh_vr_stealth_sneak)) < 0.06,
			t0 = plain > 0.0f;
			if (QI(t0))
			{
				t1 = sneak / plain;
				t1 = qbi::fabs(t1 - qbi::cvar_hget(G->cvarh_vr_stealth_sneak)) < 0.0599999987f;
			}
			t0 = t0 && t1;
			// sprintf("sneak %g, then %g (x%.2f)", sneak, plain, plain > 0 ? sneak / plain : 0));
			if (plain > 0.0f)
			{
				ternary_77525 = sneak / plain;
			}
			else
			{
				ternary_77525 = 0.0f;
			}
			QBUILTIN(qb::sprintf, QSTR(56368, "sneak %g, then %g (x%.2f)"), sneak, plain, ternary_77525);
			qc::VR_STT_Report(QSTR(56367, "sneak_attack"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Next(9);
			qc::VR_STT_Next(9.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 9)
	if (G->stt_step == 9.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->TRUE_);
			qc::VR_STT_Stage(1.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 0.3)
		t1 = t > 0.300000012f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			// makevectors('0 1 0' * stt_yaw);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// vector c = (m.absmin + m.absmax) * 0.5;
			c = (E(m)->absmin + E(m)->absmax) * 0.5f;
			// VR_Stealth_Graze(c - v_right * 250 - v_forward * 2000, c - v_right * 250 + v_forward * 600, p, world);
			v0 = (c - (G->v_right * 250.0f)) - (G->v_forward * 2000.0f);
			qc::VR_Stealth_Graze(v0, (c - (G->v_right * 250.0f)) + (G->v_forward * 600.0f), p, G->world);
			// stt_n = m.stl_state;
			G->stt_n = E(m)->stl_state;
			// VR_Stealth_Graze(c - v_right * 40 - v_forward * 2000, c - v_right * 40 + v_forward * 600, p, world);
			v0 = (c - (G->v_right * 40.0f)) - (G->v_forward * 2000.0f);
			qc::VR_Stealth_Graze(v0, (c - (G->v_right * 40.0f)) + (G->v_forward * 600.0f), p, G->world);
			// VR_STT_Report("graze", stt_n == STL_IDLE && m.stl_state == STL_ALERT, sprintf("250 units off: state %g; 40 off: state %g", stt_n, m.stl_state));
			t0 = G->stt_n == G->cVR_OffHand;
			if (QI(t0))
			{
				t1 = E(m)->stl_state == G->TRUE_;
			}
			t0 = t0 && t1;
			QBUILTIN(qb::sprintf, QSTR(56370, "250 units off: state %g; 40 off: state %g"), G->stt_n, E(m)->stl_state);
			qc::VR_STT_Report(QSTR(56369, "graze"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Next(10);
			qc::VR_STT_Next(10.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 10)
	if (G->stt_step == 10.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// entity g = spawn();
			g_ = QBUILTINI(qb::spawn);
			// setmodel(g, "progs/gib1.mdl");
			QBUILTIN(qb::setmodel, g_, QSTR(53702, "progs/gib1.mdl"));
			// setsize(g, '-4 -4 -4', '4 4 4');
			QBUILTIN(qb::setsize, g_, glm::vec3(-4.0f, -4.0f, -4.0f), glm::vec3(4.0f, 4.0f, 4.0f));
			// traceline(m.origin, m.origin + v_forward * 120, TRUE, m);
			QBUILTIN(qb::traceline, E(m)->origin, E(m)->origin + (G->v_forward * 120.0f), G->TRUE_, m);
			// setorigin(g, trace_endpos - v_forward * 16);
			QBUILTIN(qb::setorigin, g_, G->trace_endpos - (G->v_forward * 16.0f));
			// g.stl_notice = STL_NOTICE_BODY;
			QSETF(g_, fld::stl_notice, 175614, G->TRUE_);
			// stt_gib = g;
			G->stt_gib = g_;
			// g.think = SUB_Remove;
			QSETI(g_, fld::think, 175617, G->SUB_Remove);
			// g.nextthink = time + 20;
			QSETF(g_, fld::nextthink, 175620, G->time + 20.0f);
			// stt_at = g.origin;
			G->stt_at = E(g_)->origin;
			// VR_STT_Stage(1);
			qc::VR_STT_Stage(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(t < 1.5) { return; }
		if (t < 1.5f)
		{
			QCPP_LEAVE(); return;
		}
		// VR_STT_Report("body_seen", m.stl_state == STL_ALERT, sprintf("state %g phase %g point %v (gib at %v)", m.stl_state, m.stl_phase, m.stl_point, stt_at));
		t0 = E(m)->stl_state == G->TRUE_;
		QBUILTIN(qb::sprintf, QSTR(56378, "state %g phase %g point %v (gib at %v)"), E(m)->stl_state, E(m)->stl_phase, E(m)->stl_point, G->stt_at);
		qc::VR_STT_Report(QSTR(56377, "body_seen"), t0, QI(F(OFS_RETURN)));
		// remove(stt_gib);
		QBUILTIN(qb::remove, G->stt_gib);
		// VR_STT_Next(11);
		qc::VR_STT_Next(11.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 11)
	if (G->stt_step == 11.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(TRUE);
			qc::VR_STT_Reset(G->TRUE_);
			// VR_Stealth_Alert(m, stt_phome + '0 0 0', STL_A_GRAZE, 2, FALSE);
			qc::VR_Stealth_Alert(m, G->stt_phome + glm::vec3(0.0f, 0.0f, 0.0f), G->IID_WETSUIT_, 2.0f, G->cVR_OffHand);
			// stt_n = m.stl_state;
			G->stt_n = E(m)->stl_state;
			// cvar_set("vr_ai_enhanced", "0");
			QBUILTIN(qb::cvar_set, QSTR(51540, "vr_ai_enhanced"), QSTR(53525, "0"));
			// VR_STT_Stage(1);
			qc::VR_STT_Stage(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 0.2)
		if ((G->stt_stage == 1.0f) && (t > 0.200000003f))
		{
			// stt_v = m.stl_state;
			G->stt_v = E(m)->stl_state;
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// VR_STT_Stage(2);
			qc::VR_STT_Stage(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && t > 2)
		if ((G->stt_stage == 2.0f) && (t > 2.0f))
		{
			// stt_at_x = m.enemy == p;
			G->stt_at.x = E(m)->enemy == p;
			// cvar_set("vr_ai_enhanced", "1");
			QBUILTIN(qb::cvar_set, QSTR(51540, "vr_ai_enhanced"), QSTR(54853, "1"));
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// VR_STT_Stage(3);
			qc::VR_STT_Stage(3.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 3 && t > 3)
		if ((G->stt_stage == 3.0f) && (t > 3.0f))
		{
			// VR_STT_Report("umbrella_switch", stt_n == STL_ALERT && stt_v == STL_IDLE && stt_at_x && m.enemy == world,
			t1 = G->stt_v == G->cVR_OffHand;
			t0 = ((G->stt_n == G->TRUE_) && t1) && G->stt_at.x;
			if (QI(t0))
			{
				t1 = E(m)->enemy == G->world;
			}
			t0 = t0 && t1;
			// sprintf("alert %g -> off: %g; off, dark, in front: hostile %g; on again: enemy %s", stt_n, stt_v, stt_at_x, m.enemy.classname));
			QBUILTIN(qb::sprintf, QSTR(56380, "alert %g -> off: %g; off, dark, in front: hostile %g; on aga..."), G->stt_n, G->stt_v, G->stt_at.x, QF(E(E(m)->enemy)->classname));
			qc::VR_STT_Report(QSTR(56379, "umbrella_switch"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Next(12);
			qc::VR_STT_Next(12.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 12)
	if (G->stt_step == 12.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// traceline(m.origin, m.origin - v_forward * 250, TRUE, m);
			QBUILTIN(qb::traceline, E(m)->origin, E(m)->origin - (G->v_forward * 250.0f), G->TRUE_, m);
			// stt_at = trace_endpos + v_forward * 24;
			G->stt_at = G->trace_endpos + (G->v_forward * 24.0f);
			// stt_v = 9999;
			G->stt_v = 9999.0f;
			// stt_n = 0;
			G->stt_n = 0.0f;
			// VR_Stealth_Alert(m, stt_at, STL_N_PROP, 1, FALSE);
			qc::VR_Stealth_Alert(m, G->stt_at, G->VR_ATT_DAGGER_, 1.0f, G->cVR_OffHand);
			// VR_STT_Stage(1);
			qc::VR_STT_Stage(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// float d2 = vlen(m.origin - stt_at);
		d2 = qbi::vlen(E(m)->origin - G->stt_at);
		// if(stt_stage == 1)
		if (G->stt_stage == 1.0f)
		{
			// if(cvar_hget(cvarh_vr_stealth_debug) && time >= stt_n) { stt_n = time + 0.5; bprint(sprintf("stealthtest: t %.1f phase %g at %v yaw %.0f ideal %.0f goal %s flag
			t0 = qbi::cvar_hget(G->cvarh_vr_stealth_debug);
			t1 = G->time >= G->stt_n;
			if (t0 && t1)
			{
				G->stt_n = G->time + 0.5f;
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56381, "stealthtest: t %.1f phase %g at %v yaw %.0f ideal %.0f goal ..."), t, E(m)->stl_phase, E(m)->origin, E(m)->angles.y, E(m)->ideal_yaw, QF(E(E(m)->goalentity)->classname), E(m)->flags));
			}
			// stt_v = min(stt_v, d2);
			G->stt_v = qbi::min_(G->stt_v, d2);
			// if(m.stl_phase == STL_RETURN || m.stl_state == STL_IDLE) { stt_n = t; VR_STT_Stage(2); }
			if (E(m)->stl_phase == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || E(m)->stl_state == G->cVR_OffHand)
			{
				G->stt_n = t;
				qc::VR_STT_Stage(2.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(t > 20) { VR_STT_Report("investigate", FALSE, sprintf("stuck in phase %g, nearest %.0f of %.0f", m.stl_phase, stt_v, vlen(stt_home - stt_at))); VR_STT_N
			if (t > 20.0f)
			{
				F(OFS_RETURN) = qbi::vlen(G->stt_home - G->stt_at);
				QBUILTIN(qb::sprintf, QSTR(56382, "stuck in phase %g, nearest %.0f of %.0f"), E(m)->stl_phase, G->stt_v, F(OFS_RETURN));
				qc::VR_STT_Report(QSTR(56309, "investigate"), G->cVR_OffHand, QI(F(OFS_RETURN)));
				qc::VR_STT_Next(13.0f);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && time >= stt_tick && m.stl_state != STL_IDLE)
		t1 = G->time >= G->stt_tick;
		t0 = (G->stt_stage == 2.0f) && t1;
		if (QI(t0))
		{
			t1 = E(m)->stl_state != G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// stt_tick = time + 2;
			G->stt_tick = G->time + 2.0f;
			// m.origin, vlen(m.origin - stt_home), m.goalentity.classname, m.goalentity.origin));
			F(OFS_RETURN) = qbi::vlen(E(m)->origin - G->stt_home);
			t1 = QF(E(m)->goalentity);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56383, "stealthtest: returning t %.0f phase %g at %v, %.0f from its ..."), t, E(m)->stl_phase, E(m)->origin, F(OFS_RETURN), QF(E(E(m)->goalentity)->classname), E(QI(t1))->origin));
		}
		// if(stt_stage == 2 && (m.stl_state == STL_IDLE || t > 40))
		t0 = G->stt_stage == 2.0f;
		if (QI(t0))
		{
			t1 = (E(m)->stl_state == G->cVR_OffHand) || (t > 40.0f);
		}
		if (t0 && t1)
		{
			// VR_STT_Report("investigate", stt_v < 90 && m.stl_state == STL_IDLE && vlen(m.origin - stt_home) < 40,
			t0 = G->stt_v < 90.0f;
			if (QI(t0))
			{
				t1 = E(m)->stl_state == G->cVR_OffHand;
			}
			t0 = (t0 && t1) && qbi::vlen(E(m)->origin - G->stt_home) < 40.0f;
			// stt_v, vlen(stt_home - stt_at), stt_n, vlen(m.origin - stt_home), m.stl_state));
			t1 = qbi::vlen(G->stt_home - G->stt_at);
			F(OFS_RETURN) = qbi::vlen(E(m)->origin - G->stt_home);
			QBUILTIN(qb::sprintf, QSTR(56384, "came within %.0f of the point (%.0f away), searched until %...."), G->stt_v, t1, G->stt_n, F(OFS_RETURN), E(m)->stl_state);
			qc::VR_STT_Report(QSTR(56309, "investigate"), t0, QI(F(OFS_RETURN)));
			// VR_STT_Next(13);
			qc::VR_STT_Next(13.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 13)
	if (G->stt_step == 13.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// cvar_set("vr_stealth_lose_time", "6");
			QBUILTIN(qb::cvar_set, QSTR(53224, "vr_stealth_lose_time"), QSTR(56385, "6"));
			// cvar_set("vr_stealth_lose_far", "0");
			QBUILTIN(qb::cvar_set, QSTR(53223, "vr_stealth_lose_far"), QSTR(53525, "0"));
			// cvar_set("vr_stealth_chase_trail", "0");
			QBUILTIN(qb::cvar_set, QSTR(53208, "vr_stealth_chase_trail"), QSTR(53525, "0"));
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// self = m;
			G->self = m;
			// self.enemy = p;
			QSETI(G->self, fld::enemy, 175881, p);
			// VR_Stealth_Found(); // (AD's FoundTarget for AD's monsters)
			qc::VR_Stealth_Found();
			// self = os;
			G->self = os;
			// VR_STT_Stage(1);
			qc::VR_STT_Stage(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 0.5)
		if ((G->stt_stage == 1.0f) && (t > 0.5f))
		{
			// entity hide = world;
			hide = G->world;
			// for(entity it = findflags(world, flags, FL_ITEM); it; it = findflags(it, flags, FL_ITEM))
			it = QBUILTINI(qb::findflags, G->world, fld::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
			for (;;)
			{
				QCPP_LOOP(1);
				if (!it) break;
				// traceline(m.origin + m.view_ofs, it.origin + '0 0 24', TRUE, m);
				v0 = E(m)->origin + E(m)->view_ofs;
				QBUILTIN(qb::traceline, v0, E(it)->origin + glm::vec3(0.0f, 0.0f, 24.0f), G->TRUE_, m);
				// if(vlen(it.origin - m.origin) > 800 && trace_fraction < 1)
				t0 = qbi::vlen(E(it)->origin - E(m)->origin) > 800.0f;
				if (t0 && (G->trace_fraction < 1.0f))
				{
					// hide = it;
					hide = it;
					// break;
					break;
				}
				// }
				it = QBUILTINI(qb::findflags, it, fld::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
			}
			// if(!hide) { VR_STT_Report("lose_him", FALSE, "no hiding place found"); VR_STT_Next(14); return; }
			if (!hide)
			{
				qc::VR_STT_Report(QSTR(56386, "lose_him"), G->cVR_OffHand, QSTR(56387, "no hiding place found"));
				qc::VR_STT_Next(14.0f);
				QCPP_LEAVE(); return;
			}
			// setorigin(p, hide.origin + '0 0 24');
			QBUILTIN(qb::setorigin, p, E(hide)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
			// VR_STT_Stage(2);
			qc::VR_STT_Stage(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && t > 7.5)
		t1 = t > 7.5f;
		if ((G->stt_stage == 2.0f) && t1)
		{
			// VR_STT_Report("lose_him", m.enemy == world && m.stl_state == STL_ALERT && vlen(m.stl_point - stt_phome) < 80,
			t0 = E(m)->enemy == G->world;
			if (QI(t0))
			{
				t1 = E(m)->stl_state == G->TRUE_;
			}
			t0 = (t0 && t1) && qbi::vlen(E(m)->stl_point - G->stt_phome) < 80.0f;
			// sprintf("enemy %s, state %g, looking %.0f from where it saw him last", m.enemy.classname, m.stl_state, vlen(m.stl_point - stt_phome)));
			t1 = QF(E(m)->enemy);
			F(OFS_RETURN) = qbi::vlen(E(m)->stl_point - G->stt_phome);
			QBUILTIN(qb::sprintf, QSTR(56389, "enemy %s, state %g, looking %.0f from where it saw him last"), QF(E(QI(t1))->classname), E(m)->stl_state, F(OFS_RETURN));
			qc::VR_STT_Report(QSTR(56386, "lose_him"), t0, QI(F(OFS_RETURN)));
			// cvar_set("vr_stealth_lose_time", "20");
			QBUILTIN(qb::cvar_set, QSTR(53224, "vr_stealth_lose_time"), QSTR(56126, "20"));
			// cvar_set("vr_stealth_lose_far", "1500");
			QBUILTIN(qb::cvar_set, QSTR(53223, "vr_stealth_lose_far"), QSTR(56127, "1500"));
			// cvar_set("vr_stealth_chase_trail", "1");
			QBUILTIN(qb::cvar_set, QSTR(53208, "vr_stealth_chase_trail"), QSTR(54853, "1"));
			// VR_STT_Next(14);
			qc::VR_STT_Next(14.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 14)
	if (G->stt_step == 14.0f)
	{
		// VR_STT_Reset(FALSE);
		qc::VR_STT_Reset(G->cVR_OffHand);
		// bprint(sprintf("stealthtest: done, %g failed\n", stt_fails));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56042, "stealthtest: done, %g failed\n"), G->stt_fails));
		// stt_step = 0;
		G->stt_step = 0.0f;
		// cvar_set("vr_stealth_light_force", "-1");
		QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(54936, "-1"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 20)
	if (G->stt_step == 20.0f)
	{
		// if(stt_stage == 0) { cvar_set("vr_stealth_light_force", "-1"); VR_STT_Stage(1); stt_n = 0; return; }
		if (G->stt_stage == 0.0f)
		{
			QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(54936, "-1"));
			qc::VR_STT_Stage(1.0f);
			G->stt_n = 0.0f;
			QCPP_LEAVE(); return;
		}
		// if(time >= stt_n)
		if (G->time >= G->stt_n)
		{
			// stt_n = time + 0.5;
			G->stt_n = G->time + 0.5f;
			// vector hv = p.velocity;
			hv = E(p)->velocity;
			// hv_z = 0;
			hv.z = 0.0f;
			// bprint(sprintf("stealthtest: probe t %.1f speed %.0f light %.1f crouch %.2f", t, vlen(hv), VR_Stealth_LightOf(p),
			t0 = qbi::vlen(hv);
			F(OFS_RETURN) = qc::VR_Stealth_LightOf(p);
			// VR_Stealth_CrouchShare(p)));
			t1 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_Stealth_CrouchShare(p);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56390, "stealthtest: probe t %.1f speed %.0f light %.1f crouch %.2f"), t, t0, t1, F(OFS_RETURN)));
			// bprint(sprintf(" eye %.1f stand %.1f vis %.2f move %.2f\n", p.headpos_z - p.absmin_z, p.stl_stand_eye, p.stl_vis,
			t0 = E(p)->headpos.z - E(p)->absmin.z;
			// VR_Stealth_MoveShare(p)));
			F(OFS_RETURN) = qc::VR_Stealth_MoveShare(p);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56391, " eye %.1f stand %.1f vis %.2f move %.2f\n"), t0, E(p)->stl_stand_eye, E(p)->stl_vis, F(OFS_RETURN)));
		}
		// if(t > 4) { stt_step = 0; }
		if (t > 4.0f)
		{
			G->stt_step = 0.0f;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 30)
	if (G->stt_step == 30.0f)
	{
		// if(stt_stage == 0) { VR_STT_Reset(TRUE); VR_STT_Stage(1); return; }
		if (G->stt_stage == 0.0f)
		{
			qc::VR_STT_Reset(G->TRUE_);
			qc::VR_STT_Stage(1.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 1.5)
		t1 = t > 1.5f;
		if ((G->stt_stage == 1.0f) && t1)
		{
			// vector bm = flashlightbeam(p, 2);
			bm = QBUILTINV(qb::flashlightbeam, p, 2.0f);
			// VR_STT_Report("beam_on_its_back", m.stl_state == STL_ALERT && vlen(m.stl_point - flashlightbeam(p, 0)) < 1,
			t0 = E(m)->stl_state == G->TRUE_;
			if (QI(t0))
			{
				v0 = E(m)->stl_point;
				t1 = qbi::vlen(v0 - QBUILTINV(qb::flashlightbeam, p, 0.0f)) < 1.0f;
			}
			t0 = t0 && t1;
			// sprintf("lamp on %g range %.0f; state %g, point %.0f from the lens", bm_x, bm_y, m.stl_state, vlen(m.stl_point - flashlightbeam(p, 0))));
			v0 = E(m)->stl_point;
			F(OFS_RETURN) = qbi::vlen(v0 - QBUILTINV(qb::flashlightbeam, p, 0.0f));
			QBUILTIN(qb::sprintf, QSTR(56393, "lamp on %g range %.0f; state %g, point %.0f from the lens"), bm.x, bm.y, E(m)->stl_state, F(OFS_RETURN));
			qc::VR_STT_Report(QSTR(56392, "beam_on_its_back"), t0, QI(F(OFS_RETURN)));
			// bprint(sprintf("stealthtest: lens %v dir %v cos to it %.3f (cone %.3f)\n", flashlightbeam(p, 0), flashlightbeam(p, 1),
			QBUILTIN(qb::flashlightbeam, p, 0.0f);
			v0 = QV(OFS_RETURN);
			QBUILTIN(qb::flashlightbeam, p, 1.0f);
			// normalize((m.absmin + m.absmax) * 0.5 - flashlightbeam(p, 0)) * flashlightbeam(p, 1), bm_z));
			v1 = (E(m)->absmin + E(m)->absmax) * 0.5f;
			v2 = QV(OFS_RETURN);
			QSETV(OFS_RETURN, qbi::normalize(v1 - QBUILTINV(qb::flashlightbeam, p, 0.0f)));
			v1 = QV(OFS_RETURN);
			t0 = qdot(v1, QBUILTINV(qb::flashlightbeam, p, 1.0f));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56394, "stealthtest: lens %v dir %v cos to it %.3f (cone %.3f)\n"), v0, v2, t0, bm.z));
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// VR_STT_Stage(2);
			qc::VR_STT_Stage(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 2 && t > 4)
		if ((G->stt_stage == 2.0f) && (t > 4.0f))
		{
			// VR_STT_Report("beam_in_its_face", m.enemy == p, sprintf("enemy %s (the lens's glare in the dark)", m.enemy.classname));
			t0 = E(m)->enemy == p;
			QBUILTIN(qb::sprintf, QSTR(56396, "enemy %s (the lens's glare in the dark)"), QF(E(E(m)->enemy)->classname));
			qc::VR_STT_Report(QSTR(56395, "beam_in_its_face"), t0, QI(F(OFS_RETURN)));
			// stt_step = 0;
			G->stt_step = 0.0f;
			// cvar_set("vr_stealth_light_force", "-1");
			QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(54936, "-1"));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 24)
	if (G->stt_step == 24.0f)
	{
		// float b0 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, b6 = 0, b7 = 0, nall = 0;
		b0 = 0.0f;
		b1 = 0.0f;
		b2 = 0.0f;
		b3 = 0.0f;
		b4 = 0.0f;
		b5 = 0.0f;
		b6 = 0.0f;
		b7 = 0.0f;
		nall = 0.0f;
		// for(entity h = nextent(world); h; h = nextent(h))
		h = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!h) break;
			// if(!(h.flags & (FL_MONSTER | FL_ITEM)))
			if (!QI((float)((int)E(h)->flags & (int)288.0f)))
			{
				// continue;
				// float l = stealthlight(h.origin + '0 0 8');
			}
			else
			{
				l = QBUILTINF(qb::stealthlight, E(h)->origin + glm::vec3(0.0f, 0.0f, 8.0f));
				// nall = nall + 1;
				nall = nall + 1.0f;
				// if(l < 8) { b0++; } else if(l < 16) { b1++; } else if(l < 32) { b2++; } else if(l < 48) { b3++; }
				if (l < 8.0f)
				{
					b0 = b0 + 1.0f;
				}
				else if (l < 16.0f)
				{
					b1 = b1 + 1.0f;
				}
				else if (l < 32.0f)
				{
					b2 = b2 + 1.0f;
				}
				else if (l < 48.0f)
				{
					b3 = b3 + 1.0f;
					// else if(l < 64) { b4++; } else if(l < 96) { b5++; } else if(l < 128) { b6++; } else { b7++; }
				}
				else if (l < 64.0f)
				{
					b4 = b4 + 1.0f;
				}
				else if (l < 96.0f)
				{
					b5 = b5 + 1.0f;
				}
				else if (l < 128.0f)
				{
					b6 = b6 + 1.0f;
				}
				else
				{
					b7 = b7 + 1.0f;
					// }
				}
			}
			h = QBUILTINI(qb::nextent, h);
		}
		// bprint(sprintf("stealthtest: light %s: %g places: <8 %g, <16 %g, <32 %g, <48 %g", mapname, nall, b0, b1, b2, b3));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56397, "stealthtest: light %s: %g places: <8 %g, <16 %g, <32 %g, <48..."), G->mapname, nall, b0, b1, b2, b3));
		// bprint(sprintf(", <64 %g, <96 %g, <128 %g, more %g\n", b4, b5, b6, b7));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56398, ", <64 %g, <96 %g, <128 %g, more %g\n"), b4, b5, b6, b7));
		// stt_step = 0;
		G->stt_step = 0.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(stt_step == 60)
	if (G->stt_step == 60.0f)
	{
		// if(stt_stage == 0)
		if (G->stt_stage == 0.0f)
		{
			// if(time < 4.5)
			if (G->time < 4.5f)
			{
				// return; // (a new map's first seconds: props settling, their knocks unheard)
				QCPP_LEAVE(); return;
			}
			// VR_STT_Reset(FALSE);
			qc::VR_STT_Reset(G->cVR_OffHand);
			// makevectors('0 1 0' * stt_yaw);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * G->stt_yaw);
			// traceline(m.origin, m.origin - v_forward * 200, TRUE, m);
			QBUILTIN(qb::traceline, E(m)->origin, E(m)->origin - (G->v_forward * 200.0f), G->TRUE_, m);
			// stt_at = trace_endpos + v_forward * 24;
			G->stt_at = G->trace_endpos + (G->v_forward * 24.0f);
			// stt_gib = VR_Crate_TestSpawn(stt_at, 1, 0, FALSE);
			G->stt_gib = qc::VR_Crate_TestSpawn(G->stt_at, 1.0f, 0.0f, G->cVR_OffHand);
			// stt_v = 9999;
			G->stt_v = 9999.0f;
			// VR_STT_Stage(1);
			qc::VR_STT_Stage(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 1 && t > 1.5) { physicsblast((stt_gib.absmin + stt_gib.absmax) * 0.5 + '0 0 -6' + v_forward * 24, 300); VR_STT_Stage(2); return; }
		if ((G->stt_stage == 1.0f) && (t > 1.5f))
		{
			v0 = ((E(G->stt_gib)->absmin + E(G->stt_gib)->absmax) * 0.5f) + glm::vec3(0.0f, 0.0f, -6.0f);
			QBUILTIN(qb::physicsblast, v0 + (G->v_forward * 24.0f), 300.0f);
			qc::VR_STT_Stage(2.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage >= 3) { stt_v = min(stt_v, vlen(m.origin - stt_at)); }
		if (G->stt_stage >= 3.0f)
		{
			G->stt_v = qbi::min_(G->stt_v, qbi::vlen(E(m)->origin - G->stt_at));
		}
		// if(stt_stage == 2 && t > 1.5 && (m.stl_state == STL_ALERT || t > 5)) { stt_n = m.stl_state; stt_at = m.stl_point; VR_STT_Stage(3); return; } // (the crate may f
		t1 = t > 1.5f;
		t0 = (G->stt_stage == 2.0f) && t1;
		if (QI(t0))
		{
			t8 = t > 5.0f;
			t1 = (E(m)->stl_state == G->TRUE_) || t8;
		}
		if (t0 && t1)
		{
			G->stt_n = E(m)->stl_state;
			G->stt_at = E(m)->stl_point;
			qc::VR_STT_Stage(3.0f);
			QCPP_LEAVE(); return;
		}
		// if(stt_stage == 3 && (t > 45 || m.stl_phase == STL_SEARCH))
		t0 = G->stt_stage == 3.0f;
		if (QI(t0))
		{
			t1 = t > 45.0f || E(m)->stl_phase == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		if (t0 && t1)
		{
			// VR_STT_Report("crate_drop", stt_n == STL_ALERT && stt_v < 100, sprintf("state after the knock %g; came within %.0f of the knock it heard (the crate now %.0f fro
			t0 = (G->stt_n == G->TRUE_) && (G->stt_v < 100.0f);
			F(OFS_RETURN) = qbi::vlen(E(G->stt_gib)->origin - G->stt_at);
			QBUILTIN(qb::sprintf, QSTR(56400, "state after the knock %g; came within %.0f of the knock it h..."), G->stt_n, G->stt_v, F(OFS_RETURN));
			qc::VR_STT_Report(QSTR(56399, "crate_drop"), t0, QI(F(OFS_RETURN)));
			// stt_step = 0;
			G->stt_step = 0.0f;
			// cvar_set("vr_stealth_light_force", "-1");
			QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(54936, "-1"));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_STT_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT_Report (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_STT_Reset ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT_Reset (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_STT_Stage ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT_Stage (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_STT_Next ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT_Next (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_STT_FindWalled ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_STT_FindWalled ();
}
void VR_Stealth_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Stealth_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
