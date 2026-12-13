// vr_armedgrunt_ragfire_test.cpp -- the game code of QuakeC's vr_armedgrunt_ragfire_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_ragfire_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "cvar.h"
#include "console.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/vr_tunables_api.hpp"

#ifdef QVR_TESTS

namespace
{
float buried, longest, handPeak, gunPeak;
namespace g
{
constexpr int vr_agrf_hist = 40933;
} // namespace g
namespace fld
{
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRF_Firing = 21204;
constexpr int VR_AGRF_Count = 21205;
constexpr int VR_AGRF_C = 21206;
constexpr int VR_AGRF_Gun = 21207;
constexpr int VR_AGRF_Pose = 21208;
constexpr int VR_AGRF_Round = 21209;
constexpr int VR_AGRF_Wid = 21210;
constexpr int VR_AGRF_Kind = 21211;
constexpr int VR_AGRF_Fires = 21212;
constexpr int VR_AGRF_PoseName = 21213;
constexpr int VR_AGRF_Name = 21214;
constexpr int VR_AGRF_Clear = 21215;
constexpr int VR_AGRF_Add = 21216;
constexpr int VR_AGRF_Total = 21217;
constexpr int VR_AGRF_Quantile = 21218;
constexpr int VR_AGRF_FaceAngle = 21219;
constexpr int VR_AGRF_Summary = 21220;
constexpr int VR_AGRF_Frame = 21221;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm back {58910}; // "back"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm colon_space {73796}; // ": "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_nail_pistol {73776}; // "enforcer nail pistol"
constexpr game::StrImm front {72483}; // "front"
constexpr game::StrImm grunt_nail_pistol {73777}; // "grunt nail pistol"
constexpr game::StrImm grunt_revolver {73775}; // "grunt revolver"
constexpr game::StrImm grunt_revolver_setting_off_never {73774}; // "grunt revolver, setting off (never)"
constexpr game::StrImm grunt_rocket_launcher_never {73773}; // "grunt rocket launcher (never)"
constexpr game::StrImm gun_angle_median_0f_p90_0f {73794}; // "gun angle median %.0f, p90 %.0f deg, face %.0f / %.0f"
constexpr game::StrImm it_dropped_its_weapon {72998}; // "it dropped its weapon"
constexpr game::StrImm left_side {73771}; // "left side"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n6 {56385}; // "6"
constexpr game::StrImm never_became_a_ragdoll {73765}; // "never became a ragdoll"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm ok {61735}; // "ok"
constexpr game::StrImm ragfire_s_g_shots_as_a {73795}; // "ragfire %s: %g shots as a ragdoll in %.2f s (%g due withi..."
constexpr game::StrImm ragfire_summary_all_gun_angle_off {73786}; // "ragfire summary: all: gun angle off its target median %.0..."
constexpr game::StrImm ragfire_summary_s_face_angle_off {73784}; // "ragfire summary: %s: face angle off its target median %.0..."
constexpr game::StrImm ragfire_summary_s_gun_angle_off {73783}; // "ragfire summary: %s: gun angle off its target median %.0f..."
constexpr game::StrImm ragfire_summary_shots_drawn_gun_angle {73787}; // "ragfire summary: shots: drawn gun angle off its target me..."
constexpr game::StrImm right_side {73772}; // "right side"
constexpr game::StrImm round_2 {73779}; // ", round 2"
constexpr game::StrImm s_median_within_g {73785}; // "%s; median within %g"
constexpr game::StrImm s_s_s {73778}; // "%s, %s%s"
constexpr game::StrImm staggering {59348}; // "staggering"
constexpr game::StrImm timed_out_still_down_9_s {73793}; // "timed out (still down 9 s on)"
constexpr game::StrImm tune_vr_raggoals_overlap_0_nl {73791}; // "tune vr_raggoals_overlap 0\n"
constexpr game::StrImm tune_vr_raggoals_overlap_1_nl {73792}; // "tune vr_raggoals_overlap 1\n"
constexpr game::StrImm vr_agrunt_fall_keep_impact {51279}; // "vr_agrunt_fall_keep_impact"
constexpr game::StrImm vr_agrunt_ragfire {51351}; // "vr_agrunt_ragfire"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm vr_knockdown_time_max {52599}; // "vr_knockdown_time_max"
constexpr game::StrImm vr_knockdown_time_min {52600}; // "vr_knockdown_time_min"
constexpr game::StrImm vr_raggoals_stats_nl {73790}; // "vr_raggoals_stats\n"
constexpr game::StrImm vr_raggoals_stats_nl_vr_raggoals {73789}; // "vr_raggoals_stats\nvr_raggoals_check\n"
constexpr game::StrImm vr_raggoals_stats_reset_nl {73788}; // "vr_raggoals_stats reset\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
float ragfireGuns0 = 2.0f; // (vr_agrunt_ragfire_guns as it was: this test runs the light guns' rule, 0)

// vr_agrunt_ragfire_guns is a tuning constant: cvar_set never reached it ("Cvar_Set: variable ... not found", so this
// test ran every gun's rule and its rocket launcher fired once Shot Turn came down to 12, ragfire4); its stand-in
// (qvr::settingByName, a development build) sets it live. Returns the value it had.
float ragfireSetGuns (const float v)
{
	cvar_t* const var = qvr::settingByName ("vr_agrunt_ragfire_guns");
	if (!var)
	{
		return v;
	}
	const float was = var->value;
	Cvar_SetValueQuick (var, v);
	return was;
}
} // namespace

namespace qc
{

// vr_armedgrunt_ragfire_test.qc:54
void ArraySet_vr_agrf_hist (float indexs___, float value___)
{
	QCPP_ENTERF (25136);
	// float vr_agrf_hist[780];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 780.0f))
		{
			if (indexs___ < 391.0f)
			{
				if (indexs___ < 196.0f)
				{
					if (indexs___ < 98.0f)
					{
						if (indexs___ < 49.0f)
						{
							if (indexs___ < 25.0f)
							{
								if (indexs___ < 13.0f)
								{
									if (indexs___ < 7.0f)
									{
										if (indexs___ < 4.0f)
										{
											if (indexs___ < 1.0f)
											{
												G->vr_agrf_hist[0] = value___;
												QCPP_LEAVE ();
												return;
											}
											if (indexs___ < 2.0f)
											{
												G->vr_agrf_hist[1] = value___;
												QCPP_LEAVE ();
												return;
											}
											if (indexs___ < 3.0f)
											{
												G->vr_agrf_hist[2] = value___;
												QCPP_LEAVE ();
												return;
											}
										}
										if (indexs___ < 4.0f)
										{
											G->vr_agrf_hist[3] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 5.0f)
										{
											G->vr_agrf_hist[4] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 6.0f)
										{
											G->vr_agrf_hist[5] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 10.0f)
									{
										if (indexs___ < 7.0f)
										{
											G->vr_agrf_hist[6] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 8.0f)
										{
											G->vr_agrf_hist[7] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 9.0f)
										{
											G->vr_agrf_hist[8] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 10.0f)
									{
										G->vr_agrf_hist[9] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 11.0f)
									{
										G->vr_agrf_hist[10] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 12.0f)
									{
										G->vr_agrf_hist[11] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 19.0f)
								{
									if (indexs___ < 16.0f)
									{
										if (indexs___ < 13.0f)
										{
											G->vr_agrf_hist[12] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 14.0f)
										{
											G->vr_agrf_hist[13] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 15.0f)
										{
											G->vr_agrf_hist[14] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 16.0f)
									{
										G->vr_agrf_hist[15] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 17.0f)
									{
										G->vr_agrf_hist[16] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 18.0f)
									{
										G->vr_agrf_hist[17] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 22.0f)
								{
									if (indexs___ < 19.0f)
									{
										G->vr_agrf_hist[18] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 20.0f)
									{
										G->vr_agrf_hist[19] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 21.0f)
									{
										G->vr_agrf_hist[20] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 22.0f)
								{
									G->vr_agrf_hist[21] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 23.0f)
								{
									G->vr_agrf_hist[22] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 24.0f)
								{
									G->vr_agrf_hist[23] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 37.0f)
							{
								if (indexs___ < 31.0f)
								{
									if (indexs___ < 28.0f)
									{
										if (indexs___ < 25.0f)
										{
											G->vr_agrf_hist[24] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 26.0f)
										{
											G->vr_agrf_hist[25] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 27.0f)
										{
											G->vr_agrf_hist[26] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 28.0f)
									{
										G->vr_agrf_hist[27] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 29.0f)
									{
										G->vr_agrf_hist[28] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 30.0f)
									{
										G->vr_agrf_hist[29] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 34.0f)
								{
									if (indexs___ < 31.0f)
									{
										G->vr_agrf_hist[30] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 32.0f)
									{
										G->vr_agrf_hist[31] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 33.0f)
									{
										G->vr_agrf_hist[32] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 34.0f)
								{
									G->vr_agrf_hist[33] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 35.0f)
								{
									G->vr_agrf_hist[34] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 36.0f)
								{
									G->vr_agrf_hist[35] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 43.0f)
							{
								if (indexs___ < 40.0f)
								{
									if (indexs___ < 37.0f)
									{
										G->vr_agrf_hist[36] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 38.0f)
									{
										G->vr_agrf_hist[37] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 39.0f)
									{
										G->vr_agrf_hist[38] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 40.0f)
								{
									G->vr_agrf_hist[39] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 41.0f)
								{
									G->vr_agrf_hist[40] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 42.0f)
								{
									G->vr_agrf_hist[41] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 46.0f)
							{
								if (indexs___ < 43.0f)
								{
									G->vr_agrf_hist[42] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 44.0f)
								{
									G->vr_agrf_hist[43] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 45.0f)
								{
									G->vr_agrf_hist[44] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 46.0f)
							{
								G->vr_agrf_hist[45] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 47.0f)
							{
								G->vr_agrf_hist[46] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 48.0f)
							{
								G->vr_agrf_hist[47] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 73.0f)
						{
							if (indexs___ < 61.0f)
							{
								if (indexs___ < 55.0f)
								{
									if (indexs___ < 52.0f)
									{
										if (indexs___ < 49.0f)
										{
											G->vr_agrf_hist[48] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 50.0f)
										{
											G->vr_agrf_hist[49] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 51.0f)
										{
											G->vr_agrf_hist[50] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 52.0f)
									{
										G->vr_agrf_hist[51] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 53.0f)
									{
										G->vr_agrf_hist[52] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 54.0f)
									{
										G->vr_agrf_hist[53] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 58.0f)
								{
									if (indexs___ < 55.0f)
									{
										G->vr_agrf_hist[54] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 56.0f)
									{
										G->vr_agrf_hist[55] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 57.0f)
									{
										G->vr_agrf_hist[56] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 58.0f)
								{
									G->vr_agrf_hist[57] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 59.0f)
								{
									G->vr_agrf_hist[58] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 60.0f)
								{
									G->vr_agrf_hist[59] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 67.0f)
							{
								if (indexs___ < 64.0f)
								{
									if (indexs___ < 61.0f)
									{
										G->vr_agrf_hist[60] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 62.0f)
									{
										G->vr_agrf_hist[61] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 63.0f)
									{
										G->vr_agrf_hist[62] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 64.0f)
								{
									G->vr_agrf_hist[63] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 65.0f)
								{
									G->vr_agrf_hist[64] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 66.0f)
								{
									G->vr_agrf_hist[65] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 70.0f)
							{
								if (indexs___ < 67.0f)
								{
									G->vr_agrf_hist[66] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 68.0f)
								{
									G->vr_agrf_hist[67] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 69.0f)
								{
									G->vr_agrf_hist[68] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 70.0f)
							{
								G->vr_agrf_hist[69] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 71.0f)
							{
								G->vr_agrf_hist[70] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 72.0f)
							{
								G->vr_agrf_hist[71] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 85.0f)
						{
							if (indexs___ < 79.0f)
							{
								if (indexs___ < 76.0f)
								{
									if (indexs___ < 73.0f)
									{
										G->vr_agrf_hist[72] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 74.0f)
									{
										G->vr_agrf_hist[73] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 75.0f)
									{
										G->vr_agrf_hist[74] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 76.0f)
								{
									G->vr_agrf_hist[75] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 77.0f)
								{
									G->vr_agrf_hist[76] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 78.0f)
								{
									G->vr_agrf_hist[77] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 82.0f)
							{
								if (indexs___ < 79.0f)
								{
									G->vr_agrf_hist[78] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 80.0f)
								{
									G->vr_agrf_hist[79] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 81.0f)
								{
									G->vr_agrf_hist[80] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 82.0f)
							{
								G->vr_agrf_hist[81] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 83.0f)
							{
								G->vr_agrf_hist[82] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 84.0f)
							{
								G->vr_agrf_hist[83] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 91.0f)
						{
							if (indexs___ < 88.0f)
							{
								if (indexs___ < 85.0f)
								{
									G->vr_agrf_hist[84] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 86.0f)
								{
									G->vr_agrf_hist[85] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 87.0f)
								{
									G->vr_agrf_hist[86] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 88.0f)
							{
								G->vr_agrf_hist[87] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 89.0f)
							{
								G->vr_agrf_hist[88] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 90.0f)
							{
								G->vr_agrf_hist[89] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 94.0f)
						{
							if (indexs___ < 91.0f)
							{
								G->vr_agrf_hist[90] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 92.0f)
							{
								G->vr_agrf_hist[91] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 93.0f)
							{
								G->vr_agrf_hist[92] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 94.0f)
						{
							G->vr_agrf_hist[93] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 95.0f)
						{
							G->vr_agrf_hist[94] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 96.0f)
						{
							G->vr_agrf_hist[95] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 97.0f)
						{
							G->vr_agrf_hist[96] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 147.0f)
					{
						if (indexs___ < 122.0f)
						{
							if (indexs___ < 110.0f)
							{
								if (indexs___ < 104.0f)
								{
									if (indexs___ < 101.0f)
									{
										if (indexs___ < 98.0f)
										{
											G->vr_agrf_hist[97] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 99.0f)
										{
											G->vr_agrf_hist[98] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 100.0f)
										{
											G->vr_agrf_hist[99] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 101.0f)
									{
										G->vr_agrf_hist[100] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 102.0f)
									{
										G->vr_agrf_hist[101] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 103.0f)
									{
										G->vr_agrf_hist[102] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 107.0f)
								{
									if (indexs___ < 104.0f)
									{
										G->vr_agrf_hist[103] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 105.0f)
									{
										G->vr_agrf_hist[104] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 106.0f)
									{
										G->vr_agrf_hist[105] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 107.0f)
								{
									G->vr_agrf_hist[106] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 108.0f)
								{
									G->vr_agrf_hist[107] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 109.0f)
								{
									G->vr_agrf_hist[108] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 116.0f)
							{
								if (indexs___ < 113.0f)
								{
									if (indexs___ < 110.0f)
									{
										G->vr_agrf_hist[109] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 111.0f)
									{
										G->vr_agrf_hist[110] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 112.0f)
									{
										G->vr_agrf_hist[111] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 113.0f)
								{
									G->vr_agrf_hist[112] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 114.0f)
								{
									G->vr_agrf_hist[113] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 115.0f)
								{
									G->vr_agrf_hist[114] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 119.0f)
							{
								if (indexs___ < 116.0f)
								{
									G->vr_agrf_hist[115] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 117.0f)
								{
									G->vr_agrf_hist[116] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 118.0f)
								{
									G->vr_agrf_hist[117] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 119.0f)
							{
								G->vr_agrf_hist[118] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 120.0f)
							{
								G->vr_agrf_hist[119] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 121.0f)
							{
								G->vr_agrf_hist[120] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 134.0f)
						{
							if (indexs___ < 128.0f)
							{
								if (indexs___ < 125.0f)
								{
									if (indexs___ < 122.0f)
									{
										G->vr_agrf_hist[121] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 123.0f)
									{
										G->vr_agrf_hist[122] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 124.0f)
									{
										G->vr_agrf_hist[123] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 125.0f)
								{
									G->vr_agrf_hist[124] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 126.0f)
								{
									G->vr_agrf_hist[125] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 127.0f)
								{
									G->vr_agrf_hist[126] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 131.0f)
							{
								if (indexs___ < 128.0f)
								{
									G->vr_agrf_hist[127] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 129.0f)
								{
									G->vr_agrf_hist[128] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 130.0f)
								{
									G->vr_agrf_hist[129] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 131.0f)
							{
								G->vr_agrf_hist[130] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 132.0f)
							{
								G->vr_agrf_hist[131] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 133.0f)
							{
								G->vr_agrf_hist[132] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 140.0f)
						{
							if (indexs___ < 137.0f)
							{
								if (indexs___ < 134.0f)
								{
									G->vr_agrf_hist[133] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 135.0f)
								{
									G->vr_agrf_hist[134] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 136.0f)
								{
									G->vr_agrf_hist[135] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 137.0f)
							{
								G->vr_agrf_hist[136] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 138.0f)
							{
								G->vr_agrf_hist[137] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 139.0f)
							{
								G->vr_agrf_hist[138] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 143.0f)
						{
							if (indexs___ < 140.0f)
							{
								G->vr_agrf_hist[139] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 141.0f)
							{
								G->vr_agrf_hist[140] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 142.0f)
							{
								G->vr_agrf_hist[141] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 143.0f)
						{
							G->vr_agrf_hist[142] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 144.0f)
						{
							G->vr_agrf_hist[143] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 145.0f)
						{
							G->vr_agrf_hist[144] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 146.0f)
						{
							G->vr_agrf_hist[145] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 171.0f)
					{
						if (indexs___ < 159.0f)
						{
							if (indexs___ < 153.0f)
							{
								if (indexs___ < 150.0f)
								{
									if (indexs___ < 147.0f)
									{
										G->vr_agrf_hist[146] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 148.0f)
									{
										G->vr_agrf_hist[147] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 149.0f)
									{
										G->vr_agrf_hist[148] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 150.0f)
								{
									G->vr_agrf_hist[149] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 151.0f)
								{
									G->vr_agrf_hist[150] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 152.0f)
								{
									G->vr_agrf_hist[151] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 156.0f)
							{
								if (indexs___ < 153.0f)
								{
									G->vr_agrf_hist[152] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 154.0f)
								{
									G->vr_agrf_hist[153] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 155.0f)
								{
									G->vr_agrf_hist[154] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 156.0f)
							{
								G->vr_agrf_hist[155] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 157.0f)
							{
								G->vr_agrf_hist[156] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 158.0f)
							{
								G->vr_agrf_hist[157] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 165.0f)
						{
							if (indexs___ < 162.0f)
							{
								if (indexs___ < 159.0f)
								{
									G->vr_agrf_hist[158] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 160.0f)
								{
									G->vr_agrf_hist[159] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 161.0f)
								{
									G->vr_agrf_hist[160] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 162.0f)
							{
								G->vr_agrf_hist[161] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 163.0f)
							{
								G->vr_agrf_hist[162] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 164.0f)
							{
								G->vr_agrf_hist[163] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 168.0f)
						{
							if (indexs___ < 165.0f)
							{
								G->vr_agrf_hist[164] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 166.0f)
							{
								G->vr_agrf_hist[165] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 167.0f)
							{
								G->vr_agrf_hist[166] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 168.0f)
						{
							G->vr_agrf_hist[167] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 169.0f)
						{
							G->vr_agrf_hist[168] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 170.0f)
						{
							G->vr_agrf_hist[169] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 183.0f)
					{
						if (indexs___ < 177.0f)
						{
							if (indexs___ < 174.0f)
							{
								if (indexs___ < 171.0f)
								{
									G->vr_agrf_hist[170] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 172.0f)
								{
									G->vr_agrf_hist[171] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 173.0f)
								{
									G->vr_agrf_hist[172] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 174.0f)
							{
								G->vr_agrf_hist[173] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 175.0f)
							{
								G->vr_agrf_hist[174] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 176.0f)
							{
								G->vr_agrf_hist[175] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 180.0f)
						{
							if (indexs___ < 177.0f)
							{
								G->vr_agrf_hist[176] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 178.0f)
							{
								G->vr_agrf_hist[177] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 179.0f)
							{
								G->vr_agrf_hist[178] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 180.0f)
						{
							G->vr_agrf_hist[179] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 181.0f)
						{
							G->vr_agrf_hist[180] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 182.0f)
						{
							G->vr_agrf_hist[181] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 189.0f)
					{
						if (indexs___ < 186.0f)
						{
							if (indexs___ < 183.0f)
							{
								G->vr_agrf_hist[182] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 184.0f)
							{
								G->vr_agrf_hist[183] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 185.0f)
							{
								G->vr_agrf_hist[184] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 186.0f)
						{
							G->vr_agrf_hist[185] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 187.0f)
						{
							G->vr_agrf_hist[186] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 188.0f)
						{
							G->vr_agrf_hist[187] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 192.0f)
					{
						if (indexs___ < 189.0f)
						{
							G->vr_agrf_hist[188] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 190.0f)
						{
							G->vr_agrf_hist[189] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 191.0f)
						{
							G->vr_agrf_hist[190] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 192.0f)
					{
						G->vr_agrf_hist[191] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 193.0f)
					{
						G->vr_agrf_hist[192] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 194.0f)
					{
						G->vr_agrf_hist[193] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 195.0f)
					{
						G->vr_agrf_hist[194] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 293.0f)
				{
					if (indexs___ < 244.0f)
					{
						if (indexs___ < 220.0f)
						{
							if (indexs___ < 208.0f)
							{
								if (indexs___ < 202.0f)
								{
									if (indexs___ < 199.0f)
									{
										if (indexs___ < 196.0f)
										{
											G->vr_agrf_hist[195] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 197.0f)
										{
											G->vr_agrf_hist[196] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 198.0f)
										{
											G->vr_agrf_hist[197] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 199.0f)
									{
										G->vr_agrf_hist[198] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 200.0f)
									{
										G->vr_agrf_hist[199] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 201.0f)
									{
										G->vr_agrf_hist[200] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 205.0f)
								{
									if (indexs___ < 202.0f)
									{
										G->vr_agrf_hist[201] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 203.0f)
									{
										G->vr_agrf_hist[202] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 204.0f)
									{
										G->vr_agrf_hist[203] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 205.0f)
								{
									G->vr_agrf_hist[204] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 206.0f)
								{
									G->vr_agrf_hist[205] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 207.0f)
								{
									G->vr_agrf_hist[206] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 214.0f)
							{
								if (indexs___ < 211.0f)
								{
									if (indexs___ < 208.0f)
									{
										G->vr_agrf_hist[207] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 209.0f)
									{
										G->vr_agrf_hist[208] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 210.0f)
									{
										G->vr_agrf_hist[209] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 211.0f)
								{
									G->vr_agrf_hist[210] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 212.0f)
								{
									G->vr_agrf_hist[211] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 213.0f)
								{
									G->vr_agrf_hist[212] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 217.0f)
							{
								if (indexs___ < 214.0f)
								{
									G->vr_agrf_hist[213] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 215.0f)
								{
									G->vr_agrf_hist[214] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 216.0f)
								{
									G->vr_agrf_hist[215] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 217.0f)
							{
								G->vr_agrf_hist[216] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 218.0f)
							{
								G->vr_agrf_hist[217] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 219.0f)
							{
								G->vr_agrf_hist[218] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 232.0f)
						{
							if (indexs___ < 226.0f)
							{
								if (indexs___ < 223.0f)
								{
									if (indexs___ < 220.0f)
									{
										G->vr_agrf_hist[219] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 221.0f)
									{
										G->vr_agrf_hist[220] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 222.0f)
									{
										G->vr_agrf_hist[221] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 223.0f)
								{
									G->vr_agrf_hist[222] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 224.0f)
								{
									G->vr_agrf_hist[223] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 225.0f)
								{
									G->vr_agrf_hist[224] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 229.0f)
							{
								if (indexs___ < 226.0f)
								{
									G->vr_agrf_hist[225] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 227.0f)
								{
									G->vr_agrf_hist[226] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 228.0f)
								{
									G->vr_agrf_hist[227] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 229.0f)
							{
								G->vr_agrf_hist[228] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 230.0f)
							{
								G->vr_agrf_hist[229] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 231.0f)
							{
								G->vr_agrf_hist[230] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 238.0f)
						{
							if (indexs___ < 235.0f)
							{
								if (indexs___ < 232.0f)
								{
									G->vr_agrf_hist[231] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 233.0f)
								{
									G->vr_agrf_hist[232] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 234.0f)
								{
									G->vr_agrf_hist[233] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 235.0f)
							{
								G->vr_agrf_hist[234] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 236.0f)
							{
								G->vr_agrf_hist[235] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 237.0f)
							{
								G->vr_agrf_hist[236] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 241.0f)
						{
							if (indexs___ < 238.0f)
							{
								G->vr_agrf_hist[237] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 239.0f)
							{
								G->vr_agrf_hist[238] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 240.0f)
							{
								G->vr_agrf_hist[239] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 241.0f)
						{
							G->vr_agrf_hist[240] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 242.0f)
						{
							G->vr_agrf_hist[241] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 243.0f)
						{
							G->vr_agrf_hist[242] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 268.0f)
					{
						if (indexs___ < 256.0f)
						{
							if (indexs___ < 250.0f)
							{
								if (indexs___ < 247.0f)
								{
									if (indexs___ < 244.0f)
									{
										G->vr_agrf_hist[243] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 245.0f)
									{
										G->vr_agrf_hist[244] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 246.0f)
									{
										G->vr_agrf_hist[245] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 247.0f)
								{
									G->vr_agrf_hist[246] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 248.0f)
								{
									G->vr_agrf_hist[247] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 249.0f)
								{
									G->vr_agrf_hist[248] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 253.0f)
							{
								if (indexs___ < 250.0f)
								{
									G->vr_agrf_hist[249] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 251.0f)
								{
									G->vr_agrf_hist[250] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 252.0f)
								{
									G->vr_agrf_hist[251] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 253.0f)
							{
								G->vr_agrf_hist[252] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 254.0f)
							{
								G->vr_agrf_hist[253] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 255.0f)
							{
								G->vr_agrf_hist[254] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 262.0f)
						{
							if (indexs___ < 259.0f)
							{
								if (indexs___ < 256.0f)
								{
									G->vr_agrf_hist[255] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 257.0f)
								{
									G->vr_agrf_hist[256] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 258.0f)
								{
									G->vr_agrf_hist[257] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 259.0f)
							{
								G->vr_agrf_hist[258] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 260.0f)
							{
								G->vr_agrf_hist[259] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 261.0f)
							{
								G->vr_agrf_hist[260] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 265.0f)
						{
							if (indexs___ < 262.0f)
							{
								G->vr_agrf_hist[261] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 263.0f)
							{
								G->vr_agrf_hist[262] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 264.0f)
							{
								G->vr_agrf_hist[263] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 265.0f)
						{
							G->vr_agrf_hist[264] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 266.0f)
						{
							G->vr_agrf_hist[265] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 267.0f)
						{
							G->vr_agrf_hist[266] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 280.0f)
					{
						if (indexs___ < 274.0f)
						{
							if (indexs___ < 271.0f)
							{
								if (indexs___ < 268.0f)
								{
									G->vr_agrf_hist[267] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 269.0f)
								{
									G->vr_agrf_hist[268] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 270.0f)
								{
									G->vr_agrf_hist[269] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 271.0f)
							{
								G->vr_agrf_hist[270] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 272.0f)
							{
								G->vr_agrf_hist[271] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 273.0f)
							{
								G->vr_agrf_hist[272] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 277.0f)
						{
							if (indexs___ < 274.0f)
							{
								G->vr_agrf_hist[273] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 275.0f)
							{
								G->vr_agrf_hist[274] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 276.0f)
							{
								G->vr_agrf_hist[275] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 277.0f)
						{
							G->vr_agrf_hist[276] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 278.0f)
						{
							G->vr_agrf_hist[277] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 279.0f)
						{
							G->vr_agrf_hist[278] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 286.0f)
					{
						if (indexs___ < 283.0f)
						{
							if (indexs___ < 280.0f)
							{
								G->vr_agrf_hist[279] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 281.0f)
							{
								G->vr_agrf_hist[280] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 282.0f)
							{
								G->vr_agrf_hist[281] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 283.0f)
						{
							G->vr_agrf_hist[282] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 284.0f)
						{
							G->vr_agrf_hist[283] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 285.0f)
						{
							G->vr_agrf_hist[284] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 289.0f)
					{
						if (indexs___ < 286.0f)
						{
							G->vr_agrf_hist[285] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 287.0f)
						{
							G->vr_agrf_hist[286] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 288.0f)
						{
							G->vr_agrf_hist[287] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 289.0f)
					{
						G->vr_agrf_hist[288] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 290.0f)
					{
						G->vr_agrf_hist[289] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 291.0f)
					{
						G->vr_agrf_hist[290] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 292.0f)
					{
						G->vr_agrf_hist[291] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 342.0f)
				{
					if (indexs___ < 317.0f)
					{
						if (indexs___ < 305.0f)
						{
							if (indexs___ < 299.0f)
							{
								if (indexs___ < 296.0f)
								{
									if (indexs___ < 293.0f)
									{
										G->vr_agrf_hist[292] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 294.0f)
									{
										G->vr_agrf_hist[293] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 295.0f)
									{
										G->vr_agrf_hist[294] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 296.0f)
								{
									G->vr_agrf_hist[295] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 297.0f)
								{
									G->vr_agrf_hist[296] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 298.0f)
								{
									G->vr_agrf_hist[297] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 302.0f)
							{
								if (indexs___ < 299.0f)
								{
									G->vr_agrf_hist[298] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 300.0f)
								{
									G->vr_agrf_hist[299] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 301.0f)
								{
									G->vr_agrf_hist[300] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 302.0f)
							{
								G->vr_agrf_hist[301] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 303.0f)
							{
								G->vr_agrf_hist[302] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 304.0f)
							{
								G->vr_agrf_hist[303] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 311.0f)
						{
							if (indexs___ < 308.0f)
							{
								if (indexs___ < 305.0f)
								{
									G->vr_agrf_hist[304] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 306.0f)
								{
									G->vr_agrf_hist[305] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 307.0f)
								{
									G->vr_agrf_hist[306] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 308.0f)
							{
								G->vr_agrf_hist[307] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 309.0f)
							{
								G->vr_agrf_hist[308] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 310.0f)
							{
								G->vr_agrf_hist[309] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 314.0f)
						{
							if (indexs___ < 311.0f)
							{
								G->vr_agrf_hist[310] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 312.0f)
							{
								G->vr_agrf_hist[311] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 313.0f)
							{
								G->vr_agrf_hist[312] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 314.0f)
						{
							G->vr_agrf_hist[313] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 315.0f)
						{
							G->vr_agrf_hist[314] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 316.0f)
						{
							G->vr_agrf_hist[315] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 329.0f)
					{
						if (indexs___ < 323.0f)
						{
							if (indexs___ < 320.0f)
							{
								if (indexs___ < 317.0f)
								{
									G->vr_agrf_hist[316] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 318.0f)
								{
									G->vr_agrf_hist[317] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 319.0f)
								{
									G->vr_agrf_hist[318] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 320.0f)
							{
								G->vr_agrf_hist[319] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 321.0f)
							{
								G->vr_agrf_hist[320] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 322.0f)
							{
								G->vr_agrf_hist[321] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 326.0f)
						{
							if (indexs___ < 323.0f)
							{
								G->vr_agrf_hist[322] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 324.0f)
							{
								G->vr_agrf_hist[323] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 325.0f)
							{
								G->vr_agrf_hist[324] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 326.0f)
						{
							G->vr_agrf_hist[325] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 327.0f)
						{
							G->vr_agrf_hist[326] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 328.0f)
						{
							G->vr_agrf_hist[327] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 335.0f)
					{
						if (indexs___ < 332.0f)
						{
							if (indexs___ < 329.0f)
							{
								G->vr_agrf_hist[328] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 330.0f)
							{
								G->vr_agrf_hist[329] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 331.0f)
							{
								G->vr_agrf_hist[330] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 332.0f)
						{
							G->vr_agrf_hist[331] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 333.0f)
						{
							G->vr_agrf_hist[332] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 334.0f)
						{
							G->vr_agrf_hist[333] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 338.0f)
					{
						if (indexs___ < 335.0f)
						{
							G->vr_agrf_hist[334] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 336.0f)
						{
							G->vr_agrf_hist[335] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 337.0f)
						{
							G->vr_agrf_hist[336] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 338.0f)
					{
						G->vr_agrf_hist[337] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 339.0f)
					{
						G->vr_agrf_hist[338] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 340.0f)
					{
						G->vr_agrf_hist[339] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 341.0f)
					{
						G->vr_agrf_hist[340] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 366.0f)
				{
					if (indexs___ < 354.0f)
					{
						if (indexs___ < 348.0f)
						{
							if (indexs___ < 345.0f)
							{
								if (indexs___ < 342.0f)
								{
									G->vr_agrf_hist[341] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 343.0f)
								{
									G->vr_agrf_hist[342] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 344.0f)
								{
									G->vr_agrf_hist[343] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 345.0f)
							{
								G->vr_agrf_hist[344] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 346.0f)
							{
								G->vr_agrf_hist[345] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 347.0f)
							{
								G->vr_agrf_hist[346] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 351.0f)
						{
							if (indexs___ < 348.0f)
							{
								G->vr_agrf_hist[347] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 349.0f)
							{
								G->vr_agrf_hist[348] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 350.0f)
							{
								G->vr_agrf_hist[349] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 351.0f)
						{
							G->vr_agrf_hist[350] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 352.0f)
						{
							G->vr_agrf_hist[351] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 353.0f)
						{
							G->vr_agrf_hist[352] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 360.0f)
					{
						if (indexs___ < 357.0f)
						{
							if (indexs___ < 354.0f)
							{
								G->vr_agrf_hist[353] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 355.0f)
							{
								G->vr_agrf_hist[354] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 356.0f)
							{
								G->vr_agrf_hist[355] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 357.0f)
						{
							G->vr_agrf_hist[356] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 358.0f)
						{
							G->vr_agrf_hist[357] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 359.0f)
						{
							G->vr_agrf_hist[358] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 363.0f)
					{
						if (indexs___ < 360.0f)
						{
							G->vr_agrf_hist[359] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 361.0f)
						{
							G->vr_agrf_hist[360] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 362.0f)
						{
							G->vr_agrf_hist[361] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 363.0f)
					{
						G->vr_agrf_hist[362] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 364.0f)
					{
						G->vr_agrf_hist[363] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 365.0f)
					{
						G->vr_agrf_hist[364] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 378.0f)
				{
					if (indexs___ < 372.0f)
					{
						if (indexs___ < 369.0f)
						{
							if (indexs___ < 366.0f)
							{
								G->vr_agrf_hist[365] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 367.0f)
							{
								G->vr_agrf_hist[366] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 368.0f)
							{
								G->vr_agrf_hist[367] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 369.0f)
						{
							G->vr_agrf_hist[368] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 370.0f)
						{
							G->vr_agrf_hist[369] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 371.0f)
						{
							G->vr_agrf_hist[370] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 375.0f)
					{
						if (indexs___ < 372.0f)
						{
							G->vr_agrf_hist[371] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 373.0f)
						{
							G->vr_agrf_hist[372] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 374.0f)
						{
							G->vr_agrf_hist[373] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 375.0f)
					{
						G->vr_agrf_hist[374] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 376.0f)
					{
						G->vr_agrf_hist[375] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 377.0f)
					{
						G->vr_agrf_hist[376] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 384.0f)
				{
					if (indexs___ < 381.0f)
					{
						if (indexs___ < 378.0f)
						{
							G->vr_agrf_hist[377] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 379.0f)
						{
							G->vr_agrf_hist[378] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 380.0f)
						{
							G->vr_agrf_hist[379] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 381.0f)
					{
						G->vr_agrf_hist[380] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 382.0f)
					{
						G->vr_agrf_hist[381] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 383.0f)
					{
						G->vr_agrf_hist[382] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 387.0f)
				{
					if (indexs___ < 384.0f)
					{
						G->vr_agrf_hist[383] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 385.0f)
					{
						G->vr_agrf_hist[384] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 386.0f)
					{
						G->vr_agrf_hist[385] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 387.0f)
				{
					G->vr_agrf_hist[386] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 388.0f)
				{
					G->vr_agrf_hist[387] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 389.0f)
				{
					G->vr_agrf_hist[388] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 390.0f)
				{
					G->vr_agrf_hist[389] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 586.0f)
			{
				if (indexs___ < 488.0f)
				{
					if (indexs___ < 439.0f)
					{
						if (indexs___ < 415.0f)
						{
							if (indexs___ < 403.0f)
							{
								if (indexs___ < 397.0f)
								{
									if (indexs___ < 394.0f)
									{
										if (indexs___ < 391.0f)
										{
											G->vr_agrf_hist[390] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 392.0f)
										{
											G->vr_agrf_hist[391] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 393.0f)
										{
											G->vr_agrf_hist[392] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 394.0f)
									{
										G->vr_agrf_hist[393] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 395.0f)
									{
										G->vr_agrf_hist[394] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 396.0f)
									{
										G->vr_agrf_hist[395] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 400.0f)
								{
									if (indexs___ < 397.0f)
									{
										G->vr_agrf_hist[396] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 398.0f)
									{
										G->vr_agrf_hist[397] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 399.0f)
									{
										G->vr_agrf_hist[398] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 400.0f)
								{
									G->vr_agrf_hist[399] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 401.0f)
								{
									G->vr_agrf_hist[400] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 402.0f)
								{
									G->vr_agrf_hist[401] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 409.0f)
							{
								if (indexs___ < 406.0f)
								{
									if (indexs___ < 403.0f)
									{
										G->vr_agrf_hist[402] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 404.0f)
									{
										G->vr_agrf_hist[403] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 405.0f)
									{
										G->vr_agrf_hist[404] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 406.0f)
								{
									G->vr_agrf_hist[405] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 407.0f)
								{
									G->vr_agrf_hist[406] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 408.0f)
								{
									G->vr_agrf_hist[407] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 412.0f)
							{
								if (indexs___ < 409.0f)
								{
									G->vr_agrf_hist[408] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 410.0f)
								{
									G->vr_agrf_hist[409] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 411.0f)
								{
									G->vr_agrf_hist[410] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 412.0f)
							{
								G->vr_agrf_hist[411] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 413.0f)
							{
								G->vr_agrf_hist[412] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 414.0f)
							{
								G->vr_agrf_hist[413] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 427.0f)
						{
							if (indexs___ < 421.0f)
							{
								if (indexs___ < 418.0f)
								{
									if (indexs___ < 415.0f)
									{
										G->vr_agrf_hist[414] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 416.0f)
									{
										G->vr_agrf_hist[415] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 417.0f)
									{
										G->vr_agrf_hist[416] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 418.0f)
								{
									G->vr_agrf_hist[417] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 419.0f)
								{
									G->vr_agrf_hist[418] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 420.0f)
								{
									G->vr_agrf_hist[419] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 424.0f)
							{
								if (indexs___ < 421.0f)
								{
									G->vr_agrf_hist[420] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 422.0f)
								{
									G->vr_agrf_hist[421] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 423.0f)
								{
									G->vr_agrf_hist[422] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 424.0f)
							{
								G->vr_agrf_hist[423] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 425.0f)
							{
								G->vr_agrf_hist[424] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 426.0f)
							{
								G->vr_agrf_hist[425] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 433.0f)
						{
							if (indexs___ < 430.0f)
							{
								if (indexs___ < 427.0f)
								{
									G->vr_agrf_hist[426] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 428.0f)
								{
									G->vr_agrf_hist[427] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 429.0f)
								{
									G->vr_agrf_hist[428] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 430.0f)
							{
								G->vr_agrf_hist[429] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 431.0f)
							{
								G->vr_agrf_hist[430] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 432.0f)
							{
								G->vr_agrf_hist[431] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 436.0f)
						{
							if (indexs___ < 433.0f)
							{
								G->vr_agrf_hist[432] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 434.0f)
							{
								G->vr_agrf_hist[433] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 435.0f)
							{
								G->vr_agrf_hist[434] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 436.0f)
						{
							G->vr_agrf_hist[435] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 437.0f)
						{
							G->vr_agrf_hist[436] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 438.0f)
						{
							G->vr_agrf_hist[437] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 463.0f)
					{
						if (indexs___ < 451.0f)
						{
							if (indexs___ < 445.0f)
							{
								if (indexs___ < 442.0f)
								{
									if (indexs___ < 439.0f)
									{
										G->vr_agrf_hist[438] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 440.0f)
									{
										G->vr_agrf_hist[439] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 441.0f)
									{
										G->vr_agrf_hist[440] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 442.0f)
								{
									G->vr_agrf_hist[441] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 443.0f)
								{
									G->vr_agrf_hist[442] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 444.0f)
								{
									G->vr_agrf_hist[443] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 448.0f)
							{
								if (indexs___ < 445.0f)
								{
									G->vr_agrf_hist[444] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 446.0f)
								{
									G->vr_agrf_hist[445] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 447.0f)
								{
									G->vr_agrf_hist[446] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 448.0f)
							{
								G->vr_agrf_hist[447] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 449.0f)
							{
								G->vr_agrf_hist[448] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 450.0f)
							{
								G->vr_agrf_hist[449] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 457.0f)
						{
							if (indexs___ < 454.0f)
							{
								if (indexs___ < 451.0f)
								{
									G->vr_agrf_hist[450] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 452.0f)
								{
									G->vr_agrf_hist[451] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 453.0f)
								{
									G->vr_agrf_hist[452] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 454.0f)
							{
								G->vr_agrf_hist[453] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 455.0f)
							{
								G->vr_agrf_hist[454] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 456.0f)
							{
								G->vr_agrf_hist[455] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 460.0f)
						{
							if (indexs___ < 457.0f)
							{
								G->vr_agrf_hist[456] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 458.0f)
							{
								G->vr_agrf_hist[457] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 459.0f)
							{
								G->vr_agrf_hist[458] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 460.0f)
						{
							G->vr_agrf_hist[459] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 461.0f)
						{
							G->vr_agrf_hist[460] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 462.0f)
						{
							G->vr_agrf_hist[461] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 475.0f)
					{
						if (indexs___ < 469.0f)
						{
							if (indexs___ < 466.0f)
							{
								if (indexs___ < 463.0f)
								{
									G->vr_agrf_hist[462] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 464.0f)
								{
									G->vr_agrf_hist[463] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 465.0f)
								{
									G->vr_agrf_hist[464] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 466.0f)
							{
								G->vr_agrf_hist[465] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 467.0f)
							{
								G->vr_agrf_hist[466] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 468.0f)
							{
								G->vr_agrf_hist[467] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 472.0f)
						{
							if (indexs___ < 469.0f)
							{
								G->vr_agrf_hist[468] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 470.0f)
							{
								G->vr_agrf_hist[469] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 471.0f)
							{
								G->vr_agrf_hist[470] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 472.0f)
						{
							G->vr_agrf_hist[471] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 473.0f)
						{
							G->vr_agrf_hist[472] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 474.0f)
						{
							G->vr_agrf_hist[473] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 481.0f)
					{
						if (indexs___ < 478.0f)
						{
							if (indexs___ < 475.0f)
							{
								G->vr_agrf_hist[474] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 476.0f)
							{
								G->vr_agrf_hist[475] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 477.0f)
							{
								G->vr_agrf_hist[476] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 478.0f)
						{
							G->vr_agrf_hist[477] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 479.0f)
						{
							G->vr_agrf_hist[478] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 480.0f)
						{
							G->vr_agrf_hist[479] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 484.0f)
					{
						if (indexs___ < 481.0f)
						{
							G->vr_agrf_hist[480] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 482.0f)
						{
							G->vr_agrf_hist[481] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 483.0f)
						{
							G->vr_agrf_hist[482] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 484.0f)
					{
						G->vr_agrf_hist[483] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 485.0f)
					{
						G->vr_agrf_hist[484] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 486.0f)
					{
						G->vr_agrf_hist[485] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 487.0f)
					{
						G->vr_agrf_hist[486] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 537.0f)
				{
					if (indexs___ < 512.0f)
					{
						if (indexs___ < 500.0f)
						{
							if (indexs___ < 494.0f)
							{
								if (indexs___ < 491.0f)
								{
									if (indexs___ < 488.0f)
									{
										G->vr_agrf_hist[487] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 489.0f)
									{
										G->vr_agrf_hist[488] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 490.0f)
									{
										G->vr_agrf_hist[489] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 491.0f)
								{
									G->vr_agrf_hist[490] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 492.0f)
								{
									G->vr_agrf_hist[491] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 493.0f)
								{
									G->vr_agrf_hist[492] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 497.0f)
							{
								if (indexs___ < 494.0f)
								{
									G->vr_agrf_hist[493] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 495.0f)
								{
									G->vr_agrf_hist[494] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 496.0f)
								{
									G->vr_agrf_hist[495] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 497.0f)
							{
								G->vr_agrf_hist[496] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 498.0f)
							{
								G->vr_agrf_hist[497] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 499.0f)
							{
								G->vr_agrf_hist[498] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 506.0f)
						{
							if (indexs___ < 503.0f)
							{
								if (indexs___ < 500.0f)
								{
									G->vr_agrf_hist[499] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 501.0f)
								{
									G->vr_agrf_hist[500] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 502.0f)
								{
									G->vr_agrf_hist[501] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 503.0f)
							{
								G->vr_agrf_hist[502] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 504.0f)
							{
								G->vr_agrf_hist[503] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 505.0f)
							{
								G->vr_agrf_hist[504] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 509.0f)
						{
							if (indexs___ < 506.0f)
							{
								G->vr_agrf_hist[505] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 507.0f)
							{
								G->vr_agrf_hist[506] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 508.0f)
							{
								G->vr_agrf_hist[507] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 509.0f)
						{
							G->vr_agrf_hist[508] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 510.0f)
						{
							G->vr_agrf_hist[509] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 511.0f)
						{
							G->vr_agrf_hist[510] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 524.0f)
					{
						if (indexs___ < 518.0f)
						{
							if (indexs___ < 515.0f)
							{
								if (indexs___ < 512.0f)
								{
									G->vr_agrf_hist[511] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 513.0f)
								{
									G->vr_agrf_hist[512] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 514.0f)
								{
									G->vr_agrf_hist[513] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 515.0f)
							{
								G->vr_agrf_hist[514] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 516.0f)
							{
								G->vr_agrf_hist[515] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 517.0f)
							{
								G->vr_agrf_hist[516] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 521.0f)
						{
							if (indexs___ < 518.0f)
							{
								G->vr_agrf_hist[517] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 519.0f)
							{
								G->vr_agrf_hist[518] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 520.0f)
							{
								G->vr_agrf_hist[519] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 521.0f)
						{
							G->vr_agrf_hist[520] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 522.0f)
						{
							G->vr_agrf_hist[521] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 523.0f)
						{
							G->vr_agrf_hist[522] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 530.0f)
					{
						if (indexs___ < 527.0f)
						{
							if (indexs___ < 524.0f)
							{
								G->vr_agrf_hist[523] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 525.0f)
							{
								G->vr_agrf_hist[524] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 526.0f)
							{
								G->vr_agrf_hist[525] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 527.0f)
						{
							G->vr_agrf_hist[526] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 528.0f)
						{
							G->vr_agrf_hist[527] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 529.0f)
						{
							G->vr_agrf_hist[528] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 533.0f)
					{
						if (indexs___ < 530.0f)
						{
							G->vr_agrf_hist[529] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 531.0f)
						{
							G->vr_agrf_hist[530] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 532.0f)
						{
							G->vr_agrf_hist[531] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 533.0f)
					{
						G->vr_agrf_hist[532] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 534.0f)
					{
						G->vr_agrf_hist[533] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 535.0f)
					{
						G->vr_agrf_hist[534] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 536.0f)
					{
						G->vr_agrf_hist[535] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 561.0f)
				{
					if (indexs___ < 549.0f)
					{
						if (indexs___ < 543.0f)
						{
							if (indexs___ < 540.0f)
							{
								if (indexs___ < 537.0f)
								{
									G->vr_agrf_hist[536] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 538.0f)
								{
									G->vr_agrf_hist[537] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 539.0f)
								{
									G->vr_agrf_hist[538] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 540.0f)
							{
								G->vr_agrf_hist[539] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 541.0f)
							{
								G->vr_agrf_hist[540] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 542.0f)
							{
								G->vr_agrf_hist[541] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 546.0f)
						{
							if (indexs___ < 543.0f)
							{
								G->vr_agrf_hist[542] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 544.0f)
							{
								G->vr_agrf_hist[543] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 545.0f)
							{
								G->vr_agrf_hist[544] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 546.0f)
						{
							G->vr_agrf_hist[545] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 547.0f)
						{
							G->vr_agrf_hist[546] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 548.0f)
						{
							G->vr_agrf_hist[547] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 555.0f)
					{
						if (indexs___ < 552.0f)
						{
							if (indexs___ < 549.0f)
							{
								G->vr_agrf_hist[548] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 550.0f)
							{
								G->vr_agrf_hist[549] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 551.0f)
							{
								G->vr_agrf_hist[550] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 552.0f)
						{
							G->vr_agrf_hist[551] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 553.0f)
						{
							G->vr_agrf_hist[552] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 554.0f)
						{
							G->vr_agrf_hist[553] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 558.0f)
					{
						if (indexs___ < 555.0f)
						{
							G->vr_agrf_hist[554] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 556.0f)
						{
							G->vr_agrf_hist[555] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 557.0f)
						{
							G->vr_agrf_hist[556] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 558.0f)
					{
						G->vr_agrf_hist[557] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 559.0f)
					{
						G->vr_agrf_hist[558] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 560.0f)
					{
						G->vr_agrf_hist[559] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 573.0f)
				{
					if (indexs___ < 567.0f)
					{
						if (indexs___ < 564.0f)
						{
							if (indexs___ < 561.0f)
							{
								G->vr_agrf_hist[560] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 562.0f)
							{
								G->vr_agrf_hist[561] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 563.0f)
							{
								G->vr_agrf_hist[562] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 564.0f)
						{
							G->vr_agrf_hist[563] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 565.0f)
						{
							G->vr_agrf_hist[564] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 566.0f)
						{
							G->vr_agrf_hist[565] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 570.0f)
					{
						if (indexs___ < 567.0f)
						{
							G->vr_agrf_hist[566] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 568.0f)
						{
							G->vr_agrf_hist[567] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 569.0f)
						{
							G->vr_agrf_hist[568] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 570.0f)
					{
						G->vr_agrf_hist[569] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 571.0f)
					{
						G->vr_agrf_hist[570] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 572.0f)
					{
						G->vr_agrf_hist[571] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 579.0f)
				{
					if (indexs___ < 576.0f)
					{
						if (indexs___ < 573.0f)
						{
							G->vr_agrf_hist[572] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 574.0f)
						{
							G->vr_agrf_hist[573] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 575.0f)
						{
							G->vr_agrf_hist[574] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 576.0f)
					{
						G->vr_agrf_hist[575] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 577.0f)
					{
						G->vr_agrf_hist[576] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 578.0f)
					{
						G->vr_agrf_hist[577] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 582.0f)
				{
					if (indexs___ < 579.0f)
					{
						G->vr_agrf_hist[578] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 580.0f)
					{
						G->vr_agrf_hist[579] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 581.0f)
					{
						G->vr_agrf_hist[580] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 582.0f)
				{
					G->vr_agrf_hist[581] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 583.0f)
				{
					G->vr_agrf_hist[582] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 584.0f)
				{
					G->vr_agrf_hist[583] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 585.0f)
				{
					G->vr_agrf_hist[584] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 683.0f)
			{
				if (indexs___ < 634.0f)
				{
					if (indexs___ < 610.0f)
					{
						if (indexs___ < 598.0f)
						{
							if (indexs___ < 592.0f)
							{
								if (indexs___ < 589.0f)
								{
									if (indexs___ < 586.0f)
									{
										G->vr_agrf_hist[585] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 587.0f)
									{
										G->vr_agrf_hist[586] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 588.0f)
									{
										G->vr_agrf_hist[587] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 589.0f)
								{
									G->vr_agrf_hist[588] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 590.0f)
								{
									G->vr_agrf_hist[589] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 591.0f)
								{
									G->vr_agrf_hist[590] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 595.0f)
							{
								if (indexs___ < 592.0f)
								{
									G->vr_agrf_hist[591] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 593.0f)
								{
									G->vr_agrf_hist[592] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 594.0f)
								{
									G->vr_agrf_hist[593] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 595.0f)
							{
								G->vr_agrf_hist[594] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 596.0f)
							{
								G->vr_agrf_hist[595] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 597.0f)
							{
								G->vr_agrf_hist[596] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 604.0f)
						{
							if (indexs___ < 601.0f)
							{
								if (indexs___ < 598.0f)
								{
									G->vr_agrf_hist[597] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 599.0f)
								{
									G->vr_agrf_hist[598] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 600.0f)
								{
									G->vr_agrf_hist[599] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 601.0f)
							{
								G->vr_agrf_hist[600] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 602.0f)
							{
								G->vr_agrf_hist[601] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 603.0f)
							{
								G->vr_agrf_hist[602] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 607.0f)
						{
							if (indexs___ < 604.0f)
							{
								G->vr_agrf_hist[603] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 605.0f)
							{
								G->vr_agrf_hist[604] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 606.0f)
							{
								G->vr_agrf_hist[605] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 607.0f)
						{
							G->vr_agrf_hist[606] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 608.0f)
						{
							G->vr_agrf_hist[607] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 609.0f)
						{
							G->vr_agrf_hist[608] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 622.0f)
					{
						if (indexs___ < 616.0f)
						{
							if (indexs___ < 613.0f)
							{
								if (indexs___ < 610.0f)
								{
									G->vr_agrf_hist[609] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 611.0f)
								{
									G->vr_agrf_hist[610] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 612.0f)
								{
									G->vr_agrf_hist[611] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 613.0f)
							{
								G->vr_agrf_hist[612] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 614.0f)
							{
								G->vr_agrf_hist[613] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 615.0f)
							{
								G->vr_agrf_hist[614] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 619.0f)
						{
							if (indexs___ < 616.0f)
							{
								G->vr_agrf_hist[615] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 617.0f)
							{
								G->vr_agrf_hist[616] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 618.0f)
							{
								G->vr_agrf_hist[617] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 619.0f)
						{
							G->vr_agrf_hist[618] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 620.0f)
						{
							G->vr_agrf_hist[619] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 621.0f)
						{
							G->vr_agrf_hist[620] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 628.0f)
					{
						if (indexs___ < 625.0f)
						{
							if (indexs___ < 622.0f)
							{
								G->vr_agrf_hist[621] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 623.0f)
							{
								G->vr_agrf_hist[622] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 624.0f)
							{
								G->vr_agrf_hist[623] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 625.0f)
						{
							G->vr_agrf_hist[624] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 626.0f)
						{
							G->vr_agrf_hist[625] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 627.0f)
						{
							G->vr_agrf_hist[626] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 631.0f)
					{
						if (indexs___ < 628.0f)
						{
							G->vr_agrf_hist[627] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 629.0f)
						{
							G->vr_agrf_hist[628] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 630.0f)
						{
							G->vr_agrf_hist[629] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 631.0f)
					{
						G->vr_agrf_hist[630] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 632.0f)
					{
						G->vr_agrf_hist[631] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 633.0f)
					{
						G->vr_agrf_hist[632] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 658.0f)
				{
					if (indexs___ < 646.0f)
					{
						if (indexs___ < 640.0f)
						{
							if (indexs___ < 637.0f)
							{
								if (indexs___ < 634.0f)
								{
									G->vr_agrf_hist[633] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 635.0f)
								{
									G->vr_agrf_hist[634] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 636.0f)
								{
									G->vr_agrf_hist[635] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 637.0f)
							{
								G->vr_agrf_hist[636] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 638.0f)
							{
								G->vr_agrf_hist[637] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 639.0f)
							{
								G->vr_agrf_hist[638] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 643.0f)
						{
							if (indexs___ < 640.0f)
							{
								G->vr_agrf_hist[639] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 641.0f)
							{
								G->vr_agrf_hist[640] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 642.0f)
							{
								G->vr_agrf_hist[641] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 643.0f)
						{
							G->vr_agrf_hist[642] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 644.0f)
						{
							G->vr_agrf_hist[643] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 645.0f)
						{
							G->vr_agrf_hist[644] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 652.0f)
					{
						if (indexs___ < 649.0f)
						{
							if (indexs___ < 646.0f)
							{
								G->vr_agrf_hist[645] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 647.0f)
							{
								G->vr_agrf_hist[646] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 648.0f)
							{
								G->vr_agrf_hist[647] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 649.0f)
						{
							G->vr_agrf_hist[648] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 650.0f)
						{
							G->vr_agrf_hist[649] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 651.0f)
						{
							G->vr_agrf_hist[650] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 655.0f)
					{
						if (indexs___ < 652.0f)
						{
							G->vr_agrf_hist[651] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 653.0f)
						{
							G->vr_agrf_hist[652] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 654.0f)
						{
							G->vr_agrf_hist[653] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 655.0f)
					{
						G->vr_agrf_hist[654] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 656.0f)
					{
						G->vr_agrf_hist[655] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 657.0f)
					{
						G->vr_agrf_hist[656] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 670.0f)
				{
					if (indexs___ < 664.0f)
					{
						if (indexs___ < 661.0f)
						{
							if (indexs___ < 658.0f)
							{
								G->vr_agrf_hist[657] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 659.0f)
							{
								G->vr_agrf_hist[658] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 660.0f)
							{
								G->vr_agrf_hist[659] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 661.0f)
						{
							G->vr_agrf_hist[660] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 662.0f)
						{
							G->vr_agrf_hist[661] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 663.0f)
						{
							G->vr_agrf_hist[662] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 667.0f)
					{
						if (indexs___ < 664.0f)
						{
							G->vr_agrf_hist[663] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 665.0f)
						{
							G->vr_agrf_hist[664] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 666.0f)
						{
							G->vr_agrf_hist[665] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 667.0f)
					{
						G->vr_agrf_hist[666] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 668.0f)
					{
						G->vr_agrf_hist[667] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 669.0f)
					{
						G->vr_agrf_hist[668] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 676.0f)
				{
					if (indexs___ < 673.0f)
					{
						if (indexs___ < 670.0f)
						{
							G->vr_agrf_hist[669] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 671.0f)
						{
							G->vr_agrf_hist[670] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 672.0f)
						{
							G->vr_agrf_hist[671] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 673.0f)
					{
						G->vr_agrf_hist[672] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 674.0f)
					{
						G->vr_agrf_hist[673] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 675.0f)
					{
						G->vr_agrf_hist[674] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 679.0f)
				{
					if (indexs___ < 676.0f)
					{
						G->vr_agrf_hist[675] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 677.0f)
					{
						G->vr_agrf_hist[676] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 678.0f)
					{
						G->vr_agrf_hist[677] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 679.0f)
				{
					G->vr_agrf_hist[678] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 680.0f)
				{
					G->vr_agrf_hist[679] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 681.0f)
				{
					G->vr_agrf_hist[680] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 682.0f)
				{
					G->vr_agrf_hist[681] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 732.0f)
			{
				if (indexs___ < 707.0f)
				{
					if (indexs___ < 695.0f)
					{
						if (indexs___ < 689.0f)
						{
							if (indexs___ < 686.0f)
							{
								if (indexs___ < 683.0f)
								{
									G->vr_agrf_hist[682] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 684.0f)
								{
									G->vr_agrf_hist[683] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 685.0f)
								{
									G->vr_agrf_hist[684] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 686.0f)
							{
								G->vr_agrf_hist[685] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 687.0f)
							{
								G->vr_agrf_hist[686] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 688.0f)
							{
								G->vr_agrf_hist[687] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 692.0f)
						{
							if (indexs___ < 689.0f)
							{
								G->vr_agrf_hist[688] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 690.0f)
							{
								G->vr_agrf_hist[689] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 691.0f)
							{
								G->vr_agrf_hist[690] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 692.0f)
						{
							G->vr_agrf_hist[691] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 693.0f)
						{
							G->vr_agrf_hist[692] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 694.0f)
						{
							G->vr_agrf_hist[693] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 701.0f)
					{
						if (indexs___ < 698.0f)
						{
							if (indexs___ < 695.0f)
							{
								G->vr_agrf_hist[694] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 696.0f)
							{
								G->vr_agrf_hist[695] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 697.0f)
							{
								G->vr_agrf_hist[696] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 698.0f)
						{
							G->vr_agrf_hist[697] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 699.0f)
						{
							G->vr_agrf_hist[698] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 700.0f)
						{
							G->vr_agrf_hist[699] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 704.0f)
					{
						if (indexs___ < 701.0f)
						{
							G->vr_agrf_hist[700] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 702.0f)
						{
							G->vr_agrf_hist[701] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 703.0f)
						{
							G->vr_agrf_hist[702] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 704.0f)
					{
						G->vr_agrf_hist[703] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 705.0f)
					{
						G->vr_agrf_hist[704] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 706.0f)
					{
						G->vr_agrf_hist[705] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 719.0f)
				{
					if (indexs___ < 713.0f)
					{
						if (indexs___ < 710.0f)
						{
							if (indexs___ < 707.0f)
							{
								G->vr_agrf_hist[706] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 708.0f)
							{
								G->vr_agrf_hist[707] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 709.0f)
							{
								G->vr_agrf_hist[708] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 710.0f)
						{
							G->vr_agrf_hist[709] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 711.0f)
						{
							G->vr_agrf_hist[710] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 712.0f)
						{
							G->vr_agrf_hist[711] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 716.0f)
					{
						if (indexs___ < 713.0f)
						{
							G->vr_agrf_hist[712] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 714.0f)
						{
							G->vr_agrf_hist[713] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 715.0f)
						{
							G->vr_agrf_hist[714] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 716.0f)
					{
						G->vr_agrf_hist[715] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 717.0f)
					{
						G->vr_agrf_hist[716] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 718.0f)
					{
						G->vr_agrf_hist[717] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 725.0f)
				{
					if (indexs___ < 722.0f)
					{
						if (indexs___ < 719.0f)
						{
							G->vr_agrf_hist[718] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 720.0f)
						{
							G->vr_agrf_hist[719] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 721.0f)
						{
							G->vr_agrf_hist[720] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 722.0f)
					{
						G->vr_agrf_hist[721] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 723.0f)
					{
						G->vr_agrf_hist[722] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 724.0f)
					{
						G->vr_agrf_hist[723] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 728.0f)
				{
					if (indexs___ < 725.0f)
					{
						G->vr_agrf_hist[724] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 726.0f)
					{
						G->vr_agrf_hist[725] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 727.0f)
					{
						G->vr_agrf_hist[726] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 728.0f)
				{
					G->vr_agrf_hist[727] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 729.0f)
				{
					G->vr_agrf_hist[728] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 730.0f)
				{
					G->vr_agrf_hist[729] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 731.0f)
				{
					G->vr_agrf_hist[730] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 756.0f)
			{
				if (indexs___ < 744.0f)
				{
					if (indexs___ < 738.0f)
					{
						if (indexs___ < 735.0f)
						{
							if (indexs___ < 732.0f)
							{
								G->vr_agrf_hist[731] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 733.0f)
							{
								G->vr_agrf_hist[732] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 734.0f)
							{
								G->vr_agrf_hist[733] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 735.0f)
						{
							G->vr_agrf_hist[734] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 736.0f)
						{
							G->vr_agrf_hist[735] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 737.0f)
						{
							G->vr_agrf_hist[736] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 741.0f)
					{
						if (indexs___ < 738.0f)
						{
							G->vr_agrf_hist[737] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 739.0f)
						{
							G->vr_agrf_hist[738] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 740.0f)
						{
							G->vr_agrf_hist[739] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 741.0f)
					{
						G->vr_agrf_hist[740] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 742.0f)
					{
						G->vr_agrf_hist[741] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 743.0f)
					{
						G->vr_agrf_hist[742] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 750.0f)
				{
					if (indexs___ < 747.0f)
					{
						if (indexs___ < 744.0f)
						{
							G->vr_agrf_hist[743] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 745.0f)
						{
							G->vr_agrf_hist[744] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 746.0f)
						{
							G->vr_agrf_hist[745] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 747.0f)
					{
						G->vr_agrf_hist[746] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 748.0f)
					{
						G->vr_agrf_hist[747] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 749.0f)
					{
						G->vr_agrf_hist[748] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 753.0f)
				{
					if (indexs___ < 750.0f)
					{
						G->vr_agrf_hist[749] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 751.0f)
					{
						G->vr_agrf_hist[750] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 752.0f)
					{
						G->vr_agrf_hist[751] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 753.0f)
				{
					G->vr_agrf_hist[752] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 754.0f)
				{
					G->vr_agrf_hist[753] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 755.0f)
				{
					G->vr_agrf_hist[754] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 768.0f)
			{
				if (indexs___ < 762.0f)
				{
					if (indexs___ < 759.0f)
					{
						if (indexs___ < 756.0f)
						{
							G->vr_agrf_hist[755] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 757.0f)
						{
							G->vr_agrf_hist[756] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 758.0f)
						{
							G->vr_agrf_hist[757] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 759.0f)
					{
						G->vr_agrf_hist[758] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 760.0f)
					{
						G->vr_agrf_hist[759] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 761.0f)
					{
						G->vr_agrf_hist[760] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 765.0f)
				{
					if (indexs___ < 762.0f)
					{
						G->vr_agrf_hist[761] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 763.0f)
					{
						G->vr_agrf_hist[762] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 764.0f)
					{
						G->vr_agrf_hist[763] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 765.0f)
				{
					G->vr_agrf_hist[764] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 766.0f)
				{
					G->vr_agrf_hist[765] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 767.0f)
				{
					G->vr_agrf_hist[766] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 774.0f)
			{
				if (indexs___ < 771.0f)
				{
					if (indexs___ < 768.0f)
					{
						G->vr_agrf_hist[767] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 769.0f)
					{
						G->vr_agrf_hist[768] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 770.0f)
					{
						G->vr_agrf_hist[769] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 771.0f)
				{
					G->vr_agrf_hist[770] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 772.0f)
				{
					G->vr_agrf_hist[771] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 773.0f)
				{
					G->vr_agrf_hist[772] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 777.0f)
			{
				if (indexs___ < 774.0f)
				{
					G->vr_agrf_hist[773] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 775.0f)
				{
					G->vr_agrf_hist[774] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 776.0f)
				{
					G->vr_agrf_hist[775] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 777.0f)
			{
				G->vr_agrf_hist[776] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 778.0f)
			{
				G->vr_agrf_hist[777] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 779.0f)
			{
				G->vr_agrf_hist[778] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 780.0f)
			{
				G->vr_agrf_hist[779] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_ragfire_test.qc:54
void ArrayGet_vr_agrf_hist (float __indexg)
{
	QCPP_ENTERF (25137);
	// float vr_agrf_hist[780];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 391.0f)
		{
			if (__indexg < 196.0f)
			{
				if (__indexg < 98.0f)
				{
					if (__indexg < 49.0f)
					{
						if (__indexg < 25.0f)
						{
							if (__indexg < 13.0f)
							{
								if (__indexg < 7.0f)
								{
									if (__indexg < 4.0f)
									{
										if (__indexg < 1.0f)
										{
											QCPP_RETURNG (g::vr_agrf_hist);
											return;
										}
										if (__indexg < 2.0f)
										{
											QCPP_RETURNG (g::vr_agrf_hist + 1);
											return;
										}
										if (__indexg < 3.0f)
										{
											QCPP_RETURNG (g::vr_agrf_hist + 2);
											return;
										}
									}
									if (__indexg < 4.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 3);
										return;
									}
									if (__indexg < 5.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 4);
										return;
									}
									if (__indexg < 6.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 5);
										return;
									}
								}
								if (__indexg < 10.0f)
								{
									if (__indexg < 7.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 6);
										return;
									}
									if (__indexg < 8.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 7);
										return;
									}
									if (__indexg < 9.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 8);
										return;
									}
								}
								if (__indexg < 10.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 9);
									return;
								}
								if (__indexg < 11.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 10);
									return;
								}
								if (__indexg < 12.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 11);
									return;
								}
							}
							if (__indexg < 19.0f)
							{
								if (__indexg < 16.0f)
								{
									if (__indexg < 13.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 12);
										return;
									}
									if (__indexg < 14.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 13);
										return;
									}
									if (__indexg < 15.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 14);
										return;
									}
								}
								if (__indexg < 16.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 15);
									return;
								}
								if (__indexg < 17.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 16);
									return;
								}
								if (__indexg < 18.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 17);
									return;
								}
							}
							if (__indexg < 22.0f)
							{
								if (__indexg < 19.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 18);
									return;
								}
								if (__indexg < 20.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 19);
									return;
								}
								if (__indexg < 21.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 20);
									return;
								}
							}
							if (__indexg < 22.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 21);
								return;
							}
							if (__indexg < 23.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 22);
								return;
							}
							if (__indexg < 24.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 23);
								return;
							}
						}
						if (__indexg < 37.0f)
						{
							if (__indexg < 31.0f)
							{
								if (__indexg < 28.0f)
								{
									if (__indexg < 25.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 24);
										return;
									}
									if (__indexg < 26.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 25);
										return;
									}
									if (__indexg < 27.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 26);
										return;
									}
								}
								if (__indexg < 28.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 27);
									return;
								}
								if (__indexg < 29.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 28);
									return;
								}
								if (__indexg < 30.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 29);
									return;
								}
							}
							if (__indexg < 34.0f)
							{
								if (__indexg < 31.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 30);
									return;
								}
								if (__indexg < 32.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 31);
									return;
								}
								if (__indexg < 33.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 32);
									return;
								}
							}
							if (__indexg < 34.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 33);
								return;
							}
							if (__indexg < 35.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 34);
								return;
							}
							if (__indexg < 36.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 35);
								return;
							}
						}
						if (__indexg < 43.0f)
						{
							if (__indexg < 40.0f)
							{
								if (__indexg < 37.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 36);
									return;
								}
								if (__indexg < 38.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 37);
									return;
								}
								if (__indexg < 39.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 38);
									return;
								}
							}
							if (__indexg < 40.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 39);
								return;
							}
							if (__indexg < 41.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 40);
								return;
							}
							if (__indexg < 42.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 41);
								return;
							}
						}
						if (__indexg < 46.0f)
						{
							if (__indexg < 43.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 42);
								return;
							}
							if (__indexg < 44.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 43);
								return;
							}
							if (__indexg < 45.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 44);
								return;
							}
						}
						if (__indexg < 46.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 45);
							return;
						}
						if (__indexg < 47.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 46);
							return;
						}
						if (__indexg < 48.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 47);
							return;
						}
					}
					if (__indexg < 73.0f)
					{
						if (__indexg < 61.0f)
						{
							if (__indexg < 55.0f)
							{
								if (__indexg < 52.0f)
								{
									if (__indexg < 49.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 48);
										return;
									}
									if (__indexg < 50.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 49);
										return;
									}
									if (__indexg < 51.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 50);
										return;
									}
								}
								if (__indexg < 52.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 51);
									return;
								}
								if (__indexg < 53.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 52);
									return;
								}
								if (__indexg < 54.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 53);
									return;
								}
							}
							if (__indexg < 58.0f)
							{
								if (__indexg < 55.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 54);
									return;
								}
								if (__indexg < 56.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 55);
									return;
								}
								if (__indexg < 57.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 56);
									return;
								}
							}
							if (__indexg < 58.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 57);
								return;
							}
							if (__indexg < 59.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 58);
								return;
							}
							if (__indexg < 60.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 59);
								return;
							}
						}
						if (__indexg < 67.0f)
						{
							if (__indexg < 64.0f)
							{
								if (__indexg < 61.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 60);
									return;
								}
								if (__indexg < 62.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 61);
									return;
								}
								if (__indexg < 63.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 62);
									return;
								}
							}
							if (__indexg < 64.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 63);
								return;
							}
							if (__indexg < 65.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 64);
								return;
							}
							if (__indexg < 66.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 65);
								return;
							}
						}
						if (__indexg < 70.0f)
						{
							if (__indexg < 67.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 66);
								return;
							}
							if (__indexg < 68.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 67);
								return;
							}
							if (__indexg < 69.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 68);
								return;
							}
						}
						if (__indexg < 70.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 69);
							return;
						}
						if (__indexg < 71.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 70);
							return;
						}
						if (__indexg < 72.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 71);
							return;
						}
					}
					if (__indexg < 85.0f)
					{
						if (__indexg < 79.0f)
						{
							if (__indexg < 76.0f)
							{
								if (__indexg < 73.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 72);
									return;
								}
								if (__indexg < 74.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 73);
									return;
								}
								if (__indexg < 75.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 74);
									return;
								}
							}
							if (__indexg < 76.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 75);
								return;
							}
							if (__indexg < 77.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 76);
								return;
							}
							if (__indexg < 78.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 77);
								return;
							}
						}
						if (__indexg < 82.0f)
						{
							if (__indexg < 79.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 78);
								return;
							}
							if (__indexg < 80.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 79);
								return;
							}
							if (__indexg < 81.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 80);
								return;
							}
						}
						if (__indexg < 82.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 81);
							return;
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 82);
							return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 83);
							return;
						}
					}
					if (__indexg < 91.0f)
					{
						if (__indexg < 88.0f)
						{
							if (__indexg < 85.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 84);
								return;
							}
							if (__indexg < 86.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 85);
								return;
							}
							if (__indexg < 87.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 86);
								return;
							}
						}
						if (__indexg < 88.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 87);
							return;
						}
						if (__indexg < 89.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 88);
							return;
						}
						if (__indexg < 90.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 89);
							return;
						}
					}
					if (__indexg < 94.0f)
					{
						if (__indexg < 91.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 90);
							return;
						}
						if (__indexg < 92.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 91);
							return;
						}
						if (__indexg < 93.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 92);
							return;
						}
					}
					if (__indexg < 94.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 93);
						return;
					}
					if (__indexg < 95.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 94);
						return;
					}
					if (__indexg < 96.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 95);
						return;
					}
					if (__indexg < 97.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 96);
						return;
					}
				}
				if (__indexg < 147.0f)
				{
					if (__indexg < 122.0f)
					{
						if (__indexg < 110.0f)
						{
							if (__indexg < 104.0f)
							{
								if (__indexg < 101.0f)
								{
									if (__indexg < 98.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 97);
										return;
									}
									if (__indexg < 99.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 98);
										return;
									}
									if (__indexg < 100.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 99);
										return;
									}
								}
								if (__indexg < 101.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 100);
									return;
								}
								if (__indexg < 102.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 101);
									return;
								}
								if (__indexg < 103.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 102);
									return;
								}
							}
							if (__indexg < 107.0f)
							{
								if (__indexg < 104.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 103);
									return;
								}
								if (__indexg < 105.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 104);
									return;
								}
								if (__indexg < 106.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 105);
									return;
								}
							}
							if (__indexg < 107.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 106);
								return;
							}
							if (__indexg < 108.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 107);
								return;
							}
							if (__indexg < 109.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 108);
								return;
							}
						}
						if (__indexg < 116.0f)
						{
							if (__indexg < 113.0f)
							{
								if (__indexg < 110.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 109);
									return;
								}
								if (__indexg < 111.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 110);
									return;
								}
								if (__indexg < 112.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 111);
									return;
								}
							}
							if (__indexg < 113.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 112);
								return;
							}
							if (__indexg < 114.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 113);
								return;
							}
							if (__indexg < 115.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 114);
								return;
							}
						}
						if (__indexg < 119.0f)
						{
							if (__indexg < 116.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 115);
								return;
							}
							if (__indexg < 117.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 116);
								return;
							}
							if (__indexg < 118.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 117);
								return;
							}
						}
						if (__indexg < 119.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 118);
							return;
						}
						if (__indexg < 120.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 119);
							return;
						}
						if (__indexg < 121.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 120);
							return;
						}
					}
					if (__indexg < 134.0f)
					{
						if (__indexg < 128.0f)
						{
							if (__indexg < 125.0f)
							{
								if (__indexg < 122.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 121);
									return;
								}
								if (__indexg < 123.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 122);
									return;
								}
								if (__indexg < 124.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 123);
									return;
								}
							}
							if (__indexg < 125.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 124);
								return;
							}
							if (__indexg < 126.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 125);
								return;
							}
							if (__indexg < 127.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 126);
								return;
							}
						}
						if (__indexg < 131.0f)
						{
							if (__indexg < 128.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 127);
								return;
							}
							if (__indexg < 129.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 128);
								return;
							}
							if (__indexg < 130.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 129);
								return;
							}
						}
						if (__indexg < 131.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 130);
							return;
						}
						if (__indexg < 132.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 131);
							return;
						}
						if (__indexg < 133.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 132);
							return;
						}
					}
					if (__indexg < 140.0f)
					{
						if (__indexg < 137.0f)
						{
							if (__indexg < 134.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 133);
								return;
							}
							if (__indexg < 135.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 134);
								return;
							}
							if (__indexg < 136.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 135);
								return;
							}
						}
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 136);
							return;
						}
						if (__indexg < 138.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 137);
							return;
						}
						if (__indexg < 139.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 138);
							return;
						}
					}
					if (__indexg < 143.0f)
					{
						if (__indexg < 140.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 139);
							return;
						}
						if (__indexg < 141.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 140);
							return;
						}
						if (__indexg < 142.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 141);
							return;
						}
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 142);
						return;
					}
					if (__indexg < 144.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 143);
						return;
					}
					if (__indexg < 145.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 144);
						return;
					}
					if (__indexg < 146.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 145);
						return;
					}
				}
				if (__indexg < 171.0f)
				{
					if (__indexg < 159.0f)
					{
						if (__indexg < 153.0f)
						{
							if (__indexg < 150.0f)
							{
								if (__indexg < 147.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 146);
									return;
								}
								if (__indexg < 148.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 147);
									return;
								}
								if (__indexg < 149.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 148);
									return;
								}
							}
							if (__indexg < 150.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 149);
								return;
							}
							if (__indexg < 151.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 150);
								return;
							}
							if (__indexg < 152.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 151);
								return;
							}
						}
						if (__indexg < 156.0f)
						{
							if (__indexg < 153.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 152);
								return;
							}
							if (__indexg < 154.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 153);
								return;
							}
							if (__indexg < 155.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 154);
								return;
							}
						}
						if (__indexg < 156.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 155);
							return;
						}
						if (__indexg < 157.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 156);
							return;
						}
						if (__indexg < 158.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 157);
							return;
						}
					}
					if (__indexg < 165.0f)
					{
						if (__indexg < 162.0f)
						{
							if (__indexg < 159.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 158);
								return;
							}
							if (__indexg < 160.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 159);
								return;
							}
							if (__indexg < 161.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 160);
								return;
							}
						}
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 161);
							return;
						}
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 162);
							return;
						}
						if (__indexg < 164.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 163);
							return;
						}
					}
					if (__indexg < 168.0f)
					{
						if (__indexg < 165.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 164);
							return;
						}
						if (__indexg < 166.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 165);
							return;
						}
						if (__indexg < 167.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 166);
							return;
						}
					}
					if (__indexg < 168.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 167);
						return;
					}
					if (__indexg < 169.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 168);
						return;
					}
					if (__indexg < 170.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 169);
						return;
					}
				}
				if (__indexg < 183.0f)
				{
					if (__indexg < 177.0f)
					{
						if (__indexg < 174.0f)
						{
							if (__indexg < 171.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 170);
								return;
							}
							if (__indexg < 172.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 171);
								return;
							}
							if (__indexg < 173.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 172);
								return;
							}
						}
						if (__indexg < 174.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 173);
							return;
						}
						if (__indexg < 175.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 174);
							return;
						}
						if (__indexg < 176.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 175);
							return;
						}
					}
					if (__indexg < 180.0f)
					{
						if (__indexg < 177.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 176);
							return;
						}
						if (__indexg < 178.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 177);
							return;
						}
						if (__indexg < 179.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 178);
							return;
						}
					}
					if (__indexg < 180.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 179);
						return;
					}
					if (__indexg < 181.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 180);
						return;
					}
					if (__indexg < 182.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 181);
						return;
					}
				}
				if (__indexg < 189.0f)
				{
					if (__indexg < 186.0f)
					{
						if (__indexg < 183.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 182);
							return;
						}
						if (__indexg < 184.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 183);
							return;
						}
						if (__indexg < 185.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 184);
							return;
						}
					}
					if (__indexg < 186.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 185);
						return;
					}
					if (__indexg < 187.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 186);
						return;
					}
					if (__indexg < 188.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 187);
						return;
					}
				}
				if (__indexg < 192.0f)
				{
					if (__indexg < 189.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 188);
						return;
					}
					if (__indexg < 190.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 189);
						return;
					}
					if (__indexg < 191.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 190);
						return;
					}
				}
				if (__indexg < 192.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 191);
					return;
				}
				if (__indexg < 193.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 192);
					return;
				}
				if (__indexg < 194.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 193);
					return;
				}
				if (__indexg < 195.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 194);
					return;
				}
			}
			if (__indexg < 293.0f)
			{
				if (__indexg < 244.0f)
				{
					if (__indexg < 220.0f)
					{
						if (__indexg < 208.0f)
						{
							if (__indexg < 202.0f)
							{
								if (__indexg < 199.0f)
								{
									if (__indexg < 196.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 195);
										return;
									}
									if (__indexg < 197.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 196);
										return;
									}
									if (__indexg < 198.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 197);
										return;
									}
								}
								if (__indexg < 199.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 198);
									return;
								}
								if (__indexg < 200.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 199);
									return;
								}
								if (__indexg < 201.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 200);
									return;
								}
							}
							if (__indexg < 205.0f)
							{
								if (__indexg < 202.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 201);
									return;
								}
								if (__indexg < 203.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 202);
									return;
								}
								if (__indexg < 204.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 203);
									return;
								}
							}
							if (__indexg < 205.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 204);
								return;
							}
							if (__indexg < 206.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 205);
								return;
							}
							if (__indexg < 207.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 206);
								return;
							}
						}
						if (__indexg < 214.0f)
						{
							if (__indexg < 211.0f)
							{
								if (__indexg < 208.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 207);
									return;
								}
								if (__indexg < 209.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 208);
									return;
								}
								if (__indexg < 210.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 209);
									return;
								}
							}
							if (__indexg < 211.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 210);
								return;
							}
							if (__indexg < 212.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 211);
								return;
							}
							if (__indexg < 213.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 212);
								return;
							}
						}
						if (__indexg < 217.0f)
						{
							if (__indexg < 214.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 213);
								return;
							}
							if (__indexg < 215.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 214);
								return;
							}
							if (__indexg < 216.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 215);
								return;
							}
						}
						if (__indexg < 217.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 216);
							return;
						}
						if (__indexg < 218.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 217);
							return;
						}
						if (__indexg < 219.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 218);
							return;
						}
					}
					if (__indexg < 232.0f)
					{
						if (__indexg < 226.0f)
						{
							if (__indexg < 223.0f)
							{
								if (__indexg < 220.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 219);
									return;
								}
								if (__indexg < 221.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 220);
									return;
								}
								if (__indexg < 222.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 221);
									return;
								}
							}
							if (__indexg < 223.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 222);
								return;
							}
							if (__indexg < 224.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 223);
								return;
							}
							if (__indexg < 225.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 224);
								return;
							}
						}
						if (__indexg < 229.0f)
						{
							if (__indexg < 226.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 225);
								return;
							}
							if (__indexg < 227.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 226);
								return;
							}
							if (__indexg < 228.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 227);
								return;
							}
						}
						if (__indexg < 229.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 228);
							return;
						}
						if (__indexg < 230.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 229);
							return;
						}
						if (__indexg < 231.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 230);
							return;
						}
					}
					if (__indexg < 238.0f)
					{
						if (__indexg < 235.0f)
						{
							if (__indexg < 232.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 231);
								return;
							}
							if (__indexg < 233.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 232);
								return;
							}
							if (__indexg < 234.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 233);
								return;
							}
						}
						if (__indexg < 235.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 234);
							return;
						}
						if (__indexg < 236.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 235);
							return;
						}
						if (__indexg < 237.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 236);
							return;
						}
					}
					if (__indexg < 241.0f)
					{
						if (__indexg < 238.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 237);
							return;
						}
						if (__indexg < 239.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 238);
							return;
						}
						if (__indexg < 240.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 239);
							return;
						}
					}
					if (__indexg < 241.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 240);
						return;
					}
					if (__indexg < 242.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 241);
						return;
					}
					if (__indexg < 243.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 242);
						return;
					}
				}
				if (__indexg < 268.0f)
				{
					if (__indexg < 256.0f)
					{
						if (__indexg < 250.0f)
						{
							if (__indexg < 247.0f)
							{
								if (__indexg < 244.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 243);
									return;
								}
								if (__indexg < 245.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 244);
									return;
								}
								if (__indexg < 246.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 245);
									return;
								}
							}
							if (__indexg < 247.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 246);
								return;
							}
							if (__indexg < 248.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 247);
								return;
							}
							if (__indexg < 249.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 248);
								return;
							}
						}
						if (__indexg < 253.0f)
						{
							if (__indexg < 250.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 249);
								return;
							}
							if (__indexg < 251.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 250);
								return;
							}
							if (__indexg < 252.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 251);
								return;
							}
						}
						if (__indexg < 253.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 252);
							return;
						}
						if (__indexg < 254.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 253);
							return;
						}
						if (__indexg < 255.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 254);
							return;
						}
					}
					if (__indexg < 262.0f)
					{
						if (__indexg < 259.0f)
						{
							if (__indexg < 256.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 255);
								return;
							}
							if (__indexg < 257.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 256);
								return;
							}
							if (__indexg < 258.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 257);
								return;
							}
						}
						if (__indexg < 259.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 258);
							return;
						}
						if (__indexg < 260.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 259);
							return;
						}
						if (__indexg < 261.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 260);
							return;
						}
					}
					if (__indexg < 265.0f)
					{
						if (__indexg < 262.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 261);
							return;
						}
						if (__indexg < 263.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 262);
							return;
						}
						if (__indexg < 264.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 263);
							return;
						}
					}
					if (__indexg < 265.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 264);
						return;
					}
					if (__indexg < 266.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 265);
						return;
					}
					if (__indexg < 267.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 266);
						return;
					}
				}
				if (__indexg < 280.0f)
				{
					if (__indexg < 274.0f)
					{
						if (__indexg < 271.0f)
						{
							if (__indexg < 268.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 267);
								return;
							}
							if (__indexg < 269.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 268);
								return;
							}
							if (__indexg < 270.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 269);
								return;
							}
						}
						if (__indexg < 271.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 270);
							return;
						}
						if (__indexg < 272.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 271);
							return;
						}
						if (__indexg < 273.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 272);
							return;
						}
					}
					if (__indexg < 277.0f)
					{
						if (__indexg < 274.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 273);
							return;
						}
						if (__indexg < 275.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 274);
							return;
						}
						if (__indexg < 276.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 275);
							return;
						}
					}
					if (__indexg < 277.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 276);
						return;
					}
					if (__indexg < 278.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 277);
						return;
					}
					if (__indexg < 279.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 278);
						return;
					}
				}
				if (__indexg < 286.0f)
				{
					if (__indexg < 283.0f)
					{
						if (__indexg < 280.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 279);
							return;
						}
						if (__indexg < 281.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 280);
							return;
						}
						if (__indexg < 282.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 281);
							return;
						}
					}
					if (__indexg < 283.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 282);
						return;
					}
					if (__indexg < 284.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 283);
						return;
					}
					if (__indexg < 285.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 284);
						return;
					}
				}
				if (__indexg < 289.0f)
				{
					if (__indexg < 286.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 285);
						return;
					}
					if (__indexg < 287.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 286);
						return;
					}
					if (__indexg < 288.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 287);
						return;
					}
				}
				if (__indexg < 289.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 288);
					return;
				}
				if (__indexg < 290.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 289);
					return;
				}
				if (__indexg < 291.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 290);
					return;
				}
				if (__indexg < 292.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 291);
					return;
				}
			}
			if (__indexg < 342.0f)
			{
				if (__indexg < 317.0f)
				{
					if (__indexg < 305.0f)
					{
						if (__indexg < 299.0f)
						{
							if (__indexg < 296.0f)
							{
								if (__indexg < 293.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 292);
									return;
								}
								if (__indexg < 294.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 293);
									return;
								}
								if (__indexg < 295.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 294);
									return;
								}
							}
							if (__indexg < 296.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 295);
								return;
							}
							if (__indexg < 297.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 296);
								return;
							}
							if (__indexg < 298.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 297);
								return;
							}
						}
						if (__indexg < 302.0f)
						{
							if (__indexg < 299.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 298);
								return;
							}
							if (__indexg < 300.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 299);
								return;
							}
							if (__indexg < 301.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 300);
								return;
							}
						}
						if (__indexg < 302.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 301);
							return;
						}
						if (__indexg < 303.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 302);
							return;
						}
						if (__indexg < 304.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 303);
							return;
						}
					}
					if (__indexg < 311.0f)
					{
						if (__indexg < 308.0f)
						{
							if (__indexg < 305.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 304);
								return;
							}
							if (__indexg < 306.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 305);
								return;
							}
							if (__indexg < 307.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 306);
								return;
							}
						}
						if (__indexg < 308.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 307);
							return;
						}
						if (__indexg < 309.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 308);
							return;
						}
						if (__indexg < 310.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 309);
							return;
						}
					}
					if (__indexg < 314.0f)
					{
						if (__indexg < 311.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 310);
							return;
						}
						if (__indexg < 312.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 311);
							return;
						}
						if (__indexg < 313.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 312);
							return;
						}
					}
					if (__indexg < 314.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 313);
						return;
					}
					if (__indexg < 315.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 314);
						return;
					}
					if (__indexg < 316.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 315);
						return;
					}
				}
				if (__indexg < 329.0f)
				{
					if (__indexg < 323.0f)
					{
						if (__indexg < 320.0f)
						{
							if (__indexg < 317.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 316);
								return;
							}
							if (__indexg < 318.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 317);
								return;
							}
							if (__indexg < 319.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 318);
								return;
							}
						}
						if (__indexg < 320.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 319);
							return;
						}
						if (__indexg < 321.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 320);
							return;
						}
						if (__indexg < 322.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 321);
							return;
						}
					}
					if (__indexg < 326.0f)
					{
						if (__indexg < 323.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 322);
							return;
						}
						if (__indexg < 324.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 323);
							return;
						}
						if (__indexg < 325.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 324);
							return;
						}
					}
					if (__indexg < 326.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 325);
						return;
					}
					if (__indexg < 327.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 326);
						return;
					}
					if (__indexg < 328.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 327);
						return;
					}
				}
				if (__indexg < 335.0f)
				{
					if (__indexg < 332.0f)
					{
						if (__indexg < 329.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 328);
							return;
						}
						if (__indexg < 330.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 329);
							return;
						}
						if (__indexg < 331.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 330);
							return;
						}
					}
					if (__indexg < 332.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 331);
						return;
					}
					if (__indexg < 333.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 332);
						return;
					}
					if (__indexg < 334.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 333);
						return;
					}
				}
				if (__indexg < 338.0f)
				{
					if (__indexg < 335.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 334);
						return;
					}
					if (__indexg < 336.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 335);
						return;
					}
					if (__indexg < 337.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 336);
						return;
					}
				}
				if (__indexg < 338.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 337);
					return;
				}
				if (__indexg < 339.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 338);
					return;
				}
				if (__indexg < 340.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 339);
					return;
				}
				if (__indexg < 341.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 340);
					return;
				}
			}
			if (__indexg < 366.0f)
			{
				if (__indexg < 354.0f)
				{
					if (__indexg < 348.0f)
					{
						if (__indexg < 345.0f)
						{
							if (__indexg < 342.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 341);
								return;
							}
							if (__indexg < 343.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 342);
								return;
							}
							if (__indexg < 344.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 343);
								return;
							}
						}
						if (__indexg < 345.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 344);
							return;
						}
						if (__indexg < 346.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 345);
							return;
						}
						if (__indexg < 347.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 346);
							return;
						}
					}
					if (__indexg < 351.0f)
					{
						if (__indexg < 348.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 347);
							return;
						}
						if (__indexg < 349.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 348);
							return;
						}
						if (__indexg < 350.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 349);
							return;
						}
					}
					if (__indexg < 351.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 350);
						return;
					}
					if (__indexg < 352.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 351);
						return;
					}
					if (__indexg < 353.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 352);
						return;
					}
				}
				if (__indexg < 360.0f)
				{
					if (__indexg < 357.0f)
					{
						if (__indexg < 354.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 353);
							return;
						}
						if (__indexg < 355.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 354);
							return;
						}
						if (__indexg < 356.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 355);
							return;
						}
					}
					if (__indexg < 357.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 356);
						return;
					}
					if (__indexg < 358.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 357);
						return;
					}
					if (__indexg < 359.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 358);
						return;
					}
				}
				if (__indexg < 363.0f)
				{
					if (__indexg < 360.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 359);
						return;
					}
					if (__indexg < 361.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 360);
						return;
					}
					if (__indexg < 362.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 361);
						return;
					}
				}
				if (__indexg < 363.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 362);
					return;
				}
				if (__indexg < 364.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 363);
					return;
				}
				if (__indexg < 365.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 364);
					return;
				}
			}
			if (__indexg < 378.0f)
			{
				if (__indexg < 372.0f)
				{
					if (__indexg < 369.0f)
					{
						if (__indexg < 366.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 365);
							return;
						}
						if (__indexg < 367.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 366);
							return;
						}
						if (__indexg < 368.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 367);
							return;
						}
					}
					if (__indexg < 369.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 368);
						return;
					}
					if (__indexg < 370.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 369);
						return;
					}
					if (__indexg < 371.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 370);
						return;
					}
				}
				if (__indexg < 375.0f)
				{
					if (__indexg < 372.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 371);
						return;
					}
					if (__indexg < 373.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 372);
						return;
					}
					if (__indexg < 374.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 373);
						return;
					}
				}
				if (__indexg < 375.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 374);
					return;
				}
				if (__indexg < 376.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 375);
					return;
				}
				if (__indexg < 377.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 376);
					return;
				}
			}
			if (__indexg < 384.0f)
			{
				if (__indexg < 381.0f)
				{
					if (__indexg < 378.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 377);
						return;
					}
					if (__indexg < 379.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 378);
						return;
					}
					if (__indexg < 380.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 379);
						return;
					}
				}
				if (__indexg < 381.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 380);
					return;
				}
				if (__indexg < 382.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 381);
					return;
				}
				if (__indexg < 383.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 382);
					return;
				}
			}
			if (__indexg < 387.0f)
			{
				if (__indexg < 384.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 383);
					return;
				}
				if (__indexg < 385.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 384);
					return;
				}
				if (__indexg < 386.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 385);
					return;
				}
			}
			if (__indexg < 387.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 386);
				return;
			}
			if (__indexg < 388.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 387);
				return;
			}
			if (__indexg < 389.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 388);
				return;
			}
			if (__indexg < 390.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 389);
				return;
			}
		}
		if (__indexg < 586.0f)
		{
			if (__indexg < 488.0f)
			{
				if (__indexg < 439.0f)
				{
					if (__indexg < 415.0f)
					{
						if (__indexg < 403.0f)
						{
							if (__indexg < 397.0f)
							{
								if (__indexg < 394.0f)
								{
									if (__indexg < 391.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 390);
										return;
									}
									if (__indexg < 392.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 391);
										return;
									}
									if (__indexg < 393.0f)
									{
										QCPP_RETURNG (g::vr_agrf_hist + 392);
										return;
									}
								}
								if (__indexg < 394.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 393);
									return;
								}
								if (__indexg < 395.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 394);
									return;
								}
								if (__indexg < 396.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 395);
									return;
								}
							}
							if (__indexg < 400.0f)
							{
								if (__indexg < 397.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 396);
									return;
								}
								if (__indexg < 398.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 397);
									return;
								}
								if (__indexg < 399.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 398);
									return;
								}
							}
							if (__indexg < 400.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 399);
								return;
							}
							if (__indexg < 401.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 400);
								return;
							}
							if (__indexg < 402.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 401);
								return;
							}
						}
						if (__indexg < 409.0f)
						{
							if (__indexg < 406.0f)
							{
								if (__indexg < 403.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 402);
									return;
								}
								if (__indexg < 404.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 403);
									return;
								}
								if (__indexg < 405.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 404);
									return;
								}
							}
							if (__indexg < 406.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 405);
								return;
							}
							if (__indexg < 407.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 406);
								return;
							}
							if (__indexg < 408.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 407);
								return;
							}
						}
						if (__indexg < 412.0f)
						{
							if (__indexg < 409.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 408);
								return;
							}
							if (__indexg < 410.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 409);
								return;
							}
							if (__indexg < 411.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 410);
								return;
							}
						}
						if (__indexg < 412.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 411);
							return;
						}
						if (__indexg < 413.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 412);
							return;
						}
						if (__indexg < 414.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 413);
							return;
						}
					}
					if (__indexg < 427.0f)
					{
						if (__indexg < 421.0f)
						{
							if (__indexg < 418.0f)
							{
								if (__indexg < 415.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 414);
									return;
								}
								if (__indexg < 416.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 415);
									return;
								}
								if (__indexg < 417.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 416);
									return;
								}
							}
							if (__indexg < 418.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 417);
								return;
							}
							if (__indexg < 419.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 418);
								return;
							}
							if (__indexg < 420.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 419);
								return;
							}
						}
						if (__indexg < 424.0f)
						{
							if (__indexg < 421.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 420);
								return;
							}
							if (__indexg < 422.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 421);
								return;
							}
							if (__indexg < 423.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 422);
								return;
							}
						}
						if (__indexg < 424.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 423);
							return;
						}
						if (__indexg < 425.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 424);
							return;
						}
						if (__indexg < 426.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 425);
							return;
						}
					}
					if (__indexg < 433.0f)
					{
						if (__indexg < 430.0f)
						{
							if (__indexg < 427.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 426);
								return;
							}
							if (__indexg < 428.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 427);
								return;
							}
							if (__indexg < 429.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 428);
								return;
							}
						}
						if (__indexg < 430.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 429);
							return;
						}
						if (__indexg < 431.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 430);
							return;
						}
						if (__indexg < 432.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 431);
							return;
						}
					}
					if (__indexg < 436.0f)
					{
						if (__indexg < 433.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 432);
							return;
						}
						if (__indexg < 434.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 433);
							return;
						}
						if (__indexg < 435.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 434);
							return;
						}
					}
					if (__indexg < 436.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 435);
						return;
					}
					if (__indexg < 437.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 436);
						return;
					}
					if (__indexg < 438.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 437);
						return;
					}
				}
				if (__indexg < 463.0f)
				{
					if (__indexg < 451.0f)
					{
						if (__indexg < 445.0f)
						{
							if (__indexg < 442.0f)
							{
								if (__indexg < 439.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 438);
									return;
								}
								if (__indexg < 440.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 439);
									return;
								}
								if (__indexg < 441.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 440);
									return;
								}
							}
							if (__indexg < 442.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 441);
								return;
							}
							if (__indexg < 443.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 442);
								return;
							}
							if (__indexg < 444.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 443);
								return;
							}
						}
						if (__indexg < 448.0f)
						{
							if (__indexg < 445.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 444);
								return;
							}
							if (__indexg < 446.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 445);
								return;
							}
							if (__indexg < 447.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 446);
								return;
							}
						}
						if (__indexg < 448.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 447);
							return;
						}
						if (__indexg < 449.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 448);
							return;
						}
						if (__indexg < 450.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 449);
							return;
						}
					}
					if (__indexg < 457.0f)
					{
						if (__indexg < 454.0f)
						{
							if (__indexg < 451.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 450);
								return;
							}
							if (__indexg < 452.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 451);
								return;
							}
							if (__indexg < 453.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 452);
								return;
							}
						}
						if (__indexg < 454.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 453);
							return;
						}
						if (__indexg < 455.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 454);
							return;
						}
						if (__indexg < 456.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 455);
							return;
						}
					}
					if (__indexg < 460.0f)
					{
						if (__indexg < 457.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 456);
							return;
						}
						if (__indexg < 458.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 457);
							return;
						}
						if (__indexg < 459.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 458);
							return;
						}
					}
					if (__indexg < 460.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 459);
						return;
					}
					if (__indexg < 461.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 460);
						return;
					}
					if (__indexg < 462.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 461);
						return;
					}
				}
				if (__indexg < 475.0f)
				{
					if (__indexg < 469.0f)
					{
						if (__indexg < 466.0f)
						{
							if (__indexg < 463.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 462);
								return;
							}
							if (__indexg < 464.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 463);
								return;
							}
							if (__indexg < 465.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 464);
								return;
							}
						}
						if (__indexg < 466.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 465);
							return;
						}
						if (__indexg < 467.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 466);
							return;
						}
						if (__indexg < 468.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 467);
							return;
						}
					}
					if (__indexg < 472.0f)
					{
						if (__indexg < 469.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 468);
							return;
						}
						if (__indexg < 470.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 469);
							return;
						}
						if (__indexg < 471.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 470);
							return;
						}
					}
					if (__indexg < 472.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 471);
						return;
					}
					if (__indexg < 473.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 472);
						return;
					}
					if (__indexg < 474.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 473);
						return;
					}
				}
				if (__indexg < 481.0f)
				{
					if (__indexg < 478.0f)
					{
						if (__indexg < 475.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 474);
							return;
						}
						if (__indexg < 476.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 475);
							return;
						}
						if (__indexg < 477.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 476);
							return;
						}
					}
					if (__indexg < 478.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 477);
						return;
					}
					if (__indexg < 479.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 478);
						return;
					}
					if (__indexg < 480.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 479);
						return;
					}
				}
				if (__indexg < 484.0f)
				{
					if (__indexg < 481.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 480);
						return;
					}
					if (__indexg < 482.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 481);
						return;
					}
					if (__indexg < 483.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 482);
						return;
					}
				}
				if (__indexg < 484.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 483);
					return;
				}
				if (__indexg < 485.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 484);
					return;
				}
				if (__indexg < 486.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 485);
					return;
				}
				if (__indexg < 487.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 486);
					return;
				}
			}
			if (__indexg < 537.0f)
			{
				if (__indexg < 512.0f)
				{
					if (__indexg < 500.0f)
					{
						if (__indexg < 494.0f)
						{
							if (__indexg < 491.0f)
							{
								if (__indexg < 488.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 487);
									return;
								}
								if (__indexg < 489.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 488);
									return;
								}
								if (__indexg < 490.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 489);
									return;
								}
							}
							if (__indexg < 491.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 490);
								return;
							}
							if (__indexg < 492.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 491);
								return;
							}
							if (__indexg < 493.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 492);
								return;
							}
						}
						if (__indexg < 497.0f)
						{
							if (__indexg < 494.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 493);
								return;
							}
							if (__indexg < 495.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 494);
								return;
							}
							if (__indexg < 496.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 495);
								return;
							}
						}
						if (__indexg < 497.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 496);
							return;
						}
						if (__indexg < 498.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 497);
							return;
						}
						if (__indexg < 499.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 498);
							return;
						}
					}
					if (__indexg < 506.0f)
					{
						if (__indexg < 503.0f)
						{
							if (__indexg < 500.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 499);
								return;
							}
							if (__indexg < 501.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 500);
								return;
							}
							if (__indexg < 502.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 501);
								return;
							}
						}
						if (__indexg < 503.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 502);
							return;
						}
						if (__indexg < 504.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 503);
							return;
						}
						if (__indexg < 505.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 504);
							return;
						}
					}
					if (__indexg < 509.0f)
					{
						if (__indexg < 506.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 505);
							return;
						}
						if (__indexg < 507.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 506);
							return;
						}
						if (__indexg < 508.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 507);
							return;
						}
					}
					if (__indexg < 509.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 508);
						return;
					}
					if (__indexg < 510.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 509);
						return;
					}
					if (__indexg < 511.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 510);
						return;
					}
				}
				if (__indexg < 524.0f)
				{
					if (__indexg < 518.0f)
					{
						if (__indexg < 515.0f)
						{
							if (__indexg < 512.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 511);
								return;
							}
							if (__indexg < 513.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 512);
								return;
							}
							if (__indexg < 514.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 513);
								return;
							}
						}
						if (__indexg < 515.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 514);
							return;
						}
						if (__indexg < 516.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 515);
							return;
						}
						if (__indexg < 517.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 516);
							return;
						}
					}
					if (__indexg < 521.0f)
					{
						if (__indexg < 518.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 517);
							return;
						}
						if (__indexg < 519.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 518);
							return;
						}
						if (__indexg < 520.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 519);
							return;
						}
					}
					if (__indexg < 521.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 520);
						return;
					}
					if (__indexg < 522.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 521);
						return;
					}
					if (__indexg < 523.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 522);
						return;
					}
				}
				if (__indexg < 530.0f)
				{
					if (__indexg < 527.0f)
					{
						if (__indexg < 524.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 523);
							return;
						}
						if (__indexg < 525.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 524);
							return;
						}
						if (__indexg < 526.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 525);
							return;
						}
					}
					if (__indexg < 527.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 526);
						return;
					}
					if (__indexg < 528.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 527);
						return;
					}
					if (__indexg < 529.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 528);
						return;
					}
				}
				if (__indexg < 533.0f)
				{
					if (__indexg < 530.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 529);
						return;
					}
					if (__indexg < 531.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 530);
						return;
					}
					if (__indexg < 532.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 531);
						return;
					}
				}
				if (__indexg < 533.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 532);
					return;
				}
				if (__indexg < 534.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 533);
					return;
				}
				if (__indexg < 535.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 534);
					return;
				}
				if (__indexg < 536.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 535);
					return;
				}
			}
			if (__indexg < 561.0f)
			{
				if (__indexg < 549.0f)
				{
					if (__indexg < 543.0f)
					{
						if (__indexg < 540.0f)
						{
							if (__indexg < 537.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 536);
								return;
							}
							if (__indexg < 538.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 537);
								return;
							}
							if (__indexg < 539.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 538);
								return;
							}
						}
						if (__indexg < 540.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 539);
							return;
						}
						if (__indexg < 541.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 540);
							return;
						}
						if (__indexg < 542.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 541);
							return;
						}
					}
					if (__indexg < 546.0f)
					{
						if (__indexg < 543.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 542);
							return;
						}
						if (__indexg < 544.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 543);
							return;
						}
						if (__indexg < 545.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 544);
							return;
						}
					}
					if (__indexg < 546.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 545);
						return;
					}
					if (__indexg < 547.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 546);
						return;
					}
					if (__indexg < 548.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 547);
						return;
					}
				}
				if (__indexg < 555.0f)
				{
					if (__indexg < 552.0f)
					{
						if (__indexg < 549.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 548);
							return;
						}
						if (__indexg < 550.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 549);
							return;
						}
						if (__indexg < 551.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 550);
							return;
						}
					}
					if (__indexg < 552.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 551);
						return;
					}
					if (__indexg < 553.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 552);
						return;
					}
					if (__indexg < 554.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 553);
						return;
					}
				}
				if (__indexg < 558.0f)
				{
					if (__indexg < 555.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 554);
						return;
					}
					if (__indexg < 556.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 555);
						return;
					}
					if (__indexg < 557.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 556);
						return;
					}
				}
				if (__indexg < 558.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 557);
					return;
				}
				if (__indexg < 559.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 558);
					return;
				}
				if (__indexg < 560.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 559);
					return;
				}
			}
			if (__indexg < 573.0f)
			{
				if (__indexg < 567.0f)
				{
					if (__indexg < 564.0f)
					{
						if (__indexg < 561.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 560);
							return;
						}
						if (__indexg < 562.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 561);
							return;
						}
						if (__indexg < 563.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 562);
							return;
						}
					}
					if (__indexg < 564.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 563);
						return;
					}
					if (__indexg < 565.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 564);
						return;
					}
					if (__indexg < 566.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 565);
						return;
					}
				}
				if (__indexg < 570.0f)
				{
					if (__indexg < 567.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 566);
						return;
					}
					if (__indexg < 568.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 567);
						return;
					}
					if (__indexg < 569.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 568);
						return;
					}
				}
				if (__indexg < 570.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 569);
					return;
				}
				if (__indexg < 571.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 570);
					return;
				}
				if (__indexg < 572.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 571);
					return;
				}
			}
			if (__indexg < 579.0f)
			{
				if (__indexg < 576.0f)
				{
					if (__indexg < 573.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 572);
						return;
					}
					if (__indexg < 574.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 573);
						return;
					}
					if (__indexg < 575.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 574);
						return;
					}
				}
				if (__indexg < 576.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 575);
					return;
				}
				if (__indexg < 577.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 576);
					return;
				}
				if (__indexg < 578.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 577);
					return;
				}
			}
			if (__indexg < 582.0f)
			{
				if (__indexg < 579.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 578);
					return;
				}
				if (__indexg < 580.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 579);
					return;
				}
				if (__indexg < 581.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 580);
					return;
				}
			}
			if (__indexg < 582.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 581);
				return;
			}
			if (__indexg < 583.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 582);
				return;
			}
			if (__indexg < 584.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 583);
				return;
			}
			if (__indexg < 585.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 584);
				return;
			}
		}
		if (__indexg < 683.0f)
		{
			if (__indexg < 634.0f)
			{
				if (__indexg < 610.0f)
				{
					if (__indexg < 598.0f)
					{
						if (__indexg < 592.0f)
						{
							if (__indexg < 589.0f)
							{
								if (__indexg < 586.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 585);
									return;
								}
								if (__indexg < 587.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 586);
									return;
								}
								if (__indexg < 588.0f)
								{
									QCPP_RETURNG (g::vr_agrf_hist + 587);
									return;
								}
							}
							if (__indexg < 589.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 588);
								return;
							}
							if (__indexg < 590.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 589);
								return;
							}
							if (__indexg < 591.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 590);
								return;
							}
						}
						if (__indexg < 595.0f)
						{
							if (__indexg < 592.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 591);
								return;
							}
							if (__indexg < 593.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 592);
								return;
							}
							if (__indexg < 594.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 593);
								return;
							}
						}
						if (__indexg < 595.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 594);
							return;
						}
						if (__indexg < 596.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 595);
							return;
						}
						if (__indexg < 597.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 596);
							return;
						}
					}
					if (__indexg < 604.0f)
					{
						if (__indexg < 601.0f)
						{
							if (__indexg < 598.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 597);
								return;
							}
							if (__indexg < 599.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 598);
								return;
							}
							if (__indexg < 600.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 599);
								return;
							}
						}
						if (__indexg < 601.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 600);
							return;
						}
						if (__indexg < 602.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 601);
							return;
						}
						if (__indexg < 603.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 602);
							return;
						}
					}
					if (__indexg < 607.0f)
					{
						if (__indexg < 604.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 603);
							return;
						}
						if (__indexg < 605.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 604);
							return;
						}
						if (__indexg < 606.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 605);
							return;
						}
					}
					if (__indexg < 607.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 606);
						return;
					}
					if (__indexg < 608.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 607);
						return;
					}
					if (__indexg < 609.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 608);
						return;
					}
				}
				if (__indexg < 622.0f)
				{
					if (__indexg < 616.0f)
					{
						if (__indexg < 613.0f)
						{
							if (__indexg < 610.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 609);
								return;
							}
							if (__indexg < 611.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 610);
								return;
							}
							if (__indexg < 612.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 611);
								return;
							}
						}
						if (__indexg < 613.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 612);
							return;
						}
						if (__indexg < 614.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 613);
							return;
						}
						if (__indexg < 615.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 614);
							return;
						}
					}
					if (__indexg < 619.0f)
					{
						if (__indexg < 616.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 615);
							return;
						}
						if (__indexg < 617.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 616);
							return;
						}
						if (__indexg < 618.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 617);
							return;
						}
					}
					if (__indexg < 619.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 618);
						return;
					}
					if (__indexg < 620.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 619);
						return;
					}
					if (__indexg < 621.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 620);
						return;
					}
				}
				if (__indexg < 628.0f)
				{
					if (__indexg < 625.0f)
					{
						if (__indexg < 622.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 621);
							return;
						}
						if (__indexg < 623.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 622);
							return;
						}
						if (__indexg < 624.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 623);
							return;
						}
					}
					if (__indexg < 625.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 624);
						return;
					}
					if (__indexg < 626.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 625);
						return;
					}
					if (__indexg < 627.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 626);
						return;
					}
				}
				if (__indexg < 631.0f)
				{
					if (__indexg < 628.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 627);
						return;
					}
					if (__indexg < 629.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 628);
						return;
					}
					if (__indexg < 630.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 629);
						return;
					}
				}
				if (__indexg < 631.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 630);
					return;
				}
				if (__indexg < 632.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 631);
					return;
				}
				if (__indexg < 633.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 632);
					return;
				}
			}
			if (__indexg < 658.0f)
			{
				if (__indexg < 646.0f)
				{
					if (__indexg < 640.0f)
					{
						if (__indexg < 637.0f)
						{
							if (__indexg < 634.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 633);
								return;
							}
							if (__indexg < 635.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 634);
								return;
							}
							if (__indexg < 636.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 635);
								return;
							}
						}
						if (__indexg < 637.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 636);
							return;
						}
						if (__indexg < 638.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 637);
							return;
						}
						if (__indexg < 639.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 638);
							return;
						}
					}
					if (__indexg < 643.0f)
					{
						if (__indexg < 640.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 639);
							return;
						}
						if (__indexg < 641.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 640);
							return;
						}
						if (__indexg < 642.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 641);
							return;
						}
					}
					if (__indexg < 643.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 642);
						return;
					}
					if (__indexg < 644.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 643);
						return;
					}
					if (__indexg < 645.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 644);
						return;
					}
				}
				if (__indexg < 652.0f)
				{
					if (__indexg < 649.0f)
					{
						if (__indexg < 646.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 645);
							return;
						}
						if (__indexg < 647.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 646);
							return;
						}
						if (__indexg < 648.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 647);
							return;
						}
					}
					if (__indexg < 649.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 648);
						return;
					}
					if (__indexg < 650.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 649);
						return;
					}
					if (__indexg < 651.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 650);
						return;
					}
				}
				if (__indexg < 655.0f)
				{
					if (__indexg < 652.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 651);
						return;
					}
					if (__indexg < 653.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 652);
						return;
					}
					if (__indexg < 654.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 653);
						return;
					}
				}
				if (__indexg < 655.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 654);
					return;
				}
				if (__indexg < 656.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 655);
					return;
				}
				if (__indexg < 657.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 656);
					return;
				}
			}
			if (__indexg < 670.0f)
			{
				if (__indexg < 664.0f)
				{
					if (__indexg < 661.0f)
					{
						if (__indexg < 658.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 657);
							return;
						}
						if (__indexg < 659.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 658);
							return;
						}
						if (__indexg < 660.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 659);
							return;
						}
					}
					if (__indexg < 661.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 660);
						return;
					}
					if (__indexg < 662.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 661);
						return;
					}
					if (__indexg < 663.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 662);
						return;
					}
				}
				if (__indexg < 667.0f)
				{
					if (__indexg < 664.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 663);
						return;
					}
					if (__indexg < 665.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 664);
						return;
					}
					if (__indexg < 666.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 665);
						return;
					}
				}
				if (__indexg < 667.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 666);
					return;
				}
				if (__indexg < 668.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 667);
					return;
				}
				if (__indexg < 669.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 668);
					return;
				}
			}
			if (__indexg < 676.0f)
			{
				if (__indexg < 673.0f)
				{
					if (__indexg < 670.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 669);
						return;
					}
					if (__indexg < 671.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 670);
						return;
					}
					if (__indexg < 672.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 671);
						return;
					}
				}
				if (__indexg < 673.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 672);
					return;
				}
				if (__indexg < 674.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 673);
					return;
				}
				if (__indexg < 675.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 674);
					return;
				}
			}
			if (__indexg < 679.0f)
			{
				if (__indexg < 676.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 675);
					return;
				}
				if (__indexg < 677.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 676);
					return;
				}
				if (__indexg < 678.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 677);
					return;
				}
			}
			if (__indexg < 679.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 678);
				return;
			}
			if (__indexg < 680.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 679);
				return;
			}
			if (__indexg < 681.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 680);
				return;
			}
			if (__indexg < 682.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 681);
				return;
			}
		}
		if (__indexg < 732.0f)
		{
			if (__indexg < 707.0f)
			{
				if (__indexg < 695.0f)
				{
					if (__indexg < 689.0f)
					{
						if (__indexg < 686.0f)
						{
							if (__indexg < 683.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 682);
								return;
							}
							if (__indexg < 684.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 683);
								return;
							}
							if (__indexg < 685.0f)
							{
								QCPP_RETURNG (g::vr_agrf_hist + 684);
								return;
							}
						}
						if (__indexg < 686.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 685);
							return;
						}
						if (__indexg < 687.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 686);
							return;
						}
						if (__indexg < 688.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 687);
							return;
						}
					}
					if (__indexg < 692.0f)
					{
						if (__indexg < 689.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 688);
							return;
						}
						if (__indexg < 690.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 689);
							return;
						}
						if (__indexg < 691.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 690);
							return;
						}
					}
					if (__indexg < 692.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 691);
						return;
					}
					if (__indexg < 693.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 692);
						return;
					}
					if (__indexg < 694.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 693);
						return;
					}
				}
				if (__indexg < 701.0f)
				{
					if (__indexg < 698.0f)
					{
						if (__indexg < 695.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 694);
							return;
						}
						if (__indexg < 696.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 695);
							return;
						}
						if (__indexg < 697.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 696);
							return;
						}
					}
					if (__indexg < 698.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 697);
						return;
					}
					if (__indexg < 699.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 698);
						return;
					}
					if (__indexg < 700.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 699);
						return;
					}
				}
				if (__indexg < 704.0f)
				{
					if (__indexg < 701.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 700);
						return;
					}
					if (__indexg < 702.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 701);
						return;
					}
					if (__indexg < 703.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 702);
						return;
					}
				}
				if (__indexg < 704.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 703);
					return;
				}
				if (__indexg < 705.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 704);
					return;
				}
				if (__indexg < 706.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 705);
					return;
				}
			}
			if (__indexg < 719.0f)
			{
				if (__indexg < 713.0f)
				{
					if (__indexg < 710.0f)
					{
						if (__indexg < 707.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 706);
							return;
						}
						if (__indexg < 708.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 707);
							return;
						}
						if (__indexg < 709.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 708);
							return;
						}
					}
					if (__indexg < 710.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 709);
						return;
					}
					if (__indexg < 711.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 710);
						return;
					}
					if (__indexg < 712.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 711);
						return;
					}
				}
				if (__indexg < 716.0f)
				{
					if (__indexg < 713.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 712);
						return;
					}
					if (__indexg < 714.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 713);
						return;
					}
					if (__indexg < 715.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 714);
						return;
					}
				}
				if (__indexg < 716.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 715);
					return;
				}
				if (__indexg < 717.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 716);
					return;
				}
				if (__indexg < 718.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 717);
					return;
				}
			}
			if (__indexg < 725.0f)
			{
				if (__indexg < 722.0f)
				{
					if (__indexg < 719.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 718);
						return;
					}
					if (__indexg < 720.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 719);
						return;
					}
					if (__indexg < 721.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 720);
						return;
					}
				}
				if (__indexg < 722.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 721);
					return;
				}
				if (__indexg < 723.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 722);
					return;
				}
				if (__indexg < 724.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 723);
					return;
				}
			}
			if (__indexg < 728.0f)
			{
				if (__indexg < 725.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 724);
					return;
				}
				if (__indexg < 726.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 725);
					return;
				}
				if (__indexg < 727.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 726);
					return;
				}
			}
			if (__indexg < 728.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 727);
				return;
			}
			if (__indexg < 729.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 728);
				return;
			}
			if (__indexg < 730.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 729);
				return;
			}
			if (__indexg < 731.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 730);
				return;
			}
		}
		if (__indexg < 756.0f)
		{
			if (__indexg < 744.0f)
			{
				if (__indexg < 738.0f)
				{
					if (__indexg < 735.0f)
					{
						if (__indexg < 732.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 731);
							return;
						}
						if (__indexg < 733.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 732);
							return;
						}
						if (__indexg < 734.0f)
						{
							QCPP_RETURNG (g::vr_agrf_hist + 733);
							return;
						}
					}
					if (__indexg < 735.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 734);
						return;
					}
					if (__indexg < 736.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 735);
						return;
					}
					if (__indexg < 737.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 736);
						return;
					}
				}
				if (__indexg < 741.0f)
				{
					if (__indexg < 738.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 737);
						return;
					}
					if (__indexg < 739.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 738);
						return;
					}
					if (__indexg < 740.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 739);
						return;
					}
				}
				if (__indexg < 741.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 740);
					return;
				}
				if (__indexg < 742.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 741);
					return;
				}
				if (__indexg < 743.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 742);
					return;
				}
			}
			if (__indexg < 750.0f)
			{
				if (__indexg < 747.0f)
				{
					if (__indexg < 744.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 743);
						return;
					}
					if (__indexg < 745.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 744);
						return;
					}
					if (__indexg < 746.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 745);
						return;
					}
				}
				if (__indexg < 747.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 746);
					return;
				}
				if (__indexg < 748.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 747);
					return;
				}
				if (__indexg < 749.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 748);
					return;
				}
			}
			if (__indexg < 753.0f)
			{
				if (__indexg < 750.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 749);
					return;
				}
				if (__indexg < 751.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 750);
					return;
				}
				if (__indexg < 752.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 751);
					return;
				}
			}
			if (__indexg < 753.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 752);
				return;
			}
			if (__indexg < 754.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 753);
				return;
			}
			if (__indexg < 755.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 754);
				return;
			}
		}
		if (__indexg < 768.0f)
		{
			if (__indexg < 762.0f)
			{
				if (__indexg < 759.0f)
				{
					if (__indexg < 756.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 755);
						return;
					}
					if (__indexg < 757.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 756);
						return;
					}
					if (__indexg < 758.0f)
					{
						QCPP_RETURNG (g::vr_agrf_hist + 757);
						return;
					}
				}
				if (__indexg < 759.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 758);
					return;
				}
				if (__indexg < 760.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 759);
					return;
				}
				if (__indexg < 761.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 760);
					return;
				}
			}
			if (__indexg < 765.0f)
			{
				if (__indexg < 762.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 761);
					return;
				}
				if (__indexg < 763.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 762);
					return;
				}
				if (__indexg < 764.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 763);
					return;
				}
			}
			if (__indexg < 765.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 764);
				return;
			}
			if (__indexg < 766.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 765);
				return;
			}
			if (__indexg < 767.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 766);
				return;
			}
		}
		if (__indexg < 774.0f)
		{
			if (__indexg < 771.0f)
			{
				if (__indexg < 768.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 767);
					return;
				}
				if (__indexg < 769.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 768);
					return;
				}
				if (__indexg < 770.0f)
				{
					QCPP_RETURNG (g::vr_agrf_hist + 769);
					return;
				}
			}
			if (__indexg < 771.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 770);
				return;
			}
			if (__indexg < 772.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 771);
				return;
			}
			if (__indexg < 773.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 772);
				return;
			}
		}
		if (__indexg < 777.0f)
		{
			if (__indexg < 774.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 773);
				return;
			}
			if (__indexg < 775.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 774);
				return;
			}
			if (__indexg < 776.0f)
			{
				QCPP_RETURNG (g::vr_agrf_hist + 775);
				return;
			}
		}
		if (__indexg < 777.0f)
		{
			QCPP_RETURNG (g::vr_agrf_hist + 776);
			return;
		}
		if (__indexg < 778.0f)
		{
			QCPP_RETURNG (g::vr_agrf_hist + 777);
			return;
		}
		if (__indexg < 779.0f)
		{
			QCPP_RETURNG (g::vr_agrf_hist + 778);
			return;
		}
		if (__indexg < 780.0f)
		{
			QCPP_RETURNG (g::vr_agrf_hist + 779);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 780.0f));
	QCPP_RETURNG (g::vr_agrf_hist + 779);
	return;
}


