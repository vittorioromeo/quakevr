// vr_armedgrunt_grab_test.cpp -- the game code of QuakeC's vr_armedgrunt_grab_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_grab_test.h"
#include "game_fields.h"
#include "game_ent.h"

#include <stdio.h>

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_aggt_strike_ok = 40548;
constexpr int vr_aggt_strike_n = 40550;
constexpr int vr_aggt_all_ok = 40544;
constexpr int vr_aggt_all_n = 40546;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// The grab table's try (VR_AGGT_Run). A press is a player's when the feet stood still while the hand settled on the
// weapon: the step in is a setorigin, the mock hand jumped with it (3 to 8 m/s read on a gun at rest, "too fast"), and
// its jolts were blows that knocked the weapon loose. And the hand doesn't ride a swung blade (glued to it a frame behind
// it went 4 to 15 m/s, over the grab's limit): while the weapon goes faster than kHandMost against its holder the hand
// stays where it is, and closes when the blade comes into it. It closes once it has arrived, never on its way there (a
// metre in a frame: 22 m/s).
constexpr float kHandMost = 2.0f; // m/s, in real time: what a careful hand goes along with
constexpr int kRest = 2; // frames the hand has gone no faster than that against you, at the press
constexpr int kMostFrames = 180; // following one foe, the steps in and the waits after them
constexpr float kSettled = 8.0f; // of the follow's 12 frames: a step in leaves the last 4 to go with the feet still
constexpr int kLeastRan = 20; // presses on running blades in a whole table, none of their rows empty
constexpr int kBlades[] = {0, 1, 2, 3, 7}; // the cases that run at you (VR_AGGT_Wid; a gunner stands and shoots)
struct GrabTry
{
	int frames; // followed so far
	glm::vec3 off; // the weapon's point from its holder, the frame before
	bool held; // the hand stayed where it was, the frame before
	glm::vec3 hand; // your hand from you, the frame before
	int rest; // frames it has been slow
	float act; // the foe's vr_ag_act at the press (a tug ends it: read after one it is always 0)
	int ran[8]; // the presses on a running foe, a case
	char ranMsg[200];
};
GrabTry tr;
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGGT_Wid = 21126;
constexpr int VR_AGGT_Dual = 21127;
constexpr int VR_AGGT_Name = 21128;
constexpr int VR_AGGT_StateName = 21129;
constexpr int VR_AGGT_Target = 21130;
constexpr int VR_AGGT_Wanted = 21131;
constexpr int VR_AGGT_GroupEnd = 21132;
constexpr int VR_AGGT_Next = 21133;
constexpr int VR_AGGT_InState = 21134;
constexpr int VR_AGGT_StepIn = 21135;
constexpr int VR_AGGT_Run = 21136;
constexpr int VR_AGGT_Dual68 = 21137;
constexpr int VR_AGGT_Saw69 = 21138;
constexpr int VR_AGGT_Name69 = 21139;
constexpr int VR_AGGT_Hold69 = 21140;
constexpr int VR_AGGT_Frame = 21141;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm and_more {73454}; // " and more"
constexpr game::StrImm at_once {73442}; // "at once"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm bullet {73420}; // "bullet"
constexpr game::StrImm bullet_time {73431}; // "bullet time"
constexpr game::StrImm colon {72407}; // ":"
constexpr game::StrImm dropped_at_2f_s {73470}; // "dropped at %.2f s"
constexpr game::StrImm dual_axe_left {73416}; // "dual-axe(left)"
constexpr game::StrImm dual_shotgun_left {73415}; // "dual-shotgun(left)"
constexpr game::StrImm dual_tug_it_never_stood_ready {73447}; // "dual tug: it never stood ready:"
constexpr game::StrImm dual_tug_s_a_tug_g {73449}; // "dual tug %s: a tug %g over its %s (the left %g), its othe..."
constexpr game::StrImm dual_tug_s_won_s_yours {73453}; // "dual tug %s: won (%s): yours %s, it holds %s%s:"
constexpr game::StrImm dual_tug_the_hand_1f_off {73450}; // "dual tug: the hand %.1f off its drawn volume (found %g), ..."
constexpr game::StrImm dual_tug_the_hand_at_v {73451}; // "dual tug: the hand at %v, its volume's middle at %v, its ..."
constexpr game::StrImm dual_tug_you_at_v_it {73452}; // "dual tug: you at %v, it at %v facing %.0f (box %v %v), it..."
constexpr game::StrImm either {73436}; // "either"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fist_1f_cm_off_it_at {73446}; // " (fist %.1f cm off it at the press; the hand %.1f units o..."
constexpr game::StrImm fist_off {73445}; // "fist off"
constexpr game::StrImm flung_while_down {73466}; // "flung while down"
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59145}; // "+grabmain\n"
constexpr game::StrImm grabpress_a_box_from_your_chest {73439}; // "grabpress: a box from your chest to its weapon stops at %..."
constexpr game::StrImm grabpress_hand_v_its_line_v {73437}; // "grabpress: hand %v, its line %v .. %v, the weapon at %v;"
constexpr game::StrImm grabtable_s_idle_ready_and_running {73433}; // "grabtable %s, idle, ready and running: %g/%g taken (90%% ..."
constexpr game::StrImm grabtable_s_s_s_g_g {73419}; // "grabtable: %s %s %s: %g/%g"
constexpr game::StrImm grabtable_s_striking_g_g_taken {73430}; // "grabtable %s, striking: %g/%g taken (reported, no floor)"
constexpr game::StrImm grabtry_s_s_s_2f_s {73440}; // "grabtry %s %s %s %.2f: %s"
constexpr game::StrImm grabtry_s_s_s_its_weapon {73434}; // "grabtry %s %s %s: its weapon knocked away before the press"
constexpr game::StrImm holdon_chainsaw_s_dropped_g_running {73456}; // "holdon chainsaw %s: dropped %g, running %g (fuel %g):"
constexpr game::StrImm holdon_s_begun_g_down_g {73468}; // "holdon %s: begun (%g), down %g"
constexpr game::StrImm holdon_s_s_hardest_impact_1f {73469}; // "holdon %s: %s; hardest impact %.1f m/s (at %.2f s; lets g..."
constexpr game::StrImm idle {56055}; // "idle"
constexpr game::StrImm judo_thrown {73463}; // "judo-thrown"
constexpr game::StrImm kept {72802}; // "kept"
constexpr game::StrImm knocked {73443}; // "knocked"
constexpr game::StrImm left {60612}; // "left"
constexpr game::StrImm lifted_let_go {73461}; // "lifted, let go"
constexpr game::StrImm lifted_slammed_down {73462}; // "lifted, slammed down"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_3 {73060}; // "0.3"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm normal {58538}; // "normal"
constexpr game::StrImm normal_time {73432}; // "normal time"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm of_one_fighting_you_disarmed {73458}; // "of one fighting you, disarmed"
constexpr game::StrImm of_one_fighting_you_killed {73457}; // "of one fighting you, killed"
constexpr game::StrImm of_one_that_never_saw_you {73459}; // "of one that never saw you, killed"
constexpr game::StrImm ready {73417}; // "ready"
constexpr game::StrImm right {60611}; // "right"
constexpr game::StrImm running {57693}; // "running"
constexpr game::StrImm shoulder_charged {73464}; // "shoulder-charged"
constexpr game::StrImm shoulder_charged_hard {73465}; // "shoulder-charged hard"
constexpr game::StrImm shoved_over {73460}; // "shoved over"
constexpr game::StrImm striking {73418}; // "striking"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_test_s_blow {73455}; // "the test's blow"
constexpr game::StrImm the_test_s_charge {73467}; // "the test's charge"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm too_fast {73444}; // "too fast"
constexpr game::StrImm tug {73441}; // "tug"
constexpr game::StrImm tug_g_at_once_g_too {73421}; // " (tug %g, at once %g; too fast %g, fist off %g, knocked %..."
constexpr game::StrImm vr_agrunt_debug {51260}; // "vr_agrunt_debug"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_mock_hand_to_absolute {72504}; // "vr_mock_hand_to_absolute"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm {73435}; // "vr_mock_hand_to main agweaponpalm %g 0 %s\n"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm_2 {73448}; // "vr_mock_hand_to main agweaponpalm 0.5 0 %s\n"
constexpr game::StrImm vr_timescale {53366}; // "vr_timescale"
constexpr game::StrImm you_at_v_it_at_v {73438}; // " you at %v, it at %v (%v .. %v)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_grab_test.qc:34
void ArrayGet_vr_aggt_strike_ok (float __indexg)
{
	QCPP_ENTERF (25092);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_aggt_strike_ok);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_aggt_strike_ok + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::vr_aggt_strike_ok + 1);
	return;
}

