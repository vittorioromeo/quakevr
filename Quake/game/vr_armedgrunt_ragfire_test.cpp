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
		game::ref (G->vr_agrf_hist, base + i) = 0.0f;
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
	t1 = game::at (G->vr_agrf_hist, base + b) + 1.0f;
	game::ref (G->vr_agrf_hist, t0) = t1;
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
		n = n + game::at (G->vr_agrf_hist, base + i);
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
		sum = sum + game::at (G->vr_agrf_hist, base + i);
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
			s = s + game::at (G->vr_agrf_hist, (G->VR_MELEE_TIPJUMP_ * (1.0f + pose)) + i);
			// pose = pose + 1;
			pose = pose + 1.0f;
		}
		// }
		// vr_agrf_hist[i] = s;
		game::ref (G->vr_agrf_hist, i) = s;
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