// vr_armedgrunt_ragfire_test.qc:57
float VR_AGRF_Firing ()
{
	const FnFrame frame (fnum::VR_AGRF_Firing);
	// float() VR_AGRF_Firing = { return VR_AGRF_GUNS * (VR_AGRF_POSES - 1) * VR_AGRF_ROUNDS + VR_AGRF_GUNS; };
	return 27.0f;
}

// vr_armedgrunt_ragfire_test.qc:58
float VR_AGRF_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Count);
	float ternary;
	// float() VR_AGRF_Count = { return vr_agrf_mode ? 6 : VR_AGRF_Firing() + 2; };
	if (G->vr_agrf_mode != 0.0f)
	{
		ternary = 6.0f;
		return ternary;
	}
	ternary = qc::VR_AGRF_Firing () + 2.0f;
	return ternary;
}

// vr_armedgrunt_ragfire_test.qc:61
float VR_AGRF_C_ ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_C);
	float k, ternary, ternary_77501, t0;
	// if(!vr_agrf_mode)
	if (!QI (G->vr_agrf_mode))
	{
		// return vr_agrf_case;
		return G->vr_agrf_case;
	}
	// float k = vr_agrf_case - 3 * floor(vr_agrf_case / 3);
	t0 = 3.0f * qbi::floor (G->vr_agrf_case / 3.0f);
	k = G->vr_agrf_case - t0;
	// return k == 0 ? 0 : (k == 1 ? 6 : 9);
	if (k == 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77501 = 6.0f;
	}
	else
	{
		ternary_77501 = 9.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_ragfire_test.qc:72
float VR_AGRF_Gun (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Gun);
	float n;
	// float n = VR_AGRF_Firing();
	n = qc::VR_AGRF_Firing ();
	// if(c >= n)
	if (c >= n)
	{
		// return 3 + (c - n);
		return 3.0f + (c - n);
	}
	// return c - VR_AGRF_GUNS * floor(c / VR_AGRF_GUNS);
	return c - (G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * qbi::floor (c / G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
}

// vr_armedgrunt_ragfire_test.qc:81
float VR_AGRF_Pose (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Pose);
	float topples, k, t0;
	// float topples = VR_AGRF_GUNS * (VR_AGRF_POSES - 1) * VR_AGRF_ROUNDS;
	topples = 24.0f;
	// if(c >= VR_AGRF_Firing())
	t0 = c >= qc::VR_AGRF_Firing ();
	if (QI (t0))
	{
		// return 0;
		return 0.0f;
	}
	// if(c >= topples)
	if (c >= topples)
	{
		// return 4;
		return 4.0f;
	}
	// float k = floor(c / VR_AGRF_GUNS);
	k = qbi::floor (c / G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// return k - (VR_AGRF_POSES - 1) * floor(k / (VR_AGRF_POSES - 1));
	t0 = 4.0f * qbi::floor (k / 4.0f);
	return k - t0;
}

// vr_armedgrunt_ragfire_test.qc:95
float VR_AGRF_Round (float c)
{
	const FnFrame frame (fnum::VR_AGRF_Round);
	float ternary, t0;
	// return c < VR_AGRF_GUNS * (VR_AGRF_POSES - 1) * VR_AGRF_ROUNDS ? floor(c / (VR_AGRF_GUNS * (VR_AGRF_POSES - 1))) : 0;
	if (c < 24.0f)
	{
		t0 = qbi::floor (c / 12.0f);
		ternary = t0;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_armedgrunt_ragfire_test.qc:99
float VR_AGRF_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGRF_Wid);
	float gun;
	// float gun = VR_AGRF_Gun(c);
	gun = qc::VR_AGRF_Gun (c);
	// if(gun == 1 || gun == 2) { return WID_NAILPISTOL; } // (a long gun lying muzzle down is held back: RAGFIRE.md, "Results")
	if ((gun == 1.0f) || (gun == 2.0f))
	{
		return 29.0f;
	}
	// if(gun == 3) { return WID_ROCKET_LAUNCHER; }
	if (gun == 3.0f)
	{
		return 10.0f;
	}
	// return WID_REVOLVER;
	return 31.0f;
}

// vr_armedgrunt_ragfire_test.qc:105
float VR_AGRF_Kind (float c)
{
	const FnFrame frame (fnum::VR_AGRF_Kind);
	float ternary;
	bool t0;
	// float(float c) VR_AGRF_Kind = { return VR_AGRF_Gun(c) == 1 ? 1 : 0; };
	t0 = qc::VR_AGRF_Gun (c) == 1.0f;
	if (t0)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_armedgrunt_ragfire_test.qc:106
float VR_AGRF_Fires (float c)
{
	const FnFrame frame (fnum::VR_AGRF_Fires);
	float t0;
	// float(float c) VR_AGRF_Fires = { return VR_AGRF_Gun(c) <= 2; }; // (3: an excluded gun; 4: the setting off)
	t0 = qc::VR_AGRF_Gun (c) <= 2.0f;
	return t0;
}

// vr_armedgrunt_ragfire_test.qc:108
Str VR_AGRF_PoseName (float pose)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_PoseName);
	// if(pose == 0) { return "back"; }
	if (pose == 0.0f)
	{
		return qstr::back;
	}
	// if(pose == 1) { return "front"; }
	if (pose == 1.0f)
	{
		return qstr::front;
	}
	// if(pose == 2) { return "left side"; }
	if (pose == 2.0f)
	{
		return qstr::left_side;
	}
	// if(pose == 3) { return "right side"; }
	if (pose == 3.0f)
	{
		return qstr::right_side;
	}
	// return "staggering";
	return qstr::staggering;
}

// vr_armedgrunt_ragfire_test.qc:116
Str VR_AGRF_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Name);
	float gun, t0;
	int g_, ternary, ternary_77503, ternary_77504;
	bool t1;
	// float gun = VR_AGRF_Gun(c);
	gun = qc::VR_AGRF_Gun (c);
	// if(gun == 3) { return "grunt rocket launcher (never)"; }
	if (gun == 3.0f)
	{
		return qstr::grunt_rocket_launcher_never;
	}
	// if(gun == 4) { return "grunt revolver, setting off (never)"; }
	if (gun == 4.0f)
	{
		return qstr::grunt_revolver_setting_off_never;
	}
	// string g = gun == 0 ? "grunt revolver" : gun == 1 ? "enforcer nail pistol" : "grunt nail pistol";
	if (gun == 0.0f)
	{
		ternary = qstr::grunt_revolver.id ();
	}
	else
	{
		if (gun == 1.0f)
		{
			ternary_77503 = qstr::enforcer_nail_pistol.id ();
		}
		else
		{
			ternary_77503 = qstr::grunt_nail_pistol.id ();
		}
		ternary = ternary_77503;
	}
	g_ = ternary;
	// return sprintf("%s, %s%s", g, VR_AGRF_PoseName(VR_AGRF_Pose(c)), VR_AGRF_Round(c) ? ", round 2" : "");
	t0 = qc::VR_AGRF_PoseName (qc::VR_AGRF_Pose (c)).bits ();
	t1 = qc::VR_AGRF_Round (c) != 0.0f;
	if (t1)
	{
		ternary_77504 = qstr::round_2.id ();
	}
	else
	{
		ternary_77504 = qstr::empty.id ();
	}
	return bi::sprintf (qstr::s_s_s, g_, t0, ternary_77504);
}

