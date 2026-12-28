// vr_dirparry_test.cpp -- the game code of QuakeC's vr_dirparry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_util.h"
#include "gview/vr_dirparry_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"
#include "decls/vr_melee.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DRPT_Name = 21071;
constexpr int VR_DRPT_Knight = 21072;
constexpr int VR_DRPT_Geo = 21073;
constexpr int VR_DRPT_LineWid = 21074;
constexpr int VR_DRPT_Kind = 21075;
constexpr int VR_DRPT_Wants = 21076;
constexpr int VR_DRPT_World = 21078;
constexpr int VR_DRPT_Solve = 21079;
constexpr int VR_DRPT_Apply = 21080;
constexpr int VR_DRPT_TimingCurve = 21081;
constexpr int VR_DRPT_End = 21082;
constexpr int VR_DRPT_Judge = 21083;
constexpr int VR_DRPT_BKind = 21084;
constexpr int VR_DRPT_BRole = 21085;
constexpr int VR_DRPT_BMark = 21086;
constexpr int VR_DRPT_BName = 21087;
constexpr int VR_DRPT_BStart = 21088;
constexpr int VR_DRPT_BFrame = 21089;
constexpr int VR_DRPT_Frame = 21090;
constexpr int demon1_atta1 = 4977;
constexpr int dog_atta1 = 5047;
constexpr int knight_atk1 = 5545;
constexpr int ogre_swing1 = 5643;
constexpr int ogre_smash1 = 5657;
constexpr int sham_smash1 = 5922;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_dog_s_bite {73282}; // "a dog's bite"
constexpr game::StrImm a_fiend_s_claw {73280}; // "a fiend's claw"
constexpr game::StrImm a_fiend_s_leap {73284}; // "a fiend's leap"
constexpr game::StrImm a_knight_s_blow_as_it {73283}; // "a knight's blow as it stands"
constexpr game::StrImm a_knight_s_chop {73277}; // "a knight's chop"
constexpr game::StrImm a_shambler_s_smash {73281}; // "a shambler's smash"
constexpr game::StrImm an_armed_grunt_s_overhead {73285}; // "an armed grunt's overhead"
constexpr game::StrImm an_ogre_s_smash {73279}; // "an ogre's smash"
constexpr game::StrImm an_ogre_s_swing {73278}; // "an ogre's swing"
constexpr game::StrImm contact_distance_past_its_gap_overhead {
    73249}; // "contact distance past its gap: overhead vs your sword lev..."
constexpr game::StrImm dirparry_run_on_s_needs_map {73310}; // "dirparry: run on %s: needs map vrtesthall first"
constexpr game::StrImm dirparry_s_its_line_1f_long {73301}; // "dirparry %s: its line %.1f long, along (to you, up) [%.2f..."
constexpr game::StrImm dirparry_s_s_expected_s {73274}; // "dirparry %s: %s; expected %s"
constexpr game::StrImm dirparry_s_s_reference_hurt_g {73308}; // "dirparry %s: %s; reference hurt %g"
constexpr game::StrImm dirparry_s_timed_out_no_monster {73299}; // "dirparry %s: timed out (no monster)"
constexpr game::StrImm dirparry_s_timed_out_takedamage_g {73314}; // "dirparry %s: timed out (takedamage %g, weapon %g)"
constexpr game::StrImm dirparry_s_timed_out_weapon_g {73298}; // "dirparry %s: timed out (weapon %g, want %g, its line %.1f)"
constexpr game::StrImm dirparry_s_timed_out_weapon_g_2 {73312}; // "dirparry %s: timed out (weapon %g, want %g, its line %.1f..."
constexpr game::StrImm dirparry_test_weapon_g_its_line {73313}; // "dirparry test: weapon %g, its line in the hand %v .. %v, ..."
constexpr game::StrImm dirparry_the_timing_s_share_his {73259}; // "dirparry the timing's share (his rule, 2026-11-15): well ..."
constexpr game::StrImm dirparryshot_case_g_s_line_mid {73317}; // "dirparryshot: case %g's line mid-strike, close"
constexpr game::StrImm dirparryshot_case_g_s_line_mid_2 {73318}; // "dirparryshot: case %g's line mid-strike"
constexpr game::StrImm dirparryshot_s {73300}; // "dirparryshot: %s"
constexpr game::StrImm dirparryshot_s_its_saw_at_rest {73303}; // "dirparryshot: %s, its saw at rest"
constexpr game::StrImm dirparryshot_the_strike_s_verdict_held {73268}; // "dirparryshot: the strike's verdict held"
constexpr game::StrImm enemy_melee_speed_0_5_overhead {73250}; // "Enemy Melee Speed 0.5: overhead vs your fists"
constexpr game::StrImm enemy_melee_speed_0_5_overhead_2 {73251}; // "Enemy Melee Speed 0.5: overhead vs your sword level across"
constexpr game::StrImm horizontal_vs_your_fists_reference {73241}; // "horizontal vs your fists (reference)"
constexpr game::StrImm horizontal_vs_your_sword_level_across {73245}; // "horizontal vs your sword level across"
constexpr game::StrImm horizontal_vs_your_sword_upright {73244}; // "horizontal vs your sword upright"
constexpr game::StrImm hurt_g_at_2f_s_directional {73304}; // "hurt %g at %.2f s, directional parries %g, sparks %g, rea..."
constexpr game::StrImm hurt_g_directional_parries_g_early {73261}; // "hurt %g, directional parries %g (early, all cases so far:..."
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm overhead_straight_down_vs_your {73243}; // "overhead (straight down) vs your sword upright"
constexpr game::StrImm overhead_vs_a_shotgun_s_barrel {73246}; // "overhead vs a shotgun's barrel level across"
constexpr game::StrImm overhead_vs_your_fists_reference {73240}; // "overhead vs your fists (reference)"
constexpr game::StrImm overhead_vs_your_sword_level_across {73242}; // "overhead vs your sword level across"
constexpr game::StrImm overhead_vs_your_sword_level_across_2 {73247}; // "overhead vs your sword level across, 40 units to the side"
constexpr game::StrImm parried_no_damage_sparks_at_the {73275}; // "parried, no damage, sparks at the meeting"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_contact_distance_s_case_7 {73269}; // "%s; contact distance %s (case 7: %.1f units apart)"
constexpr game::StrImm s_held_early_s_2f_s {73307}; // "%s; held early's %.2f s"
constexpr game::StrImm s_hurt_g_at_3f_s {73271}; // "%s; hurt %g at %.3f s (x%.3f; full speed: %g)"
constexpr game::StrImm s_its_length_3f_s_x {73270}; // "%s; its length %.3f s (x%.3f), its end %.2f s (x%.2f)"
constexpr game::StrImm s_its_line_measured_on_g {73272}; // "%s; its line measured on %g frames, its ends at worst %.2..."
constexpr game::StrImm s_its_way_2f_2f_2f {73265}; // "%s, its way [%.2f %.2f %.2f] (%.2f s)"
constexpr game::StrImm s_last_score_2f_0f_deg {73262}; // "%s; last: score %.2f, %.0f deg off square, gap %.1f"
constexpr game::StrImm s_last_score_2f_0f_deg_2 {73305}; // "%s; last: score %.2f, %.0f deg off square, gap %.1f, %.2f s"
constexpr game::StrImm s_sparks_1f_units_off_your {73273}; // "%s; sparks %.1f units off your line, %.1f off its blade"
constexpr game::StrImm s_square_up_2f_g_lines {73302}; // "%s, square (up) %.2f; %g lines at its blow"
constexpr game::StrImm s_the_view_took_g_readings {73267}; // "%s; the view took %g readings, %g a strike's verdict"
constexpr game::StrImm s_timing_x_2f_in_place {73306}; // "%s; timing x%.2f (in place %.2f s before, %.2f s late), i..."
constexpr game::StrImm s_towards_you_its_left_up {73264}; // "%s; (towards you, its left, up) its blade [%.2f %.2f %.2f]"
constexpr game::StrImm s_vs_s {73286}; // "%s vs %s"
constexpr game::StrImm s_your_line_2f_2f_2f {73266}; // "%s, your line [%.2f %.2f %.2f]"
constexpr game::StrImm s_your_line_along_the_axis {73263}; // "%s; your line along the axis %.3f, its middle %.1f units ..."
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm show_directional_parry_on_overhead_vs {73248}; // "Show Directional Parry on: overhead vs your sword level a..."
constexpr game::StrImm the_blow_lands {73276}; // "the blow lands"
constexpr game::StrImm the_line_on_the_drawn_weapon {73252}; // "the line on the drawn weapon: a grunt's sword, swings 0-3"
constexpr game::StrImm the_line_on_the_drawn_weapon_2 {73253}; // "the line on the drawn weapon: a grunt's axe, swings 0-3"
constexpr game::StrImm the_line_on_the_drawn_weapon_3 {73254}; // "the line on the drawn weapon: an armed knight's sword, sw..."
constexpr game::StrImm the_line_on_the_drawn_weapon_4 {73255}; // "the line on the drawn weapon: a grunt's Mjolnir, swings 0-3"
constexpr game::StrImm the_line_on_the_drawn_weapon_5 {73256}; // "the line on the drawn weapon: a grunt's chainsaw, swings ..."
constexpr game::StrImm the_line_on_the_drawn_weapon_6 {73257}; // "the line on the drawn weapon: a grunt's crowbar (AD), swi..."
constexpr game::StrImm the_line_on_the_drawn_weapon_7 {73258}; // "the line on the drawn weapon: a grunt's super axe (AD), s..."
constexpr game::StrImm tune_vr_dirparry_contact_g_nl {73260}; // "tune vr_dirparry_contact %g\ntune vr_dirparry_through_mon..."
constexpr game::StrImm tune_vr_dirparry_contact_g_nl_2 {73296}; // "tune vr_dirparry_contact %g\n"
constexpr game::StrImm tune_vr_dirparry_through_monster_g {73297}; // "tune vr_dirparry_through_monster %g\ntune vr_dirparry_thr..."
constexpr game::StrImm vr_agknight {51215}; // "vr_agknight"
constexpr game::StrImm vr_agrunt_melee_speed {51296}; // "vr_agrunt_melee_speed"
constexpr game::StrImm vr_agrunt_parry {51302}; // "vr_agrunt_parry"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_dirparry_debug {51888}; // "vr_dirparry_debug"
constexpr game::StrImm vr_dirparry_linecheck_dump_nl {73315}; // "vr_dirparry_linecheck dump\n"
constexpr game::StrImm vr_dirparry_linecheck_look_nl_wait {73316}; // "vr_dirparry_linecheck look\nwait\nwait\nvr_eyeshot 3\n"
constexpr game::StrImm vr_eyeshot {72741}; // "vr_eyeshot"
constexpr game::StrImm vr_melee_bloodlust {52631}; // "vr_melee_bloodlust"
constexpr game::StrImm vr_mock_button_main_grip_0 {58287}; // "vr_mock_button main grip 0\n"
constexpr game::StrImm vr_mock_button_main_grip_1 {73311}; // "vr_mock_button main grip 1\n"
constexpr game::StrImm vr_mock_fast {52685}; // "vr_mock_fast"
constexpr game::StrImm vrtesthall {73309}; // "vrtesthall"
constexpr game::StrImm your_fists_reference {73287}; // "your fists (reference)"
constexpr game::StrImm your_sword_across_it_half_let {73293}; // "your sword across it, half let through"
constexpr game::StrImm your_sword_across_it_held_early {73288}; // "your sword across it, held early"
constexpr game::StrImm your_sword_along_its_way {73289}; // "your sword along its way"
constexpr game::StrImm your_sword_level_across {73294}; // "your sword level across"
constexpr game::StrImm your_sword_level_across_ahead_the {73290}; // "your sword level across ahead (the guard)"
constexpr game::StrImm your_sword_moved_in {73291}; // "your sword moved in"
constexpr game::StrImm your_sword_turned_in {73292}; // "your sword turned in"
constexpr game::StrImm your_sword_upright {73295}; // "your sword upright"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_dirparry_test.qc:112
Str VR_DRPT_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Name);
	if (c == 0.0f)
	{
		return qstr::overhead_vs_your_fists_reference;
	}
	if (c == 1.0f)
	{
		return qstr::horizontal_vs_your_fists_reference;
	}
	if (c == 2.0f)
	{
		return qstr::overhead_vs_your_sword_level_across;
	}
	// if(c == 3) { return "overhead (straight down) vs your sword upright"; }
	if (c == 3.0f)
	{
		return qstr::overhead_straight_down_vs_your;
	}
	if (c == 4.0f)
	{
		return qstr::horizontal_vs_your_sword_upright;
	}
	if (c == 5.0f)
	{
		return qstr::horizontal_vs_your_sword_level_across;
	}
	if (c == 6.0f)
	{
		return qstr::overhead_vs_a_shotgun_s_barrel;
	}
	if (c == 7.0f)
	{
		return qstr::overhead_vs_your_sword_level_across_2;
	}
	if (c == 9.0f)
	{
		return qstr::show_directional_parry_on_overhead_vs;
	}
	if (c == 10.0f)
	{
		return qstr::contact_distance_past_its_gap_overhead;
	}
	if (c == 11.0f)
	{
		return qstr::enemy_melee_speed_0_5_overhead;
	}
	if (c == 12.0f)
	{
		return qstr::enemy_melee_speed_0_5_overhead_2;
	}
	if (c == 13.0f)
	{
		return qstr::the_line_on_the_drawn_weapon;
	}
	if (c == 14.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_2;
	}
	if (c == 15.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_3;
	}
	if (c == 16.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_4;
	}
	if (c == 17.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_5;
	}
	if (c == 18.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_6;
	}
	return qstr::the_line_on_the_drawn_weapon_7;
}

