// vr_meleearc_test.cpp -- the game code of QuakeC's vr_meleearc_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "gview/vr_meleearc_test.h"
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
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MeleeArcTest_Off = 4790;
constexpr int VR_MeleeArcTest_Start = 4791;
constexpr int VR_MeleeArcTest_Frame = 4792;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blows_g_landed_g_after_step {61831}; // " blows %g landed %g after-step %g\n"
constexpr game::StrImm meleearc_no_monster_fail_nl {61827}; // "meleearc: no monster: FAIL\n"
constexpr game::StrImm meleearc_result_s_mode_g_arc {61830}; // "meleearc: result %s mode %g arc %g: hits %g dmg %.0f firs..."
constexpr game::StrImm meleearc_start_s_mode_g_dist {61828}; // "meleearc: start %s mode %g dist %g arc %g (%g deg, turn %..."
constexpr game::StrImm meleearc_stepped_aside_at_2f_0f {61829}; // "meleearc: stepped aside at %.2f (%.0f deg off)\n"
constexpr game::StrImm monster_sword {53775}; // "monster_sword"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_test_meleearc {53323}; // "vr_test_meleearc"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_meleearc_test.qc:25
float VR_MeleeArcTest_Off (Ent m, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArcTest_Off);
	float off;
	int oself, oenemy;
	// entity oself = self, oenemy = m.enemy;
	oself = G->self.ofs ();
	oenemy = E (m)->enemy.ofs ();
	// self = m;
	G->self = m;
	// self.enemy = p;
	game::self ().set (&qfields::enemy, p);
	// float off = VR_MeleeArc_Off();
	off = qc::VR_MeleeArc_Off (game::self ());
	// self.enemy = oenemy;
	game::self ().set (&qfields::enemy, Ent (oenemy));
	// self = oself;
	G->self = Ent (oself);
	// return off;
	return off;
}