// vr_armedgrunt_ragfire_test.qc:125
void VR_AGRF_Clear (float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Clear);
	float i;
	// float i = 0;
	i = 0.0f;
	// while(i < VR_AGRF_BINS)
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_MELEE_TIPJUMP_))
			break;
		// vr_agrf_hist[base + i] = 0;
		qc::ArraySet_vr_agrf_hist (base + i, 0.0f);
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// };
}

// vr_armedgrunt_ragfire_test.qc:134
void VR_AGRF_Add (float base, float ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Add);
	float b, t0, t1;
	// float b = min(VR_AGRF_BINS - 1, floor(max(0, ang) / VR_AGRF_BIN));
	F (OFS_RETURN) = qbi::max_ (0.0f, ang);
	F (OFS_RETURN) = qbi::floor (F (OFS_RETURN) / G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	b = qbi::min_ (59.0f, F (OFS_RETURN));
	// vr_agrf_hist[base + b] = vr_agrf_hist[base + b] + 1;
	t0 = base + b;
	t1 = (qc::ArrayGet_vr_agrf_hist (base + b), F (OFS_RETURN)) + 1.0f;
	qc::ArraySet_vr_agrf_hist (t0, t1);
	// };
}

// vr_armedgrunt_ragfire_test.qc:139
float VR_AGRF_Total (float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Total);
	float i, n;
	// float i = 0;
	i = 0.0f;
	// float n = 0;
	n = 0.0f;
	// while(i < VR_AGRF_BINS)
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_MELEE_TIPJUMP_))
			break;
		// n = n + vr_agrf_hist[base + i];
		n = n + (qc::ArrayGet_vr_agrf_hist (base + i), F (OFS_RETURN));
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// return n;
	return n;
}