// vr_dirparry_test.qc:136
Ent VR_DRPT_Knight (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Knight);
	int p = G->vr_agt_player.ofs ();
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * dist), 1.0f, Ent (p));
	glm::vec3 at = G->trace_endpos - (fw * 24.0f);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	game::self ().set (&qfields::classname, qstr::monster_knight);
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 725061, F (OFS_RETURN));
	qc::monster_knight ();
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_dirparry_test.qc:156
float VR_DRPT_Geo (float c)
{
	const FnFrame frame (fnum::VR_DRPT_Geo);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float c) VR_DRPT_Geo = { return ((c == 9) || (c == 12)) ? 2 : (c == 10) ? 7 : (c == 11) ? 0 : (c >= 13) ? 1 : c; };
	if ((c == 9.0f) || (c == 12.0f))
	{
		ternary = 2.0f;
		return ternary;
	}
	if (c == 10.0f)
	{
		ternary_77501 = 7.0f;
	}
	else
	{
		if (c == 11.0f)
		{
			ternary_77502 = 0.0f;
		}
		else
		{
			if (c >= 13.0f)
			{
				ternary_77503 = 1.0f;
			}
			else
			{
				ternary_77503 = c;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_dirparry_test.qc:161
float VR_DRPT_LineWid (float c)
{
	const FnFrame frame (fnum::VR_DRPT_LineWid);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return c == 14 ? WID_AXE : c == 16 ? WID_MJOLNIR : c == 17 ? WID_CHAINSAW : c == 18 ? WID_CROWBAR : c == 19 ?
	if (c == 14.0f)
	{
		ternary = 2.0f;
		// WID_SUPERAXE : WID_SWORD;
		return ternary;
	}
	// return c == 14 ? WID_AXE : c == 16 ? WID_MJOLNIR : c == 17 ? WID_CHAINSAW : c == 18 ? WID_CROWBAR : c == 19 ?
	if (c == 16.0f)
	{
		ternary_77501 = 3.0f;
	}
	else
	{
		if (c == 17.0f)
		{
			ternary_77502 = 14.0f;
		}
		else
		{
			if (c == 18.0f)
			{
				ternary_77503 = 17.0f;
			}
			else
			{
				// WID_SUPERAXE : WID_SWORD;
				if (c == 19.0f)
				{
					ternary_77504 = 18.0f;
				}
				else
				{
					ternary_77504 = 13.0f;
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

// vr_dirparry_test.qc:167
float VR_DRPT_Kind (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Kind);
	float ternary;
	if (c >= 13.0f)
	{
		// (a line case: each swing kind in turn)
		return G->vr_drpt_lk;
	}
	float g_ = qc::VR_DRPT_Geo (c);
	if ((g_ == 0.0f) || (g_ == 2.0f) || (g_ == 3.0f) || (g_ == 6.0f) || (g_ == 7.0f))
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = 2.0f;
	return ternary;
}

// vr_dirparry_test.qc:175
float VR_DRPT_Wants (float c)
{
	const FnFrame frame (fnum::VR_DRPT_Wants);
	// (fr_shots: not case 3, an upright sword against the overhead. Until the readable swings (9d6a030534) that overhead
	// came across you, 0.9 of its way sideways, and upright was square enough; it comes straight down now, along an
	// upright sword, and a cut like that is for a sword held across it: case 2, the same place. See VR_DRPT_Judge.)
	return (c == 2.0f) || (c == 4.0f) || (c == 6.0f) || (c == 9.0f) || (c == 10.0f) || (c == 12.0f);
}

// vr_dirparry_test.qc:178
glm::vec3 VR_DRPT_Local (glm::vec3 d, glm::vec3 ang)
{
	QCPP_ENTERF (21077);
	bi::makevectors (ang);
	float t3 = qdot (d, G->v_forward);
	float t4 = qdot (d, G->v_right);
	float t5 = qdot (d, G->v_up);
	I (OFS_RETURN + 0) = QI (t3);
	I (OFS_RETURN + 1) = QI (t4);
	I (OFS_RETURN + 2) = QI (t5);
	QCPP_LEAVE ();
	return QV (OFS_RETURN);
}

// vr_dirparry_test.qc:184
glm::vec3 VR_DRPT_World (glm::vec3 l, glm::vec3 ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_World);
	bi::makevectors (ang);
	glm::vec3 v0 = (G->v_forward * l.x) + (G->v_right * l.y);
	return v0 + (G->v_up * l.z);
}

// vr_dirparry_test.qc:191
glm::vec3 VR_DRPT_Solve (glm::vec3 axis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Solve);
	float ternary, ternary_77520, ternary_77522, ternary_77524, ternary_77525, ternary_77527, ternary_77528;
	glm::vec3 ternary_77529, v0;
	glm::vec3 dl = qbi::normalize (G->vr_drpt_lf - G->vr_drpt_lg);
	float best = -1.0f;
	glm::vec3 ba = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 a = glm::vec3 (0.0f, 0.0f, 0.0f);
	float step = 15.0f;
	float pass = 0.0f;
	while (frame.turn () && (pass < 2.0f))
	{
		glm::vec3 c = ba;
		if (pass == 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 12.0f;
		}
		float span = ternary;
		if (pass == 0.0f)
		{
			ternary_77520 = -90.0f;
		}
		else
		{
			ternary_77520 = 0.0f - span;
		}
		float lo = ternary_77520;
		float x = lo;
		while (frame.turn ())
		{
			if (pass == 0.0f)
			{
				ternary_77522 = 90.0f;
			}
			else
			{
				ternary_77522 = span;
			}
			if (!(x <= ternary_77522))
				break;
			if (pass == 0.0f)
			{
				ternary_77524 = 0.0f;
			}
			else
			{
				ternary_77524 = 0.0f - span;
			}
			float y = ternary_77524;
			while (frame.turn ())
			{
				if (pass == 0.0f)
				{
					ternary_77525 = 345.0f;
				}
				else
				{
					ternary_77525 = span;
				}
				if (!(y <= ternary_77525))
					break;
				if (pass == 0.0f)
				{
					ternary_77527 = 0.0f;
				}
				else
				{
					ternary_77527 = 0.0f - span;
				}
				float z = ternary_77527;
				while (frame.turn ())
				{
					if (pass == 0.0f)
					{
						ternary_77528 = 345.0f;
					}
					else
					{
						ternary_77528 = span;
					}
					if (!(z <= ternary_77528))
						break;
					if (pass == 0.0f)
					{
						v0.x = x;
						v0.y = y;
						v0.z = z;
						ternary_77529 = v0;
					}
					else
					{
						v0.x = x;
						v0.y = y;
						v0.z = z;
						ternary_77529 = c + v0;
					}
					a = ternary_77529;
					float d = qbi::fabs (qdot (qbi::normalize (qc::VR_DRPT_World (dl, a)), axis));
					if (d > best)
					{
						best = d;
						ba = a;
					}
					z = z + step;
				}
				y = y + step;
			}
			x = x + step;
		}
		step = 3.0f;
		pass = pass + 1.0f;
	}
	return ba;
}

// vr_dirparry_test.qc:225
void VR_DRPT_Apply (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Apply);
	glm::vec3 g_ = qc::VR_DRPT_World (G->vr_drpt_lg, G->vr_drpt_rot);
	glm::vec3 f = qc::VR_DRPT_World (G->vr_drpt_lf, G->vr_drpt_rot);
	glm::vec3 m = qc::VR_DRPT_World (G->vr_drpt_lm, G->vr_drpt_rot);
	p.set (&qfields::handrot, G->vr_drpt_rot);
	p.set (&qfields::handpos, G->vr_drpt_center - ((g_ + f) * 0.5f));
	G->vr_drpt_hand = E (p)->handpos;
	p.set (&qfields::muzzlepos, E (p)->handpos + m);
	p.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_dirparry_test.qc:240
void VR_DRPT_TimingCurve ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_TimingCurve);
	float w = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_timed_window));
	float f = qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime_fade));
	float gr = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_grace));
	float lf = qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_fade));
	float least = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime)));
	float mid = (1.0f + least) * 0.5f;
	float ok = (qc::VR_DRP_TimingShare (0.0f, 0.0f) == 1.0f) && (qc::VR_DRP_TimingShare (w, 0.0f) == 1.0f) &&
	           (qc::VR_DRP_TimingShare (0.0f, gr) == 1.0f) &&
	           (qbi::fabs (qc::VR_DRP_TimingShare (w + (f * 0.5f), 0.0f) - mid) < 0.00100000005f) &&
	           (qbi::fabs (qc::VR_DRP_TimingShare (0.0f, gr + (lf * 0.5f)) - mid) < 0.00100000005f) &&
	           (qbi::fabs (qc::VR_DRP_TimingShare (w + f, 0.0f) - least) < 0.00100000005f) &&
	           (qbi::fabs (qc::VR_DRP_TimingShare (0.0f, gr + lf) - least) < 0.00100000005f) &&
	           (qbi::fabs (qc::VR_DRP_TimingShare (5.0f, 5.0f) - least) < 0.00100000005f) && float (least <= 0.5f);
	float prevE = 2.0f;
	float prevL = 2.0f;
	float t = 0.0f;
	while (frame.turn () && (t <= 1.0f))
	{
		float e = qc::VR_DRP_TimingShare (t, 0.0f);
		float l = qc::VR_DRP_TimingShare (0.0f, t);
		ok = ok && (e <= (prevE + 9.99999997e-07f)) && (l <= (prevL + 9.99999997e-07f));
		prevE = e;
		prevL = l;
		t = t + 0.00999999978f;
	}
	float t0 = f * 0.5f;
	F (OFS_RETURN) = qc::VR_DRP_TimingShare (w + (f * 0.5f), 0.0f);
	float t1 = lf * 0.5f;
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = gr + (lf * 0.5f);
	float t2 = F (OFS_RETURN);
	QCPP_CALL (725419, 2, game::entry<qc::VR_DRP_TimingShare>);
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::dirparry_the_timing_s_share_his, t0, t2, t1, F (OFS_RETURN), least).bits ())),
	                  ok);
}

