// vr_revthrow_test.cpp -- the game code of QuakeC's vr_revthrow_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_revthrow_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_rt_ang = 17492;
constexpr int vr_rt_max = 17522;
constexpr int vr_rt_stuck = 17552;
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
constexpr int VR_RT_PoleFor = 4388;
constexpr int VR_RT_Tune = 4389;
constexpr int VR_RT_Begin = 4390;
constexpr int VR_RT_Angle = 4391;
constexpr int VR_RT_Line = 4392;
constexpr int VR_RT_Kind = 4393;
constexpr int VR_RT_Throw = 4394;
constexpr int VR_RT_Sum = 4395;
constexpr int VR_RT_Report = 4396;
constexpr int VR_RT_Frame = 4397;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounced {60374}; // "bounced"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm every_one_stuck_in_the_wall {60363}; // "... every one stuck in the wall by its point (%g of %g)"
constexpr game::StrImm nearer_point_first_than_with_reverse {60364}; // "... nearer point first than with Reverse Grip Settling: S..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm reversed_every_spear_point_first_within {
    60362}; // "reversed, every spear point first within %.0f ms and stay..."
constexpr game::StrImm reversed_s_steadier_with_reverse_grip {60365}; // "reversed, %s steadier with Reverse Grip Settling: Blades ..."
constexpr game::StrImm revthrow {60354}; // "revthrow"
constexpr game::StrImm revthrow_pass_g_throw_g_kind {60375}; // "revthrow: pass %g throw %g (kind %g): %.1f deg at 150 ms,..."
constexpr game::StrImm revthrow_spears_reversed_g_point_first {
    60361}; // "revthrow: spears reversed: %g point first (mean %.1f deg ..."
constexpr game::StrImm stuck {57548}; // "stuck"
constexpr game::StrImm stuck_by_its_point {60372}; // "stuck by its point"
constexpr game::StrImm the_dagger {60243}; // "the dagger"
constexpr game::StrImm the_knight_s_sword {60242}; // "the knight's sword"
constexpr game::StrImm the_throw_made_no_weapon_the {60368}; // "the throw made no weapon (the pack not running?)"
constexpr game::StrImm timed_out {60373}; // "timed out"
constexpr game::StrImm timed_out_the_pass_s_tune {60367}; // "timed out: the pass's tune never took"
constexpr game::StrImm tune_vr_throw_point_rev_pole {60353}; // "tune vr_throw_point_rev_pole %g\ntune vr_throw_point_rev_..."
constexpr game::StrImm upright_every_throw_as_a_reversed {60366}; // "upright, every throw as a reversed one with both lenienci..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_revthrow_test.qc:27
void ArrayGet_vr_rt_ang (float __indexg)
{
	QCPP_ENTERF (24920);
	// float vr_rt_ang[30];     // [pass * 10 + throw]: its angle at VR_RT_SOON
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 16.0f)
		{
			if (__indexg < 8.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_rt_ang);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_rt_ang + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_rt_ang + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 6);
					return;
				}
			}
			if (__indexg < 12.0f)
			{
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 10);
					return;
				}
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 11);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 12);
				return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 13);
				return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 14);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rt_ang + 17);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 20);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 21);
				return;
			}
		}
		if (__indexg < 27.0f)
		{
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 24);
				return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_rt_ang + 25);
				return;
			}
		}
		if (__indexg < 27.0f)
		{
			QCPP_RETURNG (g::vr_rt_ang + 26);
			return;
		}
		if (__indexg < 28.0f)
		{
			QCPP_RETURNG (g::vr_rt_ang + 27);
			return;
		}
		if (__indexg < 29.0f)
		{
			QCPP_RETURNG (g::vr_rt_ang + 28);
			return;
		}
		if (__indexg < 30.0f)
		{
			QCPP_RETURNG (g::vr_rt_ang + 29);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 30.0f));
	QCPP_RETURNG (g::vr_rt_ang + 29);
	return;
}