// vr_armedgrunt_grab_test.qc:34
void ArraySet_vr_aggt_strike_ok (float indexs___, float value___)
{
	QCPP_ENTERF (25093);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_strike_ok[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_strike_ok[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_grab_test.qc:34
void ArrayGet_vr_aggt_strike_n (float __indexg)
{
	QCPP_ENTERF (25094);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_aggt_strike_n);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_aggt_strike_n + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::vr_aggt_strike_n + 1);
	return;
}

// vr_armedgrunt_grab_test.qc:34
void ArraySet_vr_aggt_strike_n (float indexs___, float value___)
{
	QCPP_ENTERF (25095);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_strike_n[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_strike_n[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_grab_test.qc:33
void ArrayGet_vr_aggt_all_ok (float __indexg)
{
	QCPP_ENTERF (25096);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_aggt_all_ok);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_aggt_all_ok + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::vr_aggt_all_ok + 1);
	return;
}

// vr_armedgrunt_grab_test.qc:33
void ArraySet_vr_aggt_all_ok (float indexs___, float value___)
{
	QCPP_ENTERF (25097);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_all_ok[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_all_ok[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_grab_test.qc:33
void ArrayGet_vr_aggt_all_n (float __indexg)
{
	QCPP_ENTERF (25098);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_aggt_all_n);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_aggt_all_n + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::vr_aggt_all_n + 1);
	return;
}

// vr_armedgrunt_grab_test.qc:33
void ArraySet_vr_aggt_all_n (float indexs___, float value___)
{
	QCPP_ENTERF (25099);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_all_n[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_all_n[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_armedgrunt_grab_test.qc:46
float VR_AGGT_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGGT_Wid);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	// return c == 0 ? WID_AXE : c == 1 ? WID_SWORD : c == 2 ? WID_CROWBAR : c == 3 ? WID_CHAINSAW : c == 4 ? WID_SHOTGUN :
	if (c == 0.0f)
	{
		ternary = 2.0f;
		// c == 5 ? WID_NAILGUN : c == 6 ? WID_SHOTGUN : WID_AXE;
		return ternary;
	}
	// return c == 0 ? WID_AXE : c == 1 ? WID_SWORD : c == 2 ? WID_CROWBAR : c == 3 ? WID_CHAINSAW : c == 4 ? WID_SHOTGUN :
	if (c == 1.0f)
	{
		ternary_77501 = 13.0f;
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = 17.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = 14.0f;
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = 4.0f;
					// c == 5 ? WID_NAILGUN : c == 6 ? WID_SHOTGUN : WID_AXE;
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77505 = 6.0f;
					}
					else
					{
						if (c == 6.0f)
						{
							ternary_77506 = 4.0f;
						}
						else
						{
							ternary_77506 = 2.0f;
						}
						ternary_77505 = ternary_77506;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_grab_test.qc:50
float VR_AGGT_Dual (float c)
{
	const FnFrame frame (fnum::VR_AGGT_Dual);
	// float(float c) VR_AGGT_Dual = { return c >= 6; };
	return c >= 6.0f;
}

// vr_armedgrunt_grab_test.qc:52
Str VR_AGGT_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Name);
	int ternary, ternary_77501;
	// return c == 6 ? "dual-shotgun(left)" : c == 7 ? "dual-axe(left)" : VR_AGT_Name(VR_AGGT_Wid(c));
	if (c == 6.0f)
	{
		ternary = qstr::dual_shotgun_left.id ();
		return Str (ternary);
	}
	if (c == 7.0f)
	{
		ternary_77501 = qstr::dual_axe_left.id ();
	}
	else
	{
		ternary_77501 = qc::VR_AGT_Name (qc::VR_AGGT_Wid (c)).id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_grab_test.qc:55
Str VR_AGGT_StateName (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_StateName);
	int ternary, ternary_77501, ternary_77502;
	// string(float s) VR_AGGT_StateName = { return s == 0 ? "idle" : s == 1 ? "running" : s == 2 ? "ready" : "striking"; };
	if (s == 0.0f)
	{
		ternary = qstr::idle.id ();
		return Str (ternary);
	}
	if (s == 1.0f)
	{
		ternary_77501 = qstr::running.id ();
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77502 = qstr::ready.id ();
		}
		else
		{
			ternary_77502 = qstr::striking.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_grab_test.qc:59
Ent VR_AGGT_Target (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Target);
	float t0;
	int ternary, ternary_77501;
	// if(VR_AGGT_Dual(vr_aggt_case))
	t0 = qc::VR_AGGT_Dual (G->vr_aggt_case) != 0.0f;
	if (QI (t0))
	{
		// return g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : (g.vr_ag_prop2.vr_ag_left ? g.vr_ag_prop2 : world);
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary = E (g_)->vr_ag_prop.ofs ();
			return Ent (ternary);
		}
		if (E (E (g_)->vr_ag_prop2)->vr_ag_left != 0.0f)
		{
			ternary_77501 = E (g_)->vr_ag_prop2.ofs ();
		}
		else
		{
			ternary_77501 = G->world.ofs ();
		}
		ternary = ternary_77501;
		return Ent (ternary);
	}
	// return g.vr_ag_prop;
	return E (g_)->vr_ag_prop;
}

// vr_armedgrunt_grab_test.qc:69
float VR_AGGT_Wanted ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Wanted);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float c, s, t0;
	// float c = cvar_hget(cvarh_scratch1), s = cvar_hget(cvarh_scratch2);
	c = qbi::cvar_hget (G->cvarh_scratch1);
	s = qbi::cvar_hget (G->cvarh_scratch2);
	// return (c <= 0 || vr_aggt_case == c - 1) && (s <= 0 || vr_aggt_state == s - 1) && vr_aggt_bt == vr_aggt_which;
	t0 = c <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->vr_aggt_case == (c - 1.0f);
	}
	t0 = (t0 || t1) && (s <= 0.0f || G->vr_aggt_state == (s - 1.0f));
	return t0 && (G->vr_aggt_bt == G->vr_aggt_which);
}

// vr_armedgrunt_grab_test.qc:75
void VR_AGGT_GroupEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_GroupEnd);
	float n, t0, t2;
	int a, ternary, b;
	// float n = vr_aggt_tug + vr_aggt_yank + vr_aggt_fast + vr_aggt_off + vr_aggt_knock + vr_aggt_none;
	n = ((((G->vr_aggt_tug + G->vr_aggt_yank) + G->vr_aggt_fast) + G->vr_aggt_off) + G->vr_aggt_knock) + G->vr_aggt_none;
	// if(n + vr_aggt_nost <= 0)
	if ((n + G->vr_aggt_nost) <= 0.0f)
	{
		// vr_aggt_nost = 0; // (a group not run)
		G->vr_aggt_nost = 0.0f;
		// return;
		return;
	}
	// string a = sprintf("grabtable: %s %s %s: %g/%g", VR_AGGT_Name(vr_aggt_case), VR_AGGT_StateName(vr_aggt_state),
	t0 = qc::VR_AGGT_Name (G->vr_aggt_case).bits ();
	// vr_aggt_bt ? "bullet" : "normal", vr_aggt_tug + vr_aggt_yank, n);
	t2 = qc::VR_AGGT_StateName (G->vr_aggt_state).bits ();
	if (G->vr_aggt_bt != 0.0f)
	{
		ternary = qstr::bullet.id ();
	}
	else
	{
		ternary = qstr::normal.id ();
	}
	a = bi::sprintf (qstr::grabtable_s_s_s_g_g, t0, t2, ternary, G->vr_aggt_tug + G->vr_aggt_yank, n).id ();
	// vr_aggt_tug, vr_aggt_yank, vr_aggt_fast, vr_aggt_off, vr_aggt_knock, vr_aggt_none, vr_aggt_nost);
	b = bi::sprintf (qstr::tug_g_at_once_g_too,
	                 G->vr_aggt_tug,
	                 G->vr_aggt_yank,
	                 G->vr_aggt_fast,
	                 G->vr_aggt_off,
	                 G->vr_aggt_knock,
	                 G->vr_aggt_none,
	                 G->vr_aggt_nost)
	        .id ();
	// VR_AGT_Print(strcat(a, b));
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (a), Str (b)).bits ())));
	// if(vr_aggt_state == 3)
	if (G->vr_aggt_state == 3.0f)
	{
		// vr_aggt_strike_ok[vr_aggt_bt] = vr_aggt_strike_ok[vr_aggt_bt] + vr_aggt_tug + vr_aggt_yank;
		qc::ArrayGet_vr_aggt_strike_ok (G->vr_aggt_bt);
		qc::ArraySet_vr_aggt_strike_ok (G->vr_aggt_bt, (F (OFS_RETURN) + G->vr_aggt_tug) + G->vr_aggt_yank);
		// vr_aggt_strike_n[vr_aggt_bt] = vr_aggt_strike_n[vr_aggt_bt] + n;
		t0 = (qc::ArrayGet_vr_aggt_strike_n (G->vr_aggt_bt), F (OFS_RETURN)) + n;
		qc::ArraySet_vr_aggt_strike_n (G->vr_aggt_bt, t0);
		// else
		// vr_aggt_all_ok[vr_aggt_bt] = vr_aggt_all_ok[vr_aggt_bt] + vr_aggt_tug + vr_aggt_yank;
	}
	else
	{
		qc::ArrayGet_vr_aggt_all_ok (G->vr_aggt_bt);
		qc::ArraySet_vr_aggt_all_ok (G->vr_aggt_bt, (F (OFS_RETURN) + G->vr_aggt_tug) + G->vr_aggt_yank);
		// vr_aggt_all_n[vr_aggt_bt] = vr_aggt_all_n[vr_aggt_bt] + n;
		t0 = (qc::ArrayGet_vr_aggt_all_n (G->vr_aggt_bt), F (OFS_RETURN)) + n;
		qc::ArraySet_vr_aggt_all_n (G->vr_aggt_bt, t0);
		// vr_aggt_tug = 0;
	}
	G->vr_aggt_tug = 0.0f;
	// vr_aggt_yank = 0;
	G->vr_aggt_yank = 0.0f;
	// vr_aggt_fast = 0;
	G->vr_aggt_fast = 0.0f;
	// vr_aggt_off = 0;
	G->vr_aggt_off = 0.0f;
	// vr_aggt_knock = 0;
	G->vr_aggt_knock = 0.0f;
	// vr_aggt_none = 0;
	G->vr_aggt_none = 0.0f;
	// vr_aggt_nost = 0;
	G->vr_aggt_nost = 0.0f;
	// };
}

