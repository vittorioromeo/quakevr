// vr_armedgrunt_grab_test.cpp -- the game code of QuakeC's vr_armedgrunt_grab_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_grab_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#include <stdio.h>

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
} // namespace fld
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
constexpr int kMostTries = 3; // of one point at a running foe, until your hand closes on its weapon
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
	int tries; // of this point so far without a press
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
	int ternary, ternary_77501;
	if (qc::VR_AGGT_Dual (G->vr_aggt_case) != 0.0f)
	{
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
	return E (g_)->vr_ag_prop;
}

// vr_armedgrunt_grab_test.qc:69
float VR_AGGT_Wanted ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Wanted);
	float c = qbi::cvar_hget (G->cvarh_scratch1);
	float s = qbi::cvar_hget (G->cvarh_scratch2);
	return ((c <= 0.0f) || (G->vr_aggt_case == (c - 1.0f))) && (s <= 0.0f || G->vr_aggt_state == (s - 1.0f)) &&
	       (G->vr_aggt_bt == G->vr_aggt_which);
}

// vr_armedgrunt_grab_test.qc:75
void VR_AGGT_GroupEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_GroupEnd);
	float n = ((((G->vr_aggt_tug + G->vr_aggt_yank) + G->vr_aggt_fast) + G->vr_aggt_off) + G->vr_aggt_knock) +
	          G->vr_aggt_none;
	if ((n + G->vr_aggt_nost) <= 0.0f)
	{
		// (a group not run)
		G->vr_aggt_nost = 0.0f;
		return;
	}
	float t0 = qc::VR_AGGT_Name (G->vr_aggt_case).bits ();
	float t2 = qc::VR_AGGT_StateName (G->vr_aggt_state).bits ();
	int a = bi::sprintf (qstr::grabtable_s_s_s_g_g,
	                     t0,
	                     t2,
	                     G->vr_aggt_bt != 0.0f ? qstr::bullet.id () : qstr::normal.id (),
	                     G->vr_aggt_tug + G->vr_aggt_yank,
	                     n)
	            .id ();
	int b = bi::sprintf (qstr::tug_g_at_once_g_too,
	                     G->vr_aggt_tug,
	                     G->vr_aggt_yank,
	                     G->vr_aggt_fast,
	                     G->vr_aggt_off,
	                     G->vr_aggt_knock,
	                     G->vr_aggt_none,
	                     G->vr_aggt_nost)
	            .id ();
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (a), Str (b)).bits ())));
	if (G->vr_aggt_state == 3.0f)
	{
		F (OFS_RETURN) = game::at (G->vr_aggt_strike_ok, G->vr_aggt_bt);
		game::ref (G->vr_aggt_strike_ok, G->vr_aggt_bt) = (F (OFS_RETURN) + G->vr_aggt_tug) + G->vr_aggt_yank;
		t0 = game::at (G->vr_aggt_strike_n, G->vr_aggt_bt) + n;
		game::ref (G->vr_aggt_strike_n, G->vr_aggt_bt) = t0;
	}
	else
	{
		F (OFS_RETURN) = game::at (G->vr_aggt_all_ok, G->vr_aggt_bt);
		game::ref (G->vr_aggt_all_ok, G->vr_aggt_bt) = (F (OFS_RETURN) + G->vr_aggt_tug) + G->vr_aggt_yank;
		t0 = game::at (G->vr_aggt_all_n, G->vr_aggt_bt) + n;
		game::ref (G->vr_aggt_all_n, G->vr_aggt_bt) = t0;
	}
	G->vr_aggt_tug = 0.0f;
	G->vr_aggt_yank = 0.0f;
	G->vr_aggt_fast = 0.0f;
	G->vr_aggt_off = 0.0f;
	G->vr_aggt_knock = 0.0f;
	G->vr_aggt_none = 0.0f;
	G->vr_aggt_nost = 0.0f;
}

// vr_armedgrunt_grab_test.qc:109
float VR_AGGT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Next);
	int ternary;
	bool t0;
	G->vr_aggt_pt = G->vr_aggt_pt + 1.0f;
	tr.tries = 0;
	if (G->vr_aggt_pt < qk::VR_AGGT_POINTS)
	{
		return 1.0f;
	}
	G->vr_aggt_pt = 0.0f;
	qc::VR_AGGT_GroupEnd ();
	do
	{
		frame.loop ();
		G->vr_aggt_state = G->vr_aggt_state + 1.0f;
		if (G->vr_aggt_state > 3.0f)
		{
			G->vr_aggt_state = 0.0f;
			G->vr_aggt_case = G->vr_aggt_case + 1.0f;
		}
		if (G->vr_aggt_case >= qk::VR_AGGT_CASES)
		{
			G->vr_aggt_case = 0.0f;
			G->vr_aggt_bt = G->vr_aggt_bt + 1.0f;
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
		if (G->vr_aggt_bt > 1.0f)
		{
			return 0.0f;
		}
		t0 = qc::VR_AGGT_Wanted () != 0.0f;
	} while (!t0);
	return 1.0f;
}