// vr_meleearc_test.qc:36
void VR_MeleeArcTest_Start (Ent p, float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArcTest_Start);
	float mode, dist, ternary, bestd, yaw, ternary_77517, t0, t1;
	int best, e;
	glm::vec3 d, ternary_77510, o;
	// float mode = request - floor(request / 10) * 10;
	t0 = qbi::floor (request / 10.0f) * 10.0f;
	mode = request - t0;
	// float dist = request >= 10 ? floor(request / 10) : 56;
	if (request >= 10.0f)
	{
		t0 = qbi::floor (request / 10.0f);
		ternary = t0;
	}
	else
	{
		ternary = 56.0f;
	}
	dist = ternary;
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 100000;
	bestd = 100000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e.health > 0 && e.deadflag == DEAD_NO && vlen(e.origin - p.origin) < bestd)
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->deadflag == qk::DEAD_NO;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < bestd;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestd = vlen(e.origin - p.origin);
			bestd = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if(!best)
	if (!best)
	{
		// bprint("meleearc: no monster: FAIL\n");
		bi::bprint (qstr::meleearc_no_monster_fail_nl);
		// return;
		return;
	}
	// vector d = best.origin - p.origin;
	d = E (best)->origin - E (p)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// d = d == '0 0 0' ? '1 0 0' : normalize(d);
	if (qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary_77510 = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary_77510 = qbi::normalize (d);
	}
	d = ternary_77510;
	// vector o = p.origin + d * dist;
	o = E (p)->origin + (d * dist);
	// o_z = best.origin_z;
	o.z = E (best)->origin.z;
	// setorigin(best, o);
	bi::setorigin (Ent (best), o);
	// float yaw = vectoyaw(-1 * d) + (mode == 2 ? 180 : 0);
	t1 = bi::vectoyaw (-1.0f * d);
	if (mode == 2.0f)
	{
		ternary_77517 = 180.0f;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	yaw = t1 + ternary_77517;
	// best.angles_y = anglemod(yaw);
	bi::anglemod (yaw);
	QSETF (best, fld::angles_y, 351889, F (OFS_RETURN));
	// best.ideal_yaw = best.angles_y;
	Ent (best).set (&qfields::ideal_yaw, E (best)->angles.y);
	// p.health = 1000;
	p.set (&qfields::health, 1000.0f);
	// p.armorvalue = 0;
	p.set (&qfields::armorvalue, 0.0f);
	// p.armortype = 0;
	p.set (&qfields::armortype, 0.0f);
	// if(best.classname == "monster_sword")
	if (QCPP_SEQ (E (best)->classname, qstr::monster_sword))
	{
		// best.delay = 0; // (the phantom swordsman waits its delay, 10 s, once woken: sword_pause)
		Ent (best).set (&qfields::delay, 0.0f);
	}
	// entity oself = self;
	// self = best;
	{
		const SelfScope selfScope {Ent (best)};
		// if(!AD_TestWake(p)) // AD support: AD's monsters by AD's AI
		t0 = qc::AD_TestWake (game::self (), p);
		if (!QI (t0))
		{
			// self.enemy = p;
			game::self ().set (&qfields::enemy, p);
			// FoundTarget();
			qc::FoundTarget (game::self ());
		}
		// self = oself;
	}
	// best.angles_y = anglemod(yaw); // (as set: waking may turn it)
	bi::anglemod (yaw);
	QSETF (best, fld::angles_y, 351917, F (OFS_RETURN));
	// vr_mat_mon = best;
	G->vr_mat_mon = Ent (best);
	// vr_mat_mode = mode;
	G->vr_mat_mode = mode;
	// vr_mat_start = time;
	G->vr_mat_start = G->time;
	// vr_mat_hits = vr_mat_dmg = vr_mat_after = vr_mat_stepped = vr_mat_blows = vr_mat_landed = 0;
	G->vr_mat_landed = 0.0f;
	G->vr_mat_blows = 0.0f;
	G->vr_mat_stepped = 0.0f;
	G->vr_mat_after = 0.0f;
	G->vr_mat_dmg = 0.0f;
	G->vr_mat_hits = 0.0f;
	// vr_mat_first = -1;
	G->vr_mat_first = -1.0f;
	// vr_mat_first_off = -1;
	G->vr_mat_first_off = -1.0f;
	// vr_mat_blowtime = vr_meleearc_last_time;
	G->vr_mat_blowtime = G->vr_meleearc_last_time;
	// cvar_hget(cvarh_vr_enemy_melee_arc), cvar_hget(cvarh_vr_enemy_melee_arc_angle), cvar_hget(cvarh_vr_enemy_melee_turn)));
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc);
	t1 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_angle);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_enemy_melee_turn);
	bi::bprint (
	    bi::sprintf (qstr::meleearc_start_s_mode_g_dist, E (best)->classname.bits (), mode, dist, t0, t1, F (OFS_RETURN)));
	// };
}