// vr_armedgrunt_ragfire_test.qc:151
float VR_AGRF_Quantile (float base, float q)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Quantile);
	float n, i, sum;
	// float n = VR_AGRF_Total(base);
	n = qc::VR_AGRF_Total (base);
	// if(n <= 0)
	if (n <= 0.0f)
	{
		// return -1;
		return -1.0f;
	}
	// float i = 0;
	i = 0.0f;
	// float sum = 0;
	sum = 0.0f;
	// while(i < VR_AGRF_BINS)
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_MELEE_TIPJUMP_))
			break;
		// sum = sum + vr_agrf_hist[base + i];
		sum = sum + (qc::ArrayGet_vr_agrf_hist (base + i), F (OFS_RETURN));
		// if(sum >= q * n)
		if (sum >= (q * n))
		{
			// return (i + 0.5) * VR_AGRF_BIN;
			return (i + 0.5f) * G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// return (VR_AGRF_BINS - 0.5) * VR_AGRF_BIN;
	return 178.5f;
}

// vr_armedgrunt_ragfire_test.qc:174
float VR_AGRF_FaceAngle (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_FaceAngle);
	float head, c, t0;
	glm::vec3 o, f, to, v0;
	// float head = ragdolllimbs(g, 3);
	head = bi::ragdolllimbs (g_, 3.0f);
	// if(head < 0 || !isragdoll(g))
	if (head < 0.0f || !bi::isragdoll (g_))
	{
		// return -1;
		return -1.0f;
	}
	// vector o = ragdollpoint(g, head, '0 0 0', 1);
	o = bi::ragdollpoint (g_, head, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
	// vector f = normalize(ragdollpoint(g, head, '10 0 0', 1) - o);
	f = qbi::normalize (bi::ragdollpoint (g_, head, glm::vec3 (10.0f, 0.0f, 0.0f), 1.0f) - o);
	// vector to = normalize(p.origin + p.view_ofs - ragdollpoint(g, head, '0 0 0', 2));
	v0 = E (p)->origin + E (p)->view_ofs;
	to = qbi::normalize (v0 - bi::ragdollpoint (g_, head, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f));
	// float c = f * to;
	c = qdot (f, to);
	// return atan2(vlen(to - f * c), c) * 57.29578;
	t0 = bi::atan2 (qbi::vlen (to - (f * c)), c) * 57.2957802f;
	return t0;
}