// vr_armedgrunt_grab_test.qc:145
float VR_AGGT_InState (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_InState);
	float t1;
	float t0 = qbi::vlen (
	    (E (g_)->origin - G->vr_aggt_last) - (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (g_)->origin.z - G->vr_aggt_last.z)));
	float sp = t0 / qbi::max_ (0.00100000005f, G->frametime);
	float melee = qc::VR_AG_Class (E (g_)->vr_ag_wid) == VR_AG_CLASS_MELEE;
	float d = qbi::vlen (E (g_)->origin - E (p)->origin);
	if (G->vr_aggt_state == 0.0f)
	{
		return G->time > (G->vr_aggt_t0 + 0.400000006f);
	}
	if (G->vr_aggt_state == 1.0f)
	{
		// (near enough to meet: you step in at most VR_AGGT_ROAM)
		t1 = d < 90.0f;
		return (sp > 40.0f) && t1 && !qc::VR_AG_Striking (g_);
	}
	if (G->vr_aggt_state == 2.0f)
	{
		t0 = (G->time > (G->vr_aggt_t0 + 0.5f)) && (d < 120.0f);
		t1 = sp < 20.0f;
		return t0 && t1 && !qc::VR_AG_Striking (g_) && (melee || (E (g_)->vr_ag_aimw > 0.5f));
	}
	if (melee != 0.0f)
	{
		return float ((E (g_)->vr_ag_act != 0.0f) && ((G->time - E (g_)->vr_ag_act_at) > 0.0299999993f));
	}
	return float (((G->time - E (g_)->vr_ag_kick_at) < 0.0500000007f) || (E (g_)->vr_ag_act != 0.0f));
}

// vr_armedgrunt_grab_test.qc:166
void VR_AGGT_StepIn (Ent p, Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_StepIn);
	qc::VR_AG_WeaponLine (w);
	glm::vec3 pt = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * (0.0500000007f + (G->vr_aggt_pt * 0.100000001f)));
	glm::vec3 to = pt - E (p)->origin;
	to.z = 0.0f;
	if (qbi::vlen (to) <= 26.0f)
	{
		return;
	}
	glm::vec3 at = E (p)->origin + (qbi::normalize (to) * (qbi::vlen (to) - 22.0f));
	glm::vec3 out = at - E (g_)->origin;
	out.z = 0.0f;
	if (qbi::vlen (out) < 36.0f)
	{
		at = E (g_)->origin + (qbi::normalize (out) * 36.0f);
		at.z = E (p)->origin.z;
	}
	glm::vec3 fromHome = at - G->vr_aggt_home;
	fromHome.z = 0.0f;
	if (qbi::vlen (fromHome) > qk::VR_AGGT_ROAM)
	{
		// (it went off: not followed; the try isn't counted. Walking about, the hands pressed the hall's
		G->vr_aggt_far = 1.0f;
		// wall buttons: its VR Calibration button opened the calibration and the run stood still an hour)
		return;
	}
	bi::setorigin (p, at);
}

// vr_agt_step after a point that ended without a press: a running foe may only have been on you first, so it comes at you
// again (kMostTries times in all; not in bullet time, where each wait is three times as long); then the next point, or the
// table's end.
static float afterNoPress ()
{
	QCPP_VM ();
	if (G->vr_aggt_state == 1.0f && G->vr_aggt_bt == 0.0f && ++tr.tries < kMostTries)
	{
		return 0.0f;
	}
	G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
	return qc::VR_AGGT_Next () != 0.0f ? 0.0f : 9.0f;
}