// vr_revthrow_test.qc:28
void ArrayGet_vr_rt_max (float __indexg)
{
	QCPP_ENTERF (24921);
	// float vr_rt_max[30];     // ... its most from then on
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 16.0f)
		{
			if (__indexg < 8.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_rt_max);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_rt_max + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_rt_max + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 6);
					return;
				}
			}
			if (__indexg < 12.0f)
			{
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 10);
					return;
				}
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 11);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 12);
				return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 13);
				return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 14);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rt_max + 17);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 20);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 21);
				return;
			}
		}
		if (__indexg < 27.0f)
		{
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 24);
				return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_rt_max + 25);
				return;
			}
		}
		if (__indexg < 27.0f)
		{
			QCPP_RETURNG (g::vr_rt_max + 26);
			return;
		}
		if (__indexg < 28.0f)
		{
			QCPP_RETURNG (g::vr_rt_max + 27);
			return;
		}
		if (__indexg < 29.0f)
		{
			QCPP_RETURNG (g::vr_rt_max + 28);
			return;
		}
		if (__indexg < 30.0f)
		{
			QCPP_RETURNG (g::vr_rt_max + 29);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 30.0f));
	QCPP_RETURNG (g::vr_rt_max + 29);
	return;
}

// vr_revthrow_test.qc:29
void ArrayGet_vr_rt_stuck (float __indexg)
{
	QCPP_ENTERF (24922);
	// float vr_rt_stuck[30];   // ... stuck by its point (1), else 0
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 16.0f)
		{
			if (__indexg < 8.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_rt_stuck);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_rt_stuck + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_rt_stuck + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 6);
					return;
				}
			}
			if (__indexg < 12.0f)
			{
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 10);
					return;
				}
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 11);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 12);
				return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 13);
				return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 14);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rt_stuck + 17);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 20);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 21);
				return;
			}
		}
		if (__indexg < 27.0f)
		{
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 24);
				return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_rt_stuck + 25);
				return;
			}
		}
		if (__indexg < 27.0f)
		{
			QCPP_RETURNG (g::vr_rt_stuck + 26);
			return;
		}
		if (__indexg < 28.0f)
		{
			QCPP_RETURNG (g::vr_rt_stuck + 27);
			return;
		}
		if (__indexg < 29.0f)
		{
			QCPP_RETURNG (g::vr_rt_stuck + 28);
			return;
		}
		if (__indexg < 30.0f)
		{
			QCPP_RETURNG (g::vr_rt_stuck + 29);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 30.0f));
	QCPP_RETURNG (g::vr_rt_stuck + 29);
	return;
}

