// vr_armedgrunt_range_test.cpp -- the game code of QuakeC's vr_armedgrunt_range_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "console.h"
#include "../vr/cvars/vr_cvars_misc_g.hpp"
#include <stdio.h>
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_range_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agaim_raw = 41821;
constexpr int vr_agaim_lat = 41831;
constexpr int vr_agaim_cnt = 41841;
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
constexpr int weapon = 50;
constexpr int weapon2 = 125;
constexpr int velocity_y = 17;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRG_Wid = 21251;
constexpr int VR_AGRG_CaseName = 21252;
constexpr int VR_AGRG_Frame = 21253;
constexpr int VR_AGAIM_Wid = 21254;
constexpr int VR_AGAIM_Frame = 21255;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm aim {73866}; // "aim: "
constexpr game::StrImm aim_kind_g {73859}; // "aim: kind %g"
constexpr game::StrImm alive_holding {73854}; // ", alive, holding "
constexpr game::StrImm bin_shots_right_of_you_aimed {73867}; // " (bin: shots, right of you aimed from its grip / as fired):"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm charging_axe {73850}; // "charging, axe"
constexpr game::StrImm colon {72407}; // ":"
constexpr game::StrImm first_thrust_at_0f_reach_g {73856}; // " first thrust at %.0f (reach %g), %s:"
constexpr game::StrImm g_g_g_1f_1f {73868}; // " %g-%g: %g, %+.1f / %+.1f;"
constexpr game::StrImm g_shoves {73858}; // " %g shoves:"
constexpr game::StrImm it_cut_you {73857}; // "it cut you"
constexpr game::StrImm killed_holding {73855}; // ", killed, holding "
constexpr game::StrImm missed {55811}; // "missed"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm range_s_dist_min_0f_mean {73853}; // "range: %s: dist min %.0f mean %.0f, inside 64 %.2f s, sho..."
constexpr game::StrImm range_vr_agrunt_range_g_scale {73852}; // "range: vr_agrunt_range %g, scale %g, walkfire %g, kind %g"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm vr_agrunt_aim_error {51224}; // "vr_agrunt_aim_error"
constexpr game::StrImm vr_agrunt_range {51362}; // "vr_agrunt_range"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm walking_at_it {73849}; // "walking at it"
constexpr game::StrImm walking_at_it_axe {73851}; // "walking at it, axe"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace
{
// Test 48's own state.
struct TestFixture
{
	float geomod; // vr_geomod as it was
	float idle; // s you were within 64 of it with nothing keeping it from its shove (not staggered)
	char say[160];
} rangeRun;
// ... and at most this long: its shove takes you standing by it vr_enemy_shove_delay (0.5 s), then a step's frames
constexpr float kIdleMost = 1.0f;
} // namespace

namespace qc
{

// vr_armedgrunt_range_test.qc:249
void ArraySet_vr_agaim_raw (float indexs___, float value___)
{
	QCPP_ENTERF (25138);
	// float vr_agaim_raw[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_agaim_raw[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_agaim_raw[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->vr_agaim_raw[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_agaim_raw[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_agaim_raw[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->vr_agaim_raw[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_agaim_raw[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->vr_agaim_raw[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_agaim_raw[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->vr_agaim_raw[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_range_test.qc:250
void ArraySet_vr_agaim_lat (float indexs___, float value___)
{
	QCPP_ENTERF (25139);
	// float vr_agaim_lat[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_agaim_lat[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_agaim_lat[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->vr_agaim_lat[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_agaim_lat[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_agaim_lat[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->vr_agaim_lat[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_agaim_lat[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->vr_agaim_lat[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_agaim_lat[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->vr_agaim_lat[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_range_test.qc:251
void ArraySet_vr_agaim_cnt (float indexs___, float value___)
{
	QCPP_ENTERF (25140);
	// float vr_agaim_cnt[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_agaim_cnt[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_agaim_cnt[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->vr_agaim_cnt[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_agaim_cnt[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_agaim_cnt[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->vr_agaim_cnt[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_agaim_cnt[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->vr_agaim_cnt[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_agaim_cnt[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->vr_agaim_cnt[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_range_test.qc:249
void ArrayGet_vr_agaim_raw (float __indexg)
{
	QCPP_ENTERF (25141);
	// float vr_agaim_raw[10];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_agaim_raw);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_agaim_raw + 1);
					return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_agaim_raw + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_agaim_raw + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_agaim_raw + 4);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_agaim_raw + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_agaim_raw + 6);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_agaim_raw + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_agaim_raw + 8);
			return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_agaim_raw + 9);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 10.0f));
	QCPP_RETURNG (g::vr_agaim_raw + 9);
	return;
}