// vr_armedgrunt_grab_test.qc:194
void VR_AGGT_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Run);
	float t0, t2;
	int ternary_77533, ternary_77534;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		if ((G->vr_aggt_case == 0.0f) && (G->vr_aggt_state == 0.0f) && (G->vr_aggt_pt == 0.0f) && (G->vr_aggt_bt == 0.0f))
		{
			// (normal time between, whatever a run before left)
			G->vr_aggt_keepscale = 1.0f;
			G->vr_aggt_home = E (p)->origin;
			G->vr_aggt_all_ok[0] = 0.0f;
			G->vr_aggt_all_ok[1] = 0.0f;
			G->vr_aggt_all_n[0] = 0.0f;
			G->vr_aggt_all_n[1] = 0.0f;
			G->vr_aggt_strike_ok[0] = 0.0f;
			G->vr_aggt_strike_ok[1] = 0.0f;
			G->vr_aggt_strike_n[0] = 0.0f;
			G->vr_aggt_strike_n[1] = 0.0f;
			if (!QI (qc::VR_AGGT_Wanted ()))
			{
				// vr_aggt_pt = VR_AGGT_POINTS - 1;
				G->vr_aggt_pt = 9.0f;
				// (not run: not printed)
				G->vr_aggt_nost = -1.0f;
				if (!QI (qc::VR_AGGT_Next ()))
				{
					G->vr_agt_step = 9.0f;
					return;
				}
			}
			bi::cvar_set (qstr::vr_timescale,
			              Str (G->vr_aggt_bt != 0.0f ? qstr::n0_3.id () : bi::ftos (G->vr_aggt_keepscale).id ()));
			// (the hand put each frame on the moving weapon follows it)
			bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
			if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_debug)))
			{
				// (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
			}
		}
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::localcmd (qstr::grabmain_nl);
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// (no grab before its press)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		qc::VR_AGPT_Clear ();
		// (the steps in, a try's shoves: never wandered off over the map)
		bi::setorigin (Ent (p), G->vr_aggt_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_agt_weapon2 = qc::VR_AGGT_Dual (G->vr_aggt_case) != 0.0f ? qc::VR_AGGT_Wid (G->vr_aggt_case) : 0.0f;
		float dist = G->vr_aggt_state == 0.0f
		                 ? 60.0f
		                 : (G->vr_aggt_state == 1.0f ? 300.0f : (G->vr_aggt_state == 2.0f ? 90.0f : 60.0f));
		Ent (p).set (&qfields::flags,
		             G->vr_aggt_state == 0.0f ? (float)((int)E (p)->flags | (int)qk::FL_NOTARGET)
		                                      : E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		int t90 = qc::VR_AGT_Spawn (qc::VR_AGGT_Wid (G->vr_aggt_case), dist).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		G->vr_agt_weapon2 = 0.0f;
		// (hunting you once it has started: walkmonster_start_go, its takedamage)
		G->vr_aggt_hunted = 0.0f;
		G->vr_aggt_far = 0.0f;
		G->vr_aggt_t0 = G->time;
		G->vr_aggt_last = E (g_)->origin;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 9.0f)
	{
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
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		float i = 0.0f;
		while (frame.turn () && (i < 2.0f))
		{
			if (game::at (G->vr_aggt_strike_n, i) > 0.0f)
			{
				int ternary_77509 = i != 0.0f ? qstr::bullet_time.id () : qstr::normal_time.id ();
				t0 = game::at (G->vr_aggt_strike_ok, i);
				float t91 = game::at (G->vr_aggt_strike_n, i);
				qc::VR_AGT_Print (
				    Str (QI (bi::sprintf (qstr::grabtable_s_striking_g_g_taken, ternary_77509, t0, t91).bits ())));
			}
			if (game::at (G->vr_aggt_all_n, i) > 0.0f)
			{
				int ternary_77510 = i != 0.0f ? qstr::bullet_time.id () : qstr::normal_time.id ();
				t0 = game::at (G->vr_aggt_all_ok, i);
				F (OFS_RETURN) = game::at (G->vr_aggt_all_n, i);
				bi::sprintf (qstr::grabtable_s_idle_ready_and_running, ternary_77510, t0, F (OFS_RETURN));
				t0 = F (OFS_RETURN);
				float t1 = game::at (G->vr_aggt_all_ok, i);
				t2 = 0.899999976f * game::at (G->vr_aggt_all_n, i);
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 >= t2));
			}
			i = i + 1.0f;
		}
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::localcmd (qstr::grabmain_nl);
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) == 0.5f)
		{
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0);
		}
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		G->vr_aggt_case = 0.0f;
		G->vr_aggt_state = 0.0f;
		G->vr_aggt_pt = 0.0f;
		G->vr_aggt_bt = 0.0f;
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		return;
	}
	int w = qc::VR_AGGT_Target (Ent (g_)).ofs ();
	if (G->vr_agt_step == 1.0f)
	{
		if (QCPP_ENOT (w) || (E (g_)->health <= 0.0f))
		{
			G->vr_agt_step = afterNoPress ();
			return;
		}
		if (!QI (G->vr_aggt_hunted))
		{
			if (!QI (E (g_)->takedamage))
			{
				// (not started yet)
				return;
			}
			G->vr_aggt_hunted = 1.0f;
			if (G->vr_aggt_state > 0.0f)
			{
				qc::VR_AGT_Hunt (Ent (g_));
			}
			G->vr_aggt_t0 = G->time;
		}
		float in = qc::VR_AGGT_InState (Ent (g_), Ent (p));
		G->vr_aggt_last = E (g_)->origin;
		if (!QI (in))
		{
			if (G->time > (G->vr_aggt_t0 + 6.0f))
			{
				G->vr_agt_step = afterNoPress ();
			}
			return;
		}
		qc::VR_AGGT_StepIn (Ent (p), Ent (g_), Ent (w));
		G->vr_aggt_track = 0.0f;
		tr.frames = 0;
		G->vr_agt_step = 2.0f;
	}
	else if (G->vr_agt_step == 2.0f)
	{
		if (!w)
		{
			G->vr_aggt_knock = G->vr_aggt_knock + 1.0f;
			int t92 = qc::VR_AGGT_Name (G->vr_aggt_case).id ();
			t0 = QF (t92);
			int t93 = qc::VR_AGGT_StateName (G->vr_aggt_state).id ();
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::grabtry_s_s_s_its_weapon,
			                                        t0,
			                                        QF (t93),
			                                        G->vr_aggt_bt != 0.0f ? qstr::bullet.id () : qstr::normal.id ())
			                               .bits ())));
			bi::localcmd (qstr::grabmain_nl);
			G->vr_agt_step = qc::VR_AGGT_Next () != 0.0f ? 0.0f : 9.0f;
			return;
		}
		// (it moved off: you follow)
		const glm::vec3 stood = E (p)->origin;
		qc::VR_AGGT_StepIn (Ent (p), Ent (g_), Ent (w));
		tr.frames++;
		if (E (p)->origin != stood && G->vr_aggt_track > kSettled && tr.frames < kMostFrames)
		{
			G->vr_aggt_track = kSettled; // (the hand settles on it from where you stand now)
		}
	}
	float f = 0.0500000007f + (G->vr_aggt_pt * 0.100000001f);
	// if(vr_agt_step == 2 && vr_aggt_track == VR_AGGT_TRACK - 1)
	if ((G->vr_agt_step == 2.0f) && (G->vr_aggt_track == 11.0f))
	{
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
	if (G->vr_aggt_track >= 3.0f && !swung)
	{
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm,
		                           f,
		                           qc::VR_AGGT_Dual (G->vr_aggt_case) != 0.0f ? qstr::left.id () : qstr::either.id ()));
	}
	G->vr_aggt_track = G->vr_aggt_track + 1.0f;
	if ((G->vr_agt_step == 2.0f) && G->vr_aggt_far)
	{
		G->vr_agt_step = afterNoPress ();
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		qc::VR_AG_WeaponLine (Ent (w));
		float near_ = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb) <= 5.0f &&
		              tr.rest >= kRest;
		if ((G->vr_aggt_track < qk::VR_AGGT_TRACK) || ((!near_) && (G->vr_aggt_track < qk::VR_AGGT_TRACK_MOST)))
		{
			return;
		}
		if (!QI (near_))
		{
			G->vr_agt_step = afterNoPress ();
			return;
		}
		tr.act = E (g_)->vr_ag_act;
		G->vr_aggt_gap = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		qc::VR_AG_WeaponLine (Ent (w));
		G->vr_aggt_line = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 1.0f)
		{
			bi::sprintf (qstr::grabpress_hand_v_its_line_v, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb, E (w)->origin);
			t0 = F (OFS_RETURN);
			bi::sprintf (qstr::you_at_v_it_at_v, E (p)->origin, E (g_)->origin, E (g_)->absmin, E (g_)->absmax);
			qc::VR_AGT_Print (Str (QI (bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ())));
			bi::tracebox (E (p)->origin + glm::vec3 (0.0f, 0.0f, 8.0f),
			              glm::vec3 (-1.0f, -1.0f, -1.0f),
			              glm::vec3 (1.0f, 1.0f, 1.0f),
			              E (w)->origin,
			              0.0f,
			              Ent (p));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::grabpress_a_box_from_your_chest,
			                 G->trace_fraction,
			                 E (G->trace_ent)->classname.bits (),
			                 E (G->trace_ent)->takedamage,
			                 E (G->trace_ent)->solid,
			                 float (G->trace_ent.ofs () == g_))
			        .bits ())));
		}
		G->vr_aggt_reach = qbi::vlen (E (p)->handpos - (E (p)->origin + E (p)->view_ofs));
		G->vr_aggt_dt = qbi::vlen (E (w)->origin - E (w)->vr_ag_was_o1);
		glm::vec3 ko = E (w)->origin;
		glm::vec3 ka = E (w)->angles;
		Ent (w).set (&qfields::origin, E (w)->vr_ag_was_o1);
		Ent (w).set (&qfields::angles, E (w)->vr_ag_was_a1);
		qc::VR_AG_WeaponLine (Ent (w));
		G->vr_aggt_line1 = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
		Ent (w).set (&qfields::origin, ko);
		Ent (w).set (&qfields::angles, ka);
		G->vr_aggt_fast0 = G->vr_ag_grab_fast;
		G->vr_aggt_dis0 = E (g_)->vr_ag_disarms;
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		bi::localcmd (qstr::grabmain_nl_2);
		// (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		G->vr_aggt_press = G->time;
		G->vr_agt_step = 3.0f;
		return;
	}
	float tug = E (g_)->vr_ag_tug_pl.ofs () == p;
	t0 = E (p)->weapon;
	float yank = t0 == qc::VR_AGGT_Wid (G->vr_aggt_case);
	float knocked = ((!tug) && !yank) && E (g_)->vr_ag_disarms > G->vr_aggt_dis0;
	// (yanked: in your hand a frame after it left its)
	if ((!tug) && !yank && (G->time < (G->vr_aggt_press + 0.150000006f)))
	{
		return;
	}
	if (G->vr_aggt_state == 1.0f)
	{
		tr.ran[int (G->vr_aggt_case) & 7]++;
	}
	if (tug != 0.0f)
	{
		G->vr_aggt_tug = G->vr_aggt_tug + 1.0f;
	}
	else if (yank != 0.0f)
	{
		G->vr_aggt_yank = G->vr_aggt_yank + 1.0f;
	}
	else if (knocked != 0.0f)
	{
		G->vr_aggt_knock = G->vr_aggt_knock + 1.0f;
	}
	else if (G->vr_ag_grab_fast > G->vr_aggt_fast0)
	{
		G->vr_aggt_fast = G->vr_aggt_fast + 1.0f;
	}
	else if (G->vr_aggt_gap > 0.0f)
	{
		G->vr_aggt_off = G->vr_aggt_off + 1.0f;
	}
	else
	{
		G->vr_aggt_none = G->vr_aggt_none + 1.0f;
	}
	if ((qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 1.0f) || ((!tug) && (!yank)))
	{
		int t94 = qc::VR_AGGT_Name (G->vr_aggt_case).id ();
		t0 = QF (t94);
		int t95 = qc::VR_AGGT_StateName (G->vr_aggt_state).id ();
		t2 = QF (t95);
		int ternary_77532 = G->vr_aggt_bt != 0.0f ? qstr::bullet.id () : qstr::normal.id ();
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
				ternary_77534 = knocked != 0.0f
				                    ? qstr::knocked.id ()
				                    : (G->vr_ag_grab_fast > G->vr_aggt_fast0
				                           ? qstr::too_fast.id ()
				                           : (G->vr_aggt_gap > 0.0f ? qstr::fist_off.id () : qstr::nothing.id ()));
			}
			ternary_77533 = ternary_77534;
		}
		int a = bi::sprintf (qstr::grabtry_s_s_s_2f_s, t0, t2, ternary_77532, f, ternary_77533).id ();
		int b = bi::sprintf (qstr::fist_1f_cm_off_it_at,
		                     G->vr_aggt_gap,
		                     G->vr_aggt_line,
		                     G->vr_aggt_line1,
		                     G->vr_aggt_reach,
		                     tr.act,
		                     G->vr_aggt_dt,
		                     qbi::vlen (E (p)->velocity))
		            .id ();
		qc::VR_AGT_Print (Str (QI (bi::strcat (Str (a), Str (b)).bits ())));
	}
	if (E (g_)->vr_ag_tug_pl)
	{
		qc::VR_AG_TugEnd (Ent (g_), 0.0f, qstr::test);
	}
	bi::localcmd (qstr::grabmain_nl);
	G->vr_agt_step = qc::VR_AGGT_Next () != 0.0f ? 0.0f : 9.0f;
}

