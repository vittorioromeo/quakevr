// vr_ledgeshove_test.cpp -- the game code of QuakeC's vr_ledgeshove_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "gview/vr_ledgeshove_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int lst_vn = 40650;
constexpr int lst_vsum = 40647;
constexpr int lst_n = 40641;
constexpr int lst_gsum = 40644;
constexpr int lst_vlo = 40653;
constexpr int lst_vhi = 40656;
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// vr_ledgeshove_test.qc:38
void ArrayGet_lst_vn (float __indexg)
{
	QCPP_ENTERF (25100);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::lst_vn);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::lst_vn + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::lst_vn + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::lst_vn + 2);
	return;
}

// vr_ledgeshove_test.qc:38
void ArrayGet_lst_vsum (float __indexg)
{
	QCPP_ENTERF (25101);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::lst_vsum);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::lst_vsum + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::lst_vsum + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::lst_vsum + 2);
	return;
}

// vr_ledgeshove_test.qc:36
void ArrayGet_lst_n (float __indexg)
{
	QCPP_ENTERF (25102);
	// float lst_n[3];                    // by strength: trials over
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::lst_n);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::lst_n + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::lst_n + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::lst_n + 2);
	return;
}

// vr_ledgeshove_test.qc:37
void ArrayGet_lst_gsum (float __indexg)
{
	QCPP_ENTERF (25103);
	// float lst_gsum[3];                 // ... grounded units, as a share of the way to the lip
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::lst_gsum);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::lst_gsum + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::lst_gsum + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::lst_gsum + 2);
	return;
}

// vr_ledgeshove_test.qc:38
void ArrayGet_lst_vlo (float __indexg)
{
	QCPP_ENTERF (25104);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::lst_vlo);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::lst_vlo + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::lst_vlo + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::lst_vlo + 2);
	return;
}

// vr_ledgeshove_test.qc:38
void ArrayGet_lst_vhi (float __indexg)
{
	QCPP_ENTERF (25105);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::lst_vhi);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::lst_vhi + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::lst_vhi + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::lst_vhi + 2);
	return;
}