// vr_armedgrunt_range_test.qc:250
void ArrayGet_vr_agaim_lat (float __indexg)
{
	QCPP_ENTERF (25142);
	// float vr_agaim_lat[10];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_agaim_lat);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_agaim_lat + 1);
					return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_agaim_lat + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_agaim_lat + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_agaim_lat + 4);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_agaim_lat + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_agaim_lat + 6);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_agaim_lat + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_agaim_lat + 8);
			return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_agaim_lat + 9);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 10.0f));
	QCPP_RETURNG (g::vr_agaim_lat + 9);
	return;
}

// vr_armedgrunt_range_test.qc:251
void ArrayGet_vr_agaim_cnt (float __indexg)
{
	QCPP_ENTERF (25143);
	// float vr_agaim_cnt[10];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_agaim_cnt);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_agaim_cnt + 1);
					return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_agaim_cnt + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_agaim_cnt + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_agaim_cnt + 4);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_agaim_cnt + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_agaim_cnt + 6);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_agaim_cnt + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_agaim_cnt + 8);
			return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_agaim_cnt + 9);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 10.0f));
	QCPP_RETURNG (g::vr_agaim_cnt + 9);
	return;
}


// vr_armedgrunt_range_test.qc:40
float VR_AGRG_Wid (float i)
{
	const FnFrame frame (fnum::VR_AGRG_Wid);
	// if(i == 0) { return WID_SHOTGUN; }
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) { return WID_SUPER_SHOTGUN; }
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2) { return WID_NAILGUN; }
	if (i == 2.0f)
	{
		return 6.0f;
	}
	// if(i == 3) { return WID_SUPER_NAILGUN; }
	if (i == 3.0f)
	{
		return 7.0f;
	}
	// if(i == 4) { return WID_LIGHTNING; }
	if (i == 4.0f)
	{
		return 11.0f;
	}
	// if(i == 5) { return WID_ROCKET_LAUNCHER; }
	if (i == 5.0f)
	{
		return 10.0f;
	}
	// if(i == 6) { return WID_GRUNTGUN; }
	if (i == 6.0f)
	{
		return 15.0f;
	}
	// if(i == 7) { return WID_ENFRIFLE; }
	if (i == 7.0f)
	{
		return 16.0f;
	}
	// if(i == 8) { return WID_AXE; }
	if (i == 8.0f)
	{
		return 2.0f;
	}
	// return WID_CHAINSAW;
	return 14.0f;
}