// vr_armedgrunt_ragfire_test.qc:188
void VR_AGRF_Summary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Summary);
	float pose, all, base, fb, fm, i, s, shotBase, per10, ternary, sm, s90, cone, t0, t1, t2;
	int fl;
	// float pose = 0;
	pose = 0.0f;
	// float all = 0;
	all = 0.0f;
	// while(pose < VR_AGRF_POSES)
	for (;;)
	{
		frame.loop ();
		if (!(pose < G->AID_LAVA_NAILS_))
			break;
		// float base = VR_AGRF_BINS * (1 + pose);
		base = G->VR_MELEE_TIPJUMP_ * (1.0f + pose);
		// all = all + VR_AGRF_Total(base);
		all = all + qc::VR_AGRF_Total (base);
		// VR_AGRF_PoseName(pose), VR_AGRF_Quantile(base, 0.5), VR_AGRF_Quantile(base, 0.9), VR_AGRF_Total(base)));
		I (OFS_RETURN) = qc::VR_AGRF_PoseName (pose).id ();
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGRF_Quantile (base, 0.5f);
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGRF_Quantile (base, 0.899999976f);
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGRF_Total (base);
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::ragfire_summary_s_gun_angle_off, t0, t1, t2, F (OFS_RETURN)).bits ())));
		// float fb = VR_AGRF_BINS * (VR_AGRF_FACE + 1 + pose);
		fb = G->VR_MELEE_TIPJUMP_ * (8.0f + pose);
		// float fm = VR_AGRF_Quantile(fb, 0.5);
		fm = qc::VR_AGRF_Quantile (fb, 0.5f);
		// VR_AGRF_PoseName(pose), fm, VR_AGRF_Quantile(fb, 0.9), VR_AGRF_Total(fb));
		I (OFS_RETURN) = qc::VR_AGRF_PoseName (pose).id ();
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGRF_Quantile (fb, 0.899999976f);
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGRF_Total (fb);
		fl = bi::sprintf (qstr::ragfire_summary_s_face_angle_off, t0, fm, t1, F (OFS_RETURN)).id ();
		// if((pose == 0 || pose == 2 || pose == 3) && cvar_hget(cvarh_vr_agrunt_ragfire_head) > 0)
		t0 = (pose == 0.0f) || (pose == 2.0f);
		t1 = pose == 3.0f;
		t0 = t0 || t1;
		if (QI (t0))
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_head) > 0.0f;
		}
		if (t0 && t1)
		{
			// VR_AGT_Check(sprintf("%s; median within %g", fl, VR_AGRF_FACE_MEDIAN), fm >= 0 && fm <= VR_AGRF_FACE_MEDIAN);
			bi::sprintf (qstr::s_median_within_g, fl, G->MG3_DEMON_DEATH1_);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((fm >= 0.0f) && (fm <= G->MG3_DEMON_DEATH1_)));
			// else
			// VR_Test_Print(strcat(fl, "\n"));
		}
		else
		{
			qc::VR_Test_Print (Str (QI (bi::strcat (Str (fl), qstr::nl).bits ())));
			// pose = pose + 1;
		}
		pose = pose + 1.0f;
	}
	// }
	// float i = 0;
	i = 0.0f;
	// while(i < VR_AGRF_BINS)
	for (;;)
	{
		frame.loop ();
		if (!(i < G->VR_MELEE_TIPJUMP_))
			break;
		// float s = 0;
		s = 0.0f;
		// pose = 0;
		pose = 0.0f;
		// while(pose < VR_AGRF_POSES)
		for (;;)
		{
			frame.loop ();
			if (!(pose < G->AID_LAVA_NAILS_))
				break;
			// s = s + vr_agrf_hist[VR_AGRF_BINS * (1 + pose) + i];
			s = s + (qc::ArrayGet_vr_agrf_hist ((G->VR_MELEE_TIPJUMP_ * (1.0f + pose)) + i), F (OFS_RETURN));
			// pose = pose + 1;
			pose = pose + 1.0f;
		}
		// }
		// vr_agrf_hist[i] = s;
		qc::ArraySet_vr_agrf_hist (i, s);
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// float shotBase = VR_AGRF_BINS * 6;
	shotBase = 360.0f;
	// float per10 = vr_agrf_downtime > 0 ? 10 * vr_agrf_shots / vr_agrf_downtime : 0;
	if (G->vr_agrf_downtime > 0.0f)
	{
		ternary = (10.0f * G->vr_agrf_shots) / G->vr_agrf_downtime;
	}
	else
	{
		ternary = 0.0f;
	}
	per10 = ternary;
	// VR_AGRF_Quantile(0, 0.5), VR_AGRF_Quantile(0, 0.9), all, vr_agrf_shots, vr_agrf_downtime, per10));
	F (OFS_RETURN) = qc::VR_AGRF_Quantile (0.0f, 0.5f);
	t0 = F (OFS_RETURN);
	F (OFS_RETURN) = qc::VR_AGRF_Quantile (0.0f, 0.899999976f);
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::ragfire_summary_all_gun_angle_off, t0, F (OFS_RETURN), all, G->vr_agrf_shots, G->vr_agrf_downtime, per10)
	        .bits ())));
	// float sm = VR_AGRF_Quantile(shotBase, 0.5);
	sm = qc::VR_AGRF_Quantile (shotBase, 0.5f);
	// float s90 = VR_AGRF_Quantile(shotBase, 0.9);
	s90 = qc::VR_AGRF_Quantile (shotBase, 0.899999976f);
	// float cone = cvar_hget(cvarh_vr_agrunt_ragfire_cone);
	cone = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire_cone);
	// (The shots' median within 0.6 of the cone, no longer VR_AGRF_SHOT_MEDIAN's fixed 18: that was half of the cone's
	// old 35. His promoted vr_agrunt_ragfire_cone 37.5 and ragrate's vr_agrunt_ragfire_rate 1 (more shots, each one let go
	// anywhere in the wider cone) put it at 20, 66 shots; testfix1. 0.6 of 37.5: 22.5.)
	// float shotMedian = cone * 0.6;
	const float shotMedian = cone * 0.6f;
	// sm, s90, VR_AGRF_Total(shotBase), shotMedian, cone), sm >= 0 && sm <= shotMedian);
	F (OFS_RETURN) = qc::VR_AGRF_Total (shotBase);
	bi::sprintf (qstr::ragfire_summary_shots_drawn_gun_angle, sm, s90, F (OFS_RETURN), shotMedian, cone);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((sm >= 0.0f) && (sm <= shotMedian)));
	// };
}