// vr_dirparry_test.qc:267
void VR_DRPT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_End);
	int p = G->vr_agt_player.ofs ();
	qc::VR_DRPT_TimingCurve ();
	bi::cvar_set (qstr::vr_agrunt_parry, Str (QI (bi::ftos (G->vr_drpt_keep_parry).bits ())));
	// (tunables: se
	bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_contact_g_nl, G->vr_drpt_keep_contact));
	bi::cvar_set (qstr::vr_dirparry_debug, Str (QI (bi::ftos (G->vr_drpt_keep_debug).bits ())));
	if (G->vr_drpt_drawn_forced != 0.0f)
	{
		// (undrawn again, as the run started)
		bi::cvar_set (qstr::vr_mock_fast, qstr::n2);
		G->vr_drpt_drawn_forced = 0.0f;
	}
	bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_drpt_keep_speed).bits ())));
	bi::cvar_set (qstr::vr_agknight, Str (QI (bi::ftos (G->vr_drpt_keep_knight).bits ())));
	bi::cvar_set (qstr::vr_melee_bloodlust, Str (QI (bi::ftos (G->vr_drpt_keep_lust).bits ())));
	bi::localcmd (qstr::vr_mock_button_main_grip_0);
	qc::VR_AGPT_Clear ();
	qc::VR_AGPT_EmptyHand (Ent (p));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	G->vr_drpt_case = 0.0f;
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_dirparry_test.qc:291
void VR_DRPT_Judge (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Judge);
	float ok, t0, t4;
	glm::vec3 tl;
	int p = G->vr_agt_player.ofs ();
	float hurt = 1000.0f - E (p)->health;
	float evals = G->vr_drp_evals - G->vr_drpt_ev0;
	float parries = G->vr_drp_parries - G->vr_drpt_pr0;
	float fx = G->vr_drp_fx_n - G->vr_drpt_fx0;
	float want = qc::VR_DRPT_Wants (c);
	int got = bi::sprintf (qstr::hurt_g_directional_parries_g_early, hurt, parries, G->vr_drp_early, fx, evals).id ();
	if (G->vr_drp_hand >= 0.0f)
	{
		got = bi::sprintf (qstr::s_last_score_2f_0f_deg, got, G->vr_drp_score, G->vr_drp_off, G->vr_drp_gap).id ();
		float al = qbi::fabs (qdot (qbi::normalize (G->vr_drp_pb - G->vr_drp_pa), G->vr_drpt_axis));
		float mid = qbi::vlen (((G->vr_drp_pa + G->vr_drp_pb) * 0.5f) - G->vr_drpt_center);
		t0 = qbi::vlen (G->vr_drpt_center - E (p)->origin);
		F (OFS_RETURN) = qbi::vlen (E (p)->handpos - G->vr_drpt_hand);
		got = bi::sprintf (qstr::s_your_line_along_the_axis, got, al, mid, t0, F (OFS_RETURN)).id ();
		glm::vec3 tf = E (p)->origin - E (g_)->origin;
		tf.z = 0.0f;
		tf = qbi::normalize (tf);
		// (its left)
		tl = qc::VR_Cross (glm::vec3 (0.0f, 0.0f, 1.0f), tf);
		glm::vec3 bx = qbi::normalize (G->vr_drp_eb - G->vr_drp_ea);
		got = bi::sprintf (qstr::s_towards_you_its_left_up, got, qdot (bx, tf), qdot (bx, tl), bx.z).id ();
		got = bi::sprintf (qstr::s_its_way_2f_2f_2f,
		                   got,
		                   qdot (G->vr_drp_sweep, tf),
		                   qdot (G->vr_drp_sweep, tl),
		                   G->vr_drp_sweep.z,
		                   G->vr_drp_tau)
		          .id ();
		glm::vec3 yl = qbi::normalize (G->vr_drp_pb - G->vr_drp_pa);
		got = bi::sprintf (qstr::s_your_line_2f_2f_2f, got, qdot (yl, tf), qdot (yl, tl), yl.z).id ();
	}
	if (c == 0.0f)
	{
		G->vr_drpt_ref_hurt = hurt;
		G->vr_drpt_ref_at = G->vr_drpt_hurt_at;
		G->vr_drpt_ref_swung = G->vr_drpt_swung;
		G->vr_drpt_ref_len = G->vr_drpt_len;
	}
	if (c == 7.0f)
	{
		G->vr_drpt_gap7 = G->vr_drp_gap;
	}
	float extra = 1.0f;
	if (c == 3.0f)
	{
		// (It lands for the angle, not for a miss or a late hand: the swing comes straight down, and your sword is so far
		// off square that the angle's marks alone are under the parry's score. A sideways overhead fails here.)
		const float lenient = G->vr_drp_lims.x, zero = G->vr_drp_lims.y;
		const float marks = (zero - G->vr_drp_off) / qbi::max_ (1.0f, zero - lenient);
		extra = G->vr_drp_hand >= 0.0f && G->vr_drp_sweep.z < -0.7f && qbi::fabs (qdot (G->vr_drp_sweep, tl)) < 0.3f &&
		        marks < qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	}
	if (c == 9.0f)
	{
		float dn = G->vr_drp_dbg_n - G->vr_drpt_dbg0;
		float df = G->vr_drp_dbg_final - G->vr_drpt_dbgf0;
		extra = (dn >= 2.0f) && (df == 1.0f);
		got = bi::sprintf (qstr::s_the_view_took_g_readings, got, dn, df).id ();
		// (its verdict held 3 s from its blow: drawn now)
		bi::cvar_set (qstr::vr_eyeshot, qstr::n3);
		qc::VR_AGT_Print (qstr::dirparryshot_the_strike_s_verdict_held);
	}
	if (c == 10.0f)
	{
		bi::ftos (qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
		got = bi::sprintf (qstr::s_contact_distance_s_case_7, got, F (OFS_RETURN), G->vr_drpt_gap7).id ();
	}
	if ((c == 11.0f) || (c == 12.0f))
	{
		float lr = G->vr_drpt_len / qbi::max_ (0.00100000005f, G->vr_drpt_ref_len);
		float sr = G->vr_drpt_swung / qbi::max_ (0.00100000005f, G->vr_drpt_ref_swung);
		extra = (qbi::fabs (lr - 2.0f) < 0.00999999978f) && (((sr >= 1.79999995f) && (sr <= 2.20000005f)) || (c == 12.0f));
		got = bi::sprintf (qstr::s_its_length_3f_s_x, got, G->vr_drpt_len, lr, G->vr_drpt_swung, sr).id ();
		if (c == 11.0f)
		{
			float ar = G->vr_drpt_hurt_at / qbi::max_ (0.00100000005f, G->vr_drpt_ref_at);
			extra = (extra && (qbi::fabs (ar - 2.0f) <= 0.0500000007f)) && (hurt == G->vr_drpt_ref_hurt);
			got = bi::sprintf (qstr::s_hurt_g_at_3f_s, got, hurt, G->vr_drpt_hurt_at, ar, G->vr_drpt_ref_hurt).id ();
		}
	}
	if (c >= 13.0f)
	{
		float ln = G->vr_drp_line_n - G->vr_drpt_ln0;
		extra = (ln >= 20.0f) && (G->vr_drp_line_worst <= 1.0f);
		got = bi::sprintf (qstr::s_its_line_measured_on_g, got, ln, G->vr_drp_line_worst).id ();
	}
	if (c >= 13.0f)
	{
		// (its blow lands or not: only the line is judged)
		ok = extra;
	}
	else if (want != 0.0f)
	{
		float dp = qc::VR_AG_SegDist (G->vr_drp_fx_at, G->vr_drp_fx_at, G->vr_drp_pa, G->vr_drp_pb);
		float de = qc::VR_AG_SegDist (G->vr_drp_fx_at, G->vr_drp_fx_at, G->vr_drp_ea, G->vr_drp_eb);
		// (the meeting: the middle of the nearest points)
		float half = (qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact)) * 0.5f) + 0.00999999978f;
		ok = (hurt == 0.0f) && (parries == 1.0f) && (fx == 1.0f) &&
		     (qbi::vlen (G->vr_drp_fx_at - G->vr_drp_at) <= 2.0f) && (dp <= half) && (de <= half);
		got = bi::sprintf (qstr::s_sparks_1f_units_off_your, got, dp, de).id ();
	}
	else
	{
		t0 = (hurt > 0.0f) && (parries == 0.0f);
		t4 = fx == 0.0f;
		ok = t0 && t4 && ((qc::VR_DRPT_Geo (c) < 2.0f) || (evals > 0.0f));
	}
	ok = ok && extra;
	t4 = qc::VR_DRPT_Name (c).bits ();
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::dirparry_s_s_expected_s,
	                                        t4,
	                                        got,
	                                        want != 0.0f ? qstr::parried_no_damage_sparks_at_the.id ()
	                                                     : qstr::the_blow_lands.id ())
	                               .bits ())),
	                  ok);
}

