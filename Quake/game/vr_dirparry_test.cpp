// vr_dirparry_test.cpp -- the game code of QuakeC's vr_dirparry_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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

#ifdef QVR_TESTS

namespace
{
namespace g
{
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
	// if(c == 0) { return "overhead vs your fists (reference)"; }
	if (c == 0.0f)
	{
		return qstr::overhead_vs_your_fists_reference;
	}
	// if(c == 1) { return "horizontal vs your fists (reference)"; }
	if (c == 1.0f)
	{
		return qstr::horizontal_vs_your_fists_reference;
	}
	// if(c == 2) { return "overhead vs your sword level across"; }
	if (c == 2.0f)
	{
		return qstr::overhead_vs_your_sword_level_across;
	}
	// if(c == 3) { return "overhead (straight down) vs your sword upright"; }
	if (c == 3.0f)
	{
		return qstr::overhead_straight_down_vs_your;
	}
	// if(c == 4) { return "horizontal vs your sword upright"; }
	if (c == 4.0f)
	{
		return qstr::horizontal_vs_your_sword_upright;
	}
	// if(c == 5) { return "horizontal vs your sword level across"; }
	if (c == 5.0f)
	{
		return qstr::horizontal_vs_your_sword_level_across;
	}
	// if(c == 6) { return "overhead vs a shotgun's barrel level across"; }
	if (c == 6.0f)
	{
		return qstr::overhead_vs_a_shotgun_s_barrel;
	}
	// if(c == 7) { return "overhead vs your sword level across, 40 units to the side"; }
	if (c == 7.0f)
	{
		return qstr::overhead_vs_your_sword_level_across_2;
	}
	// if(c == 9) { return "Show Directional Parry on: overhead vs your sword level across"; }
	if (c == 9.0f)
	{
		return qstr::show_directional_parry_on_overhead_vs;
	}
	// if(c == 10) { return "contact distance past its gap: overhead vs your sword level across, 40 units to the side"; }
	if (c == 10.0f)
	{
		return qstr::contact_distance_past_its_gap_overhead;
	}
	// if(c == 11) { return "Enemy Melee Speed 0.5: overhead vs your fists"; }
	if (c == 11.0f)
	{
		return qstr::enemy_melee_speed_0_5_overhead;
	}
	// if(c == 12) { return "Enemy Melee Speed 0.5: overhead vs your sword level across"; }
	if (c == 12.0f)
	{
		return qstr::enemy_melee_speed_0_5_overhead_2;
	}
	// if(c == 13) { return "the line on the drawn weapon: a grunt's sword, swings 0-3"; }
	if (c == 13.0f)
	{
		return qstr::the_line_on_the_drawn_weapon;
	}
	// if(c == 14) { return "the line on the drawn weapon: a grunt's axe, swings 0-3"; }
	if (c == 14.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_2;
	}
	// if(c == 15) { return "the line on the drawn weapon: an armed knight's sword, swings 0-3"; }
	if (c == 15.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_3;
	}
	// if(c == 16) { return "the line on the drawn weapon: a grunt's Mjolnir, swings 0-3"; }
	if (c == 16.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_4;
	}
	// if(c == 17) { return "the line on the drawn weapon: a grunt's chainsaw, swings 0-3 and its thrust"; }
	if (c == 17.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_5;
	}
	// if(c == 18) { return "the line on the drawn weapon: a grunt's crowbar (AD), swings 0-3"; }
	if (c == 18.0f)
	{
		return qstr::the_line_on_the_drawn_weapon_6;
	}
	// return "the line on the drawn weapon: a grunt's super axe (AD), swings 0-3";
	return qstr::the_line_on_the_drawn_weapon_7;
}

// vr_dirparry_test.qc:136
Ent VR_DRPT_Knight (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Knight);
	int p, oldself, g_;
	glm::vec3 fw, at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// traceline(p.origin, p.origin + fw * dist, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * dist), G->TRUE_, Ent (p));
	// vector at = trace_endpos - fw * 24;
	at = G->trace_endpos - (fw * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.classname = "monster_knight";
	game::self ().set (&qfields::classname, qstr::monster_knight);
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 725061, F (OFS_RETURN));
	// monster_knight();
	qc::monster_knight ();
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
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
	float g_, ternary;
	bool t0;
	// if(c >= 13)
	if (c >= 13.0f)
	{
		// return vr_drpt_lk; // (a line case: each swing kind in turn)
		return G->vr_drpt_lk;
	}
	// float g = VR_DRPT_Geo(c);
	g_ = qc::VR_DRPT_Geo (c);
	// return (g == 0 || g == 2 || g == 3 || g == 6 || g == 7) ? 0 : 2;
	t0 = (g_ == 0.0f) || (g_ == 2.0f);
	t0 = t0 || (g_ == 3.0f);
	t0 = t0 || (g_ == 6.0f);
	if (t0 || (g_ == 7.0f))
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
	float t0;
	// (fr_shots: not case 3, an upright sword against the overhead. Until the readable swings (9d6a030534) that overhead
	// came across you, 0.9 of its way sideways, and upright was square enough; it comes straight down now, along an
	// upright sword, and a cut like that is for a sword held across it: case 2, the same place. See VR_DRPT_Judge.)
	t0 = (c == 2.0f) || (c == 4.0f);
	t0 = t0 || (c == 6.0f);
	t0 = t0 || (c == 9.0f);
	t0 = t0 || (c == 10.0f);
	return t0 || (c == 12.0f);
}

// vr_dirparry_test.qc:178
glm::vec3 VR_DRPT_Local (glm::vec3 d, glm::vec3 ang)
{
	QCPP_ENTERF (21077);
	float t3, t4, t5;
	// makevectors(ang);
	bi::makevectors (ang);
	// return [d * v_forward, d * v_right, d * v_up];
	t3 = qdot (d, G->v_forward);
	t4 = qdot (d, G->v_right);
	t5 = qdot (d, G->v_up);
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
	glm::vec3 v0;
	// makevectors(ang);
	bi::makevectors (ang);
	// return v_forward * l_x + v_right * l_y + v_up * l_z;
	v0 = (G->v_forward * l.x) + (G->v_right * l.y);
	return v0 + (G->v_up * l.z);
}

// vr_dirparry_test.qc:191
glm::vec3 VR_DRPT_Solve (glm::vec3 axis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Solve);
	float best, step, pass, span, ternary, lo, ternary_77520, x, ternary_77522, y, ternary_77524, ternary_77525, z,
	    ternary_77527, ternary_77528, d;
	glm::vec3 dl, ba, a, c, ternary_77529, v0;
	// vector dl = normalize(vr_drpt_lf - vr_drpt_lg);
	dl = qbi::normalize (G->vr_drpt_lf - G->vr_drpt_lg);
	// float best = -1;
	best = -1.0f;
	// vector ba = '0 0 0';
	ba = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector a = '0 0 0';
	a = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float step = 15;
	step = 15.0f;
	// for(float pass = 0; pass < 2; pass++)
	pass = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(pass < 2.0f))
			break;
		// vector c = ba;
		c = ba;
		// float span = pass == 0 ? 0 : 12;
		if (pass == 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 12.0f;
		}
		span = ternary;
		// float lo = pass == 0 ? -90 : -span;
		if (pass == 0.0f)
		{
			ternary_77520 = -90.0f;
		}
		else
		{
			ternary_77520 = 0.0f - span;
		}
		lo = ternary_77520;
		// for(float x = lo; x <= (pass == 0 ? 90 : span); x += step)
		x = lo;
		for (;;)
		{
			frame.loop ();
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
			// for(float y = (pass == 0 ? 0 : -span); y <= (pass == 0 ? 345 : span); y += step)
			if (pass == 0.0f)
			{
				ternary_77524 = 0.0f;
			}
			else
			{
				ternary_77524 = 0.0f - span;
			}
			y = ternary_77524;
			for (;;)
			{
				frame.loop ();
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
				// for(float z = (pass == 0 ? 0 : -span); z <= (pass == 0 ? 345 : span); z += step)
				if (pass == 0.0f)
				{
					ternary_77527 = 0.0f;
				}
				else
				{
					ternary_77527 = 0.0f - span;
				}
				z = ternary_77527;
				for (;;)
				{
					frame.loop ();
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
					// a = pass == 0 ? [x, y, z] : c + [x, y, z];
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
					// float d = fabs(normalize(VR_DRPT_World(dl, a)) * axis);
					d = qbi::fabs (qdot (qbi::normalize (qc::VR_DRPT_World (dl, a)), axis));
					// if(d > best)
					if (d > best)
					{
						// best = d;
						best = d;
						// ba = a;
						ba = a;
					}
					// }
					z = z + step;
				}
				// }
				y = y + step;
			}
			// }
			x = x + step;
		}
		// step = 3;
		step = 3.0f;
		// }
		pass = pass + 1.0f;
	}
	// return ba;
	return ba;
}

// vr_dirparry_test.qc:225
void VR_DRPT_Apply (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Apply);
	glm::vec3 g_, f, m;
	// vector g = VR_DRPT_World(vr_drpt_lg, vr_drpt_rot);
	g_ = qc::VR_DRPT_World (G->vr_drpt_lg, G->vr_drpt_rot);
	// vector f = VR_DRPT_World(vr_drpt_lf, vr_drpt_rot);
	f = qc::VR_DRPT_World (G->vr_drpt_lf, G->vr_drpt_rot);
	// vector m = VR_DRPT_World(vr_drpt_lm, vr_drpt_rot);
	m = qc::VR_DRPT_World (G->vr_drpt_lm, G->vr_drpt_rot);
	// p.handrot = vr_drpt_rot;
	p.set (&qfields::handrot, G->vr_drpt_rot);
	// p.handpos = vr_drpt_center - (g + f) * 0.5;
	p.set (&qfields::handpos, G->vr_drpt_center - ((g_ + f) * 0.5f));
	// vr_drpt_hand = p.handpos;
	G->vr_drpt_hand = E (p)->handpos;
	// p.muzzlepos = p.handpos + m;
	p.set (&qfields::muzzlepos, E (p)->handpos + m);
	// p.handvel = '0 0 0';
	p.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_dirparry_test.qc:240