// vr_armedgrunt_grab_test.qc:109
float VR_AGGT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Next);
	int ternary;
	bool t0;
	// vr_aggt_pt = vr_aggt_pt + 1;
	G->vr_aggt_pt = G->vr_aggt_pt + 1.0f;
	// if(vr_aggt_pt < VR_AGGT_POINTS)
	if (G->vr_aggt_pt < G->MOVETYPE_BOUNCE_)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vr_aggt_pt = 0;
	G->vr_aggt_pt = 0.0f;
	// VR_AGGT_GroupEnd();
	qc::VR_AGGT_GroupEnd ();
	// vr_aggt_state = vr_aggt_state + 1;
	do
	{
		frame.loop ();
		G->vr_aggt_state = G->vr_aggt_state + 1.0f;
		// if(vr_aggt_state > 3)
		if (G->vr_aggt_state > 3.0f)
		{
			// vr_aggt_state = 0;
			G->vr_aggt_state = 0.0f;
			// vr_aggt_case = vr_aggt_case + 1;
			G->vr_aggt_case = G->vr_aggt_case + 1.0f;
		}
		// if(vr_aggt_case >= VR_AGGT_CASES)
		if (G->vr_aggt_case >= G->FL_CLIENT_)
		{
			// vr_aggt_case = 0;
			G->vr_aggt_case = 0.0f;
			// vr_aggt_bt = vr_aggt_bt + 1;
			G->vr_aggt_bt = G->vr_aggt_bt + 1.0f;
			// cvar_set("vr_timescale", vr_aggt_bt ? "0.3" : ftos(vr_aggt_keepscale));
			if (G->vr_aggt_bt != 0.0f)
			{
				ternary = qstr::n0_3.id ();
			}
			else
			{
				ternary = bi::ftos (G->vr_aggt_keepscale).id ();
			}
			bi::cvar_set (qstr::vr_timescale, Str (ternary));
		}
		// if(vr_aggt_bt > 1)
		if (G->vr_aggt_bt > 1.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// if(VR_AGGT_Wanted())
		t0 = qc::VR_AGGT_Wanted () != 0.0f;
	} while (!t0);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_grab_test.qc:145
float VR_AGGT_InState (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_InState);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float sp, melee, d, t0;
	int ternary;
	// float sp = vlen((g.origin - vr_aggt_last) - '0 0 1' * (g.origin_z - vr_aggt_last_z)) / max(0.001, frametime);
	t0 = qbi::vlen (
	    (E (g_)->origin - G->vr_aggt_last) - (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (g_)->origin.z - G->vr_aggt_last.z)));
	sp = t0 / qbi::max_ (0.00100000005f, G->frametime);
	// float melee = VR_AG_Class(g.vr_ag_wid) == VR_AG_CLASS_MELEE;
	melee = qc::VR_AG_Class (E (g_)->vr_ag_wid) == 1.0f;
	// float d = vlen(g.origin - p.origin);
	d = qbi::vlen (E (g_)->origin - E (p)->origin);
	// if(vr_aggt_state == 0)
	if (G->vr_aggt_state == 0.0f)
	{
		// return time > vr_aggt_t0 + 0.4;
		return G->time > (G->vr_aggt_t0 + 0.400000006f);
	}
	// if(vr_aggt_state == 1)
	if (G->vr_aggt_state == 1.0f)
	{
		// return sp > 40 && d < 90 && !VR_AG_Striking(g); // (near enough to meet: you step in at most VR_AGGT_ROAM)
		t1 = d < 90.0f;
		t0 = (sp > 40.0f) && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_AG_Striking (g_);
		}
		return t0 && t1;
	}
	// if(vr_aggt_state == 2)
	if (G->vr_aggt_state == 2.0f)
	{
		// return time > vr_aggt_t0 + 0.5 && d < 120 && sp < 20 && !VR_AG_Striking(g) && (melee || g.vr_ag_aimw > 0.5);
		t0 = (G->time > (G->vr_aggt_t0 + 0.5f)) && (d < 120.0f);
		t1 = sp < 20.0f;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_AG_Striking (g_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = melee != 0.0f;
			if (!QI (t1))
			{
				t1 = E (g_)->vr_ag_aimw > 0.5f;
			}
			t1 = melee || t1;
		}
		return t0 && t1;
	}
	// return melee ? (g.vr_ag_act != 0 && time - g.vr_ag_act_at > 0.03) : (time - g.vr_ag_kick_at < 0.05 || g.vr_ag_act != 0);
	if (melee != 0.0f)
	{
		t0 = E (g_)->vr_ag_act != 0.0f;
		if (QI (t0))
		{
			t1 = (G->time - E (g_)->vr_ag_act_at) > 0.0299999993f;
		}
		ternary = QI (t0 && t1);
		return QF (ternary);
	}
	t0 = (G->time - E (g_)->vr_ag_kick_at) < 0.0500000007f;
	if (!QI (t0))
	{
		t1 = E (g_)->vr_ag_act != 0.0f;
	}
	ternary = QI (t0 || t1);
	return QF (ternary);
}

// vr_armedgrunt_grab_test.qc:166
void VR_AGGT_StepIn (Ent p, Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_StepIn);
	float t4;
	glm::vec3 pt, to, at, out, fromHome, v0, v1;
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine (w);
	// vector pt = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * (0.05 + vr_aggt_pt * 0.1);
	pt = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * (0.0500000007f + (G->vr_aggt_pt * 0.100000001f)));
	// vector to = pt - p.origin;
	to = pt - E (p)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// if(vlen(to) <= 26)
	t4 = qbi::vlen (to) <= 26.0f;
	if (QI (t4))
	{
		// return;
		return;
	}
	// vector at = p.origin + normalize(to) * (vlen(to) - 22);
	v0 = E (p)->origin;
	v1 = qbi::normalize (to);
	t4 = qbi::vlen (to) - 22.0f;
	at = v0 + (v1 * t4);
	// vector out = at - g.origin;
	out = at - E (g_)->origin;
	// out_z = 0;
	out.z = 0.0f;
	// if(vlen(out) < 36)
	t4 = qbi::vlen (out) < 36.0f;
	if (QI (t4))
	{
		// at = g.origin + normalize(out) * 36;
		v0 = E (g_)->origin;
		v1 = qbi::normalize (out) * 36.0f;
		at = v0 + v1;
		// at_z = p.origin_z;
		at.z = E (p)->origin.z;
	}
	// vector fromHome = at - vr_aggt_home;
	fromHome = at - G->vr_aggt_home;
	// fromHome_z = 0;
	fromHome.z = 0.0f;
	// if(vlen(fromHome) > VR_AGGT_ROAM)
	if (qbi::vlen (fromHome) > G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// vr_aggt_far = 1; // (it went off: not followed; the try isn't counted. Walking about, the hands pressed the hall's
		G->vr_aggt_far = 1.0f;
		// return;          // wall buttons: its VR Calibration button opened the calibration and the run stood still an hour)
		return;
	}
	// setorigin(p, at);
	bi::setorigin (p, at);
	// };
}

