// vr_ragknock_test.cpp -- the game code of QuakeC's vr_ragknock_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "gview/vr_ragknock_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int rk_downs = 40699;
constexpr int rk_bodydowns = 40705;
constexpr int rk_staggers = 40711;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RK_Name = 21161;
constexpr int VR_RK_Spot = 21162;
constexpr int VR_RK_Frame = 21163;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_body_falling_from_height {73596}; // "a body falling from height"
constexpr game::StrImm a_corpse_falling_beside_it {73594}; // "a corpse falling beside it"
constexpr game::StrImm a_grunt_struck_by_a_flung {73598}; // "a grunt struck by a flung corpse"
constexpr game::StrImm a_hard_shove_into_it {73595}; // "a hard shove into it"
constexpr game::StrImm a_light_drop {73593}; // "a light drop"
constexpr game::StrImm an_ogre_struck_by_a_flung {73597}; // "an ogre struck by a flung corpse"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm no_trial_timed_out_g {73610}; // "no trial timed out (%g)"
constexpr game::StrImm ragknock_not_run_on_s_map {73601}; // "ragknock: NOT RUN on %s: map vrragtriggers"
constexpr game::StrImm ragknock_s_no_ragdoll {73625}; // "ragknock: %s: no ragdoll"
constexpr game::StrImm ragknock_s_the_body_above_could {73623}; // "ragknock: %s: the body above could not be knocked down"
constexpr game::StrImm ragknock_s_the_body_at_0f {73624}; // "ragknock: %s: the body at %.0f over the target's feet (it..."
constexpr game::StrImm ragknock_s_trial_g_the_target {73629}; // "ragknock: %s, trial %g: the target %s%s, %.2f s%s"
constexpr game::StrImm s_both_down_the_shoved_g {73606}; // "%s: both down (the shoved %g, the one behind %g of %g)"
constexpr game::StrImm s_down_g_of_g {73607}; // "%s: down (%g of %g)"
constexpr game::StrImm s_down_g_of_g_at {73609}; // "%s: down (%g of %g, at least %g)"
constexpr game::StrImm s_not_down_g_of_g {73608}; // "%s: not down (%g of %g down, %g staggered)"
constexpr game::StrImm s_stands_g_of_g_down {73605}; // "%s: stands (%g of %g down, %g staggered)"
constexpr game::StrImm staggered {55917}; // "staggered"
constexpr game::StrImm stood {73630}; // "stood"
constexpr game::StrImm the_shoved_down {73631}; // ", the shoved down"
constexpr game::StrImm the_shoved_up {73632}; // ", the shoved up"
constexpr game::StrImm timed_out {61011}; // " (timed out)"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_kdtrig_test_class {52525}; // "vr_kdtrig_test_class"
constexpr game::StrImm vr_kill_push {52551}; // "vr_kill_push"
constexpr game::StrImm vr_knockdown_chance {52554}; // "vr_knockdown_chance"
constexpr game::StrImm vrragtriggers {73600}; // "vrragtriggers"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ragknock_test.qc:23
void ArraySet_rk_downs (float indexs___, float value___)
{
	QCPP_ENTERF (25114);
	// float rk_downs[6];     // each case's trials that floored the target
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->rk_downs[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->rk_downs[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->rk_downs[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->rk_downs[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->rk_downs[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->rk_downs[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragknock_test.qc:24
void ArraySet_rk_bodydowns (float indexs___, float value___)
{
	QCPP_ENTERF (25115);
	// float rk_bodydowns[6]; // ... the shoved body's (case 2)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->rk_bodydowns[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->rk_bodydowns[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->rk_bodydowns[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->rk_bodydowns[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->rk_bodydowns[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->rk_bodydowns[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragknock_test.qc:25
void ArraySet_rk_staggers (float indexs___, float value___)
{
	QCPP_ENTERF (25116);
	// float rk_staggers[6];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->rk_staggers[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->rk_staggers[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->rk_staggers[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->rk_staggers[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->rk_staggers[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->rk_staggers[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragknock_test.qc:23
void ArrayGet_rk_downs (float __indexg)
{
	QCPP_ENTERF (25117);
	// float rk_downs[6];     // each case's trials that floored the target
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::rk_downs);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::rk_downs + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::rk_downs + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::rk_downs + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::rk_downs + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::rk_downs + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::rk_downs + 5);
	return;
}

// vr_ragknock_test.qc:24
void ArrayGet_rk_bodydowns (float __indexg)
{
	QCPP_ENTERF (25118);
	// float rk_bodydowns[6]; // ... the shoved body's (case 2)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::rk_bodydowns);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::rk_bodydowns + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::rk_bodydowns + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::rk_bodydowns + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::rk_bodydowns + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::rk_bodydowns + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::rk_bodydowns + 5);
	return;
}

// vr_ragknock_test.qc:25
void ArrayGet_rk_staggers (float __indexg)
{
	QCPP_ENTERF (25119);
	// float rk_staggers[6];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::rk_staggers);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::rk_staggers + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::rk_staggers + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::rk_staggers + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::rk_staggers + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::rk_staggers + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::rk_staggers + 5);
	return;
}


// vr_ragknock_test.qc:31
Str VR_RK_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RK_Name);
	// if(c == 0) { return "a light drop"; }
	if (c == 0.0f)
	{
		return qstr::a_light_drop;
	}
	// if(c == 1) { return "a corpse falling beside it"; }
	if (c == 1.0f)
	{
		return qstr::a_corpse_falling_beside_it;
	}
	// if(c == 2) { return "a hard shove into it"; }
	if (c == 2.0f)
	{
		return qstr::a_hard_shove_into_it;
	}
	// if(c == 3) { return "a body falling from height"; }
	if (c == 3.0f)
	{
		return qstr::a_body_falling_from_height;
	}
	// if(c == 4) { return "an ogre struck by a flung corpse"; }
	if (c == 4.0f)
	{
		return qstr::an_ogre_struck_by_a_flung;
	}
	// return "a grunt struck by a flung corpse";
	return qstr::a_grunt_struck_by_a_flung;
}

// vr_ragknock_test.qc:42
glm::vec3 VR_RK_Spot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RK_Spot);
	float s, col, t0;
	glm::vec3 v0;
	// float s = rk_case * RK_TRIALS + rk_trial;
	s = (G->rk_case * G->QVR_HS_LEFT_SHOULDER_HOLSTER_) + G->rk_trial;
	// float col = s - 8 * floor(s / 8);
	t0 = 8.0f * qbi::floor (s / 8.0f);
	col = s - t0;
	// return '1 0 0' * (-1100 + 200 * col) + '0 -1 0' * (150 + 270 * floor(s / 8)) + '0 0 24';
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * (-1100.0f + (200.0f * col));
	t0 = 270.0f * qbi::floor (s / 8.0f);
	return (v0 + (glm::vec3 (0.0f, -1.0f, 0.0f) * (150.0f + t0))) + glm::vec3 (0.0f, 0.0f, 24.0f);
}

// vr_ragknock_test.qc:49
void VR_RK_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RK_Frame);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float j, n, ternary_77511, ternary_77518, flight, stillNow, ternary_77527, bodyDown, settled, done, timedout, t0;
	int p, ternary, ternary_77503, ternary_77507, t, b, ternary_77532, ternary_77533, ternary_77534, ternary_77535,
	    ternary_77536;
	glm::vec3 at, off, pat, from, to, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(mapname != "vrragtriggers")
	if (QI (QCPP_SNE (G->mapname, qstr::vrragtriggers)))
	{
		// VR_AGT_Print(sprintf("ragknock: NOT RUN on %s: map vrragtriggers", mapname));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ragknock_not_run_on_s_map, G->mapname).bits ())));
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// if(rk_step == 0)
	if (G->rk_step == 0.0f)
	{
		// if(rk_case == 0 && rk_trial == 0)
		if ((G->rk_case == 0.0f) && (G->rk_trial == 0.0f))
		{
			// rk_keep_chance = cvar_hget(cvarh_vr_knockdown_chance);
			G->rk_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			// rk_keep_class = cvar_hget(cvarh_vr_kdtrig_test_class);
			G->rk_keep_class = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_class);
			// rk_keep_push = cvar_hget(cvarh_vr_kill_push);
			G->rk_keep_push = qbi::cvar_hget (G->cvarh_vr_kill_push);
			// rk_timeouts = 0;
			G->rk_timeouts = 0.0f;
			// float j = 0;
			j = 0.0f;
			// while(j < RK_CASES)
			for (;;)
			{
				frame.loop ();
				if (!(j < G->QVR_HS_RIGHT_HIP_HOLSTER_))
					break;
				// rk_downs[j] = 0;
				qc::ArraySet_rk_downs (j, 0.0f);
				// rk_bodydowns[j] = 0;
				qc::ArraySet_rk_bodydowns (j, 0.0f);
				// rk_staggers[j] = 0;
				qc::ArraySet_rk_staggers (j, 0.0f);
				// j = j + 1;
				j = j + 1.0f;
			}
			// }
		}
		// if(rk_case >= RK_CASES)
		if (G->rk_case >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// VR_KdTrig_TestClear();
			qc::VR_KdTrig_TestClear ();
			// cvar_set("vr_knockdown_chance", ftos(rk_keep_chance));
			bi::cvar_set (qstr::vr_knockdown_chance, Str (QI (bi::ftos (G->rk_keep_chance).bits ())));
			// cvar_set("vr_kdtrig_test_class", ftos(rk_keep_class));
			bi::cvar_set (qstr::vr_kdtrig_test_class, Str (QI (bi::ftos (G->rk_keep_class).bits ())));
			// cvar_set("vr_kill_push", ftos(rk_keep_push));
			bi::cvar_set (qstr::vr_kill_push, Str (QI (bi::ftos (G->rk_keep_push).bits ())));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// float n = RK_TRIALS;
			n = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			// VR_AGT_Check(sprintf("%s: stands (%g of %g down, %g staggered)", VR_RK_Name(0), rk_downs[0], n, rk_staggers[0]),
			I (OFS_RETURN) = qc::VR_RK_Name (0.0f).id ();
			bi::sprintf (qstr::s_stands_g_of_g_down, F (OFS_RETURN), G->rk_downs[0], n, G->rk_staggers[0]);
			// rk_downs[0] == 0);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[0] == 0.0f));
			// VR_AGT_Check(sprintf("%s: stands (%g of %g down, %g staggered)", VR_RK_Name(1), rk_downs[1], n, rk_staggers[1]),
			I (OFS_RETURN) = qc::VR_RK_Name (1.0f).id ();
			bi::sprintf (qstr::s_stands_g_of_g_down, F (OFS_RETURN), G->rk_downs[1], n, G->rk_staggers[1]);
			// rk_downs[1] == 0);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[1] == 0.0f));
			// VR_AGT_Check(sprintf("%s: both down (the shoved %g, the one behind %g of %g)", VR_RK_Name(2), rk_bodydowns[2],
			I (OFS_RETURN) = qc::VR_RK_Name (2.0f).id ();
			// rk_downs[2], n), rk_bodydowns[2] == n && rk_downs[2] == n);
			bi::sprintf (qstr::s_both_down_the_shoved_g, F (OFS_RETURN), G->rk_bodydowns[2], G->rk_downs[2], n);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->rk_bodydowns[2] == n) && (G->rk_downs[2] == n)));
			// VR_AGT_Check(sprintf("%s: down (%g of %g)", VR_RK_Name(3), rk_downs[3], n), rk_downs[3] == n);
			I (OFS_RETURN) = qc::VR_RK_Name (3.0f).id ();
			bi::sprintf (qstr::s_down_g_of_g, F (OFS_RETURN), G->rk_downs[3], n);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[3] == n));
			// VR_AGT_Check(sprintf("%s: not down (%g of %g down, %g staggered)", VR_RK_Name(4), rk_downs[4], n, rk_staggers[4]),
			I (OFS_RETURN) = qc::VR_RK_Name (4.0f).id ();
			bi::sprintf (qstr::s_not_down_g_of_g, F (OFS_RETURN), G->rk_downs[4], n, G->rk_staggers[4]);
			// rk_downs[4] == 0);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[4] == 0.0f));
			// VR_AGT_Check(sprintf("%s: down (%g of %g, at least %g)", VR_RK_Name(5), rk_downs[5], n, n - 1), rk_downs[5] >= n - 1);
			I (OFS_RETURN) = qc::VR_RK_Name (5.0f).id ();
			bi::sprintf (qstr::s_down_g_of_g_at, F (OFS_RETURN), G->rk_downs[5], n, n - 1.0f);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[5] >= (n - 1.0f)));
			// VR_AGT_Check(sprintf("no trial timed out (%g)", rk_timeouts), rk_timeouts == 0);
			bi::sprintf (qstr::no_trial_timed_out_g, G->rk_timeouts);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_timeouts == 0.0f));
			// rk_case = 0; // (another run starts over)
			G->rk_case = 0.0f;
			// rk_trial = 0;
			G->rk_trial = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// cvar_set("vr_knockdown_chance", rk_case == 2 ? "100" : ftos(rk_keep_chance));
		if (G->rk_case == 2.0f)
		{
			ternary = qstr::n100.id ();
		}
		else
		{
			ternary = bi::ftos (G->rk_keep_chance).id ();
		}
		bi::cvar_set (qstr::vr_knockdown_chance, Str (ternary));
		// cvar_set("vr_kill_push", rk_case == 1 ? "0" : ftos(rk_keep_push));
		if (G->rk_case == 1.0f)
		{
			ternary_77503 = qstr::n0.id ();
		}
		else
		{
			ternary_77503 = bi::ftos (G->rk_keep_push).id ();
		}
		bi::cvar_set (qstr::vr_kill_push, Str (ternary_77503));
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// VR_KdTrig_TestClear();
		qc::VR_KdTrig_TestClear ();
		// vector at = VR_RK_Spot();
		at = qc::VR_RK_Spot ();
		// cvar_set("vr_kdtrig_test_class", rk_case == 4 ? "4" : "0");
		if (G->rk_case == 4.0f)
		{
			ternary_77507 = qstr::n4.id ();
		}
		else
		{
			ternary_77507 = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_kdtrig_test_class, Str (ternary_77507));
		// rk_tgt = VR_KdTrig_TestSpawn(p, at);
		G->rk_tgt = qc::VR_KdTrig_TestSpawn (Ent (p), at);
		// cvar_set("vr_kdtrig_test_class", "0");
		bi::cvar_set (qstr::vr_kdtrig_test_class, qstr::n0);
		// rk_tgt.angles_y = 90; // (facing north, towards the body)
		QSETF (G->rk_tgt, fld::angles_y, 734746, 90.0f);
		// vector off = '0 128 0';
		off = glm::vec3 (0.0f, 128.0f, 0.0f);
		// if(rk_case == 0 || rk_case == 3)
		if ((G->rk_case == 0.0f) || (G->rk_case == 3.0f))
		{
			// off = '0 0 0';
			off = glm::vec3 (0.0f, 0.0f, 0.0f);
			// else if(rk_case == 1)
		}
		else if (G->rk_case == 1.0f)
		{
			// off = '40 0 0';
			off = glm::vec3 (40.0f, 0.0f, 0.0f);
			// else if(rk_case == 2)
		}
		else if (G->rk_case == 2.0f)
		{
			// off = '0 48 0';
			off = glm::vec3 (0.0f, 48.0f, 0.0f);
		}
		// vr_kdt_spawn_grunt = TRUE;
		G->vr_kdt_spawn_grunt = G->TRUE_;
		// rk_body = VR_KdTrig_TestSpawn(p, rk_tgt.origin + off);
		G->rk_body = qc::VR_KdTrig_TestSpawn (Ent (p), E (G->rk_tgt)->origin + off);
		// vr_kdt_spawn_grunt = FALSE;
		G->vr_kdt_spawn_grunt = G->cVR_OffHand;
		// if(rk_case == 0 || rk_case == 3)
		if ((G->rk_case == 0.0f) || (G->rk_case == 3.0f))
		{
			// setorigin(rk_body, rk_tgt.origin + '0 0 72'); // (it comes down on its head and stands there)
			bi::setorigin (G->rk_body, E (G->rk_tgt)->origin + glm::vec3 (0.0f, 0.0f, 72.0f));
			// rk_body.flags = rk_body.flags - (rk_body.flags & FL_ONGROUND);
			t0 = E (G->rk_body)->flags - (float)((int)E (G->rk_body)->flags & (int)G->FL_ONGROUND_);
			G->rk_body.set (&qfields::flags, t0);
		}
		// rk_body.angles_y = rk_case == 1 ? 0 : 270; // (facing south, the way it goes; beside it, facing away: it falls back onto it)
		if (G->rk_case == 1.0f)
		{
			ternary_77511 = 0.0f;
		}
		else
		{
			ternary_77511 = 270.0f;
		}
		QSETF (G->rk_body, fld::angles_y, 734790, ternary_77511);
		// vector pat = rk_tgt.origin + '0 200 0';
		pat = E (G->rk_tgt)->origin + glm::vec3 (0.0f, 200.0f, 0.0f);
		// if(rk_case == 1)
		if (G->rk_case == 1.0f)
		{
			// pat = rk_body.origin + '64 0 0';
			pat = E (G->rk_body)->origin + glm::vec3 (64.0f, 0.0f, 0.0f);
			// else if(rk_case == 2)
		}
		else if (G->rk_case == 2.0f)
		{
			// pat = rk_body.origin + '0 40 0';
			pat = E (G->rk_body)->origin + glm::vec3 (0.0f, 40.0f, 0.0f);
			// else if(rk_case == 4 || rk_case == 5)
		}
		else if ((G->rk_case == 4.0f) || (G->rk_case == 5.0f))
		{
			// pat = rk_body.origin + '-64 0 0';
			pat = E (G->rk_body)->origin + glm::vec3 (-64.0f, 0.0f, 0.0f);
		}
		// setorigin(p, pat);
		bi::setorigin (Ent (p), pat);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// rk_down = 0;
		G->rk_down = 0.0f;
		// rk_bumped = 0;
		G->rk_bumped = 0.0f;
		// rk_still = 0;
		G->rk_still = 0.0f;
		// rk_t0 = time;
		G->rk_t0 = G->time;
		// rk_step = 1;
		G->rk_step = 1.0f;
		// return;
		return;
	}
	// entity t = rk_tgt;
	t = G->rk_tgt.ofs ();
	// entity b = rk_body;
	b = G->rk_body.ofs ();
	// if(rk_step == 1) // (their AI begun: the event)
	if (G->rk_step == 1.0f)
	{
		// if(time < rk_t0 + 0.6)
		if (G->time < (G->rk_t0 + 0.600000024f))
		{
			// return;
			return;
		}
		// t.vr_kdt_bump = 0;
		Ent (t).set (&qfields::vr_kdt_bump, 0.0f);
		// t.vr_kdt_fired = 0;
		Ent (t).set (&qfields::vr_kdt_fired, 0.0f);
		// t.health = 1000; // (nothing in the trial kills it)
		Ent (t).set (&qfields::health, 1000.0f);
		// if(rk_case == 0 || rk_case == 3)
		if ((G->rk_case == 0.0f) || (G->rk_case == 3.0f))
		{
			// if(!VR_Knockdown_Start(b))
			t0 = qc::VR_Knockdown_Start (Ent (b));
			if (!QI (t0))
			{
				// VR_AGT_Print(sprintf("ragknock: %s: the body above could not be knocked down", VR_RK_Name(rk_case)));
				I (OFS_RETURN) = qc::VR_RK_Name (G->rk_case).id ();
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ragknock_s_the_body_above_could, F (OFS_RETURN)).bits ())));
			}
			// VR_AGT_Print(sprintf("ragknock: %s: the body at %.0f over the target's feet (its top %.0f)", VR_RK_Name(rk_case),
			I (OFS_RETURN) = qc::VR_RK_Name (G->rk_case).id ();
			// b.origin_z - t.origin_z, t.absmax_z - t.origin_z));
			t0 = E (b)->origin.z - E (t)->origin.z;
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::ragknock_s_the_body_at_0f, F (OFS_RETURN), t0, E (t)->absmax.z - E (t)->origin.z).bits ())));
			// else if(rk_case == 2)
		}
		else if (G->rk_case == 2.0f)
		{
			// entity oldself = self;
			// self = p;
			const SelfScope selfScope {Ent (p)};
			// vr_bash_exhaust_dmg = 0;
			G->vr_bash_exhaust_dmg = 0.0f;
			// vr_bash_exhaust_push = 0;
			G->vr_bash_exhaust_push = 0.0f;
			// VR_Bash_Hit(b, b.origin, '0 -1 0', QVR_HITKIND_SHOVE, -1, 1, VR_Shove_HandsPush(TRUE));
			F (OFS_RETURN) = qc::VR_Shove_HandsPush (G->TRUE_);
			qc::VR_Bash_Hit (Ent (b),
			                 E (b)->origin,
			                 glm::vec3 (0.0f, -1.0f, 0.0f),
			                 G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
			                 -1.0f,
			                 1.0f,
			                 F (OFS_RETURN));
			// self = oldself;
			// else
			// T_Damage(b, p, p, b.health + 1);
		}
		else
		{
			qc::T_Damage (Ent (b), Ent (p), Ent (p), E (b)->health + 1.0f);
			// rk_t0 = time;
		}
		G->rk_t0 = G->time;
		// rk_step = (rk_case == 3 || rk_case >= 4) ? 2 : 3;
		if ((G->rk_case == 3.0f) || (G->rk_case >= 4.0f))
		{
			ternary_77518 = 2.0f;
		}
		else
		{
			ternary_77518 = 3.0f;
		}
		G->rk_step = ternary_77518;
		// return;
		return;
	}
	// if(rk_step == 2) // (3: the body up over its head; 4, 5: the corpse made, then flung at it)
	if (G->rk_step == 2.0f)
	{
		// if(!isragdoll(b) || (rk_case >= 4 && time < rk_t0 + 1.2))
		t0 = !bi::isragdoll (Ent (b));
		if (!QI (t0))
		{
			t1 = G->rk_case >= 4.0f && G->time < (G->rk_t0 + 1.20000005f);
		}
		if (t0 || t1)
		{
			// if(time > rk_t0 + 5)
			if (G->time > (G->rk_t0 + 5.0f))
			{
				// VR_AGT_Print(sprintf("ragknock: %s: no ragdoll", VR_RK_Name(rk_case)));
				I (OFS_RETURN) = qc::VR_RK_Name (G->rk_case).id ();
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ragknock_s_no_ragdoll, F (OFS_RETURN)).bits ())));
				// rk_step = 3;
				G->rk_step = 3.0f;
			}
			// return;
			return;
		}
		// if(rk_case == 3)
		if (G->rk_case == 3.0f)
		{
			// ragdollfling(b, '0 0 1' * sqrt(2 * cvar_hget(cvarh_sv_gravity) * 140));
			t0 = 2.0f * qbi::cvar_hget (G->cvarh_sv_gravity);
			v0 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::sqrt (t0 * 140.0f);
			bi::ragdollfling (Ent (b), v0);
			// else
			// t.vr_kdt_bump = 0;
		}
		else
		{
			Ent (t).set (&qfields::vr_kdt_bump, 0.0f);
			// vector from = ragdollpoint(b, 0, '0 0 0', TRUE);
			from = bi::ragdollpoint (Ent (b), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), G->TRUE_);
			// vector to = (t.absmin + t.absmax) * 0.5 + '0 0 1' * (0.3 * (t.absmax_z - t.absmin_z)) - from;
			v0 = (E (t)->absmin + E (t)->absmax) * 0.5f;
			to = (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (0.300000012f * (E (t)->absmax.z - E (t)->absmin.z)))) - from;
			// float flight = vlen(to) / 380;
			flight = qbi::vlen (to) / 380.0f;
			// ragdollfling(b, normalize(to) * 380 + '0 0 1' * (0.5 * cvar_hget(cvarh_sv_gravity) * flight));
			v0 = qbi::normalize (to) * 380.0f;
			t0 = 0.5f * qbi::cvar_hget (G->cvarh_sv_gravity);
			bi::ragdollfling (Ent (b), v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (t0 * flight)));
			// rk_t0 = time;
		}
		G->rk_t0 = G->time;
		// rk_step = 3;
		G->rk_step = 3.0f;
		// return;
		return;
	}
	// if(t.vr_kdt_bump == 2 || (t.vr_knockdown == 1 && !t.vr_kd_stagger))
	if (E (t)->vr_kdt_bump == 2.0f || (E (t)->vr_knockdown == 1.0f && !E (t)->vr_kd_stagger))
	{
		// rk_down = 1;
		G->rk_down = 1.0f;
	}
	// rk_bumped = max(rk_bumped, t.vr_kdt_bump);
	G->rk_bumped = qbi::max_ (G->rk_bumped, E (t)->vr_kdt_bump);
	// float stillNow = (isragdoll(b) || b.health <= 0) && vlen(b.origin - rk_last) < 0.5;
	t0 = bi::isragdoll (Ent (b));
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (b)->health <= 0.0f;
	}
	stillNow = (t0 || t1) && qbi::vlen (E (b)->origin - G->rk_last) < 0.5f;
	// rk_still = stillNow ? rk_still + 1 : 0;
	if (stillNow != 0.0f)
	{
		ternary_77527 = G->rk_still + 1.0f;
	}
	else
	{
		ternary_77527 = 0.0f;
	}
	G->rk_still = ternary_77527;
	// rk_last = b.origin;
	G->rk_last = E (b)->origin;
	// float bodyDown = b.vr_knockdown == 1 && !b.vr_kd_stagger;
	bodyDown = E (b)->vr_knockdown == 1.0f && !E (b)->vr_kd_stagger;
	// float settled = time > rk_t0 + 0.5 && rk_still >= 36 && (rk_case != 2 || bodyDown || b.vr_knockdown != 1);
	t1 = G->rk_still >= 36.0f;
	settled = ((G->time > (G->rk_t0 + 0.5f)) && t1) && (((G->rk_case != 2.0f) || bodyDown) || E (b)->vr_knockdown != 1.0f);
	// float done = rk_down && (rk_case != 2 || bodyDown);
	t0 = G->rk_down != 0.0f;
	if (QI (t0))
	{
		t0 = (G->rk_case != 2.0f) || bodyDown;
	}
	done = G->rk_down && t0;
	// float timedout = time > rk_t0 + 6;
	timedout = G->time > (G->rk_t0 + 6.0f);
	// if(!done && !settled && !timedout)
	t0 = (!done) && (!settled);
	if (t0 && (!timedout))
	{
		// return;
		return;
	}
	// if(timedout && !done && !settled)
	if ((timedout && (!done)) && (!settled))
	{
		// rk_timeouts = rk_timeouts + 1;
		G->rk_timeouts = G->rk_timeouts + 1.0f;
	}
	// rk_downs[rk_case] = rk_downs[rk_case] + rk_down;
	qc::ArrayGet_rk_downs (G->rk_case);
	qc::ArraySet_rk_downs (G->rk_case, F (OFS_RETURN) + G->rk_down);
	// rk_bodydowns[rk_case] = rk_bodydowns[rk_case] + bodyDown;
	t0 = (qc::ArrayGet_rk_bodydowns (G->rk_case), F (OFS_RETURN)) + bodyDown;
	qc::ArraySet_rk_bodydowns (G->rk_case, t0);
	// rk_staggers[rk_case] = rk_staggers[rk_case] + (!rk_down && rk_bumped == 1);
	qc::ArrayGet_rk_staggers (G->rk_case);
	qc::ArraySet_rk_staggers (G->rk_case, F (OFS_RETURN) + ((!G->rk_down) && (G->rk_bumped == 1.0f)));
	// VR_AGT_Print(sprintf("ragknock: %s, trial %g: the target %s%s, %.2f s%s", VR_RK_Name(rk_case), rk_trial + 1,
	I (OFS_RETURN) = qc::VR_RK_Name (G->rk_case).id ();
	t0 = G->rk_trial + 1.0f;
	// rk_down ? "down" : rk_bumped == 1 ? "staggered" : "stood", rk_case == 2 ? (bodyDown ? ", the shoved down" :
	t2 = F (OFS_RETURN);
	if (G->rk_down != 0.0f)
	{
		ternary_77532 = qstr::down.id ();
	}
	else
	{
		if (G->rk_bumped == 1.0f)
		{
			ternary_77533 = qstr::staggered.id ();
		}
		else
		{
			ternary_77533 = qstr::stood.id ();
		}
		ternary_77532 = ternary_77533;
	}
	if (G->rk_case == 2.0f)
	{
		if (bodyDown != 0.0f)
		{
			ternary_77534 = qstr::the_shoved_down.id ();
			// ", the shoved up") : "", time - rk_t0, (done || settled) ? "" : " (timed out)"));
		}
		else
		{
			ternary_77534 = qstr::the_shoved_up.id ();
		}
		ternary_77535 = ternary_77534;
	}
	else
	{
		ternary_77535 = qstr::empty.id ();
	}
	t1 = G->time - G->rk_t0;
	if (done || settled)
	{
		ternary_77536 = qstr::empty.id ();
	}
	else
	{
		ternary_77536 = qstr::timed_out.id ();
	}
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::ragknock_s_trial_g_the_target, t2, t0, ternary_77532, ternary_77535, t1, ternary_77536).bits ())));
	// rk_trial = rk_trial + 1;
	G->rk_trial = G->rk_trial + 1.0f;
	// if(rk_trial >= RK_TRIALS)
	if (G->rk_trial >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// rk_trial = 0;
		G->rk_trial = 0.0f;
		// rk_case = rk_case + 1;
		G->rk_case = G->rk_case + 1.0f;
	}
	// rk_step = 0;
	G->rk_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_rk_downs ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_rk_downs (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_rk_bodydowns ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_rk_bodydowns (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_rk_staggers ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_rk_staggers (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_rk_downs ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_rk_downs (F (OFS_PARM0));
}
void ArrayGet_rk_bodydowns ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_rk_bodydowns (F (OFS_PARM0));
}
void ArrayGet_rk_staggers ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_rk_staggers (F (OFS_PARM0));
}
void VR_RK_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RK_Name (F (OFS_PARM0)).id ();
}
void VR_RK_Spot ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RK_Spot ();
	QSETV (OFS_RETURN, r);
}
void VR_RK_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RK_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