// vr_ledgeshove_test.qc:36
void ArraySet_lst_n (float indexs___, float value___)
{
	QCPP_ENTERF (25106);
	// float lst_n[3];                    // by strength: trials over
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->lst_n[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->lst_n[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->lst_n[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ledgeshove_test.qc:37
void ArraySet_lst_gsum (float indexs___, float value___)
{
	QCPP_ENTERF (25107);
	// float lst_gsum[3];                 // ... grounded units, as a share of the way to the lip
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->lst_gsum[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->lst_gsum[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->lst_gsum[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ledgeshove_test.qc:38
void ArraySet_lst_vlo (float indexs___, float value___)
{
	QCPP_ENTERF (25108);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->lst_vlo[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->lst_vlo[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->lst_vlo[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ledgeshove_test.qc:38
void ArraySet_lst_vhi (float indexs___, float value___)
{
	QCPP_ENTERF (25109);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->lst_vhi[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->lst_vhi[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->lst_vhi[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ledgeshove_test.qc:38
void ArraySet_lst_vsum (float indexs___, float value___)
{
	QCPP_ENTERF (25110);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->lst_vsum[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->lst_vsum[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->lst_vsum[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ledgeshove_test.qc:38
void ArraySet_lst_vn (float indexs___, float value___)
{
	QCPP_ENTERF (25111);
	// float lst_vsum[3], lst_vn[3], lst_vlo[3], lst_vhi[3]; // ... lip speeds
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->lst_vn[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->lst_vn[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->lst_vn[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_ledgeshove_test.qc:40
float LST_Strength (float c)
{
	const FnFrame frame (fnum::LST_Strength);
	float ternary, t0, t1;
	// float(float c) LST_Strength = { return c < 6 ? floor(c / 2) : (c - 6) - 3 * floor((c - 6) / 3); };
	if (c < 6.0f)
	{
		t0 = qbi::floor (c / 2.0f);
		ternary = t0;
		return ternary;
	}
	t0 = c - 6.0f;
	t1 = 3.0f * qbi::floor ((c - 6.0f) / 3.0f);
	ternary = t0 - t1;
	return ternary;
}

// vr_ledgeshove_test.qc:42
float LST_Dist (float c)
{
	const FnFrame frame (fnum::LST_Dist);
	float ternary, ternary_77501, ternary_77502;
	// float(float c) LST_Dist = { return c < 6 ? ((c & 1) ? 72 : 48) : c < 9 ? 24 : 128; };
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
	// float(float c) LST_Zone = { return c < 6 ? 2 : c < 9 ? 1 : 3; };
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
	// string(float s) LST_Name = { return s == 0 ? "one hand" : s == 1 ? "two hands" : "two hands, running"; };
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
	float lo, ternary;
	glm::vec3 a, b;
	// float lo = 0;
	lo = 0.0f;
	// vector a = ragdollpoint(g, ragdolllimbs(g, 6, 6), '0 0 0', 2);
	a = bi::ragdollpoint (g_, bi::ragdolllimbs (g_, 6.0f, 6.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	// vector b = ragdollpoint(g, ragdolllimbs(g, 6, 7), '0 0 0', 2);
	b = bi::ragdollpoint (g_, bi::ragdolllimbs (g_, 6.0f, 7.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	// if(a != '0 0 0') { lo = a_z; }
	if (qvne (a, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		lo = a.z;
	}
	// if(b != '0 0 0') { lo = ((lo != 0) && (lo < b_z)) ? lo : b_z; }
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
	// return lo;
	return lo;
}

// vr_ledgeshove_test.qc:59
void LST_NextTrial ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LST_NextTrial);
	// lst_step = 0;
	G->lst_step = 0.0f;
	// lst_rep = lst_rep + 1;
	G->lst_rep = G->lst_rep + 1.0f;
	// if(lst_rep >= LST_REPS)
	if (G->lst_rep >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// lst_rep = 0;
		G->lst_rep = 0.0f;
		// lst_cell = lst_cell + 1;
		G->lst_cell = G->lst_cell + 1.0f;
	}
	// };
}

// vr_ledgeshove_test.qc:70
void LST_Verdict ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::LST_Verdict);
	float t2 = F (77510); // (read before written on a path: the VM's slot)
	float s, grounded, mean, ternary, share, ternary_77504, m0, m1, m2, t0, t1, t3;
	// VR_AGT_Check(sprintf("each shove's zone its distance's: %g of %g", lst_zone_ok, lst_zone_n), lst_zone_ok == lst_zone_n);
	bi::sprintf (qstr::each_shove_s_zone_its_distance, G->lst_zone_ok, G->lst_zone_n);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->lst_zone_ok == G->lst_zone_n));
	// VR_AGT_Check(sprintf("over the edge (backpedals and topples): %g of %g trials", lst_over_ok, lst_over_n), lst_over_ok >= 0.9 * lst_over_n);
	bi::sprintf (qstr::over_the_edge_backpedals_and_topples, G->lst_over_ok, G->lst_over_n);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->lst_over_ok >= (0.899999976f * G->lst_over_n)));
	// float grounded = TRUE;
	grounded = G->TRUE_;
	// for(s = 0; s < 3; s = s + 1)
	s = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(s < 3.0f))
			break;
		// float mean = lst_vn[s] > 0 ? lst_vsum[s] / lst_vn[s] : 0;
		t0 = (qc::ArrayGet_lst_vn (s), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			qc::ArrayGet_lst_vsum (s);
			t0 = F (OFS_RETURN);
			ternary = t0 / (qc::ArrayGet_lst_vn (s), F (OFS_RETURN));
		}
		else
		{
			ternary = 0.0f;
		}
		mean = ternary;
		// float share = lst_n[s] > 0 ? lst_gsum[s] / lst_n[s] : 0;
		t0 = (qc::ArrayGet_lst_n (s), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			qc::ArrayGet_lst_gsum (s);
			t0 = F (OFS_RETURN);
			ternary_77504 = t0 / (qc::ArrayGet_lst_n (s), F (OFS_RETURN));
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		share = ternary_77504;
		// LST_Name(s), lst_n[s], share * 100, mean, lst_vlo[s], lst_vhi[s]));
		I (OFS_RETURN) = qc::LST_Name (s).id ();
		t0 = F (OFS_RETURN);
		qc::ArrayGet_lst_n (s);
		t1 = share * 100.0f;
		t2 = F (OFS_RETURN);
		qc::ArrayGet_lst_vlo (s);
		t3 = F (OFS_RETURN);
		qc::ArrayGet_lst_vhi (s);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_over_g_on_its_feet, t0, t2, t1, mean, t3, F (OFS_RETURN)).bits ())));
		// grounded = (grounded && (share >= 0.75));
		grounded = grounded && (share >= 0.75f);
		// VR_AGT_Check(sprintf("%s: lip speeds vary (%.0f to %.0f u/s)", LST_Name(s), lst_vlo[s], lst_vhi[s]), lst_vhi[s] - lst_vlo[s] >= 10);
		I (OFS_RETURN) = qc::LST_Name (s).id ();
		t0 = F (OFS_RETURN);
		qc::ArrayGet_lst_vlo (s);
		t1 = F (OFS_RETURN);
		qc::ArrayGet_lst_vhi (s);
		bi::sprintf (qstr::s_lip_speeds_vary_0f_to, t0, t1, F (OFS_RETURN));
		t0 = F (OFS_RETURN);
		qc::ArrayGet_lst_vhi (s);
		t1 = F (OFS_RETURN);
		t1 = t1 - (qc::ArrayGet_lst_vlo (s), F (OFS_RETURN));
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 >= 10.0f));
		// }
		s = s + 1.0f;
	}
	// VR_AGT_Check("on its feet at least 75% of the way to the lip, every strength", grounded);
	qc::VR_AGT_Check (qstr::on_its_feet_at_least_75, grounded);
	// float m0 = lst_vsum[0] / max(1, lst_vn[0]);
	m0 = G->lst_vsum[0] / qbi::max_ (1.0f, G->lst_vn[0]);
	// float m1 = lst_vsum[1] / max(1, lst_vn[1]);
	m1 = G->lst_vsum[1] / qbi::max_ (1.0f, G->lst_vn[1]);
	// float m2 = lst_vsum[2] / max(1, lst_vn[2]);
	m2 = G->lst_vsum[2] / qbi::max_ (1.0f, G->lst_vn[2]);
	// VR_AGT_Check(sprintf("the launch differs by strength: %.0f, %.0f, %.0f u/s", m0, m1, m2), ((m1 - m0) >= 15) && ((m2 - m1) >= 15));
	bi::sprintf (qstr::the_launch_differs_by_strength_0f, m0, m1, m2);
	t0 = (m1 - m0) >= 15.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = (m2 - m1) >= 15.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// VR_AGT_Check(sprintf("shoved away from the edge: %g of %g stayed up", lst_away_ok, LST_REPS), lst_away_ok == LST_REPS);
	bi::sprintf (qstr::shoved_away_from_the_edge_g, G->lst_away_ok, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->lst_away_ok == G->QVR_HS_RIGHT_HIP_HOLSTER_));
	// };
}

// vr_ledgeshove_test.qc:93
void VR_LST_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LST_Frame);
	float t1 = F (77553); // (read before written on a path: the VM's slot)
	float away, d, ternary, ternary_77510, s, ternary_77513, hand, ternary_77515, want, zoneOk, ternary_77521, x, gone,
	    shin, pelvisUp, sunk, ternary_77531, ternary_77535, fell, back, lying, timedout, strength, ternary_77541, share,
	    ternary_77545, ternary_77546, ternary_77547, ternary_77548, t0;
	int p, g_, ternary_77522, ternary_77542, ternary_77543, ternary_77549, ternary_77550, ternary_77551;
	glm::vec3 at, ternary_77507, ternary_77516, pelvisAt, step;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(mapname != "vrclimb")
	if (QI (QCPP_SNE (G->mapname, qstr::vrclimb)))
	{
		// VR_AGT_Print(sprintf("ledge shove: NOT RUN on %s: map vrclimb", mapname));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ledge_shove_not_run_on_s, G->mapname).bits ())));
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// float away = lst_cell >= LST_CELLS;
	away = G->lst_cell >= G->IID_EMPATHY_SHIELDS_;
	// float d = away ? 96 : LST_Dist(lst_cell);
	if (away != 0.0f)
	{
		ternary = 96.0f;
	}
	else
	{
		ternary = qc::LST_Dist (G->lst_cell);
	}
	d = ternary;
	// if(lst_step == 0)
	if (G->lst_step == 0.0f)
	{
		// if(lst_cell > LST_CELLS)
		if (G->lst_cell > G->IID_EMPATHY_SHIELDS_)
		{
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// LST_Verdict();
			qc::LST_Verdict ();
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// vr_test_shove_run = 0;
			G->vr_test_shove_run = 0.0f;
			// cvar_set("vr_knockdown_chance", ftos(lst_keep_chance));
			bi::cvar_set (qstr::vr_knockdown_chance, Str (QI (bi::ftos (G->lst_keep_chance).bits ())));
			// localcmd(sprintf("tune vr_knockdown_ledge_topple %g\ntune vr_knockdown_ledge_backpedal_reach %g\n", lst_keep_topple, lst_keep_reach));
			bi::localcmd (bi::sprintf (qstr::tune_vr_knockdown_ledge_topple_g, G->lst_keep_topple, G->lst_keep_reach));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// if(lst_cell == 0 && lst_rep == 0)
		if ((G->lst_cell == 0.0f) && (G->lst_rep == 0.0f))
		{
			// lst_keep_chance = cvar_hget(cvarh_vr_knockdown_chance);
			G->lst_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			// cvar_set("vr_knockdown_chance", "100");
			bi::cvar_set (qstr::vr_knockdown_chance, qstr::n100);
			// lst_keep_topple = cvar_hget(cvarh_vr_knockdown_ledge_topple);
			G->lst_keep_topple = qbi::cvar_hget (G->cvarh_vr_knockdown_ledge_topple);
			// lst_keep_reach = cvar_hget(cvarh_vr_knockdown_ledge_backpedal_reach);
			G->lst_keep_reach = qbi::cvar_hget (G->cvarh_vr_knockdown_ledge_backpedal_reach);
			// localcmd("tune vr_knockdown_ledge_topple 32\ntune vr_knockdown_ledge_backpedal_reach 80\n"); // (tunables; the first shove is 0.4 s on)
			bi::localcmd (qstr::tune_vr_knockdown_ledge_topple_32);
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vector at = '0 0 0';
		at = glm::vec3 (0.0f, 0.0f, 0.0f);
		// at_x = LST_LIP + d;
		at.x = G->HIT_NEAR_ + d;
		// at_y = 240 + 60 * lst_rep; // (along the ledge: no lip is quite the same place)
		at.y = 240.0f + (60.0f * G->lst_rep);
		// at_z = LST_TOP + 24;
		at.z = 72.0f;
		// setorigin(p, at + (away ? '-48 0 0' : '48 0 0'));
		if (away != 0.0f)
		{
			ternary_77507 = glm::vec3 (-48.0f, 0.0f, 0.0f);
		}
		else
		{
			ternary_77507 = glm::vec3 (48.0f, 0.0f, 0.0f);
		}
		bi::setorigin (Ent (p), at + ternary_77507);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 40);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 40.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// setorigin(g, at);
		bi::setorigin (Ent (g_), at);
		// g.angles_y = away ? 180 : 0; // (facing the shover)
		if (away != 0.0f)
		{
			ternary_77510 = 180.0f;
		}
		else
		{
			ternary_77510 = 0.0f;
		}
		QSETF (g_, fld::angles_y, 733731, ternary_77510);
		// lst_t0 = time;
		G->lst_t0 = G->time;
		// lst_step = 1;
		G->lst_step = 1.0f;
		// return;
		return;
	}
	// if(lst_step == 1)
	if (G->lst_step == 1.0f)
	{
		// if(!g.takedamage || time < lst_t0 + 0.4)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t1 = G->time < (G->lst_t0 + 0.400000006f);
		}
		if (t0 || t1)
		{
			// return; // (started)
			return;
		}
		// if(g.vr_wp_pack)
		if (E (g_)->vr_wp_pack)
		{
			// remove(g.vr_wp_pack); // (as vr_armedgrunt_impact_test.qc)
			bi::remove (E (g_)->vr_wp_pack);
			// g.vr_wp_pack = world;
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// g.health = 2000; // (the fall never kills it)
		Ent (g_).set (&qfields::health, 2000.0f);
		// float s = LST_Strength(lst_cell);
		s = qc::LST_Strength (G->lst_cell);
		// lst_z0 = g.origin_z;
		G->lst_z0 = E (g_)->origin.z;
		// lst_last = g.origin;
		G->lst_last = E (g_)->origin;
		// lst_air = 0;
		G->lst_air = 0.0f;
		// lst_flying = FALSE;
		G->lst_flying = G->cVR_OffHand;
		// lst_pelvis0 = 0;
		G->lst_pelvis0 = 0.0f;
		// lst_grounded = 0;
		G->lst_grounded = 0.0f;
		// lst_lipv = -1;
		G->lst_lipv = -1.0f;
		// lst_still = 0;
		G->lst_still = 0.0f;
		// entity oldself = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// vr_bash_exhaust_dmg = 0;
			G->vr_bash_exhaust_dmg = 0.0f;
			// vr_bash_exhaust_push = 0;
			G->vr_bash_exhaust_push = 0.0f;
			// vr_test_shove_run = (!away && s == 2) ? 200 : 0;
			if ((!away) && (s == 2.0f))
			{
				ternary_77513 = 200.0f;
			}
			else
			{
				ternary_77513 = 0.0f;
			}
			G->vr_test_shove_run = ternary_77513;
			// float hand = (!away && s == 0) ? 0 : -1;
			t1 = s == 0.0f;
			if ((!away) && t1)
			{
				ternary_77515 = 0.0f;
			}
			else
			{
				ternary_77515 = -1.0f;
			}
			hand = ternary_77515;
			// vr_kd_ledge_zone = -1;
			G->vr_kd_ledge_zone = -1.0f;
			// VR_Bash_Hit(g, g.origin, away ? '1 0 0' : '-1 0 0', QVR_HITKIND_SHOVE, hand, 1, VR_Shove_HandsPush(hand == -1));
			if (away != 0.0f)
			{
				ternary_77516 = glm::vec3 (1.0f, 0.0f, 0.0f);
			}
			else
			{
				ternary_77516 = glm::vec3 (-1.0f, 0.0f, 0.0f);
			}
			F (OFS_RETURN) = qc::VR_Shove_HandsPush (float (hand == -1.0f));
			qc::VR_Bash_Hit (Ent (g_), E (g_)->origin, ternary_77516, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, hand, 1.0f, F (OFS_RETURN));
			// if(!away)
			if (!QI (away))
			{
				// float want = LST_Zone(lst_cell);
				want = qc::LST_Zone (G->lst_cell);
				// float zoneOk = vr_kd_ledge_zone == want || (want == 3 && vr_kd_ledge_zone == 0);
				t0 = G->vr_kd_ledge_zone == want;
				if (!QI (t0))
				{
					t1 = (want == 3.0f) && (G->vr_kd_ledge_zone == 0.0f);
				}
				zoneOk = t0 || t1;
				// lst_zone_n = lst_zone_n + 1;
				G->lst_zone_n = G->lst_zone_n + 1.0f;
				// lst_zone_ok = lst_zone_ok + (zoneOk ? 1 : 0);
				if (zoneOk != 0.0f)
				{
					ternary_77521 = 1.0f;
				}
				else
				{
					ternary_77521 = 0.0f;
				}
				G->lst_zone_ok = G->lst_zone_ok + ternary_77521;
				// VR_AGT_Print(sprintf("%s, %g from the lip: zone %g (edge %.0f on)%s", LST_Name(s), d, vr_kd_ledge_zone,
				I (OFS_RETURN) = qc::LST_Name (s).id ();
				// vr_kd_ledge_edge, zoneOk ? "" : sprintf(", WANTED %g", want)));
				t1 = F (OFS_RETURN);
				if (zoneOk != 0.0f)
				{
					ternary_77522 = qstr::empty.id ();
				}
				else
				{
					ternary_77522 = bi::sprintf (qstr::wanted_g, want).id ();
				}
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::s_g_from_the_lip_zone, t1, d, G->vr_kd_ledge_zone, G->vr_kd_ledge_edge, ternary_77522)
				        .bits ())));
			}
			// self = oldself;
		}
		// vr_test_shove_run = 0;
		G->vr_test_shove_run = 0.0f;
		// lst_shin0 = LST_ShinZ(g);
		G->lst_shin0 = qc::LST_ShinZ (Ent (g_));
		// lst_t0 = time;
		G->lst_t0 = G->time;
		// lst_step = 2;
		G->lst_step = 2.0f;
		// return;
		return;
	}
	// float x = g.origin_x;
	x = E (g_)->origin.x;
	// float gone = x < LST_LIP; // (its middle past the lip)
	gone = x < G->HIT_NEAR_;
	// if(!gone && !lst_flying)
	t1 = !G->lst_flying;
	if ((!gone) && t1)
	{
		// float shin = LST_ShinZ(g);
		shin = qc::LST_ShinZ (Ent (g_));
		// if(lst_shin0 == 0)
		if (G->lst_shin0 == 0.0f)
		{
			// lst_shin0 = shin;
			G->lst_shin0 = shin;
		}
		// vector pelvisAt = ragdollpoint(g, 0, '0 0 0', 2);
		pelvisAt = bi::ragdollpoint (Ent (g_), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		// float pelvisUp = pelvisAt_z - LST_TOP;
		pelvisUp = pelvisAt.z - G->VR_MELEE_RIBS_;
		// lst_pelvis0 = max(lst_pelvis0, pelvisUp);
		G->lst_pelvis0 = qbi::max_ (G->lst_pelvis0, pelvisUp);
		// float sunk = pelvisUp < LST_SAG * lst_pelvis0;
		sunk = pelvisUp < (G->cVR_Forcegrab_AfterFoe * G->lst_pelvis0);
		// lst_air = (((shin != 0) && (shin > lst_shin0 + LST_FOOT)) || sunk) ? lst_air + 1 : 0;
		t0 = shin != 0.0f;
		if (QI (t0))
		{
			t1 = shin > (G->lst_shin0 + G->FL_CLIENT_);
		}
		if ((t0 && t1) || sunk)
		{
			ternary_77531 = G->lst_air + 1.0f;
		}
		else
		{
			ternary_77531 = 0.0f;
		}
		G->lst_air = ternary_77531;
		// lst_flying = ((lst_air >= LST_AIRFRAMES) || !isragdoll(g));
		t0 = G->lst_air >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI (t0))
		{
			t1 = !bi::isragdoll (Ent (g_));
		}
		G->lst_flying = t0 || t1;
		// if(!lst_flying)
		if (!QI (G->lst_flying))
		{
			// lst_grounded = max(lst_grounded, LST_LIP + d - x);
			G->lst_grounded = qbi::max_ (G->lst_grounded, (G->HIT_NEAR_ + d) - x);
		}
		// if(gone && lst_lipv < 0)
	}
	if (gone && (G->lst_lipv < 0.0f))
	{
		// vector step = g.origin - lst_last;
		step = E (g_)->origin - G->lst_last;
		// step_z = 0;
		step.z = 0.0f;
		// lst_lipv = vlen(step) * 72; // (fast mode: a frame is 1/72 s of game time)
		G->lst_lipv = qbi::vlen (step) * 72.0f;
		// if(frametime > 0)
		if (G->frametime > 0.0f)
		{
			// lst_lipv = vlen(step) / frametime;
			G->lst_lipv = qbi::vlen (step) / G->frametime;
		}
		// lst_still = vlen(g.origin - lst_last) < 0.5 ? lst_still + 1 : 0;
	}
	t0 = qbi::vlen (E (g_)->origin - G->lst_last) < 0.5f;
	if (QI (t0))
	{
		ternary_77535 = G->lst_still + 1.0f;
	}
	else
	{
		ternary_77535 = 0.0f;
	}
	G->lst_still = ternary_77535;
	// lst_last = g.origin;
	G->lst_last = E (g_)->origin;
	// float fell = g.origin_z < lst_z0 - 64;
	fell = E (g_)->origin.z < (G->lst_z0 - 64.0f);
	// float back = g.vr_knockdown != 1; // (up again)
	back = E (g_)->vr_knockdown != 1.0f;
	// float lying = ((!g.vr_kd_stagger) && (lst_still >= 72));
	lying = (!E (g_)->vr_kd_stagger) && (G->lst_still >= 72.0f);
	// float timedout = time > lst_t0 + 6;
	timedout = G->time > (G->lst_t0 + 6.0f);
	// if(!fell && !back && !lying && !timedout)
	t0 = (!fell) && (!back);
	t0 = t0 && (!lying);
	if (t0 && (!timedout))
	{
		// return;
		return;
	}
	// float strength = LST_Strength(lst_cell);
	strength = qc::LST_Strength (G->lst_cell);
	// if(away)
	if (away != 0.0f)
	{
		// lst_away_ok = lst_away_ok + (fell ? 0 : 1);
		if (fell != 0.0f)
		{
			ternary_77541 = 0.0f;
		}
		else
		{
			ternary_77541 = 1.0f;
		}
		G->lst_away_ok = G->lst_away_ok + ternary_77541;
		// VR_AGT_Print(sprintf("away %g: %s, at x %.0f", lst_rep, fell ? "FELL" : "stayed up", x));
		if (fell != 0.0f)
		{
			ternary_77542 = qstr::fell.id ();
		}
		else
		{
			ternary_77542 = qstr::stayed_up.id ();
		}
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::away_g_s_at_x_0f, G->lst_rep, ternary_77542, x).bits ())));
		// else if(lst_cell >= 9)
	}
	else if (G->lst_cell >= 9.0f)
	{
		// VR_AGT_Print(sprintf("%s, %g from the lip (too far), %g: %s", LST_Name(strength), d, lst_rep, fell ? "went over" : "stayed up"));
		I (OFS_RETURN) = qc::LST_Name (strength).id ();
		t1 = F (OFS_RETURN);
		if (fell != 0.0f)
		{
			ternary_77543 = qstr::went_over.id ();
		}
		else
		{
			ternary_77543 = qstr::stayed_up.id ();
		}
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_g_from_the_lip_too, t1, d, G->lst_rep, ternary_77543).bits ())));
		// else
		// lst_over_n = lst_over_n + 1;
	}
	else
	{
		G->lst_over_n = G->lst_over_n + 1.0f;
		// if(fell)
		if (fell != 0.0f)
		{
			// float share = min(1, lst_grounded / d);
			share = qbi::min_ (1.0f, G->lst_grounded / d);
			// lst_over_ok = lst_over_ok + 1;
			G->lst_over_ok = G->lst_over_ok + 1.0f;
			// lst_n[strength] = lst_n[strength] + (lst_cell < 6 ? 1 : 0);
			qc::ArrayGet_lst_n (strength);
			t1 = F (OFS_RETURN);
			if (G->lst_cell < 6.0f)
			{
				ternary_77545 = 1.0f;
			}
			else
			{
				ternary_77545 = 0.0f;
			}
			qc::ArraySet_lst_n (strength, t1 + ternary_77545);
			// lst_gsum[strength] = lst_gsum[strength] + (lst_cell < 6 ? share : 0); // (backpedals: the topples are launched)
			qc::ArrayGet_lst_gsum (strength);
			t1 = F (OFS_RETURN);
			if (G->lst_cell < 6.0f)
			{
				ternary_77546 = share;
			}
			else
			{
				ternary_77546 = 0.0f;
			}
			qc::ArraySet_lst_gsum (strength, t1 + ternary_77546);
			// if(lst_lipv >= 0 && lst_cell < 6 && (lst_cell & 1) == 0) // (from the same distance: how much of the shove is left)
			t1 = G->lst_cell < 6.0f;
			t0 = (G->lst_lipv >= 0.0f) && t1;
			if (QI (t0))
			{
				t1 = (float)((int)G->lst_cell & (int)1.0f) == 0.0f;
			}
			if (t0 && t1)
			{
				// lst_vlo[strength] = lst_vn[strength] > 0 ? min(lst_vlo[strength], lst_lipv) : lst_lipv;
				t0 = (qc::ArrayGet_lst_vn (strength), F (OFS_RETURN)) > 0.0f;
				if (QI (t0))
				{
					F (OFS_PARM0) = (qc::ArrayGet_lst_vlo (strength), F (OFS_RETURN));
					F (OFS_PARM1) = G->lst_lipv;
					QCPP_BUILTIN (734032, 2, 57); // min
					ternary_77547 = F (OFS_RETURN);
				}
				else
				{
					ternary_77547 = G->lst_lipv;
				}
				qc::ArraySet_lst_vlo (strength, ternary_77547);
				// lst_vhi[strength] = lst_vn[strength] > 0 ? max(lst_vhi[strength], lst_lipv) : lst_lipv;
				t0 = (qc::ArrayGet_lst_vn (strength), F (OFS_RETURN)) > 0.0f;
				if (QI (t0))
				{
					F (OFS_PARM0) = (qc::ArrayGet_lst_vhi (strength), F (OFS_RETURN));
					F (OFS_PARM1) = G->lst_lipv;
					QCPP_BUILTIN (734048, 2, 58); // max
					ternary_77548 = F (OFS_RETURN);
				}
				else
				{
					ternary_77548 = G->lst_lipv;
				}
				qc::ArraySet_lst_vhi (strength, ternary_77548);
				// lst_vsum[strength] = lst_vsum[strength] + lst_lipv;
				qc::ArrayGet_lst_vsum (strength);
				qc::ArraySet_lst_vsum (strength, F (OFS_RETURN) + G->lst_lipv);
				// lst_vn[strength] = lst_vn[strength] + 1;
				t0 = (qc::ArrayGet_lst_vn (strength), F (OFS_RETURN)) + 1.0f;
				qc::ArraySet_lst_vn (strength, t0);
			}
			// VR_AGT_Print(sprintf("%s, %g from the lip, %g: %s in %.2f s, on its feet %.0f units, lip speed %.0f u/s", LST_Name(strength), d, lst_rep,
		}
		// fell ? "over" : back ? "STAYED (up again)" : lying ? "STAYED (lying on top)" : "STAYED (timed out)", time - lst_t0, lst_grounded, lst_lipv));
		t1 = qc::LST_Name (strength).bits ();
		if (fell != 0.0f)
		{
			ternary_77549 = qstr::over.id ();
		}
		else
		{
			if (back != 0.0f)
			{
				ternary_77550 = qstr::stayed_up_again.id ();
			}
			else
			{
				if (lying != 0.0f)
				{
					ternary_77551 = qstr::stayed_lying_on_top.id ();
				}
				else
				{
					ternary_77551 = qstr::stayed_timed_out.id ();
				}
				ternary_77550 = ternary_77551;
			}
			ternary_77549 = ternary_77550;
		}
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::s_g_from_the_lip_g, t1, d, G->lst_rep, ternary_77549, G->time - G->lst_t0, G->lst_grounded, G->lst_lipv)
		        .bits ())));
		// LST_NextTrial();
	}
	qc::LST_NextTrial ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_lst_vn ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_lst_vn (F (OFS_PARM0));
}
void ArrayGet_lst_vsum ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_lst_vsum (F (OFS_PARM0));
}
void ArrayGet_lst_n ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_lst_n (F (OFS_PARM0));
}
void ArrayGet_lst_gsum ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_lst_gsum (F (OFS_PARM0));
}
void ArrayGet_lst_vlo ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_lst_vlo (F (OFS_PARM0));
}
void ArrayGet_lst_vhi ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_lst_vhi (F (OFS_PARM0));
}
void ArraySet_lst_n ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_lst_n (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_lst_gsum ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_lst_gsum (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_lst_vlo ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_lst_vlo (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_lst_vhi ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_lst_vhi (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_lst_vsum ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_lst_vsum (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_lst_vn ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_lst_vn (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void LST_Strength ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::LST_Strength (F (OFS_PARM0));
}
void LST_Dist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::LST_Dist (F (OFS_PARM0));
}
void LST_Zone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::LST_Zone (F (OFS_PARM0));
}
void LST_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::LST_Name (F (OFS_PARM0)).id ();
}
void LST_ShinZ ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::LST_ShinZ (Ent (I (OFS_PARM0)));
}
void LST_NextTrial ()
{
	float* const qg = qcvm->globals;
	qc::LST_NextTrial ();
	QCPP_DONEG ();
}
void LST_Verdict ()
{
	float* const qg = qcvm->globals;
	qc::LST_Verdict ();
	QCPP_DONEG ();
}
void VR_LST_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_LST_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