// vr_armedgrunt_grab_test.qc:194
void VR_AGGT_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Run);
	float t1 = F (77541); // (read before written on a path: the VM's slot)
	float ternary_77502, dist, ternary_77504, ternary_77505, ternary_77506, ternary_77507, i, ternary_77512, in,
	    ternary_77514, ternary_77516, f, ternary_77519, near_, ternary_77521, tug, yank, knocked, ternary_77539, t0, t2;
	int p, g_, ternary, ternary_77509, ternary_77510, w, ternary_77515, ternary_77518, a, ternary_77532, ternary_77533,
	    ternary_77534, ternary_77535, ternary_77536, ternary_77537, b;
	glm::vec3 ko, ka;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_aggt_case == 0 && vr_aggt_state == 0 && vr_aggt_pt == 0 && vr_aggt_bt == 0)
		t0 = (G->vr_aggt_case == 0.0f) && (G->vr_aggt_state == 0.0f);
		t0 = t0 && (G->vr_aggt_pt == 0.0f);
		if (t0 && (G->vr_aggt_bt == 0.0f))
		{
			// vr_aggt_keepscale = 1; // (normal time between, whatever a run before left)
			G->vr_aggt_keepscale = 1.0f;
			// vr_aggt_home = p.origin;
			G->vr_aggt_home = E (p)->origin;
			// vr_aggt_all_ok[0] = 0;
			G->vr_aggt_all_ok[0] = 0.0f;
			// vr_aggt_all_ok[1] = 0;
			G->vr_aggt_all_ok[1] = 0.0f;
			// vr_aggt_all_n[0] = 0;
			G->vr_aggt_all_n[0] = 0.0f;
			// vr_aggt_all_n[1] = 0;
			G->vr_aggt_all_n[1] = 0.0f;
			// vr_aggt_strike_ok[0] = 0;
			G->vr_aggt_strike_ok[0] = 0.0f;
			// vr_aggt_strike_ok[1] = 0;
			G->vr_aggt_strike_ok[1] = 0.0f;
			// vr_aggt_strike_n[0] = 0;
			G->vr_aggt_strike_n[0] = 0.0f;
			// vr_aggt_strike_n[1] = 0;
			G->vr_aggt_strike_n[1] = 0.0f;
			// if(!VR_AGGT_Wanted())
			t0 = qc::VR_AGGT_Wanted ();
			if (!QI (t0))
			{
				// vr_aggt_pt = VR_AGGT_POINTS - 1;
				G->vr_aggt_pt = 9.0f;
				// vr_aggt_nost = -1; // (not run: not printed)
				G->vr_aggt_nost = -1.0f;
				// if(!VR_AGGT_Next())
				t0 = qc::VR_AGGT_Next ();
				if (!QI (t0))
				{
					// vr_agt_step = 9;
					G->vr_agt_step = 9.0f;
					// return;
					return;
				}
				// cvar_set("vr_timescale", vr_aggt_bt ? "0.3" : ftos(vr_aggt_keepscale));
			}
			if (G->vr_aggt_bt != 0.0f)
			{
				ternary = qstr::n0_3.id ();
			}
			else
			{
				ternary = bi::ftos (G->vr_aggt_keepscale).id ();
			}
			bi::cvar_set (qstr::vr_timescale, Str (ternary));
			// cvar_set("vr_mock_hand_to_absolute", "1"); // (the hand put each frame on the moving weapon follows it)
			bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
			// if(!cvar_hget(cvarh_vr_agrunt_debug))
			t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
			if (!QI (t0))
			{
				// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
			}
			// VR_AGPT_EmptyHand(p);
		}
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// setorigin(p, vr_aggt_home); // (the steps in, a try's shoves: never wandered off over the map)
		bi::setorigin (Ent (p), G->vr_aggt_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_weapon2 = VR_AGGT_Dual(vr_aggt_case) ? VR_AGGT_Wid(vr_aggt_case) : 0;
		t0 = qc::VR_AGGT_Dual (G->vr_aggt_case) != 0.0f;
		if (QI (t0))
		{
			t0 = qc::VR_AGGT_Wid (G->vr_aggt_case);
			ternary_77502 = t0;
		}
		else
		{
			ternary_77502 = 0.0f;
		}
		G->vr_agt_weapon2 = ternary_77502;
		// float dist = vr_aggt_state == 0 ? 60 : vr_aggt_state == 1 ? 300 : vr_aggt_state == 2 ? 90 : 60;
		if (G->vr_aggt_state == 0.0f)
		{
			ternary_77504 = 60.0f;
		}
		else
		{
			if (G->vr_aggt_state == 1.0f)
			{
				ternary_77505 = 300.0f;
			}
			else
			{
				if (G->vr_aggt_state == 2.0f)
				{
					ternary_77506 = 90.0f;
				}
				else
				{
					ternary_77506 = 60.0f;
				}
				ternary_77505 = ternary_77506;
			}
			ternary_77504 = ternary_77505;
		}
		dist = ternary_77504;
		// p.flags = vr_aggt_state == 0 ? p.flags | FL_NOTARGET : p.flags - (p.flags & FL_NOTARGET);
		if (G->vr_aggt_state == 0.0f)
		{
			ternary_77507 = (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_);
		}
		else
		{
			ternary_77507 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		}
		Ent (p).set (&qfields::flags, ternary_77507);
		// vr_agt_grunt = g = VR_AGT_Spawn(VR_AGGT_Wid(vr_aggt_case), dist);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (qc::VR_AGGT_Wid (G->vr_aggt_case), dist).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_aggt_hunted = 0; // (hunting you once it has started: walkmonster_start_go, its takedamage)
		G->vr_aggt_hunted = 0.0f;
		// vr_aggt_far = 0;
		G->vr_aggt_far = 0.0f;
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_aggt_last = g.origin;
		G->vr_aggt_last = E (g_)->origin;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 9)
	if (G->vr_agt_step == 9.0f)
	{
		// cvar_set("vr_timescale", ftos(vr_aggt_keepscale));
		bi::cvar_set (qstr::vr_timescale, Str (QI (bi::ftos (G->vr_aggt_keepscale).bits ())));
		if (qbi::cvar_hget (G->cvarh_scratch1) <= 0.0f && qbi::cvar_hget (G->cvarh_scratch2) <= 0.0f)
		{
			int ran = 0;
			bool every = true;
			for (const int c : kBlades)
			{
				ran += tr.ran[c];
				every = every && tr.ran[c] > 0;
			}
			snprintf (tr.ranMsg,
			          sizeof tr.ranMsg,
			          "grabtable: %d presses on running blades (%d or more, no kind without: axe %d, sword %d, crowbar %d, "
			          "chainsaw %d, dual axe %d):",
			          ran,
			          kLeastRan,
			          tr.ran[0],
			          tr.ran[1],
			          tr.ran[2],
			          tr.ran[3],
			          tr.ran[7]);
			qc::VR_AGT_Check (Str (PR_SetEngineString (tr.ranMsg)), float (every && ran >= kLeastRan));
		}
		for (int& n : tr.ran)
		{
			n = 0;
		}
		// cvar_set("vr_mock_hand_to_absolute", "0");
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		// for(i = 0; i < 2; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 2.0f))
				break;
			// if(vr_aggt_strike_n[i] > 0)
			t0 = (qc::ArrayGet_vr_aggt_strike_n (i), F (OFS_RETURN)) > 0.0f;
			if (QI (t0))
			{
				// VR_AGT_Print(sprintf("grabtable %s, striking: %g/%g taken (reported, no floor)", i ? "bullet time" : "normal time",
				if (i != 0.0f)
				{
					ternary_77509 = qstr::bullet_time.id ();
				}
				else
				{
					ternary_77509 = qstr::normal_time.id ();
					// vr_aggt_strike_ok[i], vr_aggt_strike_n[i]));
				}
				qc::ArrayGet_vr_aggt_strike_ok (i);
				t0 = F (OFS_RETURN);
				qc::ArrayGet_vr_aggt_strike_n (i);
				qc::VR_AGT_Print (Str (
				    QI (bi::sprintf (qstr::grabtable_s_striking_g_g_taken, ternary_77509, t0, F (OFS_RETURN)).bits ())));
			}
			// if(vr_aggt_all_n[i] > 0)
			t0 = (qc::ArrayGet_vr_aggt_all_n (i), F (OFS_RETURN)) > 0.0f;
			if (QI (t0))
			{
				// VR_AGT_Check(sprintf("grabtable %s, idle, ready and running: %g/%g taken (90%% or more):", i ? "bullet time" : "normal time",
				if (i != 0.0f)
				{
					ternary_77510 = qstr::bullet_time.id ();
				}
				else
				{
					ternary_77510 = qstr::normal_time.id ();
					// vr_aggt_all_ok[i], vr_aggt_all_n[i]), vr_aggt_all_ok[i] >= 0.9 * vr_aggt_all_n[i]);
				}
				qc::ArrayGet_vr_aggt_all_ok (i);
				t0 = F (OFS_RETURN);
				qc::ArrayGet_vr_aggt_all_n (i);
				bi::sprintf (qstr::grabtable_s_idle_ready_and_running, ternary_77510, t0, F (OFS_RETURN));
				t0 = F (OFS_RETURN);
				qc::ArrayGet_vr_aggt_all_ok (i);
				t1 = F (OFS_RETURN);
				t2 = 0.899999976f * (qc::ArrayGet_vr_aggt_all_n (i), F (OFS_RETURN));
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 >= t2));
			}
			// }
			i = i + 1.0f;
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// if(cvar_hget(cvarh_vr_agrunt_debug) == 0.5)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) == 0.5f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_debug", "0");
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0);
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// vr_aggt_case = 0;
		G->vr_aggt_case = 0.0f;
		// vr_aggt_state = 0;
		G->vr_aggt_state = 0.0f;
		// vr_aggt_pt = 0;
		G->vr_aggt_pt = 0.0f;
		// vr_aggt_bt = 0;
		G->vr_aggt_bt = 0.0f;
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// entity w = VR_AGGT_Target(g);
	w = qc::VR_AGGT_Target (Ent (g_)).ofs ();
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!w || g.health <= 0)
		t0 = QCPP_ENOT (w);
		if (!QI (t0))
		{
			t1 = E (g_)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// vr_aggt_nost = vr_aggt_nost + 1;
			G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
			// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
			t0 = qc::VR_AGGT_Next () != 0.0f;
			if (QI (t0))
			{
				ternary_77512 = 0.0f;
			}
			else
			{
				ternary_77512 = 9.0f;
			}
			G->vr_agt_step = ternary_77512;
			// return;
			return;
		}
		// if(!vr_aggt_hunted)
		if (!QI (G->vr_aggt_hunted))
		{
			// if(!g.takedamage)
			if (!QI (E (g_)->takedamage))
			{
				// return; // (not started yet)
				return;
			}
			// vr_aggt_hunted = 1;
			G->vr_aggt_hunted = 1.0f;
			// if(vr_aggt_state > 0)
			if (G->vr_aggt_state > 0.0f)
			{
				// VR_AGT_Hunt(g);
				qc::VR_AGT_Hunt (Ent (g_));
			}
			// vr_aggt_t0 = time;
			G->vr_aggt_t0 = G->time;
		}
		// float in = VR_AGGT_InState(g, p);
		in = qc::VR_AGGT_InState (Ent (g_), Ent (p));
		// vr_aggt_last = g.origin;
		G->vr_aggt_last = E (g_)->origin;
		// if(!in)
		if (!QI (in))
		{
			// if(time > vr_aggt_t0 + 6)
			if (G->time > (G->vr_aggt_t0 + 6.0f))
			{
				// vr_aggt_nost = vr_aggt_nost + 1;
				G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
				// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
				t0 = qc::VR_AGGT_Next () != 0.0f;
				if (QI (t0))
				{
					ternary_77514 = 0.0f;
				}
				else
				{
					ternary_77514 = 9.0f;
				}
				G->vr_agt_step = ternary_77514;
			}
			// return;
			return;
		}
		// VR_AGGT_StepIn(p, g, w);
		qc::VR_AGGT_StepIn (Ent (p), Ent (g_), Ent (w));
		// vr_aggt_track = 0;
		G->vr_aggt_track = 0.0f;
		tr.frames = 0;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// else if(vr_agt_step == 2)
	}
	else if (G->vr_agt_step == 2.0f)
	{
		// if(!w)
		if (!w)
		{
			// vr_aggt_knock = vr_aggt_knock + 1;
			G->vr_aggt_knock = G->vr_aggt_knock + 1.0f;
			// VR_AGT_Print(sprintf("grabtry %s %s %s: its weapon knocked away before the press", VR_AGGT_Name(vr_aggt_case),
			I (OFS_RETURN) = qc::VR_AGGT_Name (G->vr_aggt_case).id ();
			// VR_AGGT_StateName(vr_aggt_state), vr_aggt_bt ? "bullet" : "normal"));
			t0 = F (OFS_RETURN);
			I (OFS_RETURN) = qc::VR_AGGT_StateName (G->vr_aggt_state).id ();
			t2 = F (OFS_RETURN);
			if (G->vr_aggt_bt != 0.0f)
			{
				ternary_77515 = qstr::bullet.id ();
			}
			else
			{
				ternary_77515 = qstr::normal.id ();
			}
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::grabtry_s_s_s_its_weapon, t0, t2, ternary_77515).bits ())));
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
			t0 = qc::VR_AGGT_Next () != 0.0f;
			if (QI (t0))
			{
				ternary_77516 = 0.0f;
			}
			else
			{
				ternary_77516 = 9.0f;
			}
			G->vr_agt_step = ternary_77516;
			// return;
			return;
		}
		// VR_AGGT_StepIn(p, g, w); // (it moved off: you follow)
		const glm::vec3 stood = E (p)->origin;
		qc::VR_AGGT_StepIn (Ent (p), Ent (g_), Ent (w));
		tr.frames++;
		if (E (p)->origin != stood && G->vr_aggt_track > kSettled && tr.frames < kMostFrames)
		{
			G->vr_aggt_track = kSettled; // (the hand settles on it from where you stand now)
		}
	}
	// float f = 0.05 + vr_aggt_pt * 0.1;
	f = 0.0500000007f + (G->vr_aggt_pt * 0.100000001f);
	// if(vr_agt_step == 2 && vr_aggt_track == VR_AGGT_TRACK - 1)
	t1 = G->vr_aggt_track == 11.0f;
	if ((G->vr_agt_step == 2.0f) && t1)
	{
		// vr_aggt_lt = time;
		G->vr_aggt_lt = G->time;
	}
	bool swung = false;
	const glm::vec3 hand = E (p)->handpos - E (p)->origin;
	const float handScale = G->vr_hand_time_scale > 0.0f ? G->vr_hand_time_scale : 1.0f;
	const bool flew = qbi::vlen (hand - tr.hand) * handScale > kHandMost * qc::VRMetersToUnits () * G->frametime;
	tr.rest = flew ? 0 : tr.rest + 1;
	tr.hand = hand;
	if (w)
	{
		qc::VR_AG_WeaponLine (Ent (w));
		const glm::vec3 off = G->vr_ag_wa + (G->vr_ag_wb - G->vr_ag_wa) * f - E (g_)->origin;
		swung = tr.frames > 0 && qbi::vlen (off - tr.off) * handScale > kHandMost * qc::VRMetersToUnits () * G->frametime;
		tr.off = off;
	}
	if (tr.held && !swung && G->vr_agt_step == 2.0f && G->vr_aggt_track > kSettled && tr.frames < kMostFrames)
	{
		G->vr_aggt_track = kSettled; // (it goes to the weapon again: settles there)
	}
	tr.held = swung;
	// if(vr_aggt_track >= 3)
	if (G->vr_aggt_track >= 3.0f && !swung)
	{
		// localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g 0 %s\n", f, VR_AGGT_Dual(vr_aggt_case) ? "left" : "either"));
		t0 = qc::VR_AGGT_Dual (G->vr_aggt_case) != 0.0f;
		if (QI (t0))
		{
			ternary_77518 = qstr::left.id ();
		}
		else
		{
			ternary_77518 = qstr::either.id ();
		}
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm, f, ternary_77518));
	}
	// vr_aggt_track = vr_aggt_track + 1;
	G->vr_aggt_track = G->vr_aggt_track + 1.0f;
	// if(vr_agt_step == 2 && vr_aggt_far)
	if ((G->vr_agt_step == 2.0f) && G->vr_aggt_far)
	{
		// vr_aggt_nost = vr_aggt_nost + 1;
		G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
		// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
		t0 = qc::VR_AGGT_Next () != 0.0f;
		if (QI (t0))
		{
			ternary_77519 = 0.0f;
		}
		else
		{
			ternary_77519 = 9.0f;
		}
		G->vr_agt_step = ternary_77519;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine (Ent (w));
		// float near = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb) <= 5;
		near_ = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb) <= 5.0f && tr.rest >= kRest;
		// if(vr_aggt_track < VR_AGGT_TRACK || (!near && vr_aggt_track < VR_AGGT_TRACK_MOST))
		t0 = G->vr_aggt_track < G->IID_EMPATHY_SHIELDS_;
		if (!QI (t0))
		{
			t1 = (!near_) && (G->vr_aggt_track < G->VR_GREN_BOUNCE_);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// if(!near)
		if (!QI (near_))
		{
			// vr_aggt_nost = vr_aggt_nost + 1;
			G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
			// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
			t0 = qc::VR_AGGT_Next () != 0.0f;
			if (QI (t0))
			{
				ternary_77521 = 0.0f;
			}
			else
			{
				ternary_77521 = 9.0f;
			}
			G->vr_agt_step = ternary_77521;
			// return;
			return;
		}
		tr.act = E (g_)->vr_ag_act;
		// vr_aggt_gap = cvar_hget(cvarh_vr_agrunt_grab_gap);
		G->vr_aggt_gap = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine (Ent (w));
		// vr_aggt_line = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb);
		G->vr_aggt_line = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 1)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 1.0f;
		if (QI (t0))
		{
			// vr_ag_wa, vr_ag_wb, w.origin), sprintf(" you at %v, it at %v (%v .. %v)", p.origin, g.origin, g.absmin, g.absmax)));
			bi::sprintf (qstr::grabpress_hand_v_its_line_v, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb, E (w)->origin);
			t0 = F (OFS_RETURN);
			bi::sprintf (qstr::you_at_v_it_at_v, E (p)->origin, E (g_)->origin, E (g_)->absmin, E (g_)->absmax);
			qc::VR_AGT_Print (Str (QI (bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ())));
			// tracebox(p.origin + '0 0 8', '-1 -1 -1', '1 1 1', w.origin, FALSE, p);
			bi::tracebox (E (p)->origin + glm::vec3 (0.0f, 0.0f, 8.0f),
			              glm::vec3 (-1.0f, -1.0f, -1.0f),
			              glm::vec3 (1.0f, 1.0f, 1.0f),
			              E (w)->origin,
			              G->cVR_OffHand,
			              Ent (p));
			// trace_fraction, trace_ent.classname, trace_ent.takedamage, trace_ent.solid, trace_ent == g));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::grabpress_a_box_from_your_chest,
			                 G->trace_fraction,
			                 E (G->trace_ent)->classname.bits (),
			                 E (G->trace_ent)->takedamage,
			                 E (G->trace_ent)->solid,
			                 float (G->trace_ent.ofs () == g_))
			        .bits ())));
		}
		// vr_aggt_reach = vlen(p.handpos - (p.origin + p.view_ofs));
		G->vr_aggt_reach = qbi::vlen (E (p)->handpos - (E (p)->origin + E (p)->view_ofs));
		// vr_aggt_dt = vlen(w.origin - w.vr_ag_was_o1);
		G->vr_aggt_dt = qbi::vlen (E (w)->origin - E (w)->vr_ag_was_o1);
		// vector ko = w.origin, ka = w.angles;
		ko = E (w)->origin;
		ka = E (w)->angles;
		// w.origin = w.vr_ag_was_o1;
		Ent (w).set (&qfields::origin, E (w)->vr_ag_was_o1);
		// w.angles = w.vr_ag_was_a1;
		Ent (w).set (&qfields::angles, E (w)->vr_ag_was_a1);
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine (Ent (w));
		// vr_aggt_line1 = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb);
		G->vr_aggt_line1 = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
		// w.origin = ko;
		Ent (w).set (&qfields::origin, ko);
		// w.angles = ka;
		Ent (w).set (&qfields::angles, ka);
		// vr_aggt_fast0 = vr_ag_grab_fast;
		G->vr_aggt_fast0 = G->vr_ag_grab_fast;
		// vr_aggt_dis0 = g.vr_ag_disarms;
		G->vr_aggt_dis0 = E (g_)->vr_ag_disarms;
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// vr_aggt_press = time;
		G->vr_aggt_press = G->time;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// float tug = g.vr_ag_tug_pl == p;
	tug = E (g_)->vr_ag_tug_pl.ofs () == p;
	// float yank = p.weapon == VR_AGGT_Wid(vr_aggt_case);
	t0 = E (p)->weapon;
	yank = t0 == qc::VR_AGGT_Wid (G->vr_aggt_case);
	// float knocked = !tug && !yank && g.vr_ag_disarms > vr_aggt_dis0;
	t1 = !yank;
	knocked = ((!tug) && t1) && E (g_)->vr_ag_disarms > G->vr_aggt_dis0;
	// if(!tug && !yank && time < vr_aggt_press + 0.15) // (yanked: in your hand a frame after it left its)
	t1 = !yank;
	t0 = (!tug) && t1;
	if (QI (t0))
	{
		t1 = G->time < (G->vr_aggt_press + 0.150000006f);
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	if (G->vr_aggt_state == 1.0f)
	{
		tr.ran[int (G->vr_aggt_case) & 7]++;
	}
	// if(tug) { vr_aggt_tug = vr_aggt_tug + 1; }
	if (tug != 0.0f)
	{
		G->vr_aggt_tug = G->vr_aggt_tug + 1.0f;
		// else if(yank) { vr_aggt_yank = vr_aggt_yank + 1; }
	}
	else if (yank != 0.0f)
	{
		G->vr_aggt_yank = G->vr_aggt_yank + 1.0f;
		// else if(knocked) { vr_aggt_knock = vr_aggt_knock + 1; }
	}
	else if (knocked != 0.0f)
	{
		G->vr_aggt_knock = G->vr_aggt_knock + 1.0f;
		// else if(vr_ag_grab_fast > vr_aggt_fast0) { vr_aggt_fast = vr_aggt_fast + 1; }
	}
	else if (G->vr_ag_grab_fast > G->vr_aggt_fast0)
	{
		G->vr_aggt_fast = G->vr_aggt_fast + 1.0f;
		// else if(vr_aggt_gap > 0) { vr_aggt_off = vr_aggt_off + 1; }
	}
	else if (G->vr_aggt_gap > 0.0f)
	{
		G->vr_aggt_off = G->vr_aggt_off + 1.0f;
		// else { vr_aggt_none = vr_aggt_none + 1; }
	}
	else
	{
		G->vr_aggt_none = G->vr_aggt_none + 1.0f;
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 1 || (!tug && !yank))
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 1.0f;
	if (!QI (t0))
	{
		t1 = (!tug) && (!yank);
	}
	if (t0 || t1)
	{
		// string a = sprintf("grabtry %s %s %s %.2f: %s", VR_AGGT_Name(vr_aggt_case), VR_AGGT_StateName(vr_aggt_state),
		I (OFS_RETURN) = qc::VR_AGGT_Name (G->vr_aggt_case).id ();
		t0 = F (OFS_RETURN);
		I (OFS_RETURN) = qc::VR_AGGT_StateName (G->vr_aggt_state).id ();
		// vr_aggt_bt ? "bullet" : "normal", f, tug ? "tug" : yank ? "at once" : knocked ? "knocked" :
		t2 = F (OFS_RETURN);
		if (G->vr_aggt_bt != 0.0f)
		{
			ternary_77532 = qstr::bullet.id ();
		}
		else
		{
			ternary_77532 = qstr::normal.id ();
		}
		if (tug != 0.0f)
		{
			ternary_77533 = qstr::tug.id ();
		}
		else
		{
			if (yank != 0.0f)
			{
				ternary_77534 = qstr::at_once.id ();
			}
			else
			{
				if (knocked != 0.0f)
				{
					ternary_77535 = qstr::knocked.id ();
					// vr_ag_grab_fast > vr_aggt_fast0 ? "too fast" : vr_aggt_gap > 0 ? "fist off" : "nothing");
				}
				else
				{
					if (G->vr_ag_grab_fast > G->vr_aggt_fast0)
					{
						ternary_77536 = qstr::too_fast.id ();
					}
					else
					{
						if (G->vr_aggt_gap > 0.0f)
						{
							ternary_77537 = qstr::fist_off.id ();
						}
						else
						{
							ternary_77537 = qstr::nothing.id ();
						}
						ternary_77536 = ternary_77537;
					}
					ternary_77535 = ternary_77536;
				}
				ternary_77534 = ternary_77535;
			}
			ternary_77533 = ternary_77534;
		}
		a = bi::sprintf (qstr::grabtry_s_s_s_2f_s, t0, t2, ternary_77532, f, ternary_77533).id ();
		// vr_aggt_gap, vr_aggt_line, vr_aggt_line1, vr_aggt_reach, g.vr_ag_act, vr_aggt_dt, vlen(p.velocity));
		F (OFS_RETURN) = qbi::vlen (E (p)->velocity);
		b = bi::sprintf (qstr::fist_1f_cm_off_it_at,
		                 G->vr_aggt_gap,
		                 G->vr_aggt_line,
		                 G->vr_aggt_line1,
		                 G->vr_aggt_reach,
		                 tr.act,
		                 G->vr_aggt_dt,
		                 F (OFS_RETURN))
		        .id ();
		// VR_AGT_Print(strcat(a, b));
		qc::VR_AGT_Print (Str (QI (bi::strcat (Str (a), Str (b)).bits ())));
	}
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd (Ent (g_), G->cVR_OffHand, qstr::test);
	}
	// localcmd("-grabmain\n");
	bi::localcmd (qstr::grabmain_nl);
	// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
	t0 = qc::VR_AGGT_Next () != 0.0f;
	if (QI (t0))
	{
		ternary_77539 = 0.0f;
	}
	else
	{
		ternary_77539 = 9.0f;
	}
	G->vr_agt_step = ternary_77539;
	// };
}