void VR_DRPT_TimingCurve ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_TimingCurve);
	float t1 = F (77512); // (read before written on a path: the VM's slot)
	float w, f, gr, lf, least, mid, ok, prevE, prevL, t, e, l, t0, t2;
	// float w = max(0, cvar_hget(cvarh_vr_dirparry_timed_window));
	w = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_timed_window));
	// float f = max(0.001, cvar_hget(cvarh_vr_dirparry_offtime_fade));
	f = qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime_fade));
	// float gr = max(0, cvar_hget(cvarh_vr_dirparry_late_grace));
	gr = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_grace));
	// float lf = max(0.001, cvar_hget(cvarh_vr_dirparry_late_fade));
	lf = qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_dirparry_late_fade));
	// float least = min(1, max(0, cvar_hget(cvarh_vr_dirparry_offtime)));
	least = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dirparry_offtime)));
	// float mid = (1 + least) * 0.5;
	mid = (1.0f + least) * 0.5f;
	// float ok = ((VR_DRP_TimingShare(0, 0) == 1) && (VR_DRP_TimingShare(w, 0) == 1) && (VR_DRP_TimingShare(0, gr) == 1) &&
	t0 = qc::VR_DRP_TimingShare (0.0f, 0.0f) == 1.0f;
	if (QI (t0))
	{
		t1 = qc::VR_DRP_TimingShare (w, 0.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qc::VR_DRP_TimingShare (0.0f, gr) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (fabs(VR_DRP_TimingShare(w + f * 0.5, 0) - mid) < 0.001) && (fabs(VR_DRP_TimingShare(0, gr + lf * 0.5) - mid) < 0.001) &&
		t1 = qbi::fabs (qc::VR_DRP_TimingShare (w + (f * 0.5f), 0.0f) - mid) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::fabs (qc::VR_DRP_TimingShare (0.0f, gr + (lf * 0.5f)) - mid) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (fabs(VR_DRP_TimingShare(w + f, 0) - least) < 0.001) && (fabs(VR_DRP_TimingShare(0, gr + lf) - least) < 0.001) &&
		t1 = qbi::fabs (qc::VR_DRP_TimingShare (w + f, 0.0f) - least) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::fabs (qc::VR_DRP_TimingShare (0.0f, gr + lf) - least) < 0.00100000005f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (fabs(VR_DRP_TimingShare(5, 5) - least) < 0.001) && (least <= 0.5));
		t1 = qbi::fabs (qc::VR_DRP_TimingShare (5.0f, 5.0f) - least) < 0.00100000005f;
	}
	t0 = t0 && t1;
	t1 = least <= 0.5f;
	ok = t0 && t1;
	// float prevE = 2;
	prevE = 2.0f;
	// float prevL = 2;
	prevL = 2.0f;
	// for(float t = 0; t <= 1; t += 0.01)
	t = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t <= 1.0f))
			break;
		// float e = VR_DRP_TimingShare(t, 0);
		e = qc::VR_DRP_TimingShare (t, 0.0f);
		// float l = VR_DRP_TimingShare(0, t);
		l = qc::VR_DRP_TimingShare (0.0f, t);
		// ok = (ok && (e <= prevE + 0.000001) && (l <= prevL + 0.000001));
		t0 = ok != 0.0f;
		if (QI (t0))
		{
			t0 = e <= (prevE + 9.99999997e-07f);
		}
		t0 = ok && t0;
		if (QI (t0))
		{
			t1 = l <= (prevL + 9.99999997e-07f);
		}
		ok = t0 && t1;
		// prevE = e;
		prevE = e;
		// prevL = l;
		prevL = l;
		// }
		t = t + 0.00999999978f;
	}
	// "past the fades %.2f, never rising", f * 0.5, VR_DRP_TimingShare(w + f * 0.5, 0), lf * 0.5,
	t0 = f * 0.5f;
	F (OFS_RETURN) = qc::VR_DRP_TimingShare (w + (f * 0.5f), 0.0f);
	t1 = lf * 0.5f;
	// VR_DRP_TimingShare(0, gr + lf * 0.5), least), ok);
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = gr + (lf * 0.5f);
	t2 = F (OFS_RETURN);
	QCPP_CALL (725419, 2, qct::VR_DRP_TimingShare);
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::dirparry_the_timing_s_share_his, t0, t2, t1, F (OFS_RETURN), least).bits ())),
	                  ok);
	// };
}

// vr_dirparry_test.qc:267
void VR_DRPT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_End);
	float t0;
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// VR_DRPT_TimingCurve();
	qc::VR_DRPT_TimingCurve ();
	// cvar_set("vr_agrunt_parry", ftos(vr_drpt_keep_parry));
	bi::cvar_set (qstr::vr_agrunt_parry, Str (QI (bi::ftos (G->vr_drpt_keep_parry).bits ())));
	// localcmd(sprintf("tune vr_dirparry_contact %g\ntune vr_dirparry_through_monster 0\ntune vr_dirparry_through_armed 0\n", vr_drpt_keep_contact)); // (tunables: se
	bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_contact_g_nl, G->vr_drpt_keep_contact));
	// cvar_set("vr_dirparry_debug", ftos(vr_drpt_keep_debug));
	bi::cvar_set (qstr::vr_dirparry_debug, Str (QI (bi::ftos (G->vr_drpt_keep_debug).bits ())));
	// if(vr_drpt_drawn_forced)
	if (G->vr_drpt_drawn_forced != 0.0f)
	{
		// cvar_set("vr_mock_fast", "2"); // (undrawn again, as the run started)
		bi::cvar_set (qstr::vr_mock_fast, qstr::n2);
		// vr_drpt_drawn_forced = FALSE;
		G->vr_drpt_drawn_forced = G->cVR_OffHand;
	}
	// cvar_set("vr_agrunt_melee_speed", ftos(vr_drpt_keep_speed));
	bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_drpt_keep_speed).bits ())));
	// cvar_set("vr_agknight", ftos(vr_drpt_keep_knight));
	bi::cvar_set (qstr::vr_agknight, Str (QI (bi::ftos (G->vr_drpt_keep_knight).bits ())));
	// cvar_set("vr_melee_bloodlust", ftos(vr_drpt_keep_lust));
	bi::cvar_set (qstr::vr_melee_bloodlust, Str (QI (bi::ftos (G->vr_drpt_keep_lust).bits ())));
	// localcmd("vr_mock_button main grip 0\n");
	bi::localcmd (qstr::vr_mock_button_main_grip_0);
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (Ent (p));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// vr_drpt_case = 0;
	G->vr_drpt_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_dirparry_test.qc:291
void VR_DRPT_Judge (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Judge);
	float hurt, evals, parries, fx, want, ok, al, mid, extra, dn, df, lr, sr, ar, ln, dp, de, half, t0, t4;
	int p, got, ternary;
	glm::vec3 tf, tl, bx, yl;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// float hurt = 1000 - p.health;
	hurt = 1000.0f - E (p)->health;
	// float evals = vr_drp_evals - vr_drpt_ev0;
	evals = G->vr_drp_evals - G->vr_drpt_ev0;
	// float parries = vr_drp_parries - vr_drpt_pr0;
	parries = G->vr_drp_parries - G->vr_drpt_pr0;
	// float fx = vr_drp_fx_n - vr_drpt_fx0;
	fx = G->vr_drp_fx_n - G->vr_drpt_fx0;
	// float want = VR_DRPT_Wants(c);
	want = qc::VR_DRPT_Wants (c);
	// fx, evals);
	got = bi::sprintf (qstr::hurt_g_directional_parries_g_early, hurt, parries, G->vr_drp_early, fx, evals).id ();
	// if(vr_drp_hand >= 0)
	if (G->vr_drp_hand >= 0.0f)
	{
		// got = sprintf("%s; last: score %.2f, %.0f deg off square, gap %.1f", got, vr_drp_score, vr_drp_off, vr_drp_gap);
		got = bi::sprintf (qstr::s_last_score_2f_0f_deg, got, G->vr_drp_score, G->vr_drp_off, G->vr_drp_gap).id ();
		// float al = fabs(normalize(vr_drp_pb - vr_drp_pa) * vr_drpt_axis);
		al = qbi::fabs (qdot (qbi::normalize (G->vr_drp_pb - G->vr_drp_pa), G->vr_drpt_axis));
		// float mid = vlen((vr_drp_pa + vr_drp_pb) * 0.5 - vr_drpt_center);
		mid = qbi::vlen (((G->vr_drp_pa + G->vr_drp_pb) * 0.5f) - G->vr_drpt_center);
		// vlen(vr_drpt_center - p.origin), vlen(p.handpos - vr_drpt_hand));
		t0 = qbi::vlen (G->vr_drpt_center - E (p)->origin);
		F (OFS_RETURN) = qbi::vlen (E (p)->handpos - G->vr_drpt_hand);
		got = bi::sprintf (qstr::s_your_line_along_the_axis, got, al, mid, t0, F (OFS_RETURN)).id ();
		// vector tf = p.origin - g.origin;
		tf = E (p)->origin - E (g_)->origin;
		// tf_z = 0;
		tf.z = 0.0f;
		// tf = normalize(tf);
		tf = qbi::normalize (tf);
		// vector tl = VR_Cross('0 0 1', tf); // (its left)
		tl = qc::VR_Cross (glm::vec3 (0.0f, 0.0f, 1.0f), tf);
		// vector bx = normalize(vr_drp_eb - vr_drp_ea);
		bx = qbi::normalize (G->vr_drp_eb - G->vr_drp_ea);
		// got = sprintf("%s; (towards you, its left, up) its blade [%.2f %.2f %.2f]", got, bx * tf, bx * tl, bx_z);
		got = bi::sprintf (qstr::s_towards_you_its_left_up, got, qdot (bx, tf), qdot (bx, tl), bx.z).id ();
		// got = sprintf("%s, its way [%.2f %.2f %.2f] (%.2f s)", got, vr_drp_sweep * tf, vr_drp_sweep * tl, vr_drp_sweep_z,
		// vr_drp_tau);
		got = bi::sprintf (qstr::s_its_way_2f_2f_2f,
		                   got,
		                   qdot (G->vr_drp_sweep, tf),
		                   qdot (G->vr_drp_sweep, tl),
		                   G->vr_drp_sweep.z,
		                   G->vr_drp_tau)
		          .id ();
		// vector yl = normalize(vr_drp_pb - vr_drp_pa);
		yl = qbi::normalize (G->vr_drp_pb - G->vr_drp_pa);
		// got = sprintf("%s, your line [%.2f %.2f %.2f]", got, yl * tf, yl * tl, yl_z);
		got = bi::sprintf (qstr::s_your_line_2f_2f_2f, got, qdot (yl, tf), qdot (yl, tl), yl.z).id ();
	}
	// if(c == 0)
	if (c == 0.0f)
	{
		// vr_drpt_ref_hurt = hurt;
		G->vr_drpt_ref_hurt = hurt;
		// vr_drpt_ref_at = vr_drpt_hurt_at;
		G->vr_drpt_ref_at = G->vr_drpt_hurt_at;
		// vr_drpt_ref_swung = vr_drpt_swung;
		G->vr_drpt_ref_swung = G->vr_drpt_swung;
		// vr_drpt_ref_len = vr_drpt_len;
		G->vr_drpt_ref_len = G->vr_drpt_len;
	}
	// if(c == 7)
	if (c == 7.0f)
	{
		// vr_drpt_gap7 = vr_drp_gap;
		G->vr_drpt_gap7 = G->vr_drp_gap;
	}
	// float extra = TRUE;
	extra = G->TRUE_;
	if (c == 3.0f)
	{
		// (It lands for the angle, not for a miss or a late hand: the swing comes straight down, and your sword is so far
		// off square that the angle's marks alone are under the parry's score. A sideways overhead fails here.)
		const float lenient = G->vr_drp_lims.x, zero = G->vr_drp_lims.y;
		const float marks = (zero - G->vr_drp_off) / qbi::max_ (1.0f, zero - lenient);
		extra = G->vr_drp_hand >= 0.0f && G->vr_drp_sweep.z < -0.7f && qbi::fabs (qdot (G->vr_drp_sweep, tl)) < 0.3f &&
		        marks < qbi::cvar_hget (G->cvarh_vr_dirparry_threshold);
	}
	// if(c == 9)
	if (c == 9.0f)
	{
		// float dn = vr_drp_dbg_n - vr_drpt_dbg0;
		dn = G->vr_drp_dbg_n - G->vr_drpt_dbg0;
		// float df = vr_drp_dbg_final - vr_drpt_dbgf0;
		df = G->vr_drp_dbg_final - G->vr_drpt_dbgf0;
		// extra = ((dn >= 2) && (df == 1));
		extra = (dn >= 2.0f) && (df == 1.0f);
		// got = sprintf("%s; the view took %g readings, %g a strike's verdict", got, dn, df);
		got = bi::sprintf (qstr::s_the_view_took_g_readings, got, dn, df).id ();
		// cvar_set("vr_eyeshot", "3"); // (its verdict held 3 s from its blow: drawn now)
		bi::cvar_set (qstr::vr_eyeshot, qstr::n3);
		// VR_AGT_Print("dirparryshot: the strike's verdict held");
		qc::VR_AGT_Print (qstr::dirparryshot_the_strike_s_verdict_held);
	}
	// if(c == 10)
	if (c == 10.0f)
	{
		// got = sprintf("%s; contact distance %s (case 7: %.1f units apart)", got, ftos(cvar_hget(cvarh_vr_dirparry_contact)),
		bi::ftos (qbi::cvar_hget (G->cvarh_vr_dirparry_contact));
		// vr_drpt_gap7);
		got = bi::sprintf (qstr::s_contact_distance_s_case_7, got, F (OFS_RETURN), G->vr_drpt_gap7).id ();
	}
	// if((c == 11) || (c == 12))
	t4 = c == 12.0f;
	if ((c == 11.0f) || t4)
	{
		// float lr = vr_drpt_len / max(0.001, vr_drpt_ref_len);
		lr = G->vr_drpt_len / qbi::max_ (0.00100000005f, G->vr_drpt_ref_len);
		// float sr = vr_drpt_swung / max(0.001, vr_drpt_ref_swung);
		sr = G->vr_drpt_swung / qbi::max_ (0.00100000005f, G->vr_drpt_ref_swung);
		// extra = ((fabs(lr - 2) < 0.01) && (((sr >= 1.8) && (sr <= 2.2)) || (c == 12)));
		t0 = qbi::fabs (lr - 2.0f) < 0.00999999978f;
		if (QI (t0))
		{
			t4 = (sr >= 1.79999995f) && (sr <= 2.20000005f);
			t4 = t4 || (c == 12.0f);
		}
		extra = t0 && t4;
		// got = sprintf("%s; its length %.3f s (x%.3f), its end %.2f s (x%.2f)", got, vr_drpt_len, lr, vr_drpt_swung, sr);
		got = bi::sprintf (qstr::s_its_length_3f_s_x, got, G->vr_drpt_len, lr, G->vr_drpt_swung, sr).id ();
		// if(c == 11)
		if (c == 11.0f)
		{
			// float ar = vr_drpt_hurt_at / max(0.001, vr_drpt_ref_at);
			ar = G->vr_drpt_hurt_at / qbi::max_ (0.00100000005f, G->vr_drpt_ref_at);
			// extra = (extra && (fabs(ar - 2) <= 0.05) && (hurt == vr_drpt_ref_hurt));
			t0 = extra != 0.0f;
			if (QI (t0))
			{
				t0 = qbi::fabs (ar - 2.0f) <= 0.0500000007f;
			}
			extra = (extra && t0) && (hurt == G->vr_drpt_ref_hurt);
			// got = sprintf("%s; hurt %g at %.3f s (x%.3f; full speed: %g)", got, hurt, vr_drpt_hurt_at, ar, vr_drpt_ref_hurt);
			got = bi::sprintf (qstr::s_hurt_g_at_3f_s, got, hurt, G->vr_drpt_hurt_at, ar, G->vr_drpt_ref_hurt).id ();
		}
		// if(c >= 13)
	}
	if (c >= 13.0f)
	{
		// float ln = vr_drp_line_n - vr_drpt_ln0;
		ln = G->vr_drp_line_n - G->vr_drpt_ln0;
		// extra = ((ln >= 20) && (vr_drp_line_worst <= 1));
		extra = (ln >= 20.0f) && (G->vr_drp_line_worst <= 1.0f);
		// ln, vr_drp_line_worst);
		got = bi::sprintf (qstr::s_its_line_measured_on_g, got, ln, G->vr_drp_line_worst).id ();
	}
	// if(c >= 13)
	if (c >= 13.0f)
	{
		// ok = extra; // (its blow lands or not: only the line is judged)
		ok = extra;
		// else if(want)
	}
	else if (want != 0.0f)
	{
		// float dp = VR_AG_SegDist(vr_drp_fx_at, vr_drp_fx_at, vr_drp_pa, vr_drp_pb);
		dp = qc::VR_AG_SegDist (G->vr_drp_fx_at, G->vr_drp_fx_at, G->vr_drp_pa, G->vr_drp_pb);
		// float de = VR_AG_SegDist(vr_drp_fx_at, vr_drp_fx_at, vr_drp_ea, vr_drp_eb);
		de = qc::VR_AG_SegDist (G->vr_drp_fx_at, G->vr_drp_fx_at, G->vr_drp_ea, G->vr_drp_eb);
		// float half = max(0.5, cvar_hget(cvarh_vr_dirparry_contact)) * 0.5 + 0.01; // (the meeting: the middle of the nearest points)
		t0 = qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_dirparry_contact)) * 0.5f;
		half = t0 + 0.00999999978f;
		// ok = ((hurt == 0) && (parries == 1) && (fx == 1) && (vlen(vr_drp_fx_at - vr_drp_at) <= 2) && (dp <= half) && (de <= half));
		t0 = (hurt == 0.0f) && (parries == 1.0f);
		t4 = fx == 1.0f;
		t0 = t0 && t4;
		if (QI (t0))
		{
			t4 = qbi::vlen (G->vr_drp_fx_at - G->vr_drp_at) <= 2.0f;
		}
		t0 = t0 && t4;
		t0 = t0 && (dp <= half);
		ok = t0 && (de <= half);
		// got = sprintf("%s; sparks %.1f units off your line, %.1f off its blade", got, dp, de);
		got = bi::sprintf (qstr::s_sparks_1f_units_off_your, got, dp, de).id ();
		// else
		// ok = ((hurt > 0) && (parries == 0) && (fx == 0) && ((VR_DRPT_Geo(c) < 2) || (evals > 0)));
	}
	else
	{
		t0 = (hurt > 0.0f) && (parries == 0.0f);
		t4 = fx == 0.0f;
		t0 = t0 && t4;
		if (QI (t0))
		{
			t4 = qc::VR_DRPT_Geo (c) < 2.0f;
			t4 = t4 || (evals > 0.0f);
		}
		ok = t0 && t4;
		// ok = (ok && extra);
	}
	ok = ok && extra;
	// VR_AGT_Check(sprintf("dirparry %s: %s; expected %s", VR_DRPT_Name(c), got, want ? "parried, no damage, sparks at "
	t4 = qc::VR_DRPT_Name (c).bits ();
	if (want != 0.0f)
	{
		ternary = qstr::parried_no_damage_sparks_at_the.id ();
		// "the meeting" : "the blow lands"), ok);
	}
	else
	{
		ternary = qstr::the_blow_lands.id ();
	}
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::dirparry_s_s_expected_s, t4, got, ternary).bits ())), ok);
	// };
}

