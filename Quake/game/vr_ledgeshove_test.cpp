// vr_ledgeshove_test.cpp -- the game code of QuakeC's vr_ledgeshove_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "gview/vr_ledgeshove_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int LST_Strength = 21152;
constexpr int LST_Dist = 21153;
constexpr int LST_Zone = 21154;
constexpr int LST_Name = 21155;
constexpr int LST_ShinZ = 21156;
constexpr int LST_NextTrial = 21157;
constexpr int LST_Verdict = 21158;
constexpr int VR_LST_Frame = 21159;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm away_g_s_at_x_0f {73555}; // "away %g: %s, at x %.0f"
constexpr game::StrImm each_shove_s_zone_its_distance {73534}; // "each shove's zone its distance's: %g of %g"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fell {73556}; // "FELL"
constexpr game::StrImm ledge_shove_not_run_on_s {73547}; // "ledge shove: NOT RUN on %s: map vrclimb"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm on_its_feet_at_least_75 {73544}; // "on its feet at least 75% of the way to the lip, every str..."
constexpr game::StrImm one_hand {54525}; // "one hand"
constexpr game::StrImm over {73567}; // "over"
constexpr game::StrImm over_the_edge_backpedals_and_topples {73535}; // "over the edge (backpedals and topples): %g of %g trials"
constexpr game::StrImm s_g_from_the_lip_g {73566}; // "%s, %g from the lip, %g: %s in %.2f s, on its feet %.0f u..."
constexpr game::StrImm s_g_from_the_lip_too {73558}; // "%s, %g from the lip (too far), %g: %s"
constexpr game::StrImm s_g_from_the_lip_zone {73553}; // "%s, %g from the lip: zone %g (edge %.0f on)%s"
constexpr game::StrImm s_lip_speeds_vary_0f_to {73543}; // "%s: lip speeds vary (%.0f to %.0f u/s)"
constexpr game::StrImm s_over_g_on_its_feet {73540}; // "%s: over %g, on its feet %.0f%% of the way to the lip, li..."
constexpr game::StrImm shoved_away_from_the_edge_g {73546}; // "shoved away from the edge: %g of %g stayed up"
constexpr game::StrImm stayed_lying_on_top {73569}; // "STAYED (lying on top)"
constexpr game::StrImm stayed_timed_out {73570}; // "STAYED (timed out)"
constexpr game::StrImm stayed_up {73557}; // "stayed up"
constexpr game::StrImm stayed_up_again {73568}; // "STAYED (up again)"
constexpr game::StrImm the_launch_differs_by_strength_0f {73545}; // "the launch differs by strength: %.0f, %.0f, %.0f u/s"
constexpr game::StrImm tune_vr_knockdown_ledge_topple_32 {73549}; // "tune vr_knockdown_ledge_topple 32\ntune vr_knockdown_ledg..."
constexpr game::StrImm tune_vr_knockdown_ledge_topple_g {73548}; // "tune vr_knockdown_ledge_topple %g\ntune vr_knockdown_ledg..."
constexpr game::StrImm two_hands {53828}; // "two hands"
constexpr game::StrImm two_hands_running {73533}; // "two hands, running"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_knockdown_chance {52554}; // "vr_knockdown_chance"
constexpr game::StrImm vrclimb {73521}; // "vrclimb"
constexpr game::StrImm wanted_g {73554}; // ", WANTED %g"
constexpr game::StrImm went_over {73559}; // "went over"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_ledgeshove_test.qc:40
float LST_Strength (float c)
{
	const FnFrame frame (fnum::LST_Strength);
	if (c < 6.0f)
	{
		return qbi::floor (c / 2.0f);
	}
	return (c - 6.0f) - (3.0f * qbi::floor ((c - 6.0f) / 3.0f));
}