// vr_armedgrunt_grab_test.qc:442
void VR_AGGT_Dual68 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Dual68);
	float t4 = F (87718); // (read before written on a path: the VM's slot)
	float t5 = F (87719); // (read before written on a path: the VM's slot)
	float tug, want, ternary_77504, other, ternary_77506, ternary_77507, yours, ternary_77521, ternary_77526, t0;
	int ternary_77525 = I (77525); // (read before written on a path: the VM's slot)
	int t3 = I (87717); // (read before written on a path: the VM's slot)
	int t6 = I (87720); // (read before written on a path: the VM's slot)
	int p, g_, ternary, ternary_77508, ternary_77509, ternary_77510, ternary_77522, ternary_77523, ternary_77524;
	glm::vec3 hp, hg, hm;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_aggt_leg == 0)
		if (G->vr_aggt_leg == 0.0f)
		{
			// cvar_set("vr_mock_hand_to_absolute", "1");
			bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// vr_agt_weapon2 = WID_NAILGUN;
			G->vr_agt_weapon2 = 6.0f;
			// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 60);
			I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 60.0f).ofs ();
			g_ = I (OFS_RETURN);
			G->vr_agt_grunt = Ent (I (OFS_RETURN));
			// vr_agt_weapon2 = 0;
			G->vr_agt_weapon2 = 0.0f;
			// vr_aggt_spot = g.origin;
			G->vr_aggt_spot = E (g_)->origin;
		}
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// cvar_set("vr_agrunt_disarm_yank", "0");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// vr_ag_tug_test_force = 0;
		G->vr_ag_tug_test_force = 0.0f;
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_aggt_track = 0;
		G->vr_aggt_track = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || g.vr_knockdown || time < vr_aggt_t0 + 0.4)
		t3 = QI (E (g_)->vr_knockdown);
		t0 = (!E (g_)->takedamage) || QF (t3);
		if (!QI (t0))
		{
			t3 = QI (G->time < (G->vr_aggt_t0 + 0.400000006f));
		}
		if (t0 || QF (t3))
		{
			// if(time > vr_aggt_t0 + 6)
			if (G->time > (G->vr_aggt_t0 + 6.0f))
			{
				// VR_AGT_Check("dual tug: it never stood ready:", FALSE);
				qc::VR_AGT_Check (qstr::dual_tug_it_never_stood_ready, G->cVR_OffHand);
				// vr_agt_step = 9;
				G->vr_agt_step = 9.0f;
			}
			// return;
			return;
		}
		// if(vr_aggt_leg == 1 && vr_aggt_track == 0)
		if ((G->vr_aggt_leg == 1.0f) && (G->vr_aggt_track == 0.0f))
		{
			// setorigin(g, vr_aggt_spot);
			bi::setorigin (Ent (g_), G->vr_aggt_spot);
			// g.velocity = '0 0 0';
			Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// g.angles_y = vectoyaw(p.origin - g.origin);
			bi::vectoyaw (E (p)->origin - E (g_)->origin);
			QSETF (g_, fld::angles_y, 731216, F (OFS_RETURN));
		}
		// localcmd(sprintf("vr_mock_hand_to main agweaponpalm 0.5 0 %s\n", vr_aggt_leg == 0 ? "left" : "either"));
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary = qstr::left.id ();
		}
		else
		{
			ternary = qstr::either.id ();
		}
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm_2, ternary));
		// vr_aggt_track = vr_aggt_track + 1;
		G->vr_aggt_track = G->vr_aggt_track + 1.0f;
		// if(vr_aggt_track < VR_AGGT_TRACK)
		if (G->vr_aggt_track < G->IID_EMPATHY_SHIELDS_)
		{
			// return;
			return;
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// p.mainhand_lastgrabtime = time;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// vr_aggt_press = time;
		G->vr_aggt_press = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// float tug = g.vr_ag_tug_pl == p;
		tug = E (g_)->vr_ag_tug_pl.ofs () == p;
		// if(!tug && time < vr_aggt_press + 0.15)
		t0 = !tug;
		if (QI (t0))
		{
			t3 = QI (G->time < (G->vr_aggt_press + 0.150000006f));
		}
		if (t0 && QF (t3))
		{
			// return;
			return;
		}
		// float want = vr_aggt_leg == 0 ? WID_NAILGUN : WID_SHOTGUN;
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77504 = 6.0f;
		}
		else
		{
			ternary_77504 = 4.0f;
		}
		want = ternary_77504;
		// float other = vr_aggt_leg == 0 ? (g.vr_ag_prop2 ? g.vr_ag_prop2.weapon : -1) : -1;
		if (G->vr_aggt_leg == 0.0f)
		{
			if (E (g_)->vr_ag_prop2)
			{
				ternary_77506 = E (E (g_)->vr_ag_prop2)->weapon;
			}
			else
			{
				ternary_77506 = -1.0f;
			}
			ternary_77507 = ternary_77506;
		}
		else
		{
			ternary_77507 = -1.0f;
		}
		other = ternary_77507;
		// VR_AGT_Check(sprintf("dual tug %s: a tug %g over its %s (the left %g), its other hand holding %s:", vr_aggt_leg == 0 ? "left" : "right",
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77508 = qstr::left.id ();
		}
		else
		{
			ternary_77508 = qstr::right.id ();
			// tug, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_prop.vr_ag_left, other >= 0 ? VR_AGT_Name(other) : "nothing"),
		}
		if (E (g_)->vr_ag_prop)
		{
			ternary_77509 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77509 = qstr::nothing.id ();
		}
		t0 = E (g_)->vr_ag_prop.bits ();
		if (other >= 0.0f)
		{
			t3 = QI (qc::VR_AGT_Name (other).bits ());
			ternary_77510 = t3;
		}
		else
		{
			ternary_77510 = qstr::nothing.id ();
		}
		// tug && g.vr_ag_prop.weapon == want && (vr_aggt_leg == 1 || (other == WID_SHOTGUN && g.vr_ag_prop.vr_ag_left)));
		t0 = bi::sprintf (qstr::dual_tug_s_a_tug_g, ternary_77508, tug, ternary_77509, E (QI (t0))->vr_ag_left, ternary_77510)
		         .bits ();
		t3 = QI (tug != 0.0f);
		if (t3)
		{
			t3 = QI (E (E (g_)->vr_ag_prop)->weapon == want);
		}
		t3 = QI (tug && QF (t3));
		if (t3)
		{
			t4 = G->vr_aggt_leg == 1.0f;
			if (!QI (t4))
			{
				t5 = other == 4.0f;
				if (QI (t5))
				{
					t6 = QI (E (E (g_)->vr_ag_prop)->vr_ag_left);
				}
				t5 = t5 && QF (t6);
			}
			t4 = t4 || t5;
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (QF (t3) && t4));
		// if(!tug || cvar_hget(cvarh_vr_agrunt_debug))
		t0 = !tug;
		if (!QI (t0))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
		}
		if (t0 || F (OFS_RETURN))
		{
			// vector hp = VRGetEntHandPos(p, cVR_MainHand);
			hp = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
			// vector hg = disarmhull(g.vr_ag_prop, 0, hp, hp, 0);
			hg = bi::disarmhull (E (g_)->vr_ag_prop, 0.0f, hp, hp, 0.0f);
			// vector hm = disarmhull(g.vr_ag_prop, 20, '0 0 0', '0 0 0', 0);
			hm = bi::disarmhull (E (g_)->vr_ag_prop, 20.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
			// hg_x, hg_z, vlen(hp - g.vr_ag_prop.origin), vlen(hm - g.vr_ag_prop.origin)));
			F (OFS_RETURN) = qbi::vlen (hp - E (E (g_)->vr_ag_prop)->origin);
			QSETV (OFS_PARM0, hm - E (E (g_)->vr_ag_prop)->origin);
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (731354, 1, 11); // vlen
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::dual_tug_the_hand_1f_off, hg.x, hg.z, t0, F (OFS_RETURN)).bits ())));
			// hp, hm, g.vr_ag_prop.origin, cvar_hget(cvarh_vr_agrunt_grab_gap)));
			t0 = E (g_)->vr_ag_prop.bits ();
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (qstr::dual_tug_the_hand_at_v, hp, hm, E (QI (t0))->origin, F (OFS_RETURN)).bits ())));
			// p.origin, g.origin, g.angles_y, g.absmin, g.absmax, g.vr_ag_prop.angles));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::dual_tug_you_at_v_it,
			                 E (p)->origin,
			                 E (g_)->origin,
			                 E (g_)->angles.y,
			                 E (g_)->absmin,
			                 E (g_)->absmax,
			                 E (E (g_)->vr_ag_prop)->angles)
			        .bits ())));
		}
		// if(!tug)
		if (!QI (tug))
		{
			// vr_agt_step = 9;
			G->vr_agt_step = 9.0f;
			// return;
			return;
		}
		// vr_ag_tug_test_force = max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * 1.3;
		G->vr_ag_tug_test_force = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 1.29999995f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(g.vr_ag_tug_pl == p && time < vr_aggt_press + 3)
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		if (QI (t0))
		{
			t3 = QI (G->time < (G->vr_aggt_press + 3.0f));
		}
		if (t0 && QF (t3))
		{
			// return;
			return;
		}
		// vr_ag_tug_test_force = 0;
		G->vr_ag_tug_test_force = 0.0f;
		// float yours = vr_aggt_leg == 0 ? WID_NAILGUN : WID_SHOTGUN;
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77521 = 6.0f;
		}
		else
		{
			ternary_77521 = 4.0f;
		}
		yours = ternary_77521;
		// VR_AGT_Check(sprintf("dual tug %s: won (%s): yours %s, it holds %s%s:", vr_aggt_leg == 0 ? "left" : "right", vr_ag_tug_why,
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77522 = qstr::left.id ();
		}
		else
		{
			ternary_77522 = qstr::right.id ();
			// VR_AGT_Name(p.weapon), g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_prop2 ? " and more" : ""),
		}
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		t3 = QI (F (OFS_RETURN));
		if (E (g_)->vr_ag_prop)
		{
			ternary_77523 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77523 = qstr::nothing.id ();
		}
		if (E (g_)->vr_ag_prop2)
		{
			ternary_77524 = qstr::and_more.id ();
		}
		else
		{
			ternary_77524 = qstr::empty.id ();
		}
		bi::sprintf (qstr::dual_tug_s_won_s_yours, ternary_77522, G->vr_ag_tug_why, t3, ternary_77523, ternary_77524);
		// p.weapon == yours && (vr_aggt_leg == 1 ? !g.vr_ag_prop : (g.vr_ag_prop.weapon == WID_SHOTGUN && !g.vr_ag_prop2)));
		t0 = E (p)->weapon == yours;
		t3 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			if (G->vr_aggt_leg == 1.0f)
			{
				ternary_77525 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			else
			{
				t4 = E (E (g_)->vr_ag_prop)->weapon == 4.0f;
				if (QI (t4))
				{
					t5 = QCPP_ENOT (E (g_)->vr_ag_prop2);
				}
				ternary_77525 = QI (t4 && t5);
			}
		}
		qc::VR_AGT_Check (Str (t3), float (t0 && QF (ternary_77525)));
		// vr_aggt_leg = vr_aggt_leg + 1;
		G->vr_aggt_leg = G->vr_aggt_leg + 1.0f;
		// vr_agt_step = vr_aggt_leg > 1 ? 9 : 0;
		if (G->vr_aggt_leg > 1.0f)
		{
			ternary_77526 = 9.0f;
		}
		else
		{
			ternary_77526 = 0.0f;
		}
		G->vr_agt_step = ternary_77526;
		// return;
		return;
	}
	// vr_ag_tug_test_force = 0;
	G->vr_ag_tug_test_force = 0.0f;
	// vr_aggt_leg = 0;
	G->vr_aggt_leg = 0.0f;
	// localcmd("-grabmain\n");
	bi::localcmd (qstr::grabmain_nl);
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (Ent (p));
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// cvar_set("vr_mock_hand_to_absolute", "0");
	bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
	// cvar_set("vr_agrunt_disarm_yank", "1");
	bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_grab_test.qc:579