// vr_meleearc_test.qc:91
void VR_MeleeArcTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArcTest_Frame);
	float request, t0, t3;
	int p, m;
	glm::vec3 d, o, v0;
	// float request = cvar_hget(cvarh_vr_test_meleearc);
	request = qbi::cvar_hget (G->cvarh_vr_test_meleearc);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(request)
	if (request != 0.0f)
	{
		// cvar_set("vr_test_meleearc", "0");
		bi::cvar_set (qstr::vr_test_meleearc, qstr::n0);
		// if(p)
		if (p)
		{
			// VR_MeleeArcTest_Start(p, request);
			qc::VR_MeleeArcTest_Start (Ent (p), request);
		}
		// if(!vr_mat_mode || !p)
	}
	if ((!G->vr_mat_mode) || QCPP_ENOT (p))
	{
		// return;
		return;
	}
	// entity m = vr_mat_mon;
	m = G->vr_mat_mon.ofs ();
	// if(vr_meleearc_last_time != vr_mat_blowtime)
	if (G->vr_meleearc_last_time != G->vr_mat_blowtime)
	{
		// vr_mat_blowtime = vr_meleearc_last_time;
		G->vr_mat_blowtime = G->vr_meleearc_last_time;
		// vr_mat_blows++;
		G->vr_mat_blows = G->vr_mat_blows + 1.0f;
		// vr_mat_landed += vr_meleearc_last_hit;
		G->vr_mat_landed = G->vr_mat_landed + G->vr_meleearc_last_hit;
	}
	// if(p.health < 1000)
	if (E (p)->health < 1000.0f)
	{
		// vr_mat_hits++;
		G->vr_mat_hits = G->vr_mat_hits + 1.0f;
		// vr_mat_dmg += 1000 - p.health;
		G->vr_mat_dmg = G->vr_mat_dmg + (1000.0f - E (p)->health);
		// if(vr_mat_first < 0)
		if (G->vr_mat_first < 0.0f)
		{
			// vr_mat_first = time - vr_mat_start;
			G->vr_mat_first = G->time - G->vr_mat_start;
			// vr_mat_first_off = VR_MeleeArcTest_Off(m, p);
			G->vr_mat_first_off = qc::VR_MeleeArcTest_Off (Ent (m), Ent (p));
		}
		// if(vr_mat_stepped && time - vr_mat_stepped < 1) // (the swing he stepped out of)
		t0 = G->vr_mat_stepped != 0.0f;
		if (QI (t0))
		{
			t0 = (G->time - G->vr_mat_stepped) < 1.0f;
		}
		if (G->vr_mat_stepped && t0)
		{
			// vr_mat_after++;
			G->vr_mat_after = G->vr_mat_after + 1.0f;
		}
		// p.health = 1000;
		Ent (p).set (&qfields::health, 1000.0f);
	}
	// if(vr_mat_mode == 3 && !vr_mat_stepped && m.health > 0 && m.vr_melee_time > vr_mat_start)
	t3 = !G->vr_mat_stepped;
	t0 = (G->vr_mat_mode == 3.0f) && t3;
	if (QI (t0))
	{
		t3 = E (m)->health > 0.0f;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = E (m)->vr_melee_time > G->vr_mat_start;
	}
	if (t0 && t3)
	{
		// vector d = p.origin - m.origin;
		d = E (p)->origin - E (m)->origin;
		// d_z = 0;
		d.z = 0.0f;
		// makevectors('0 1 0' * (m.angles_y - 100));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (m)->angles.y - 100.0f));
		// vector o = m.origin + v_forward * vlen(d);
		v0 = E (m)->origin;
		o = v0 + (G->v_forward * qbi::vlen (d));
		// o_z = p.origin_z;
		o.z = E (p)->origin.z;
		// setorigin(p, o);
		bi::setorigin (Ent (p), o);
		// vr_mat_stepped = time;
		G->vr_mat_stepped = G->time;
		// bprint(sprintf("meleearc: stepped aside at %.2f (%.0f deg off)\n", time - vr_mat_start, VR_MeleeArcTest_Off(m, p)));
		t0 = G->time - G->vr_mat_start;
		F (OFS_RETURN) = qc::VR_MeleeArcTest_Off (Ent (m), Ent (p));
		bi::bprint (bi::sprintf (qstr::meleearc_stepped_aside_at_2f_0f, t0, F (OFS_RETURN)));
	}
	// if(time - vr_mat_start >= 4 || m.health <= 0)
	if ((G->time - G->vr_mat_start) >= 4.0f || E (m)->health <= 0.0f)
	{
		// cvar_hget(cvarh_vr_enemy_melee_arc), vr_mat_hits, vr_mat_dmg, vr_mat_first, vr_mat_first_off));
		bi::bprint (bi::sprintf (qstr::meleearc_result_s_mode_g_arc,
		                         E (m)->classname.bits (),
		                         G->vr_mat_mode,
		                         qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc),
		                         G->vr_mat_hits,
		                         G->vr_mat_dmg,
		                         G->vr_mat_first,
		                         G->vr_mat_first_off));
		// bprint(sprintf(" blows %g landed %g after-step %g\n", vr_mat_blows, vr_mat_landed, vr_mat_after));
		bi::bprint (bi::sprintf (qstr::blows_g_landed_g_after_step, G->vr_mat_blows, G->vr_mat_landed, G->vr_mat_after));
		// vr_mat_mode = 0;
		G->vr_mat_mode = 0.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MeleeArcTest_Off ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MeleeArcTest_Off (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_MeleeArcTest_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_MeleeArcTest_Start (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_MeleeArcTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_MeleeArcTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