// vr_ledgeshove_test.qc:42
float LST_Dist (float c)
{
	const FnFrame frame (fnum::LST_Dist);
	float ternary, ternary_77501, ternary_77502;
	if (c < 6.0f)
	{
		if ((float)((int)c & (int)1.0f) != 0.0f)
		{
			ternary = 72.0f;
		}
		else
		{
			ternary = 48.0f;
		}
		ternary_77501 = ternary;
		return ternary_77501;
	}
	if (c < 9.0f)
	{
		ternary_77502 = 24.0f;
	}
	else
	{
		ternary_77502 = 128.0f;
	}
	ternary_77501 = ternary_77502;
	return ternary_77501;
}

// vr_ledgeshove_test.qc:44
float LST_Zone (float c)
{
	const FnFrame frame (fnum::LST_Zone);
	float ternary, ternary_77501;
	if (c < 6.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	if (c < 9.0f)
	{
		ternary_77501 = 1.0f;
	}
	else
	{
		ternary_77501 = 3.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_ledgeshove_test.qc:45
Str LST_Name (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LST_Name);
	int ternary, ternary_77501;
	if (s == 0.0f)
	{
		ternary = qstr::one_hand.id ();
		return Str (ternary);
	}
	if (s == 1.0f)
	{
		ternary_77501 = qstr::two_hands.id ();
	}
	else
	{
		ternary_77501 = qstr::two_hands_running.id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_ledgeshove_test.qc:49
float LST_ShinZ (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LST_ShinZ);
	float ternary;
	float lo = 0.0f;
	glm::vec3 a = bi::ragdollpoint (g_, bi::ragdolllimbs (g_, 6.0f, 6.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	glm::vec3 b = bi::ragdollpoint (g_, bi::ragdolllimbs (g_, 6.0f, 7.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	if (qvne (a, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		lo = a.z;
	}
	if (qvne (b, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		if ((lo != 0.0f) && (lo < b.z))
		{
			ternary = lo;
		}
		else
		{
			ternary = b.z;
		}
		lo = ternary;
	}
	return lo;
}

// vr_ledgeshove_test.qc:59
void LST_NextTrial ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LST_NextTrial);
	G->lst_step = 0.0f;
	G->lst_rep = G->lst_rep + 1.0f;
	if (G->lst_rep >= qk::LST_REPS)
	{
		G->lst_rep = 0.0f;
		G->lst_cell = G->lst_cell + 1.0f;
	}
}

// vr_ledgeshove_test.qc:70
void LST_Verdict ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LST_Verdict);
	float t2 = F (77510); // (read before written on a path: the VM's slot)
	float ternary, ternary_77504, t0, t1;
	bi::sprintf (qstr::each_shove_s_zone_its_distance, G->lst_zone_ok, G->lst_zone_n);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->lst_zone_ok == G->lst_zone_n));
	bi::sprintf (qstr::over_the_edge_backpedals_and_topples, G->lst_over_ok, G->lst_over_n);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->lst_over_ok >= (0.899999976f * G->lst_over_n)));
	float grounded = 1.0f;
	float s = 0.0f;
	while (frame.turn () && (s < 3.0f))
	{
		if (game::at (G->lst_vn, s) > 0.0f)
		{
			t0 = game::at (G->lst_vsum, s);
			ternary = t0 / game::at (G->lst_vn, s);
		}
		else
		{
			ternary = 0.0f;
		}
		float mean = ternary;
		if (game::at (G->lst_n, s) > 0.0f)
		{
			t0 = game::at (G->lst_gsum, s);
			ternary_77504 = t0 / game::at (G->lst_n, s);
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		float share = ternary_77504;
		int t90 = qc::LST_Name (s).id ();
		t0 = QF (t90);
		float t91 = game::at (G->lst_n, s);
		t1 = share * 100.0f;
		t2 = t91;
		float t3 = game::at (G->lst_vlo, s);
		float t92 = game::at (G->lst_vhi, s);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_over_g_on_its_feet, t0, t2, t1, mean, t3, t92).bits ())));
		grounded = grounded && (share >= 0.75f);
		int t93 = qc::LST_Name (s).id ();
		t0 = QF (t93);
		t1 = game::at (G->lst_vlo, s);
		F (OFS_RETURN) = game::at (G->lst_vhi, s);
		bi::sprintf (qstr::s_lip_speeds_vary_0f_to, t0, t1, F (OFS_RETURN));
		t0 = F (OFS_RETURN);
		t1 = game::at (G->lst_vhi, s);
		t1 = t1 - game::at (G->lst_vlo, s);
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 >= 10.0f));
		s = s + 1.0f;
	}
	qc::VR_AGT_Check (qstr::on_its_feet_at_least_75, grounded);
	float m0 = G->lst_vsum[0] / qbi::max_ (1.0f, G->lst_vn[0]);
	float m1 = G->lst_vsum[1] / qbi::max_ (1.0f, G->lst_vn[1]);
	float m2 = G->lst_vsum[2] / qbi::max_ (1.0f, G->lst_vn[2]);
	bi::sprintf (qstr::the_launch_differs_by_strength_0f, m0, m1, m2);
	t0 = (m1 - m0) >= 15.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = (m2 - m1) >= 15.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	bi::sprintf (qstr::shoved_away_from_the_edge_g, G->lst_away_ok, qk::LST_REPS);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->lst_away_ok == qk::LST_REPS));
}