// vr_dirparry_test.qc:390
float VR_DRPT_BKind (float c)
{
	const FnFrame frame (fnum::VR_DRPT_BKind);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507;
	// return c < 26 ? 0 : c < 29 ? 1 : c < 31 ? 2 : c < 33 ? 3 : c < 35 ? 4 : c < 38 ? 5 : c < 41 ? 7 : c < 43 ? 6 : 8;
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
	bool t0;
	// if((c == 20) || (c == 26) || (c == 29) || (c == 31) || (c == 33) || (c == 35) || (c == 38) || (c == 41) || (c == 43))
	t0 = (c == 20.0f) || (c == 26.0f);
	t0 = t0 || (c == 29.0f);
	t0 = t0 || (c == 31.0f);
	t0 = t0 || (c == 33.0f);
	t0 = t0 || (c == 35.0f);
	t0 = t0 || (c == 38.0f);
	t0 = t0 || (c == 41.0f);
	if (t0 || (c == 43.0f))
	{
		// return 0;
		return 0.0f;
	}
	// if((c == 22) || (c == 28))
	if ((c == 22.0f) || (c == 28.0f))
	{
		// return 2;
		return 2.0f;
	}
	// if((c == 23) || (c == 45))
	if ((c == 23.0f) || (c == 45.0f))
	{
		// return 4;
		return 4.0f;
	}
	// if((c == 24) || (c == 46))
	if ((c == 24.0f) || (c == 46.0f))
	{
		// return 5;
		return 5.0f;
	}
	// if((c == 25) || (c == 47))
	if ((c == 25.0f) || (c == 47.0f))
	{
		// return 6;
		return 6.0f;
	}
	// return c == 42 ? 3 : ((c == 36) || (c == 39)) ? 7 : ((c == 37) || (c == 40)) ? 8 : 1;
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
	// if(k == 8)
	if (k == 8.0f)
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (g_);
		// return vr_agp_tw + vr_agp_ts * 0.75;
		return G->vr_agp_tw + (G->vr_agp_ts * 0.75f);
	}
	// return k == 0 ? 0.75 : k == 1 ? 0.45 : k == 2 ? 0.85 : k == 3 ? 0.55 : k == 4 ? 0.9 : k == 5 ? 0.31 : 0.01;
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
	float k, r;
	int who, ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508, ternary_77509,
	    ternary_77510, ternary_77511, ternary_77512, ternary_77513, ternary_77514, ternary_77515, ternary_77516,
	    ternary_77517, ternary_77518;
	// float k = VR_DRPT_BKind(c);
	k = qc::VR_DRPT_BKind (c);
	// float r = VR_DRPT_BRole(c);
	r = qc::VR_DRPT_BRole (c);
	// string who = k == 0 ? "a knight's chop" : k == 1 ? "an ogre's swing" : k == 2 ? "an ogre's smash" : k == 3 ?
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
					// "a fiend's claw" : k == 4 ? "a shambler's smash" : k == 5 ? "a dog's bite" : k == 6 ? "a knight's blow as it stands" :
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
								// k == 7 ? "a fiend's leap" : "an armed grunt's overhead";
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
	who = ternary;
	// return sprintf("%s vs %s", who, r == 0 ? "your fists (reference)" : r == 1 ? "your sword across it, held early" : r == 2 ?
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
				// "your sword along its way" : r == 3 ? "your sword level across ahead (the guard)" : r == 4 ? "your sword moved in" : r == 5 ?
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
							// "your sword turned in" : r == 6 ? "your sword across it, half let through" : r == 7 ? "your sword level across" : "your sword upright");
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
	int was, t0;
	// entity was = self;
	was = G->self.ofs ();
	// self = g;
	G->self = g_;
	// g.enemy = VR_Player();
	g_.set (&qfields::enemy, bi::find (G->world, fld::classname, qstr::player));
	// if(k != 8)
	if (k != 8.0f)
	{
		// g.vr_melee_begun = time;
		g_.set (&qfields::vr_melee_begun, G->time);
		// vr_melee_begun_last = time;
		G->vr_melee_begun_last = G->time;
	}
	// if(k == 0) { knight_atk1(); }
	switch (qcpp_case (k))
	{
		case 0:
			game::playFrame (G->knight_atk1);
			// else if(k == 1) { ogre_swing1(); }
			break;
		case 1:
			game::playFrame (G->ogre_swing1);
			// else if(k == 2) { ogre_smash1(); }
			break;
		case 2:
			game::playFrame (G->ogre_smash1);
			// else if(k == 3) { demon1_atta1(); }
			break;
		case 3:
			game::playFrame (G->demon1_atta1);
			// else if(k == 4) { sham_smash1(); }
			break;
		case 4:
			game::playFrame (G->sham_smash1);
			// else if(k == 5) { dog_atta1(); }
			break;
		case 5:
			game::playFrame (G->dog_atta1);
			// else if(k == 7)
			break;
		case 7:
			// g.frame = 36;
			g_.set (&qfields::frame, 36.0f);
			// g.flags = g.flags - (g.flags & FL_ONGROUND);
			t0 = QI (E (g_)->flags - (float)((int)E (g_)->flags & (int)G->FL_ONGROUND_));
			g_.set (&qfields::flags, QF (t0));
			// T_Damage(g.enemy, g, g, 30);
			qc::T_Damage (E (g_)->enemy, g_, g_, 30.0f);
			// else if(k == 8)
			break;
		case 8:
			// VR_AGP_Begin(VR_AGP_SWING);
			qc::VR_AGP_Begin (G->VR_ATT_DAGGER_);
			// g.vr_ag_act_kind = 0;
			g_.set (&qfields::vr_ag_act_kind, 0.0f);
			// g.vr_ag_act_hand = 0;
			g_.set (&qfields::vr_ag_act_hand, 0.0f);
			// g.vr_ag_act_var = 0.5;
			g_.set (&qfields::vr_ag_act_var, 0.5f);
			// else { T_Damage(g.enemy, g, g, 10); }
			break;
		default:
			qc::T_Damage (E (g_)->enemy, g_, g_, 10.0f);
			// self = was;
			break;
	}
	G->self = Ent (was);
	// };
}

