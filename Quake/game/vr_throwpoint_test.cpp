// vr_throwpoint_test.cpp -- the game code of QuakeC's vr_throwpoint_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_throwpoint_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_tp_hit = 17426;
constexpr int vr_tp_anyb = 17406;
constexpr int vr_tp_spunsw = 17412;
constexpr int vr_tp_angsum = 17441;
constexpr int vr_tp_tumble = 17456;
constexpr int vr_tp_tumblesw = 17415;
constexpr int vr_tp_axeang = 17462;
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_TP_OpenYaw = 4378;
constexpr int VR_TP_Tune = 4379;
constexpr int VR_TP_Begin = 4380;
constexpr int VR_TP_Set = 4381;
constexpr int VR_TP_Count = 4382;
constexpr int VR_TP_Angle = 4383;
constexpr int VR_TP_Line = 4384;
constexpr int VR_TP_Frac = 4385;
constexpr int VR_TP_Throw = 4386;
constexpr int VR_TP_Frame = 4387;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm axes_fly_the_same_in_every {60349}; // "axes fly the same in every pass (spin %.3f, %.3f, %.3f ra..."
constexpr game::StrImm axes_spin_2f_2f_2f_rad {60342}; // "; axes' spin %.2f, %.2f, %.2f rad/s; %g touched first\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm daggers_let_go_any_way_settle {60352}; // "daggers let go any way settle point first in most throws ..."
constexpr game::StrImm daggers_off_g_on_g_extreme {60351}; // " daggers off %g, on %g, extreme %g of %g (mean %.0f degre..."
constexpr game::StrImm every_throw_read_in_the_air {60343}; // "every throw read in the air at %g m (%g touched something..."
constexpr game::StrImm gibthrow {60310}; // "gibthrow"
constexpr game::StrImm gibthrow_throw_g_set_g_pass {60326}; // "gibthrow: throw %g (set %g, pass %g): %.1f degrees off it..."
constexpr game::StrImm good {60338}; // "good"
constexpr game::StrImm good_throws_settle_point_first_more {60344}; // "good throws settle point first more often (%g of %g, %g w..."
constexpr game::StrImm in_the_air {60328}; // "in the air"
constexpr game::StrImm mean_0f_0f_0f_degrees_off {60340}; // " (mean %.0f, %.0f, %.0f degrees off)\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_0f_u_out_0f_u {60327}; // " %s (%.0f u out, %.0f u up, %.2f s)\n"
constexpr game::StrImm s_any_way_throws_point_first {60350}; // "%s: any way throws point first: swords off %g, on %g, ext..."
constexpr game::StrImm s_s_throws_point_first_within {60337}; // "%s: %s throws point first (within %g degrees at 3 and 5 m..."
constexpr game::StrImm s_spun_throws_tumble_across_the {60341}; // "%s: spun throws' tumble across the blade %.1f, %.1f, %.1f..."
constexpr game::StrImm spun {60339}; // "spun"
constexpr game::StrImm spun_sword_throws_stay_a_tumble {60346}; // "spun sword throws stay a tumble (%g point first, %g witho..."
constexpr game::StrImm the_extreme_settings_steady_even_spun {60347}; // "the extreme settings steady even spun throws (%g of %g) a..."
constexpr game::StrImm touched_first {60329}; // "(touched first)"
constexpr game::StrImm tune_vr_throw_point_align_g {60309}; // "tune vr_throw_point_align %g\ntune vr_throw_point_spin %g..."
constexpr game::StrImm vr {57195}; // "vr"
constexpr game::StrImm vr_style_overhand_throws_most_point {60345}; // "VR-style overhand throws: most point first (%g of %g, %g ..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_throwpoint_test.qc:43
void ArraySet_vr_tp_hit (float indexs___, float value___)
{
	QCPP_ENTERF (24906);
	// float vr_tp_hit[15];     // point first at the read: [set * 3 + pass] counts
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_tp_hit[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_tp_hit[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_tp_hit[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_tp_hit[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_tp_hit[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_tp_hit[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_tp_hit[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_tp_hit[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_tp_hit[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_tp_hit[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_tp_hit[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_tp_hit[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_tp_hit[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_tp_hit[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_tp_hit[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_throwpoint_test.qc:44
void ArraySet_vr_tp_angsum (float indexs___, float value___)
{
	QCPP_ENTERF (24907);
	// float vr_tp_angsum[15];  // its angles summed (degrees)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 15.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_tp_angsum[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_tp_angsum[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_tp_angsum[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_tp_angsum[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_tp_angsum[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_tp_angsum[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_tp_angsum[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_tp_angsum[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_tp_angsum[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_tp_angsum[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_tp_angsum[10] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 12.0f)
			{
				G->vr_tp_angsum[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_tp_angsum[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_tp_angsum[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_tp_angsum[14] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_throwpoint_test.qc:45
void ArraySet_vr_tp_tumble (float indexs___, float value___)
{
	QCPP_ENTERF (24908);
	// float vr_tp_tumble[6];   // the spun set's tumble across the blade at the read summed (rad/s), [pass]; the axes' spin [3 + pass]
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_tp_tumble[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_tp_tumble[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_tp_tumble[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->vr_tp_tumble[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_tp_tumble[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_tp_tumble[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_throwpoint_test.qc:34
void ArraySet_vr_tp_anyb (float indexs___, float value___)
{
	QCPP_ENTERF (24909);
	// float vr_tp_anyb[6];     // the any set's point first: [blade * 3 + pass] (blade 0 the sword, 1 the dagger)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_tp_anyb[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_tp_anyb[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_tp_anyb[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->vr_tp_anyb[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_tp_anyb[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_tp_anyb[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_throwpoint_test.qc:35
void ArraySet_vr_tp_spunsw (float indexs___, float value___)
{
	QCPP_ENTERF (24910);
	// float vr_tp_spunsw[3];   // the spun set's swords point first, [pass] (the dagger, throw_point, steadies even a spin)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_tp_spunsw[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_tp_spunsw[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_tp_spunsw[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_throwpoint_test.qc:36
void ArraySet_vr_tp_tumblesw (float indexs___, float value___)
{
	QCPP_ENTERF (24911);
	// float vr_tp_tumblesw[3]; // and their tumble summed
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_tp_tumblesw[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_tp_tumblesw[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_tp_tumblesw[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_throwpoint_test.qc:43
void ArrayGet_vr_tp_hit (float __indexg)
{
	QCPP_ENTERF (24912);
	// float vr_tp_hit[15];     // point first at the read: [set * 3 + pass] counts
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_tp_hit);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_tp_hit + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_tp_hit + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_tp_hit + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_tp_hit + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_tp_hit + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_tp_hit + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_tp_hit + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_tp_hit + 14);
	return;
}

// vr_throwpoint_test.qc:34
void ArrayGet_vr_tp_anyb (float __indexg)
{
	QCPP_ENTERF (24913);
	// float vr_tp_anyb[6];     // the any set's point first: [blade * 3 + pass] (blade 0 the sword, 1 the dagger)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_tp_anyb);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_tp_anyb + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_tp_anyb + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::vr_tp_anyb + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_tp_anyb + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_tp_anyb + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::vr_tp_anyb + 5);
	return;
}

// vr_throwpoint_test.qc:35
void ArrayGet_vr_tp_spunsw (float __indexg)
{
	QCPP_ENTERF (24914);
	// float vr_tp_spunsw[3];   // the spun set's swords point first, [pass] (the dagger, throw_point, steadies even a spin)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_tp_spunsw);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_tp_spunsw + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_tp_spunsw + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_tp_spunsw + 2);
	return;
}

// vr_throwpoint_test.qc:44
void ArrayGet_vr_tp_angsum (float __indexg)
{
	QCPP_ENTERF (24915);
	// float vr_tp_angsum[15];  // its angles summed (degrees)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_tp_angsum);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_tp_angsum + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_tp_angsum + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 6);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_tp_angsum + 10);
				return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_tp_angsum + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_tp_angsum + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_tp_angsum + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_tp_angsum + 14);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 15.0f));
	QCPP_RETURNG (g::vr_tp_angsum + 14);
	return;
}

// vr_throwpoint_test.qc:45
void ArrayGet_vr_tp_tumble (float __indexg)
{
	QCPP_ENTERF (24916);
	// float vr_tp_tumble[6];   // the spun set's tumble across the blade at the read summed (rad/s), [pass]; the axes' spin [3 + pass]
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_tp_tumble);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_tp_tumble + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_tp_tumble + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::vr_tp_tumble + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_tp_tumble + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_tp_tumble + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::vr_tp_tumble + 5);
	return;
}

// vr_throwpoint_test.qc:36
void ArrayGet_vr_tp_tumblesw (float __indexg)
{
	QCPP_ENTERF (24917);
	// float vr_tp_tumblesw[3]; // and their tumble summed
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_tp_tumblesw);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_tp_tumblesw + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_tp_tumblesw + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_tp_tumblesw + 2);
	return;
}

// vr_throwpoint_test.qc:46
void ArraySet_vr_tp_axeang (float indexs___, float value___)
{
	QCPP_ENTERF (24918);
	// float vr_tp_axeang[12];  // the axes: the blade's way at the read (x of the line) per throw and pass, to compare
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 12.0f))
		{
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_tp_axeang[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_tp_axeang[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_tp_axeang[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_tp_axeang[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_tp_axeang[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_tp_axeang[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 10.0f)
			{
				if (indexs___ < 7.0f)
				{
					G->vr_tp_axeang[6] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 8.0f)
				{
					G->vr_tp_axeang[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_tp_axeang[8] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 10.0f)
			{
				G->vr_tp_axeang[9] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 11.0f)
			{
				G->vr_tp_axeang[10] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 12.0f)
			{
				G->vr_tp_axeang[11] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_throwpoint_test.qc:46
void ArrayGet_vr_tp_axeang (float __indexg)
{
	QCPP_ENTERF (24919);
	// float vr_tp_axeang[12];  // the axes: the blade's way at the read (x of the line) per throw and pass, to compare
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_tp_axeang);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_tp_axeang + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_tp_axeang + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_tp_axeang + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_tp_axeang + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_tp_axeang + 5);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_tp_axeang + 6);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_tp_axeang + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_tp_axeang + 8);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_tp_axeang + 9);
			return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (g::vr_tp_axeang + 10);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_tp_axeang + 11);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 12.0f));
	QCPP_RETURNG (g::vr_tp_axeang + 11);
	return;
}


// vr_throwpoint_test.qc:52
float VR_TP_OpenYaw (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_OpenYaw);
	float best, bestFrac, y;
	// float best = p.v_angle_y;
	best = E (p)->v_angle.y;
	// float bestFrac = -1;
	bestFrac = -1.0f;
	// for(float y = 0; y < 360; y = y + 45)
	y = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(y < 360.0f))
			break;
		// makevectors([0, y, 0]);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * y);
		// traceline(p.origin + '0 0 64', p.origin + '0 0 64' + v_forward * 1000, TRUE, p);
		bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f),
		               (E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f)) + (G->v_forward * 1000.0f),
		               G->TRUE_,
		               p);
		// if(trace_fraction > bestFrac + 0.01)
		if (G->trace_fraction > (bestFrac + 0.00999999978f))
		{
			// bestFrac = trace_fraction;
			bestFrac = G->trace_fraction;
			// best = y;
			best = y;
		}
		// }
		y = y + 45.0f;
	}
	// return best;
	return best;
}

// vr_throwpoint_test.qc:70
void VR_TP_Tune (float xPass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Tune);
	float align, ternary, ternary_77502, ternary_77503, ternary_77504;
	// float align = (xPass == 0) ? 0 : ((xPass == 2) ? 5 : vr_tp_keep);
	if (xPass == 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (xPass == 2.0f)
		{
			ternary_77502 = 5.0f;
		}
		else
		{
			ternary_77502 = G->vr_tp_keep;
		}
		ternary = ternary_77502;
	}
	align = ternary;
	// (xPass == 2) ? 20 : vr_tp_keeps, (xPass == 2) ? 1 : vr_tp_keept));
	if (xPass == 2.0f)
	{
		ternary_77503 = 20.0f;
	}
	else
	{
		ternary_77503 = G->vr_tp_keeps;
	}
	if (xPass == 2.0f)
	{
		ternary_77504 = 1.0f;
	}
	else
	{
		ternary_77504 = G->vr_tp_keept;
	}
	bi::localcmd (bi::sprintf (qstr::tune_vr_throw_point_align_g, align, ternary_77503, ternary_77504));
	// };
}

// vr_throwpoint_test.qc:77
void VR_TP_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Begin);
	float k, k2, k3;
	// VR_Test_BeginFlags("gibthrow", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::gibthrow, G->TRUE_);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_tp_keep = cvar_hget(cvarh_vr_throw_point_align);
	G->vr_tp_keep = qbi::cvar_hget (G->cvarh_vr_throw_point_align);
	// vr_tp_keeps = cvar_hget(cvarh_vr_throw_point_spin);
	G->vr_tp_keeps = qbi::cvar_hget (G->cvarh_vr_throw_point_spin);
	// vr_tp_keept = cvar_hget(cvarh_vr_throw_point_time);
	G->vr_tp_keept = qbi::cvar_hget (G->cvarh_vr_throw_point_time);
	// if(vr_tp_keep <= 0)
	if (G->vr_tp_keep <= 0.0f)
	{
		// vr_tp_keep = 1;
		G->vr_tp_keep = 1.0f;
	}
	// vr_tp_i = 0;
	G->vr_tp_i = 0.0f;
	// vr_tp_on = 0;
	G->vr_tp_on = 0.0f;
	// vr_tp_early = 0;
	G->vr_tp_early = 0.0f;
	// for(float k = 0; k < 15; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 15.0f))
			break;
		// vr_tp_hit[k] = 0;
		qc::ArraySet_vr_tp_hit (k, 0.0f);
		// vr_tp_angsum[k] = 0;
		qc::ArraySet_vr_tp_angsum (k, 0.0f);
		// }
		k = k + 1.0f;
	}
	// for(float k2 = 0; k2 < 6; k2++)
	k2 = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k2 < 6.0f))
			break;
		// vr_tp_tumble[k2] = 0;
		qc::ArraySet_vr_tp_tumble (k2, 0.0f);
		// vr_tp_anyb[k2] = 0;
		qc::ArraySet_vr_tp_anyb (k2, 0.0f);
		// }
		k2 = k2 + 1.0f;
	}
	// for(float k3 = 0; k3 < 3; k3++)
	k3 = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k3 < 3.0f))
			break;
		// vr_tp_spunsw[k3] = 0;
		qc::ArraySet_vr_tp_spunsw (k3, 0.0f);
		// vr_tp_tumblesw[k3] = 0;
		qc::ArraySet_vr_tp_tumblesw (k3, 0.0f);
		// }
		k3 = k3 + 1.0f;
	}
	// VR_TP_Tune(0);
	qc::VR_TP_Tune (0.0f);
	// vr_tp_yaw = VR_TP_OpenYaw(VR_Player());
	G->vr_tp_yaw = qc::VR_TP_OpenYaw (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())));
	// vr_et_on = 47;
	G->vr_et_on = 47.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_throwpoint_test.qc:114
float VR_TP_Set (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Set);
	float ternary;
	// if(i < VR_TP_GOOD)
	if (i < G->IID_EMPATHY_SHIELDS_)
	{
		// return 0;
		return 0.0f;
	}
	// if(i < VR_TP_GOOD + VR_TP_VR)
	if (i < 24.0f)
	{
		// return 1;
		return 1.0f;
	}
	// if(i >= VR_TP_GOOD + VR_TP_VR + VR_TP_SPUN + VR_TP_AXES)
	if (i >= 34.0f)
	{
		// return 4;
		return 4.0f;
	}
	// return (i < VR_TP_GOOD + VR_TP_VR + VR_TP_SPUN) ? 2 : 3;
	if (i < 30.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 3.0f;
	return ternary;
}

// vr_throwpoint_test.qc:132
float VR_TP_Count (float xSet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Count);
	float ternary, ternary_77501, ternary_77502;
	// if(xSet == 4)
	if (xSet == 4.0f)
	{
		// return VR_TP_ANY;
		return G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	}
	// return (xSet == 0) ? VR_TP_GOOD : ((xSet == 1) ? VR_TP_VR : ((xSet == 2) ? VR_TP_SPUN : VR_TP_AXES));
	if (xSet == 0.0f)
	{
		ternary = G->IID_EMPATHY_SHIELDS_;
		return ternary;
	}
	if (xSet == 1.0f)
	{
		ternary_77501 = G->IID_EMPATHY_SHIELDS_;
	}
	else
	{
		if (xSet == 2.0f)
		{
			ternary_77502 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		else
		{
			ternary_77502 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_throwpoint_test.qc:142
float VR_TP_Angle (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Angle);
	float t3;
	glm::vec3 c;
	// c_x = a_y * b_z - a_z * b_y;
	c.x = (a.y * b.z) - (a.z * b.y);
	// c_y = a_z * b_x - a_x * b_z;
	c.y = (a.z * b.x) - (a.x * b.z);
	// c_z = a_x * b_y - a_y * b_x;
	c.z = (a.x * b.y) - (a.y * b.x);
	// return atan2(vlen(c), a * b) * (180 / 3.14159265);
	F (OFS_RETURN) = qbi::vlen (c);
	t3 = bi::atan2 (F (OFS_RETURN), qdot (a, b)) * 57.2957764f;
	return t3;
}

// vr_throwpoint_test.qc:152
glm::vec3 VR_TP_Line (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Line);
	// return normalize(weaponmuzzle(w) - w.origin);
	QSETV (OFS_RETURN, qc::weaponmuzzle (w));
	return qbi::normalize (QV (OFS_RETURN) - E (w)->origin);
}

// vr_throwpoint_test.qc:158
float VR_TP_Frac (float x)
{
	const FnFrame frame (fnum::VR_TP_Frac);
	float t0;
	// return x - floor(x);
	t0 = x - qbi::floor (x);
	return t0;
}

// vr_throwpoint_test.qc:163
void VR_TP_Throw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Throw);
	float i, set, u, turnAbout, offDeg, rate, speed, j, j2, j4, ternary, towards, ternary_77530, t0, t1, t8;
	int p;
	glm::vec3 go, side, up, k, line, across, v0, v1;
	// entity p = self;
	p = self.ofs ();
	// float i = vr_tp_i;
	i = G->vr_tp_i;
	// float set = VR_TP_Set(i);
	set = qc::VR_TP_Set (i);
	// makevectors([0, vr_tp_yaw, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_tp_yaw);
	// vector go = normalize(v_forward + '0 0 0.15');
	go = qbi::normalize (G->v_forward + glm::vec3 (0.0f, 0.0f, 0.150000006f));
	// vector side = v_right;
	side = G->v_right;
	// [side_y * go_z - side_z * go_y, side_z * go_x - side_x * go_z, side_x * go_y - side_y * go_x]);
	t0 = (side.y * go.z) - (side.z * go.y);
	t1 = (side.z * go.x) - (side.x * go.z);
	t8 = (side.x * go.y) - (side.y * go.x);
	v0.x = t0;
	v0.y = t1;
	v0.z = t8;
	up = qbi::normalize (v0);
	// float u = VR_TP_Frac(i * 0.61803);
	u = qc::VR_TP_Frac (i * 0.618030012f);
	// float turnAbout = u * 360;
	turnAbout = u * 360.0f;
	// vector k = side * cos(turnAbout * 0.01745329) + up * sin(turnAbout * 0.01745329);
	v0 = side * qbi::cos (turnAbout * 0.0174532905f);
	v1 = up * qbi::sin (turnAbout * 0.0174532905f);
	k = v0 + v1;
	// float offDeg = 0;
	offDeg = 0.0f;
	// float rate = 0;
	rate = 0.0f;
	// float speed = VR_TP_SPEED;
	speed = G->MOVETYPE_BOUNCE_;
	// if(set == 0)
	switch (qcpp_case (set))
	{
		case 0:
			// offDeg = 10 + 30 * VR_TP_Frac(i * 0.381966);
			t0 = 30.0f * qc::VR_TP_Frac (i * 0.381965995f);
			offDeg = 10.0f + t0;
			// rate = 1 + 4 * VR_TP_Frac(i * 0.7548);
			t0 = 4.0f * qc::VR_TP_Frac (i * 0.754800022f);
			rate = 1.0f + t0;
			// else if(set == 1)
			break;
		case 1:
			// float j = i - VR_TP_GOOD;
			j = i - G->IID_EMPATHY_SHIELDS_;
			// k = normalize(side + up * (0.3 * (VR_TP_Frac(j * 0.61803) - 0.5)));
			t0 = qc::VR_TP_Frac (j * 0.618030012f) - 0.5f;
			k = qbi::normalize (side + (up * (0.300000012f * t0)));
			// offDeg = 100 + 50 * VR_TP_Frac(j * 0.381966);
			t0 = 50.0f * qc::VR_TP_Frac (j * 0.381965995f);
			offDeg = 100.0f + t0;
			// rate = 8 + 8 * VR_TP_Frac(j * 0.7548);
			t0 = 8.0f * qc::VR_TP_Frac (j * 0.754800022f);
			rate = 8.0f + t0;
			// speed = 10 + 5 * VR_TP_Frac(j * 0.5698);
			t0 = 5.0f * qc::VR_TP_Frac (j * 0.569800019f);
			speed = 10.0f + t0;
			// else if(set == 2)
			break;
		case 2:
			// float j2 = i - VR_TP_GOOD - VR_TP_VR;
			j2 = (i - G->IID_EMPATHY_SHIELDS_) - G->IID_EMPATHY_SHIELDS_;
			// offDeg = 360 * VR_TP_Frac(j2 * 0.381966);
			offDeg = 360.0f * qc::VR_TP_Frac (j2 * 0.381965995f);
			// rate = 19 + j2;
			rate = 19.0f + j2;
			// else if(set == 4)
			break;
		case 4:
			// float j4 = i - VR_TP_GOOD - VR_TP_VR - VR_TP_SPUN - VR_TP_AXES;
			j4 = (((i - G->IID_EMPATHY_SHIELDS_) - G->IID_EMPATHY_SHIELDS_) - G->QVR_HS_RIGHT_HIP_HOLSTER_) -
			     G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// k = normalize(side + up * (0.6 * (VR_TP_Frac(j4 * 0.61803) - 0.5)));
			t0 = qc::VR_TP_Frac (j4 * 0.618030012f) - 0.5f;
			k = qbi::normalize (side + (up * (0.600000024f * t0)));
			// offDeg = 60 + 110 * VR_TP_Frac(floor(j4 / 2) * 0.381966);
			t0 = 110.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.381965995f);
			offDeg = 60.0f + t0;
			// rate = 14 + 6 * VR_TP_Frac(floor(j4 / 2) * 0.7548);
			t0 = 6.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.754800022f);
			rate = 14.0f + t0;
			// speed = 12 + 8 * VR_TP_Frac(floor(j4 / 2) * 0.5698);
			t0 = 8.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.569800019f);
			speed = 12.0f + t0;
			// if(!(i & 1))
			if (!QI ((float)((int)i & (int)1.0f)))
			{
				// rate = min(rate, 12.5);
				rate = qbi::min_ (rate, 12.5f);
				// speed = 10 + 2 * VR_TP_Frac(floor(j4 / 2) * 0.5698);
				t0 = 2.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.569800019f);
				speed = 10.0f + t0;
			}
			// else
			// rate = 10 + 2 * (i - VR_TP_GOOD - VR_TP_VR - VR_TP_SPUN);
			break;
		default:
			rate = 10.0f +
			       (2.0f * (((i - G->IID_EMPATHY_SHIELDS_) - G->IID_EMPATHY_SHIELDS_) - G->QVR_HS_RIGHT_HIP_HOLSTER_));
			// vr_tp_from = p.origin + '0 0 64' + go * 40;
			break;
	}
	G->vr_tp_from = (E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f)) + (go * 40.0f);
	// vr_tp_ang1 = -1;
	G->vr_tp_ang1 = -1.0f;
	// if(set != 3)
	if (set != 3.0f)
	{
		// vr_et_flags = (i & 1) ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0;
		if ((float)((int)i & (int)1.0f) != 0.0f)
		{
			t0 = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_et_flags = ternary;
		// vr_et_w = VR_ET_ThrowSword(WID_SWORD, vr_tp_from, go, VR_AxeStick_Turn(go, k, offDeg), FALSE);
		QSETV (OFS_RETURN, qc::VR_AxeStick_Turn (go, k, offDeg));
		G->vr_et_w = qc::VR_ET_ThrowSword (self, 13.0f, G->vr_tp_from, go, QV (OFS_RETURN), G->cVR_OffHand);
		// vr_et_flags = 0;
		G->vr_et_flags = 0.0f;
		// vector line = VR_TP_Line(vr_et_w);
		line = qc::VR_TP_Line (G->vr_et_w);
		// vector across = normalize(k - line * (k * line));
		across = qbi::normalize (k - (line * qdot (k, line)));
		// float towards = (set == 1) || (set == 4 && VR_TP_Frac(floor((i - VR_TP_GOOD - VR_TP_VR - VR_TP_SPUN - VR_TP_AXES) / 2) * 0.29) < 0.75);
		t0 = set == 1.0f;
		if (!QI (t0))
		{
			t1 = set == 4.0f &&
			     qc::VR_TP_Frac (
			         qbi::floor (((((i - G->IID_EMPATHY_SHIELDS_) - G->IID_EMPATHY_SHIELDS_) - G->QVR_HS_RIGHT_HIP_HOLSTER_) -
			                      G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) /
			                     2.0f) *
			         0.289999992f) < 0.75f;
		}
		towards = t0 || t1;
		// vr_et_w.vr_spin = across * (towards ? -rate : rate);
		if (towards != 0.0f)
		{
			ternary_77530 = 0.0f - rate;
		}
		else
		{
			ternary_77530 = rate;
		}
		G->vr_et_w.set (&qfields::vr_spin, across * ternary_77530);
		// if(set == 1 || set == 4)
		if ((set == 1.0f) || (set == 4.0f))
		{
			// vr_et_w.vr_spin = vr_et_w.vr_spin + line * (VR_TP_Frac(i * 0.29) * 2 - 1); // (a little roll)
			v0 = E (G->vr_et_w)->vr_spin;
			t0 = qc::VR_TP_Frac (i * 0.289999992f) * 2.0f;
			v0 = v0 + (line * (t0 - 1.0f));
			G->vr_et_w.set (&qfields::vr_spin, v0);
		}
		// else
		// vr_et_w = VR_ET_ThrowAxe(vr_tp_from, go, FALSE);
	}
	else
	{
		G->vr_et_w = qc::VR_ET_ThrowAxe (self, G->vr_tp_from, go, G->cVR_OffHand);
		// vr_et_w.vr_spin = side * rate;
		G->vr_et_w.set (&qfields::vr_spin, side * rate);
		// vr_et_w.velocity = go * (speed * VRMetersToUnits());
	}
	t0 = speed * qc::VRMetersToUnits ();
	v0 = go * t0;
	G->vr_et_w.set (&qfields::velocity, v0);
	// };
}

// vr_throwpoint_test.qc:244
void VR_TP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TP_Frame);
	float t, total, far_, out, touched, set, ang, slot, ternary_77516, a, s, n, spunSw, same, m, half, t0, t1, t5;
	int p, w, ternary, ternary_77520, ternary_77521;
	glm::vec3 line, sp, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float total = VR_TP_GOOD + VR_TP_VR + VR_TP_SPUN + VR_TP_AXES + VR_TP_ANY;
	total = 50.0f;
	// if(vr_et_s >= 10)
	if (G->vr_et_s >= 10.0f)
	{
		// VR_TD_Frame(); // (then the thrown blades' blows: vr_throwdmg_test.qc)
		qc::VR_TD_Frame ();
		// return;
		return;
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.05) // (its tune taken)
	t1 = t > 0.0500000007f;
	if ((G->vr_et_s == 1.0f) && t1)
	{
		// VR_TP_Throw();
		qc::VR_TP_Throw (game::self ());
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2)
	if (G->vr_et_s == 2.0f)
	{
		// entity w = vr_et_w;
		w = G->vr_et_w.ofs ();
		// float far = vlen(w.origin - vr_tp_from);
		far_ = qbi::vlen (E (w)->origin - G->vr_tp_from);
		// float out = (far >= VR_TP_DIST2 * VRMetersToUnits());
		F (OFS_RETURN) = qc::VRMetersToUnits ();
		out = far_ >= (G->AID_LAVA_NAILS_ * F (OFS_RETURN));
		// float touched = ((w.throwhit == QVR_THROWHIT_HIT) || (vlen(w.velocity) < 0.5 * VR_TP_SPEED * VRMetersToUnits()));
		t0 = E (w)->throwhit == G->TRUE_;
		if (!QI (t0))
		{
			t1 = qbi::vlen (E (w)->velocity);
			t5 = 5.0f * qc::VRMetersToUnits ();
			t1 = t1 < t5;
		}
		touched = t0 || t1;
		// if(vr_tp_ang1 < 0 && far >= VR_TP_DIST * VRMetersToUnits())
		t0 = G->vr_tp_ang1 < 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VRMetersToUnits ();
			t1 = far_ >= (G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * F (OFS_RETURN));
		}
		if (t0 && t1)
		{
			// vr_tp_ang1 = VR_TP_Angle(VR_TP_Line(w), normalize(w.velocity));
			QSETV (OFS_RETURN, qc::VR_TP_Line (Ent (w)));
			v0 = QV (OFS_RETURN);
			QSETV (OFS_RETURN, qbi::normalize (E (w)->velocity));
			G->vr_tp_ang1 = qc::VR_TP_Angle (v0, QV (OFS_RETURN));
		}
		// if(out || touched || (t > 2))
		if (!((out || touched) || (t > 2.0f)))
		{
			return;
		}
		// float set = VR_TP_Set(vr_tp_i);
		set = qc::VR_TP_Set (G->vr_tp_i);
		// vector line = VR_TP_Line(w);
		line = qc::VR_TP_Line (Ent (w));
		// float ang = VR_TP_Angle(line, normalize(w.velocity));
		QSETV (OFS_RETURN, qbi::normalize (E (w)->velocity));
		ang = qc::VR_TP_Angle (line, QV (OFS_RETURN));
		// if(!out || vr_tp_ang1 < 0)
		t1 = G->vr_tp_ang1 < 0.0f;
		if ((!out) || t1)
		{
			// vr_tp_early = vr_tp_early + 1;
			G->vr_tp_early = G->vr_tp_early + 1.0f;
		}
		// float slot = set * 3 + vr_tp_on;
		slot = (set * 3.0f) + G->vr_tp_on;
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// vr_tp_on, vr_tp_ang1, ang));
			bi::dprint (bi::sprintf (qstr::gibthrow_throw_g_set_g_pass, G->vr_tp_i, set, G->vr_tp_on, G->vr_tp_ang1, ang));
			// dprint(sprintf(" %s (%.0f u out, %.0f u up, %.2f s)\n", out ? "in the air" : "(touched first)", far, w.origin_z - vr_tp_from_z, t));
			if (out != 0.0f)
			{
				ternary = qstr::in_the_air.id ();
			}
			else
			{
				ternary = qstr::touched_first.id ();
			}
			bi::dprint (bi::sprintf (qstr::s_0f_u_out_0f_u, ternary, far_, E (w)->origin.z - G->vr_tp_from.z, t));
		}
		// ang = max(ang, vr_tp_ang1); // (point first at both)
		ang = qbi::max_ (ang, G->vr_tp_ang1);
		// if(ang <= cvar_hget(cvarh_vr_embed_sword_angle))
		t0 = ang <= qbi::cvar_hget (G->cvarh_vr_embed_sword_angle);
		if (QI (t0))
		{
			// vr_tp_hit[slot] = vr_tp_hit[slot] + 1;
			t0 = (qc::ArrayGet_vr_tp_hit (slot), F (OFS_RETURN)) + 1.0f;
			qc::ArraySet_vr_tp_hit (slot, t0);
			// if(set == 4)
			if (set == 4.0f)
			{
				// vr_tp_anyb[(vr_tp_i & 1) * 3 + vr_tp_on] = vr_tp_anyb[(vr_tp_i & 1) * 3 + vr_tp_on] + 1;
				t0 = ((float)((int)G->vr_tp_i & (int)1.0f) * 3.0f) + G->vr_tp_on;
				t1 = (qc::ArrayGet_vr_tp_anyb (((float)((int)G->vr_tp_i & (int)1.0f) * 3.0f) + G->vr_tp_on),
				      F (OFS_RETURN)) +
				     1.0f;
				qc::ArraySet_vr_tp_anyb (t0, t1);
			}
			// if(set == 2 && !(vr_tp_i & 1))
			t0 = set == 2.0f;
			if (QI (t0))
			{
				t1 = !(float)((int)G->vr_tp_i & (int)1.0f);
			}
			if (t0 && t1)
			{
				// vr_tp_spunsw[vr_tp_on] = vr_tp_spunsw[vr_tp_on] + 1;
				t0 = (qc::ArrayGet_vr_tp_spunsw (G->vr_tp_on), F (OFS_RETURN)) + 1.0f;
				qc::ArraySet_vr_tp_spunsw (G->vr_tp_on, t0);
			}
			// vr_tp_angsum[slot] = vr_tp_angsum[slot] + ang;
		}
		t0 = (qc::ArrayGet_vr_tp_angsum (slot), F (OFS_RETURN)) + ang;
		qc::ArraySet_vr_tp_angsum (slot, t0);
		// vector sp = w.vr_spin;
		sp = E (w)->vr_spin;
		// if(set == 2)
		if (set == 2.0f)
		{
			// vr_tp_tumble[vr_tp_on] = vr_tp_tumble[vr_tp_on] + vlen(sp - line * (sp * line));
			qc::ArrayGet_vr_tp_tumble (G->vr_tp_on);
			QSETV (OFS_PARM0, sp - (line * qdot (sp, line)));
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (319097, 1, 11); // vlen
			qc::ArraySet_vr_tp_tumble (G->vr_tp_on, t0 + F (OFS_RETURN));
			// if(!(vr_tp_i & 1))
			if (!QI ((float)((int)G->vr_tp_i & (int)1.0f)))
			{
				// vr_tp_tumblesw[vr_tp_on] = vr_tp_tumblesw[vr_tp_on] + vlen(sp - line * (sp * line));
				qc::ArrayGet_vr_tp_tumblesw (G->vr_tp_on);
				QSETV (OFS_PARM0, sp - (line * qdot (sp, line)));
				t0 = F (OFS_RETURN);
				QCPP_BUILTIN (319110, 1, 11); // vlen
				qc::ArraySet_vr_tp_tumblesw (G->vr_tp_on, t0 + F (OFS_RETURN));
			}
			// else if(set == 3)
		}
		else if (set == 3.0f)
		{
			// vr_tp_tumble[3 + vr_tp_on] = vr_tp_tumble[3 + vr_tp_on] + vlen(sp);
			t0 = 3.0f + G->vr_tp_on;
			qc::ArrayGet_vr_tp_tumble (3.0f + G->vr_tp_on);
			t1 = F (OFS_RETURN);
			t1 = t1 + qbi::vlen (sp);
			qc::ArraySet_vr_tp_tumble (t0, t1);
			// vr_tp_axeang[(vr_tp_i - VR_TP_GOOD - VR_TP_VR - VR_TP_SPUN) * 3 + vr_tp_on] = line_x + line_y * 10 + line_z * 100;
			qc::ArraySet_vr_tp_axeang (((((G->vr_tp_i - G->IID_EMPATHY_SHIELDS_) - G->IID_EMPATHY_SHIELDS_) -
			                             G->QVR_HS_RIGHT_HIP_HOLSTER_) *
			                            3.0f) +
			                               G->vr_tp_on,
			                           (line.x + (line.y * 10.0f)) + (line.z * 100.0f));
		}
		// remove(w);
		bi::remove (Ent (w));
		// vr_et_w = world;
		G->vr_et_w = G->world;
		// vr_tp_i = vr_tp_i + 1;
		G->vr_tp_i = G->vr_tp_i + 1.0f;
		// if(vr_tp_i >= total)
		if (G->vr_tp_i >= total)
		{
			// vr_tp_i = 0;
			G->vr_tp_i = 0.0f;
			// vr_tp_on = vr_tp_on + 1;
			G->vr_tp_on = G->vr_tp_on + 1.0f;
			// if(vr_tp_on < VR_TP_PASSES)
			if (G->vr_tp_on < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// VR_TP_Tune(vr_tp_on);
				qc::VR_TP_Tune (G->vr_tp_on);
			}
			// VR_ET_To((vr_tp_on >= VR_TP_PASSES) ? 3 : 0);
		}
		if (G->vr_tp_on >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			ternary_77516 = 3.0f;
		}
		else
		{
			ternary_77516 = 0.0f;
		}
		qc::VR_ET_To (ternary_77516);
		// };
		return;
	}
	// else if(vr_et_s == 3)
	if (G->vr_et_s == 3.0f)
	{
		// VR_TP_Tune(1);
		qc::VR_TP_Tune (1.0f);
		// float a = cvar_hget(cvarh_vr_embed_sword_angle);
		a = qbi::cvar_hget (G->cvarh_vr_embed_sword_angle);
		// for(float s = 0; s < 3; s++)
		s = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(s < 3.0f))
				break;
			// float n = VR_TP_Count(s);
			n = qc::VR_TP_Count (s);
			// (s == 0) ? "good" : ((s == 1) ? "vr" : "spun"), a, vr_tp_hit[s * 3], vr_tp_hit[s * 3 + 1], vr_tp_hit[s * 3 + 2], n));
			if (s == 0.0f)
			{
				ternary_77520 = qstr::good.id ();
			}
			else
			{
				if (s == 1.0f)
				{
					ternary_77521 = qstr::vr.id ();
				}
				else
				{
					ternary_77521 = qstr::spun.id ();
				}
				ternary_77520 = ternary_77521;
			}
			qc::ArrayGet_vr_tp_hit (s * 3.0f);
			F (OFS_PARM0) = (s * 3.0f) + 1.0f;
			t0 = F (OFS_RETURN);
			QCPP_CALL (319188, 1, qct::ArrayGet_vr_tp_hit);
			F (OFS_PARM0) = (s * 3.0f) + 2.0f;
			t1 = F (OFS_RETURN);
			QCPP_CALL (319192, 1, qct::ArrayGet_vr_tp_hit);
			qc::VR_Test_Print (game::Str (QI (
			    bi::sprintf (qstr::s_s_throws_point_first_within, G->vr_test_tag, ternary_77520, a, t0, t1, F (OFS_RETURN), n)
			        .bits ())));
			// VR_Test_Print(sprintf(" (mean %.0f, %.0f, %.0f degrees off)\n", vr_tp_angsum[s * 3] / n, vr_tp_angsum[s * 3 + 1] / n,
			t0 = (qc::ArrayGet_vr_tp_angsum (s * 3.0f), F (OFS_RETURN)) / n;
			t1 = (qc::ArrayGet_vr_tp_angsum ((s * 3.0f) + 1.0f), F (OFS_RETURN)) / n;
			// vr_tp_angsum[s * 3 + 2] / n));
			t5 = (qc::ArrayGet_vr_tp_angsum ((s * 3.0f) + 2.0f), F (OFS_RETURN)) / n;
			qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::mean_0f_0f_0f_degrees_off, t0, t1, t5).bits ())));
			// }
			s = s + 1.0f;
		}
		// VR_Test_Print(sprintf("%s: spun throws' tumble across the blade %.1f, %.1f, %.1f rad/s", vr_test_tag, vr_tp_tumble[0] / VR_TP_SPUN,
		// vr_tp_tumble[1] / VR_TP_SPUN, vr_tp_tumble[2] / VR_TP_SPUN));
		qc::VR_Test_Print (game::Str (
		    QI (bi::sprintf (qstr::s_spun_throws_tumble_across_the,
		                     G->vr_test_tag,
		                     G->vr_tp_tumble[0] / G->QVR_HS_RIGHT_HIP_HOLSTER_,
		                     G->vr_tp_tumble[1] / G->QVR_HS_RIGHT_HIP_HOLSTER_,
		                     G->vr_tp_tumble[2] / G->QVR_HS_RIGHT_HIP_HOLSTER_)
		            .bits ())));
		// VR_Test_Print(sprintf("; axes' spin %.2f, %.2f, %.2f rad/s; %g touched first\n", vr_tp_tumble[3] / VR_TP_AXES,
		// vr_tp_tumble[4] / VR_TP_AXES, vr_tp_tumble[5] / VR_TP_AXES, vr_tp_early));
		t1 = G->vr_tp_tumble[4] / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		qc::VR_Test_Print (game::Str (
		    QI (bi::sprintf (qstr::axes_spin_2f_2f_2f_rad,
		                     G->vr_tp_tumble[3] / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		                     t1,
		                     G->vr_tp_tumble[5] / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		                     G->vr_tp_early)
		            .bits ())));
		// VR_Test_Check(vr_tp_early == 0, sprintf("every throw read in the air at %g m (%g touched something first)", VR_TP_DIST2, vr_tp_early));
		t0 = G->vr_tp_early == 0.0f;
		bi::sprintf (qstr::every_throw_read_in_the_air, G->AID_LAVA_NAILS_, G->vr_tp_early);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_tp_hit[1] >= vr_tp_hit[0] + 3, sprintf("good throws settle point first more often (%g of %g, %g without)", vr_tp_hit[1], VR_TP_GOOD, vr_tp_hit[
		t0 = G->vr_tp_hit[1] >= (G->vr_tp_hit[0] + 3.0f);
		bi::sprintf (qstr::good_throws_settle_point_first_more, G->vr_tp_hit[1], G->IID_EMPATHY_SHIELDS_, G->vr_tp_hit[0]);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_tp_hit[4] >= 9 && vr_tp_hit[4] >= vr_tp_hit[3] + 4, sprintf("VR-style overhand throws: most point first (%g of %g, %g without)", vr_tp_hit[4],
		t0 = G->vr_tp_hit[4] >= 9.0f && G->vr_tp_hit[4] >= (G->vr_tp_hit[3] + 4.0f);
		bi::sprintf (qstr::vr_style_overhand_throws_most_point, G->vr_tp_hit[4], G->IID_EMPATHY_SHIELDS_, G->vr_tp_hit[3]);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// float spunSw = VR_TP_SPUN / 2;
		spunSw = 3.0f;
		// VR_Test_Check((vr_tp_spunsw[1] <= vr_tp_spunsw[0] + 1) && (vr_tp_tumblesw[1] >= vr_tp_tumblesw[0] * 0.85),
		t0 = G->vr_tp_spunsw[1] <= (G->vr_tp_spunsw[0] + 1.0f) &&
		     G->vr_tp_tumblesw[1] >= (G->vr_tp_tumblesw[0] * 0.850000024f);
		// vr_tp_tumblesw[1] / spunSw, vr_tp_tumblesw[0] / spunSw));
		bi::sprintf (qstr::spun_sword_throws_stay_a_tumble,
		             G->vr_tp_spunsw[1],
		             G->vr_tp_spunsw[0],
		             G->vr_tp_tumblesw[1] / spunSw,
		             G->vr_tp_tumblesw[0] / spunSw);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check((vr_tp_hit[8] >= 4) && (vr_tp_hit[5] >= 11), sprintf("the extreme settings steady even spun throws (%g of %g) and the VR ones (%g of %g)", vr_tp_h
		t1 = G->vr_tp_hit[5] >= 11.0f;
		t0 = (G->vr_tp_hit[8] >= 4.0f) && t1;
		bi::sprintf (qstr::the_extreme_settings_steady_even_spun,
		             G->vr_tp_hit[8],
		             G->QVR_HS_RIGHT_HIP_HOLSTER_,
		             G->vr_tp_hit[5],
		             G->IID_EMPATHY_SHIELDS_);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// float same = TRUE;
		same = G->TRUE_;
		// for(float m = 0; m < VR_TP_AXES; m++)
		m = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(m < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
				break;
			// same = (same && (fabs(vr_tp_axeang[m * 3] - vr_tp_axeang[m * 3 + 1]) < 0.001) && (fabs(vr_tp_axeang[m * 3] - vr_tp_axeang[m * 3 + 2]) < 0.001));
			t0 = same != 0.0f;
			if (QI (t0))
			{
				qc::ArrayGet_vr_tp_axeang (m * 3.0f);
				F (OFS_PARM0) = (m * 3.0f) + 1.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (319318, 1, qct::ArrayGet_vr_tp_axeang);
				t0 = qbi::fabs (t0 - F (OFS_RETURN)) < 0.00100000005f;
			}
			t0 = same && t0;
			if (QI (t0))
			{
				qc::ArrayGet_vr_tp_axeang (m * 3.0f);
				F (OFS_PARM0) = (m * 3.0f) + 2.0f;
				t1 = F (OFS_RETURN);
				QCPP_CALL (319329, 1, qct::ArrayGet_vr_tp_axeang);
				t1 = qbi::fabs (t1 - F (OFS_RETURN)) < 0.00100000005f;
			}
			same = t0 && t1;
			// }
			m = m + 1.0f;
		}
		// VR_Test_Check(same && (fabs(vr_tp_tumble[3] - vr_tp_tumble[4]) < 0.001) && (fabs(vr_tp_tumble[3] - vr_tp_tumble[5]) < 0.001),
		t0 = same != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::fabs (G->vr_tp_tumble[3] - G->vr_tp_tumble[4]) < 0.00100000005f;
		}
		t0 = same && t0;
		if (QI (t0))
		{
			t1 = qbi::fabs (G->vr_tp_tumble[3] - G->vr_tp_tumble[5]) < 0.00100000005f;
		}
		t0 = t0 && t1;
		// sprintf("axes fly the same in every pass (spin %.3f, %.3f, %.3f rad/s)", vr_tp_tumble[3] / VR_TP_AXES, vr_tp_tumble[4] / VR_TP_AXES, vr_tp_tumble[5] / VR_TP_AXE
		bi::sprintf (qstr::axes_fly_the_same_in_every,
		             G->vr_tp_tumble[3] / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		             G->vr_tp_tumble[4] / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		             G->vr_tp_tumble[5] / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// float half = VR_TP_ANY / 2;
		half = 8.0f;
		// vr_tp_anyb[1], vr_tp_anyb[2], half));
		qc::VR_Test_Print (game::Str (QI (
		    bi::sprintf (qstr::s_any_way_throws_point_first, G->vr_test_tag, G->vr_tp_anyb[0], G->vr_tp_anyb[1], G->vr_tp_anyb[2], half)
		        .bits ())));
		// vr_tp_anyb[5], half, vr_tp_angsum[13] / VR_TP_ANY));
		qc::VR_Test_Print (game::Str (QI (
		    bi::sprintf (qstr::daggers_off_g_on_g_extreme,
		                 G->vr_tp_anyb[3],
		                 G->vr_tp_anyb[4],
		                 G->vr_tp_anyb[5],
		                 half,
		                 G->vr_tp_angsum[13] / G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
		        .bits ())));
		// VR_Test_Check(vr_tp_anyb[4] >= half - 2 && vr_tp_anyb[4] > vr_tp_anyb[3],
		t0 = (G->vr_tp_anyb[4] >= (half - 2.0f)) && (G->vr_tp_anyb[4] > G->vr_tp_anyb[3]);
		// sprintf("daggers let go any way settle point first in most throws (%g of %g; off %g; swords %g)", vr_tp_anyb[4], half, vr_tp_anyb[3], vr_tp_anyb[1]));
		bi::sprintf (qstr::daggers_let_go_any_way_settle, G->vr_tp_anyb[4], half, G->vr_tp_anyb[3], G->vr_tp_anyb[1]);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_TD_Start(); // (the thrown blades' blows: vr_throwdmg_test.qc; it ends the test)
		qc::VR_TD_Start ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_tp_hit ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_tp_hit (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_tp_angsum ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_tp_angsum (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_tp_tumble ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_tp_tumble (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_tp_anyb ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_tp_anyb (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_tp_spunsw ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_tp_spunsw (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_tp_tumblesw ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_tp_tumblesw (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_tp_hit ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_tp_hit (F (OFS_PARM0));
}
void ArrayGet_vr_tp_anyb ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_tp_anyb (F (OFS_PARM0));
}
void ArrayGet_vr_tp_spunsw ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_tp_spunsw (F (OFS_PARM0));
}
void ArrayGet_vr_tp_angsum ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_tp_angsum (F (OFS_PARM0));
}
void ArrayGet_vr_tp_tumble ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_tp_tumble (F (OFS_PARM0));
}
void ArrayGet_vr_tp_tumblesw ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_tp_tumblesw (F (OFS_PARM0));
}
void ArraySet_vr_tp_axeang ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_tp_axeang (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_tp_axeang ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_tp_axeang (F (OFS_PARM0));
}
void VR_TP_OpenYaw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TP_OpenYaw (Ent (I (OFS_PARM0)));
}
void VR_TP_Tune ()
{
	float* const qg = qcvm->globals;
	qc::VR_TP_Tune (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_TP_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_TP_Begin ();
	QCPP_DONEG ();
}
void VR_TP_Set ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TP_Set (F (OFS_PARM0));
}
void VR_TP_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TP_Count (F (OFS_PARM0));
}
void VR_TP_Angle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TP_Angle (QV (OFS_PARM0), QV (OFS_PARM1));
}
void VR_TP_Line ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_TP_Line (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_TP_Frac ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TP_Frac (F (OFS_PARM0));
}
void VR_TP_Throw ()
{
	float* const qg = qcvm->globals;
	qc::VR_TP_Throw (game::self ());
	QCPP_DONEG ();
}
void VR_TP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_TP_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