// vr_ledgeshove_test.qc:93
void VR_LST_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LST_Frame);
	float t1;
	float ternary_77547, ternary_77548;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (QI (QCPP_SNE (G->mapname, qstr::vrclimb)))
	{
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ledge_shove_not_run_on_s, G->mapname).bits ())));
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		return;
	}
	float away = G->lst_cell >= qk::LST_CELLS;
	float d = away != 0.0f ? 96.0f : qc::LST_Dist (G->lst_cell);
	if (G->lst_step == 0.0f)
	{
		if (G->lst_cell > qk::LST_CELLS)
		{
			qc::VR_AGPT_Clear ();
			qc::LST_Verdict ();
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			G->vr_test_shove_run = 0.0f;
			bi::cvar_set (qstr::vr_knockdown_chance, Str (QI (bi::ftos (G->lst_keep_chance).bits ())));
			bi::localcmd (bi::sprintf (qstr::tune_vr_knockdown_ledge_topple_g, G->lst_keep_topple, G->lst_keep_reach));
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			return;
		}
		if ((G->lst_cell == 0.0f) && (G->lst_rep == 0.0f))
		{
			G->lst_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			bi::cvar_set (qstr::vr_knockdown_chance, qstr::n100);
			G->lst_keep_topple = qbi::cvar_hget (G->cvarh_vr_knockdown_ledge_topple);
			G->lst_keep_reach = qbi::cvar_hget (G->cvarh_vr_knockdown_ledge_backpedal_reach);
			// (tunables; the first shove is 0.4 s on)
			bi::localcmd (qstr::tune_vr_knockdown_ledge_topple_32);
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		qc::VR_AGPT_Clear ();
		glm::vec3 at = glm::vec3 (0.0f, 0.0f, 0.0f);
		at.x = qk::LST_LIP + d;
		// (along the ledge: no lip is quite the same place)
		at.y = 240.0f + (60.0f * G->lst_rep);
		// at_z = LST_TOP + 24;
		at.z = 72.0f;
		bi::setorigin (Ent (p), at + (away != 0.0f ? glm::vec3 (-48.0f, 0.0f, 0.0f) : glm::vec3 (48.0f, 0.0f, 0.0f)));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		int t90 = qc::VR_AGT_Spawn (WID_SHOTGUN, 40.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		bi::setorigin (Ent (g_), at);
		// (facing the shover)
		QSETF (g_, fld::angles_y, 733731, away != 0.0f ? 180.0f : 0.0f);
		G->lst_t0 = G->time;
		G->lst_step = 1.0f;
		return;
	}
	if (G->lst_step == 1.0f)
	{
		if (!E (g_)->takedamage || (G->time < (G->lst_t0 + 0.400000006f)))
		{
			// (started)
			return;
		}
		if (E (g_)->vr_wp_pack)
		{
			// (as vr_armedgrunt_impact_test.qc)
			bi::remove (E (g_)->vr_wp_pack);
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// (the fall never kills it)
		Ent (g_).set (&qfields::health, 2000.0f);
		float s = qc::LST_Strength (G->lst_cell);
		G->lst_z0 = E (g_)->origin.z;
		G->lst_last = E (g_)->origin;
		G->lst_air = 0.0f;
		G->lst_flying = 0.0f;
		G->lst_pelvis0 = 0.0f;
		G->lst_grounded = 0.0f;
		G->lst_lipv = -1.0f;
		G->lst_still = 0.0f;
		{
			const SelfScope selfScope {Ent (p)};
			G->vr_bash_exhaust_dmg = 0.0f;
			G->vr_bash_exhaust_push = 0.0f;
			G->vr_test_shove_run = (!away) && (s == 2.0f) ? 200.0f : 0.0f;
			float hand = (!away) && float (s == 0.0f) ? 0.0f : -1.0f;
			G->vr_kd_ledge_zone = -1.0f;
			glm::vec3 ternary_77516 = away != 0.0f ? glm::vec3 (1.0f, 0.0f, 0.0f) : glm::vec3 (-1.0f, 0.0f, 0.0f);
			float t91 = qc::VR_Shove_HandsPush (float (hand == -1.0f));
			qc::VR_Bash_Hit (Ent (g_), E (g_)->origin, ternary_77516, qk::QVR_HITKIND_SHOVE, hand, 1.0f, t91);
			if (!QI (away))
			{
				float want = qc::LST_Zone (G->lst_cell);
				float zoneOk = (G->vr_kd_ledge_zone == want) || ((want == 3.0f) && (G->vr_kd_ledge_zone == 0.0f));
				G->lst_zone_n = G->lst_zone_n + 1.0f;
				G->lst_zone_ok = G->lst_zone_ok + (zoneOk != 0.0f ? 1.0f : 0.0f);
				int t92 = qc::LST_Name (s).id ();
				t1 = QF (t92);
				int ternary_77522 = zoneOk != 0.0f ? qstr::empty.id () : bi::sprintf (qstr::wanted_g, want).id ();
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::s_g_from_the_lip_zone, t1, d, G->vr_kd_ledge_zone, G->vr_kd_ledge_edge, ternary_77522)
				        .bits ())));
			}
		}
		G->vr_test_shove_run = 0.0f;
		G->lst_shin0 = qc::LST_ShinZ (Ent (g_));
		G->lst_t0 = G->time;
		G->lst_step = 2.0f;
		return;
	}
	float x = E (g_)->origin.x;
	// (its middle past the lip)
	float gone = x < qk::LST_LIP;
	if ((!gone) && !G->lst_flying)
	{
		float shin = qc::LST_ShinZ (Ent (g_));
		if (G->lst_shin0 == 0.0f)
		{
			G->lst_shin0 = shin;
		}
		glm::vec3 pelvisAt = bi::ragdollpoint (Ent (g_), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		float pelvisUp = pelvisAt.z - qk::LST_TOP;
		G->lst_pelvis0 = qbi::max_ (G->lst_pelvis0, pelvisUp);
		float sunk = pelvisUp < (qk::LST_SAG * G->lst_pelvis0);
		G->lst_air = ((shin != 0.0f) && (shin > (G->lst_shin0 + qk::LST_FOOT))) || sunk ? G->lst_air + 1.0f : 0.0f;
		G->lst_flying = (G->lst_air >= qk::LST_AIRFRAMES) || !bi::isragdoll (Ent (g_));
		if (!QI (G->lst_flying))
		{
			G->lst_grounded = qbi::max_ (G->lst_grounded, (qk::LST_LIP + d) - x);
		}
	}
	if (gone && (G->lst_lipv < 0.0f))
	{
		glm::vec3 step = E (g_)->origin - G->lst_last;
		step.z = 0.0f;
		// (fast mode: a frame is 1/72 s of game time)
		G->lst_lipv = qbi::vlen (step) * 72.0f;
		if (G->frametime > 0.0f)
		{
			G->lst_lipv = qbi::vlen (step) / G->frametime;
		}
	}
	G->lst_still = qbi::vlen (E (g_)->origin - G->lst_last) < 0.5f ? G->lst_still + 1.0f : 0.0f;
	G->lst_last = E (g_)->origin;
	float fell = E (g_)->origin.z < (G->lst_z0 - 64.0f);
	// (up again)
	float back = E (g_)->vr_knockdown != 1.0f;
	float lying = (!E (g_)->vr_kd_stagger) && (G->lst_still >= 72.0f);
	float timedout = G->time > (G->lst_t0 + 6.0f);
	if ((!fell) && (!back) && (!lying) && (!timedout))
	{
		return;
	}
	float strength = qc::LST_Strength (G->lst_cell);
	if (away != 0.0f)
	{
		G->lst_away_ok = G->lst_away_ok + (fell != 0.0f ? 0.0f : 1.0f);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::away_g_s_at_x_0f, G->lst_rep, fell != 0.0f ? qstr::fell.id () : qstr::stayed_up.id (), x)
		        .bits ())));
	}
	else if (G->lst_cell >= 9.0f)
	{
		int t93 = qc::LST_Name (strength).id ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_g_from_the_lip_too,
		                                        QF (t93),
		                                        d,
		                                        G->lst_rep,
		                                        fell != 0.0f ? qstr::went_over.id () : qstr::stayed_up.id ())
		                               .bits ())));
	}
	else
	{
		G->lst_over_n = G->lst_over_n + 1.0f;
		if (fell != 0.0f)
		{
			float share = qbi::min_ (1.0f, G->lst_grounded / d);
			G->lst_over_ok = G->lst_over_ok + 1.0f;
			t1 = game::at (G->lst_n, strength);
			float ternary_77545 = G->lst_cell < 6.0f ? 1.0f : 0.0f;
			game::ref (G->lst_n, strength) = t1 + ternary_77545;
			// (backpedals: the topples are launched)
			t1 = game::at (G->lst_gsum, strength);
			float ternary_77546 = G->lst_cell < 6.0f ? share : 0.0f;
			game::ref (G->lst_gsum, strength) = t1 + ternary_77546;
			// (from the same distance: how much of the shove is left)
			if ((G->lst_lipv >= 0.0f) && (G->lst_cell < 6.0f) && ((float)((int)G->lst_cell & (int)1.0f) == 0.0f))
			{
				if (game::at (G->lst_vn, strength) > 0.0f)
				{
					F (OFS_PARM0) = game::at (G->lst_vlo, strength);
					F (OFS_PARM1) = G->lst_lipv;
					QCPP_BUILTIN (734032, 2, 57); // min
					ternary_77547 = F (OFS_RETURN);
				}
				else
				{
					ternary_77547 = G->lst_lipv;
				}
				game::ref (G->lst_vlo, strength) = ternary_77547;
				if (game::at (G->lst_vn, strength) > 0.0f)
				{
					F (OFS_PARM0) = game::at (G->lst_vhi, strength);
					F (OFS_PARM1) = G->lst_lipv;
					QCPP_BUILTIN (734048, 2, 58); // max
					ternary_77548 = F (OFS_RETURN);
				}
				else
				{
					ternary_77548 = G->lst_lipv;
				}
				game::ref (G->lst_vhi, strength) = ternary_77548;
				F (OFS_RETURN) = game::at (G->lst_vsum, strength);
				game::ref (G->lst_vsum, strength) = F (OFS_RETURN) + G->lst_lipv;
				float t0 = game::at (G->lst_vn, strength) + 1.0f;
				game::ref (G->lst_vn, strength) = t0;
			}
		}
		t1 = qc::LST_Name (strength).bits ();
		int ternary_77549 = fell != 0.0f
		                        ? qstr::over.id ()
		                        : (back != 0.0f
		                               ? qstr::stayed_up_again.id ()
		                               : (lying != 0.0f ? qstr::stayed_lying_on_top.id () : qstr::stayed_timed_out.id ()));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::s_g_from_the_lip_g, t1, d, G->lst_rep, ternary_77549, G->time - G->lst_t0, G->lst_grounded, G->lst_lipv)
		        .bits ())));
	}
	qc::LST_NextTrial ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