// vr_armedgrunt_range_test.qc:54
Str VR_AGRG_CaseName (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRG_CaseName);
	int ternary, ternary_77501, ternary_77502;
	// return c == 0 ? "standing" : c == 1 ? "walking at it" : c == 2 ? "charging, axe" : "walking at it, axe";
	if (c == 0.0f)
	{
		ternary = qstr::standing.id ();
		return Str (ternary);
	}
	if (c == 1.0f)
	{
		ternary_77501 = qstr::walking_at_it.id ();
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = qstr::charging_axe.id ();
		}
		else
		{
			ternary_77502 = qstr::walking_at_it_axe.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_range_test.qc:59
void VR_AGRG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRG_Frame);
	float t2 = F (77533); // (read before written on a path: the VM's slot)
	float one, last, ternary, ternary_77504, alive, d, sp, ternary_77511, ternary_77512, ternary_77513, ds, wid, mean,
	    shoves, t0, t1;
	int p, g_, s, ternary_77524, ternary_77525, ternary_77526;
	glm::vec3 to, v, ternary_77517, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float one = rint(cvar_hget(cvarh_scratch1));
	one = qbi::rint (qbi::cvar_hget (G->cvarh_scratch1));
	// float last = rint(cvar_hget(cvarh_scratch2)); // (scratch1 N, scratch2 M: weapons N..M)
	last = qbi::rint (qbi::cvar_hget (G->cvarh_scratch2));
	// if(one < 1)
	if (one < 1.0f)
	{
		// last = VR_AGRG_N;
		last = G->MOVETYPE_BOUNCE_;
		// else if(last < one)
	}
	else if (last < one)
	{
		// last = one;
		last = one;
	}
	// last = min(last, VR_AGRG_N);
	last = qbi::min_ (last, G->MOVETYPE_BOUNCE_);
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agrg_start = p.origin;
		G->vr_agrg_start = E (p)->origin;
		// vr_agrg_yaw0 = p.angles_y;
		G->vr_agrg_yaw0 = E (p)->angles.y;
		// vr_agrg_keepw = p.weapon;
		G->vr_agrg_keepw = E (p)->weapon;
		// vr_agrg_keepw2 = p.weapon2;
		G->vr_agrg_keepw2 = E (p)->weapon2;
		// vr_agrg_keepgrip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_agrg_keepgrip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		rangeRun.geomod = qvr::vr_geomod.value;
		Cvar_SetValueQuick (&qvr::vr_geomod, 0.0f); // (its rockets' craters and rubble by you filled your start)
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// vr_agrg_w = (one >= 1 && one <= VR_AGRG_N) ? one - 1 : 0;
		if ((one >= 1.0f) && (one <= G->MOVETYPE_BOUNCE_))
		{
			ternary = one - 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_agrg_w = ternary;
		// vr_agrg_case = 0;
		G->vr_agrg_case = 0.0f;
		// VR_AGT_Print(sprintf("range: vr_agrunt_range %g, scale %g, walkfire %g, kind %g", cvar_hget(cvarh_vr_agrunt_range),
		// cvar_hget(cvarh_vr_agrunt_range_scale), cvar_hget(cvarh_vr_agrunt_range_walkfire), VR_AGT_Kind()));
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_range);
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_range_scale);
		t2 = qbi::cvar_hget (G->cvarh_vr_agrunt_range_walkfire);
		F (OFS_RETURN) = qc::VR_AGT_Kind ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::range_vr_agrunt_range_g_scale, t0, t1, t2, F (OFS_RETURN)).bits ())));
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		qc::VR_AGT_ClearShots (); // (a rocket of the case before still flying could strike this one's gun out of its hands)
		// setorigin(p, vr_agrg_start);
		bi::setorigin (Ent (p), G->vr_agrg_start);
		// (in something solid there, the engine puts you back where the case before left you: beside its ogre)
		bi::tracebox (G->vr_agrg_start, E (p)->mins, E (p)->maxs, G->vr_agrg_start, 0.0f, Ent (p));
		if (G->trace_startsolid != 0.0f)
		{
			static_cast<void> (snprintf (rangeRun.say,
			                             sizeof rangeRun.say,
			                             "range: your start is free (a %s is in it)",
			                             G->trace_ent->classname.c_str ()));
			qc::VR_AGT_Check (Str (PR_SetEngineString (rangeRun.say)), 0.0f);
		}
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// p.angles_y = vr_agrg_yaw0;
		QSETF (p, fld::angles_y, 742226, G->vr_agrg_yaw0);
		// p.v_angle_y = vr_agrg_yaw0;
		QSETF (p, fld::v_angle_y, 742228, G->vr_agrg_yaw0);
		// p.fixangle = TRUE;
		Ent (p).set (&qfields::fixangle, G->TRUE_);
		// vr_agt_grunt = VR_AGT_Spawn(VR_AGRG_Wid(vr_agrg_w), 260);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGRG_Wid (G->vr_agrg_w), 260.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agrg_t0 = time;
		G->vr_agrg_t0 = G->time;
		// vr_agrg_dmin = 99999;
		G->vr_agrg_dmin = 99999.0f;
		// vr_agrg_dsum = 0;
		G->vr_agrg_dsum = 0.0f;
		// vr_agrg_dn = 0;
		G->vr_agrg_dn = 0.0f;
		// vr_agrg_inside = 0;
		G->vr_agrg_inside = 0.0f;
		// vr_agrg_shots = 0;
		G->vr_agrg_shots = 0.0f;
		// vr_agrg_walkshots = 0;
		G->vr_agrg_walkshots = 0.0f;
		// vr_agrg_lastshots = g.vr_ag_total_shots;
		G->vr_agrg_lastshots = E (g_)->vr_ag_total_shots;
		// vr_agrg_lastpos = g.origin;
		G->vr_agrg_lastpos = E (g_)->origin;
		// vr_agrg_movedat = -1;
		G->vr_agrg_movedat = -1.0f;
		// vr_agrg_backs0 = vr_ag_range_backs;
		G->vr_agrg_backs0 = G->vr_ag_range_backs;
		// vr_agrg_shoves0 = vr_ag_close_shoves;
		G->vr_agrg_shoves0 = G->vr_ag_close_shoves;
		rangeRun.idle = 0.0f;
		// vr_agrg_saw_d = 0;
		G->vr_agrg_saw_d = 0.0f;
		// vr_agrg_saw_hit = 0;
		G->vr_agrg_saw_hit = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// p.weapon = vr_agrg_case >= 2 ? WID_AXE : WID_SHOTGUN;
	if (G->vr_agrg_case >= 2.0f)
	{
		ternary_77504 = 2.0f;
	}
	else
	{
		ternary_77504 = 4.0f;
	}
	t0 = QF (QCPP_ADDRESS (p, fld::weapon, 742262));
	QCPP_STOREP (QI (t0), QI (ternary_77504));
	// if(g && g.vr_ag_act == VR_AGP_SAW && !vr_agrg_saw_d)
	if (g_)
	{
		t0 = E (g_)->vr_ag_act == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if ((QF (g_) && t0) && (!G->vr_agrg_saw_d))
	{
		// vr_agrg_saw_d = vlen(g.origin - p.origin); // (its first thrust begins)
		G->vr_agrg_saw_d = qbi::vlen (E (g_)->origin - E (p)->origin);
		// vr_agrg_saw_dmg = vr_ag_player_dmg;
		G->vr_agrg_saw_dmg = G->vr_ag_player_dmg;
		// vr_agrg_saw_hit = -1;
		G->vr_agrg_saw_hit = -1.0f;
	}
	// if(vr_agrg_saw_hit < 0 && vr_ag_player_dmg > vr_agrg_saw_dmg)
	if ((G->vr_agrg_saw_hit < 0.0f) && (G->vr_ag_player_dmg > G->vr_agrg_saw_dmg))
	{
		// vr_agrg_saw_hit = 1; // (it reached you)
		G->vr_agrg_saw_hit = 1.0f;
	}
	// p.weapon2 = WID_FIST;
	t0 = QF (QCPP_ADDRESS (p, fld::weapon2, 742283));
	QCPP_STOREP (QI (t0), I (616));
	// float alive = g && g.health > 0;
	if (g_)
	{
		t0 = E (g_)->health > 0.0f;
	}
	alive = QF (g_) && t0;
	// if(alive)
	if (alive != 0.0f)
	{
		// vector to = g.origin - p.origin;
		to = E (g_)->origin - E (p)->origin;
		// to_z = 0;
		to.z = 0.0f;
		// float d = vlen(g.origin - p.origin);
		d = qbi::vlen (E (g_)->origin - E (p)->origin);
		// float sp = vr_agrg_case == 1 ? 80 : vr_agrg_case == 2 ? 280 : vr_agrg_case == 3 ? 120 : 0;
		if (G->vr_agrg_case == 1.0f)
		{
			ternary_77511 = 80.0f;
		}
		else
		{
			if (G->vr_agrg_case == 2.0f)
			{
				ternary_77512 = 280.0f;
			}
			else
			{
				if (G->vr_agrg_case == 3.0f)
				{
					ternary_77513 = 120.0f;
				}
				else
				{
					ternary_77513 = 0.0f;
				}
				ternary_77512 = ternary_77513;
			}
			ternary_77511 = ternary_77512;
		}
		sp = ternary_77511;
		// if((p.flags & FL_ONGROUND) && sp > 0)
		t0 = (float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
		t1 = sp > 0.0f;
		if (t0 && t1)
		{
			// vector v = (vlen(to) > 48 && vlen(p.origin + normalize(to) * 8 - vr_agrg_start) < 300) ? normalize(to) * sp : '0 0 0';
			t0 = qbi::vlen (to) > 48.0f;
			if (QI (t0))
			{
				v0 = E (p)->origin;
				v1 = qbi::normalize (to) * 8.0f;
				t1 = qbi::vlen ((v0 + v1) - G->vr_agrg_start) < 300.0f;
			}
			if (t0 && t1)
			{
				ternary_77517 = qbi::normalize (to) * sp;
			}
			else
			{
				ternary_77517 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			v = ternary_77517;
			// p.velocity_x = v_x;
			QSETF (p, fld::velocity, 742342, v.x);
			// p.velocity_y = v_y;
			QSETF (p, fld::velocity_y, 742344, v.y);
		}
		// if(sp > 0)
		if (sp > 0.0f)
		{
			// p.angles_y = vectoyaw(to);
			bi::vectoyaw (to);
			QSETF (p, fld::angles_y, 742350, F (OFS_RETURN));
			// p.v_angle_y = p.angles_y;
			QSETF (p, fld::v_angle_y, 742353, E (p)->angles.y);
			// p.fixangle = TRUE;
			Ent (p).set (&qfields::fixangle, G->TRUE_);
		}
		// vr_agrg_dmin = min(vr_agrg_dmin, d);
		G->vr_agrg_dmin = qbi::min_ (G->vr_agrg_dmin, d);
		// vr_agrg_dsum = vr_agrg_dsum + d;
		G->vr_agrg_dsum = G->vr_agrg_dsum + d;
		// vr_agrg_dn = vr_agrg_dn + 1;
		G->vr_agrg_dn = G->vr_agrg_dn + 1.0f;
		// if(d < 64)
		if (d < 64.0f)
		{
			// vr_agrg_inside = vr_agrg_inside + frametime;
			G->vr_agrg_inside = G->vr_agrg_inside + G->frametime;
			rangeRun.idle += G->time >= E (g_)->pain_finished ? G->frametime : 0.0f;
		}
		// if(vlen(g.origin - vr_agrg_lastpos) > 0.2)
		t0 = qbi::vlen (E (g_)->origin - G->vr_agrg_lastpos) > 0.200000003f;
		if (QI (t0))
		{
			// vr_agrg_movedat = time;
			G->vr_agrg_movedat = G->time;
		}
		// vr_agrg_lastpos = g.origin;
		G->vr_agrg_lastpos = E (g_)->origin;
		// float ds = g.vr_ag_total_shots - vr_agrg_lastshots;
		ds = E (g_)->vr_ag_total_shots - G->vr_agrg_lastshots;
		// if(ds > 0)
		if (ds > 0.0f)
		{
			// vr_agrg_shots = vr_agrg_shots + ds;
			G->vr_agrg_shots = G->vr_agrg_shots + ds;
			// if(time - vr_agrg_movedat < 0.01)
			if ((G->time - G->vr_agrg_movedat) < 0.00999999978f)
			{
				// vr_agrg_walkshots = vr_agrg_walkshots + ds; // (it moved in the frame it fired)
				G->vr_agrg_walkshots = G->vr_agrg_walkshots + ds;
			}
			// vr_agrg_lastshots = g.vr_ag_total_shots;
		}
		G->vr_agrg_lastshots = E (g_)->vr_ag_total_shots;
	}
	// if(alive && time - vr_agrg_t0 < VR_AGRG_SECS)
	t0 = alive != 0.0f;
	if (QI (t0))
	{
		t0 = (G->time - G->vr_agrg_t0) < G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (alive && t0)
	{
		// return;
		return;
	}
	// float wid = VR_AGRG_Wid(vr_agrg_w);
	wid = qc::VR_AGRG_Wid (G->vr_agrg_w);
	// float mean = vr_agrg_dsum / max(1, vr_agrg_dn);
	mean = G->vr_agrg_dsum / qbi::max_ (1.0f, G->vr_agrg_dn);
	// strcat(strcat(VR_AGT_Name(wid), " "), VR_AGRG_CaseName(vr_agrg_case)), vr_agrg_dmin, mean, vr_agrg_inside,
	t0 = bi::strcat (Str (QI (qc::VR_AGT_Name (wid).bits ())), qstr::space).bits ();
	I (OFS_RETURN) = qc::VR_AGRG_CaseName (G->vr_agrg_case).id ();
	bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN))));
	// vr_agrg_shots, vr_agrg_walkshots, vr_ag_range_backs - vr_agrg_backs0);
	s = bi::sprintf (qstr::range_s_dist_min_0f_mean,
	                 F (OFS_RETURN),
	                 G->vr_agrg_dmin,
	                 mean,
	                 G->vr_agrg_inside,
	                 G->vr_agrg_shots,
	                 G->vr_agrg_walkshots,
	                 G->vr_ag_range_backs - G->vr_agrg_backs0)
	        .id ();
	// s = strcat(strcat(s, alive ? ", alive, holding " : ", killed, holding "), strcat((g && g.vr_ag_prop) ? g.vr_ag_prop.netname : "nothing", ":"));
	if (alive != 0.0f)
	{
		ternary_77524 = qstr::alive_holding.id ();
	}
	else
	{
		ternary_77524 = qstr::killed_holding.id ();
	}
	t0 = bi::strcat (Str (s), Str (ternary_77524)).bits ();
	if (QF (g_) && E (g_)->vr_ag_prop.bits ())
	{
		ternary_77525 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77525 = qstr::nothing.id ();
	}
	bi::strcat (Str (ternary_77525), qstr::colon);
	s = bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).id ();
	// if(wid == WID_CHAINSAW && vr_agrg_case == 0)
	t1 = G->vr_agrg_case == 0.0f;
	if ((wid == 14.0f) && t1)
	{
		// s = strcat(s, sprintf(" first thrust at %.0f (reach %g), %s:", vr_agrg_saw_d, cvar_hget(cvarh_vr_agrunt_saw_start),
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_saw_start);
		// vr_agrg_saw_hit > 0 ? "it cut you" : "missed"));
		t1 = F (OFS_RETURN);
		if (G->vr_agrg_saw_hit > 0.0f)
		{
			ternary_77526 = qstr::it_cut_you.id ();
		}
		else
		{
			ternary_77526 = qstr::missed.id ();
		}
		bi::sprintf (qstr::first_thrust_at_0f_reach_g, G->vr_agrg_saw_d, t1, ternary_77526);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		// VR_AGT_Check(s, vr_agrg_saw_d > 0 && vr_agrg_saw_d <= cvar_hget(cvarh_vr_agrunt_saw_start) + 4 && vr_agrg_saw_hit > 0);
		t0 = G->vr_agrg_saw_d > 0.0f;
		if (QI (t0))
		{
			// (or from where the two boxes meet at a corner, no nearer to be had: VR_AG_BodiesMet)
			const float met = 1.4143f * (16.0f + (qc::VR_AGT_Kind () == 6.0f ? 20.0f : 16.0f)) + 1.0f;
			t1 = qbi::max_ (qbi::cvar_hget (G->cvarh_vr_agrunt_saw_start) + 4.0f, met);
			t1 = G->vr_agrg_saw_d <= t1;
		}
		t0 = t0 && t1;
		qc::VR_AGT_Check (Str (s), float (t0 && (G->vr_agrg_saw_hit > 0.0f)));
		// else if(!VR_AG_RangeOf(wid))
	}
	else
	{
		t0 = qc::VR_AG_RangeOf (wid);
		if (!QI (t0))
		{
			// if(vr_agrg_case == 0)
			if (G->vr_agrg_case == 0.0f)
			{
				// VR_AGT_Check(s, vr_agrg_dmin < 64); // (a melee weapon: it closes in, as before)
				qc::VR_AGT_Check (Str (s), float (G->vr_agrg_dmin < 64.0f));
				// else
				// VR_AGT_Print(s);
			}
			else
			{
				qc::VR_AGT_Print (Str (s));
				// else if(vr_agrg_case == 0)
			}
		}
		else if (G->vr_agrg_case == 0.0f)
		{
			// VR_AM_Row(VR_AGT_Kind());
			qc::VR_AM_Row (qc::VR_AGT_Kind ());
			// VR_AGT_Check(s, vr_agrg_inside == 0 && mean >= 0.8 * vr_ag_rmin * vr_am_range);
			t0 = G->vr_agrg_inside == 0.0f;
			if (QI (t0))
			{
				t1 = mean >= ((0.800000012f * G->vr_ag_rmin) * G->vr_am_range) / qc::VR_AM_Stand (qc::VR_AGT_Kind ());
			}
			qc::VR_AGT_Check (Str (s), float (t0 && t1));
			// else if(vr_agrg_case == 3)
		}
		else if (G->vr_agrg_case == 3.0f)
		{
			// float shoves = vr_ag_close_shoves - vr_agrg_shoves0;
			shoves = G->vr_ag_close_shoves - G->vr_agrg_shoves0;
			// s = strcat(s, sprintf(" %g shoves:", shoves));
			bi::sprintf (qstr::g_shoves, shoves);
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
			static_cast<void> (snprintf (rangeRun.say, sizeof rangeRun.say, " by you unstaggered %.2f s:", rangeRun.idle));
			s = bi::strcat (Str (s), Str (PR_SetEngineString (rangeRun.say))).id ();
			// VR_AGT_Check(s, (vr_agrg_inside == 0 || shoves > 0) &&
			// (you walk into one that stands its ground, an ogre, before it has backed off; your axe staggers it, and it
			// can't shove then: it must have shoved only when it was free to for that long)
			t1 = shoves > 0.0f || rangeRun.idle <= kIdleMost;
			t0 = (G->vr_agrg_inside == 0.0f) || t1;
			if (QI (t0))
			{
				// (vr_agrg_shots > 0 || VR_AG_Class(wid) == VR_AG_CLASS_EXPLOSIVE));
				t1 = G->vr_agrg_shots > 0.0f || qc::VR_AG_Class (wid) == 3.0f;
			}
			qc::VR_AGT_Check (Str (s), float (t0 && t1));
			// else
			// VR_AGT_Print(s);
		}
		else
		{
			qc::VR_AGT_Print (Str (s));
			// vr_agrg_case = vr_agrg_case + 1;
		}
	}
	G->vr_agrg_case = G->vr_agrg_case + 1.0f;
	// vr_agt_step = 1;
	G->vr_agt_step = 1.0f;
	// if(vr_agrg_case > 3)
	if (G->vr_agrg_case > 3.0f)
	{
		// vr_agrg_case = 0;
		G->vr_agrg_case = 0.0f;
		// vr_agrg_w = vr_agrg_w + 1;
		G->vr_agrg_w = G->vr_agrg_w + 1.0f;
		// if(vr_agrg_w >= last)
		if (G->vr_agrg_w >= last)
		{
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// setorigin(p, vr_agrg_start);
			bi::setorigin (Ent (p), G->vr_agrg_start);
			// p.weapon = vr_agrg_keepw;
			Ent (p).set (&qfields::weapon, G->vr_agrg_keepw);
			// p.weapon2 = vr_agrg_keepw2;
			Ent (p).set (&qfields::weapon2, G->vr_agrg_keepw2);
			Cvar_SetValueQuick (&qvr::vr_geomod, rangeRun.geomod);
			// cvar_set("vr_weapon_grip_mode", ftos(vr_agrg_keepgrip));
			bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_agrg_keepgrip).bits ())));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		}
		// };
	}
}