// vr_revthrow_test.qc:27
void ArraySet_vr_rt_ang (float indexs___, float value___)
{
	QCPP_ENTERF (24923);
	// float vr_rt_ang[30];     // [pass * 10 + throw]: its angle at VR_RT_SOON
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 30.0f))
		{
			if (indexs___ < 16.0f)
			{
				if (indexs___ < 8.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_rt_ang[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_rt_ang[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_rt_ang[2] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->vr_rt_ang[3] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 5.0f)
					{
						G->vr_rt_ang[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_rt_ang[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_rt_ang[6] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 12.0f)
				{
					if (indexs___ < 8.0f)
					{
						G->vr_rt_ang[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->vr_rt_ang[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rt_ang[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rt_ang[10] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 12.0f)
				{
					G->vr_rt_ang[11] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 13.0f)
				{
					G->vr_rt_ang[12] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_rt_ang[13] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_rt_ang[14] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 23.0f)
			{
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->vr_rt_ang[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rt_ang[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rt_ang[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					G->vr_rt_ang[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->vr_rt_ang[19] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 21.0f)
				{
					G->vr_rt_ang[20] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rt_ang[21] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 27.0f)
			{
				if (indexs___ < 23.0f)
				{
					G->vr_rt_ang[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rt_ang[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_rt_ang[24] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_rt_ang[25] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 27.0f)
			{
				G->vr_rt_ang[26] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 28.0f)
			{
				G->vr_rt_ang[27] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 29.0f)
			{
				G->vr_rt_ang[28] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 30.0f)
			{
				G->vr_rt_ang[29] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_revthrow_test.qc:28
void ArraySet_vr_rt_max (float indexs___, float value___)
{
	QCPP_ENTERF (24924);
	// float vr_rt_max[30];     // ... its most from then on
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 30.0f))
		{
			if (indexs___ < 16.0f)
			{
				if (indexs___ < 8.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_rt_max[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_rt_max[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_rt_max[2] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->vr_rt_max[3] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 5.0f)
					{
						G->vr_rt_max[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_rt_max[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_rt_max[6] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 12.0f)
				{
					if (indexs___ < 8.0f)
					{
						G->vr_rt_max[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->vr_rt_max[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rt_max[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rt_max[10] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 12.0f)
				{
					G->vr_rt_max[11] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 13.0f)
				{
					G->vr_rt_max[12] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_rt_max[13] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_rt_max[14] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 23.0f)
			{
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->vr_rt_max[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rt_max[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rt_max[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					G->vr_rt_max[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->vr_rt_max[19] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 21.0f)
				{
					G->vr_rt_max[20] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rt_max[21] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 27.0f)
			{
				if (indexs___ < 23.0f)
				{
					G->vr_rt_max[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rt_max[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_rt_max[24] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_rt_max[25] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 27.0f)
			{
				G->vr_rt_max[26] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 28.0f)
			{
				G->vr_rt_max[27] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 29.0f)
			{
				G->vr_rt_max[28] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 30.0f)
			{
				G->vr_rt_max[29] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_revthrow_test.qc:29
void ArraySet_vr_rt_stuck (float indexs___, float value___)
{
	QCPP_ENTERF (24925);
	// float vr_rt_stuck[30];   // ... stuck by its point (1), else 0
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 30.0f))
		{
			if (indexs___ < 16.0f)
			{
				if (indexs___ < 8.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_rt_stuck[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_rt_stuck[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_rt_stuck[2] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->vr_rt_stuck[3] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 5.0f)
					{
						G->vr_rt_stuck[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_rt_stuck[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_rt_stuck[6] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 12.0f)
				{
					if (indexs___ < 8.0f)
					{
						G->vr_rt_stuck[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->vr_rt_stuck[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rt_stuck[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rt_stuck[10] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 12.0f)
				{
					G->vr_rt_stuck[11] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 13.0f)
				{
					G->vr_rt_stuck[12] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_rt_stuck[13] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_rt_stuck[14] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 23.0f)
			{
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->vr_rt_stuck[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rt_stuck[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rt_stuck[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					G->vr_rt_stuck[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->vr_rt_stuck[19] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 21.0f)
				{
					G->vr_rt_stuck[20] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rt_stuck[21] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 27.0f)
			{
				if (indexs___ < 23.0f)
				{
					G->vr_rt_stuck[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rt_stuck[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_rt_stuck[24] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_rt_stuck[25] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 27.0f)
			{
				G->vr_rt_stuck[26] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 28.0f)
			{
				G->vr_rt_stuck[27] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 29.0f)
			{
				G->vr_rt_stuck[28] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 30.0f)
			{
				G->vr_rt_stuck[29] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_revthrow_test.qc:33
float VR_RT_PoleFor (float xPass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_PoleFor);
	float ternary;
	// return (xPass == 1) ? 0 : vr_rt_keepp;
	if (xPass == 1.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = G->vr_rt_keepp;
	return ternary;
}

// vr_revthrow_test.qc:40
void VR_RT_Tune (float xPass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Tune);
	float ternary, t1;
	// localcmd(sprintf("tune vr_throw_point_rev_pole %g\ntune vr_throw_point_rev_blade %g\n", VR_RT_PoleFor(xPass),
	// (xPass == 1) ? 0 : vr_rt_keepb));
	t1 = qc::VR_RT_PoleFor (xPass);
	if (xPass == 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = G->vr_rt_keepb;
	}
	bi::localcmd (bi::sprintf (qstr::tune_vr_throw_point_rev_pole, t1, ternary));
	// };
}

// vr_revthrow_test.qc:46
void VR_RT_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Begin);
	// VR_Test_BeginFlags("revthrow", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::revthrow, G->TRUE_);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_rt_keepp = cvar_hget(cvarh_vr_throw_point_rev_pole);
	F (OFS_PARM0) = G->cvarh_vr_throw_point_rev_pole;
	QCPP_BUILTIN (319423, 1, 241); // cvar_hget
	G->vr_rt_keepp = F (OFS_RETURN);
	// vr_rt_keepb = cvar_hget(cvarh_vr_throw_point_rev_blade);
	F (OFS_PARM0) = G->cvarh_vr_throw_point_rev_blade;
	QCPP_BUILTIN (319426, 1, 241); // cvar_hget
	G->vr_rt_keepb = F (OFS_RETURN);
	// vr_rt_i = 0;
	G->vr_rt_i = 0.0f;
	// vr_rt_on = 0;
	G->vr_rt_on = 0.0f;
	// VR_RT_Tune(0);
	qc::VR_RT_Tune (0.0f);
	// vr_et_on = 73;
	G->vr_et_on = 73.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_revthrow_test.qc:61
float VR_RT_Angle (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Angle);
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

// vr_revthrow_test.qc:71
glm::vec3 VR_RT_Line (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Line);
	// return normalize(weaponmuzzle(w) - w.origin);
	QSETV (OFS_RETURN, qc::weaponmuzzle (w));
	return qbi::normalize (QV (OFS_RETURN) - E (w)->origin);
}

// vr_revthrow_test.qc:77
float VR_RT_Kind (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Kind);
	float ternary;
	// if(i < VR_RT_SPEARS)
	if (i < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return 0;
		return 0.0f;
	}
	// return (i < VR_RT_SPEARS + 3) ? 1 : 2;
	if (i < 7.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 2.0f;
	return ternary;
}

// vr_revthrow_test.qc:86
void VR_RT_Throw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Throw);
	float i, kind, rate, speed, j, ternary, flags, ternary_77516, ternary_77517, ternary_77518;
	int p, t0;
	glm::vec3 go, side, line, v0;
	// entity p = self;
	p = self.ofs ();
	// float i = vr_rt_i;
	i = G->vr_rt_i;
	// float kind = VR_RT_Kind(i);
	kind = qc::VR_RT_Kind (i);
	// setorigin(p, vr_eh_home);
	bi::setorigin (Ent (p), G->vr_eh_home);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// VR_ET_FaceWall(VR_RT_WALL);
	qc::VR_ET_FaceWall (self, G->VR_GRENSHOT_KNOCK_MIN_);
	// makevectors('0 1 0' * p.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	// vector go = normalize(v_forward + '0 0 0.05');
	go = qbi::normalize (G->v_forward + glm::vec3 (0.0f, 0.0f, 0.0500000007f));
	// vector side = v_right;
	side = G->v_right;
	// vector line = VR_AxeStick_Turn(go, side * -1, VR_RT_UP); // (its point up: about the left)
	line = qc::VR_AxeStick_Turn (go, side * -1.0f, G->MOVETYPE_BOUNCE_);
	// if(kind == 0)
	if (kind == 0.0f)
	{
		// rate = 8 + 4 * i;     // 8, 12, 16, 20 rad/s
		rate = 8.0f + (4.0f * i);
		// speed = 10 + 2 * i;   // 10 .. 16 m/s (his: 9.5, 12)
		speed = 10.0f + (2.0f * i);
		// else
		// float j = (i - VR_RT_SPEARS) - (kind == 2 ? 3 : 0);
	}
	else
	{
		t0 = QI (i - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (kind == 2.0f)
		{
			ternary = 3.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		j = QF (t0) - ternary;
		// rate = 14 + 4 * j;    // 14, 18, 22 rad/s
		rate = 14.0f + (4.0f * j);
		// speed = 12;
		speed = 12.0f;
		// float flags = kind == 0 ? VR_ADMelee_Flags(VR_SWORDKIND_SPEAR) : (kind == 2 ? VR_ADMelee_Flags(VR_SWORDKIND_DAGGER) : 0);
	}
	if (kind == 0.0f)
	{
		t0 = QI (qc::VR_ADMelee_Flags (G->IID_HORN_OF_CONJURING_));
		ternary_77516 = QF (t0);
	}
	else
	{
		if (kind == 2.0f)
		{
			t0 = QI (qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_));
			ternary_77517 = QF (t0);
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		ternary_77516 = ternary_77517;
	}
	flags = ternary_77516;
	// vr_et_flags = flags | (vr_rt_on == 2 ? 0 : QVR_WPNFLAG_REVGRIP);
	if (G->vr_rt_on == 2.0f)
	{
		ternary_77518 = 0.0f;
	}
	else
	{
		ternary_77518 = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
	}
	G->vr_et_flags = (float)((int)flags | (int)ternary_77518);
	// vr_et_w = VR_ET_ThrowSword(WID_SWORD, p.origin + '0 0 22' + go * 96, go, line, FALSE);
	G->vr_et_w = qc::VR_ET_ThrowSword (self,
	                                   13.0f,
	                                   (E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f)) + (go * 96.0f),
	                                   go,
	                                   line,
	                                   G->cVR_OffHand);
	// vr_et_flags = 0;
	G->vr_et_flags = 0.0f;
	// if(vr_et_w != world)
	if (G->vr_et_w != G->world)
	{
		// vr_et_w.velocity = go * (speed * VRMetersToUnits());
		t0 = QI (speed * qc::VRMetersToUnits ());
		v0 = go * QF (t0);
		G->vr_et_w.set (&qfields::velocity, v0);
		// vr_et_w.vr_spin = side * rate; // (about the right: its point turning down, a wrist snap's)
		G->vr_et_w.set (&qfields::vr_spin, side * rate);
	}
	// vr_rt_soon = -1;
	G->vr_rt_soon = -1.0f;
	// vr_rt_most = 0;
	G->vr_rt_most = 0.0f;
	// };
}

// vr_revthrow_test.qc:128
void VR_RT_Sum (float xPass, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Sum);
	float t1 = F (85777); // (read before written on a path: the VM's slot)
	float most, i, k, slot, ternary, t0;
	// vr_rt_sumok = vr_rt_sumang = vr_rt_sumstuck = 0;
	G->vr_rt_sumstuck = 0.0f;
	G->vr_rt_sumang = 0.0f;
	G->vr_rt_sumok = 0.0f;
	// float most = cvar_hget(cvarh_vr_embed_sword_angle);
	most = qbi::cvar_hget (G->cvarh_vr_embed_sword_angle);
	// for(float i = 0; i < VR_RT_THROWS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->MOVETYPE_BOUNCE_))
			break;
		// float k = VR_RT_Kind(i);
		k = qc::VR_RT_Kind (i);
		// if(k == xKind || (xKind < 0 && k > 0))
		t0 = k == xKind;
		if (!QI (t0))
		{
			t1 = (xKind < 0.0f) && (k > 0.0f);
		}
		if (t0 || t1)
		{
			// float slot = xPass * 10 + i;
			slot = (xPass * 10.0f) + i;
			// vr_rt_sumok = vr_rt_sumok + (vr_rt_ang[slot] >= 0 && vr_rt_max[slot] <= most);
			t0 = (qc::ArrayGet_vr_rt_ang (slot), F (OFS_RETURN)) >= 0.0f;
			if (QI (t0))
			{
				t1 = (qc::ArrayGet_vr_rt_max (slot), F (OFS_RETURN)) <= most;
			}
			G->vr_rt_sumok = G->vr_rt_sumok + (t0 && t1);
			// vr_rt_sumang = vr_rt_sumang + (vr_rt_ang[slot] >= 0 ? vr_rt_ang[slot] : 180);
			t0 = (qc::ArrayGet_vr_rt_ang (slot), F (OFS_RETURN)) >= 0.0f;
			if (QI (t0))
			{
				t0 = (qc::ArrayGet_vr_rt_ang (slot), F (OFS_RETURN));
				ternary = t0;
			}
			else
			{
				ternary = 180.0f;
			}
			G->vr_rt_sumang = G->vr_rt_sumang + ternary;
			// vr_rt_sumstuck = vr_rt_sumstuck + vr_rt_stuck[slot];
			qc::ArrayGet_vr_rt_stuck (slot);
			G->vr_rt_sumstuck = G->vr_rt_sumstuck + F (OFS_RETURN);
		}
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_revthrow_test.qc:145
void VR_RT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Report);
	float spOk, spAng, spStuck, spOk1, spAng1, b, ok, ang, same, worst, i, d, t0;
	int what, ternary;
	// VR_RT_Sum(0, 0);
	qc::VR_RT_Sum (0.0f, 0.0f);
	// float spOk = vr_rt_sumok, spAng = vr_rt_sumang, spStuck = vr_rt_sumstuck;
	spOk = G->vr_rt_sumok;
	spAng = G->vr_rt_sumang;
	spStuck = G->vr_rt_sumstuck;
	// VR_RT_Sum(1, 0);
	qc::VR_RT_Sum (1.0f, 0.0f);
	// float spOk1 = vr_rt_sumok, spAng1 = vr_rt_sumang;
	spOk1 = G->vr_rt_sumok;
	spAng1 = G->vr_rt_sumang;
	// spAng / VR_RT_SPEARS, VR_RT_SOON * 1000, spOk1, spAng1 / VR_RT_SPEARS));
	qc::VR_Test_Print (game::Str (QI (
	    bi::sprintf (qstr::revthrow_spears_reversed_g_point_first,
	                 spOk,
	                 spAng / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	                 150.0f,
	                 spOk1,
	                 spAng1 / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	        .bits ())));
	// VR_Test_Check(spOk == VR_RT_SPEARS, sprintf("reversed, every spear point first within %.0f ms and staying so (%g of %g; mean %.1f deg at %.0f ms)",
	t0 = spOk == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// VR_RT_SOON * 1000, spOk, VR_RT_SPEARS, spAng / VR_RT_SPEARS, VR_RT_SOON * 1000));
	bi::sprintf (qstr::reversed_every_spear_point_first_within,
	             150.0f,
	             spOk,
	             G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	             spAng / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	             150.0f);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(spStuck == VR_RT_SPEARS, sprintf("... every one stuck in the wall by its point (%g of %g)", spStuck, VR_RT_SPEARS));
	t0 = spStuck == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	bi::sprintf (qstr::every_one_stuck_in_the_wall, spStuck, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(spAng < spAng1, sprintf("... nearer point first than with Reverse Grip Settling: Spears 0 (mean %.1f deg against %.1f; %g point first there)",
	t0 = spAng < spAng1;
	// spAng / VR_RT_SPEARS, spAng1 / VR_RT_SPEARS, spOk1));
	bi::sprintf (qstr::nearer_point_first_than_with_reverse,
	             spAng / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	             spAng1 / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	             spOk1);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// for(float b = 1; b <= 2; b++)
	b = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(b <= 2.0f))
			break;
		// VR_RT_Sum(0, b);
		qc::VR_RT_Sum (0.0f, b);
		// float ok = vr_rt_sumok, ang = vr_rt_sumang;
		ok = G->vr_rt_sumok;
		ang = G->vr_rt_sumang;
		// VR_RT_Sum(1, b);
		qc::VR_RT_Sum (1.0f, b);
		// string what = b == 1 ? "the knight's sword" : "the dagger";
		if (b == 1.0f)
		{
			ternary = qstr::the_knight_s_sword.id ();
		}
		else
		{
			ternary = qstr::the_dagger.id ();
		}
		what = ternary;
		// VR_Test_Check(ok >= vr_rt_sumok && ang < vr_rt_sumang, sprintf("reversed, %s steadier with Reverse Grip Settling: Blades (%g of 3 point first, mean %.1f deg; at
		t0 = (ok >= G->vr_rt_sumok) && (ang < G->vr_rt_sumang);
		// what, ok, ang / 3, vr_rt_sumok, vr_rt_sumang / 3));
		bi::sprintf (qstr::reversed_s_steadier_with_reverse_grip, what, ok, ang / 3.0f, G->vr_rt_sumok, G->vr_rt_sumang / 3.0f);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// }
		b = b + 1.0f;
	}
	// float same = 0;
	same = 0.0f;
	// float worst = 0;
	worst = 0.0f;
	// for(float i = 0; i < VR_RT_THROWS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->MOVETYPE_BOUNCE_))
			break;
		// float d = fabs(vr_rt_ang[20 + i] - vr_rt_ang[10 + i]);
		qc::ArrayGet_vr_rt_ang (20.0f + i);
		t0 = F (OFS_RETURN);
		d = qbi::fabs (t0 - (qc::ArrayGet_vr_rt_ang (10.0f + i), F (OFS_RETURN)));
		// worst = max(worst, d);
		worst = qbi::max_ (worst, d);
		// same = same + (d <= 0.5);
		same = same + (d <= 0.5f);
		// }
		i = i + 1.0f;
	}
	// VR_Test_Check(same == VR_RT_THROWS, sprintf("upright, every throw as a reversed one with both leniencies 0 (%g of %g within 0.5 deg; worst %.2f): upright throws
	t0 = same == G->MOVETYPE_BOUNCE_;
	// same, VR_RT_THROWS, worst));
	bi::sprintf (qstr::upright_every_throw_as_a_reversed, same, G->MOVETYPE_BOUNCE_, worst);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// };
}

// vr_revthrow_test.qc:179
void VR_RT_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Frame);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t, stuck, touched, ang, slot, ternary, t0, t2;
	int w, how, ternary_77507, ternary_77508, ternary_77509;
	glm::vec3 v0;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// if(t > 2)
		if (t > 2.0f)
		{
			// VR_Test_Check(FALSE, "timed out: the pass's tune never took");
			qc::VR_Test_Check (G->cVR_OffHand, qstr::timed_out_the_pass_s_tune);
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			return;
		}
		// if(fabs(cvar_hget(cvarh_vr_throw_point_rev_pole) - VR_RT_PoleFor(vr_rt_on)) > 0.001)
		t0 = qbi::cvar_hget (G->cvarh_vr_throw_point_rev_pole);
		t0 = qbi::fabs (t0 - qc::VR_RT_PoleFor (G->vr_rt_on)) > 0.00100000005f;
		if (QI (t0))
		{
			// return; // (the pass's tune not taken yet)
			return;
		}
		// VR_RT_Throw();
		qc::VR_RT_Throw (self);
		// if(vr_et_w == world)
		if (G->vr_et_w == G->world)
		{
			// VR_Test_Check(FALSE, "the throw made no weapon (the pack not running?)");
			qc::VR_Test_Check (G->cVR_OffHand, qstr::the_throw_made_no_weapon_the);
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			return;
		}
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// return;
		return;
	}
	// if(vr_et_s != 1)
	if (G->vr_et_s != 1.0f)
	{
		// return;
		return;
	}
	// entity w = vr_et_w;
	w = G->vr_et_w.ofs ();
	// float stuck = w.vr_stick_kind != 0;
	stuck = E (w)->vr_stick_kind != 0.0f;
	// float touched = stuck || w.throwhit == QVR_THROWHIT_HIT || vlen(w.velocity) < 3 * VRMetersToUnits();
	t0 = stuck != 0.0f;
	if (!QI (t0))
	{
		t0 = E (w)->throwhit == G->TRUE_;
	}
	t0 = stuck || t0;
	if (!QI (t0))
	{
		t1 = qbi::vlen (E (w)->velocity);
		t2 = 3.0f * qc::VRMetersToUnits ();
		t1 = t1 < t2;
	}
	touched = t0 || t1;
	// if(!touched && t >= VR_RT_SOON)
	if ((!touched) && (t >= G->VR_PARRY_ROCK_))
	{
		// float ang = VR_RT_Angle(VR_RT_Line(w), normalize(w.velocity));
		v0 = qc::VR_RT_Line (Ent (w));
		ang = qc::VR_RT_Angle (v0, qbi::normalize (E (w)->velocity));
		// if(vr_rt_soon < 0)
		if (G->vr_rt_soon < 0.0f)
		{
			// vr_rt_soon = ang;
			G->vr_rt_soon = ang;
		}
		// vr_rt_most = max(vr_rt_most, ang);
		G->vr_rt_most = qbi::max_ (G->vr_rt_most, ang);
	}
	// if(touched || t > 1.5)
	if (touched || (t > 1.5f))
	{
		// float slot = vr_rt_on * 10 + vr_rt_i;
		slot = (G->vr_rt_on * 10.0f) + G->vr_rt_i;
		// vr_rt_ang[slot] = vr_rt_soon;
		qc::ArraySet_vr_rt_ang (slot, G->vr_rt_soon);
		// vr_rt_max[slot] = vr_rt_soon < 0 ? 180 : vr_rt_most;
		if (G->vr_rt_soon < 0.0f)
		{
			ternary = 180.0f;
		}
		else
		{
			ternary = G->vr_rt_most;
		}
		qc::ArraySet_vr_rt_max (slot, ternary);
		// vr_rt_stuck[slot] = 0;
		qc::ArraySet_vr_rt_stuck (slot, 0.0f);
		// if(stuck && w.vr_stick_embed == AXESTICK_POINT)
		t0 = stuck != 0.0f;
		if (QI (t0))
		{
			t0 = E (w)->vr_stick_embed == G->TRUE_;
		}
		if (stuck && t0)
		{
			// vr_rt_stuck[slot] = 1;
			qc::ArraySet_vr_rt_stuck (slot, 1.0f);
		}
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// string how = stuck ? (w.vr_stick_embed == AXESTICK_POINT ? "stuck by its point" : "stuck") : (t > 1.5 ? "timed out" : "bounced");
			if (stuck != 0.0f)
			{
				if (E (w)->vr_stick_embed == G->TRUE_)
				{
					ternary_77507 = qstr::stuck_by_its_point.id ();
				}
				else
				{
					ternary_77507 = qstr::stuck.id ();
				}
				ternary_77508 = ternary_77507;
			}
			else
			{
				if (t > 1.5f)
				{
					ternary_77509 = qstr::timed_out.id ();
				}
				else
				{
					ternary_77509 = qstr::bounced.id ();
				}
				ternary_77508 = ternary_77509;
			}
			how = ternary_77508;
			// VR_RT_Kind(vr_rt_i), vr_rt_soon, vr_rt_most, how, t));
			F (OFS_RETURN) = qc::VR_RT_Kind (G->vr_rt_i);
			bi::dprint (bi::sprintf (qstr::revthrow_pass_g_throw_g_kind,
			                         G->vr_rt_on,
			                         G->vr_rt_i,
			                         F (OFS_RETURN),
			                         G->vr_rt_soon,
			                         G->vr_rt_most,
			                         how,
			                         t));
		}
		// VR_ET_Clean();
		qc::VR_ET_Clean ();
		// vr_rt_i = vr_rt_i + 1;
		G->vr_rt_i = G->vr_rt_i + 1.0f;
		// if(vr_rt_i >= VR_RT_THROWS)
		if (G->vr_rt_i >= G->MOVETYPE_BOUNCE_)
		{
			// vr_rt_i = 0;
			G->vr_rt_i = 0.0f;
			// vr_rt_on = vr_rt_on + 1;
			G->vr_rt_on = G->vr_rt_on + 1.0f;
			// VR_RT_Tune(vr_rt_on);
			qc::VR_RT_Tune (G->vr_rt_on);
		}
		// if(vr_rt_on >= VR_RT_PASSES)
		if (G->vr_rt_on >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// VR_RT_Tune(0);
			qc::VR_RT_Tune (0.0f);
			// setorigin(self, vr_eh_home);
			bi::setorigin (self, G->vr_eh_home);
			// VR_RT_Report();
			qc::VR_RT_Report ();
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_et_on = 0;
			G->vr_et_on = 0.0f;
			// return;
			return;
		}
		// VR_ET_To(0);
		qc::VR_ET_To (0.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_rt_ang ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rt_ang (F (OFS_PARM0));
}
void ArrayGet_vr_rt_max ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rt_max (F (OFS_PARM0));
}
void ArrayGet_vr_rt_stuck ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rt_stuck (F (OFS_PARM0));
}
void ArraySet_vr_rt_ang ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rt_ang (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rt_max ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rt_max (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rt_stuck ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rt_stuck (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RT_PoleFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RT_PoleFor (F (OFS_PARM0));
}
void VR_RT_Tune ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Tune (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RT_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Begin ();
	QCPP_DONEG ();
}
void VR_RT_Angle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RT_Angle (QV (OFS_PARM0), QV (OFS_PARM1));
}
void VR_RT_Line ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RT_Line (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_RT_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RT_Kind (F (OFS_PARM0));
}
void VR_RT_Throw ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Throw (game::self ());
	QCPP_DONEG ();
}
void VR_RT_Sum ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Sum (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RT_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Report ();
	QCPP_DONEG ();
}
void VR_RT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RT_Frame (game::self ());
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