// vr_dirparry_test.qc:480
void VR_DRPT_BFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_BFrame);
	float t1 = F (77585); // (read before written on a path: the VM's slot)
	float t2 = F (77586); // (read before written on a path: the VM's slot)
	float c, k, r, ternary, ternary_77505, ternary_77506, dist, ternary_77523, ternary_77524, ternary_77525,
	    ternary_77526, ternary_77534, ternary_77535, ternary_77536, ternary_77537, late, ternary_77542, ternary_77543,
	    ternary_77544, ternary_77545, ternary_77546, tt, ternary_77548, hurt, evals, parries, fx, ok, t0;
	int t7 = I (87719); // (read before written on a path: the VM's slot)
	int p, g_, ternary_77533, lt, got, ternary_77583;
	glm::vec3 h, hr, ahead, ternary_77516, ternary_77519, fw, at, ternary_77539, ra0, rb0, ra1, rb1, ternary_77561,
	    ternary_77564, ax, way, ptr, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_drpt_case;
	c = G->vr_drpt_case;
	// float k = VR_DRPT_BKind(c);
	k = qc::VR_DRPT_BKind (c);
	// float r = VR_DRPT_BRole(c);
	r = qc::VR_DRPT_BRole (c);
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// setorigin(p, vr_drpt_home);
		bi::setorigin (Ent (p), G->vr_drpt_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// cvar_set("vr_agknight", "0");
		bi::cvar_set (qstr::vr_agknight, qstr::n0);
		// localcmd(sprintf("tune vr_dirparry_contact %g\n", vr_drpt_keep_contact));
		bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_contact_g_nl_2, G->vr_drpt_keep_contact));
		// localcmd(sprintf("tune vr_dirparry_through_monster %g\ntune vr_dirparry_through_armed %g\n", ((r == 6) && (k != 8)) ? 0.5 : 0, ((r == 6) && (k == 8)) ? 0.5 : 0)
		if ((r == 6.0f) && (k != 8.0f))
		{
			ternary = 0.5f;
		}
		else
		{
			ternary = 0.0f;
		}
		if ((r == 6.0f) && (k == 8.0f))
		{
			ternary_77505 = 0.5f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_through_monster_g, ternary, ternary_77505));
		// cvar_set("vr_dirparry_debug", ftos(vr_drpt_keep_debug));
		bi::cvar_set (qstr::vr_dirparry_debug, Str (QI (bi::ftos (G->vr_drpt_keep_debug).bits ())));
		// cvar_set("vr_agrunt_melee_speed", ftos(vr_drpt_keep_speed));
		bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_drpt_keep_speed).bits ())));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// vr_drpt_wid = r == 0 ? WID_FIST : WID_SWORD;
		if (r == 0.0f)
		{
			ternary_77506 = 0.0f;
		}
		else
		{
			ternary_77506 = 13.0f;
		}
		G->vr_drpt_wid = ternary_77506;
		// VR_ItemUtil_EntSetItem(p, IID_SWORD, TRUE);
		qc::VR_ItemUtil_EntSetItem (Ent (p), G->QVR_DECAL_MELEEMARK_, G->TRUE_);
		// p.weapon = vr_drpt_wid;
		Ent (p).set (&qfields::weapon, G->vr_drpt_wid);
		// vr_drpt_posed = FALSE;
		G->vr_drpt_posed = G->cVR_OffHand;
		// vr_drpt_until = time + 5;
		G->vr_drpt_until = G->time + 5.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(r != 0)
		if (r != 0.0f)
		{
			// vector h = p.handpos;
			h = E (p)->handpos;
			// vector hr = p.handrot;
			hr = E (p)->handrot;
			// vr_drpt_lm = '24 0 0';
			G->vr_drpt_lm = glm::vec3 (24.0f, 0.0f, 0.0f);
			// p.muzzlepos = h + VR_DRPT_World(vr_drpt_lm, hr);
			v0 = h + qc::VR_DRPT_World (G->vr_drpt_lm, hr);
			Ent (p).set (&qfields::muzzlepos, v0);
			// if(p.weapon != vr_drpt_wid || !VR_DRP_PlayerSeg(p, cVR_MainHand) || vlen(vr_drp_pb - vr_drp_pa) < 10)
			t0 = E (p)->weapon != G->vr_drpt_wid;
			if (!QI (t0))
			{
				t1 = !qc::VR_DRP_PlayerSeg (Ent (p), G->TRUE_);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) < 10.0f;
			}
			if (t0 || t1)
			{
				// if(time > vr_drpt_until)
				if (G->time > G->vr_drpt_until)
				{
					// VR_AGT_Check(sprintf("dirparry %s: timed out (weapon %g, want %g, its line %.1f)", VR_DRPT_BName(c), p.weapon,
					// vr_drpt_wid, vlen(vr_drp_pb - vr_drp_pa)), FALSE);
					t0 = qc::VR_DRPT_BName (c).bits ();
					F (OFS_RETURN) = qbi::vlen (G->vr_drp_pb - G->vr_drp_pa);
					F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_weapon_g, t0, E (p)->weapon, G->vr_drpt_wid, F (OFS_RETURN))
					                    .bits ();
					F (OFS_PARM1) = G->cVR_OffHand;
					QCPP_CALL (726178, 2, qct::VR_AGT_Check);
					// vr_agt_step = 4;
					G->vr_agt_step = 4.0f;
				}
				// return;
				return;
			}
			// vr_drpt_lg = VR_DRPT_Local(vr_drp_pa - h, hr);
			G->vr_drpt_lg = qc::VR_DRPT_Local (G->vr_drp_pa - h, hr);
			// vr_drpt_lf = VR_DRPT_Local(vr_drp_pb - h, hr);
			G->vr_drpt_lf = qc::VR_DRPT_Local (G->vr_drp_pb - h, hr);
			// makevectors(p.angles);
			bi::makevectors (E (p)->angles);
			// vector ahead = v_forward;
			ahead = G->v_forward;
			// ahead_z = 0;
			ahead.z = 0.0f;
			// ahead = normalize(ahead);
			ahead = qbi::normalize (ahead);
			// if((r == 3) || (r == 7) || (r == 8))
			t0 = (r == 3.0f) || (r == 7.0f);
			if (t0 || (r == 8.0f))
			{
				// vr_drpt_axis = r == 8 ? '0 0 1' : normalize(VR_Cross(ahead, '0 0 1'));
				if (r == 8.0f)
				{
					ternary_77516 = glm::vec3 (0.0f, 0.0f, 1.0f);
				}
				else
				{
					ternary_77516 = qbi::normalize (qc::VR_Cross (ahead, glm::vec3 (0.0f, 0.0f, 1.0f)));
				}
				G->vr_drpt_axis = ternary_77516;
				// vr_drpt_center = p.origin + ahead * 22 + '0 0 18';
				G->vr_drpt_center = (E (p)->origin + (ahead * 22.0f)) + glm::vec3 (0.0f, 0.0f, 18.0f);
				// else
				// vr_drpt_axis = r == 2 ? vr_drpt_b_way : vr_drpt_b_sq;
			}
			else
			{
				if (r == 2.0f)
				{
					ternary_77519 = G->vr_drpt_b_way;
				}
				else
				{
					ternary_77519 = G->vr_drpt_b_sq;
				}
				G->vr_drpt_axis = ternary_77519;
				// vr_drpt_center = vr_drpt_b_a + (vr_drpt_b_b - vr_drpt_b_a) * 0.6;
				G->vr_drpt_center = G->vr_drpt_b_a + ((G->vr_drpt_b_b - G->vr_drpt_b_a) * 0.600000024f);
				// vr_drpt_rot = VR_DRPT_Solve(vr_drpt_axis);
			}
			G->vr_drpt_rot = qc::VR_DRPT_Solve (G->vr_drpt_axis);
			// vr_drpt_b_rot1 = vr_drpt_rot; // (its pose at the end; turned in: along its way until then)
			G->vr_drpt_b_rot1 = G->vr_drpt_rot;
			// vr_drpt_b_aside = '0 0 0';
			G->vr_drpt_b_aside = glm::vec3 (0.0f, 0.0f, 0.0f);
			// if(r == 5)
			if (r == 5.0f)
			{
				// vr_drpt_rot = VR_DRPT_Solve(vr_drpt_b_way);
				G->vr_drpt_rot = qc::VR_DRPT_Solve (G->vr_drpt_b_way);
			}
			// if(r == 4)
			if (r == 4.0f)
			{
				// vr_drpt_b_aside = normalize(VR_Cross(ahead, '0 0 1')) * 30;
				G->vr_drpt_b_aside = qbi::normalize (qc::VR_Cross (ahead, glm::vec3 (0.0f, 0.0f, 1.0f))) * 30.0f;
			}
			// vr_drpt_posed = TRUE;
			G->vr_drpt_posed = G->time; // (meleeonly: when, for step 2's wait for your sword still; never 0)
			// VR_DRPT_Apply(p);
			qc::VR_DRPT_Apply (Ent (p));
		}
		// float dist = ((k == 0) || (k == 6)) ? 50 : (k < 4 || k == 7) ? 70 : k == 4 ? 80 : k == 8 ? 60 : 45;
		if ((k == 0.0f) || (k == 6.0f))
		{
			ternary_77523 = 50.0f;
		}
		else
		{
			if ((k < 4.0f) || (k == 7.0f))
			{
				ternary_77524 = 70.0f;
			}
			else
			{
				if (k == 4.0f)
				{
					ternary_77525 = 80.0f;
				}
				else
				{
					if (k == 8.0f)
					{
						ternary_77526 = 60.0f;
					}
					else
					{
						ternary_77526 = 45.0f;
					}
					ternary_77525 = ternary_77526;
				}
				ternary_77524 = ternary_77525;
			}
			ternary_77523 = ternary_77524;
		}
		dist = ternary_77523;
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// vector fw = v_forward;
		fw = G->v_forward;
		// fw_z = 0;
		fw.z = 0.0f;
		// fw = normalize(fw);
		fw = qbi::normalize (fw);
		// vector at = p.origin + fw * dist;
		at = E (p)->origin + (fw * dist);
		// vr_agt_grunt = k == 8 ? VR_AGT_Spawn(WID_SWORD, dist) :
		if (k == 8.0f)
		{
			t0 = qc::VR_AGT_Spawn (13.0f, dist).bits ();
			ternary_77533 = QI (t0);
			// VR_Test_Spawn(world, ((k == 0) || (k == 6)) ? 5 : k < 3 ? 1 : ((k == 3) || (k == 7)) ? 9 : k == 4 ? 3 : 7, at, vectoyaw(fw * -1));
		}
		else
		{
			if ((k == 0.0f) || (k == 6.0f))
			{
				ternary_77534 = 5.0f;
			}
			else
			{
				if (k < 3.0f)
				{
					ternary_77535 = 1.0f;
				}
				else
				{
					if ((k == 3.0f) || (k == 7.0f))
					{
						ternary_77536 = 9.0f;
					}
					else
					{
						if (k == 4.0f)
						{
							ternary_77537 = 3.0f;
						}
						else
						{
							ternary_77537 = 7.0f;
						}
						ternary_77536 = ternary_77537;
					}
					ternary_77535 = ternary_77536;
				}
				ternary_77534 = ternary_77535;
			}
			ternary_77533 = qc::VR_Test_Spawn (G->world, ternary_77534, at, bi::vectoyaw (fw * -1.0f)).ofs ();
		}
		G->vr_agt_grunt = Ent (ternary_77533);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if((vr_agt_step == 3) && (k != 5) && (k != 8))
	t0 = (G->vr_agt_step == 3.0f) && (k != 5.0f);
	t1 = k != 8.0f;
	if (t0 && t1)
	{
		// setorigin(g, vr_drpt_b_pin);
		bi::setorigin (Ent (g_), G->vr_drpt_b_pin);
		// g.pain_finished = time + 1;
		Ent (g_).set (&qfields::pain_finished, G->time + 1.0f);
		// g.health = max(g.health, 500);
		Ent (g_).set (&qfields::health, qbi::max_ (E (g_)->health, 500.0f));
		// if((r == 4) || (r == 5))
		t1 = r == 5.0f;
		if ((r == 4.0f) || t1)
		{
			// g.takedamage = DAMAGE_NO; // (your weapon moved or turned in a frame is a blow of yours: a hit reaction would change its attack)
			Ent (g_).set (&qfields::takedamage, 0.0f);
		}
		// if(vr_drpt_posed)
	}
	if (G->vr_drpt_posed != 0.0f)
	{
		// if((r == 1) || (r == 2) || (r == 4) || (r == 5) || (r == 6))
		t0 = (r == 1.0f) || (r == 2.0f);
		t0 = t0 || (r == 4.0f);
		t0 = t0 || (r == 5.0f);
		t1 = r == 6.0f;
		if (t0 || t1)
		{
			// float late = (vr_agt_step == 3) && (time - vr_drpt_t0 >= VR_DRPT_BMark(g, k) - 0.15);
			t0 = G->vr_agt_step == 3.0f;
			if (QI (t0))
			{
				t1 = G->time - G->vr_drpt_t0;
				t2 = qc::VR_DRPT_BMark (Ent (g_), k) - 0.150000006f;
				t1 = t1 >= t2;
			}
			late = t0 && t1;
			// vr_drpt_center = g.origin + vr_drpt_b_rel + (late ? '0 0 0' : vr_drpt_b_aside);
			v0 = E (g_)->origin + G->vr_drpt_b_rel;
			if (late != 0.0f)
			{
				ternary_77539 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			else
			{
				ternary_77539 = G->vr_drpt_b_aside;
			}
			G->vr_drpt_center = v0 + ternary_77539;
			// if(late)
			if (late != 0.0f)
			{
				// vr_drpt_rot = vr_drpt_b_rot1;
				G->vr_drpt_rot = G->vr_drpt_b_rot1;
			}
			// VR_DRPT_Apply(p);
		}
		qc::VR_DRPT_Apply (Ent (p));
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(!g.takedamage || (k == 8 && !(g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && weapondrawnpose(g.vr_ag_prop, 0, 31) != '0 0 0')))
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
				t2 = t2 && QF (t7);
				if (QI (t2))
				{
					t7 = QI (qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f)));
				}
				t2 = !(t2 && QF (t7));
			}
			t1 = t1 && t2;
		}
		if (t0 || t1)
		{
			// if(time > vr_drpt_until)
			if (G->time > G->vr_drpt_until)
			{
				// VR_AGT_Check(sprintf("dirparry %s: timed out (no monster)", VR_DRPT_BName(c)), FALSE);
				I (OFS_RETURN) = qc::VR_DRPT_BName (c).id ();
				F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_no_monster, F (OFS_RETURN)).bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (726416, 2, qct::VR_AGT_Check);
				// vr_agt_step = 4;
				G->vr_agt_step = 4.0f;
			}
			// return;
			return;
		}
		// if(k == 8)
		if (k == 8.0f)
		{
			// VR_AGST_Hold(g, 0);
			qc::VR_AGST_Hold (Ent (g_), 0.0f);
			// meleeonly: its swing starts once your blade's record has read your posed sword still. The test turns
			// your sword into its pose in one frame, and the record's next reading took that turn for a 40 m/s blow
			// (kept for its few frames): on its blade at rest, which the readable swing's ready pose holds right where
			// your held sword is ("held early" in test 78 staggered it before its wind-up). A player raising a sword
			// early is never that fast; held still, the block works (the parry below).
			if (G->vr_drpt_posed != 0.0f && G->time <= G->vr_drpt_until)
			{
				const Ent bl = qc::VR_Blow (Ent (p), G->TRUE_);
				if (E (bl)->mh_thing == qk::VR_MTHING_NONE || E (bl)->mh_time <= G->vr_drpt_posed || E (bl)->mh_fast >= 0.5f)
				{
					return;
				}
			}
		}
		// vr_drpt_b_pin = g.origin;
		G->vr_drpt_b_pin = E (g_)->origin;
		// p.health = 1000;
		Ent (p).set (&qfields::health, 1000.0f);
		// p.armorvalue = 0;
		Ent (p).set (&qfields::armorvalue, 0.0f);
		// p.vr_stamina_used = 0;
		Ent (p).set (&qfields::vr_stamina_used, 0.0f);
		// vr_drpt_ev0 = vr_drp_evals;
		G->vr_drpt_ev0 = G->vr_drp_evals;
		// vr_drpt_pr0 = vr_drp_parries;
		G->vr_drpt_pr0 = G->vr_drp_parries;
		// vr_drpt_fx0 = vr_drp_fx_n;
		G->vr_drpt_fx0 = G->vr_drp_fx_n;
		// vr_drpt_hurt_at = 0;
		G->vr_drpt_hurt_at = 0.0f;
		// vr_drp_hand = -1;
		G->vr_drp_hand = -1.0f;
		// vr_parried = 0;
		G->vr_parried = 0.0f;
		// vr_drpt_b_len = (k == 0 ? 11 : k < 3 ? 14 : k == 3 ? 15 : k == 4 ? 12 : k == 5 ? 8 : 1) * 0.1;
		if (k == 0.0f)
		{
			ternary_77542 = 11.0f;
		}
		else
		{
			if (k < 3.0f)
			{
				ternary_77543 = 14.0f;
			}
			else
			{
				if (k == 3.0f)
				{
					ternary_77544 = 15.0f;
				}
				else
				{
					if (k == 4.0f)
					{
						ternary_77545 = 12.0f;
					}
					else
					{
						if (k == 5.0f)
						{
							ternary_77546 = 8.0f;
						}
						else
						{
							ternary_77546 = 1.0f;
						}
						ternary_77545 = ternary_77546;
					}
					ternary_77544 = ternary_77545;
				}
				ternary_77543 = ternary_77544;
			}
			ternary_77542 = ternary_77543;
		}
		G->vr_drpt_b_len = ternary_77542 * 0.100000001f;
		// vr_parry_welltimed = FALSE;
		G->vr_parry_welltimed = G->cVR_OffHand;
		// vr_drp_share = -1;
		G->vr_drp_share = -1.0f;
		// vr_parry_last_stagger = 0;
		G->vr_parry_last_stagger = 0.0f;
		// vr_drpt_shot = FALSE;
		G->vr_drpt_shot = G->cVR_OffHand;
		// vr_drpt_t0 = time;
		G->vr_drpt_t0 = G->time;
		// vr_drpt_shot = FALSE;
		G->vr_drpt_shot = G->cVR_OffHand;
		// VR_DRPT_BStart(g, k);
		qc::VR_DRPT_BStart (Ent (g_), k);
		// vr_drpt_b_mark = time + VR_DRPT_BMark(g, k);
		F (OFS_RETURN) = qc::VR_DRPT_BMark (Ent (g_), k);
		G->vr_drpt_b_mark = G->time + F (OFS_RETURN);
		// if(k == 8)
		if (k == 8.0f)
		{
			// vr_drpt_b_len = VR_AGP_Length(g) + 0.05;
			G->vr_drpt_b_len = qc::VR_AGP_Length (Ent (g_)) + 0.0500000007f;
		}
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(!vr_drpt_hurt_at && p.health < 1000)
		if (!G->vr_drpt_hurt_at && E (p)->health < 1000.0f)
		{
			// vr_drpt_hurt_at = time - vr_drpt_t0;
			G->vr_drpt_hurt_at = G->time - G->vr_drpt_t0;
		}
		// if(r == 0 && vr_drpt_b_mark > 0 && time >= vr_drpt_b_mark)
		t0 = (r == 0.0f) && (G->vr_drpt_b_mark > 0.0f);
		if (t0 && (G->time >= G->vr_drpt_b_mark))
		{
			// vr_drpt_b_mark = 0;
			G->vr_drpt_b_mark = 0.0f;
			// if((cvar_hget(cvarh_scratch2) > 0) && (k < 2))
			t0 = qbi::cvar_hget (G->cvarh_scratch2) > 0.0f;
			if (t0 && (k < 2.0f))
			{
				// localcmd("screenshot\n");
				bi::localcmd (qstr::screenshot_nl);
				// VR_AGT_Print(sprintf("dirparryshot: %s", VR_DRPT_BName(c)));
				I (OFS_RETURN) = qc::VR_DRPT_BName (c).id ();
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_s, F (OFS_RETURN)).bits ())));
			}
			// float tt = k == 4 ? 0.05 : 0;
			if (k == 4.0f)
			{
				ternary_77548 = 0.0500000007f;
			}
			else
			{
				ternary_77548 = 0.0f;
			}
			tt = ternary_77548;
			// vr_drpt_b_n = 1;
			G->vr_drpt_b_n = 1.0f;
			// if(k == 8)
			if (k == 8.0f)
			{
				// VR_AG_WeaponLine(g.vr_ag_prop);
				qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
				// ra1 = vr_ag_wa;
				ra1 = G->vr_ag_wa;
				// rb1 = vr_ag_wb;
				rb1 = G->vr_ag_wb;
				// ra0 = vr_drpt_b_pa;
				ra0 = G->vr_drpt_b_pa;
				// rb0 = vr_drpt_b_pb;
				rb0 = G->vr_drpt_b_pb;
				// else
				// vr_drpt_b_n = blowline(g, tt - 0.02, 0);
			}
			else
			{
				G->vr_drpt_b_n = bi::blowline (Ent (g_), tt - 0.0199999996f, 0.0f);
				// ra0 = vr_blow_a;
				ra0 = G->vr_blow_a;
				// rb0 = vr_blow_b;
				rb0 = G->vr_blow_b;
				// blowline(g, tt + 0.02, 0);
				bi::blowline (Ent (g_), tt + 0.0199999996f, 0.0f);
				// ra1 = vr_blow_a;
				ra1 = G->vr_blow_a;
				// rb1 = vr_blow_b;
				rb1 = G->vr_blow_b;
				// blowline(g, tt, 0);
				bi::blowline (Ent (g_), tt, 0.0f);
				// if((vr_drpt_b_n > 0) && (k != 5) && (k != 7) && (k != 6))
			}
			t0 = (G->vr_drpt_b_n > 0.0f) && (k != 5.0f);
			t0 = t0 && (k != 7.0f);
			if (t0 && (k != 6.0f))
			{
				// vr_drpt_b_a = k == 8 ? ra1 : vr_blow_a;
				if (k == 8.0f)
				{
					ternary_77561 = ra1;
				}
				else
				{
					ternary_77561 = G->vr_blow_a;
				}
				G->vr_drpt_b_a = ternary_77561;
				// vr_drpt_b_b = k == 8 ? rb1 : vr_blow_b;
				if (k == 8.0f)
				{
					ternary_77564 = rb1;
				}
				else
				{
					ternary_77564 = G->vr_blow_b;
				}
				G->vr_drpt_b_b = ternary_77564;
				// vr_drpt_b_rel = vr_drpt_b_a + (vr_drpt_b_b - vr_drpt_b_a) * 0.6 - g.origin;
				G->vr_drpt_b_rel = (G->vr_drpt_b_a + ((G->vr_drpt_b_b - G->vr_drpt_b_a) * 0.600000024f)) - E (g_)->origin;
				// vector ax = normalize(rb1 - ra1);
				ax = qbi::normalize (rb1 - ra1);
				// vector way = ax - normalize(rb0 - ra0); // (its way as VR_DRP_Eval reads it: the turn of its line)
				way = ax - qbi::normalize (rb0 - ra0);
				// way = normalize(way - ax * (way * ax));
				way = qbi::normalize (way - (ax * qdot (way, ax)));
				// vr_drpt_b_way = way;
				G->vr_drpt_b_way = way;
				// vr_drpt_b_sq = normalize(VR_Cross(ax, way));
				G->vr_drpt_b_sq = qbi::normalize (qc::VR_Cross (ax, way));
				// vector ptr = normalize(p.origin - g.origin);
				ptr = qbi::normalize (E (p)->origin - E (g_)->origin);
				// VR_DRPT_BName(c), vlen(vr_drpt_b_b - vr_drpt_b_a), ax * ptr, ax_z, way * ptr, way_z);
				t0 = qc::VR_DRPT_BName (c).bits ();
				F (OFS_RETURN) = qbi::vlen (G->vr_drpt_b_b - G->vr_drpt_b_a);
				lt = bi::sprintf (qstr::dirparry_s_its_line_1f_long, t0, F (OFS_RETURN), qdot (ax, ptr), ax.z, qdot (way, ptr), way.z)
				         .id ();
				// VR_AGT_Print(sprintf("%s, square (up) %.2f; %g lines at its blow", lt, vr_drpt_b_sq_z, vr_drpt_b_n));
				qc::VR_AGT_Print (
				    Str (QI (bi::sprintf (qstr::s_square_up_2f_g_lines, lt, G->vr_drpt_b_sq.z, G->vr_drpt_b_n).bits ())));
			}
			// if(k == 8)
		}
		if (k == 8.0f)
		{
			// VR_AG_WeaponLine(g.vr_ag_prop); // (last frame's: the reference's way)
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			// vr_drpt_b_pa = vr_ag_wa;
			G->vr_drpt_b_pa = G->vr_ag_wa;
			// vr_drpt_b_pb = vr_ag_wb;
			G->vr_drpt_b_pb = G->vr_ag_wb;
		}
		// if((cvar_hget(cvarh_scratch2) > 0) && (k == 2) && (r == 0) && !vr_drpt_shot && (time - vr_drpt_t0 >= 1.05))
		t0 = qbi::cvar_hget (G->cvarh_scratch2) > 0.0f;
		t0 = t0 && (k == 2.0f);
		t0 = t0 && (r == 0.0f);
		t1 = !G->vr_drpt_shot;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->time - G->vr_drpt_t0) >= 1.04999995f;
		}
		if (t0 && t1)
		{
			// vr_drpt_shot = TRUE; // (its saw near still after its chop: the line against the drawn saw, a frame's lag no matter)
			G->vr_drpt_shot = G->TRUE_;
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
			// VR_AGT_Print(sprintf("dirparryshot: %s, its saw at rest", VR_DRPT_BName(c)));
			I (OFS_RETURN) = qc::VR_DRPT_BName (c).id ();
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_s_its_saw_at_rest, F (OFS_RETURN)).bits ())));
		}
		// if(time - vr_drpt_t0 < vr_drpt_b_len)
		if ((G->time - G->vr_drpt_t0) < G->vr_drpt_b_len)
		{
			// return;
			return;
		}
		// float hurt = 1000 - p.health;
		hurt = 1000.0f - E (p)->health;
		// float evals = vr_drp_evals - vr_drpt_ev0;
		evals = G->vr_drp_evals - G->vr_drpt_ev0;
		// float parries = vr_drp_parries - vr_drpt_pr0;
		parries = G->vr_drp_parries - G->vr_drpt_pr0;
		// float fx = vr_drp_fx_n - vr_drpt_fx0;
		fx = G->vr_drp_fx_n - G->vr_drpt_fx0;
		// vr_drpt_hurt_at, parries, fx, evals, vr_parried, vr_parry_welltimed);
		got = bi::sprintf (qstr::hurt_g_at_2f_s_directional, hurt, G->vr_drpt_hurt_at, parries, fx, evals, G->vr_parried, G->vr_parry_welltimed)
		          .id ();
		// if(vr_drp_hand >= 0)
		if (G->vr_drp_hand >= 0.0f)
		{
			// vr_drp_tau);
			got = bi::sprintf (qstr::s_last_score_2f_0f_deg_2, got, G->vr_drp_score, G->vr_drp_off, G->vr_drp_gap, G->vr_drp_tau)
			          .id ();
		}
		// if(parries > 0)
		if (parries > 0.0f)
		{
			// vr_drp_lead, vr_drp_late, vr_parry_last_stagger);
			got = bi::sprintf (qstr::s_timing_x_2f_in_place, got, G->vr_drp_share, G->vr_drp_lead, G->vr_drp_late, G->vr_parry_last_stagger)
			          .id ();
		}
		// if(r == 1)
		if (r == 1.0f)
		{
			// vr_drpt_stag_early = vr_parry_last_stagger;
			G->vr_drpt_stag_early = G->vr_parry_last_stagger;
		}
		// if(r == 0)
		if (r == 0.0f)
		{
			// vr_drpt_b_hurt = hurt;
			G->vr_drpt_b_hurt = hurt;
			// ok = k == 6 ? ((hurt > 0) && (evals == 0)) : ((hurt > 0) && (parries == 0) && (k == 5 || k == 7 || vr_drpt_b_n > 0) && (evals > 0));
			if (k == 6.0f)
			{
				ternary_77583 = QI ((hurt > 0.0f) && (evals == 0.0f));
			}
			else
			{
				t1 = parries == 0.0f;
				t0 = (hurt > 0.0f) && t1;
				if (QI (t0))
				{
					t1 = (k == 5.0f) || (k == 7.0f);
					t1 = t1 || (G->vr_drpt_b_n > 0.0f);
				}
				t0 = t0 && t1;
				ternary_77583 = QI (t0 && (evals > 0.0f));
			}
			ok = QF (ternary_77583);
			// if(k == 0)
			if (k == 0.0f)
			{
				// ok = (ok && (fabs(vr_drpt_b_sq_z) < 0.5)); // (a chop: its plane upright: a weapon level across)
				t0 = ok != 0.0f;
				if (QI (t0))
				{
					t0 = qbi::fabs (G->vr_drpt_b_sq.z) < 0.5f;
				}
				ok = ok && t0;
			}
			// if(k == 1)
			if (k == 1.0f)
			{
				// ok = (ok && (fabs(vr_drpt_b_sq_z) > 0.7)); // (a side swing: its plane level: a weapon upright)
				t0 = ok != 0.0f;
				if (QI (t0))
				{
					t0 = qbi::fabs (G->vr_drpt_b_sq.z) > 0.699999988f;
				}
				ok = ok && t0;
			}
			// if(k == 2)
			if (k == 2.0f)
			{
				// ok = (ok && (fabs(vr_drpt_b_sq_z) < 0.5)); // (a chop, however early its first blow)
				t0 = ok != 0.0f;
				if (QI (t0))
				{
					t0 = qbi::fabs (G->vr_drpt_b_sq.z) < 0.5f;
				}
				ok = ok && t0;
			}
			// else if(r == 1)
		}
		else if (r == 1.0f)
		{
			// ok = ((parries == 1) && (fx >= 1) && (hurt == 0) && !vr_parry_welltimed && (vr_drp_share >= 0) && (vr_drp_share <= 0.5));
			t0 = (parries == 1.0f) && (fx >= 1.0f);
			t0 = t0 && (hurt == 0.0f);
			t0 = t0 && (!G->vr_parry_welltimed);
			t0 = t0 && (G->vr_drp_share >= 0.0f);
			ok = t0 && (G->vr_drp_share <= 0.5f);
			// else if((r == 2) || (r == 8))
		}
		else if ((r == 2.0f) || (r == 8.0f))
		{
			// ok = ((parries == 0) && (fx == 0) && (hurt > 0));
			t0 = (parries == 0.0f) && (fx == 0.0f);
			ok = t0 && (hurt > 0.0f);
			// else if((r == 4) || (r == 5))
		}
		else if ((r == 4.0f) || (r == 5.0f))
		{
			// ok = ((parries == 1) && (fx >= 1) && (hurt == 0) && vr_parry_welltimed && (vr_drp_share >= 0.999));
			t0 = (parries == 1.0f) && (fx >= 1.0f);
			t0 = (t0 && (hurt == 0.0f)) && G->vr_parry_welltimed;
			ok = t0 && (G->vr_drp_share >= 0.999000013f);
			// if((r == 4) && (vr_drpt_stag_early > 0))
			if ((r == 4.0f) && (G->vr_drpt_stag_early > 0.0f))
			{
				// got = sprintf("%s; held early's %.2f s", got, vr_drpt_stag_early);
				got = bi::sprintf (qstr::s_held_early_s_2f_s, got, G->vr_drpt_stag_early).id ();
				// ok = (ok && (vr_parry_last_stagger >= vr_drpt_stag_early * 1.5));
				t0 = ok != 0.0f;
				if (QI (t0))
				{
					t0 = G->vr_parry_last_stagger >= (G->vr_drpt_stag_early * 1.5f);
				}
				ok = ok && t0;
			}
			// else if(r == 6)
		}
		else if (r == 6.0f)
		{
			// ok = ((parries == 1) && (hurt > 0));
			ok = (parries == 1.0f) && (hurt > 0.0f);
			// else if(r == 7)
		}
		else if (r == 7.0f)
		{
			// ok = ((parries == 1) && (fx >= 1) && (hurt == 0));
			t0 = (parries == 1.0f) && (fx >= 1.0f);
			ok = t0 && (hurt == 0.0f);
			// else
			// ok = ((evals == 0) && (vr_parried == 1));
		}
		else
		{
			ok = (evals == 0.0f) && (G->vr_parried == 1.0f);
			// VR_AGT_Check(sprintf("dirparry %s: %s; reference hurt %g", VR_DRPT_BName(c), got, vr_drpt_b_hurt), ok);
		}
		I (OFS_RETURN) = qc::VR_DRPT_BName (c).id ();
		qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::dirparry_s_s_reference_hurt_g, F (OFS_RETURN), got, G->vr_drpt_b_hurt)
		                               .bits ())),
		                  ok);
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// if(g)
	if (g_)
	{
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
	}
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_drpt_posed = FALSE;
	G->vr_drpt_posed = G->cVR_OffHand;
	// vr_drpt_case = vr_drpt_case + 1;
	G->vr_drpt_case = G->vr_drpt_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}