void VR_AGGT_Saw69 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Saw69);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float c, ternary, running, ternary_77507, ternary_77508, t0;
	int p, g_, w, ternary_77505, ternary_77506;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_aggt_case69 - VR_AGGT_CASES69;
	c = G->vr_aggt_case69 - G->AID_PLASMA_;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = c == 2 ? p.flags | FL_NOTARGET : p.flags - (p.flags & FL_NOTARGET);
		if (c == 2.0f)
		{
			ternary = (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_);
		}
		else
		{
			ternary = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		}
		Ent (p).set (&qfields::flags, ternary);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_CHAINSAW, 120);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (14.0f, 120.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_aggt_t0 + 0.3)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t1 = G->time < (G->vr_aggt_t0 + 0.300000012f);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// if(c < 2)
		if (c < 2.0f)
		{
			// VR_AGT_Hunt(g);
			qc::VR_AGT_Hunt (Ent (g_));
		}
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	t0 = G->vr_agt_step == 2.0f;
	if (QI (t0))
	{
		// if(time < vr_aggt_t0 + 0.2)
		if (G->time < (G->vr_aggt_t0 + 0.200000003f))
		{
			// return; // (a moment hunting you)
			return;
		}
		// if(c == 1)
		if (c == 1.0f)
		{
			// VR_AG_Disarm(g, g.origin - p.origin, 120, "the test's blow");
			qc::VR_AG_Disarm (Ent (g_), E (g_)->origin - E (p)->origin, 120.0f, qstr::the_test_s_blow);
			// else
			// T_Damage(g, p, p, g.health + 1); // (not gibbed: its gibs flew into the next one's weapon and disarmed it)
		}
		else
		{
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 1.0f);
			// vr_agt_step = 3;
		}
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// entity w = find(world, classname, "thrown_weapon");
	w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(w && w.weapon != WID_CHAINSAW)
	for (;;)
	{
		frame.loop ();
		if (w)
		{
			t0 = E (w)->weapon != 14.0f;
		}
		t0 = QF (w) && t0;
		if (!QI (t0))
			break;
		// w = find(w, classname, "thrown_weapon");
		w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// if(!w && time < vr_aggt_t0 + 3)
	t0 = QCPP_ENOT (w) && G->time < (G->vr_aggt_t0 + 3.0f);
	if (QI (t0))
	{
		// return; // (dropped in its death frames)
		return;
	}
	// float running = w && (w.weaponflags & QVR_WPNFLAG_SAW_RUNNING) != 0;
	if (w)
	{
		t0 = (float)((int)E (w)->weaponflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	}
	running = QF (w) && t0;
	// VR_AGT_Check(sprintf("holdon chainsaw %s: dropped %g, running %g (fuel %g):", c == 0 ? "of one fighting you, killed" :
	if (c == 0.0f)
	{
		ternary_77505 = qstr::of_one_fighting_you_killed.id ();
		// c == 1 ? "of one fighting you, disarmed" : "of one that never saw you, killed", w != world, running,
	}
	else
	{
		if (c == 1.0f)
		{
			ternary_77506 = qstr::of_one_fighting_you_disarmed.id ();
		}
		else
		{
			ternary_77506 = qstr::of_one_that_never_saw_you.id ();
		}
		ternary_77505 = ternary_77506;
	}
	t0 = w != G->world.ofs ();
	// w ? w.weaponinst.wi_clip : -1), w != world && running == (c < 2));
	if (w)
	{
		ternary_77507 = E (E (w)->weaponinst)->wi_clip;
	}
	else
	{
		ternary_77507 = -1.0f;
	}
	bi::sprintf (qstr::holdon_chainsaw_s_dropped_g_running, ternary_77505, t0, running, ternary_77507);
	t0 = w != G->world.ofs ();
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = running == (c < 2.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// vr_aggt_case69 = vr_aggt_case69 + 1;
	G->vr_aggt_case69 = G->vr_aggt_case69 + 1.0f;
	// vr_agt_step = vr_aggt_case69 >= VR_AGGT_CASES69 + 3 ? 9 : 0;
	if (G->vr_aggt_case69 >= 10.0f)
	{
		ternary_77508 = 9.0f;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	G->vr_agt_step = ternary_77508;
	// };
}

// vr_armedgrunt_grab_test.qc:640
Str VR_AGGT_Name69 (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Name69);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// return c == 0 ? "shoved over" : c == 1 ? "lifted, let go" : c == 2 ? "lifted, slammed down" : c == 3 ? "judo-thrown" :
	if (c == 0.0f)
	{
		ternary = qstr::shoved_over.id ();
		// c == 4 ? "shoulder-charged" : c == 5 ? "shoulder-charged hard" : "flung while down";
		return Str (ternary);
	}
	// return c == 0 ? "shoved over" : c == 1 ? "lifted, let go" : c == 2 ? "lifted, slammed down" : c == 3 ? "judo-thrown" :
	if (c == 1.0f)
	{
		ternary_77501 = qstr::lifted_let_go.id ();
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = qstr::lifted_slammed_down.id ();
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = qstr::judo_thrown.id ();
				// c == 4 ? "shoulder-charged" : c == 5 ? "shoulder-charged hard" : "flung while down";
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = qstr::shoulder_charged.id ();
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77505 = qstr::shoulder_charged_hard.id ();
					}
					else
					{
						ternary_77505 = qstr::flung_while_down.id ();
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_grab_test.qc:646
void VR_AGGT_Hold69 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Hold69);
	float u, c, r, ternary, t, ternary_77513, most, dropped, hard, ok, ternary_77520, ternary_77521, t0, t1;
	int p, g_, oldself, a, ternary_77519;
	glm::vec3 back, ternary_77510;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits ();
	// if(vr_aggt_case69 >= VR_AGGT_CASES69 && vr_aggt_case69 < VR_AGGT_CASES69 + 3 && vr_agt_step < 9)
	t0 = (G->vr_aggt_case69 >= G->AID_PLASMA_) && (G->vr_aggt_case69 < 10.0f);
	t1 = G->vr_agt_step < 9.0f;
	if (t0 && t1)
	{
		// VR_AGGT_Saw69();
		qc::VR_AGGT_Saw69 ();
		// return;
		return;
	}
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(cvar_hget(cvarh_scratch1) > 0)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			// vr_aggt_case69 = cvar_hget(cvarh_scratch1) - 1; // (that case alone)
			G->vr_aggt_case69 = qbi::cvar_hget (G->cvarh_scratch1) - 1.0f;
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 80);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 80.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// g.health = 400; // (a throw's or a landing's impact damage, vr_ragimpact.qc, never kills it: a death drops it anyway)
		Ent (g_).set (&qfields::health, 400.0f);
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_aggt_drop_at = 0;
		G->vr_aggt_drop_at = 0.0f;
		// vr_aggt_still = 0;
		G->vr_aggt_still = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_aggt_t0 + 0.3)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t1 = G->time < (G->vr_aggt_t0 + 0.300000012f);
		}
		if (t0 || t1)
		{
			// return; // (started)
			return;
		}
		// if(g.vr_wp_pack)
		if (E (g_)->vr_wp_pack)
		{
			// remove(g.vr_wp_pack); // (a worn pack torn off by the landing can hit its weapon: another rule)
			bi::remove (E (g_)->vr_wp_pack);
			// g.vr_wp_pack = world;
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// vector back = v_forward * -1;
		back = G->v_forward * -1.0f;
		// float c = vr_aggt_case69;
		c = G->vr_aggt_case69;
		// float r = 0;
		r = 0.0f;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// if(c == 0 || c == 6)
		if ((c == 0.0f) || (c == 6.0f))
		{
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start (Ent (g_));
			// r = ragdollshovetopple(g, back, 1, FALSE, 40);
			r = bi::ragdollshovetopple (Ent (g_), back, 1.0f, G->cVR_OffHand, 40.0f);
			// else if(c == 1 || c == 2)
		}
		else if ((c == 1.0f) || (c == 2.0f))
		{
			// self = p;
			G->self = Ent (p);
			// r = VR_FoeGrab_Lift(g, cvar_hget(cvarh_vr_foegrab_lift_up), 2);
			r = qc::VR_FoeGrab_Lift (Ent (g_), qbi::cvar_hget (G->cvarh_vr_foegrab_lift_up), 2.0f);
			// self = oldself;
			G->self = Ent (oldself);
			// else if(c == 3)
		}
		else if (c == 3.0f)
		{
			// self = p;
			G->self = Ent (p);
			// r = VR_FoeGrab_Throw(g, g.angles_y + 90, -1);
			r = qc::VR_FoeGrab_Throw (Ent (g_), E (g_)->angles.y + 90.0f, -1.0f);
			// self = oldself;
			G->self = Ent (oldself);
			// else
			// r = VR_KdTrig_Bump(VR_KDT_TACKLE, g, p, cvar_hget(cvarh_vr_kdtrig_tackle_weight), back, c == 4 ? 1 : 2, "the test's charge");
		}
		else
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_weight);
			if (c == 4.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 2.0f;
			}
			r = qc::VR_KdTrig_Bump (G->FL_CLIENT_, Ent (g_), Ent (p), t1, back, ternary, qstr::the_test_s_charge);
			// VR_AGT_Print(sprintf("holdon %s: begun (%g), down %g", VR_AGGT_Name69(c), r, g.vr_knockdown));
		}
		I (OFS_RETURN) = qc::VR_AGGT_Name69 (c).id ();
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::holdon_s_begun_g_down_g, F (OFS_RETURN), r, E (g_)->vr_knockdown).bits ())));
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// float t = time - vr_aggt_t0;
		t = G->time - G->vr_aggt_t0;
		// if(!vr_aggt_drop_at && !g.vr_ag_prop)
		if (!G->vr_aggt_drop_at && QCPP_ENOT (E (g_)->vr_ag_prop))
		{
			// vr_aggt_drop_at = time;
			G->vr_aggt_drop_at = G->time;
		}
		// if((vr_aggt_case69 == 2 || vr_aggt_case69 == 6) && t >= 0.35 && t - frametime < 0.35)
		t0 = (G->vr_aggt_case69 == 2.0f) || (G->vr_aggt_case69 == 6.0f);
		t1 = t >= 0.349999994f;
		if ((t0 && t1) && (t - G->frametime) < 0.349999994f)
		{
			// makevectors('0 1 0' * g.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			// ragdollfling(g, vr_aggt_case69 == 2 ? '0 0 -8' * u : (v_forward * -1 + '0 0 0.3') * 8 * u);
			if (G->vr_aggt_case69 == 2.0f)
			{
				ternary_77510 = glm::vec3 (0.0f, 0.0f, -8.0f) * u;
			}
			else
			{
				ternary_77510 = (((G->v_forward * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.300000012f)) * 8.0f) * u;
			}
			bi::ragdollfling (Ent (g_), ternary_77510);
		}
		// vr_aggt_still = (g.vr_knockdown && vlen(g.vr_ag_fall_v) < 10 && t > 0.5) ? vr_aggt_still + 1 : 0;
		t0 = E (g_)->vr_knockdown;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qbi::vlen (E (g_)->vr_ag_fall_v) < 10.0f;
		}
		t0 = t0 && t1;
		if (t0 && (t > 0.5f))
		{
			ternary_77513 = G->vr_aggt_still + 1.0f;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		G->vr_aggt_still = ternary_77513;
		// if(vr_aggt_still < 15 && t < 4 && g.vr_knockdown)
		t0 = (G->vr_aggt_still < 15.0f) && (t < 4.0f);
		t1 = E (g_)->vr_knockdown;
		if (t0 && t1)
		{
			// return;
			return;
		}
		// float most = cvar_hget(cvarh_vr_agrunt_fall_keep_impact) * u;
		most = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact) * u;
		// float dropped = vr_aggt_drop_at > 0;
		dropped = G->vr_aggt_drop_at > 0.0f;
		// float hard = g.vr_ag_fall_hit >= most;
		hard = E (g_)->vr_ag_fall_hit >= most;
		// float ok = dropped == hard && (!dropped || vr_aggt_drop_at >= g.vr_ag_fall_hit_at);
		t0 = dropped == hard;
		if (QI (t0))
		{
			t1 = !dropped || G->vr_aggt_drop_at >= E (g_)->vr_ag_fall_hit_at;
		}
		ok = t0 && t1;
		// VR_AGGT_Name69(vr_aggt_case69), dropped ? sprintf("dropped at %.2f s", vr_aggt_drop_at - vr_aggt_t0) : "kept",
		t1 = qc::VR_AGGT_Name69 (G->vr_aggt_case69).bits ();
		if (dropped != 0.0f)
		{
			t0 = bi::sprintf (qstr::dropped_at_2f_s, G->vr_aggt_drop_at - G->vr_aggt_t0).bits ();
			ternary_77519 = QI (t0);
		}
		else
		{
			ternary_77519 = qstr::kept.id ();
			// g.vr_ag_fall_hit / u, g.vr_ag_fall_hit_at ? g.vr_ag_fall_hit_at - vr_aggt_t0 : -1, most / u, g.vr_ag_fall_fling / u,
		}
		t0 = E (g_)->vr_ag_fall_hit / u;
		if (E (g_)->vr_ag_fall_hit_at != 0.0f)
		{
			ternary_77520 = E (g_)->vr_ag_fall_hit_at - G->vr_aggt_t0;
		}
		else
		{
			ternary_77520 = -1.0f;
		}
		// g.vr_ag_fall_down / u);
		a = bi::sprintf (qstr::holdon_s_s_hardest_impact_1f,
		                 t1,
		                 ternary_77519,
		                 t0,
		                 ternary_77520,
		                 most / u,
		                 E (g_)->vr_ag_fall_fling / u,
		                 E (g_)->vr_ag_fall_down / u)
		        .id ();
		// VR_AGT_Check(strcat(a, ":"), ok);
		qc::VR_AGT_Check (Str (QI (bi::strcat (Str (a), qstr::colon).bits ())), ok);
		// vr_aggt_case69 = vr_aggt_case69 + 1;
		G->vr_aggt_case69 = G->vr_aggt_case69 + 1.0f;
		// vr_agt_step = cvar_hget(cvarh_scratch1) > 0 ? 9 : 0; // (after the falls, the chainsaw's three: VR_AGGT_Saw69)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			ternary_77521 = 9.0f;
		}
		else
		{
			ternary_77521 = 0.0f;
		}
		G->vr_agt_step = ternary_77521;
		// return;
		return;
	}
	// vr_aggt_case69 = 0;
	G->vr_aggt_case69 = 0.0f;
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_grab_test.qc:751
void VR_AGGT_Frame (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Frame);
	// if(t == 67 || t == 209)
	if ((t == 67.0f) || (t == 209.0f))
	{
		// vr_aggt_which = t == 209;
		G->vr_aggt_which = t == 209.0f;
		// VR_AGGT_Run();
		qc::VR_AGGT_Run ();
		// };
		return;
	}
	// else if(t == 68) { VR_AGGT_Dual68(); }
	if (t == 68.0f)
	{
		qc::VR_AGGT_Dual68 ();
		// };
		return;
	}
	// else if(t == 69) { VR_AGGT_Hold69(); }
	if (t == 69.0f)
	{
		qc::VR_AGGT_Hold69 ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_aggt_strike_ok ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_strike_ok (F (OFS_PARM0));
}
void ArraySet_vr_aggt_strike_ok ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_strike_ok (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_aggt_strike_n ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_strike_n (F (OFS_PARM0));
}
void ArraySet_vr_aggt_strike_n ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_strike_n (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_aggt_all_ok ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_all_ok (F (OFS_PARM0));
}
void ArraySet_vr_aggt_all_ok ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_all_ok (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_aggt_all_n ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_all_n (F (OFS_PARM0));
}
void ArraySet_vr_aggt_all_n ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_all_n (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGGT_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGGT_Wid (F (OFS_PARM0));
}
void VR_AGGT_Dual ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGGT_Dual (F (OFS_PARM0));
}
void VR_AGGT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGGT_Name (F (OFS_PARM0)).id ();
}
void VR_AGGT_StateName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGGT_StateName (F (OFS_PARM0)).id ();
}
void VR_AGGT_Target ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGGT_Target (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AGGT_Wanted ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGGT_Wanted ();
}
void VR_AGGT_GroupEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGT_GroupEnd ();
	QCPP_DONEG ();
}
void VR_AGGT_Next ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGGT_Next ();
}
void VR_AGGT_InState ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGGT_InState (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGGT_StepIn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGT_StepIn (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AGGT_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGT_Run ();
	QCPP_DONEG ();
}
void VR_AGGT_Dual68 ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGT_Dual68 ();
	QCPP_DONEG ();
}
void VR_AGGT_Saw69 ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGT_Saw69 ();
	QCPP_DONEG ();
}
void VR_AGGT_Name69 ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGGT_Name69 (F (OFS_PARM0)).id ();
}
void VR_AGGT_Hold69 ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGT_Hold69 ();
	QCPP_DONEG ();
}
void VR_AGGT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGT_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