// vr_armedgrunt_grab_test.qc:442
void VR_AGGT_Dual68 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Dual68);
	float t4;
	float t0;
	int ternary_77525 = I (77525); // (read before written on a path: the VM's slot)
	int t3;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_aggt_leg == 0.0f)
		{
			bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
			qc::VR_AGPT_Clear ();
			G->vr_agt_weapon2 = WID_NAILGUN;
			int t90 = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f).ofs ();
			g_ = t90;
			G->vr_agt_grunt = Ent (t90);
			G->vr_agt_weapon2 = 0.0f;
			G->vr_aggt_spot = E (g_)->origin;
		}
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::localcmd (qstr::grabmain_nl);
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		G->vr_ag_tug_test_force = 0.0f;
		G->vr_aggt_t0 = G->time;
		G->vr_aggt_track = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if ((!E (g_)->takedamage) || E (g_)->vr_knockdown || (G->time < (G->vr_aggt_t0 + 0.400000006f)))
		{
			if (G->time > (G->vr_aggt_t0 + 6.0f))
			{
				qc::VR_AGT_Check (qstr::dual_tug_it_never_stood_ready, 0.0f);
				G->vr_agt_step = 9.0f;
			}
			return;
		}
		if ((G->vr_aggt_leg == 1.0f) && (G->vr_aggt_track == 0.0f))
		{
			bi::setorigin (Ent (g_), G->vr_aggt_spot);
			Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::vectoyaw (E (p)->origin - E (g_)->origin);
			QSETF (g_, fld::angles_y, 731216, F (OFS_RETURN));
		}
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm_2,
		                           G->vr_aggt_leg == 0.0f ? qstr::left.id () : qstr::either.id ()));
		G->vr_aggt_track = G->vr_aggt_track + 1.0f;
		if (G->vr_aggt_track < qk::VR_AGGT_TRACK)
		{
			return;
		}
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		bi::localcmd (qstr::grabmain_nl_2);
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		G->vr_aggt_press = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		float tug = E (g_)->vr_ag_tug_pl.ofs () == p;
		if (!tug && (G->time < (G->vr_aggt_press + 0.150000006f)))
		{
			return;
		}
		float want = G->vr_aggt_leg == 0.0f ? WID_NAILGUN : WID_SHOTGUN;
		float other = G->vr_aggt_leg == 0.0f ? (E (g_)->vr_ag_prop2 ? E (E (g_)->vr_ag_prop2)->weapon : -1.0f) : -1.0f;
		int ternary_77508 = G->vr_aggt_leg == 0.0f ? qstr::left.id () : qstr::right.id ();
		int ternary_77509 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id ();
		t0 = E (g_)->vr_ag_prop.bits ();
		int ternary_77510 = other >= 0.0f ? QI (qc::VR_AGT_Name (other).bits ()) : qstr::nothing.id ();
		t0 = bi::sprintf (qstr::dual_tug_s_a_tug_g, ternary_77508, tug, ternary_77509, E (QI (t0))->vr_ag_left, ternary_77510)
		         .bits ();
		t3 = QI (tug && (E (E (g_)->vr_ag_prop)->weapon == want));
		if (t3)
		{
			t4 = (G->vr_aggt_leg == 1.0f) || ((other == WID_SHOTGUN) && E (E (g_)->vr_ag_prop)->vr_ag_left);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (QF (t3) && t4));
		if (!tug || qbi::cvar_hget (G->cvarh_vr_agrunt_debug))
		{
			// vector hp = VRGetEntHandPos(p, cVR_MainHand);
			glm::vec3 hp = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
			glm::vec3 hg = bi::disarmhull (E (g_)->vr_ag_prop, 0.0f, hp, hp, 0.0f);
			glm::vec3 hm = bi::disarmhull (E (g_)->vr_ag_prop,
			                               20.0f,
			                               glm::vec3 (0.0f, 0.0f, 0.0f),
			                               glm::vec3 (0.0f, 0.0f, 0.0f),
			                               0.0f);
			F (OFS_RETURN) = qbi::vlen (hp - E (E (g_)->vr_ag_prop)->origin);
			QSETV (OFS_PARM0, hm - E (E (g_)->vr_ag_prop)->origin);
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (731354, 1, 11); // vlen
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::dual_tug_the_hand_1f_off, hg.x, hg.z, t0, F (OFS_RETURN)).bits ())));
			t0 = E (g_)->vr_ag_prop.bits ();
			float t92 = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::dual_tug_the_hand_at_v, hp, hm, E (QI (t0))->origin, t92).bits ())));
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
		if (!QI (tug))
		{
			G->vr_agt_step = 9.0f;
			return;
		}
		G->vr_ag_tug_test_force = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 1.29999995f;
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if ((E (g_)->vr_ag_tug_pl.ofs () == p) && (G->time < (G->vr_aggt_press + 3.0f)))
		{
			return;
		}
		G->vr_ag_tug_test_force = 0.0f;
		float yours = G->vr_aggt_leg == 0.0f ? WID_NAILGUN : WID_SHOTGUN;
		int ternary_77522 = G->vr_aggt_leg == 0.0f ? qstr::left.id () : qstr::right.id ();
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		bi::sprintf (qstr::dual_tug_s_won_s_yours,
		             ternary_77522,
		             G->vr_ag_tug_why,
		             QI (F (OFS_RETURN)),
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id (),
		             E (g_)->vr_ag_prop2 ? qstr::and_more.id () : qstr::empty.id ());
		// p.weapon == yours && (vr_aggt_leg == 1 ? !g.vr_ag_prop : (g.vr_ag_prop.weapon == WID_SHOTGUN && !g.vr_ag_prop2)));
		t0 = E (p)->weapon == yours;
		t3 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			ternary_77525 = G->vr_aggt_leg == 1.0f
			                    ? QI (QCPP_ENOT (E (g_)->vr_ag_prop))
			                    : QI ((E (E (g_)->vr_ag_prop)->weapon == 4.0f) && QCPP_ENOT (E (g_)->vr_ag_prop2));
		}
		qc::VR_AGT_Check (Str (t3), float (t0 && QF (ternary_77525)));
		G->vr_aggt_leg = G->vr_aggt_leg + 1.0f;
		G->vr_agt_step = G->vr_aggt_leg > 1.0f ? 9.0f : 0.0f;
		return;
	}
	G->vr_ag_tug_test_force = 0.0f;
	G->vr_aggt_leg = 0.0f;
	bi::localcmd (qstr::grabmain_nl);
	qc::VR_AGPT_EmptyHand (Ent (p));
	qc::VR_AGPT_Clear ();
	bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
	bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_grab_test.qc:579