// vr_dirparry_test.qc:784
void VR_DRPT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DRPT_Frame);
	float t2 = F (87717); // (read before written on a path: the VM's slot)
	float c, ternary_77504, geo, ternary_77507, ternary_77508, k, gc, upright, ternary_77546, ternary_77548,
	    ternary_77550, t0;
	int p, g_, ternary, ternary_77503, ternary_77505, ternary_77545;
	glm::vec3 h, r, ternary_77515, ra, ternary_77522, rb, ternary_77528, toG, side, ternary_77539, ternary_77542, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_drpt_case;
	c = G->vr_drpt_case;
	// if(c >= VR_DRPT_CASES)
	if (c >= G->VR_MELEE_RIBS_)
	{
		// VR_DRPT_End();
		qc::VR_DRPT_End ();
		// return;
		return;
	}
	// if(c == 8)
	if (c == 8.0f)
	{
		// c = vr_drpt_case = 9; // (retired: the level-across parry's switch)
		G->vr_drpt_case = 9.0f;
		c = 9.0f;
	}
	// if(c >= VR_DRPT_BAKED)
	if (c >= G->VR_MELEE_JUMP_)
	{
		// VR_DRPT_BFrame();
		qc::VR_DRPT_BFrame ();
		// return;
		return;
	}
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c == 0 && mapname != "vrtesthall")
		if ((c == 0.0f) && QCPP_SNE (G->mapname, qstr::vrtesthall))
		{
			// VR_AGT_Check(sprintf("dirparry: run on %s: needs map vrtesthall first", mapname), FALSE);
			F (OFS_PARM0) = bi::sprintf (qstr::dirparry_run_on_s_needs_map, G->mapname).bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (726853, 2, qct::VR_AGT_Check);
			// cvar_set("vr_agrunt_test", "0"); // (its verdict; nothing set yet to put back)
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// if(c == 0)
		if (c == 0.0f)
		{
			// vr_drpt_keep_parry = cvar_hget(cvarh_vr_agrunt_parry);
			G->vr_drpt_keep_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
			// vr_drpt_keep_contact = cvar_hget(cvarh_vr_dirparry_contact);
			G->vr_drpt_keep_contact = qbi::cvar_hget (G->cvarh_vr_dirparry_contact);
			// vr_drpt_keep_debug = cvar_hget(cvarh_vr_dirparry_debug);
			G->vr_drpt_keep_debug = qbi::cvar_hget (G->cvarh_vr_dirparry_debug);
			// vr_drpt_keep_speed = cvar_hget(cvarh_vr_agrunt_melee_speed);
			G->vr_drpt_keep_speed = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed);
			// vr_drpt_keep_knight = cvar_hget(cvarh_vr_agknight);
			G->vr_drpt_keep_knight = qbi::cvar_hget (G->cvarh_vr_agknight);
			// vr_drpt_keep_lust = cvar_hget(cvarh_vr_melee_bloodlust);
			G->vr_drpt_keep_lust = qbi::cvar_hget (G->cvarh_vr_melee_bloodlust);
			// cvar_set("vr_melee_bloodlust", ftos(QVR_MELEEBLOODLUST_DISABLED)); // (0 is on: QVR_MELEEBLOODLUST_ENABLED)
			bi::cvar_set (qstr::vr_melee_bloodlust, Str (QI (bi::ftos (G->TRUE_).bits ())));
			// cvar_set("vr_agrunt_parry", "0"); // (its own guard and parries out of it: its swing as forced)
			bi::cvar_set (qstr::vr_agrunt_parry, qstr::n0);
			// localcmd("vr_mock_button main grip 1\n"); // (your weapon held: not let go of)
			bi::localcmd (qstr::vr_mock_button_main_grip_1);
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// vr_drpt_home = p.origin;
			G->vr_drpt_home = E (p)->origin;
			// if(rint(cvar_hget(cvarh_scratch1)) >= 13) // (the monster's own blows' references need their kind's first case)
			t0 = qbi::rint (qbi::cvar_hget (G->cvarh_scratch1)) >= 13.0f;
			if (QI (t0))
			{
				// c = vr_drpt_case = rint(cvar_hget(cvarh_scratch1)); // (scratch1 N >= 13: the line cases from N; they need no reference)
				F (OFS_RETURN) = qbi::rint (qbi::cvar_hget (G->cvarh_scratch1));
				G->vr_drpt_case = F (OFS_RETURN);
				c = F (OFS_RETURN);
				// if(c >= VR_DRPT_BAKED)
				if (c >= G->VR_MELEE_JUMP_)
				{
					// return;
					return;
				}
				// setorigin(p, vr_drpt_home); // (where the reference swings found you: a blow's knockback undone)
			}
		}
		bi::setorigin (Ent (p), G->vr_drpt_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// cvar_set("vr_dirparry_debug", ((c == 9) || (c >= 13)) ? "1" : ftos(vr_drpt_keep_debug));
		t2 = c >= 13.0f;
		if ((c == 9.0f) || t2)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = bi::ftos (G->vr_drpt_keep_debug).id ();
		}
		bi::cvar_set (qstr::vr_dirparry_debug, Str (ternary));
		// if(c >= 13 && cvar_hget(cvarh_vr_mock_fast) >= 2)
		t0 = c >= 13.0f;
		if (QI (t0))
		{
			t2 = qbi::cvar_hget (G->cvarh_vr_mock_fast) >= 2.0f;
		}
		if (t0 && t2)
		{
			// cvar_set("vr_mock_fast", "1");
			bi::cvar_set (qstr::vr_mock_fast, qstr::n1);
			// vr_drpt_drawn_forced = TRUE;
			G->vr_drpt_drawn_forced = G->TRUE_;
		}
		// cvar_set("vr_agknight", c == 15 ? "1" : ftos(vr_drpt_keep_knight));
		if (c == 15.0f)
		{
			ternary_77503 = qstr::n1.id ();
		}
		else
		{
			ternary_77503 = bi::ftos (G->vr_drpt_keep_knight).id ();
		}
		bi::cvar_set (qstr::vr_agknight, Str (ternary_77503));
		// localcmd(sprintf("tune vr_dirparry_contact %g\n", c == 10 ? ceil(vr_drpt_gap7) + 1 : vr_drpt_keep_contact));
		if (c == 10.0f)
		{
			ternary_77504 = qbi::ceil (G->vr_drpt_gap7) + 1.0f;
		}
		else
		{
			ternary_77504 = G->vr_drpt_keep_contact;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_dirparry_contact_g_nl_2, ternary_77504));
		// cvar_set("vr_agrunt_melee_speed", ((c == 11) || (c == 12)) ? "0.5" : ftos(vr_drpt_keep_speed));
		if ((c == 11.0f) || (c == 12.0f))
		{
			ternary_77505 = qstr::n0_5.id ();
		}
		else
		{
			ternary_77505 = bi::ftos (G->vr_drpt_keep_speed).id ();
		}
		bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (ternary_77505));
		// float geo = VR_DRPT_Geo(c);
		geo = qc::VR_DRPT_Geo (c);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// vr_drpt_wid = geo < 2 ? WID_FIST : geo == 6 ? WID_SHOTGUN : WID_SWORD;
		if (geo < 2.0f)
		{
			ternary_77507 = 0.0f;
		}
		else
		{
			if (geo == 6.0f)
			{
				ternary_77508 = 4.0f;
			}
			else
			{
				ternary_77508 = 13.0f;
			}
			ternary_77507 = ternary_77508;
		}
		G->vr_drpt_wid = ternary_77507;
		// VR_ItemUtil_EntSetItem(p, IID_SWORD, TRUE); // (owned: kept in your hand)
		qc::VR_ItemUtil_EntSetItem (Ent (p), G->QVR_DECAL_MELEEMARK_, G->TRUE_);
		// VR_ItemUtil_EntSetItem(p, IID_SHOTGUN, TRUE);
		qc::VR_ItemUtil_EntSetItem (Ent (p), G->VR_GRAB_AMMO_POUCH_, G->TRUE_);
		// p.weapon = vr_drpt_wid;
		Ent (p).set (&qfields::weapon, G->vr_drpt_wid);
		// vr_drpt_posed = FALSE;
		G->vr_drpt_posed = G->cVR_OffHand;
		// vr_drpt_until = time + 5;
		G->vr_drpt_until = G->time + 5.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(VR_DRPT_Geo(c) >= 2)
		t0 = qc::VR_DRPT_Geo (c) >= 2.0f;
		if (QI (t0))
		{
			// vector h = p.handpos;
			h = E (p)->handpos;
			// vector r = p.handrot;
			r = E (p)->handrot;
			// vr_drpt_lm = vr_drpt_wid == WID_SHOTGUN ? '20 0 0' : '24 0 0';
			if (G->vr_drpt_wid == 4.0f)
			{
				ternary_77515 = glm::vec3 (20.0f, 0.0f, 0.0f);
			}
			else
			{
				ternary_77515 = glm::vec3 (24.0f, 0.0f, 0.0f);
			}
			G->vr_drpt_lm = ternary_77515;
			// p.muzzlepos = h + VR_DRPT_World(vr_drpt_lm, r);
			v0 = h + qc::VR_DRPT_World (G->vr_drpt_lm, r);
			Ent (p).set (&qfields::muzzlepos, v0);
			// if(p.weapon != vr_drpt_wid || !VR_DRP_PlayerSeg(p, cVR_MainHand) || vlen(vr_drp_pb - vr_drp_pa) < 10)
			t0 = E (p)->weapon != G->vr_drpt_wid;
			if (!QI (t0))
			{
				t2 = !qc::VR_DRP_PlayerSeg (Ent (p), G->TRUE_);
			}
			t0 = t0 || t2;
			if (!QI (t0))
			{
				t2 = qbi::vlen (G->vr_drp_pb - G->vr_drp_pa) < 10.0f;
			}
			if (t0 || t2)
			{
				// if(time > vr_drpt_until)
				if (G->time > G->vr_drpt_until)
				{
					// VR_DRPT_Name(c), p.weapon, vr_drpt_wid, vlen(vr_drp_pb - vr_drp_pa)), FALSE);
					t0 = qc::VR_DRPT_Name (c).bits ();
					F (OFS_RETURN) = qbi::vlen (G->vr_drp_pb - G->vr_drp_pa);
					F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_weapon_g_2,
					                             t0,
					                             E (p)->weapon,
					                             G->vr_drpt_wid,
					                             F (OFS_RETURN))
					                    .bits ();
					F (OFS_PARM1) = G->cVR_OffHand;
					QCPP_CALL (727050, 2, qct::VR_AGT_Check);
					// vr_agt_step = 4;
					G->vr_agt_step = 4.0f;
				}
				// return;
				return;
			}
			// vr_drpt_lg = VR_DRPT_Local(vr_drp_pa - h, r);
			G->vr_drpt_lg = qc::VR_DRPT_Local (G->vr_drp_pa - h, r);
			// vr_drpt_lf = VR_DRPT_Local(vr_drp_pb - h, r);
			G->vr_drpt_lf = qc::VR_DRPT_Local (G->vr_drp_pb - h, r);
			// float k = VR_DRPT_Kind(c);
			k = qc::VR_DRPT_Kind (c);
			// vector ra = k == 0 ? vr_drpt_r0a : vr_drpt_r2a;
			if (k == 0.0f)
			{
				ternary_77522 = G->vr_drpt_r0a;
			}
			else
			{
				ternary_77522 = G->vr_drpt_r2a;
			}
			ra = ternary_77522;
			// vector rb = k == 0 ? vr_drpt_r0b : vr_drpt_r2b;
			if (k == 0.0f)
			{
				ternary_77528 = G->vr_drpt_r0b;
			}
			else
			{
				ternary_77528 = G->vr_drpt_r2b;
			}
			rb = ternary_77528;
			// makevectors(p.angles); // (the grunt spawns ahead of you: VR_AGT_Spawn)
			bi::makevectors (E (p)->angles);
			// vector toG = v_forward;
			toG = G->v_forward;
			// toG_z = 0;
			toG.z = 0.0f;
			// vector side = normalize(VR_Cross(normalize(toG), '0 0 1'));
			side = qbi::normalize (qc::VR_Cross (qbi::normalize (toG), glm::vec3 (0.0f, 0.0f, 1.0f)));
			// float gc = VR_DRPT_Geo(c);
			gc = qc::VR_DRPT_Geo (c);
			// float upright = (gc == 3) || (gc == 4);
			upright = (gc == 3.0f) || (gc == 4.0f);
			// vr_drpt_axis = upright ? '0 0 1' : side;
			if (upright != 0.0f)
			{
				ternary_77539 = glm::vec3 (0.0f, 0.0f, 1.0f);
			}
			else
			{
				ternary_77539 = side;
			}
			G->vr_drpt_axis = ternary_77539;
			// vr_drpt_center = ra + (rb - ra) * 0.6 + (gc == 7 ? side * 40 : '0 0 0');
			v0 = ra + ((rb - ra) * 0.600000024f);
			if (gc == 7.0f)
			{
				ternary_77542 = side * 40.0f;
			}
			else
			{
				ternary_77542 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			G->vr_drpt_center = v0 + ternary_77542;
			// vr_drpt_rot = VR_DRPT_Solve(vr_drpt_axis);
			G->vr_drpt_rot = qc::VR_DRPT_Solve (G->vr_drpt_axis);
			// p.weapon, vr_drpt_lg, vr_drpt_lf, vr_drpt_rot, vr_drpt_center));
			bi::dprint (bi::sprintf (qstr::dirparry_test_weapon_g_its_line,
			                         E (p)->weapon,
			                         G->vr_drpt_lg,
			                         G->vr_drpt_lf,
			                         G->vr_drpt_rot,
			                         G->vr_drpt_center));
			// vr_drpt_posed = TRUE;
			G->vr_drpt_posed = G->TRUE_;
			// VR_DRPT_Apply(p);
			qc::VR_DRPT_Apply (Ent (p));
		}
		// vr_agt_grunt = c == 15 ? VR_DRPT_Knight(60) : VR_AGT_Spawn(c >= 13 ? VR_DRPT_LineWid(c) : WID_SWORD, 60);
		if (c == 15.0f)
		{
			t0 = qc::VR_DRPT_Knight (60.0f).bits ();
			ternary_77545 = QI (t0);
		}
		else
		{
			if (c >= 13.0f)
			{
				t0 = qc::VR_DRPT_LineWid (c);
				ternary_77546 = t0;
			}
			else
			{
				ternary_77546 = 13.0f;
			}
			ternary_77545 = qc::VR_AGT_Spawn (ternary_77546, 60.0f).ofs ();
		}
		G->vr_agt_grunt = Ent (ternary_77545);
		// vr_drpt_lk = 0;
		G->vr_drpt_lk = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_drpt_posed)
	if (G->vr_drpt_posed != 0.0f)
	{
		// VR_DRPT_Apply(p);
		qc::VR_DRPT_Apply (Ent (p));
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(!(g.takedamage && g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && weapondrawnpose(g.vr_ag_prop, 0, 31) != '0 0 0'))
		t0 = E (g_)->takedamage;
		t2 = E (g_)->vr_ag_prop.bits ();
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (!(t0 && t2))
		{
			// if(time > vr_drpt_until)
			if (G->time > G->vr_drpt_until)
			{
				// VR_AGT_Check(sprintf("dirparry %s: timed out (takedamage %g, weapon %g)", VR_DRPT_Name(c), g.takedamage,
				I (OFS_RETURN) = qc::VR_DRPT_Name (c).id ();
				// g.vr_ag_prop != world), FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::dirparry_s_timed_out_takedamage_g,
				                             F (OFS_RETURN),
				                             E (g_)->takedamage,
				                             float (E (g_)->vr_ag_prop != G->world))
				                    .bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (727183, 2, qct::VR_AGT_Check);
				// vr_agt_step = 4;
				G->vr_agt_step = 4.0f;
			}
			// return;
			return;
		}
		// VR_AGST_Hold(g, 0);
		qc::VR_AGST_Hold (Ent (g_), 0.0f);
		// p.health = 1000;
		Ent (p).set (&qfields::health, 1000.0f);
		// p.armorvalue = 0;
		Ent (p).set (&qfields::armorvalue, 0.0f);
		// if(c >= 11)
		if (c >= 11.0f)
		{
			// p.vr_stamina_used = 0; // (rested: the cases before spent none of this one's; 0-10 as they were)
			Ent (p).set (&qfields::vr_stamina_used, 0.0f);
		}
		// if(c >= 13 && vr_drpt_lk > 0)
		if ((c >= 13.0f) && (G->vr_drpt_lk > 0.0f))
		{
			// entity was2 = self;
			// self = g;
			{
				const SelfScope selfScope {Ent (g_)};
				// g.enemy = p;
				Ent (g_).set (&qfields::enemy, Ent (p));
				// VR_AGP_Begin(vr_drpt_lk >= 4 ? VR_AGP_SAW : VR_AGP_SWING);
				if (G->vr_drpt_lk >= 4.0f)
				{
					ternary_77548 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77548 = G->VR_ATT_DAGGER_;
				}
				qc::VR_AGP_Begin (ternary_77548);
				// g.vr_ag_act_kind = min(3, vr_drpt_lk);
				Ent (g_).set (&qfields::vr_ag_act_kind, qbi::min_ (3.0f, G->vr_drpt_lk));
				// g.vr_ag_act_hand = 0;
				Ent (g_).set (&qfields::vr_ag_act_hand, 0.0f);
				// g.vr_ag_act_var = 0.5;
				Ent (g_).set (&qfields::vr_ag_act_var, 0.5f);
				// self = was2;
			}
			// vr_drpt_t0 = time;
			G->vr_drpt_t0 = G->time;
			// vr_agt_step = 3;
			G->vr_agt_step = 3.0f;
			// return;
			return;
		}
		// vr_drpt_ev0 = vr_drp_evals;
		G->vr_drpt_ev0 = G->vr_drp_evals;
		// vr_drpt_pr0 = vr_drp_parries;
		G->vr_drpt_pr0 = G->vr_drp_parries;
		// vr_drpt_fx0 = vr_drp_fx_n;
		G->vr_drpt_fx0 = G->vr_drp_fx_n;
		// vr_drpt_dbg0 = vr_drp_dbg_n;
		G->vr_drpt_dbg0 = G->vr_drp_dbg_n;
		// vr_drpt_dbgf0 = vr_drp_dbg_final;
		G->vr_drpt_dbgf0 = G->vr_drp_dbg_final;
		// vr_drpt_ln0 = vr_drp_line_n;
		G->vr_drpt_ln0 = G->vr_drp_line_n;
		// vr_drp_line_worst = 0;
		G->vr_drp_line_worst = 0.0f;
		// vr_drpt_shot = FALSE;
		G->vr_drpt_shot = G->cVR_OffHand;
		// vr_drpt_hurt_at = 0;
		G->vr_drpt_hurt_at = 0.0f;
		// vr_drpt_hurt_by = world;
		G->vr_drpt_hurt_by = G->world;
		// vr_drpt_swung = 0;
		G->vr_drpt_swung = 0.0f;
		// vr_drpt_len = 0;
		G->vr_drpt_len = 0.0f;
		// vr_drp_hand = -1;
		G->vr_drp_hand = -1.0f;
		// entity was = self;
		// self = g;
		{
			const SelfScope selfScope2 {Ent (g_)};
			// g.enemy = p;
			Ent (g_).set (&qfields::enemy, Ent (p));
			// VR_AGP_Begin(VR_AGP_SWING);
			qc::VR_AGP_Begin (G->VR_ATT_DAGGER_);
			// g.vr_ag_act_kind = VR_DRPT_Kind(c);
			Ent (g_).set (&qfields::vr_ag_act_kind, qc::VR_DRPT_Kind (c));
			// g.vr_ag_act_hand = 0;
			Ent (g_).set (&qfields::vr_ag_act_hand, 0.0f);
			// g.vr_ag_act_var = 0.5; // (its swing's variation fixed: a random one moved case 5's blade from run to run)
			Ent (g_).set (&qfields::vr_ag_act_var, 0.5f);
			// self = was;
		}
		// vr_drpt_t0 = time;
		G->vr_drpt_t0 = G->time;
		// vr_drpt_refd = FALSE;
		G->vr_drpt_refd = G->cVR_OffHand;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// VR_AGP_Times(g);
		qc::VR_AGP_Times (Ent (g_));
		// if(c < 2 && !vr_drpt_refd && time - vr_drpt_t0 >= vr_agp_tw + vr_agp_ts * 0.75)
		t2 = !G->vr_drpt_refd;
		if (((c < 2.0f) && t2) && (G->time - G->vr_drpt_t0) >= (G->vr_agp_tw + (G->vr_agp_ts * 0.75f)))
		{
			// vr_drpt_refd = TRUE;
			G->vr_drpt_refd = G->TRUE_;
			// VR_AG_WeaponLine(g.vr_ag_prop);
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			// if(c == 0)
			if (c == 0.0f)
			{
				// vr_drpt_r0a = vr_ag_wa;
				G->vr_drpt_r0a = G->vr_ag_wa;
				// vr_drpt_r0b = vr_ag_wb;
				G->vr_drpt_r0b = G->vr_ag_wb;
				// else
				// vr_drpt_r2a = vr_ag_wa;
			}
			else
			{
				G->vr_drpt_r2a = G->vr_ag_wa;
				// vr_drpt_r2b = vr_ag_wb;
				G->vr_drpt_r2b = G->vr_ag_wb;
				// if(!vr_drpt_hurt_at && p.health < 1000)
			}
		}
		if (!G->vr_drpt_hurt_at && E (p)->health < 1000.0f)
		{
			// vr_drpt_hurt_by = p.dmg_inflictor;
			G->vr_drpt_hurt_by = E (p)->dmg_inflictor;
			// vr_drpt_hurt_at = time - vr_drpt_t0;
			G->vr_drpt_hurt_at = G->time - G->vr_drpt_t0;
		}
		// if(c >= 13 && !vr_drpt_shot && time - vr_drpt_t0 >= vr_agp_tw + vr_agp_ts * 0.5)
		t2 = !G->vr_drpt_shot;
		t0 = (c >= 13.0f) && t2;
		if (QI (t0))
		{
			t2 = (G->time - G->vr_drpt_t0) >= (G->vr_agp_tw + (G->vr_agp_ts * 0.5f));
		}
		if (t0 && t2)
		{
			// vr_drpt_shot = TRUE;
			G->vr_drpt_shot = G->TRUE_;
			// localcmd("vr_dirparry_linecheck dump\n"); // (its line and the drawn weapon's ends in its own frame, printed)
			bi::localcmd (qstr::vr_dirparry_linecheck_dump_nl);
			// if(cvar_hget(cvarh_scratch2) > 0)
			t0 = qbi::cvar_hget (G->cvarh_scratch2) > 0.0f;
			if (QI (t0))
			{
				// localcmd("vr_dirparry_linecheck look\nwait\nwait\nvr_eyeshot 3\n");
				bi::localcmd (qstr::vr_dirparry_linecheck_look_nl_wait);
				// VR_AGT_Print(sprintf("dirparryshot: case %g's line mid-strike, close", c));
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_case_g_s_line_mid, c).bits ())));
				// else if(c == 13)
			}
			else if (c == 13.0f)
			{
				// cvar_set("vr_eyeshot", "3"); // (mid-strike: its line, last frame's and the drawn ends)
				bi::cvar_set (qstr::vr_eyeshot, qstr::n3);
				// VR_AGT_Print(sprintf("dirparryshot: case %g's line mid-strike", c));
				qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dirparryshot_case_g_s_line_mid_2, c).bits ())));
			}
			// if(g.vr_ag_act == VR_AGP_SWING)
		}
		if (E (g_)->vr_ag_act == G->VR_ATT_DAGGER_)
		{
			// vr_drpt_swung = time - vr_drpt_t0;
			G->vr_drpt_swung = G->time - G->vr_drpt_t0;
			// vr_drpt_len = VR_AGP_Length(g);
			G->vr_drpt_len = qc::VR_AGP_Length (Ent (g_));
		}
		// if(time - vr_drpt_t0 < VR_AGP_Length(g) + 0.05)
		t0 = G->time - G->vr_drpt_t0;
		t2 = qc::VR_AGP_Length (Ent (g_)) + 0.0500000007f;
		if (t0 < t2)
		{
			// return;
			return;
		}
		// if(c >= 13 && vr_drpt_lk < (VR_DRPT_LineWid(c) == WID_CHAINSAW ? 4 : 3))
		t0 = c >= 13.0f;
		if (QI (t0))
		{
			t2 = qc::VR_DRPT_LineWid (c) == 14.0f;
			if (QI (t2))
			{
				ternary_77550 = 4.0f;
			}
			else
			{
				ternary_77550 = 3.0f;
			}
			t2 = G->vr_drpt_lk < ternary_77550;
		}
		if (t0 && t2)
		{
			// vr_drpt_lk = vr_drpt_lk + 1; // (a line case: its next swing kind, then the chainsaw's thrust)
			G->vr_drpt_lk = G->vr_drpt_lk + 1.0f;
			// vr_drpt_until = time + 5;
			G->vr_drpt_until = G->time + 5.0f;
			// vr_agt_step = 2;
			G->vr_agt_step = 2.0f;
			// return;
			return;
		}
		// VR_DRPT_Judge(g, c);
		qc::VR_DRPT_Judge (Ent (g_), c);
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// if(g)
	if (g_)
	{
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
	}
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_drpt_posed = FALSE;
	G->vr_drpt_posed = G->cVR_OffHand;
	// vr_drpt_case = vr_drpt_case + 1;
	G->vr_drpt_case = G->vr_drpt_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DRPT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DRPT_Name (F (OFS_PARM0)).id ();
}
void VR_DRPT_Knight ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DRPT_Knight (F (OFS_PARM0)).ofs ();
}
void VR_DRPT_Geo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRPT_Geo (F (OFS_PARM0));
}
void VR_DRPT_LineWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRPT_LineWid (F (OFS_PARM0));
}
void VR_DRPT_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRPT_Kind (F (OFS_PARM0));
}
void VR_DRPT_Wants ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRPT_Wants (F (OFS_PARM0));
}
void VR_DRPT_Local ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_DRPT_Local (QV (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_DRPT_World ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_DRPT_World (QV (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_DRPT_Solve ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_DRPT_Solve (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_DRPT_Apply ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRPT_Apply (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DRPT_TimingCurve ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRPT_TimingCurve ();
	QCPP_DONEG ();
}
void VR_DRPT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRPT_End ();
	QCPP_DONEG ();
}
void VR_DRPT_Judge ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRPT_Judge (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DRPT_BKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRPT_BKind (F (OFS_PARM0));
}
void VR_DRPT_BRole ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRPT_BRole (F (OFS_PARM0));
}
void VR_DRPT_BMark ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DRPT_BMark (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_DRPT_BName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_DRPT_BName (F (OFS_PARM0)).id ();
}
void VR_DRPT_BStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRPT_BStart (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_DRPT_BFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRPT_BFrame ();
	QCPP_DONEG ();
}
void VR_DRPT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DRPT_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
