// vr_ragsmash_test.cpp -- the game code of QuakeC's vr_ragsmash_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_ragsmash_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_rwg_sum_h = 39743;
constexpr int vr_rwg_sum_n = 39695;
constexpr int vr_rwg_sum_rag = 39703;
constexpr int vr_rwg_sum_wall = 39711;
constexpr int vr_rwg_sum_prop = 39719;
constexpr int vr_rwg_sum_most = 39727;
constexpr int vr_rwg_sum_kd = 39735;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RST_Settled = 20865;
constexpr int VR_RST_FindWall = 20866;
constexpr int VR_RST_Fling = 20867;
constexpr int VR_RST_Finish = 20868;
constexpr int VR_RST_Begin = 20869;
constexpr int VR_RWG_Variant = 20870;
constexpr int VR_RWG_Var = 20871;
constexpr int VR_RWG_SetVariant = 20872;
constexpr int VR_RWG_Spawn = 20873;
constexpr int VR_RWG_Begin = 20874;
constexpr int VR_RWG_Finish = 20875;
constexpr int VR_RWG_Frame = 20876;
constexpr int VR_RagSmash_TestFrame = 20877;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_grunt_spawned {60785}; // "a grunt spawned"
constexpr game::StrImm a_held_slam_5_m_s {72665}; // "a held slam (5 m/s): a sound and blood"
constexpr game::StrImm a_slow_touch_2_m_s {72664}; // "a slow touch (2 m/s): no sound, no blood"
constexpr game::StrImm a_wall_near_it_0f_units {72656}; // "a wall near it (%.0f units)"
constexpr game::StrImm active_ragdoll_off {72625}; // "active ragdoll off"
constexpr game::StrImm all_on {72624}; // "all on"
constexpr game::StrImm all_on_open_floor {72627}; // "all on, open floor"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm dog {55666}; // "dog"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm impact_multiplier_2f_the_strike_2f {72668}; // "Impact Multiplier %.2f: the strike %.2f -> %.2f damage"
constexpr game::StrImm it_bled_g {72659}; // "it bled (%g)"
constexpr game::StrImm it_sounded_g {72658}; // "it sounded (%g)"
constexpr game::StrImm its_middle_1f_units_up_while {72636}; // "its middle %.1f units up while a ragdoll"
constexpr game::StrImm kept_its_feet {72648}; // "kept its feet"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm not_up_after_10_s {72650}; // ", NOT UP after 10 s"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm ragsmash {72623}; // "ragsmash"
constexpr game::StrImm ragsmash_flung_at_the_wall_at {72622}; // "ragsmash: flung at the wall at %g m/s (and %g up) from %v\n"
constexpr game::StrImm ragsmash_settled_at_v_g_strikes {72662}; // "ragsmash: settled at %v (%g strikes reported, fastest %.1..."
constexpr game::StrImm ragsmash_the_wall_0f_units_off {72661}; // "ragsmash: the wall %.0f units off its middle\n"
constexpr game::StrImm s_s {60272}; // "%s, %s"
constexpr game::StrImm s_s_g {72651}; // "%s, %s, %g"
constexpr game::StrImm s_s_s_its_middle_1f {72647}; // "%s%s%s, its middle %.1f up"
constexpr game::StrImm staggered {72649}; // ", staggered"
constexpr game::StrImm the_first_smash_at_the_wall {72660}; // "the first smash at the wall (%.1f units off its plane)"
constexpr game::StrImm the_grunt_is_a_corpse_ragdoll {72655}; // "the grunt is a corpse ragdoll"
constexpr game::StrImm the_hard_fling_struck_g_strikes {72657}; // "the hard fling struck (%g strikes, fastest %.1f m/s)"
constexpr game::StrImm the_held_slam_s_volume_3f {72667}; // "the held slam's volume %.3f (strength %.2f, Smash Volume ..."
constexpr game::StrImm the_same_again_at_once_none {72666}; // "the same again at once: none (cooldown)"
constexpr game::StrImm the_soft_fling_neither_sounded_nor {72663}; // "the soft fling neither sounded nor bled (%g, %g)"
constexpr game::StrImm timed_out_or_the_corpse_gone {72654}; // "timed out (or the corpse gone) in state %g (%s ragdoll %g..."
constexpr game::StrImm trial_g_a_wall_within_256 {72646}; // "trial %g: a wall within 256 units"
constexpr game::StrImm trial_g_its_monster_spawned_and {72645}; // "trial %g: its monster spawned and lived (state %g)"
constexpr game::StrImm trial_g_up_again_within_10 {72653}; // "trial %g: up again within 10 s, propped against the wall ..."
constexpr game::StrImm vr_knockdown_chance {52554}; // "vr_knockdown_chance"
constexpr game::StrImm vr_knockdown_debug {52568}; // "vr_knockdown_debug"
constexpr game::StrImm vr_knockdown_wiggle {52603}; // "vr_knockdown_wiggle"
constexpr game::StrImm vr_ragdoll_active {52843}; // "vr_ragdoll_active"
constexpr game::StrImm vr_ragdoll_active_env {52845}; // "vr_ragdoll_active_env"
constexpr game::StrImm vr_ragdoll_active_getup {52846}; // "vr_ragdoll_active_getup"
constexpr game::StrImm vr_ragdoll_active_stagger {52848}; // "vr_ragdoll_active_stagger"
constexpr game::StrImm vr_ragsmash_test {52892}; // "vr_ragsmash_test"
constexpr game::StrImm wallglue {72628}; // "wallglue"
constexpr game::StrImm wallglue_mean_s_rag_2f_s {72639}; // "wallglue: mean %s: rag %.2f s, at the wall %.2f s, proppe..."
constexpr game::StrImm wallglue_s_rag_2f_s_at {72652}; // "wallglue: %s: rag %.2f s, at the wall %.2f s, propped %.2..."
constexpr game::StrImm wiggle_off {72626}; // "wiggle off"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_rag (float indexs___, float value___)
{
	QCPP_ENTERF (25059);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_rag[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_rag[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_rag[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_rag[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_rag[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_rag[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_rag[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_rag[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_wall (float indexs___, float value___)
{
	QCPP_ENTERF (25060);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_wall[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_wall[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_wall[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_wall[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_wall[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_wall[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_wall[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_wall[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_prop (float indexs___, float value___)
{
	QCPP_ENTERF (25061);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_prop[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_prop[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_prop[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_prop[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_prop[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_prop[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_prop[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_prop[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_most (float indexs___, float value___)
{
	QCPP_ENTERF (25062);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_most[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_most[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_most[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_most[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_most[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_most[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_most[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_most[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_kd (float indexs___, float value___)
{
	QCPP_ENTERF (25063);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_kd[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_kd[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_kd[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_kd[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_kd[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_kd[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_kd[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_kd[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_h (float indexs___, float value___)
{
	QCPP_ENTERF (25064);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_h[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_h[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_h[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_h[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_h[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_h[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_h[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_h[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragsmash_test.qc:133
void ArraySet_vr_rwg_sum_n (float indexs___, float value___)
{
	QCPP_ENTERF (25065);
	// float vr_rwg_sum_n[8]; // trials a ragdoll a while
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_n[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_n[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_n[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_n[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_n[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_n[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_n[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_n[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_h (float __indexg)
{
	QCPP_ENTERF (25066);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_h);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_h + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_h + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_h + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_h + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_h + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_h + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_h + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_rwg_sum_h + 7);
	return;
}

// vr_ragsmash_test.qc:133
void ArrayGet_vr_rwg_sum_n (float __indexg)
{
	QCPP_ENTERF (25067);
	// float vr_rwg_sum_n[8]; // trials a ragdoll a while
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_n);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_n + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_n + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_n + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_n + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_n + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_n + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_n + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_rwg_sum_n + 7);
	return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_rag (float __indexg)
{
	QCPP_ENTERF (25068);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_rag);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_rag + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_rag + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_rag + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_rag + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_rag + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_rag + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_rag + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_rwg_sum_rag + 7);
	return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_wall (float __indexg)
{
	QCPP_ENTERF (25069);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_wall);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_wall + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_wall + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_wall + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_wall + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_wall + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_wall + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_wall + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_rwg_sum_wall + 7);
	return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_prop (float __indexg)
{
	QCPP_ENTERF (25070);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_prop);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_prop + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_prop + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_prop + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_prop + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_prop + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_prop + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_prop + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_rwg_sum_prop + 7);
	return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_most (float __indexg)
{
	QCPP_ENTERF (25071);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_most);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_most + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_most + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_most + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_most + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_most + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_most + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_most + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_rwg_sum_most + 7);
	return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_kd (float __indexg)
{
	QCPP_ENTERF (25072);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_kd);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_kd + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_kd + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_rwg_sum_kd + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_kd + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_kd + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_kd + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_rwg_sum_kd + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::vr_rwg_sum_kd + 7);
	return;
}


// vr_ragsmash_test.qc:28
float VR_RST_Settled ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Settled);
	float moved, ternary, t0;
	glm::vec3 at;
	// vector at = (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5;
	at = (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f;
	// float moved = vlen(at - vr_rst_last);
	moved = qbi::vlen (at - G->vr_rst_last);
	// vr_rst_last = at;
	G->vr_rst_last = at;
	// vr_rst_still = moved < 0.6 ? vr_rst_still + 1 : 0; // (a corpse's twitches: its box a few tenths a frame)
	if (moved < 0.600000024f)
	{
		ternary = G->vr_rst_still + 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_rst_still = ternary;
	// return isragdoll(vr_rst_g) && vr_rst_still >= 36;
	t0 = bi::isragdoll (G->vr_rst_g);
	return t0 && (G->vr_rst_still >= 36.0f);
}

// vr_ragsmash_test.qc:39
float VR_RST_FindWall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_FindWall);
	float near_, k, ternary;
	glm::vec3 from;
	// vector from = (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5;
	from = (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f;
	// float near = 2;
	near_ = 2.0f;
	// for(float k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 8.0f))
			break;
		// makevectors('0 1 0' * k * 45);
		bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * k) * 45.0f);
		// traceline(from, from + v_forward * 256, TRUE, vr_rst_g);
		bi::traceline (from, from + (G->v_forward * 256.0f), G->TRUE_, G->vr_rst_g);
		// if(trace_fraction < near && fabs(trace_plane_normal_z) < 0.3)
		if (G->trace_fraction < near_ && qbi::fabs (G->trace_plane_normal.z) < 0.300000012f)
		{
			// near = trace_fraction;
			near_ = G->trace_fraction;
			// vr_rst_way = v_forward;
			G->vr_rst_way = G->v_forward;
			// vr_rst_wall = trace_endpos;
			G->vr_rst_wall = G->trace_endpos;
			// vr_rst_wn = trace_plane_normal;
			G->vr_rst_wn = G->trace_plane_normal;
		}
		// }
		k = k + 1.0f;
	}
	// return near > 1 ? 1000 : near * 256;
	if (near_ > 1.0f)
	{
		ternary = 1000.0f;
		return ternary;
	}
	ternary = near_ * 256.0f;
	return ternary;
}

// vr_ragsmash_test.qc:59
void VR_RST_Fling (float xSpeed, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Fling);
	float u;
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits ();
	// vr_rst_g.velocity = vr_rst_way * xSpeed * u + '0 0 1' * xUp * u;
	G->vr_rst_g.set (&qfields::velocity, ((G->vr_rst_way * xSpeed) * u) + ((glm::vec3 (0.0f, 0.0f, 1.0f) * xUp) * u));
	// vr_rst_g.vr_rag_letgo = VR_Player();
	bi::find (G->world, fld::classname, qstr::player);
	G->vr_rst_g.set (&qfields::vr_rag_letgo, Ent (I (OFS_RETURN)));
	// vr_rst_g.vr_rag_letgo_hand = 0;
	G->vr_rst_g.set (&qfields::vr_rag_letgo_hand, 0.0f);
	// vr_rst_g.vr_rag_letgo_time = time;
	G->vr_rst_g.set (&qfields::vr_rag_letgo_time, G->time);
	// vr_rst_s0 = vr_rsmash_sounds;
	G->vr_rst_s0 = G->vr_rsmash_sounds;
	// vr_rst_b0 = vr_rsmash_bloods;
	G->vr_rst_b0 = G->vr_rsmash_bloods;
	// vr_rst_k0 = vr_rsmash_strikes;
	G->vr_rst_k0 = G->vr_rsmash_strikes;
	// vr_rsmash_fastest = 0;
	G->vr_rsmash_fastest = 0.0f;
	// vr_rst_first = -1;
	G->vr_rst_first = -1.0f;
	// vr_rst_still = 0;
	G->vr_rst_still = 0.0f;
	// vr_rst_frames = 0;
	G->vr_rst_frames = 0.0f;
	// (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5));
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::ragsmash_flung_at_the_wall_at, xSpeed, xUp, (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f)
	        .bits ())));
	// };
}

// vr_ragsmash_test.qc:77
void VR_RST_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Finish);
	// cvar_set("vr_knockdown_debug", ftos(vr_rst_old_debug));
	bi::cvar_set (qstr::vr_knockdown_debug, Str (QI (bi::ftos (G->vr_rst_old_debug).bits ())));
	// vr_rimp_test = 0;
	G->vr_rimp_test = 0.0f;
	// vr_rst_state = 0;
	G->vr_rst_state = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_ragsmash_test.qc:85
void VR_RST_Begin (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Begin);
	glm::vec3 fw, v0;
	// VR_Test_Begin("ragsmash");
	qc::VR_Test_Begin (qstr::ragsmash);
	// vr_rst_old_debug = cvar_hget(cvarh_vr_knockdown_debug);
	G->vr_rst_old_debug = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	// cvar_set("vr_knockdown_debug", ftos(max(1, vr_rst_old_debug))); // (2: the engine's every strike too)
	bi::cvar_set (qstr::vr_knockdown_debug, Str (QI (bi::ftos (qbi::max_ (1.0f, G->vr_rst_old_debug)).bits ())));
	// vr_rimp_test = 1;
	G->vr_rimp_test = 1.0f;
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// vr_rst_g = VR_Test_Spawn(p, 0, p.origin + fw * 128, vectoyaw(fw * -1));
	v0 = E (p)->origin + (fw * 128.0f);
	G->vr_rst_g = qc::VR_Test_Spawn (p, 0.0f, v0, bi::vectoyaw (fw * -1.0f));
	// if(vr_rst_g == world)
	if (G->vr_rst_g == G->world)
	{
		// VR_Test_Check(FALSE, "a grunt spawned");
		qc::VR_Test_Check (G->cVR_OffHand, qstr::a_grunt_spawned);
		// VR_RST_Finish();
		qc::VR_RST_Finish ();
		// return;
		return;
	}
	// vr_rst_state = 1;
	G->vr_rst_state = 1.0f;
	// vr_rst_frames = 0;
	G->vr_rst_frames = 0.0f;
	// vr_rst_still = 0;
	G->vr_rst_still = 0.0f;
	// };
}

// vr_ragsmash_test.qc:141
Str VR_RWG_Variant (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Variant);
	int ternary, ternary_77501, ternary_77502;
	// return v == 0 ? "all on" : v == 1 ? "active ragdoll off" : v == 2 ? "wiggle off" : "all on, open floor";
	if (v == 0.0f)
	{
		ternary = qstr::all_on.id ();
		return Str (ternary);
	}
	if (v == 1.0f)
	{
		ternary_77501 = qstr::active_ragdoll_off.id ();
	}
	else
	{
		if (v == 2.0f)
		{
			ternary_77502 = qstr::wiggle_off.id ();
		}
		else
		{
			ternary_77502 = qstr::all_on_open_floor.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_ragsmash_test.qc:144
float VR_RWG_Var ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Var);
	float t0, t1;
	// float() VR_RWG_Var = { return floor(vr_rwg_trial / 3) - 4 * floor(vr_rwg_trial / 12); };
	t0 = qbi::floor (G->vr_rwg_trial / 3.0f);
	t1 = 4.0f * qbi::floor (G->vr_rwg_trial / 12.0f);
	return t0 - t1;
}

// vr_ragsmash_test.qc:147
void VR_RWG_SetVariant (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_SetVariant);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// cvar_set("vr_ragdoll_active", ftos(v == 1 ? 0 : vr_rwg_keep_active));
	if (v == 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = G->vr_rwg_keep_active;
	}
	bi::cvar_set (qstr::vr_ragdoll_active, Str (QI (bi::ftos (ternary).bits ())));
	// cvar_set("vr_ragdoll_active_stagger", ftos(v == 1 ? 0 : vr_rwg_keep_stagger));
	if (v == 1.0f)
	{
		ternary_77501 = 0.0f;
	}
	else
	{
		ternary_77501 = G->vr_rwg_keep_stagger;
	}
	bi::cvar_set (qstr::vr_ragdoll_active_stagger, Str (QI (bi::ftos (ternary_77501).bits ())));
	// cvar_set("vr_ragdoll_active_getup", ftos(v == 1 ? 0 : vr_rwg_keep_getup));
	if (v == 1.0f)
	{
		ternary_77502 = 0.0f;
	}
	else
	{
		ternary_77502 = G->vr_rwg_keep_getup;
	}
	bi::cvar_set (qstr::vr_ragdoll_active_getup, Str (QI (bi::ftos (ternary_77502).bits ())));
	// cvar_set("vr_ragdoll_active_env", ftos(v == 1 ? 0 : vr_rwg_keep_env));
	if (v == 1.0f)
	{
		ternary_77503 = 0.0f;
	}
	else
	{
		ternary_77503 = G->vr_rwg_keep_env;
	}
	bi::cvar_set (qstr::vr_ragdoll_active_env, Str (QI (bi::ftos (ternary_77503).bits ())));
	// cvar_set("vr_knockdown_wiggle", ftos(v == 2 ? 0 : vr_rwg_keep_wiggle));
	if (v == 2.0f)
	{
		ternary_77504 = 0.0f;
	}
	else
	{
		ternary_77504 = G->vr_rwg_keep_wiggle;
	}
	bi::cvar_set (qstr::vr_knockdown_wiggle, Str (QI (bi::ftos (ternary_77504).bits ())));
	// };
}

// vr_ragsmash_test.qc:156
void VR_RWG_Spawn (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Spawn);
	float kind, ternary;
	// float kind = vr_rwg_trial >= 12 ? 7 : 0; // (the dispenser's: 0 a grunt, 7 a dog)
	if (G->vr_rwg_trial >= 12.0f)
	{
		ternary = 7.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	kind = ternary;
	// VR_RWG_SetVariant(VR_RWG_Var());
	qc::VR_RWG_SetVariant (qc::VR_RWG_Var ());
	// vr_rwg_g = VR_Test_Spawn(p, kind, vr_rwg_spot, vectoyaw(p.origin - vr_rwg_spot));
	G->vr_rwg_g = qc::VR_Test_Spawn (p, kind, G->vr_rwg_spot, bi::vectoyaw (E (p)->origin - G->vr_rwg_spot));
	// vr_rwg_state = 1;
	G->vr_rwg_state = 1.0f;
	// vr_rwg_frames = 0;
	G->vr_rwg_frames = 0.0f;
	// };
}

// vr_ragsmash_test.qc:165
void VR_RWG_Begin (Ent p, float xFirst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Begin);
	float i;
	glm::vec3 fw, v0, v1;
	// VR_Test_Begin("wallglue");
	qc::VR_Test_Begin (qstr::wallglue);
	// vr_rwg_keep_active = cvar_hget(cvarh_vr_ragdoll_active);
	G->vr_rwg_keep_active = qbi::cvar_hget (G->cvarh_vr_ragdoll_active);
	// vr_rwg_keep_stagger = cvar_hget(cvarh_vr_ragdoll_active_stagger);
	G->vr_rwg_keep_stagger = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_stagger);
	// vr_rwg_keep_getup = cvar_hget(cvarh_vr_ragdoll_active_getup);
	G->vr_rwg_keep_getup = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_getup);
	// vr_rwg_keep_env = cvar_hget(cvarh_vr_ragdoll_active_env);
	G->vr_rwg_keep_env = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_env);
	// vr_rwg_keep_wiggle = cvar_hget(cvarh_vr_knockdown_wiggle);
	G->vr_rwg_keep_wiggle = qbi::cvar_hget (G->cvarh_vr_knockdown_wiggle);
	// vr_rwg_keep_chance = cvar_hget(cvarh_vr_knockdown_chance);
	G->vr_rwg_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
	// cvar_set("vr_knockdown_chance", "100"); // (every shove a knockdown, or the active stagger's fall)
	bi::cvar_set (qstr::vr_knockdown_chance, qstr::n100);
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// vr_rwg_sum_rag[i] = 0;
		qc::ArraySet_vr_rwg_sum_rag (i, 0.0f);
		// vr_rwg_sum_wall[i] = 0;
		qc::ArraySet_vr_rwg_sum_wall (i, 0.0f);
		// vr_rwg_sum_prop[i] = 0;
		qc::ArraySet_vr_rwg_sum_prop (i, 0.0f);
		// vr_rwg_sum_most[i] = 0;
		qc::ArraySet_vr_rwg_sum_most (i, 0.0f);
		// vr_rwg_sum_kd[i] = 0;
		qc::ArraySet_vr_rwg_sum_kd (i, 0.0f);
		// vr_rwg_sum_h[i] = 0;
		qc::ArraySet_vr_rwg_sum_h (i, 0.0f);
		// vr_rwg_sum_n[i] = 0;
		qc::ArraySet_vr_rwg_sum_n (i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// vr_rwg_spot = p.origin + normalize(fw) * 128;
	v0 = E (p)->origin;
	v1 = qbi::normalize (fw) * 128.0f;
	G->vr_rwg_spot = v0 + v1;
	// vr_rwg_trial = xFirst; // (vr_ragsmash_test 3: the dogs only, from trial 12)
	G->vr_rwg_trial = xFirst;
	// VR_RWG_Spawn(p);
	qc::VR_RWG_Spawn (p);
	// };
}

// vr_ragsmash_test.qc:193
void VR_RWG_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Finish);
	float c, t0, t1, t2, t3;
	int cell, ternary, height;
	// VR_RWG_SetVariant(0);
	qc::VR_RWG_SetVariant (0.0f);
	// cvar_set("vr_knockdown_chance", ftos(vr_rwg_keep_chance));
	bi::cvar_set (qstr::vr_knockdown_chance, Str (QI (bi::ftos (G->vr_rwg_keep_chance).bits ())));
	// for(float c = 0; c < 8; c++)
	c = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(c < 8.0f))
			break;
		// string cell = sprintf("%s, %s", c >= 4 ? "dog" : "grunt", VR_RWG_Variant(c - 4 * floor(c / 4)));
		if (c >= 4.0f)
		{
			ternary = qstr::dog.id ();
		}
		else
		{
			ternary = qstr::grunt.id ();
		}
		t0 = 4.0f * qbi::floor (c / 4.0f);
		I (OFS_RETURN) = qc::VR_RWG_Variant (c - t0).id ();
		cell = bi::sprintf (qstr::s_s, ternary, F (OFS_RETURN)).id ();
		// string height = sprintf("its middle %.1f units up while a ragdoll", vr_rwg_sum_h[c] / max(1, vr_rwg_sum_n[c]));
		qc::ArrayGet_vr_rwg_sum_h (c);
		t0 = F (OFS_RETURN);
		qc::ArrayGet_vr_rwg_sum_n (c);
		t0 = t0 / qbi::max_ (1.0f, F (OFS_RETURN));
		height = bi::sprintf (qstr::its_middle_1f_units_up_while, t0).id ();
		// cell, vr_rwg_sum_rag[c] / 3, vr_rwg_sum_wall[c] / 3, vr_rwg_sum_prop[c] / 3, vr_rwg_sum_most[c] / 3,
		t0 = (qc::ArrayGet_vr_rwg_sum_rag (c), F (OFS_RETURN)) / 3.0f;
		t1 = (qc::ArrayGet_vr_rwg_sum_wall (c), F (OFS_RETURN)) / 3.0f;
		t2 = (qc::ArrayGet_vr_rwg_sum_prop (c), F (OFS_RETURN)) / 3.0f;
		t3 = (qc::ArrayGet_vr_rwg_sum_most (c), F (OFS_RETURN)) / 3.0f;
		// vr_rwg_sum_kd[c], height));
		qc::ArrayGet_vr_rwg_sum_kd (c);
		qc::VR_Test_Print (Str (
		    QI (bi::sprintf (qstr::wallglue_mean_s_rag_2f_s, cell, t0, t1, t2, t3, F (OFS_RETURN), height).bits ())));
		// }
		c = c + 1.0f;
	}
	// vr_rwg_state = 0;
	G->vr_rwg_state = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_ragsmash_test.qc:209
void VR_RWG_Frame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Frame);
	float t2 = F (87690); // (read before written on a path: the VM's slot)
	float w, open, ternary, ternary_77504, ternary_77505, ternary_77507, rag, ternary_77509, ternary_77510, near_,
	    propped, ternary_77516, ternary_77517, ternary_77518, ternary_77519, c, tick, ternary_77522, hmean, t0;
	int g_, how, ternary_77525, ternary_77526, ternary_77527, cell, ternary_77529;
	glm::vec3 mid, v0, v1;
	// entity g = vr_rwg_g;
	g_ = G->vr_rwg_g.ofs ();
	// vr_rwg_frames = vr_rwg_frames + 1;
	G->vr_rwg_frames = G->vr_rwg_frames + 1.0f;
	// if(!g || g.health <= 0 || (vr_rwg_state < 3 && vr_rwg_frames > 360))
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t2 = E (g_)->health <= 0.0f;
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = (G->vr_rwg_state < 3.0f) && (G->vr_rwg_frames > 360.0f);
	}
	if (t0 || t2)
	{
		// VR_Test_Check(FALSE, sprintf("trial %g: its monster spawned and lived (state %g)", vr_rwg_trial, vr_rwg_state));
		bi::sprintf (qstr::trial_g_its_monster_spawned_and, G->vr_rwg_trial, G->vr_rwg_state);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_RWG_Finish();
		qc::VR_RWG_Finish ();
		// return;
		return;
	}
	// if(vr_rwg_state == 1)
	if (G->vr_rwg_state == 1.0f)
	{
		// if(vr_rwg_frames < 10)
		if (G->vr_rwg_frames < 10.0f)
		{
			// return; // (its spawn done: its health set as it starts)
			return;
		}
		// vr_rst_g = g;
		G->vr_rst_g = Ent (g_);
		// float w = VR_RST_FindWall();
		w = qc::VR_RST_FindWall ();
		// if(w >= 1000)
		if (w >= 1000.0f)
		{
			// VR_Test_Check(FALSE, sprintf("trial %g: a wall within 256 units", vr_rwg_trial));
			bi::sprintf (qstr::trial_g_a_wall_within_256, G->vr_rwg_trial);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// VR_RWG_Finish();
			qc::VR_RWG_Finish ();
			// return;
			return;
		}
		// float open = VR_RWG_Var() == 3;
		open = qc::VR_RWG_Var () == 3.0f;
		// setorigin(g, g.origin + vr_rst_way * (w - g.maxs_x - (open ? 120 : 8)));
		v0 = E (g_)->origin;
		t0 = w - E (g_)->maxs.x;
		if (open != 0.0f)
		{
			ternary = 120.0f;
		}
		else
		{
			ternary = 8.0f;
		}
		bi::setorigin (Ent (g_), v0 + (G->vr_rst_way * (t0 - ternary)));
		// g.angles_y = vectoyaw(vr_rst_wn * (open ? -1 : 1));
		if (open != 0.0f)
		{
			ternary_77504 = -1.0f;
		}
		else
		{
			ternary_77504 = 1.0f;
		}
		bi::vectoyaw (G->vr_rst_wn * ternary_77504);
		QSETF (g_, fld::angles_y, 706574, F (OFS_RETURN));
		// g.ideal_yaw = g.angles_y;
		Ent (g_).set (&qfields::ideal_yaw, E (g_)->angles.y);
		// g.health = 1000;
		Ent (g_).set (&qfields::health, 1000.0f);
		// vr_rwg_half = g.maxs_x;
		G->vr_rwg_half = E (g_)->maxs.x;
		// vr_rwg_h = g.maxs_z - g.mins_z;
		G->vr_rwg_h = E (g_)->maxs.z - E (g_)->mins.z;
		// vr_rwg_floor = g.origin_z + g.mins_z;
		G->vr_rwg_floor = E (g_)->origin.z + E (g_)->mins.z;
		// setorigin(p, g.origin + vr_rst_wn * (g.maxs_x + 16 + 40) * (open ? -1 : 1));
		v0 = E (g_)->origin;
		v1 = G->vr_rst_wn * ((E (g_)->maxs.x + 16.0f) + 40.0f);
		if (open != 0.0f)
		{
			ternary_77505 = -1.0f;
		}
		else
		{
			ternary_77505 = 1.0f;
		}
		bi::setorigin (p, v0 + (v1 * ternary_77505));
		// p.velocity = '0 0 0';
		p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// g.enemy = p;
		Ent (g_).set (&qfields::enemy, p);
		// vr_rwg_state = 2;
		G->vr_rwg_state = 2.0f;
		// vr_rwg_frames = 0;
		G->vr_rwg_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_rwg_state == 2)
	if (G->vr_rwg_state == 2.0f)
	{
		// if(vr_rwg_frames < 18)
		if (G->vr_rwg_frames < 18.0f)
		{
			// return;
			return;
		}
		// vr_rwg_rag = vr_rwg_wallf = vr_rwg_prop = vr_rwg_kd = vr_rwg_stg = vr_rwg_wallmost = vr_rwg_run = vr_rwg_up = 0;
		G->vr_rwg_up = 0.0f;
		G->vr_rwg_run = 0.0f;
		G->vr_rwg_wallmost = 0.0f;
		G->vr_rwg_stg = 0.0f;
		G->vr_rwg_kd = 0.0f;
		G->vr_rwg_prop = 0.0f;
		G->vr_rwg_wallf = 0.0f;
		G->vr_rwg_rag = 0.0f;
		// g.enemy = p;
		Ent (g_).set (&qfields::enemy, p);
		// entity oldSelf = self;
		// self = p;
		{
			const SelfScope selfScope (p);
			// vr_bash_exhaust_dmg = 0;
			G->vr_bash_exhaust_dmg = 0.0f;
			// vr_bash_exhaust_push = 0;
			G->vr_bash_exhaust_push = 0.0f;
			// VR_Bash_Hit(g, g.origin + '0 0 16', vr_rst_way * (VR_RWG_Var() == 3 ? -1 : 1), QVR_HITKIND_SHOVE, -1, 0,
			v0 = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
			t0 = qc::VR_RWG_Var () == 3.0f;
			if (QI (t0))
			{
				ternary_77507 = -1.0f;
			}
			else
			{
				ternary_77507 = 1.0f;
			}
			v1 = G->vr_rst_way * ternary_77507;
			// VR_Shove_HandsPush(TRUE));
			F (OFS_RETURN) = qc::VR_Shove_HandsPush (G->TRUE_);
			qc::VR_Bash_Hit (Ent (g_), v0, v1, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, -1.0f, 0.0f, F (OFS_RETURN));
			// self = oldSelf;
		}
		// vr_rwg_hsum = 0;
		G->vr_rwg_hsum = 0.0f;
		// vr_rwg_state = 3;
		G->vr_rwg_state = 3.0f;
		// vr_rwg_frames = 0;
		G->vr_rwg_frames = 0.0f;
		// return;
		return;
	}
	// float rag = isragdoll(g);
	rag = bi::isragdoll (Ent (g_));
	// vr_rwg_kd = (vr_rwg_kd || (g.vr_knockdown == 1)) ? 1 : 0;
	t0 = G->vr_rwg_kd != 0.0f;
	if (!QI (t0))
	{
		t0 = E (g_)->vr_knockdown == 1.0f;
	}
	if (G->vr_rwg_kd || t0)
	{
		ternary_77509 = 1.0f;
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	G->vr_rwg_kd = ternary_77509;
	// vr_rwg_stg = (vr_rwg_stg || g.vr_kd_stagger) ? 1 : 0;
	if (G->vr_rwg_stg || E (g_)->vr_kd_stagger)
	{
		ternary_77510 = 1.0f;
	}
	else
	{
		ternary_77510 = 0.0f;
	}
	G->vr_rwg_stg = ternary_77510;
	// float near = FALSE;
	near_ = 0.0f;
	// float propped = FALSE;
	propped = 0.0f;
	// if(rag)
	if (rag != 0.0f)
	{
		// vector mid = ragdollpoint(g, 0, '0 0 0', 2);
		mid = bi::ragdollpoint (Ent (g_), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		// near = (((mid - vr_rst_wall) * vr_rst_wn) <= (vr_rwg_half + 12));
		near_ = qdot (mid - G->vr_rst_wall, G->vr_rst_wn) <= (G->vr_rwg_half + 12.0f);
		// propped = (near && ((mid_z - vr_rwg_floor) > (vr_rwg_h / 3)));
		t0 = near_ != 0.0f;
		if (QI (t0))
		{
			t0 = (mid.z - G->vr_rwg_floor) > (G->vr_rwg_h / 3.0f);
		}
		propped = near_ && t0;
		// vr_rwg_hsum = vr_rwg_hsum + (mid_z - vr_rwg_floor);
		G->vr_rwg_hsum = G->vr_rwg_hsum + (mid.z - G->vr_rwg_floor);
		// vr_rwg_rag++;
		G->vr_rwg_rag = G->vr_rwg_rag + 1.0f;
	}
	// vr_rwg_wallf = vr_rwg_wallf + (near ? 1 : 0);
	if (near_ != 0.0f)
	{
		ternary_77516 = 1.0f;
	}
	else
	{
		ternary_77516 = 0.0f;
	}
	G->vr_rwg_wallf = G->vr_rwg_wallf + ternary_77516;
	// vr_rwg_prop = vr_rwg_prop + (propped ? 1 : 0);
	if (propped != 0.0f)
	{
		ternary_77517 = 1.0f;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	G->vr_rwg_prop = G->vr_rwg_prop + ternary_77517;
	// vr_rwg_run = propped ? vr_rwg_run + 1 : 0;
	if (propped != 0.0f)
	{
		ternary_77518 = G->vr_rwg_run + 1.0f;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	G->vr_rwg_run = ternary_77518;
	// vr_rwg_wallmost = max(vr_rwg_wallmost, vr_rwg_run);
	G->vr_rwg_wallmost = qbi::max_ (G->vr_rwg_wallmost, G->vr_rwg_run);
	// vr_rwg_up = (rag || g.vr_knockdown) ? 0 : vr_rwg_up + 1;
	if (rag || E (g_)->vr_knockdown)
	{
		ternary_77519 = 0.0f;
	}
	else
	{
		ternary_77519 = G->vr_rwg_up + 1.0f;
	}
	G->vr_rwg_up = ternary_77519;
	// if(vr_rwg_up < 72 && vr_rwg_frames < 720)
	if ((G->vr_rwg_up < 72.0f) && (G->vr_rwg_frames < 720.0f))
	{
		// return;
		return;
	}
	// float c = floor(vr_rwg_trial / 3);
	c = qbi::floor (G->vr_rwg_trial / 3.0f);
	// float tick = 1 / 72; // (fast mode: a frame is 1/72 s of game time)
	tick = 0.013888889f;
	// vr_rwg_sum_rag[c] = vr_rwg_sum_rag[c] + vr_rwg_rag * tick;
	qc::ArrayGet_vr_rwg_sum_rag (c);
	qc::ArraySet_vr_rwg_sum_rag (c, F (OFS_RETURN) + (G->vr_rwg_rag * tick));
	// vr_rwg_sum_wall[c] = vr_rwg_sum_wall[c] + vr_rwg_wallf * tick;
	qc::ArrayGet_vr_rwg_sum_wall (c);
	qc::ArraySet_vr_rwg_sum_wall (c, F (OFS_RETURN) + (G->vr_rwg_wallf * tick));
	// vr_rwg_sum_prop[c] = vr_rwg_sum_prop[c] + vr_rwg_prop * tick;
	qc::ArrayGet_vr_rwg_sum_prop (c);
	qc::ArraySet_vr_rwg_sum_prop (c, F (OFS_RETURN) + (G->vr_rwg_prop * tick));
	// vr_rwg_sum_most[c] = vr_rwg_sum_most[c] + vr_rwg_wallmost * tick;
	qc::ArrayGet_vr_rwg_sum_most (c);
	qc::ArraySet_vr_rwg_sum_most (c, F (OFS_RETURN) + (G->vr_rwg_wallmost * tick));
	// vr_rwg_sum_kd[c] = vr_rwg_sum_kd[c] + (vr_rwg_kd ? 1 : 0);
	qc::ArrayGet_vr_rwg_sum_kd (c);
	t2 = F (OFS_RETURN);
	if (G->vr_rwg_kd != 0.0f)
	{
		ternary_77522 = 1.0f;
	}
	else
	{
		ternary_77522 = 0.0f;
	}
	qc::ArraySet_vr_rwg_sum_kd (c, t2 + ternary_77522);
	// float hmean = vr_rwg_hsum / max(1, vr_rwg_rag);
	F (OFS_RETURN) = qbi::max_ (1.0f, G->vr_rwg_rag);
	hmean = G->vr_rwg_hsum / F (OFS_RETURN);
	// if(vr_rwg_rag >= 36)
	if (G->vr_rwg_rag >= 36.0f)
	{
		// vr_rwg_sum_h[c] = vr_rwg_sum_h[c] + hmean;
		t0 = (qc::ArrayGet_vr_rwg_sum_h (c), F (OFS_RETURN)) + hmean;
		qc::ArraySet_vr_rwg_sum_h (c, t0);
		// vr_rwg_sum_n[c] = vr_rwg_sum_n[c] + 1;
		t0 = (qc::ArrayGet_vr_rwg_sum_n (c), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_vr_rwg_sum_n (c, t0);
	}
	// string how = sprintf("%s%s%s, its middle %.1f up", vr_rwg_kd ? "knocked down" : "kept its feet",
	if (G->vr_rwg_kd != 0.0f)
	{
		ternary_77525 = qstr::knocked_down.id ();
	}
	else
	{
		ternary_77525 = qstr::kept_its_feet.id ();
		// vr_rwg_stg ? ", staggered" : "", vr_rwg_up < 72 ? ", NOT UP after 10 s" : "", hmean);
	}
	if (G->vr_rwg_stg != 0.0f)
	{
		ternary_77526 = qstr::staggered.id ();
	}
	else
	{
		ternary_77526 = qstr::empty.id ();
	}
	if (G->vr_rwg_up < 72.0f)
	{
		ternary_77527 = qstr::not_up_after_10_s.id ();
	}
	else
	{
		ternary_77527 = qstr::empty.id ();
	}
	how = bi::sprintf (qstr::s_s_s_its_middle_1f, ternary_77525, ternary_77526, ternary_77527, hmean).id ();
	// string cell = sprintf("%s, %s, %g", vr_rwg_trial >= 12 ? "dog" : "grunt", VR_RWG_Variant(VR_RWG_Var()),
	if (G->vr_rwg_trial >= 12.0f)
	{
		ternary_77529 = qstr::dog.id ();
	}
	else
	{
		ternary_77529 = qstr::grunt.id ();
	}
	I (OFS_RETURN) = qc::VR_RWG_Variant (qc::VR_RWG_Var ()).id ();
	// vr_rwg_trial - 3 * c);
	cell = bi::sprintf (qstr::s_s_g, ternary_77529, F (OFS_RETURN), G->vr_rwg_trial - (3.0f * c)).id ();
	// vr_rwg_rag * tick, vr_rwg_wallf * tick, vr_rwg_prop * tick, vr_rwg_wallmost * tick, how));
	t2 = G->vr_rwg_wallf * tick;
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::wallglue_s_rag_2f_s_at, cell, G->vr_rwg_rag * tick, t2, G->vr_rwg_prop * tick, G->vr_rwg_wallmost * tick, how)
	        .bits ())));
	// VR_Test_Check(vr_rwg_up >= 72 && vr_rwg_wallmost * tick <= VR_RWG_MOST,
	t0 = G->vr_rwg_up >= 72.0f && (G->vr_rwg_wallmost * tick) <= G->AID_PLASMA_;
	// VR_RWG_MOST, vr_rwg_wallmost * tick));
	bi::sprintf (qstr::trial_g_up_again_within_10, G->vr_rwg_trial, G->AID_PLASMA_, G->vr_rwg_wallmost * tick);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// remove(g);
	bi::remove (Ent (g_));
	// vr_rwg_g = world;
	G->vr_rwg_g = G->world;
	// vr_rwg_trial = vr_rwg_trial + 1;
	G->vr_rwg_trial = G->vr_rwg_trial + 1.0f;
	// if(vr_rwg_trial >= VR_RWG_TRIALS)
	if (G->vr_rwg_trial >= G->IID_NAILS_)
	{
		// VR_RWG_Finish();
		qc::VR_RWG_Finish ();
		// return;
		return;
	}
	// VR_RWG_Spawn(p);
	qc::VR_RWG_Spawn (p);
	// };
}

// vr_ragsmash_test.qc:327
void VR_RagSmash_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagSmash_TestFrame);
	float request, w, d, s1, b1, sv_, mult, d1, t0, t1;
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(vr_rwg_state > 0)
	if (G->vr_rwg_state > 0.0f)
	{
		// if(p)
		if (p)
		{
			// VR_RWG_Frame(p);
			qc::VR_RWG_Frame (Ent (p));
		}
		// return;
		return;
	}
	// if(vr_rst_state == 0)
	if (G->vr_rst_state == 0.0f)
	{
		// float request = cvar_hget(cvarh_vr_ragsmash_test);
		request = qbi::cvar_hget (G->cvarh_vr_ragsmash_test);
		// if(!request || !p)
		if ((!request) || QCPP_ENOT (p))
		{
			// return;
			return;
		}
		// cvar_set("vr_ragsmash_test", "0");
		bi::cvar_set (qstr::vr_ragsmash_test, qstr::n0);
		// if(request == 1)
		if (request == 1.0f)
		{
			// VR_RST_Begin(p);
			qc::VR_RST_Begin (Ent (p));
		}
		// if(request == 2)
		if (request == 2.0f)
		{
			// VR_RWG_Begin(p, 0);
			qc::VR_RWG_Begin (Ent (p), 0.0f);
		}
		// if(request == 3)
		if (request == 3.0f)
		{
			// VR_RWG_Begin(p, 12);
			qc::VR_RWG_Begin (Ent (p), 12.0f);
		}
		// return;
		return;
	}
	// vr_rst_frames = vr_rst_frames + 1;
	G->vr_rst_frames = G->vr_rst_frames + 1.0f;
	// if(vr_rst_frames > VR_RST_GIVEUP || !vr_rst_g || vr_rst_g.vr_gib)
	t0 = (G->vr_rst_frames > G->VR_BT_FRAMES_) || QCPP_ENOT (G->vr_rst_g);
	if (t0 || E (G->vr_rst_g)->vr_gib)
	{
		// vr_rst_state, vr_rst_g.classname, isragdoll(vr_rst_g), vr_rst_g.health, vr_rst_still));
		bi::isragdoll (G->vr_rst_g);
		bi::sprintf (qstr::timed_out_or_the_corpse_gone,
		             G->vr_rst_state,
		             E (G->vr_rst_g)->classname.bits (),
		             F (OFS_RETURN),
		             E (G->vr_rst_g)->health,
		             G->vr_rst_still);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_RST_Finish();
		qc::VR_RST_Finish ();
		// return;
		return;
	}
	// if(vr_rst_state == 1)
	if (G->vr_rst_state == 1.0f)
	{
		// if(vr_rst_frames < 10)
		if (G->vr_rst_frames < 10.0f)
		{
			// return;
			return;
		}
		// float w = VR_RST_FindWall();
		w = qc::VR_RST_FindWall ();
		// if(w < 1000)
		if (w < 1000.0f)
		{
			// setorigin(vr_rst_g, vr_rst_g.origin + vr_rst_way * (w - 48 - vr_rst_g.maxs_x));
			bi::setorigin (G->vr_rst_g,
			               E (G->vr_rst_g)->origin + (G->vr_rst_way * ((w - 48.0f) - E (G->vr_rst_g)->maxs.x)));
		}
		// T_Damage(vr_rst_g, world, p, vr_rst_g.health + 1);
		qc::T_Damage (G->vr_rst_g, G->world, Ent (p), E (G->vr_rst_g)->health + 1.0f);
		// vr_rst_state = 2;
		G->vr_rst_state = 2.0f;
		// vr_rst_frames = 0;
		G->vr_rst_frames = 0.0f;
		// vr_rst_still = 0;
		G->vr_rst_still = 0.0f;
		// return;
		return;
	}
	// if(vr_rst_state >= 3 && vr_rst_first < 0 && vr_rsmash_sounds > vr_rst_s0)
	t0 = (G->vr_rst_state >= 3.0f) && (G->vr_rst_first < 0.0f);
	if (t0 && (G->vr_rsmash_sounds > G->vr_rst_s0))
	{
		// vr_rst_first = fabs((vr_rsmash_at - vr_rst_wall) * vr_rst_wn);
		G->vr_rst_first = qbi::fabs (qdot (G->vr_rsmash_at - G->vr_rst_wall, G->vr_rst_wn));
	}
	// if(!VR_RST_Settled() || vr_rst_frames < 36)
	t0 = !qc::VR_RST_Settled ();
	if (t0 || (G->vr_rst_frames < 36.0f))
	{
		// return;
		return;
	}
	// if(vr_rst_state == 2)
	if (G->vr_rst_state == 2.0f)
	{
		// VR_Test_Check(isragdoll(vr_rst_g) && vr_rst_g.health <= 0, "the grunt is a corpse ragdoll");
		t0 = bi::isragdoll (G->vr_rst_g);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->vr_rst_g)->health <= 0.0f;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::the_grunt_is_a_corpse_ragdoll);
		// float d = VR_RST_FindWall();
		d = qc::VR_RST_FindWall ();
		// VR_Test_Check(d < 160, sprintf("a wall near it (%.0f units)", d));
		t0 = d < 160.0f;
		bi::sprintf (qstr::a_wall_near_it_0f_units, d);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(d >= 160)
		if (d >= 160.0f)
		{
			// VR_RST_Finish();
			qc::VR_RST_Finish ();
			// return;
			return;
		}
		// VR_RST_Fling(9, 0.5);
		qc::VR_RST_Fling (9.0f, 0.5f);
		// vr_rst_state = 3;
		G->vr_rst_state = 3.0f;
		// return;
		return;
	}
	// if(vr_rst_state == 3)
	if (G->vr_rst_state == 3.0f)
	{
		// VR_Test_Check(vr_rsmash_strikes > vr_rst_k0, sprintf("the hard fling struck (%g strikes, fastest %.1f m/s)",
		t0 = G->vr_rsmash_strikes > G->vr_rst_k0;
		// vr_rsmash_strikes - vr_rst_k0, vr_rsmash_fastest));
		bi::sprintf (qstr::the_hard_fling_struck_g_strikes, G->vr_rsmash_strikes - G->vr_rst_k0, G->vr_rsmash_fastest);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_rsmash_sounds > vr_rst_s0, sprintf("it sounded (%g)", vr_rsmash_sounds - vr_rst_s0));
		t0 = G->vr_rsmash_sounds > G->vr_rst_s0;
		bi::sprintf (qstr::it_sounded_g, G->vr_rsmash_sounds - G->vr_rst_s0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_rsmash_bloods > vr_rst_b0, sprintf("it bled (%g)", vr_rsmash_bloods - vr_rst_b0));
		t0 = G->vr_rsmash_bloods > G->vr_rst_b0;
		bi::sprintf (qstr::it_bled_g, G->vr_rsmash_bloods - G->vr_rst_b0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_rst_first >= 0 && vr_rst_first <= 24, sprintf("the first smash at the wall (%.1f units off its plane)",
		t0 = (G->vr_rst_first >= 0.0f) && (G->vr_rst_first <= 24.0f);
		// vr_rst_first));
		bi::sprintf (qstr::the_first_smash_at_the_wall, G->vr_rst_first);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Print(sprintf("ragsmash: the wall %.0f units off its middle\n", VR_RST_FindWall()));
		F (OFS_RETURN) = qc::VR_RST_FindWall ();
		qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::ragsmash_the_wall_0f_units_off, F (OFS_RETURN)).bits ())));
		// VR_RST_Fling(1, 2.4); // (up off the floor, a new touch: it lands back on it as softly)
		qc::VR_RST_Fling (1.0f, 2.4000001f);
		// vr_rst_state = 4;
		G->vr_rst_state = 4.0f;
		// return;
		return;
	}
	// if(vr_rst_state == 4)
	if (G->vr_rst_state == 4.0f)
	{
		// (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5, vr_rsmash_strikes - vr_rst_k0, vr_rsmash_fastest));
		qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::ragsmash_settled_at_v_g_strikes,
		                                         (E (G->vr_rst_g)->absmin + E (G->vr_rst_g)->absmax) * 0.5f,
		                                         G->vr_rsmash_strikes - G->vr_rst_k0,
		                                         G->vr_rsmash_fastest)
		                                .bits ())));
		// VR_Test_Check(vr_rsmash_sounds == vr_rst_s0 && vr_rsmash_bloods == vr_rst_b0,
		t0 = (G->vr_rsmash_sounds == G->vr_rst_s0) && (G->vr_rsmash_bloods == G->vr_rst_b0);
		// sprintf("the soft fling neither sounded nor bled (%g, %g)", vr_rsmash_sounds - vr_rst_s0, vr_rsmash_bloods - vr_rst_b0));
		bi::sprintf (qstr::the_soft_fling_neither_sounded_nor,
		             G->vr_rsmash_sounds - G->vr_rst_s0,
		             G->vr_rsmash_bloods - G->vr_rst_b0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float s1 = vr_rsmash_sounds;
		s1 = G->vr_rsmash_sounds;
		// float b1 = vr_rsmash_bloods;
		b1 = G->vr_rsmash_bloods;
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 2, 15, 2, 0, vr_rst_wn);
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 2.0f, 15.0f, 2.0f, 0.0f, G->vr_rst_wn);
		// VR_Test_Check(vr_rsmash_sounds == s1 && vr_rsmash_bloods == b1, "a slow touch (2 m/s): no sound, no blood");
		t1 = G->vr_rsmash_bloods == b1;
		qc::VR_Test_Check (float (float (G->vr_rsmash_sounds == s1) && t1), qstr::a_slow_touch_2_m_s);
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 5, 30, 5, 1, vr_rst_wn);
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		// VR_Test_Check(vr_rsmash_sounds == s1 + 1 && vr_rsmash_bloods == b1 + 1, "a held slam (5 m/s): a sound and blood");
		t0 = G->vr_rsmash_sounds == (s1 + 1.0f);
		if (QI (t0))
		{
			t1 = G->vr_rsmash_bloods == (b1 + 1.0f);
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::a_held_slam_5_m_s);
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 5, 30, 5, 1, vr_rst_wn);
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		// VR_Test_Check(vr_rsmash_sounds == s1 + 1 && vr_rsmash_bloods == b1 + 1, "the same again at once: none (cooldown)");
		t0 = G->vr_rsmash_sounds == (s1 + 1.0f);
		if (QI (t0))
		{
			t1 = G->vr_rsmash_bloods == (b1 + 1.0f);
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::the_same_again_at_once_none);
		// float sv = cvar_hget(cvarh_vr_ragsmash_volume);
		sv_ = qbi::cvar_hget (G->cvarh_vr_ragsmash_volume);
		// VR_Test_Check(fabs(sv - 1.35) < 0.001 && fabs(vr_rsmash_vol - min(4, (0.25 + 0.75 * vr_rsmash_t) * sv)) < 0.001 &&
		t0 = qbi::fabs (sv_ - 1.35000002f) < 0.00100000005f &&
		     qbi::fabs (G->vr_rsmash_vol - qbi::min_ (4.0f, (0.25f + (0.75f * G->vr_rsmash_t)) * sv_)) < 0.00100000005f;
		// vr_rsmash_vol > 1, sprintf("the held slam's volume %.3f (strength %.2f, Smash Volume %.2f: louder than full)",
		t0 = t0 && (G->vr_rsmash_vol > 1.0f);
		// vr_rsmash_vol, vr_rsmash_t, sv));
		bi::sprintf (qstr::the_held_slam_s_volume_3f, G->vr_rsmash_vol, G->vr_rsmash_t, sv_);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float mult = cvar_hget(cvarh_vr_ragimpact_mult);
		mult = qbi::cvar_hget (G->cvarh_vr_ragimpact_mult);
		// float d1 = VR_RagImpact_Scale(VR_RagImpact_Amount(30, 5 - max(0.25, cvar_hget(cvarh_vr_ragimpact_held_speed))),
		t0 = 5.0f - qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_ragimpact_held_speed));
		// VR_RagImpact_Piece(vr_rst_g, vr_rst_wall));
		t0 = qc::VR_RagImpact_Amount (30.0f, t0);
		F (OFS_RETURN) = qc::VR_RagImpact_Piece (G->vr_rst_g, G->vr_rst_wall);
		d1 = qc::VR_RagImpact_Scale (t0, F (OFS_RETURN));
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 5, 30, 5, 1, vr_rst_wn);
		qc::VR_RagImpact_Hit (G->vr_rst_g, G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		// VR_Test_Check(mult > 1 && d1 > 0.5 && fabs(vr_rimp_last - d1 * mult) < 0.01, // (the shipped default: 1.25 since fc3f51a52)
		t1 = d1 > 0.5f;
		t0 = ((mult > 1.0f) && t1) && qbi::fabs (G->vr_rimp_last - (d1 * mult)) < 0.00999999978f;
		// sprintf("Impact Multiplier %.2f: the strike %.2f -> %.2f damage", mult, d1, vr_rimp_last));
		bi::sprintf (qstr::impact_multiplier_2f_the_strike_2f, mult, d1, G->vr_rimp_last);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_RST_Finish();
		qc::VR_RST_Finish ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_rwg_sum_rag ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_rag (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rwg_sum_wall ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_wall (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rwg_sum_prop ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_prop (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rwg_sum_most ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_most (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rwg_sum_kd ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_kd (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rwg_sum_h ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_h (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rwg_sum_n ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_n (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_rwg_sum_h ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_h (F (OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_n ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_n (F (OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_rag ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_rag (F (OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_wall ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_wall (F (OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_prop ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_prop (F (OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_most ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_most (F (OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_kd ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_kd (F (OFS_PARM0));
}
void VR_RST_Settled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RST_Settled ();
}
void VR_RST_FindWall ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RST_FindWall ();
}
void VR_RST_Fling ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_Fling (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RST_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_Finish ();
	QCPP_DONEG ();
}
void VR_RST_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_RST_Begin (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RWG_Variant ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RWG_Variant (F (OFS_PARM0)).id ();
}
void VR_RWG_Var ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RWG_Var ();
}
void VR_RWG_SetVariant ()
{
	float* const qg = qcvm->globals;
	qc::VR_RWG_SetVariant (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RWG_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_RWG_Spawn (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RWG_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_RWG_Begin (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RWG_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_RWG_Finish ();
	QCPP_DONEG ();
}
void VR_RWG_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RWG_Frame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RagSmash_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RagSmash_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