void VR_AGGT_Saw69 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Saw69);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_aggt_case69 - qk::VR_AGGT_CASES69;
	if (G->vr_agt_step == 0.0f)
	{
		Ent (p).set (&qfields::flags,
		             c == 2.0f ? (float)((int)E (p)->flags | (int)qk::FL_NOTARGET)
		                       : E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		qc::VR_AGPT_Clear ();
		int t90 = qc::VR_AGT_Spawn (WID_CHAINSAW, 120.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		G->vr_aggt_t0 = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || (G->time < (G->vr_aggt_t0 + 0.300000012f)))
		{
			return;
		}
		if (c < 2.0f)
		{
			qc::VR_AGT_Hunt (Ent (g_));
		}
		G->vr_aggt_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	float t0 = G->vr_agt_step == 2.0f;
	if (QI (t0))
	{
		if (G->time < (G->vr_aggt_t0 + 0.200000003f))
		{
			// (a moment hunting you)
			return;
		}
		if (c == 1.0f)
		{
			qc::VR_AG_Disarm (Ent (g_), E (g_)->origin - E (p)->origin, 120.0f, qstr::the_test_s_blow);
			// (not gibbed: its gibs flew into the next one's weapon and disarmed it)
		}
		else
		{
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 1.0f);
		}
		G->vr_agt_step = 3.0f;
		return;
	}
	int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn ())
	{
		if (w)
		{
			t0 = E (w)->weapon != WID_CHAINSAW;
		}
		t0 = QF (w) && t0;
		if (!QI (t0))
			break;
		w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
	}
	t0 = QCPP_ENOT (w) && G->time < (G->vr_aggt_t0 + 3.0f);
	if (QI (t0))
	{
		// (dropped in its death frames)
		return;
	}
	if (w)
	{
		t0 = (float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_SAW_RUNNING) != 0.0f;
	}
	float running = QF (w) && t0;
	int ternary_77505 = c == 0.0f ? qstr::of_one_fighting_you_killed.id ()
	                              : (c == 1.0f ? qstr::of_one_fighting_you_disarmed.id ()
	                                           : qstr::of_one_that_never_saw_you.id ());
	bi::sprintf (qstr::holdon_chainsaw_s_dropped_g_running,
	             ternary_77505,
	             float (w != G->world.ofs ()),
	             running,
	             w ? E (E (w)->weaponinst)->wi_clip : -1.0f);
	t0 = w != G->world.ofs ();
	float t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = running == (c < 2.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	G->vr_aggt_case69 = G->vr_aggt_case69 + 1.0f;
	// vr_agt_step = vr_aggt_case69 >= VR_AGGT_CASES69 + 3 ? 9 : 0;
	G->vr_agt_step = G->vr_aggt_case69 >= 10.0f ? 9.0f : 0.0f;
}