// vr_dirparry_test.qc:390
float VR_DRPT_BKind (float c)
{
	const FnFrame frame (fnum::VR_DRPT_BKind);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507;
	if (c < 26.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	if (c < 29.0f)
	{
		ternary_77501 = 1.0f;
	}
	else
	{
		if (c < 31.0f)
		{
			ternary_77502 = 2.0f;
		}
		else
		{
			if (c < 33.0f)
			{
				ternary_77503 = 3.0f;
			}
			else
			{
				if (c < 35.0f)
				{
					ternary_77504 = 4.0f;
				}
				else
				{
					if (c < 38.0f)
					{
						ternary_77505 = 5.0f;
					}
					else
					{
						if (c < 41.0f)
						{
							ternary_77506 = 7.0f;
						}
						else
						{
							if (c < 43.0f)
							{
								ternary_77507 = 6.0f;
							}
							else
							{
								ternary_77507 = 8.0f;
							}
							ternary_77506 = ternary_77507;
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

// vr_dirparry_test.qc:397
float VR_DRPT_BRole (float c)
{
	const FnFrame frame (fnum::VR_DRPT_BRole);
	float ternary, ternary_77501, ternary_77502;
	if ((c == 20.0f) || (c == 26.0f) || (c == 29.0f) || (c == 31.0f) || (c == 33.0f) || (c == 35.0f) || (c == 38.0f) ||
	    (c == 41.0f) || (c == 43.0f))
	{
		return 0.0f;
	}
	if ((c == 22.0f) || (c == 28.0f))
	{
		return 2.0f;
	}
	if ((c == 23.0f) || (c == 45.0f))
	{
		return 4.0f;
	}
	if ((c == 24.0f) || (c == 46.0f))
	{
		return 5.0f;
	}
	if ((c == 25.0f) || (c == 47.0f))
	{
		return 6.0f;
	}
	if (c == 42.0f)
	{
		ternary = 3.0f;
		return ternary;
	}
	if ((c == 36.0f) || (c == 39.0f))
	{
		ternary_77501 = 7.0f;
	}
	else
	{
		if ((c == 37.0f) || (c == 40.0f))
		{
			ternary_77502 = 8.0f;
		}
		else
		{
			ternary_77502 = 1.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_dirparry_test.qc:423
float VR_DRPT_BMark (Ent g_, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_BMark);
	float ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	if (k == 8.0f)
	{
		qc::VR_AGP_Times (g_);
		return G->vr_agp_tw + (G->vr_agp_ts * 0.75f);
	}
	if (k == 0.0f)
	{
		ternary = 0.75f;
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77502 = 0.449999988f;
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77503 = 0.850000024f;
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77504 = 0.550000012f;
			}
			else
			{
				if (k == 4.0f)
				{
					ternary_77505 = 0.899999976f;
				}
				else
				{
					if (k == 5.0f)
					{
						ternary_77506 = 0.310000002f;
					}
					else
					{
						ternary_77506 = 0.00999999978f;
					}
					ternary_77505 = ternary_77506;
				}
				ternary_77504 = ternary_77505;
			}
			ternary_77503 = ternary_77504;
		}
		ternary_77502 = ternary_77503;
	}
	ternary = ternary_77502;
	return ternary;
}

// vr_dirparry_test.qc:433
Str VR_DRPT_BName (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_BName);
	int ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509,
	    ternary_77510, ternary_77511, ternary_77512, ternary_77513, ternary_77514, ternary_77515, ternary_77516,
	    ternary_77517, ternary_77518;
	float k = qc::VR_DRPT_BKind (c);
	float r = qc::VR_DRPT_BRole (c);
	if (k == 0.0f)
	{
		ternary = qstr::a_knight_s_chop.id ();
	}
	else
	{
		if (k == 1.0f)
		{
			ternary_77504 = qstr::an_ogre_s_swing.id ();
		}
		else
		{
			if (k == 2.0f)
			{
				ternary_77505 = qstr::an_ogre_s_smash.id ();
			}
			else
			{
				if (k == 3.0f)
				{
					ternary_77506 = qstr::a_fiend_s_claw.id ();
				}
				else
				{
					if (k == 4.0f)
					{
						ternary_77507 = qstr::a_shambler_s_smash.id ();
					}
					else
					{
						if (k == 5.0f)
						{
							ternary_77508 = qstr::a_dog_s_bite.id ();
						}
						else
						{
							if (k == 6.0f)
							{
								ternary_77509 = qstr::a_knight_s_blow_as_it.id ();
							}
							else
							{
								if (k == 7.0f)
								{
									ternary_77510 = qstr::a_fiend_s_leap.id ();
								}
								else
								{
									ternary_77510 = qstr::an_armed_grunt_s_overhead.id ();
								}
								ternary_77509 = ternary_77510;
							}
							ternary_77508 = ternary_77509;
						}
						ternary_77507 = ternary_77508;
					}
					ternary_77506 = ternary_77507;
				}
				ternary_77505 = ternary_77506;
			}
			ternary_77504 = ternary_77505;
		}
		ternary = ternary_77504;
	}
	int who = ternary;
	if (r == 0.0f)
	{
		ternary_77511 = qstr::your_fists_reference.id ();
	}
	else
	{
		if (r == 1.0f)
		{
			ternary_77512 = qstr::your_sword_across_it_held_early.id ();
		}
		else
		{
			if (r == 2.0f)
			{
				ternary_77513 = qstr::your_sword_along_its_way.id ();
			}
			else
			{
				if (r == 3.0f)
				{
					ternary_77514 = qstr::your_sword_level_across_ahead_the.id ();
				}
				else
				{
					if (r == 4.0f)
					{
						ternary_77515 = qstr::your_sword_moved_in.id ();
					}
					else
					{
						if (r == 5.0f)
						{
							ternary_77516 = qstr::your_sword_turned_in.id ();
						}
						else
						{
							if (r == 6.0f)
							{
								ternary_77517 = qstr::your_sword_across_it_half_let.id ();
							}
							else
							{
								if (r == 7.0f)
								{
									ternary_77518 = qstr::your_sword_level_across.id ();
								}
								else
								{
									ternary_77518 = qstr::your_sword_upright.id ();
								}
								ternary_77517 = ternary_77518;
							}
							ternary_77516 = ternary_77517;
						}
						ternary_77515 = ternary_77516;
					}
					ternary_77514 = ternary_77515;
				}
				ternary_77513 = ternary_77514;
			}
			ternary_77512 = ternary_77513;
		}
		ternary_77511 = ternary_77512;
	}
	return bi::sprintf (qstr::s_vs_s, who, ternary_77511);
}

// vr_dirparry_test.qc:445
void VR_DRPT_BStart (Ent g_, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_BStart);
	int was = G->self.ofs ();
	G->self = g_;
	g_.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	if (k != 8.0f)
	{
		g_.set (&qfields::vr_melee_begun, G->time);
		G->vr_melee_begun_last = G->time;
	}
	switch (qcpp_case (k))
	{
		case 0:
			game::playFrame (game::Fn (fnum::knight_atk1));
			break;
		case 1:
			game::playFrame (game::Fn (fnum::ogre_swing1));
			break;
		case 2:
			game::playFrame (game::Fn (fnum::ogre_smash1));
			break;
		case 3:
			game::playFrame (game::Fn (fnum::demon1_atta1));
			break;
		case 4:
			game::playFrame (game::Fn (fnum::sham_smash1));
			break;
		case 5:
			game::playFrame (game::Fn (fnum::dog_atta1));
			break;
		case 7:
			g_.set (&qfields::frame, 36.0f);
			g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND));
			qc::T_Damage (E (g_)->enemy, g_, g_, 30.0f);
			break;
		case 8:
			qc::VR_AGP_Begin (qk::VR_AGP_SWING);
			g_.set (&qfields::vr_ag_act_kind, 0.0f);
			g_.set (&qfields::vr_ag_act_hand, 0.0f);
			g_.set (&qfields::vr_ag_act_var, 0.5f);
			break;
		default:
			qc::T_Damage (E (g_)->enemy, g_, g_, 10.0f);
			break;
	}
	G->self = Ent (was);
}

// vr_dirparry_test.qc:480
void VR_DRPT_BFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_BFrame);
	float t2 = F (77586); // (read before written on a path: the VM's slot)
	float ok, t0;
	int t7 = I (87719); // (read before written on a path: the VM's slot)
	int ternary_77533;
	glm::vec3 ra0, rb0, ra1, rb1;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_drpt_case;
	float k = qc::VR_DRPT_BKind (c);
	float r = qc::VR_DRPT_BRole (c);
	if (G->vr_agt_step == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_drpt_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::cvar_set (qstr::vr_agknight, qstr::n0);
		bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_contact_g_nl_2, G->vr_drpt_keep_contact));
		// localcmd(sprintf("tune vr_dirparry_through_monster %g\ntune vr_dirparry_through_armed %g\n", ((r == 6) && (k != 8)) ? 0.5 : 0, ((r == 6) && (k == 8)) ? 0.5 : 0)
		bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_through_monster_g,
		                           (r == 6.0f) && (k != 8.0f) ? 0.5f : 0.0f,
		                           (r == 6.0f) && (k == 8.0f) ? 0.5f : 0.0f));
		bi::cvar_set (qstr::vr_dirparry_debug, Str (QI (bi::ftos (G->vr_drpt_keep_debug).bits ())));
		bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_drpt_keep_speed).bits ())));
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		G->vr_drpt_wid = r == 0.0f ? WID_FIST : WID_SWORD;
		qc::VR_ItemUtil_EntSetItem (Ent (p), qk::IID_SWORD, 1.0f);
		Ent (p).set (&qfields::weapon, G->vr_drpt_wid);
		G->vr_drpt_posed = 0.0f;
		G->vr_drpt_until = G->time + 5.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (r != 0.0f)
		{
			glm::vec3 h = E (p)->handpos;
			glm::vec3 hr = E (p)->handrot;
			G->vr_drpt_lm = glm::vec3 (24.0f, 0.0f, 0.0f);
			Ent (p).set (&qfields::muzzlepos, h + qc::VR_DRPT_World (G->vr_drpt_lm, hr));
			if ((E (p)->weapon != G->vr_drpt_wid) || !qc::VR_DRP_PlayerSeg (Ent (p), qk::cVR_MainHand) ||
			    (qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) < 10.0f))
			{
				if (G->time > G->vr_drpt_until)
				{
					t0 = qc::VR_DRPT_BName (c).bits ();
					F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_weapon_g,
					                             t0,
					                             E (p)->weapon,
					                             G->vr_drpt_wid,
					                             qbi::vlen (G->vr_drp_pb - G->vr_drp_pa))
					                    .bits ();
					F (OFS_PARM1) = 0.0f;
					QCPP_CALL (726178, 2, game::entry<qc::VR_AGT_Check>);
					G->vr_agt_step = 4.0f;
				}
				return;
			}
			G->vr_drpt_lg = qc::VR_DRPT_Local (G->vr_drp_pa - h, hr);
			G->vr_drpt_lf = qc::VR_DRPT_Local (G->vr_drp_pb - h, hr);
			bi::makevectors (E (p)->angles);
			glm::vec3 ahead = G->v_forward;
			ahead.z = 0.0f;
			ahead = qbi::normalize (ahead);
			if ((r == 3.0f) || (r == 7.0f) || (r == 8.0f))
			{
				G->vr_drpt_axis = r == 8.0f ? glm::vec3 (0.0f, 0.0f, 1.0f)
				                            : qbi::normalize (qc::VR_Cross (ahead, glm::vec3 (0.0f, 0.0f, 1.0f)));
				G->vr_drpt_center = (E (p)->origin + (ahead * 22.0f)) + glm::vec3 (0.0f, 0.0f, 18.0f);
			}
			else
			{
				G->vr_drpt_axis = r == 2.0f ? G->vr_drpt_b_way : G->vr_drpt_b_sq;
				G->vr_drpt_center = G->vr_drpt_b_a + ((G->vr_drpt_b_b - G->vr_drpt_b_a) * 0.600000024f);
			}
			G->vr_drpt_rot = qc::VR_DRPT_Solve (G->vr_drpt_axis);
			// (its pose at the end; turned in: along its way until then)
			G->vr_drpt_b_rot1 = G->vr_drpt_rot;
			G->vr_drpt_b_aside = glm::vec3 (0.0f, 0.0f, 0.0f);
			if (r == 5.0f)
			{
				G->vr_drpt_rot = qc::VR_DRPT_Solve (G->vr_drpt_b_way);
			}
			if (r == 4.0f)
			{
				G->vr_drpt_b_aside = qbi::normalize (qc::VR_Cross (ahead, glm::vec3 (0.0f, 0.0f, 1.0f))) * 30.0f;
			}
			G->vr_drpt_posed = G->time; // (meleeonly: when, for step 2's wait for your sword still; never 0)
			qc::VR_DRPT_Apply (Ent (p));
		}
		float dist = (k == 0.0f) || (k == 6.0f)
		                 ? 50.0f
		                 : ((k < 4.0f) || (k == 7.0f) ? 70.0f : (k == 4.0f ? 80.0f : (k == 8.0f ? 60.0f : 45.0f)));
		bi::makevectors (E (p)->angles);
		glm::vec3 fw = G->v_forward;
		fw.z = 0.0f;
		fw = qbi::normalize (fw);
		glm::vec3 at = E (p)->origin + (fw * dist);
		if (k == 8.0f)
		{
			t0 = qc::VR_AGT_Spawn (WID_SWORD, dist).bits ();
			ternary_77533 = QI (t0);
		}
		else
		{
			float ternary_77534 = (k == 0.0f) || (k == 6.0f)
			                          ? 5.0f
			                          : (k < 3.0f ? 1.0f : ((k == 3.0f) || (k == 7.0f) ? 9.0f : (k == 4.0f ? 3.0f : 7.0f)));
			ternary_77533 = qc::VR_Test_Spawn (G->world, ternary_77534, at, bi::vectoyaw (fw * -1.0f)).ofs ();
		}
		G->vr_agt_grunt = Ent (ternary_77533);
		G->vr_agt_step = 2.0f;
		return;
	}
	t0 = (G->vr_agt_step == 3.0f) && (k != 5.0f);
	float t1 = k != 8.0f;
	if (t0 && t1)
	{
		bi::setorigin (Ent (g_), G->vr_drpt_b_pin);
		Ent (g_).set (&qfields::pain_finished, G->time + 1.0f);
		Ent (g_).set (&qfields::health, qbi::max_ (E (g_)->health, 500.0f));
		t1 = r == 5.0f;
		if ((r == 4.0f) || t1)
		{
			// (your weapon moved or turned in a frame is a blow of yours: a hit reaction would change its attack)
			Ent (g_).set (&qfields::takedamage, qk::DAMAGE_NO);
		}
	}
	if (G->vr_drpt_posed != 0.0f)
	{
		t0 = (r == 1.0f) || (r == 2.0f) || (r == 4.0f) || (r == 5.0f);
		t1 = r == 6.0f;
		if (t0 || t1)
		{
			t0 = G->vr_agt_step == 3.0f;
			if (QI (t0))
			{
				t1 = G->time - G->vr_drpt_t0;
				t2 = qc::VR_DRPT_BMark (Ent (g_), k) - 0.150000006f;
				t1 = t1 >= t2;
			}
			float late = t0 && t1;
			G->vr_drpt_center = (E (g_)->origin + G->vr_drpt_b_rel) +
			                    (late != 0.0f ? glm::vec3 (0.0f, 0.0f, 0.0f) : G->vr_drpt_b_aside);
			if (late != 0.0f)
			{
				G->vr_drpt_rot = G->vr_drpt_b_rot1;
			}
		}
		qc::VR_DRPT_Apply (Ent (p));
	}
	if (G->vr_agt_step == 2.0f)
	{
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t1 = k == 8.0f;
			if (QI (t1))
			{
				t2 = E (g_)->vr_ag_prop.bits ();
				if (QI (t2))
				{
					t7 = QI (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f);
				}
				t2 = !(t2 && QF (t7) &&
				       qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f)));
			}
			t1 = t1 && t2;
		}
		if (t0 || t1)
		{
			if (G->time > G->vr_drpt_until)
			{
				int t91 = qc::VR_DRPT_BName (c).id ();
				F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_no_monster, QF (t91)).bits ();
				F (OFS_PARM1) = 0.0f;
				QCPP_CALL (726416, 2, game::entry<qc::VR_AGT_Check>);
				G->vr_agt_step = 4.0f;
			}
			return;
		}
		if (k == 8.0f)
		{
			qc::VR_AGST_Hold (Ent (g_), 0.0f);
			// meleeonly: its swing starts once your blade's record has read your posed sword still. The test turns
			// your sword into its pose in one frame, and the record's next reading took that turn for a 40 m/s blow
			// (kept for its few frames): on its blade at rest, which the readable swing's ready pose holds right where
			// your held sword is ("held early" in test 78 staggered it before its wind-up). A player raising a sword
			// early is never that fast; held still, the block works (the parry below).
			if (G->vr_drpt_posed != 0.0f && G->time <= G->vr_drpt_until)
			{
				const Ent bl = qc::VR_Blow (Ent (p), 1.0f);
				if (E (bl)->mh_thing == qk::VR_MTHING_NONE || E (bl)->mh_time <= G->vr_drpt_posed || E (bl)->mh_fast >= 0.5f)
				{
					return;
				}
			}
		}
		G->vr_drpt_b_pin = E (g_)->origin;
		Ent (p).set (&qfields::health, 1000.0f);
		Ent (p).set (&qfields::armorvalue, 0.0f);
		Ent (p).set (&qfields::vr_stamina_used, 0.0f);
		G->vr_drpt_ev0 = G->vr_drp_evals;
		G->vr_drpt_pr0 = G->vr_drp_parries;
		G->vr_drpt_fx0 = G->vr_drp_fx_n;
		G->vr_drpt_hurt_at = 0.0f;
		G->vr_drp_hand = -1.0f;
		G->vr_parried = 0.0f;
		G->vr_drpt_b_len = (k == 0.0f
		                        ? 11.0f
		                        : (k < 3.0f ? 14.0f : (k == 3.0f ? 15.0f : (k == 4.0f ? 12.0f : (k == 5.0f ? 8.0f : 1.0f))))) *
		                   0.100000001f;
		G->vr_parry_welltimed = 0.0f;
		G->vr_drp_share = -1.0f;
		G->vr_parry_last_stagger = 0.0f;
		G->vr_drpt_shot = 0.0f;
		G->vr_drpt_t0 = G->time;
		G->vr_drpt_shot = 0.0f;
		qc::VR_DRPT_BStart (Ent (g_), k);
		float t92 = qc::VR_DRPT_BMark (Ent (g_), k);
		G->vr_drpt_b_mark = G->time + t92;
		if (k == 8.0f)
		{
			G->vr_drpt_b_len = qc::VR_AGP_Length (Ent (g_)) + 0.0500000007f;
		}
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if (!G->vr_drpt_hurt_at && E (p)->health < 1000.0f)
		{
			G->vr_drpt_hurt_at = G->time - G->vr_drpt_t0;
		}
		if ((r == 0.0f) && (G->vr_drpt_b_mark > 0.0f) && (G->time >= G->vr_drpt_b_mark))
		{
			G->vr_drpt_b_mark = 0.0f;
			if ((qbi::cvar_hget (G->cvarh_scratch2) > 0.0f) && (k < 2.0f))
			{
				bi::localcmd (qstr::screenshot_nl);
				int t93 = qc::VR_DRPT_BName (c).id ();
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_s, QF (t93)).bits ())));
			}
			float tt = k == 4.0f ? 0.0500000007f : 0.0f;
			G->vr_drpt_b_n = 1.0f;
			if (k == 8.0f)
			{
				qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
				ra1 = G->vr_ag_wa;
				rb1 = G->vr_ag_wb;
				ra0 = G->vr_drpt_b_pa;
				rb0 = G->vr_drpt_b_pb;
			}
			else
			{
				G->vr_drpt_b_n = bi::blowline (Ent (g_), tt - 0.0199999996f, 0.0f);
				ra0 = G->vr_blow_a;
				rb0 = G->vr_blow_b;
				bi::blowline (Ent (g_), tt + 0.0199999996f, 0.0f);
				ra1 = G->vr_blow_a;
				rb1 = G->vr_blow_b;
				bi::blowline (Ent (g_), tt, 0.0f);
			}
			if ((G->vr_drpt_b_n > 0.0f) && (k != 5.0f) && (k != 7.0f) && (k != 6.0f))
			{
				G->vr_drpt_b_a = k == 8.0f ? ra1 : G->vr_blow_a;
				G->vr_drpt_b_b = k == 8.0f ? rb1 : G->vr_blow_b;
				G->vr_drpt_b_rel = (G->vr_drpt_b_a + ((G->vr_drpt_b_b - G->vr_drpt_b_a) * 0.600000024f)) - E (g_)->origin;
				glm::vec3 ax = qbi::normalize (rb1 - ra1);
				// (its way as VR_DRP_Eval reads it: the turn of its line)
				glm::vec3 way = ax - qbi::normalize (rb0 - ra0);
				way = qbi::normalize (way - (ax * qdot (way, ax)));
				G->vr_drpt_b_way = way;
				G->vr_drpt_b_sq = qbi::normalize (qc::VR_Cross (ax, way));
				glm::vec3 ptr = qbi::normalize (E (p)->origin - E (g_)->origin);
				t0 = qc::VR_DRPT_BName (c).bits ();
				int lt = bi::sprintf (qstr::dirparry_s_its_line_1f_long,
				                      t0,
				                      qbi::vlen (G->vr_drpt_b_b - G->vr_drpt_b_a),
				                      qdot (ax, ptr),
				                      ax.z,
				                      qdot (way, ptr),
				                      way.z)
				             .id ();
				qc::VR_AGT_Print (
				    Str (QI (bi::sprintf (qstr::s_square_up_2f_g_lines, lt, G->vr_drpt_b_sq.z, G->vr_drpt_b_n).bits ())));
			}
		}
		if (k == 8.0f)
		{
			// (last frame's: the reference's way)
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			G->vr_drpt_b_pa = G->vr_ag_wa;
			G->vr_drpt_b_pb = G->vr_ag_wb;
		}
		if ((qbi::cvar_hget (G->cvarh_scratch2) > 0.0f) && (k == 2.0f) && (r == 0.0f) && !G->vr_drpt_shot &&
		    ((G->time - G->vr_drpt_t0) >= 1.04999995f))
		{
			// (its saw near still after its chop: the line against the drawn saw, a frame's lag no matter)
			G->vr_drpt_shot = 1.0f;
			bi::localcmd (qstr::screenshot_nl);
			int t95 = qc::VR_DRPT_BName (c).id ();
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_s_its_saw_at_rest, QF (t95)).bits ())));
		}
		if ((G->time - G->vr_drpt_t0) < G->vr_drpt_b_len)
		{
			return;
		}
		float hurt = 1000.0f - E (p)->health;
		float evals = G->vr_drp_evals - G->vr_drpt_ev0;
		float parries = G->vr_drp_parries - G->vr_drpt_pr0;
		float fx = G->vr_drp_fx_n - G->vr_drpt_fx0;
		int got = bi::sprintf (qstr::hurt_g_at_2f_s_directional, hurt, G->vr_drpt_hurt_at, parries, fx, evals, G->vr_parried, G->vr_parry_welltimed)
		              .id ();
		if (G->vr_drp_hand >= 0.0f)
		{
			got = bi::sprintf (qstr::s_last_score_2f_0f_deg_2, got, G->vr_drp_score, G->vr_drp_off, G->vr_drp_gap, G->vr_drp_tau)
			          .id ();
		}
		if (parries > 0.0f)
		{
			got = bi::sprintf (qstr::s_timing_x_2f_in_place, got, G->vr_drp_share, G->vr_drp_lead, G->vr_drp_late, G->vr_parry_last_stagger)
			          .id ();
		}
		if (r == 1.0f)
		{
			G->vr_drpt_stag_early = G->vr_parry_last_stagger;
		}
		if (r == 0.0f)
		{
			G->vr_drpt_b_hurt = hurt;
			int ternary_77583 = k == 6.0f ? QI ((hurt > 0.0f) && (evals == 0.0f))
			                              : QI ((hurt > 0.0f) && (parries == 0.0f) &&
			                                    ((k == 5.0f) || (k == 7.0f) || (G->vr_drpt_b_n > 0.0f)) && (evals > 0.0f));
			ok = QF (ternary_77583);
			if (k == 0.0f)
			{
				// (a chop: its plane upright: a weapon level across)
				ok = ok && (qbi::fabs (G->vr_drpt_b_sq.z) < 0.5f);
			}
			if (k == 1.0f)
			{
				// (a side swing: its plane level: a weapon upright)
				ok = ok && (qbi::fabs (G->vr_drpt_b_sq.z) > 0.699999988f);
			}
			if (k == 2.0f)
			{
				// (a chop, however early its first blow)
				ok = ok && (qbi::fabs (G->vr_drpt_b_sq.z) < 0.5f);
			}
		}
		else if (r == 1.0f)
		{
			ok = (parries == 1.0f) && (fx >= 1.0f) && (hurt == 0.0f) && (!G->vr_parry_welltimed) &&
			     (G->vr_drp_share >= 0.0f) && (G->vr_drp_share <= 0.5f);
		}
		else if ((r == 2.0f) || (r == 8.0f))
		{
			ok = (parries == 0.0f) && (fx == 0.0f) && (hurt > 0.0f);
		}
		else if ((r == 4.0f) || (r == 5.0f))
		{
			ok = ((parries == 1.0f) && (fx >= 1.0f) && (hurt == 0.0f)) && G->vr_parry_welltimed &&
			     (G->vr_drp_share >= 0.999000013f);
			if ((r == 4.0f) && (G->vr_drpt_stag_early > 0.0f))
			{
				got = bi::sprintf (qstr::s_held_early_s_2f_s, got, G->vr_drpt_stag_early).id ();
				ok = ok && (G->vr_parry_last_stagger >= (G->vr_drpt_stag_early * 1.5f));
			}
		}
		else if (r == 6.0f)
		{
			ok = (parries == 1.0f) && (hurt > 0.0f);
		}
		else if (r == 7.0f)
		{
			ok = (parries == 1.0f) && (fx >= 1.0f) && (hurt == 0.0f);
		}
		else
		{
			ok = (evals == 0.0f) && (G->vr_parried == 1.0f);
		}
		int t96 = qc::VR_DRPT_BName (c).id ();
		qc::VR_AGT_Check (Str (QI (
		                      bi::sprintf (qstr::dirparry_s_s_reference_hurt_g, QF (t96), got, G->vr_drpt_b_hurt).bits ())),
		                  ok);
		G->vr_agt_step = 4.0f;
		return;
	}
	if (g_)
	{
		qc::VR_AGT_Remove (Ent (g_));
	}
	G->vr_agt_grunt = G->world;
	G->vr_drpt_posed = 0.0f;
	G->vr_drpt_case = G->vr_drpt_case + 1.0f;
	G->vr_agt_step = 0.0f;
}

