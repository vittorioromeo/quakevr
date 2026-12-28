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
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
} // namespace fld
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
	int oself = G->self.ofs ();
	int oenemy = E (m)->enemy.ofs ();
	G->self = m;
	game::self ().set (&qfields::enemy, p);
	float off = qc::VR_MeleeArc_Off (game::self ());
	game::self ().set (&qfields::enemy, Ent (oenemy));
	G->self = Ent (oself);
	return off;
}

// vr_meleearc_test.qc:36
void VR_MeleeArcTest_Start (Ent p, float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArcTest_Start);
	float t0;
	float mode = request - (qbi::floor (request / 10.0f) * 10.0f);
	float dist = request >= 10.0f ? qbi::floor (request / 10.0f) : 56.0f;
	int best = G->world.ofs ();
	float bestd = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && (E (e)->health > 0.0f) && (E (e)->deadflag == qk::DEAD_NO) &&
		    (qbi::vlen (E (e)->origin - E (p)->origin) < bestd))
		{
			best = e;
			bestd = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (!best)
	{
		bi::bprint (qstr::meleearc_no_monster_fail_nl);
		return;
	}
	glm::vec3 d = E (best)->origin - E (p)->origin;
	d.z = 0.0f;
	d = qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)) ? glm::vec3 (1.0f, 0.0f, 0.0f) : qbi::normalize (d);
	glm::vec3 o = E (p)->origin + (d * dist);
	o.z = E (best)->origin.z;
	bi::setorigin (Ent (best), o);
	float t1 = bi::vectoyaw (-1.0f * d);
	float yaw = t1 + (mode == 2.0f ? 180.0f : 0.0f);
	bi::anglemod (yaw);
	QSETF (best, fld::angles_y, 351889, F (OFS_RETURN));
	Ent (best).set (&qfields::ideal_yaw, E (best)->angles.y);
	p.set (&qfields::health, 1000.0f);
	p.set (&qfields::armorvalue, 0.0f);
	p.set (&qfields::armortype, 0.0f);
	if (QCPP_SEQ (E (best)->classname, qstr::monster_sword))
	{
		// (the phantom swordsman waits its delay, 10 s, once woken: sword_pause)
		Ent (best).set (&qfields::delay, 0.0f);
	}
	{
		const SelfScope selfScope {Ent (best)};
		// AD support: AD's monsters by AD's AI
		if (!QI (qc::AD_TestWake (game::self (), p)))
		{
			game::self ().set (&qfields::enemy, p);
			qc::FoundTarget (game::self ());
		}
	}
	// (as set: waking may turn it)
	bi::anglemod (yaw);
	QSETF (best, fld::angles_y, 351917, F (OFS_RETURN));
	G->vr_mat_mon = Ent (best);
	G->vr_mat_mode = mode;
	G->vr_mat_start = G->time;
	G->vr_mat_landed = 0.0f;
	G->vr_mat_blows = 0.0f;
	G->vr_mat_stepped = 0.0f;
	G->vr_mat_after = 0.0f;
	G->vr_mat_dmg = 0.0f;
	G->vr_mat_hits = 0.0f;
	G->vr_mat_first = -1.0f;
	G->vr_mat_first_off = -1.0f;
	G->vr_mat_blowtime = G->vr_meleearc_last_time;
	t0 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc);
	t1 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_angle);
	float t90 = qbi::cvar_hget (G->cvarh_vr_enemy_melee_turn);
	bi::bprint (bi::sprintf (qstr::meleearc_start_s_mode_g_dist, E (best)->classname.bits (), mode, dist, t0, t1, t90));
}

// vr_meleearc_test.qc:91
void VR_MeleeArcTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeArcTest_Frame);
	float request = qbi::cvar_hget (G->cvarh_vr_test_meleearc);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (request != 0.0f)
	{
		bi::cvar_set (qstr::vr_test_meleearc, qstr::n0);
		if (p)
		{
			qc::VR_MeleeArcTest_Start (Ent (p), request);
		}
	}
	if ((!G->vr_mat_mode) || QCPP_ENOT (p))
	{
		return;
	}
	int m = G->vr_mat_mon.ofs ();
	if (G->vr_meleearc_last_time != G->vr_mat_blowtime)
	{
		G->vr_mat_blowtime = G->vr_meleearc_last_time;
		G->vr_mat_blows = G->vr_mat_blows + 1.0f;
		G->vr_mat_landed = G->vr_mat_landed + G->vr_meleearc_last_hit;
	}
	if (E (p)->health < 1000.0f)
	{
		G->vr_mat_hits = G->vr_mat_hits + 1.0f;
		G->vr_mat_dmg = G->vr_mat_dmg + (1000.0f - E (p)->health);
		if (G->vr_mat_first < 0.0f)
		{
			G->vr_mat_first = G->time - G->vr_mat_start;
			G->vr_mat_first_off = qc::VR_MeleeArcTest_Off (Ent (m), Ent (p));
		}
		// (the swing he stepped out of)
		if (G->vr_mat_stepped && (G->vr_mat_stepped != 0.0f) && ((G->time - G->vr_mat_stepped) < 1.0f))
		{
			G->vr_mat_after = G->vr_mat_after + 1.0f;
		}
		Ent (p).set (&qfields::health, 1000.0f);
	}
	if ((G->vr_mat_mode == 3.0f) && !G->vr_mat_stepped && (E (m)->health > 0.0f) && (E (m)->vr_melee_time > G->vr_mat_start))
	{
		glm::vec3 d = E (p)->origin - E (m)->origin;
		d.z = 0.0f;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (m)->angles.y - 100.0f));
		glm::vec3 o = E (m)->origin + (G->v_forward * qbi::vlen (d));
		o.z = E (p)->origin.z;
		bi::setorigin (Ent (p), o);
		G->vr_mat_stepped = G->time;
		float t0 = G->time - G->vr_mat_start;
		bi::bprint (bi::sprintf (qstr::meleearc_stepped_aside_at_2f_0f, t0, qc::VR_MeleeArcTest_Off (Ent (m), Ent (p))));
	}
	if ((G->time - G->vr_mat_start) >= 4.0f || E (m)->health <= 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::meleearc_result_s_mode_g_arc,
		                         E (m)->classname.bits (),
		                         G->vr_mat_mode,
		                         qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc),
		                         G->vr_mat_hits,
		                         G->vr_mat_dmg,
		                         G->vr_mat_first,
		                         G->vr_mat_first_off));
		bi::bprint (bi::sprintf (qstr::blows_g_landed_g_after_step, G->vr_mat_blows, G->vr_mat_landed, G->vr_mat_after));
		G->vr_mat_mode = 0.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