// vr_armedgrunt_grab_test.qc:640
Str VR_AGGT_Name69 (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Name69);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	if (c == 0.0f)
	{
		ternary = qstr::shoved_over.id ();
		return Str (ternary);
	}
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
	float t0, t1;
	int ternary_77519;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float u = qc::VRMetersToUnits ();
	if ((G->vr_aggt_case69 >= qk::VR_AGGT_CASES69) && (G->vr_aggt_case69 < 10.0f) && (G->vr_agt_step < 9.0f))
	{
		qc::VR_AGGT_Saw69 ();
		return;
	}
	if (G->vr_agt_step == 0.0f)
	{
		if (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f)
		{
			// (that case alone)
			G->vr_aggt_case69 = qbi::cvar_hget (G->cvarh_scratch1) - 1.0f;
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		qc::VR_AGPT_Clear ();
		int t90 = qc::VR_AGT_Spawn (WID_SHOTGUN, 80.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		// (a throw's or a landing's impact damage, vr_ragimpact.qc, never kills it: a death drops it anyway)
		Ent (g_).set (&qfields::health, 400.0f);
		G->vr_aggt_t0 = G->time;
		G->vr_aggt_drop_at = 0.0f;
		G->vr_aggt_still = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || (G->time < (G->vr_aggt_t0 + 0.300000012f)))
		{
			// (started)
			return;
		}
		if (E (g_)->vr_wp_pack)
		{
			// (a worn pack torn off by the landing can hit its weapon: another rule)
			bi::remove (E (g_)->vr_wp_pack);
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		glm::vec3 back = G->v_forward * -1.0f;
		float c = G->vr_aggt_case69;
		float r = 0.0f;
		int oldself = G->self.ofs ();
		if ((c == 0.0f) || (c == 6.0f))
		{
			qc::VR_Knockdown_Start (Ent (g_));
			r = bi::ragdollshovetopple (Ent (g_), back, 1.0f, 0.0f, 40.0f);
		}
		else if ((c == 1.0f) || (c == 2.0f))
		{
			G->self = Ent (p);
			r = qc::VR_FoeGrab_Lift (Ent (g_), qbi::cvar_hget (G->cvarh_vr_foegrab_lift_up), 2.0f);
			G->self = Ent (oldself);
		}
		else if (c == 3.0f)
		{
			G->self = Ent (p);
			r = qc::VR_FoeGrab_Throw (Ent (g_), E (g_)->angles.y + 90.0f, -1.0f);
			G->self = Ent (oldself);
		}
		else
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_weight);
			r = qc::VR_KdTrig_Bump (qk::VR_KDT_TACKLE, Ent (g_), Ent (p), t1, back, c == 4.0f ? 1.0f : 2.0f, qstr::the_test_s_charge);
		}
		int t91 = qc::VR_AGGT_Name69 (c).id ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::holdon_s_begun_g_down_g, QF (t91), r, E (g_)->vr_knockdown).bits ())));
		G->vr_aggt_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		float t = G->time - G->vr_aggt_t0;
		if (!G->vr_aggt_drop_at && QCPP_ENOT (E (g_)->vr_ag_prop))
		{
			G->vr_aggt_drop_at = G->time;
		}
		if ((((G->vr_aggt_case69 == 2.0f) || (G->vr_aggt_case69 == 6.0f)) && (t >= 0.349999994f)) &&
		    (t - G->frametime) < 0.349999994f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			bi::ragdollfling (Ent (g_),
			                  G->vr_aggt_case69 == 2.0f
			                      ? glm::vec3 (0.0f, 0.0f, -8.0f) * u
			                      : (((G->v_forward * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.300000012f)) * 8.0f) * u);
		}
		G->vr_aggt_still = E (g_)->vr_knockdown && (qbi::vlen (E (g_)->vr_ag_fall_v) < 10.0f) && (t > 0.5f)
		                       ? G->vr_aggt_still + 1.0f
		                       : 0.0f;
		if ((G->vr_aggt_still < 15.0f) && (t < 4.0f) && E (g_)->vr_knockdown)
		{
			return;
		}
		float most = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact) * u;
		float dropped = G->vr_aggt_drop_at > 0.0f;
		float hard = E (g_)->vr_ag_fall_hit >= most;
		float ok = (dropped == hard) && (!dropped || G->vr_aggt_drop_at >= E (g_)->vr_ag_fall_hit_at);
		t1 = qc::VR_AGGT_Name69 (G->vr_aggt_case69).bits ();
		if (dropped != 0.0f)
		{
			t0 = bi::sprintf (qstr::dropped_at_2f_s, G->vr_aggt_drop_at - G->vr_aggt_t0).bits ();
			ternary_77519 = QI (t0);
		}
		else
		{
			ternary_77519 = qstr::kept.id ();
		}
		t0 = E (g_)->vr_ag_fall_hit / u;
		float ternary_77520 = E (g_)->vr_ag_fall_hit_at != 0.0f ? E (g_)->vr_ag_fall_hit_at - G->vr_aggt_t0 : -1.0f;
		int a = bi::sprintf (qstr::holdon_s_s_hardest_impact_1f,
		                     t1,
		                     ternary_77519,
		                     t0,
		                     ternary_77520,
		                     most / u,
		                     E (g_)->vr_ag_fall_fling / u,
		                     E (g_)->vr_ag_fall_down / u)
		            .id ();
		qc::VR_AGT_Check (Str (QI (bi::strcat (Str (a), qstr::colon).bits ())), ok);
		G->vr_aggt_case69 = G->vr_aggt_case69 + 1.0f;
		// (after the falls, the chainsaw's three: VR_AGGT_Saw69)
		G->vr_agt_step = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f ? 9.0f : 0.0f;
		return;
	}
	G->vr_aggt_case69 = 0.0f;
	qc::VR_AGPT_Clear ();
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_grab_test.qc:751
void VR_AGGT_Frame (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGT_Frame);
	if ((t == 67.0f) || (t == 209.0f))
	{
		G->vr_aggt_which = t == 209.0f;
		qc::VR_AGGT_Run ();
		return;
	}
	if (t == 68.0f)
	{
		qc::VR_AGGT_Dual68 ();
		return;
	}
	if (t == 69.0f)
	{
		qc::VR_AGGT_Hold69 ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