// vr_dirparry_test.qc:784
void VR_DRPT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Frame);
	float t2;
	float t0;
	int ternary_77545;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_drpt_case;
	if (c >= qk::VR_DRPT_CASES)
	{
		qc::VR_DRPT_End ();
		return;
	}
	if (c == 8.0f)
	{
		// (retired: the level-across parry's switch)
		G->vr_drpt_case = 9.0f;
		c = 9.0f;
	}
	if (c >= qk::VR_DRPT_BAKED)
	{
		qc::VR_DRPT_BFrame ();
		return;
	}
	if (G->vr_agt_step == 0.0f)
	{
		if ((c == 0.0f) && QCPP_SNE (G->mapname, qstr::vrtesthall))
		{
			F (OFS_PARM0) = bi::sprintf (qstr::dirparry_run_on_s_needs_map, G->mapname).bits ();
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (726853, 2, game::entry<qc::VR_AGT_Check>);
			// (its verdict; nothing set yet to put back)
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			return;
		}
		if (c == 0.0f)
		{
			G->vr_drpt_keep_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
			G->vr_drpt_keep_contact = qbi::cvar_hget (G->cvarh_vr_dirparry_contact);
			G->vr_drpt_keep_debug = qbi::cvar_hget (G->cvarh_vr_dirparry_debug);
			G->vr_drpt_keep_speed = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed);
			G->vr_drpt_keep_knight = qbi::cvar_hget (G->cvarh_vr_agknight);
			G->vr_drpt_keep_lust = qbi::cvar_hget (G->cvarh_vr_melee_bloodlust);
			// (0 is on: QVR_MELEEBLOODLUST_ENABLED)
			bi::cvar_set (qstr::vr_melee_bloodlust, Str (QI (bi::ftos (qk::QVR_MELEEBLOODLUST_DISABLED).bits ())));
			// (its own guard and parries out of it: its swing as forced)
			bi::cvar_set (qstr::vr_agrunt_parry, qstr::n0);
			// (your weapon held: not let go of)
			bi::localcmd (qstr::vr_mock_button_main_grip_1);
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
			G->vr_drpt_home = E (p)->origin;
			// (the monster's own blows' references need their kind's first case)
			if (qbi::rint (qbi::cvar_hget (G->cvarh_scratch1)) >= 13.0f)
			{
				// (scratch1 N >= 13: the line cases from N; they need no reference)
				float t90 = qbi::rint (qbi::cvar_hget (G->cvarh_scratch1));
				G->vr_drpt_case = t90;
				c = t90;
				if (c >= qk::VR_DRPT_BAKED)
				{
					return;
				}
				// (where the reference swings found you: a blow's knockback undone)
			}
		}
		bi::setorigin (Ent (p), G->vr_drpt_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::cvar_set (qstr::vr_dirparry_debug,
		              Str ((c == 9.0f) || float (c >= 13.0f) ? qstr::n1.id () : bi::ftos (G->vr_drpt_keep_debug).id ()));
		if ((c >= 13.0f) && (qbi::cvar_hget (G->cvarh_vr_mock_fast) >= 2.0f))
		{
			bi::cvar_set (qstr::vr_mock_fast, qstr::n1);
			G->vr_drpt_drawn_forced = 1.0f;
		}
		bi::cvar_set (qstr::vr_agknight, Str (c == 15.0f ? qstr::n1.id () : bi::ftos (G->vr_drpt_keep_knight).id ()));
		bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_contact_g_nl_2,
		                           c == 10.0f ? qbi::ceil (G->vr_drpt_gap7) + 1.0f : G->vr_drpt_keep_contact));
		bi::cvar_set (qstr::vr_agrunt_melee_speed,
		              Str ((c == 11.0f) || (c == 12.0f) ? qstr::n0_5.id () : bi::ftos (G->vr_drpt_keep_speed).id ()));
		float geo = qc::VR_DRPT_Geo (c);
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		G->vr_drpt_wid = geo < 2.0f ? WID_FIST : (geo == 6.0f ? WID_SHOTGUN : WID_SWORD);
		// (owned: kept in your hand)
		qc::VR_ItemUtil_EntSetItem (Ent (p), qk::IID_SWORD, 1.0f);
		qc::VR_ItemUtil_EntSetItem (Ent (p), qk::IID_SHOTGUN, 1.0f);
		Ent (p).set (&qfields::weapon, G->vr_drpt_wid);
		G->vr_drpt_posed = 0.0f;
		G->vr_drpt_until = G->time + 5.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (qc::VR_DRPT_Geo (c) >= 2.0f)
		{
			glm::vec3 h = E (p)->handpos;
			glm::vec3 r = E (p)->handrot;
			G->vr_drpt_lm = G->vr_drpt_wid == WID_SHOTGUN ? glm::vec3 (20.0f, 0.0f, 0.0f) : glm::vec3 (24.0f, 0.0f, 0.0f);
			Ent (p).set (&qfields::muzzlepos, h + qc::VR_DRPT_World (G->vr_drpt_lm, r));
			if ((E (p)->weapon != G->vr_drpt_wid) || !qc::VR_DRP_PlayerSeg (Ent (p), qk::cVR_MainHand) ||
			    (qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) < 10.0f))
			{
				if (G->time > G->vr_drpt_until)
				{
					t0 = qc::VR_DRPT_Name (c).bits ();
					F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_weapon_g_2,
					                             t0,
					                             E (p)->weapon,
					                             G->vr_drpt_wid,
					                             qbi::vlen (G->vr_drp_pb - G->vr_drp_pa))
					                    .bits ();
					F (OFS_PARM1) = 0.0f;
					QCPP_CALL (727050, 2, game::entry<qc::VR_AGT_Check>);
					G->vr_agt_step = 4.0f;
				}
				return;
			}
			G->vr_drpt_lg = qc::VR_DRPT_Local (G->vr_drp_pa - h, r);
			G->vr_drpt_lf = qc::VR_DRPT_Local (G->vr_drp_pb - h, r);
			float k = qc::VR_DRPT_Kind (c);
			glm::vec3 ra = k == 0.0f ? G->vr_drpt_r0a : G->vr_drpt_r2a;
			glm::vec3 rb = k == 0.0f ? G->vr_drpt_r0b : G->vr_drpt_r2b;
			// (the grunt spawns ahead of you: VR_AGT_Spawn)
			bi::makevectors (E (p)->angles);
			glm::vec3 toG = G->v_forward;
			toG.z = 0.0f;
			glm::vec3 side = qbi::normalize (qc::VR_Cross (qbi::normalize (toG), glm::vec3 (0.0f, 0.0f, 1.0f)));
			float gc = qc::VR_DRPT_Geo (c);
			float upright = (gc == 3.0f) || (gc == 4.0f);
			G->vr_drpt_axis = upright != 0.0f ? glm::vec3 (0.0f, 0.0f, 1.0f) : side;
			G->vr_drpt_center = (ra + ((rb - ra) * 0.600000024f)) +
			                    (gc == 7.0f ? side * 40.0f : glm::vec3 (0.0f, 0.0f, 0.0f));
			G->vr_drpt_rot = qc::VR_DRPT_Solve (G->vr_drpt_axis);
			bi::dprint (bi::sprintf (qstr::dirparry_test_weapon_g_its_line,
			                         E (p)->weapon,
			                         G->vr_drpt_lg,
			                         G->vr_drpt_lf,
			                         G->vr_drpt_rot,
			                         G->vr_drpt_center));
			G->vr_drpt_posed = 1.0f;
			qc::VR_DRPT_Apply (Ent (p));
		}
		if (c == 15.0f)
		{
			t0 = qc::VR_DRPT_Knight (60.0f).bits ();
			ternary_77545 = QI (t0);
		}
		else
		{
			float ternary_77546 = c >= 13.0f ? qc::VR_DRPT_LineWid (c) : WID_SWORD;
			ternary_77545 = qc::VR_AGT_Spawn (ternary_77546, 60.0f).ofs ();
		}
		G->vr_agt_grunt = Ent (ternary_77545);
		G->vr_drpt_lk = 0.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_drpt_posed != 0.0f)
	{
		qc::VR_DRPT_Apply (Ent (p));
	}
	if (G->vr_agt_step == 2.0f)
	{
		t0 = E (g_)->takedamage;
		t2 = E (g_)->vr_ag_prop.bits ();
		if (!(t0 && t2 && (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f) &&
		      qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			if (G->time > G->vr_drpt_until)
			{
				int t92 = qc::VR_DRPT_Name (c).id ();
				F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_takedamage_g,
				                             QF (t92),
				                             E (g_)->takedamage,
				                             float (E (g_)->vr_ag_prop != G->world))
				                    .bits ();
				F (OFS_PARM1) = 0.0f;
				QCPP_CALL (727183, 2, game::entry<qc::VR_AGT_Check>);
				G->vr_agt_step = 4.0f;
			}
			return;
		}
		qc::VR_AGST_Hold (Ent (g_), 0.0f);
		Ent (p).set (&qfields::health, 1000.0f);
		Ent (p).set (&qfields::armorvalue, 0.0f);
		if (c >= 11.0f)
		{
			// (rested: the cases before spent none of this one's; 0-10 as they were)
			Ent (p).set (&qfields::vr_stamina_used, 0.0f);
		}
		if ((c >= 13.0f) && (G->vr_drpt_lk > 0.0f))
		{
			{
				const SelfScope selfScope {Ent (g_)};
				Ent (g_).set (&qfields::enemy, Ent (p));
				qc::VR_AGP_Begin (G->vr_drpt_lk >= 4.0f ? qk::VR_AGP_SAW : qk::VR_AGP_SWING);
				Ent (g_).set (&qfields::vr_ag_act_kind, qbi::min_ (3.0f, G->vr_drpt_lk));
				Ent (g_).set (&qfields::vr_ag_act_hand, 0.0f);
				Ent (g_).set (&qfields::vr_ag_act_var, 0.5f);
			}
			G->vr_drpt_t0 = G->time;
			G->vr_agt_step = 3.0f;
			return;
		}
		G->vr_drpt_ev0 = G->vr_drp_evals;
		G->vr_drpt_pr0 = G->vr_drp_parries;
		G->vr_drpt_fx0 = G->vr_drp_fx_n;
		G->vr_drpt_dbg0 = G->vr_drp_dbg_n;
		G->vr_drpt_dbgf0 = G->vr_drp_dbg_final;
		G->vr_drpt_ln0 = G->vr_drp_line_n;
		G->vr_drp_line_worst = 0.0f;
		G->vr_drpt_shot = 0.0f;
		G->vr_drpt_hurt_at = 0.0f;
		G->vr_drpt_hurt_by = G->world;
		G->vr_drpt_swung = 0.0f;
		G->vr_drpt_len = 0.0f;
		G->vr_drp_hand = -1.0f;
		{
			const SelfScope selfScope2 {Ent (g_)};
			Ent (g_).set (&qfields::enemy, Ent (p));
			qc::VR_AGP_Begin (qk::VR_AGP_SWING);
			Ent (g_).set (&qfields::vr_ag_act_kind, qc::VR_DRPT_Kind (c));
			Ent (g_).set (&qfields::vr_ag_act_hand, 0.0f);
			// (its swing's variation fixed: a random one moved case 5's blade from run to run)
			Ent (g_).set (&qfields::vr_ag_act_var, 0.5f);
		}
		G->vr_drpt_t0 = G->time;
		G->vr_drpt_refd = 0.0f;
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		qc::VR_AGP_Times (Ent (g_));
		if (((c < 2.0f) && !G->vr_drpt_refd) && (G->time - G->vr_drpt_t0) >= (G->vr_agp_tw + (G->vr_agp_ts * 0.75f)))
		{
			G->vr_drpt_refd = 1.0f;
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			if (c == 0.0f)
			{
				G->vr_drpt_r0a = G->vr_ag_wa;
				G->vr_drpt_r0b = G->vr_ag_wb;
			}
			else
			{
				G->vr_drpt_r2a = G->vr_ag_wa;
				G->vr_drpt_r2b = G->vr_ag_wb;
			}
		}
		if (!G->vr_drpt_hurt_at && E (p)->health < 1000.0f)
		{
			G->vr_drpt_hurt_by = E (p)->dmg_inflictor;
			G->vr_drpt_hurt_at = G->time - G->vr_drpt_t0;
		}
		if ((c >= 13.0f) && !G->vr_drpt_shot && ((G->time - G->vr_drpt_t0) >= (G->vr_agp_tw + (G->vr_agp_ts * 0.5f))))
		{
			G->vr_drpt_shot = 1.0f;
			// (its line and the drawn weapon's ends in its own frame, printed)
			bi::localcmd (qstr::vr_dirparry_linecheck_dump_nl);
			if (qbi::cvar_hget (G->cvarh_scratch2) > 0.0f)
			{
				bi::localcmd (qstr::vr_dirparry_linecheck_look_nl_wait);
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_case_g_s_line_mid, c).bits ())));
			}
			else if (c == 13.0f)
			{
				// (mid-strike: its line, last frame's and the drawn ends)
				bi::cvar_set (qstr::vr_eyeshot, qstr::n3);
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_case_g_s_line_mid_2, c).bits ())));
			}
		}
		if (E (g_)->vr_ag_act == qk::VR_AGP_SWING)
		{
			G->vr_drpt_swung = G->time - G->vr_drpt_t0;
			G->vr_drpt_len = qc::VR_AGP_Length (Ent (g_));
		}
		t0 = G->time - G->vr_drpt_t0;
		t2 = qc::VR_AGP_Length (Ent (g_)) + 0.0500000007f;
		if (t0 < t2)
		{
			return;
		}
		// if(c >= 13 && vr_drpt_lk < (VR_DRPT_LineWid(c) == WID_CHAINSAW ? 4 : 3))
		t0 = c >= 13.0f;
		if (QI (t0))
		{
			float ternary_77550 = qc::VR_DRPT_LineWid (c) == 14.0f ? 4.0f : 3.0f;
			t2 = G->vr_drpt_lk < ternary_77550;
		}
		if (t0 && t2)
		{
			// (a line case: its next swing kind, then the chainsaw's thrust)
			G->vr_drpt_lk = G->vr_drpt_lk + 1.0f;
			G->vr_drpt_until = G->time + 5.0f;
			G->vr_agt_step = 2.0f;
			return;
		}
		qc::VR_DRPT_Judge (Ent (g_), c);
		G->vr_agt_step = 4.0f;
		return;
	}
	if (g_)
	{
		qc::VR_AGT_Remove (Ent (g_));
	}
	G->vr_agt_grunt = G->world;
	G->vr_drpt_posed = 0.0f;
	G->vr_drpt_case = G->vr_drpt_case + 1.0f;
	G->vr_agt_step = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