// vr_armedgrunt_ragfire_test.qc:239
void VR_AGRF_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRF_Frame);
	float b, ternary, ternary_77505, pose, fires, yaw, ternary_77510, ternary_77511, ternary_77512, ternary_77513, t,
	    lying, shots, ok, fb, t0, t2;
	int ternary_77519 = I (77519); // (read before written on a path: the VM's slot)
	int p, g_, ternary_77503, ternary_77504, name, why, angs, ternary_77522, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// p.flags = p.flags | FL_GODMODE;
	t1 = QCPP_ADDRESS (p, fld::flags, 739577);
	QCPP_STOREP (t1, QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agrf_case == 0)
		if (G->vr_agrf_case == 0.0f)
		{
			// vr_agrf_home = p.origin;
			G->vr_agrf_home = E (p)->origin;
			// vr_agrf_on0 = cvar_hget(cvarh_vr_agrunt_ragfire);
			G->vr_agrf_on0 = qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire);
			// vr_agrf_keep0 = cvar_hget(cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agrf_keep0 = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			// vr_agrf_tmin0 = cvar_hget(cvarh_vr_knockdown_time_min);
			G->vr_agrf_tmin0 = qbi::cvar_hget (G->cvarh_vr_knockdown_time_min);
			// vr_agrf_tmax0 = cvar_hget(cvarh_vr_knockdown_time_max);
			G->vr_agrf_tmax0 = qbi::cvar_hget (G->cvarh_vr_knockdown_time_max);
			// cvar_set("vr_agrunt_fall_keep_impact", "100");
			bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, qstr::n100);
			// (ragfire2 night: this test is the light guns' rule, its rocket launcher never firing: vr_agrunt_ragfire_guns 0;
			// test 248 covers every gun, vr_armedgrunt_ragaim_test.cpp)
			ragfireGuns0 = ragfireSetGuns (0.0f);
			// cvar_set("vr_knockdown_time_min", "6");
			bi::cvar_set (qstr::vr_knockdown_time_min, qstr::n6);
			// cvar_set("vr_knockdown_time_max", "6");
			bi::cvar_set (qstr::vr_knockdown_time_max, qstr::n6);
			// float b = 0;
			b = 0.0f;
			// while(b < 13)
			for (;;)
			{
				frame.loop ();
				if (!(b < 13.0f))
					break;
				// VR_AGRF_Clear(VR_AGRF_BINS * b);
				qc::VR_AGRF_Clear (G->VR_MELEE_TIPJUMP_ * b);
				// b = b + 1;
				b = b + 1.0f;
			}
			// }
			// vr_agrf_downtime = 0;
			G->vr_agrf_downtime = 0.0f;
			// vr_agrf_shots = 0;
			G->vr_agrf_shots = 0.0f;
			// vr_agrf_case = vr_agrf_mode ? 0 : max(0, floor(cvar_hget(cvarh_vr_agrunt_test_from))); // (one pose to look at: the strip, debugging)
			if (G->vr_agrf_mode != 0.0f)
			{
				ternary = 0.0f;
			}
			else
			{
				ternary = qbi::max_ (0.0f, qbi::floor (qbi::cvar_hget (G->cvarh_vr_agrunt_test_from)));
			}
			G->vr_agrf_case = ternary;
			// localcmd("vr_raggoals_stats reset\n"); // (the goals' and the old drives' measures: RAGDOLL_GOALS.md)
			bi::localcmd (qstr::vr_raggoals_stats_reset_nl);
		}
		// if(vr_agrf_case >= VR_AGRF_Count())
		F (OFS_RETURN) = qc::VR_AGRF_Count ();
		if (G->vr_agrf_case >= F (OFS_RETURN))
		{
			// if(vr_agrf_mode)
			if (G->vr_agrf_mode != 0.0f)
			{
				// localcmd("vr_raggoals_stats\nvr_raggoals_check\n");
				bi::localcmd (qstr::vr_raggoals_stats_nl_vr_raggoals);
				// else
				// VR_AGRF_Summary();
			}
			else
			{
				qc::VR_AGRF_Summary ();
				// localcmd("vr_raggoals_stats\n");
				bi::localcmd (qstr::vr_raggoals_stats_nl);
				// localcmd("tune vr_raggoals_overlap 0\n");
			}
			bi::localcmd (qstr::tune_vr_raggoals_overlap_0_nl);
			// cvar_set("vr_agrunt_ragfire", ftos(vr_agrf_on0));
			bi::cvar_set (qstr::vr_agrunt_ragfire, Str (QI (bi::ftos (G->vr_agrf_on0).bits ())));
			ragfireSetGuns (ragfireGuns0);
			// cvar_set("vr_agrunt_fall_keep_impact", ftos(vr_agrf_keep0));
			bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, Str (QI (bi::ftos (G->vr_agrf_keep0).bits ())));
			// cvar_set("vr_knockdown_time_min", ftos(vr_agrf_tmin0));
			bi::cvar_set (qstr::vr_knockdown_time_min, Str (QI (bi::ftos (G->vr_agrf_tmin0).bits ())));
			// cvar_set("vr_knockdown_time_max", ftos(vr_agrf_tmax0));
			bi::cvar_set (qstr::vr_knockdown_time_max, Str (QI (bi::ftos (G->vr_agrf_tmax0).bits ())));
			// cvar_set("vr_agrunt_test_kind", "0");
			bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
			// p.flags = p.flags - (p.flags & (FL_NOTARGET | FL_GODMODE));
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)192.0f);
			Ent (p).set (&qfields::flags, t0);
			// vr_agrf_case = 0;
			G->vr_agrf_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// localcmd((vr_agrf_mode && vr_agrf_case >= 3) ? "tune vr_raggoals_overlap 1\n" : "tune vr_raggoals_overlap 0\n"); // (a tunable: set by `tune`)
		if (G->vr_agrf_mode && (G->vr_agrf_case >= 3.0f))
		{
			ternary_77503 = qstr::tune_vr_raggoals_overlap_1_nl.id ();
		}
		else
		{
			ternary_77503 = qstr::tune_vr_raggoals_overlap_0_nl.id ();
		}
		bi::localcmd (Str (ternary_77503));
		// cvar_set("vr_agrunt_ragfire", VR_AGRF_Gun(VR_AGRF_C()) == 4 ? "0" : "1");
		t0 = qc::VR_AGRF_Gun (qc::VR_AGRF_C_ ()) == 4.0f;
		if (QI (t0))
		{
			ternary_77504 = qstr::n0.id ();
		}
		else
		{
			ternary_77504 = qstr::n1.id ();
		}
		bi::cvar_set (qstr::vr_agrunt_ragfire, Str (ternary_77504));
		// cvar_set("vr_agrunt_test_kind", ftos(VR_AGRF_Kind(VR_AGRF_C())));
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (qc::VR_AGRF_Kind (qc::VR_AGRF_C_ ())).bits ())));
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// setorigin(p, vr_agrf_home);
		bi::setorigin (Ent (p), G->vr_agrf_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(VR_AGRF_Wid(VR_AGRF_C()), VR_AGRF_Round(VR_AGRF_C()) ? 120 : 80);
		t0 = qc::VR_AGRF_Wid (qc::VR_AGRF_C_ ());
		t1 = QI (qc::VR_AGRF_Round (qc::VR_AGRF_C_ ()) != 0.0f);
		if (t1)
		{
			ternary_77505 = 120.0f;
		}
		else
		{
			ternary_77505 = 80.0f;
		}
		I (OFS_RETURN) = qc::VR_AGT_Spawn (t0, ternary_77505).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// g.health = 400; // (a landing's impact damage never kills it)
		Ent (g_).set (&qfields::health, 400.0f);
		// VR_AGRF_Clear(0);
		qc::VR_AGRF_Clear (0.0f);
		// VR_AGRF_Clear(VR_AGRF_BINS * VR_AGRF_FACE);
		qc::VR_AGRF_Clear (420.0f);
		// vr_agrf_t0 = time;
		G->vr_agrf_t0 = G->time;
		buried = longest = 0.f;
		handPeak = gunPeak = -1.f;
		// vr_agrf_down = 0;
		G->vr_agrf_down = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// string name = VR_AGRF_Name(VR_AGRF_C());
	name = qc::VR_AGRF_Name (qc::VR_AGRF_C_ ()).id ();
	// float pose = VR_AGRF_Pose(VR_AGRF_C());
	pose = qc::VR_AGRF_Pose (qc::VR_AGRF_C_ ());
	// float fires = VR_AGRF_Fires(VR_AGRF_C());
	fires = qc::VR_AGRF_Fires (qc::VR_AGRF_C_ ());
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agrf_t0 + 0.3)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t1 = QI (G->time < (G->vr_agrf_t0 + 0.300000012f));
		}
		if (t0 || QF (t1))
		{
			// return; // (its arms posed and sent first)
			return;
		}
		// float yaw = g.angles_y + (pose == 0 ? 180 : pose == 2 ? 90 : pose == 3 ? -90 : 0);
		t0 = E (g_)->angles.y;
		if (pose == 0.0f)
		{
			ternary_77510 = 180.0f;
		}
		else
		{
			if (pose == 2.0f)
			{
				ternary_77511 = 90.0f;
			}
			else
			{
				if (pose == 3.0f)
				{
					ternary_77512 = -90.0f;
				}
				else
				{
					ternary_77512 = 0.0f;
				}
				ternary_77511 = ternary_77512;
			}
			ternary_77510 = ternary_77511;
		}
		yaw = t0 + ternary_77510;
		// yaw = yaw + (VR_AGRF_Round(VR_AGRF_C()) ? 25 : 0);
		t0 = qc::VR_AGRF_Round (qc::VR_AGRF_C_ ()) != 0.0f;
		if (QI (t0))
		{
			ternary_77513 = 25.0f;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		yaw = yaw + ternary_77513;
		// makevectors('0 1 0' * yaw);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
		// if(pose == 4)
		if (pose == 4.0f)
		{
			// makevectors('0 1 0' * (g.angles_y + 180));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (g_)->angles.y + 180.0f));
			// if(!VR_Knockdown_Stagger(g, v_forward, 1, 0.3))
			t0 = qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward, 1.0f, 0.300000012f);
			if (!QI (t0))
			{
				// VR_Knockdown_Start(g);
				qc::VR_Knockdown_Start (Ent (g_));
				// ragdollshovetopple(g, v_forward, 1, FALSE, 40);
				bi::ragdollshovetopple (Ent (g_), G->v_forward, 1.0f, G->cVR_OffHand, 40.0f);
			}
			// else
			// VR_Knockdown_Start(g);
		}
		else
		{
			qc::VR_Knockdown_Start (Ent (g_));
			// ragdollshovetopple(g, v_forward, 1, FALSE, 40);
			bi::ragdollshovetopple (Ent (g_), G->v_forward, 1.0f, G->cVR_OffHand, 40.0f);
			// g.enemy = p; // (it knows where you are: its AI asleep while it lies, its gun not)
		}
		Ent (g_).set (&qfields::enemy, Ent (p));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// g.vr_ag_rf_shots = 0;
		Ent (g_).set (&qfields::vr_ag_rf_shots, 0.0f);
		// vr_agrf_asked0 = vr_ag_rf_asked;
		G->vr_agrf_asked0 = G->vr_ag_rf_asked;
		// vr_agrf_blocked0 = vr_ag_rf_blocked;
		G->vr_agrf_blocked0 = G->vr_ag_rf_blocked;
		// vr_agrf_shots0 = vr_ag_rf_fired;
		G->vr_agrf_shots0 = G->vr_ag_rf_fired;
		// vr_agrf_t0 = time;
		G->vr_agrf_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float t = time - vr_agrf_t0;
	t = G->time - G->vr_agrf_t0;
	// float lying = (g.vr_knockdown == 1 && isragdoll(g) && !g.vr_kd_rise);
	t0 = E (g_)->vr_knockdown == 1.0f;
	if (QI (t0))
	{
		bi::isragdoll (Ent (g_));
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = QI (!E (g_)->vr_kd_rise);
	}
	lying = t0 && QF (t1);
	// if(lying)
	if (lying != 0.0f)
	{
		if (qc::VR_AGRF_Gun (qc::VR_AGRF_C_ ()) == 2.f)
		{
			float hand = 0.f, gun = 0.f;
			qvr::box3d::ragdollGripDepth (NUM_FOR_EDICT (Ent (g_).ed ()), hand, gun);
			handPeak = qbi::max_ (handPeak, hand);
			gunPeak = qbi::max_ (gunPeak, gun);
			buried = hand > 1.f || gun > 1.f ? buried + G->frametime : 0.f;
			longest = qbi::max_ (longest, buried);
		}
		// vr_agrf_down = 1;
		G->vr_agrf_down = 1.0f;
		// if(fires)
		if (fires != 0.0f)
		{
			// vr_agrf_downtime = vr_agrf_downtime + frametime;
			G->vr_agrf_downtime = G->vr_agrf_downtime + G->frametime;
			// if(t > 0.5 && vr_ag_rf_ang_at > time - 0.05)
			t0 = t > 0.5f;
			if (QI (t0))
			{
				t1 = QI (G->vr_ag_rf_ang_at > (G->time - 0.0500000007f));
			}
			if (t0 && QF (t1))
			{
				// VR_AGRF_Add(0, vr_ag_rf_ang);
				qc::VR_AGRF_Add (0.0f, G->vr_ag_rf_ang);
				// VR_AGRF_Add(VR_AGRF_BINS * (1 + pose), vr_ag_rf_ang);
				qc::VR_AGRF_Add (G->VR_MELEE_TIPJUMP_ * (1.0f + pose), G->vr_ag_rf_ang);
				// vr_agrf_face = VR_AGRF_FaceAngle(g, p);
				G->vr_agrf_face = qc::VR_AGRF_FaceAngle (Ent (g_), Ent (p));
				// if(vr_agrf_face >= 0)
				if (G->vr_agrf_face >= 0.0f)
				{
					// VR_AGRF_Add(VR_AGRF_BINS * VR_AGRF_FACE, vr_agrf_face);
					qc::VR_AGRF_Add (420.0f, G->vr_agrf_face);
					// VR_AGRF_Add(VR_AGRF_BINS * (VR_AGRF_FACE + 1 + pose), vr_agrf_face);
					qc::VR_AGRF_Add (G->VR_MELEE_TIPJUMP_ * (8.0f + pose), G->vr_agrf_face);
				}
				// float shots = g.vr_ag_rf_shots;
			}
		}
	}
	shots = E (g_)->vr_ag_rf_shots;
	// if(fires && vr_ag_rf_fired > vr_agrf_shots0)
	if (fires && (G->vr_ag_rf_fired > G->vr_agrf_shots0))
	{
		// VR_AGRF_Add(VR_AGRF_BINS * 6, vr_ag_rf_shot_ang); // (one shot a frame at most: its interval)
		qc::VR_AGRF_Add (360.0f, G->vr_ag_rf_shot_ang);
		// vr_agrf_shots = vr_agrf_shots + (vr_ag_rf_fired - vr_agrf_shots0);
		G->vr_agrf_shots = G->vr_agrf_shots + (G->vr_ag_rf_fired - G->vr_agrf_shots0);
		// vr_agrf_shots0 = vr_ag_rf_fired;
		G->vr_agrf_shots0 = G->vr_ag_rf_fired;
	}
	// string why = "";
	why = qstr::empty.id ();
	// if(!g.vr_ag_prop)
	if (!E (g_)->vr_ag_prop)
	{
		// why = "it dropped its weapon";
		why = qstr::it_dropped_its_weapon.id ();
		// else if(!vr_agrf_down && t > 1)
	}
	else if ((!G->vr_agrf_down) && (t > 1.0f))
	{
		// why = "never became a ragdoll";
		why = qstr::never_became_a_ragdoll.id ();
	}
	// if(why == "")
	if (QCPP_SEQ (why, qstr::empty))
	{
		// if(vr_agrf_down && !lying)
		if (G->vr_agrf_down && (!lying))
		{
			// why = "ok"; // (getting up, or its stagger over: its time down over)
			why = qstr::ok.id ();
			// else if(t > 9)
		}
		else if (t > 9.0f)
		{
			// why = "timed out (still down 9 s on)";
			why = qstr::timed_out_still_down_9_s.id ();
			// else
			// return;
		}
		else
		{
			return;
			// float ok = (why == "ok" && (!fires ? shots == 0 : pose != 0 || shots >= 1));
		}
	}
	t0 = QCPP_SEQ (why, qstr::ok);
	if (QI (t0))
	{
		if (!QI (fires))
		{
			ternary_77519 = QI (shots == 0.0f);
		}
		else
		{
			ternary_77519 = QI ((pose != 0.0f) || (shots >= 1.0f));
		}
	}
	ok = t0 && QF (ternary_77519);
	if (qc::VR_AGRF_Gun (qc::VR_AGRF_C_ ()) == 2.f)
	{
		Con_Printf ("ragfire depth pose %.0f: hand %.2f gun %.2f units, >1 for %.3f s (max 0.25)\n",
		            pose,
		            handPeak,
		            gunPeak,
		            longest);
		if (handPeak < 0.f || gunPeak < 0.f || longest > 0.25f)
			ok = 0.f;
	}
	// float fb = VR_AGRF_BINS * VR_AGRF_FACE;
	fb = 420.0f;
	// string angs = sprintf("gun angle median %.0f, p90 %.0f deg, face %.0f / %.0f", VR_AGRF_Quantile(0, 0.5),
	// VR_AGRF_Quantile(0, 0.9), VR_AGRF_Quantile(fb, 0.5), VR_AGRF_Quantile(fb, 0.9));
	t0 = qc::VR_AGRF_Quantile (0.0f, 0.5f);
	t1 = QI (qc::VR_AGRF_Quantile (0.0f, 0.899999976f));
	t2 = qc::VR_AGRF_Quantile (fb, 0.5f);
	F (OFS_RETURN) = qc::VR_AGRF_Quantile (fb, 0.899999976f);
	angs = bi::sprintf (qstr::gun_angle_median_0f_p90_0f, t0, t1, t2, F (OFS_RETURN)).id ();
	// name, shots, t, vr_ag_rf_asked - vr_agrf_asked0, vr_ag_rf_blocked - vr_agrf_blocked0, angs,
	t0 = G->vr_ag_rf_asked - G->vr_agrf_asked0;
	t1 = QI (G->vr_ag_rf_blocked - G->vr_agrf_blocked0);
	// why == "ok" ? "" : strcat(": ", why)), ok);
	if (QCPP_SEQ (why, qstr::ok))
	{
		ternary_77522 = qstr::empty.id ();
	}
	else
	{
		ternary_77522 = bi::strcat (qstr::colon_space, Str (why)).id ();
	}
	qc::VR_AGT_Check (Str (QI (
	                      bi::sprintf (qstr::ragfire_s_g_shots_as_a, name, shots, t, t0, t1, angs, ternary_77522).bits ())),
	                  ok);
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_agrf_case = vr_agrf_case + 1;
	G->vr_agrf_case = G->vr_agrf_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_agrf_hist ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agrf_hist (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_agrf_hist ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agrf_hist (F (OFS_PARM0));
}
void VR_AGRF_Firing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Firing ();
}
void VR_AGRF_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Count ();
}
void VR_AGRF_C_ ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_C_ ();
}
void VR_AGRF_Gun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Gun (F (OFS_PARM0));
}
void VR_AGRF_Pose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Pose (F (OFS_PARM0));
}
void VR_AGRF_Round ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Round (F (OFS_PARM0));
}
void VR_AGRF_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Wid (F (OFS_PARM0));
}
void VR_AGRF_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Kind (F (OFS_PARM0));
}
void VR_AGRF_Fires ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Fires (F (OFS_PARM0));
}
void VR_AGRF_PoseName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRF_PoseName (F (OFS_PARM0)).id ();
}
void VR_AGRF_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRF_Name (F (OFS_PARM0)).id ();
}
void VR_AGRF_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRF_Clear (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGRF_Add ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRF_Add (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGRF_Total ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Total (F (OFS_PARM0));
}
void VR_AGRF_Quantile ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_Quantile (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGRF_FaceAngle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRF_FaceAngle (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGRF_Summary ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRF_Summary ();
	QCPP_DONEG ();
}
void VR_AGRF_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRF_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