// vr_armedgrunt_range_test.qc:254
float VR_AGAIM_Wid (float i)
{
	const FnFrame frame (fnum::VR_AGAIM_Wid);
	// if(i == 0) { return WID_SHOTGUN; }
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) { return WID_NAILGUN; }
	if (i == 1.0f)
	{
		return 6.0f;
	}
	// if(i == 2) { return WID_SUPER_NAILGUN; }
	if (i == 2.0f)
	{
		return 7.0f;
	}
	// if(i == 3) { return WID_GRUNTGUN; }
	if (i == 3.0f)
	{
		return 15.0f;
	}
	// return WID_ENFRIFLE;
	return 16.0f;
}

// vr_armedgrunt_range_test.qc:263
void VR_AGAIM_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAIM_Frame);
	float i, b, d, ternary, ok, any, n, t0, t2, t3;
	int p, g_, s, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agrg_start = p.origin;
		G->vr_agrg_start = E (p)->origin;
		// vr_agrg_yaw0 = p.angles_y;
		G->vr_agrg_yaw0 = E (p)->angles.y;
		// vr_agaim_keep_err = cvar_hget(cvarh_vr_agrunt_aim_error);
		G->vr_agaim_keep_err = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_error);
		// vr_agaim_keep_range = cvar_hget(cvarh_vr_agrunt_range);
		G->vr_agaim_keep_range = qbi::cvar_hget (G->cvarh_vr_agrunt_range);
		// cvar_set("vr_agrunt_aim_error", "0");
		bi::cvar_set (qstr::vr_agrunt_aim_error, qstr::n0);
		// cvar_set("vr_agrunt_range", "0");
		bi::cvar_set (qstr::vr_agrunt_range, qstr::n0);
		// vr_agaim_w = 0;
		G->vr_agaim_w = 0.0f;
		// VR_AGT_Print(sprintf("aim: kind %g", VR_AGT_Kind()));
		F (OFS_RETURN) = qc::VR_AGT_Kind ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::aim_kind_g, F (OFS_RETURN)).bits ())));
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// setorigin(p, vr_agrg_start);
		bi::setorigin (Ent (p), G->vr_agrg_start);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = VR_AGT_Spawn(VR_AGAIM_Wid(vr_agaim_w), 620);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGAIM_Wid (G->vr_agaim_w), 620.0f);
		// VR_AGT_Hunt(vr_agt_grunt);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		// for(i = 0; i < 10; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 10.0f))
				break;
			// vr_agaim_raw[i] = 0;
			qc::ArraySet_vr_agaim_raw (i, 0.0f);
			// vr_agaim_lat[i] = 0;
			qc::ArraySet_vr_agaim_lat (i, 0.0f);
			// vr_agaim_cnt[i] = 0;
			qc::ArraySet_vr_agaim_cnt (i, 0.0f);
			// }
			i = i + 1.0f;
		}
		// vr_agaim_t0 = time;
		G->vr_agaim_t0 = G->time;
		// vr_agaim_n0 = vr_ag_miss_n;
		G->vr_agaim_n0 = G->vr_ag_miss_n;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// p.velocity_x = 0;
	QSETF (p, fld::velocity, 742632, 0.0f);
	// p.velocity_y = 0;
	QSETF (p, fld::velocity_y, 742634, 0.0f);
	// if(vr_ag_miss_n != vr_agaim_n0)
	t0 = G->vr_ag_miss_n != G->vr_agaim_n0;
	if (QI (t0))
	{
		// vr_agaim_n0 = vr_ag_miss_n; // (the last shot this frame: one a frame at most, a pellet volley one shot)
		G->vr_agaim_n0 = G->vr_ag_miss_n;
		// float b = min(9, floor(vr_ag_miss_d / 100));
		b = qbi::min_ (9.0f, qbi::floor (G->vr_ag_miss_d / 100.0f));
		// vr_agaim_raw[b] = vr_agaim_raw[b] + vr_ag_miss_raw;
		qc::ArrayGet_vr_agaim_raw (b);
		qc::ArraySet_vr_agaim_raw (b, F (OFS_RETURN) + G->vr_ag_miss_raw);
		// vr_agaim_lat[b] = vr_agaim_lat[b] + vr_ag_miss_lat;
		qc::ArrayGet_vr_agaim_lat (b);
		qc::ArraySet_vr_agaim_lat (b, F (OFS_RETURN) + G->vr_ag_miss_lat);
		// vr_agaim_cnt[b] = vr_agaim_cnt[b] + 1;
		t0 = (qc::ArrayGet_vr_agaim_cnt (b), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_vr_agaim_cnt (b, t0);
	}
	// float d = g ? vlen(g.origin - p.origin) : 0;
	if (g_)
	{
		t0 = qbi::vlen (E (g_)->origin - E (p)->origin);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	d = ternary;
	// if(g && g.health > 0 && g.vr_ag_prop && d > 90 && time - vr_agaim_t0 < 10)
	if (g_)
	{
		t0 = E (g_)->health > 0.0f;
	}
	t0 = (QF (g_) && t0) && E (g_)->vr_ag_prop.bits ();
	t1 = QI (d > 90.0f);
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI ((G->time - G->vr_agaim_t0) < 10.0f);
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// string s = strcat(strcat("aim: ", VR_AGT_Name(VR_AGAIM_Wid(vr_agaim_w))), " (bin: shots, right of you aimed from its grip / as fired):");
	I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGAIM_Wid (G->vr_agaim_w)).id ();
	s = bi::strcat (bi::strcat (qstr::aim, Str (QI (F (OFS_RETURN)))), qstr::bin_shots_right_of_you_aimed).id ();
	// float ok = TRUE;
	ok = G->TRUE_;
	// float any = 0;
	any = 0.0f;
	// for(i = 0; i < 10; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 10.0f))
			break;
		// if(vr_agaim_cnt[i] > 0)
		t0 = (qc::ArrayGet_vr_agaim_cnt (i), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			// float n = vr_agaim_cnt[i];
			n = (qc::ArrayGet_vr_agaim_cnt (i), F (OFS_RETURN));
			// s = strcat(s, sprintf(" %g-%g: %g, %+.1f / %+.1f;", i * 100, i * 100 + 100, n, vr_agaim_raw[i] / n,
			t0 = i * 100.0f;
			t1 = QI ((i * 100.0f) + 100.0f);
			t2 = (qc::ArrayGet_vr_agaim_raw (i), F (OFS_RETURN)) / n;
			// vr_agaim_lat[i] / n));
			t3 = (qc::ArrayGet_vr_agaim_lat (i), F (OFS_RETURN)) / n;
			bi::sprintf (qstr::g_g_g_1f_1f, t0, t1, n, t2, t3);
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
			// if(fabs(vr_agaim_lat[i] / n) > 1.5)
			t0 = qbi::fabs ((qc::ArrayGet_vr_agaim_lat (i), F (OFS_RETURN)) / n) > 1.5f;
			if (QI (t0))
			{
				// ok = FALSE;
				ok = G->cVR_OffHand;
			}
			// any = any + n;
			any = any + n;
		}
		// }
		i = i + 1.0f;
	}
	// VR_AGT_Check(s, ok && any > 0);
	qc::VR_AGT_Check (Str (s), float (ok && (any > 0.0f)));
	// vr_agaim_w = vr_agaim_w + 1;
	G->vr_agaim_w = G->vr_agaim_w + 1.0f;
	// vr_agt_step = 1;
	G->vr_agt_step = 1.0f;
	// if(vr_agaim_w >= VR_AGAIM_N)
	if (G->vr_agaim_w >= G->AID_LAVA_NAILS_)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// setorigin(p, vr_agrg_start);
		bi::setorigin (Ent (p), G->vr_agrg_start);
		// cvar_set("vr_agrunt_aim_error", ftos(vr_agaim_keep_err));
		bi::cvar_set (qstr::vr_agrunt_aim_error, Str (QI (bi::ftos (G->vr_agaim_keep_err).bits ())));
		// cvar_set("vr_agrunt_range", ftos(vr_agaim_keep_range));
		bi::cvar_set (qstr::vr_agrunt_range, Str (QI (bi::ftos (G->vr_agaim_keep_range).bits ())));
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_agaim_raw ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agaim_raw (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_agaim_lat ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agaim_lat (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_agaim_cnt ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agaim_cnt (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_agaim_raw ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agaim_raw (F (OFS_PARM0));
}
void ArrayGet_vr_agaim_lat ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agaim_lat (F (OFS_PARM0));
}
void ArrayGet_vr_agaim_cnt ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agaim_cnt (F (OFS_PARM0));
}
void VR_AGRG_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRG_Wid (F (OFS_PARM0));
}
void VR_AGRG_CaseName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRG_CaseName (F (OFS_PARM0)).id ();
}
void VR_AGRG_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRG_Frame ();
	QCPP_DONEG ();
}
void VR_AGAIM_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAIM_Wid (F (OFS_PARM0));
}
void VR_AGAIM_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGAIM_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
