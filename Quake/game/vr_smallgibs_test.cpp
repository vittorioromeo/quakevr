// vr_smallgibs_test.cpp -- the game code of QuakeC's vr_smallgibs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_smallgibs.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_smallgibs_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_sgib_ring = 8719;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int vr_sgib_tstep = 1934;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SmallGib_TestTarget = 4042;
constexpr int VR_SmallGib_TestGoreMark = 4043;
constexpr int VR_SmallGib_TestGorePrint = 4044;
constexpr int VR_SmallGib_TestBlasts = 4045;
constexpr int VR_SmallGib_TestBlows = 4046;
constexpr int VR_SmallGib_TestSpeedSit = 4047;
constexpr int VR_SmallGib_TestSpeedName = 4048;
constexpr int VR_SmallGib_TestSpeedLaunch = 4049;
constexpr int VR_SmallGib_TestSpeedLanded = 4050;
constexpr int VR_SmallGib_TestNearHealth = 4051;
constexpr int VR_SmallGib_StickName = 4052;
constexpr int VR_SmallGib_StickThrow = 4053;
constexpr int VR_SmallGib_StickRound = 4054;
constexpr int VR_SmallGib_StickFrame = 4055;
constexpr int VR_SmallGib_TestBloodless = 4056;
constexpr int VR_SmallGib_TestHead = 4057;
constexpr int VR_SmallGib_TestImpact = 4058;
constexpr int VR_SmallGib_TestMultOne = 4059;
constexpr int VR_SmallGib_TestMultName = 4060;
constexpr int VR_SmallGib_TestMults = 4061;
constexpr int VR_SmallGib_TestStrstrofsCheck = 4062;
constexpr int VR_SmallGib_TestStrstrofs = 4063;
constexpr int VR_SmallGib_TestStart = 4064;
constexpr int VR_SmallGib_TraceAge = 4065;
constexpr int VR_SmallGib_TraceFrame = 4066;
constexpr int VR_SmallGib_TestUnderfoot = 4067;
constexpr int VR_SmallGib_TestFrame = 4068;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int VR_Gib_Die = 1100;
constexpr int enf_die = 5227;
constexpr int ogre_die = 5749;
constexpr int sham_die = 5985;
constexpr int army_die = 6102;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm a_blow {54339}; // "a blow"
constexpr game::StrImm a_large_gib_burst {58790}; // "a large gib burst"
constexpr game::StrImm a_light_punch_quad {58869}; // "a light punch, quad"
constexpr game::StrImm a_strong_punch {58873}; // "a strong punch"
constexpr game::StrImm ab {58840}; // "ab"
constexpr game::StrImm abc {55054}; // "abc"
constexpr game::StrImm abcabc {58830}; // "abcabc"
constexpr game::StrImm axe_blade {58870}; // "axe blade"
constexpr game::StrImm axe_pommel {58871}; // "axe pommel"
constexpr game::StrImm back {58910}; // "back"
constexpr game::StrImm bash {54549}; // "bash"
constexpr game::StrImm behind {58908}; // "behind"
constexpr game::StrImm bloodless {58810}; // "bloodless "
constexpr game::StrImm brains {58824}; // "_brains_"
constexpr game::StrImm brains_mult {58823}; // "_brains_mult"
constexpr game::StrImm brains_mult_dog {58844}; // "_brains_mult_dog"
constexpr game::StrImm burst {54220}; // "burst"
constexpr game::StrImm by {58851}; // "by"
constexpr game::StrImm chainsaw {55232}; // "chainsaw"
constexpr game::StrImm dot {58847}; // "."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm empty_in_empty {58835}; // "empty in empty"
constexpr game::StrImm empty_sub {58836}; // "empty sub"
constexpr game::StrImm empty_sub_at_the_end {58837}; // "empty sub at the end"
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm explosions_a_rocket_s_blast_60 {58785}; // "explosions (a rocket's blast, 60)"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm found_0_true {58828}; // "found, >= 0 true"
constexpr game::StrImm found_at_0 {58822}; // "found at 0"
constexpr game::StrImm found_later {58825}; // "found later"
constexpr game::StrImm ftos_temp {58845}; // "ftos temp"
constexpr game::StrImm g {54991}; // "%g"
constexpr game::StrImm g_m_s_g_g_g {58808}; // " | %g m/s %g/%g (%g) %.0f"
constexpr game::StrImm gibbed_by_a_blow {58788}; // "gibbed by a blow"
constexpr game::StrImm gibbed_by_a_rocket {58789}; // "gibbed by a rocket"
constexpr game::StrImm gibstick {58807}; // "gibstick: "
constexpr game::StrImm gibstick_speed_to_stick_g_thrown {58806}; // "gibstick: Speed to Stick %g, Thrown Gibs Stick %g, Gib Sp..."
constexpr game::StrImm guns_a_super_shotgun_blast_42 {58784}; // "guns (a super shotgun blast, 42)"
constexpr game::StrImm in_front_of {58907}; // "in front of"
constexpr game::StrImm killed_not_gibbed {58901}; // "killed, not gibbed"
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm melee_a_sword_s_blade_35 {58783}; // "melee (a sword's blade, 35)"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_test {58792}; // "monster_test"
constexpr game::StrImm mult_dog {58842}; // "_mult_dog"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_15 {58879}; // "0.15"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n10 {58874}; // "10"
constexpr game::StrImm n128 {56062}; // "128"
constexpr game::StrImm n20 {56126}; // "20"
constexpr game::StrImm n2_5 {58819}; // "2.5"
constexpr game::StrImm n40 {58876}; // "40"
constexpr game::StrImm n7 {58852}; // "7"
constexpr game::StrImm nails {54057}; // "nails"
constexpr game::StrImm nails_quad {58866}; // "nails, quad"
constexpr game::StrImm negative_offset {58834}; // "negative offset"
constexpr game::StrImm newer_temp {58854}; // "newer temp"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm not_burst {54219}; // "not burst"
constexpr game::StrImm not_found {58826}; // "not found"
constexpr game::StrImm not_found_0_false {58827}; // "not found, >= 0 false"
constexpr game::StrImm offset_at_the_match {58829}; // "offset at the match"
constexpr game::StrImm offset_past_every_match {58832}; // "offset past every match"
constexpr game::StrImm offset_past_the_end {58833}; // "offset past the end"
constexpr game::StrImm offset_past_the_first_match {58831}; // "offset past the first match"
constexpr game::StrImm older_temp {58853}; // "older temp"
constexpr game::StrImm on {58909}; // "on"
constexpr game::StrImm other_a_monster_s_blow_20 {58787}; // "other (a monster's blow, 20)"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm punch {54495}; // "punch"
constexpr game::StrImm q {55420}; // "q"
constexpr game::StrImm s {58850}; // "%s"
constexpr game::StrImm sgibtest_a_gib_made_at_your {58860}; // "sgibtest: a gib made at your feet: %d\n"
constexpr game::StrImm sgibtest_a_gib_thrown_at_s {58897}; // "sgibtest: a gib thrown at %s %.1f s after it was made: it..."
constexpr game::StrImm sgibtest_a_monster_s_backpack_dropped {58858}; // "sgibtest: a monster's backpack dropped %.0f units over you\n"
constexpr game::StrImm sgibtest_at_v_the_wall_ahead {58857}; // "sgibtest: at %v, the wall ahead %.0f units away (normal %..."
constexpr game::StrImm sgibtest_bloodless_s_d_on_s {58809}; // "sgibtest: bloodless %s: %d on %s, %.0f damage, %d small g..."
constexpr game::StrImm sgibtest_brain_chunks_ahead_d_head {58883}; // "sgibtest: brain chunks ahead: %d (Head Pop %.0f)\n"
constexpr game::StrImm sgibtest_burst_d_large_gibs_and {58893}; // "sgibtest: burst %d large gibs and heads: %d small gibs (B..."
constexpr game::StrImm sgibtest_cap_made_15_at_most {58875}; // "sgibtest: cap: made 15 at most 10: %d lie about, the olde..."
constexpr game::StrImm sgibtest_chainsaw_on_s_corpse_d {58891}; // "sgibtest: chainsaw on %s (corpse %d): %d ticks in %.2f s,..."
constexpr game::StrImm sgibtest_crowd_d_grunts_standing_d {58892}; // "sgibtest: crowd: %d grunts standing, %d boxes left, %d sm..."
constexpr game::StrImm sgibtest_d_of_them_brain_chunks {58881}; // "sgibtest: %d of them brain chunks (%d made)\n"
constexpr game::StrImm sgibtest_d_rigid_d_asleep_d {58882}; // "sgibtest: %d rigid, %d asleep, %d stuck, %d held; mass %...."
constexpr game::StrImm sgibtest_d_small_gibs_d_made {58880}; // "sgibtest: %d small gibs (%d made): size %.1f..%.1f (mean ..."
constexpr game::StrImm sgibtest_drop_over_you_you_lost {58898}; // "sgibtest: drop over you: you lost %.0f health; its flung ..."
constexpr game::StrImm sgibtest_grace_2f_from_behind_it {58906}; // "sgibtest: grace %.2f: from behind it at 300 u/s: passes t..."
constexpr game::StrImm sgibtest_held_after_1f_s_small {58895}; // "sgibtest: held: after %.1f s (Small Gibs Last 1 s) there ..."
constexpr game::StrImm sgibtest_held_d_in_the_off {58877}; // "sgibtest: held: #%d in the off hand %d\n"
constexpr game::StrImm sgibtest_held_let_go_at_2f {58896}; // "sgibtest: held: let go at %.2f s, landed at %.2f s, gone ..."
constexpr game::StrImm sgibtest_impact_held_d_smashed_into {58812}; // "sgibtest: impact: held %d, smashed into the wall at %.2f ..."
constexpr game::StrImm sgibtest_impact_no_wall_within_400 {58811}; // "sgibtest: impact: no wall within 400 units, or the off ha..."
constexpr game::StrImm sgibtest_impact_tossed_s_from_below {58816}; // "sgibtest: impact: tossed, %s from below at %.2f m/s (%.1f..."
constexpr game::StrImm sgibtest_melee_streams_d_blows_struck {58889}; // "sgibtest: melee streams: %d blows struck (sword, axe, cro..."
constexpr game::StrImm sgibtest_mults_d_passed_d_failed {58820}; // "sgibtest: mults: %d passed, %d failed\n"
constexpr game::StrImm sgibtest_mults_s_s_g_want {58818}; // "sgibtest: mults: %s %s: %g (want %g; by name %g)\n"
constexpr game::StrImm sgibtest_no_monster_near_nl {58859}; // "sgibtest: no monster near\n"
constexpr game::StrImm sgibtest_no_monster_or_corpse_near {58861}; // "sgibtest: no monster or corpse near\n"
constexpr game::StrImm sgibtest_no_wall_ahead_within_2048 {58856}; // "sgibtest: no wall ahead within 2048 units (%.2f %d, yaw %..."
constexpr game::StrImm sgibtest_no_wall_within_400_units {58878}; // "sgibtest: no wall within 400 units\n"
constexpr game::StrImm sgibtest_s_d_blasts_at_s {58780}; // "sgibtest: %s: %d blasts at %s %.0f units away: %d hits we..."
constexpr game::StrImm sgibtest_s_d_of_0f_on {58782}; // "sgibtest: %s: %d of %.0f on %s, %d tore small gibs out (%..."
constexpr game::StrImm sgibtest_s_d_tore_small_gibs {58781}; // "sgibtest: %s: %d tore small gibs out (%.0f%%), %d small g..."
constexpr game::StrImm sgibtest_s_gore_hits_d_wound {58779}; // "sgibtest: %s: gore hits %d, wound events %d, blood partic..."
constexpr game::StrImm sgibtest_speeds_d_out_0f_u {58795}; // "sgibtest: speeds:   %d: out %.0f u/s %.1f m/s, up %.0f u/..."
constexpr game::StrImm sgibtest_speeds_flew_across_at_0f {58796}; // "sgibtest: speeds:   flew across at %.0f u/s (most %.0f), ..."
constexpr game::StrImm sgibtest_speeds_s_old_out_0f {58793}; // "sgibtest: speeds: %s: old: out %.0f u/s, up %.0f u/s\n"
constexpr game::StrImm sgibtest_speeds_s_s_2fx_up {58794}; // "sgibtest: speeds: %s [%s %.2fx, up %.2fx]\n"
constexpr game::StrImm sgibtest_speeds_the_main_hand_0f {58791}; // "sgibtest: speeds: the main hand %.0f units from its middle\n"
constexpr game::StrImm sgibtest_test_d_on_s_corpse {58862}; // "sgibtest: test %d on %s (corpse %d)\n"
constexpr game::StrImm sgibtest_thrown_into_a_wall_a {58903}; // "sgibtest: thrown into a wall: a gib at 220 stuck %d burst..."
constexpr game::StrImm sgibtest_thrown_into_a_wall_a_2 {58904}; // "sgibtest: thrown into a wall: a gib at 400 (Gib Splat Spe..."
constexpr game::StrImm sgibtest_underfoot_d_lying_under_you {58888}; // "sgibtest: underfoot: %d lying under you, after an 8-unit ..."
constexpr game::StrImm sgibtest_underfoot_drops_flung_hits_on {
    58902}; // "sgibtest: underfoot drops: flung hits on you %d, spared %..."
constexpr game::StrImm sgibtest_underfoot_gibbed_d_d_small {58863}; // "sgibtest: underfoot: gibbed %d, %d small gibs\n"
constexpr game::StrImm sgibtest_underfoot_s_you_lost_0f {58899}; // "sgibtest: underfoot (%s): you lost %.0f health, the monst..."
constexpr game::StrImm sgibtrace_g_2f_s_0f_u {58887}; // "sgibtrace: #%g %.2f s: %.0f u/s, %.1f units from where ma..."
constexpr game::StrImm sgibtrace_g_3f_s_speed_jump {58885}; // "sgibtrace: #%g %.3f s: speed jump %.0f to %.0f u/s (%v), ..."
constexpr game::StrImm sgibtrace_g_done_lay_1f_units {58886}; // "sgibtrace: #%g done: lay %.1f units from where made (%.1f..."
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm shotgun_blasts {58900}; // "shotgun blasts"
constexpr game::StrImm shove {54550}; // "shove"
constexpr game::StrImm slap {54496}; // "slap"
constexpr game::StrImm small_gib {58797}; // "small gib"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm sprintf_temps_both {58848}; // "sprintf temps both"
constexpr game::StrImm strcat_temp_found {58843}; // "strcat temp, found"
constexpr game::StrImm strcat_temp_not_found {58841}; // "strcat temp, not found"
constexpr game::StrImm strstrofs_d_passed_d_failed_nl {58855}; // "strstrofs: %d passed, %d failed\n"
constexpr game::StrImm strstrofs_s_s_g_want_g {58821}; // "strstrofs: %s %s: %g (want %g)\n"
constexpr game::StrImm sub_in_empty {58838}; // "sub in empty"
constexpr game::StrImm sub_longer_than_str {58839}; // "sub longer than str"
constexpr game::StrImm super_nails {58868}; // "super nails"
constexpr game::StrImm super_nails_quad {58867}; // "super nails, quad"
constexpr game::StrImm super_shotgun {58865}; // "super shotgun"
constexpr game::StrImm sword_blade {58872}; // "sword blade"
constexpr game::StrImm throw_ {54258}; // "throw"
constexpr game::StrImm thrown_an_axe_40 {58786}; // "thrown (an axe, 40)"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm touched {54656}; // "touched"
constexpr game::StrImm velocity_v_to_v_up_0f {58817}; // "velocity %v to %v (up %+.0f), %.1f health left\n"
constexpr game::StrImm vr_gore_stick_thrown {52352}; // "vr_gore_stick_thrown"
constexpr game::StrImm vr_gore_streams_info_nl {58890}; // "vr_gore_streams_info\n"
constexpr game::StrImm vr_mock_hand_to_main_v {58884}; // "vr_mock_hand_to main %v\n"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
constexpr game::StrImm vr_smallgibs {53102}; // "vr_smallgibs"
constexpr game::StrImm vr_smallgibs_brains_mult_dog {53110}; // "vr_smallgibs_brains_mult_dog"
constexpr game::StrImm vr_smallgibs_brains_mult_enforcer {53112}; // "vr_smallgibs_brains_mult_enforcer"
constexpr game::StrImm vr_smallgibs_brains_mult_grunt {53116}; // "vr_smallgibs_brains_mult_grunt"
constexpr game::StrImm vr_smallgibs_brains_mult_shambler {53123}; // "vr_smallgibs_brains_mult_shambler"
constexpr game::StrImm vr_smallgibs_grace {53137}; // "vr_smallgibs_grace"
constexpr game::StrImm vr_smallgibs_max {53139}; // "vr_smallgibs_max"
constexpr game::StrImm vr_smallgibs_mult_dog {53141}; // "vr_smallgibs_mult_dog"
constexpr game::StrImm vr_smallgibs_mult_grunt {53147}; // "vr_smallgibs_mult_grunt"
constexpr game::StrImm vr_smallgibs_mult_ogre {53151}; // "vr_smallgibs_mult_ogre"
constexpr game::StrImm vr_smallgibs_test {53178}; // "vr_smallgibs_test"
constexpr game::StrImm vr_smallgibs_time {53186}; // "vr_smallgibs_time"
constexpr game::StrImm x_sy {58849}; // "x%sy"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_smallgibs_test.qc:65
Ent VR_SmallGib_TestTarget (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestTarget);
	float t1 = F (83987); // (read before written on a path: the VM's slot)
	float ternary, t0;
	int best = G->world.ofs ();
	float bestd = 0.0f;
	RadiusList inRange (E (p)->origin, 800.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if (qbi::cvar_hget (G->cvarh_vr_smallgibs_test_dummy) != 0.0f)
		{
			ternary = qc::VR_IsDummy (Ent (e));
		}
		else
		{
			t0 = !qc::VR_IsDummy (Ent (e));
			if (QI (t0))
			{
				t1 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER) || (E (e)->vr_corpse == 2.0f);
			}
			ternary = t0 && t1;
		}
		float ok = ternary;
		t0 = (e != p.ofs ()) && ok;
		if (QI (t0))
		{
			t1 = !E (e)->vr_gib;
		}
		if (t0 && t1)
		{
			float d = qbi::vlen (E (e)->origin - E (p)->origin);
			t1 = d < bestd;
			if ((best == G->world.ofs ()) || t1)
			{
				best = e;
				bestd = d;
			}
		}
		e = inRange.next ();
	}
	return Ent (best);
}

// vr_smallgibs_test.qc:93
void VR_SmallGib_TestGoreMark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestGoreMark);
	G->vr_sgib_test_gore = G->vr_gore_sent;
	G->vr_sgib_test_wound = G->vr_wound_sent;
	G->vr_sgib_test_blood = G->vr_blood_sent;
}

// vr_smallgibs_test.qc:100
void VR_SmallGib_TestGorePrint (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestGorePrint);
	bi::bprint (bi::sprintf (qstr::sgibtest_s_gore_hits_d_wound,
	                         xName,
	                         G->vr_gore_sent - G->vr_sgib_test_gore,
	                         G->vr_wound_sent - G->vr_sgib_test_wound,
	                         G->vr_blood_sent - G->vr_sgib_test_blood));
}

// vr_smallgibs_test.qc:107
void VR_SmallGib_TestBlasts (Ent m, float xPellets, float xDmg, glm::vec3 xSpread, float n, Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestBlasts);
	float withGibs = 0.0f;
	float made = G->vr_sgib_made;
	glm::vec3 src = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
	m.set (&qfields::health, 100000.0f);
	G->vr_sgib_rolls = 0.0f;
	G->vr_sgib_rolldmg = 0.0f;
	qc::VR_SmallGib_TestGoreMark ();
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		glm::vec3 dir = qbi::normalize (((E (m)->absmin + E (m)->absmax) * 0.5f) - src);
		float before = G->vr_sgib_made;
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		G->vr_pellet_damage = xDmg;
		qc::FireBulletsImpl (xPellets, dir, xSpread, src, 2048.0f, 1.0f);
		G->vr_pellet_damage = 0.0f;
		qc::VR_Hit_End ();
		if (G->vr_sgib_made > before)
		{
			withGibs = withGibs + 1.0f;
		}
		i = i + 1.0f;
	}
	int t0 = QI (qbi::vlen (E (m)->origin - E (G->self)->origin));
	bi::bprint (bi::sprintf (qstr::sgibtest_s_d_blasts_at_s,
	                         xName,
	                         n,
	                         E (m)->classname.bits (),
	                         t0,
	                         G->vr_sgib_rolls,
	                         G->vr_sgib_rolldmg / qbi::max_ (1.0f, G->vr_sgib_rolls)));
	bi::bprint (bi::sprintf (qstr::sgibtest_s_d_tore_small_gibs,
	                         xName,
	                         withGibs,
	                         QI ((100.0f * withGibs) / qbi::max_ (1.0f, n)),
	                         G->vr_sgib_made - made));
	qc::VR_SmallGib_TestGorePrint (xName);
}

// vr_smallgibs_test.qc:139
void VR_SmallGib_TestBlows (Ent m, Ent inflictor, float xKind, float xWeapon, float xBlunt, float xDmg, float n, Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestBlows);
	float withGibs = 0.0f;
	float made = G->vr_sgib_made;
	float oldWeapon = E (G->self)->weapon;
	glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	if (E (m)->vr_corpse == 2.0f)
	{
		// (a corpse stays dead: a ragdoll stays one)
		m.set (&qfields::vr_corpse_hp, 100000.0f);
	}
	else
	{
		m.set (&qfields::health, 100000.0f);
	}
	qc::VR_SmallGib_TestGoreMark ();
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		float before = G->vr_sgib_made;
		game::self ().set (&qfields::weapon, xWeapon);
		qc::VR_Hit_Begin (xKind,
		                  xKind == qk::QVR_HITKIND_MELEE ? qk::cVR_MainHand : -1.0f,
		                  mid,
		                  qbi::normalize (mid - E (G->self)->origin));
		G->vr_melee_blunt = xBlunt;
		qc::T_Damage (m, inflictor, G->self, xDmg);
		G->vr_melee_blunt = 0.0f;
		qc::VR_Hit_End ();
		game::self ().set (&qfields::weapon, oldWeapon);
		if (G->vr_sgib_made > before)
		{
			withGibs = withGibs + 1.0f;
		}
		i = i + 1.0f;
	}
	bi::bprint (bi::sprintf (qstr::sgibtest_s_d_of_0f_on,
	                         xName,
	                         n,
	                         xDmg,
	                         E (m)->classname.bits (),
	                         withGibs,
	                         (100.0f * withGibs) / qbi::max_ (1.0f, n),
	                         G->vr_sgib_made - made));
	qc::VR_SmallGib_TestGorePrint (xName);
}

// vr_smallgibs_test.qc:175
float VR_SmallGib_TestSpeedSit (Ent m, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedSit);
	float ternary;
	if (xStep == 1.0f)
	{
		return qk::QVR_SGIB_SIT_MELEE;
	}
	if (xStep == 2.0f)
	{
		return qk::QVR_SGIB_SIT_SAW;
	}
	if (xStep == 3.0f)
	{
		return qk::QVR_SGIB_SIT_GUNS;
	}
	if (xStep == 4.0f)
	{
		return qk::QVR_SGIB_SIT_EXPLOSIONS;
	}
	if (xStep == 5.0f)
	{
		return qk::QVR_SGIB_SIT_THROWN;
	}
	if (xStep == 6.0f)
	{
		return qk::QVR_SGIB_SIT_OTHER;
	}
	if (xStep == 9.0f)
	{
		return qk::QVR_SGIB_SIT_BURST;
	}
	if (E (m)->vr_corpse == 2.0f)
	{
		ternary = qk::QVR_SGIB_SIT_CORPSE;
		return ternary;
	}
	ternary = qk::QVR_SGIB_SIT_GIBBED;
	return ternary;
}

// vr_smallgibs_test.qc:187
Str VR_SmallGib_TestSpeedName (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedName);
	if (xStep == 1.0f)
	{
		return qstr::melee_a_sword_s_blade_35;
	}
	if (xStep == 2.0f)
	{
		return qstr::chainsaw;
	}
	if (xStep == 3.0f)
	{
		return qstr::guns_a_super_shotgun_blast_42;
	}
	if (xStep == 4.0f)
	{
		return qstr::explosions_a_rocket_s_blast_60;
	}
	if (xStep == 5.0f)
	{
		return qstr::thrown_an_axe_40;
	}
	if (xStep == 6.0f)
	{
		return qstr::other_a_monster_s_blow_20;
	}
	if (xStep == 7.0f)
	{
		return qstr::gibbed_by_a_blow;
	}
	if (xStep == 8.0f)
	{
		return qstr::gibbed_by_a_rocket;
	}
	return qstr::a_large_gib_burst;
}

// vr_smallgibs_test.qc:201
void VR_SmallGib_TestSpeedLaunch (Ent m, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedLaunch);
	float sit, oldWeapon, oldQuad, dm, ternary_77517, oldGibSpeed, ternary_77519, oh, ov, j, k, b, i, ternary_77531, t0;
	int e, ternary, ternary_77515, ternary_77520, p;
	glm::vec3 mid, fwd, side, ovel, v3, v6, v7;
	sit = qc::VR_SmallGib_TestSpeedSit (m, xStep);
	game::ref (G->vr_sgib_st_n, sit) = 0.0f;
	game::ref (G->vr_sgib_st_h, sit) = 0.0f;
	game::ref (G->vr_sgib_st_v, sit) = 0.0f;
	mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	fwd = qbi::normalize (mid - E (G->self)->origin);
	fwd.z = 0.0f;
	fwd = qbi::normalize (fwd);
	// to the side: a blow from there flings them back
	side = (glm::vec3 (1.0f, 0.0f, 0.0f) * fwd.y) - (glm::vec3 (0.0f, 1.0f, 0.0f) * fwd.x);
	if (E (m)->vr_corpse == 2.0f)
	{
		// (a corpse stays dead: a ragdoll stays one)
		m.set (&qfields::vr_corpse_hp, 100000.0f);
	}
	else
	{
		m.set (&qfields::health, 100000.0f);
	}
	oldWeapon = E (G->self)->weapon;
	oldQuad = E (G->self)->super_damage_finished;
	// every hit tears them out
	game::self ().set (&qfields::super_damage_finished, G->time + 30.0f);
	if (xStep == 1.0f && qbi::cvar_hget (G->cvarh_vr_smallgibs_test_hand))
	{
		// bprint(sprintf("sgibtest: speeds: the main hand %.0f units from its middle\n", vlen(VRGetHandPos(cVR_MainHand) - mid)));
		bi::bprint (bi::sprintf (qstr::sgibtest_speeds_the_main_hand_0f,
		                         qbi::vlen (((E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f)) - mid)));
	}
	e = G->world.ofs ();
	t0 = (xStep == 4.0f) || (xStep == 5.0f);
	t0 = t0 || (xStep == 6.0f);
	if (t0 || (xStep == 8.0f))
	{
		e = bi::spawn ().ofs ();
		if ((xStep == 4.0f) || (xStep == 8.0f))
		{
			ternary = qstr::missile.id ();
		}
		else
		{
			if (xStep == 5.0f)
			{
				ternary_77515 = qstr::thrown_weapon.id ();
			}
			else
			{
				ternary_77515 = qstr::monster_test.id ();
			}
			ternary = ternary_77515;
		}
		Ent (e).set (&qfields::classname, game::Str (ternary));
		Ent (e).set (&qfields::weapon, WID_AXE);
		Ent (e).set (&qfields::super_damage_finished, G->time + 30.0f);
		bi::setorigin (Ent (e), mid + (side * (E (m)->maxs.x + 8.0f)));
		Ent (e).set (&qfields::velocity, side * -1000.0f);
	}
	if ((xStep == 7.0f) || (xStep == 8.0f))
	{
		if (xStep == 7.0f)
		{
			ternary_77517 = -40.0f;
		}
		else
		{
			ternary_77517 = -100.0f;
		}
		dm = ternary_77517;
		oldGibSpeed = G->vr_gib_speed;
		if (xStep == 7.0f)
		{
			ternary_77519 = G->cvarh_vr_gib_speed_melee;
		}
		else
		{
			ternary_77519 = G->cvarh_vr_gib_speed_heavy;
		}
		G->vr_gib_speed = qbi::cvar_hget (ternary_77519);
		if (xStep == 7.0f)
		{
			ternary_77520 = G->self.ofs ();
		}
		else
		{
			ternary_77520 = e;
		}
		G->damage_inflictor = Ent (ternary_77520);
		oh = 0.0f;
		ov = 0.0f;
		p = G->self.ofs ();
		G->self = m;
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < 100.0f))
				break;
			ovel = qc::VR_Gore_Fling (qc::VelocityForDamage (game::self (), dm)) * 0.600000024f;
			ov = ov + ovel.z;
			ovel.z = 0.0f;
			oh = oh + qbi::vlen (ovel);
			j = j + 1.0f;
		}
		G->vr_sgib_corpsegib = E (m)->vr_corpse == 2.0f;
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			qc::VR_SmallGib_Gibbed (game::self (), dm);
			k = k + 1.0f;
		}
		G->vr_sgib_corpsegib = 0.0f;
		G->self = Ent (p);
		G->vr_gib_speed = oldGibSpeed;
		bi::bprint (bi::sprintf (qstr::sgibtest_speeds_s_old_out_0f,
		                         qc::VR_SmallGib_TestSpeedName (xStep).bits (),
		                         oh / 100.0f,
		                         ov / 100.0f));
	}
	else
	{
		if (xStep == 9.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
			b = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(b < 4.0f))
					goto s274432;
				v3 = E (G->self)->origin + (G->v_forward * 48.0f);
				qc::VR_SmallGib_Burst ((v3 + (side * ((b * 8.0f) - 12.0f))) - glm::vec3 (0.0f, 0.0f, 16.0f), side, 1.0f, G->world);
				b = b + 1.0f;
			}
		}
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 8.0f))
				break;
			m.set (&qfields::vr_sgib_sawtime, -100.0f);
			qc::VR_Hit_End ();
			if ((xStep == 1.0f) || (xStep == 2.0f))
			{
				// self.weapon = xStep == 1 ? WID_SWORD : WID_CHAINSAW;
				if (xStep == 1.0f)
				{
					ternary_77531 = 13.0f;
				}
				else
				{
					ternary_77531 = 14.0f;
				}
				game::self ().set (&qfields::weapon, ternary_77531);
				qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, mid, glm::vec3 (0.0f, 0.0f, 0.0f) - side);
				t0 = qbi::cvar_hget (G->cvarh_vr_smallgibs_test_hand) != 0.0f;
				if (QI (t0))
				{
					v7 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
					v6 = glm::vec3 (0.0f, 0.0f, 0.0f) - side;
					qc::VR_SmallGib_Tear (m, v7, v6, qk::cVR_MainHand, qc::VR_SmallGib_TestSpeedSit (m, xStep));
				}
				else
				{
					qc::VR_SmallGib_Hit (m, G->self, G->self, 35.0f);
				}
			}
			else
			{
				switch (qcpp_case (xStep))
				{
					case 3:
						qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, mid, glm::vec3 (0.0f, 0.0f, 0.0f) - side);
						qc::VR_SmallGib_Hit (m, G->self, G->self, 42.0f);
						break;
					case 4:
						qc::VR_Hit_Begin (qk::QVR_HITKIND_SPLASH,
						                  -1.0f,
						                  glm::vec3 (0.0f, 0.0f, 0.0f),
						                  glm::vec3 (0.0f, 0.0f, 0.0f) - side);
						qc::VR_SmallGib_Hit (m, Ent (e), G->self, 60.0f);
						break;
					case 5:
						qc::VR_SmallGib_Hit (m, Ent (e), G->self, 40.0f);
						break;
					default:
						qc::VR_SmallGib_Hit (m, Ent (e), Ent (e), 20.0f);
						break;
				}
			}
			qc::VR_Hit_End ();
			i = i + 1.0f;
		}
	}
s274432:
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	game::self ().set (&qfields::weapon, oldWeapon);
	game::self ().set (&qfields::super_damage_finished, oldQuad);
}

// vr_smallgibs_test.qc:324
void VR_SmallGib_TestSpeedLanded (Ent m, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedLanded);
	float sit = qc::VR_SmallGib_TestSpeedSit (m, xStep);
	float m2u = qc::VRMetersToUnits ();
	float t90 = game::at (G->vr_sgib_st_n, sit);
	float n = qbi::max_ (1.0f, t90);
	float h = game::at (G->vr_sgib_st_h, sit) / n;
	float v = game::at (G->vr_sgib_st_v, sit) / n;
	float cnt = 0.0f;
	float dist = 0.0f;
	float most = 0.0f;
	float pk = 0.0f;
	float pkt = 0.0f;
	float pkmost = 0.0f;
	int g_ = bi::find (G->world, fld::classname, qstr::vr_smallgib).ofs ();
	while (frame.turn () && g_)
	{
		int next = bi::find (Ent (g_), fld::classname, qstr::vr_smallgib).ofs ();
		if ((E (g_)->vr_sgib_sit == sit) && E (g_)->vr_sgib_id)
		{
			glm::vec3 d = E (g_)->origin - E (g_)->vr_sgib_org;
			d.z = 0.0f;
			cnt = cnt + 1.0f;
			dist = dist + qbi::vlen (d);
			most = qbi::max_ (most, qbi::vlen (d));
			pk = pk + E (g_)->vr_sgib_peak;
			pkt = pkt + E (g_)->vr_sgib_peakt;
			pkmost = qbi::max_ (pkmost, E (g_)->vr_sgib_peak);
			qc::VR_SmallGib_Remove (Ent (g_));
		}
		g_ = next;
	}
	float t0 = qc::VR_SmallGib_TestSpeedName (xStep).bits ();
	float t1 = qc::VR_SmallGib_SitName (sit).bits ();
	float t2 = qc::VR_SmallGib_SitMult (sit, 0.0f);
	bi::bprint (bi::sprintf (qstr::sgibtest_speeds_s_s_2fx_up, t0, t1, t2, qc::VR_SmallGib_SitMult (sit, 1.0f)));
	float t92 = game::at (G->vr_sgib_st_n, sit);
	bi::bprint (
	    bi::sprintf (qstr::sgibtest_speeds_d_out_0f_u, t92, h, h / m2u, v, v / m2u, (dist / qbi::max_ (1.0f, cnt)) / m2u, most / m2u));
	bi::bprint (
	    bi::sprintf (qstr::sgibtest_speeds_flew_across_at_0f, pk / qbi::max_ (1.0f, cnt), pkmost, pkt / qbi::max_ (1.0f, cnt)));
}

// vr_smallgibs_test.qc:359
float VR_SmallGib_TestNearHealth (Ent p, Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestNearHealth);
	float sum = 0.0f;
	RadiusList inRange (E (p)->origin, 160.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if ((e != m.ofs ()) && (e != p.ofs ()) && (float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f))
		{
			sum = sum + E (e)->health;
		}
		e = inRange.next ();
	}
	return sum;
}

// vr_smallgibs_test.qc:386
Str VR_SmallGib_StickName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickName);
	if (i == 0.0f)
	{
		return qstr::progs_gib1_mdl;
	}
	if (i == 1.0f)
	{
		return qstr::progs_gib3_mdl;
	}
	if (i == 2.0f)
	{
		return qstr::progs_gib2_mdl;
	}
	if (i == 3.0f)
	{
		return qstr::progs_h_guard_mdl;
	}
	if (i == 4.0f)
	{
		return qstr::progs_h_ogre_mdl;
	}
	return qstr::small_gib;
}

// vr_smallgibs_test.qc:397
void VR_SmallGib_StickThrow (Ent self, float xCell)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickThrow);
	int g_;
	float i = xCell - (qbi::floor (xCell / qk::VR_GST_MODELS) * qk::VR_GST_MODELS);
	float hand = 2.0f + qbi::floor (xCell / qk::VR_GST_MODELS);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (self->v_viewangle.y + (qc::crandom () * 3.0f)));
	// (side by side: a round at once)
	glm::vec3 from = ((self->origin + glm::vec3 (0.0f, 0.0f, 10.0f)) + (G->v_forward * 20.0f)) +
	                 (G->v_right * ((i - 2.5f) * 36.0f));
	float up = (5.0f + (qbi::random () * 20.0f)) * 0.0174532924f;
	glm::vec3 dir = (G->v_forward * qbi::cos (up)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::sin (up));
	if (i == 5.0f)
	{
		float grace = qbi::cvar_hget (G->cvarh_vr_smallgibs_grace);
		bi::cvar_set (qstr::vr_smallgibs_grace, qstr::n0);
		g_ = qc::VR_SmallGib_Spawn (from, glm::vec3 (0.0f, 0.0f, 0.0f), G->world).ofs ();
		bi::cvar_set (qstr::vr_smallgibs_grace, Str (QI (bi::ftos (grace).bits ())));
	}
	else
	{
		g_ = bi::spawn ().ofs ();
		bi::setmodel (Ent (g_), Str (QI (qc::VR_SmallGib_StickName (i).bits ())));
		bi::setorigin (Ent (g_), from);
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Remove));
		Ent (g_).set (&qfields::nextthink, G->time + 30.0f);
		qc::VR_MakeGibGrabbable (Ent (g_));
		qc::VR_Gib_MakeDestroyable (Ent (g_), i >= 3.0f ? 1.5f : 1.0f);
		Ent (g_).set (&qfields::vr_gib_armtime, G->time);
	}
	Ent (g_).set (&qfields::vr_rigid, 1.0f);
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (g_).set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND));
	Ent (g_).set (&qfields::carry_letgo, self);
	Ent (g_).set (&qfields::carry_letgo_time, G->time);
	Ent (g_).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::vr_spin, qc::randomVec (1.0f) * 4.0f);
	glm::vec3 v0 = dir * hand;
	v0 = bi::throwvelocity (v0, glm::vec3 (0.0f, 0.0f, 0.0f), bi::propvalue (Ent (g_), qstr::mass), 1.0f);
	v0 = v0 * qc::VRMetersToUnits ();
	v0 = v0 * qbi::cvar_hget (G->cvarh_vr_carry_throw_mult);
	glm::vec3 v = v0 * bi::propvalue (Ent (g_), qstr::throw_);
	qc::VR_Carry_Throw (self, Ent (g_), v);
	Ent (g_).set (&qfields::vr_gib_handspeed, hand);
	qc::VR_Gib_Released (Ent (g_), qbi::vlen (v), qk::cVR_MainHand);
	Ent (g_).set (&qfields::vr_gibstick_test, 1.0f);
	game::ref (G->vr_gst_g, i) = g_;
	float t0 = qbi::vlen (v);
	t0 = game::at (G->vr_gst_speed, xCell) + t0;
	game::ref (G->vr_gst_speed, xCell) = t0;
}

// vr_smallgibs_test.qc:442
void VR_SmallGib_StickRound (Ent self, float xRound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickRound);
	float speed = xRound - (qbi::floor (xRound / qk::VR_GST_SPEEDS) * qk::VR_GST_SPEEDS);
	float m = 0.0f;
	while (frame.turn () && (m < qk::VR_GST_MODELS))
	{
		qc::VR_SmallGib_StickThrow (self, (speed * qk::VR_GST_MODELS) + m);
		m = m + 1.0f;
	}
}

// vr_smallgibs_test.qc:452
void VR_SmallGib_StickFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickFrame);
	float t0;
	if ((G->time - G->vr_sgib_test_t) < 1.5f)
	{
		return;
	}
	float speed = G->vr_gst_k - (qbi::floor (G->vr_gst_k / qk::VR_GST_SPEEDS) * qk::VR_GST_SPEEDS);
	float m = 0.0f;
	while (frame.turn () && (m < qk::VR_GST_MODELS))
	{
		int g_ = game::at (G->vr_gst_g, m);
		float cell = (speed * qk::VR_GST_MODELS) + m;
		if (E (g_)->vr_gibstick_test && E (g_)->vr_gib)
		{
			t0 = E (g_)->vr_gib_stuck != 0.0f;
			t0 = game::at (G->vr_gst_stuck, cell) + t0;
			game::ref (G->vr_gst_stuck, cell) = t0;
			if (E (g_)->vr_sgib != 0.0f)
			{
				qc::VR_SmallGib_Remove (Ent (g_));
			}
			else
			{
				bi::remove (Ent (g_));
			}
		}
		else
		{
			t0 = game::at (G->vr_gst_burst, cell) + 1.0f;
			game::ref (G->vr_gst_burst, cell) = t0;
		}
		m = m + 1.0f;
	}
	G->vr_gst_k = G->vr_gst_k + 1.0f;
	G->vr_sgib_test_t = G->time;
	if (G->vr_gst_k < (G->vr_gst_n * qk::VR_GST_SPEEDS))
	{
		qc::VR_SmallGib_StickRound (game::self (), G->vr_gst_k);
		return;
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_gore_stick_speed);
	float t1 = qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown);
	float t2 = qbi::cvar_hget (G->cvarh_vr_gib_splat_speed);
	bi::bprint (
	    bi::sprintf (qstr::gibstick_speed_to_stick_g_thrown, t0, t1, t2, qbi::cvar_hget (G->cvarh_vr_gib_splat_throw), G->vr_gst_n));
	float gi = 0.0f;
	while (frame.turn () && (gi < qk::VR_GST_MODELS))
	{
		I (OFS_RETURN) = qc::VR_SmallGib_StickName (gi).id ();
		int row = bi::strcat (qstr::gibstick, Str (QI (F (OFS_RETURN)))).id ();
		float gj = 0.0f;
		while (frame.turn () && (gj < qk::VR_GST_SPEEDS))
		{
			float gc = (gj * qk::VR_GST_MODELS) + gi;
			float ns = game::at (G->vr_gst_stuck, gc);
			float nb = game::at (G->vr_gst_burst, gc);
			float sp = game::at (G->vr_gst_speed, gc) / G->vr_gst_n;
			bi::sprintf (qstr::g_m_s_g_g_g, 2.0f + gj, ns, G->vr_gst_n, nb, sp);
			row = bi::strcat (Str (row), Str (QI (F (OFS_RETURN)))).id ();
			gj = gj + 1.0f;
		}
		bi::bprint (bi::strcat (Str (row), qstr::nl));
		gi = gi + 1.0f;
	}
	G->vr_sgib_test = 0.0f;
}

// vr_smallgibs_test.qc:511
void VR_SmallGib_TestBloodless (Ent m, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestBloodless);
	float ternary_77515;
	int ternary, ternary_77510, ternary_77511;
	glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	glm::vec3 fwd = mid - E (G->self)->origin;
	fwd.z = 0.0f;
	fwd = qbi::normalize (fwd);
	float kind = 0.0f;
	while (frame.turn () && (kind < 4.0f))
	{
		if (kind == 0.0f)
		{
			ternary = qstr::shove.id ();
		}
		else
		{
			if (kind == 1.0f)
			{
				ternary_77510 = qstr::bash.id ();
			}
			else
			{
				if (kind == 2.0f)
				{
					ternary_77511 = qstr::slap.id ();
				}
				else
				{
					ternary_77511 = qstr::punch.id ();
				}
				ternary_77510 = ternary_77511;
			}
			ternary = ternary_77510;
		}
		int name = ternary;
		float made = G->vr_sgib_made;
		float hurt = 0.0f;
		qc::VR_SmallGib_TestGoreMark ();
		float i = 0.0f;
		while (frame.turn () && (i < n))
		{
			m.set (&qfields::health, 100000.0f);
			if (kind < 2.0f)
			{
				if (kind == 0.0f)
				{
					ternary_77515 = qk::QVR_HITKIND_SHOVE;
				}
				else
				{
					ternary_77515 = qk::QVR_HITKIND_BASH;
				}
				qc::VR_Bash_Hit (m, mid, fwd, ternary_77515, -1.0f, 1.0f, 1.0f);
			}
			else
			{
				qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, mid, fwd);
				G->vr_melee_slap = kind == 2.0f;
				if (!QI (G->vr_melee_slap))
				{
					qc::VR_HitBloodSplash (m, mid, 25.0f);
				}
				qc::T_Damage_VRMelee (m, G->self, G->self, 25.0f);
				G->vr_melee_slap = 0.0f;
				qc::VR_Hit_End ();
			}
			hurt = hurt + (100000.0f - E (m)->health);
			i = i + 1.0f;
		}
		bi::bprint (
		    bi::sprintf (qstr::sgibtest_bloodless_s_d_on_s, name, n, E (m)->classname.bits (), hurt, G->vr_sgib_made - made));
		qc::VR_SmallGib_TestGorePrint (Str (QI (bi::strcat (qstr::bloodless, Str (name)).bits ())));
		kind = kind + 1.0f;
	}
}

// vr_smallgibs_test.qc:551
Ent VR_SmallGib_TestHead (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestHead);
	int h = bi::spawn ().ofs ();
	bi::setmodel (Ent (h), qstr::progs_h_player_mdl);
	bi::setorigin (Ent (h), at);
	Ent (h).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (h).set (&qfields::nextthink, G->time + 10.0f);
	qc::VR_MakeGibGrabbable (Ent (h));
	qc::VR_Gib_MakeDestroyable (Ent (h), 1.5f);
	Ent (h).set (&qfields::vr_gib_armtime, G->time);
	Ent (h).set (&qfields::takedamage, qk::DAMAGE_YES);
	Ent (h).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	return Ent (h);
}

// vr_smallgibs_test.qc:571
void VR_SmallGib_TestImpact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestImpact);
	float m2u = qc::VRMetersToUnits ();
	int probe = qc::VR_SmallGib_TestHead (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 200.0f)).ofs ();
	float bs = qc::VR_Gib_BurstSpeed (Ent (probe));
	bi::remove (Ent (probe));
	glm::vec3 oldVel = E (G->self)->offhandvel;
	float bestFrac = 2.0f;
	glm::vec3 wallDir = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 eye = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	float yaw = 0.0f;
	while (frame.turn () && (yaw < 360.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
		bi::traceline (eye, eye + (G->v_forward * 400.0f), 1.0f, G->self);
		if ((G->trace_fraction < bestFrac) && !G->trace_startsolid)
		{
			bestFrac = G->trace_fraction;
			wallDir = G->v_forward;
		}
		yaw = yaw + 90.0f;
	}
	if ((bestFrac >= 1.0f) || !qc::VRIsHandEmpty (G->self, qk::cVR_OffHand))
	{
		bi::bprint (bi::sprintf (qstr::sgibtest_impact_no_wall_within_400, bestFrac));
	}
	else
	{
		glm::vec3 wall = eye + (wallDir * (400.0f * bestFrac));
		float k = 0.0f;
		while (frame.turn () && (k < 2.0f))
		{
			float spd = k == 0.0f ? bs * 2.0f : bs / 3.0f;
			int h = qc::VR_SmallGib_TestHead (wall - (wallDir * 20.0f)).ofs ();
			qc::VR_Carry_Start (G->self, qk::cVR_OffHand, Ent (h));
			bi::setorigin (Ent (h), wall - (wallDir * 20.0f));
			Ent (h).set (&qfields::velocity, wallDir * (spd * m2u));
			game::self ().set (&qfields::offhandvel, wallDir * spd);
			float held = E (h)->carry_player == G->self;
			qc::VR_Carry_Follow (Ent (h), wall + (wallDir * 6.0f));
			game::self ().set (&qfields::offhandvel, oldVel);
			bi::bprint (bi::sprintf (qstr::sgibtest_impact_held_d_smashed_into,
			                         held,
			                         spd,
			                         bs,
			                         E (h)->vr_gib != 0.0f ? qstr::not_burst.id () : qstr::burst.id ()));
			if (E (h)->vr_gib != 0.0f)
			{
				qc::VR_Gib_KnockOut (G->self, Ent (h));
				Ent (h).set (&qfields::nextthink, G->time + 0.100000001f);
			}
			k = k + 1.0f;
		}
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
	float j = 0.0f;
	while (frame.turn () && (j < 4.0f))
	{
		float hit = (j == 0.0f) || (j == 2.0f) ? 0.600000024f : 1.5f;
		float speed = bs * hit;
		glm::vec3 v0 = E (G->self)->origin + (G->v_forward * 40.0f);
		int t = qc::VR_SmallGib_TestHead ((v0 + (G->v_right * ((j * 20.0f) - 30.0f))) + glm::vec3 (0.0f, 0.0f, 40.0f)).ofs ();
		Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -120.0f));
		glm::vec3 before = E (t)->velocity;
		game::self ().set (&qfields::offhandvel, glm::vec3 (0.0f, 0.0f, 1.0f) * speed);
		if (j < 2.0f)
		{
			qc::VR_Gib_Struck (G->self, qk::cVR_OffHand, Ent (t));
			// VR_Gib_Blow(cVR_OffHand, t, speed, t.origin, '0 0 1');
		}
		else
		{
			qc::VR_Gib_Blow (game::self (), 0.0f, Ent (t), speed, E (t)->origin, glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		game::self ().set (&qfields::offhandvel, oldVel);
		bi::bprint (bi::sprintf (qstr::sgibtest_impact_tossed_s_from_below,
		                         j < 2.0f ? qstr::touched.id () : qstr::a_blow.id (),
		                         speed,
		                         hit,
		                         E (t)->vr_gib != 0.0f ? qstr::not_burst.id () : qstr::burst.id ()));
		bi::bprint (
		    bi::sprintf (qstr::velocity_v_to_v_up_0f, before, E (t)->velocity, E (t)->velocity.z - before.z, E (t)->vr_gib_hp));
		j = j + 1.0f;
	}
}

// vr_smallgibs_test.qc:653
void VR_SmallGib_TestMultOne (Ent xE, Str xName, float xBrains, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestMultOne);
	int ternary;
	float got = qc::VR_SmallGib_Mult (xE, xBrains);
	float ok = qbi::fabs (got - xWant) < 0.00100000005f;
	G->vr_sgib_mtest_pass = G->vr_sgib_mtest_pass + ok;
	G->vr_sgib_mtest_fail = G->vr_sgib_mtest_fail + (!ok);
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::cvar (xName);
	bi::bprint (bi::sprintf (qstr::sgibtest_mults_s_s_g_want, xName, ternary, got, xWant, F (OFS_RETURN)));
}

// vr_smallgibs_test.qc:663
void VR_SmallGib_TestMultName (Ent xE, Str xName, float xBrains, float xDefault)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestMultName);
	// (monsters.txt's)
	qc::VR_SmallGib_TestMultOne (xE, xName, xBrains, xDefault);
	bi::cvar_set (xName, qstr::n2_5);
	qc::VR_SmallGib_TestMultOne (xE, xName, xBrains, 2.5f);
	bi::sprintf (qstr::g, xDefault);
	bi::cvar_set (xName, Str (QI (F (OFS_RETURN))));
	qc::VR_SmallGib_TestMultOne (xE, xName, xBrains, xDefault);
}

// vr_smallgibs_test.qc:672
void VR_SmallGib_TestMults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestMults);
	G->vr_sgib_mtest_fail = 0.0f;
	G->vr_sgib_mtest_pass = 0.0f;
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::th_die, game::Fn (fnum::army_die));
	qc::VR_SmallGib_TestMultName (Ent (e), qstr::vr_smallgibs_mult_grunt, 0.0f, 1.0f);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::enf_die));
	qc::VR_SmallGib_TestMultName (Ent (e), qstr::vr_smallgibs_brains_mult_enforcer, 1.0f, 1.25f);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::sham_die));
	qc::VR_SmallGib_TestMultName (Ent (e), qstr::vr_smallgibs_brains_mult_shambler, 1.0f, 2.0f);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::ogre_die));
	qc::VR_SmallGib_TestMultName (Ent (e), qstr::vr_smallgibs_mult_ogre, 0.0f, 1.5f);
	bi::remove (Ent (e));
	bi::bprint (bi::sprintf (qstr::sgibtest_mults_d_passed_d_failed, G->vr_sgib_mtest_pass, G->vr_sgib_mtest_fail));
}

// vr_smallgibs_test.qc:691
void VR_SmallGib_TestStrstrofsCheck (Str xWhat, float xGot, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestStrstrofsCheck);
	int ternary;
	float ok = xGot == xWant;
	if (ok != 0.0f)
	{
		G->vr_sgib_sso_pass = G->vr_sgib_sso_pass + 1.0f;
	}
	else
	{
		G->vr_sgib_sso_fail = G->vr_sgib_sso_fail + 1.0f;
	}
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::strstrofs_s_s_g_want_g, ternary, xWhat, xGot, xWant));
}

// vr_smallgibs_test.qc:699
void VR_SmallGib_TestStrstrofs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestStrstrofs);
	G->vr_sgib_sso_fail = 0.0f;
	G->vr_sgib_sso_pass = 0.0f;
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::found_at_0, bi::strstrofs (qstr::brains_mult, qstr::brains, 0.0f), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::found_later,
	                                    bi::strstrofs (qstr::vr_smallgibs_brains_mult_dog, qstr::brains, 0.0f),
	                                    12.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::not_found, bi::strstrofs (qstr::vr_smallgibs_mult_dog, qstr::brains, 0.0f), -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::not_found_0_false,
	                                    bi::strstrofs (qstr::vr_smallgibs_mult_grunt, qstr::brains, 0.0f) >= 0.0f,
	                                    0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::found_0_true,
	                                    bi::strstrofs (qstr::vr_smallgibs_brains_mult_grunt, qstr::brains, 0.0f) >= 0.0f,
	                                    1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::offset_at_the_match, bi::strstrofs (qstr::abcabc, qstr::abc, 3.0f), 3.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::offset_past_the_first_match, bi::strstrofs (qstr::abcabc, qstr::abc, 1.0f), 3.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::offset_past_every_match, bi::strstrofs (qstr::abcabc, qstr::abc, 4.0f), -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::offset_past_the_end, bi::strstrofs (qstr::abc, qstr::a, 10.0f), -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::negative_offset, bi::strstrofs (qstr::abc, qstr::a, -1.0f), -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::empty_in_empty, bi::strstrofs (qstr::empty, qstr::empty, 0.0f), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::empty_sub, bi::strstrofs (qstr::abc, qstr::empty, 0.0f), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::empty_sub_at_the_end, bi::strstrofs (qstr::abc, qstr::empty, 3.0f), 3.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::sub_in_empty, bi::strstrofs (qstr::empty, qstr::a, 0.0f), -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::sub_longer_than_str, bi::strstrofs (qstr::ab, qstr::abc, 0.0f), -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::strcat_temp_not_found,
	                                    bi::strstrofs (bi::strcat (qstr::vr_smallgibs, qstr::mult_dog), qstr::brains, 0.0f),
	                                    -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::strcat_temp_found,
	                                    bi::strstrofs (bi::strcat (qstr::vr_smallgibs, qstr::brains_mult_dog), qstr::brains, 0.0f),
	                                    12.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::ftos_temp, bi::strstrofs (bi::ftos (123.5f), qstr::dot, 0.0f), 3.0f);
	bi::sprintf (qstr::x_sy, qstr::ab.id ());
	float t0 = F (OFS_RETURN);
	bi::sprintf (qstr::s, qstr::by.id ());
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::sprintf_temps_both,
	                                    bi::strstrofs (Str (QI (t0)), Str (QI (F (OFS_RETURN))), 0.0f),
	                                    2.0f);
	// two temps alive at once: the first must survive the second
	int a = bi::ftos (7.0f).id ();
	int b = bi::strcat (qstr::q, qstr::n7).id ();
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::older_temp, bi::strstrofs (Str (a), qstr::n7, 0.0f), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck (qstr::newer_temp, bi::strstrofs (Str (b), qstr::n7, 0.0f), 1.0f);
	bi::bprint (bi::sprintf (qstr::strstrofs_d_passed_d_failed_nl, G->vr_sgib_sso_pass, G->vr_sgib_sso_fail));
}

// vr_smallgibs_test.qc:728
void VR_SmallGib_TestStart (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestStart);
	float k, t0;
	int tg;
	glm::vec3 feet;
	// 30 (ammosmear): a tooth, a brain chunk, a small gib and a gib of the usual size slid along the floor side by side:
	// each one's blood smear as wide as it is (vr_bloodflow.cpp), the piece at its end.
	// if(xCase == 30)
	if (xCase == 30.0f)
	{
		const Ent player = G->self;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * player->v_viewangle.y);
		const glm::vec3 ahead = G->v_forward, right = G->v_right;
		constexpr float kinds[4] = {2.0f, 1.0f, 0.0f, 0.0f};
		constexpr float lanes[4] = {-18.0f, -8.0f, 4.0f, 26.0f};
		const glm::vec3 feet = player->origin + (ahead * 34.0f) - glm::vec3 (0.0f, 0.0f, 24.0f);
		for (int k = 0; k < 4; k++)
		{
			const Ent slid = qc::VR_SmallGib_SpawnAs (feet + (right * lanes[k]) + glm::vec3 (0.0f, 0.0f, 4.0f),
			                                          ahead * 650.0f,
			                                          G->world,
			                                          kinds[k]);
			if (slid && k == 3)
			{
				bi::setmodel (slid, qstr::progs_gib2_mdl);
				slid.set (&qfields::model_scale, glm::vec3 (0.0f, 0.0f, 0.0f));
				const glm::vec3 lo = bi::modelbounds (slid, 0.0f);
				bi::setorigin (slid, feet + (right * lanes[k]) + glm::vec3 (0.0f, 0.0f, 2.0f - lo.z));
				bi::setsize (slid, lo, bi::modelbounds (slid, 1.0f));
				slid.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
		}
		return;
	}
	if (xCase == 29.0f)
	{
		// the other builtins AD imports by name (vr_ad_test.qc; any map)
		qc::AD_BuiltinsTest (G->self);
		return;
	}
	if (xCase == 28.0f)
	{
		// (any map; test 27's name matching once used it)
		qc::VR_SmallGib_TestStrstrofs ();
		return;
	}
	if (xCase == 27.0f)
	{
		qc::VR_SmallGib_TestMults ();
		return;
	}
	G->vr_sgib_test = xCase;
	G->vr_sgib_test_step = 0.0f;
	G->vr_sgib_test_t = G->time;
	G->vr_sgib_test_m = qc::VR_SmallGib_TestTarget (G->self);
	float n = qbi::cvar_hget (G->cvarh_vr_smallgibs_test_n);
	n = n > 0.0f ? n : 200.0f;
	float dmg = qbi::cvar_hget (G->cvarh_vr_smallgibs_test_dmg);
	dmg = dmg > 0.0f ? dmg : 35.0f;
	int m = G->vr_sgib_test_m.ofs ();
	if (xCase == 15.0f)
	{
		float wd = qbi::cvar_hget (G->cvarh_vr_smallgibs_test_dist);
		wd = wd > 0.0f ? wd : 64.0f;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
		glm::vec3 weye = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
		bi::traceline (weye, weye + (G->v_forward * 2048.0f), 1.0f, G->self);
		float wfrac = G->trace_fraction;
		glm::vec3 wto = E (G->self)->origin +
		                (G->v_forward * qbi::max_ (0.0f, ((2048.0f * G->trace_fraction) - wd) - 16.0f));
		// (off the floor)
		bi::tracebox (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 2.0f),
		              E (G->self)->mins,
		              E (G->self)->maxs,
		              wto + glm::vec3 (0.0f, 0.0f, 2.0f),
		              1.0f,
		              G->self);
		if ((wfrac >= 1.0f) || G->trace_startsolid)
		{
			bi::bprint (bi::sprintf (qstr::sgibtest_no_wall_ahead_within_2048,
			                         wfrac,
			                         G->trace_startsolid,
			                         E (G->self)->v_viewangle.y));
		}
		else
		{
			bi::setorigin (G->self, G->trace_endpos);
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::traceline (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
			               (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 2048.0f),
			               1.0f,
			               G->self);
			bi::bprint (bi::sprintf (qstr::sgibtest_at_v_the_wall_ahead,
			                         E (G->self)->origin,
			                         2048.0f * G->trace_fraction,
			                         G->trace_plane_normal));
		}
		G->vr_sgib_test = 0.0f;
		return;
	}
	if (xCase == 20.0f)
	{
		int mon = bi::spawn ().ofs ();
		bi::setorigin (Ent (mon),
		               E (G->self)->origin +
		                   ((glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_smallgibs_test_dist)) * 2.0f));
		Ent (mon).set (&qfields::flags, qk::FL_MONSTER);
		Ent (mon).set (&qfields::ammo_shells, 5.0f);
		{
			const SelfScope selfScope {Ent (mon)};
			qc::DropBackpack (game::self ());
		}
		bi::remove (Ent (mon));
		G->vr_sgib_test_a = E (G->self)->health;
		G->vr_fling_drophits = 0.0f;
		G->vr_fling_dropspared = 0.0f;
		bi::bprint (bi::sprintf (qstr::sgibtest_a_monster_s_backpack_dropped,
		                         qbi::cvar_hget (G->cvarh_vr_smallgibs_test_dist) * 2.0f));
		return;
	}
	if ((xCase == 18.0f) && (m == G->world.ofs ()))
	{
		bi::bprint (qstr::sgibtest_no_monster_near_nl);
		G->vr_sgib_test = 0.0f;
		return;
	}
	if (xCase == 18.0f)
	{
		int spot = bi::spawn ().ofs ();
		bi::setorigin (Ent (spot), E (G->self)->origin);
		{
			const SelfScope selfScope2 {Ent (spot)};
			qc::ThrowGib (game::self (), qstr::progs_gib1_mdl, -10.0f);
		}
		G->vr_sgib_test_g = G->world;
		int lg = bi::nextent (G->world).ofs ();
		while (frame.turn () && (lg != G->world.ofs ()))
		{
			if (E (lg)->vr_gib && (E (lg)->vr_gib_made == G->time) && (E (lg)->carry_player == G->world))
			{
				G->vr_sgib_test_g = Ent (lg);
			}
			lg = bi::nextent (Ent (lg)).ofs ();
		}
		bi::remove (Ent (spot));
		G->vr_sgib_test_a = E (m)->health;
		bi::bprint (bi::sprintf (qstr::sgibtest_a_gib_made_at_your, float (G->vr_sgib_test_g != G->world)));
		return;
	}
	if ((m == G->world.ofs ()) && (xCase != 8.0f) && (xCase != 9.0f) && (xCase != 11.0f) && (xCase != 12.0f) &&
	    (xCase != 14.0f) && (xCase != 21.0f) && (xCase != 22.0f) && (xCase != 25.0f) && (xCase != 26.0f))
	{
		bi::bprint (qstr::sgibtest_no_monster_or_corpse_near);
		G->vr_sgib_test = 0.0f;
		return;
	}
	bi::bprint (bi::sprintf (qstr::sgibtest_test_d_on_s_corpse, xCase, E (m)->classname.bits (), E (m)->vr_corpse));
	if ((xCase == 16.0f) || (xCase == 17.0f) || (xCase == 19.0f))
	{
		bi::traceline (E (G->self)->origin, E (G->self)->origin - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->self);
		bi::setorigin (Ent (m),
		               (G->trace_endpos - (glm::vec3 (0.0f, 0.0f, 1.0f) * E (m)->mins.z)) + glm::vec3 (0.0f, 0.0f, 1.0f));
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_sgib_test_a = E (G->self)->health;
		G->vr_sgib_test_b = qc::VR_SmallGib_TestNearHealth (G->self, Ent (m));
		G->vr_fling_gibhits = 0.0f;
		G->vr_fling_gibspared = 0.0f;
		G->vr_fling_drophits = 0.0f;
		G->vr_fling_dropspared = 0.0f;
		feet = (E (m)->absmin + E (m)->absmax) * 0.5f;
		glm::vec3 from = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
		if ((xCase == 16.0f) || (xCase == 19.0f))
		{
			QSETV (OFS_RETURN, qbi::normalize (feet - from));
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, feet, QV (OFS_RETURN));
			qc::T_Damage (Ent (m),
			              G->self,
			              G->self,
			              xCase == 19.0f ? qbi::max_ (1.0f, E (m)->health)
			                             : qbi::max_ (E (m)->health, E (m)->vr_corpse_hp) + 100.0f);
			qc::VR_Hit_End ();
		}
		else
		{
			QSETV (OFS_RETURN, qbi::normalize (feet - from));
			qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, feet, QV (OFS_RETURN));
			qc::T_Damage (Ent (m), G->self, G->self, qbi::max_ (E (m)->health, E (m)->vr_corpse_hp) + 100.0f);
			qc::VR_Hit_End ();
		}
		bi::bprint (bi::sprintf (qstr::sgibtest_underfoot_gibbed_d_d_small, float (E (m)->vr_gib != 0.0f), G->vr_sgib_made));
		return;
	}
	if (qc::VR_IsDummy (Ent (m)) != 0.0f)
	{
		// (as a grunt's below; its think, which goes on, stands it again)
		Ent (m).set (&qfields::frame, 0.0f);
	}
	else
	{
		if ((m != G->world.ofs ()) && (E (m)->vr_corpse != 2.0f) && (float)((int)E (m)->flags & (int)qk::FL_MONSTER))
		{
			Ent (m).set (&qfields::think, game::Fn (fnum::SUB_Null));
			Ent (m).set (&qfields::nextthink, -1.0f);
			Ent (m).set (&qfields::frame, 0.0f);
			Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
	}
	if (xCase == 1.0f)
	{
		qc::VR_SmallGib_TestBlasts (Ent (m),
		                            6.0f,
		                            qbi::cvar_hget (G->cvarh_vr_dmg_shotgun),
		                            glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f),
		                            n,
		                            qstr::shotgun);
	}
	else if (xCase == 2.0f)
	{
		float t91 = qbi::cvar_hget (G->cvarh_vr_dmg_super_shotgun);
		qc::VR_SmallGib_TestBlasts (Ent (m), 14.0f, t91, glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f), n, qstr::super_shotgun);
	}
	else
	{
		float t4 = xCase == 5.0f;
		if ((xCase == 3.0f) || t4)
		{
			if (xCase == 5.0f)
			{
				// (each makes 1 to 4: one frame's work)
				n = qbi::ceil (n / 4.0f);
			}
			int spk = bi::spawn ().ofs ();
			Ent (spk).set (&qfields::classname, qstr::spike);
			bi::setorigin (Ent (spk),
			               ((E (m)->absmin + E (m)->absmax) * 0.5f) +
			                   (qbi::normalize (E (G->self)->origin - E (m)->origin) * 16.0f));
			if (xCase == 5.0f)
			{
				game::self ().set (&qfields::super_damage_finished, G->time + 30.0f);
			}
			qc::VR_SmallGib_TestBlows (Ent (m),
			                           Ent (spk),
			                           qk::QVR_HITKIND_NONE,
			                           E (G->self)->weapon,
			                           0.0f,
			                           qbi::cvar_hget (G->cvarh_vr_dmg_nail),
			                           n,
			                           Str (xCase == 5.0f ? qstr::nails_quad.id () : qstr::nails.id ()));
			// VR_SmallGib_TestBlows(m, spk, QVR_HITKIND_NONE, self.weapon, FALSE, cvar_hget(cvarh_vr_dmg_super_nail), n,
			t4 = qbi::cvar_hget (G->cvarh_vr_dmg_super_nail);
			qc::VR_SmallGib_TestBlows (Ent (m),
			                           Ent (spk),
			                           0.0f,
			                           E (G->self)->weapon,
			                           0.0f,
			                           t4,
			                           n,
			                           Str (xCase == 5.0f ? qstr::super_nails_quad.id () : qstr::super_nails.id ()));
			if (xCase == 5.0f)
			{
				// VR_SmallGib_TestBlows(m, self, QVR_HITKIND_MELEE, WID_FIST, FALSE, 8, n, "a light punch, quad");
				qc::VR_SmallGib_TestBlows (Ent (m), G->self, qk::QVR_HITKIND_MELEE, 0.0f, 0.0f, 8.0f, n, qstr::a_light_punch_quad);
				game::self ().set (&qfields::super_damage_finished, 0.0f);
			}
			bi::remove (Ent (spk));
		}
		else if (xCase == 23.0f)
		{
			qc::VR_SmallGib_TestBloodless (Ent (m), qbi::min_ (n, 10.0f));
		}
		else if (xCase == 24.0f)
		{
			// (the blows struck, one a frame: VR_SmallGib_TestFrame)
			G->vr_sgib_test_b = 0.0f;
			G->vr_sgib_test_a = n;
			if (E (m)->vr_corpse == 2.0f)
			{
				Ent (m).set (&qfields::vr_corpse_hp, 100000.0f);
			}
			else
			{
				Ent (m).set (&qfields::health, 100000.0f);
			}
		}
		else if (xCase == 4.0f)
		{
			qc::VR_SmallGib_TestBlows (Ent (m), G->self, qk::QVR_HITKIND_MELEE, WID_AXE, 0.0f, dmg, n, qstr::axe_blade);
			qc::VR_SmallGib_TestBlows (Ent (m), G->self, qk::QVR_HITKIND_MELEE, WID_AXE, 1.0f, dmg, n, qstr::axe_pommel);
			qc::VR_SmallGib_TestBlows (Ent (m), G->self, qk::QVR_HITKIND_MELEE, WID_SWORD, 0.0f, dmg, n, qstr::sword_blade);
			// VR_SmallGib_TestBlows(m, self, QVR_HITKIND_MELEE, WID_FIST, FALSE, 25, n, "a strong punch");
			qc::VR_SmallGib_TestBlows (Ent (m), G->self, qk::QVR_HITKIND_MELEE, 0.0f, 0.0f, 25.0f, n, qstr::a_strong_punch);
		}
		else if (xCase == 6.0f)
		{
			G->vr_sgib_test_a = G->vr_sgib_made;
			G->vr_sgib_test_b = 0.0f;
			qc::VR_SmallGib_TestGoreMark ();
			if (E (m)->vr_corpse == 2.0f)
			{
				// (a corpse stays dead: a ragdoll stays one)
				Ent (m).set (&qfields::vr_corpse_hp, 100000.0f);
			}
			else
			{
				Ent (m).set (&qfields::health, qbi::max_ (E (m)->health, 100000.0f));
			}
		}
		else if (xCase == 7.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
			glm::vec3 at = E (G->self)->origin + (G->v_forward * 48.0f);
			G->vr_sgib_test_a = G->vr_sgib_made;
			int oself = G->self.ofs ();
			G->self = Ent (bi::spawn ().ofs ());
			bi::setorigin (G->self, at);
			qc::ThrowGib (game::self (), qstr::progs_gib2_mdl, -10.0f);
			// (the spawned thing itself made a head)
			qc::ThrowHead (game::self (), qstr::progs_h_ogre_mdl, -10.0f);
			G->vr_sgib_test_g = G->self;
			G->self = Ent (oself);
		}
		else if (xCase == 8.0f)
		{
			bi::cvar_set (qstr::vr_smallgibs_max, qstr::n10);
			// the first one's serial
			G->vr_sgib_test_a = G->vr_sgib_serial + 1.0f;
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
			k = 0.0f;
			while (frame.turn () && (k < 15.0f))
			{
				glm::vec3 v0 = E (G->self)->origin + (G->v_forward * 64.0f);
				qc::VR_SmallGib_Spawn ((v0 + (G->v_right * ((k * 4.0f) - 28.0f))) + glm::vec3 (0.0f, 0.0f, 8.0f),
				                       glm::vec3 (0.0f, 0.0f, 0.0f),
				                       G->world);
				k = k + 1.0f;
			}
			float lowest = 0.0f;
			float firstFive = 0.0f;
			float s = 0.0f;
			while (frame.turn () && (s < 256.0f))
			{
				if (qc::VR_SmallGib_SlotLive (s) != 0.0f)
				{
					t0 = !lowest;
					if (!QI (t0))
					{
						t4 = game::at (G->vr_sgib_ringid, s) < lowest;
					}
					if (t0 || t4)
					{
						lowest = game::at (G->vr_sgib_ringid, s);
					}
					float t95 = game::at (G->vr_sgib_ringid, s);
					if (t95 < (G->vr_sgib_test_a + 5.0f))
					{
						firstFive = firstFive + 1.0f;
					}
				}
				s = s + 1.0f;
			}
			float t96 = qc::VR_SmallGib_Count ();
			bi::bprint (bi::sprintf (qstr::sgibtest_cap_made_15_at_most, t96, lowest, G->vr_sgib_test_a, firstFive));
			bi::cvar_set (qstr::vr_smallgibs_max, qstr::n40);
			G->vr_sgib_test = 0.0f;
		}
		else if (xCase == 9.0f)
		{
			bi::cvar_set (qstr::vr_smallgibs_time, qstr::n1);
			// entity g = VR_SmallGib_Spawn(VRGetHandPos(cVR_OffHand), '0 0 0', world);
			int g_ = qc::VR_SmallGib_Spawn ((E (G->self)->handpos * 0.0f) + (E (G->self)->offhandpos * 1.0f),
			                                glm::vec3 (0.0f, 0.0f, 0.0f),
			                                G->world)
			             .ofs ();
			G->vr_sgib_test_g = Ent (g_);
			G->vr_sgib_test_id = E (g_)->vr_sgib_id;
			if ((g_ != G->world.ofs ()) && qc::VRIsHandEmpty (G->self, qk::cVR_OffHand))
			{
				qc::VR_Carry_Start (G->self, qk::cVR_OffHand, Ent (g_));
			}
			bi::bprint (
			    bi::sprintf (qstr::sgibtest_held_d_in_the_off, E (g_)->vr_sgib_id, float (E (g_)->carry_player == G->self)));
		}
		else if (xCase == 12.0f)
		{
			float bestFrac = 2.0f;
			glm::vec3 wallDir = glm::vec3 (0.0f, 0.0f, 0.0f);
			glm::vec3 eye = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
			float yaw = 0.0f;
			while (frame.turn () && (yaw < 360.0f))
			{
				bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
				bi::traceline (eye, eye + (G->v_forward * 400.0f), 1.0f, G->self);
				if ((G->trace_fraction < bestFrac) && (!G->trace_startsolid))
				{
					bestFrac = G->trace_fraction;
					wallDir = G->v_forward;
				}
				yaw = yaw + 90.0f;
			}
			if (bestFrac >= 1.0f)
			{
				bi::bprint (qstr::sgibtest_no_wall_within_400_units);
				G->vr_sgib_test = 0.0f;
				return;
			}
			bi::cvar_set (qstr::vr_gore_stick_thrown, qstr::n1);
			glm::vec3 wall = eye + (wallDir * (400.0f * bestFrac));
			bi::makevectors (bi::vectoangles (wallDir));
			float w = 0.0f;
			while (frame.turn () && (w < 3.0f))
			{
				glm::vec3 from_77550 = (wall - (wallDir * 48.0f)) + (G->v_right * ((w * 24.0f) - 24.0f));
				if (w == 1.0f)
				{
					bi::cvar_set (qstr::vr_smallgibs_grace, qstr::n0);
					tg = qc::VR_SmallGib_Spawn (from_77550, wallDir * 220.0f, G->world).ofs ();
					bi::cvar_set (qstr::vr_smallgibs_grace, qstr::n0_15);
				}
				else
				{
					tg = bi::spawn ().ofs ();
					bi::setmodel (Ent (tg), qstr::progs_gib1_mdl);
					bi::setorigin (Ent (tg), from_77550);
					Ent (tg).set (&qfields::think, game::Fn (fnum::SUB_Remove));
					Ent (tg).set (&qfields::nextthink, G->time + 30.0f);
					qc::VR_MakeGibGrabbable (Ent (tg));
					qc::VR_Gib_MakeDestroyable (Ent (tg), 1.0f);
					Ent (tg).set (&qfields::vr_gib_armtime, G->time);
					Ent (tg).set (&qfields::vr_rigid, 1.0f);
					Ent (tg).set (&qfields::velocity, wallDir * (w == 0.0f ? 220.0f : 400.0f));
				}
				Ent (tg).set (&qfields::movetype, qk::MOVETYPE_TOSS);
				qc::VR_Gib_Released (Ent (tg), qbi::vlen (E (tg)->velocity), qk::cVR_MainHand);
				if (w == 0.0f)
				{
					G->vr_sgib_test_g = Ent (tg);
				}
				else if (w == 1.0f)
				{
					G->vr_sgib_test_m = Ent (tg);
				}
				else
				{
					G->vr_sgib_test_e = Ent (tg);
				}
				w = w + 1.0f;
			}
			G->vr_sgib_test_t = G->time;
		}
		else if (xCase == 11.0f)
		{
			float cnt = 0.0f;
			float rigid = 0.0f;
			float asleep = 0.0f;
			float stuck = 0.0f;
			float held = 0.0f;
			float brains = 0.0f;
			float sz = 0.0f;
			float szMin = 1000.0f;
			float szMax = 0.0f;
			float last = 0.0f;
			float r = 0.0f;
			while (frame.turn () && (r < 256.0f))
			{
				if (qc::VR_SmallGib_SlotLive (r) != 0.0f)
				{
					int q = game::at (G->vr_sgib_ring, r);
					glm::vec3 qd = E (q)->absmax - E (q)->absmin;
					float qs = qbi::max_ (qd.x, qbi::max_ (qd.y, qd.z));
					cnt = cnt + 1.0f;
					last = r;
					sz = sz + qs;
					szMin = qbi::min_ (szMin, qs);
					szMax = qbi::max_ (szMax, qs);
					rigid = rigid + (E (q)->vr_rigid != 0.0f);
					asleep = asleep + ((float)((int)E (q)->flags & (int)qk::FL_ONGROUND) != 0.0f);
					stuck = stuck + (E (q)->vr_gib_stuck != 0.0f);
					held = held + (E (q)->carry_player != G->world);
					brains = brains + (E (q)->vr_sgib_brain != 0.0f);
				}
				r = r + 1.0f;
			}
			t0 = sz / qbi::max_ (1.0f, cnt);
			float t99 = qc::VR_SmallGib_RockSize ();
			bi::bprint (bi::sprintf (qstr::sgibtest_d_small_gibs_d_made, cnt, G->vr_sgib_made, szMin, szMax, t0, t99));
			bi::bprint (bi::sprintf (qstr::sgibtest_d_of_them_brain_chunks, brains, G->vr_sgib_brains_made));
			bi::bprint (
			    bi::sprintf (qstr::sgibtest_d_rigid_d_asleep_d,
			                 rigid,
			                 asleep,
			                 stuck,
			                 held,
			                 cnt > 0.0f
			                     ? bi::propvalue (Ent (QI (F (g::vr_sgib_ring + game::arrayIndex (last, 256)))), qstr::mass)
			                     : 0.0f));
			G->vr_sgib_test = 0.0f;
		}
		else if (xCase == 21.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
			float b0 = G->vr_sgib_brains_made;
			float bd = qbi::cvar_hget (G->cvarh_vr_smallgibs_test_dist);
			bd = bd > 0.0f ? bd : 40.0f;
			glm::vec3 v3 = (E (G->self)->origin + (G->v_forward * bd)) + glm::vec3 (0.0f, 0.0f, 6.0f);
			float t101 = qbi::floor (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_brains_pop)) + 0.5f);
			qc::VR_SmallGib_BurstOf (v3, glm::vec3 (0.0f, 0.0f, 0.0f), t101, 1.0f, G->world);
			bi::bprint (bi::sprintf (qstr::sgibtest_brain_chunks_ahead_d_head,
			                         G->vr_sgib_brains_made - b0,
			                         qbi::cvar_hget (G->cvarh_vr_smallgibs_brains_pop)));
			G->vr_sgib_test = 0.0f;
		}
		else if (xCase == 13.0f)
		{
			G->vr_sgib_test_a = 0.0f;
			if (qbi::cvar_hget (G->cvarh_vr_smallgibs_max) < 128.0f)
			{
				// (each step's lie about together)
				bi::cvar_set (qstr::vr_smallgibs_max, qstr::n128);
			}
			if (qbi::cvar_hget (G->cvarh_vr_smallgibs_test_hand) != 0.0f)
			{
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v, (E (m)->absmin + E (m)->absmax) * 0.5f));
				G->vr_sgib_test_t = G->time + 0.5f;
			}
		}
		else if (xCase == 10.0f)
		{
			// (still: its AI stopped)
			Ent (m).set (&qfields::think, game::Fn (fnum::SUB_Null));
			Ent (m).set (&qfields::nextthink, -1.0f);
			Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else if (xCase == 22.0f)
		{
			G->vr_gst_n = qbi::max_ (1.0f, n);
			G->vr_gst_k = 0.0f;
			float gc = 0.0f;
			while (frame.turn () && (gc < 54.0f))
			{
				game::ref (G->vr_gst_stuck, gc) = 0.0f;
				game::ref (G->vr_gst_burst, gc) = 0.0f;
				game::ref (G->vr_gst_speed, gc) = 0.0f;
				gc = gc + 1.0f;
			}
			qc::VR_SmallGib_StickRound (game::self (), 0.0f);
			G->vr_sgib_test_t = G->time;
		}
		else if (xCase == 25.0f)
		{
			qc::VR_SmallGib_TestImpact ();
			G->vr_sgib_test = 0.0f;
		}
		else if (xCase == 26.0f)
		{
			glm::vec3 feet_77576 = (E (G->self)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * E (G->self)->mins.z)) +
			                       glm::vec3 (0.0f, 0.0f, 4.0f);
			float uf = 0.0f;
			while (frame.turn () && (uf < 5.0f))
			{
				glm::vec3 ufd = (glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (uf * 72.0f)) +
				                (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (uf * 72.0f));
				qc::VR_SmallGib_SpawnAs (feet_77576 + (ufd * 6.0f), glm::vec3 (0.0f, 0.0f, 0.0f), G->world, float (uf >= 3.0f));
				uf = uf + 1.0f;
			}
			G->vr_sgib_test_step = 0.0f;
			G->vr_sgib_test_t = G->time;
		}
	}
	if (xCase == 14.0f)
	{
		float crowd = qbi::cvar_hget (G->cvarh_vr_smallgibs_test_crowd);
		crowd = crowd > 0.0f ? crowd : 24.0f;
		int p = G->self.ofs ();
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		glm::vec3 c = E (p)->origin + (G->v_forward * 160.0f);
		G->vr_sgib_test_e = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->vr_sgib_test_e, c);
		G->vr_sgib_test_a = G->vr_sgib_made;
		float i = 0.0f;
		while (frame.turn () && (i < (crowd * 1.5f)))
		{
			float ring = qbi::floor (i / 12.0f);
			float ang = ((i - (ring * 12.0f)) * 30.0f) + (ring * 15.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * ang);
			glm::vec3 at_77592 = c + (G->v_forward * (40.0f + (ring * 36.0f)));
			if ((i - (qbi::floor (i / 3.0f) * 3.0f)) == 2.0f)
			{
				G->self = Ent (bi::spawn ().ofs ());
				// (a box's origin is its corner)
				bi::setorigin (G->self, at_77592 - glm::vec3 (16.0f, 16.0f, 0.0f));
				qc::misc_explobox (game::self ());
			}
			else
			{
				int made = qc::VR_Test_Spawn (Ent (p), 0.0f, at_77592, -1.0f).ofs ();
				if (made)
				{
					QSETF (made, fld::angles_y, 276594, ang + 180.0f);
				}
			}
			G->self = Ent (p);
			i = i + 1.0f;
		}
	}
	if ((xCase <= 5.0f) || (xCase == 23.0f))
	{
		G->vr_sgib_test = 0.0f;
	}
}

// vr_smallgibs_test.qc:1193
float VR_SmallGib_TraceAge (float n)
{
	const FnFrame frame (fnum::VR_SmallGib_TraceAge);
	if (n < 1.0f)
	{
		return 0.0500000007f;
	}
	if (n < 2.0f)
	{
		return 0.100000001f;
	}
	if (n < 3.0f)
	{
		return 0.200000003f;
	}
	if (n < 4.0f)
	{
		return 0.300000012f;
	}
	if (n < 5.0f)
	{
		return 0.5f;
	}
	if (n < 6.0f)
	{
		return 1.0f;
	}
	if (n < 7.0f)
	{
		return 2.5f;
	}
	return 0.0f;
}

// vr_smallgibs_test.qc:1207
void VR_SmallGib_TraceFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TraceFrame);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_smallgibs_trace)))
	{
		return;
	}
	float i = 0.0f;
	while (frame.turn () && (i < 256.0f))
	{
		if (!QI (qc::VR_SmallGib_SlotLive (i)))
		{
		}
		else
		{
			int g_ = game::at (G->vr_sgib_ring, i);
			if (E (g_)->vr_sgib_tdone != 0.0f)
			{
			}
			else
			{
				float age = G->time - E (g_)->vr_sgib;
				float sp = qbi::vlen (E (g_)->velocity);
				if (sp > E (g_)->vr_sgib_tpeak)
				{
					Ent (g_).set (&qfields::vr_sgib_tpeak, sp);
					Ent (g_).set (&qfields::vr_sgib_tpeakt, age);
				}
				if ((age > 0.0f) && (sp > (E (g_)->vr_sgib_tlast + 25.0f)))
				{
					bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_speed_jump,
					                         E (g_)->vr_sgib_id,
					                         age,
					                         E (g_)->vr_sgib_tlast,
					                         sp,
					                         E (g_)->velocity,
					                         E (g_)->vr_rigid,
					                         float (E (g_)->carry_player != G->world)));
				}
				Ent (g_).set (&qfields::vr_sgib_tlast, sp);
				float at = qc::VR_SmallGib_TraceAge (E (g_)->vr_sgib_tstep);
				if ((at > 0.0f) && (age >= at))
				{
					QSETF (g_, fld::vr_sgib_tstep, 276690, E (g_)->vr_sgib_tstep + 1.0f);
					glm::vec3 d = E (g_)->origin - E (g_)->vr_sgib_org;
					if (at >= 2.5f)
					{
						Ent (g_).set (&qfields::vr_sgib_tdone, 1.0f);
						float t0 = qbi::vlen (d);
						float t90 = qbi::vlen (d - (glm::vec3 (0.0f, 0.0f, 1.0f) * d.z));
						bi::bprint (bi::sprintf (qstr::sgibtrace_g_done_lay_1f_units,
						                         E (g_)->vr_sgib_id,
						                         t0,
						                         t90,
						                         E (g_)->vr_sgib_tpeak,
						                         E (g_)->vr_sgib_tpeakt,
						                         E (g_)->vr_sgib_sit));
					}
					else
					{
						bi::bprint (
						    bi::sprintf (qstr::sgibtrace_g_2f_s_0f_u, E (g_)->vr_sgib_id, age, sp, qbi::vlen (d), E (g_)->vr_rigid));
					}
				}
			}
		}
		i = i + 1.0f;
	}
}

// vr_smallgibs_test.qc:1259
float VR_SmallGib_TestUnderfoot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestUnderfoot);
	glm::vec3 feet = self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->mins.z);
	float n = 0.0f;
	RadiusList inRange (feet, 40.0f);
	int g_ = inRange.next ();
	while (frame.turn () && g_)
	{
		glm::vec3 d = ((E (g_)->absmin + E (g_)->absmax) * 0.5f) - feet;
		if (E (g_)->vr_sgib && E (g_)->vr_sgib_id && (qbi::fabs (d.z) < 12.0f) &&
		    (qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3 (0.0f, 1.0f, 0.0f) * d.y)) < 20.0f))
		{
			n = n + 1.0f;
		}
		g_ = inRange.next ();
	}
	return n;
}

// vr_smallgibs_test.qc:1274
void VR_SmallGib_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestFrame);
	float t1;
	float t0, t2;
	qc::VR_SmallGib_TraceFrame ();
	float ask = qbi::cvar_hget (G->cvarh_vr_smallgibs_test);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	int oself = G->self.ofs ();
	G->self = Ent (p);
	if (ask != 0.0f)
	{
		bi::cvar_set (qstr::vr_smallgibs_test, qstr::n0);
		qc::VR_SmallGib_TestStart (ask);
	}
	else if (G->vr_sgib_test != 0.0f)
	{
		float t = G->time - G->vr_sgib_test_t;
		int m = G->vr_sgib_test_m.ofs ();
		int g_ = G->vr_sgib_test_g.ofs ();
		if (G->vr_sgib_test == 26.0f)
		{
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 1.0f))
			{
				G->vr_sgib_test_a = qc::VR_SmallGib_TestUnderfoot (game::self ());
				bi::setorigin (G->self, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
				game::self ().set (&qfields::flags,
				                   E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
				G->vr_sgib_test_step = 1.0f;
			}
			else if ((G->vr_sgib_test_step == 1.0f) && (t >= 2.0f))
			{
				G->vr_sgib_test_b = qc::VR_SmallGib_TestUnderfoot (game::self ());
				bi::setorigin (G->self, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
				game::self ().set (&qfields::flags,
				                   E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
				G->vr_sgib_test_step = 2.0f;
			}
			else if ((G->vr_sgib_test_step == 2.0f) && (t >= 3.5f))
			{
				t0 = qc::VR_SmallGib_TestUnderfoot (game::self ());
				t1 = qbi::cvar_hget (G->cvarh_vr_smallgibs_stomp);
				bi::bprint (bi::sprintf (qstr::sgibtest_underfoot_d_lying_under_you,
				                         G->vr_sgib_test_a,
				                         G->vr_sgib_test_b,
				                         t0,
				                         t1,
				                         qbi::cvar_hget (G->cvarh_vr_smallgibs_stomp_speed)));
				G->vr_sgib_test = 0.0f;
			}
		}
		else if (G->vr_sgib_test == 24.0f)
		{
			float k = G->vr_sgib_test_b - (qbi::floor (G->vr_sgib_test_b / 5.0f) * 5.0f);
			if ((m != G->world.ofs ()) && (G->vr_sgib_test_b < (G->vr_sgib_test_a * 5.0f)))
			{
				float ow = E (G->self)->weapon;
				glm::vec3 hm = (E (m)->absmin + E (m)->absmax) * 0.5f;
				int inf = G->self.ofs ();
				if (k == 4.0f)
				{
					inf = bi::spawn ().ofs ();
					Ent (inf).set (&qfields::classname, qstr::thrown_weapon);
					Ent (inf).set (&qfields::weapon, WID_AXE);
					bi::setorigin (Ent (inf), hm + (qbi::normalize (E (G->self)->origin - hm) * 16.0f));
					Ent (inf).set (&qfields::velocity, qbi::normalize (hm - E (G->self)->origin) * 600.0f);
					qc::VR_Hit_Begin (qk::QVR_HITKIND_NONE, -1.0f, hm, qbi::normalize (hm - E (G->self)->origin));
				}
				else
				{
					game::self ().set (&qfields::weapon,
					                   k == 0.0f ? WID_SWORD : (k == 1.0f ? WID_AXE : (k == 2.0f ? WID_CROWBAR : WID_FIST)));
					qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, hm, qbi::normalize (hm - E (G->self)->origin));
				}
				qc::T_Damage (Ent (m), Ent (inf), G->self, 20.0f);
				qc::VR_Hit_End ();
				game::self ().set (&qfields::weapon, ow);
				if (inf != G->self.ofs ())
				{
					bi::remove (Ent (inf));
				}
				if (E (m)->vr_corpse == 2.0f)
				{
					Ent (m).set (&qfields::vr_corpse_hp, qbi::max_ (E (m)->vr_corpse_hp, 1000.0f));
				}
				else
				{
					Ent (m).set (&qfields::health, qbi::max_ (E (m)->health, 1000.0f));
				}
				G->vr_sgib_test_b = G->vr_sgib_test_b + 1.0f;
			}
			else
			{
				bi::bprint (bi::sprintf (qstr::sgibtest_melee_streams_d_blows_struck, G->vr_sgib_test_b));
				bi::localcmd (qstr::vr_gore_streams_info_nl);
				G->vr_sgib_test = 0.0f;
			}
		}
		else if (G->vr_sgib_test == 6.0f)
		{
			if (t < 1.0f)
			{
				float oldWeapon = E (G->self)->weapon;
				game::self ().set (&qfields::weapon, WID_CHAINSAW);
				glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
				qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, mid, qbi::normalize (mid - E (G->self)->origin));
				// (a chainsaw's tick: VR_Chainsaw_Cut)
				G->vr_dmg_dealonly = 1.0f;
				qc::T_Damage (Ent (m), G->self, G->self, qbi::cvar_hget (G->cvarh_vr_chainsaw_damage) * G->frametime);
				qc::VR_Hit_End ();
				game::self ().set (&qfields::weapon, oldWeapon);
				G->vr_sgib_test_b = G->vr_sgib_test_b + 1.0f;
			}
			else
			{
				t0 = G->vr_sgib_made - G->vr_sgib_test_a;
				float t90 = qbi::cvar_hget (G->cvarh_vr_smallgibs_saw_interval);
				bi::bprint (bi::sprintf (qstr::sgibtest_chainsaw_on_s_corpse_d,
				                         E (m)->classname.bits (),
				                         E (m)->vr_corpse,
				                         G->vr_sgib_test_b,
				                         t,
				                         t0,
				                         t90));
				qc::VR_SmallGib_TestGorePrint (qstr::chainsaw);
				G->vr_sgib_test = 0.0f;
			}
		}
		else if (G->vr_sgib_test == 14.0f)
		{
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 1.0f))
			{
				glm::vec3 c = E (G->vr_sgib_test_e)->origin;
				float blasts = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_test_blasts));
				float i = 0.0f;
				while (frame.turn () && (i < blasts))
				{
					bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * ((i * 360.0f) / blasts));
					bi::setorigin (G->vr_sgib_test_e, c + (G->v_forward * (i > 0.0f ? 64.0f : 0.0f)));
					qc::T_RadiusDamage (G->vr_sgib_test_e, G->world, 250.0f, G->world);
					qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
					qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
					qc::WriteVec3 (to::everyoneLossy (), E (G->vr_sgib_test_e)->origin);
					i = i + 1.0f;
				}
				bi::setorigin (G->vr_sgib_test_e, c);
				G->vr_sgib_test_step = 1.0f;
			}
			else
			{
				t1 = t >= 4.0f;
				if ((G->vr_sgib_test_step == 1.0f) && t1)
				{
					float standing = 0.0f;
					float boxes = 0.0f;
					int e = bi::nextent (G->world).ofs ();
					while (frame.turn () && e)
					{
						t0 = QCPP_SEQ (E (e)->classname, qstr::monster_army);
						if (QI (t0))
						{
							t1 = E (e)->health > 0.0f;
						}
						if (t0 && t1)
						{
							standing = standing + 1.0f;
						}
						if (QCPP_SEQ (E (e)->classname, qstr::explo_box))
						{
							boxes = boxes + 1.0f;
						}
						e = bi::nextent (Ent (e)).ofs ();
					}
					bi::bprint (bi::sprintf (qstr::sgibtest_crowd_d_grunts_standing_d,
					                         standing,
					                         boxes,
					                         G->vr_sgib_made - G->vr_sgib_test_a));
					bi::remove (G->vr_sgib_test_e);
					G->vr_sgib_test = 0.0f;
				}
			}
		}
		else if (G->vr_sgib_test == 7.0f)
		{
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 0.400000006f))
			{
				G->vr_sgib_test_a = G->vr_sgib_made;
				G->vr_sgib_test_b = G->vr_sgib_brains_made;
				RadiusList inRange (E (g_)->origin, 400.0f);
				int e_77527 = inRange.next ();
				float burst = 0.0f;
				while (frame.turn () && e_77527)
				{
					if (E (e_77527)->vr_gib && !E (e_77527)->vr_sgib &&
					    (E (e_77527)->th_die == game::Fn (fnum::VR_Gib_Die)))
					{
						qc::T_Damage (Ent (e_77527), G->self, G->self, 100.0f);
						burst = burst + 1.0f;
					}
					e_77527 = inRange.next ();
				}
				t0 = G->vr_sgib_made - G->vr_sgib_test_a;
				float t91 = qbi::cvar_hget (G->cvarh_vr_smallgibs_burst);
				t1 = G->vr_sgib_brains_made - G->vr_sgib_test_b;
				t2 = t91;
				float t3 = qbi::cvar_hget (G->cvarh_vr_smallgibs_brains_burst);
				bi::bprint (bi::sprintf (qstr::sgibtest_burst_d_large_gibs_and,
				                         burst,
				                         t0,
				                         t2,
				                         t1,
				                         t3,
				                         qbi::cvar_hget (G->cvarh_vr_smallgibs_brains)));
				G->vr_sgib_test = 0.0f;
			}
		}
		else if (G->vr_sgib_test == 9.0f)
		{
			float live = (g_ != G->world.ofs ()) && (E (g_)->vr_sgib_id == G->vr_sgib_test_id);
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 2.9000001f))
			{
				t0 = (live != 0.0f) && (E (g_)->carry_player != G->world);
				bi::bprint (bi::sprintf (qstr::sgibtest_held_after_1f_s_small, t, live, float (live && t0), E (g_)->alpha));
				G->vr_sgib_test_step = 1.0f;
				G->vr_sgib_test_a = 0.0f;
				G->vr_sgib_test_b = 0.0f;
			}
			else if (G->vr_sgib_test_step == 1.0f)
			{
				if ((!G->vr_sgib_test_a) && live && (E (g_)->carry_player == G->world))
				{
					// let go
					G->vr_sgib_test_a = t;
				}
				if ((G->vr_sgib_test_a && (!G->vr_sgib_test_b)) && live &&
				    (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND))
				{
					// landed
					G->vr_sgib_test_b = t;
				}
				if ((!live) || (t > 20.0f))
				{
					bi::bprint (bi::sprintf (qstr::sgibtest_held_let_go_at_2f,
					                         G->vr_sgib_test_a,
					                         G->vr_sgib_test_b,
					                         t,
					                         t - G->vr_sgib_test_b));
					bi::cvar_set (qstr::vr_smallgibs_time, qstr::n20);
					G->vr_sgib_test = 0.0f;
				}
			}
		}
		else if (G->vr_sgib_test == 18.0f)
		{
			int tg = G->vr_sgib_test_g.ofs ();
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 1.0f) && (tg != G->world.ofs ()) && E (tg)->vr_gib)
			{
				G->vr_sgib_test_step = 1.0f;
				Ent (tg).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
				Ent (tg).set (&qfields::owner, G->world);
				Ent (tg).set (&qfields::vr_fling_hit, 0.0f);
				Ent (tg).set (&qfields::flags, E (tg)->flags - (float)((int)E (tg)->flags & (int)qk::FL_ONGROUND));
				Ent (tg).set (&qfields::vr_rigid, 1.0f);
				Ent (tg).set (&qfields::carry_letgo, G->self);
				Ent (tg).set (&qfields::carry_letgo_time, G->time);
				glm::vec3 at = (E (G->vr_sgib_test_m)->absmin + E (G->vr_sgib_test_m)->absmax) * 0.5f;
				glm::vec3 eye = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
				// (ahead of you, out of your box)
				eye = eye + (qbi::normalize (at - eye) * 32.0f);
				bi::setorigin (Ent (tg), eye - (0.5f * (E (tg)->mins + E (tg)->maxs)));
				Ent (tg).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
				Ent (tg).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				glm::vec3 v0 = qbi::normalize (at - eye);
				v0 = v0 * qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
				v0 = v0 * qc::VRMetersToUnits ();
				qc::VR_Carry_Throw (game::self (), Ent (tg), v0);
			}
			if (t >= 3.5f)
			{
				bi::bprint (bi::sprintf (qstr::sgibtest_a_gib_thrown_at_s,
				                         E (G->vr_sgib_test_m)->classname.bits (),
				                         1.0f,
				                         G->vr_sgib_test_a - E (G->vr_sgib_test_m)->health));
				G->vr_sgib_test = 0.0f;
			}
		}
		else if (G->vr_sgib_test == 20.0f)
		{
			if (t >= 3.0f)
			{
				bi::bprint (bi::sprintf (qstr::sgibtest_drop_over_you_you_lost,
				                         G->vr_sgib_test_a - E (G->self)->health,
				                         G->vr_fling_drophits,
				                         G->vr_fling_dropspared));
				G->vr_sgib_test = 0.0f;
			}
		}
		else
		{
			if ((G->vr_sgib_test == 16.0f) || (G->vr_sgib_test == 17.0f) || (G->vr_sgib_test == 19.0f))
			{
				// (19: its drops come with its death frames)
				if (t >= (G->vr_sgib_test == 19.0f ? 4.0f : 2.0f))
				{
					int ternary_77538 = G->vr_sgib_test == 16.0f
					                        ? qstr::a_blow.id ()
					                        : (G->vr_sgib_test == 17.0f ? qstr::shotgun_blasts.id ()
					                                                    : qstr::killed_not_gibbed.id ());
					t0 = G->vr_sgib_test_a - E (G->self)->health;
					float t93 = qc::VR_SmallGib_TestNearHealth (G->self, G->world);
					t1 = G->vr_sgib_test_b - t93;
					float t94 = qbi::cvar_hget (G->cvarh_vr_gib_spawn_harmless);
					bi::bprint (bi::sprintf (qstr::sgibtest_underfoot_s_you_lost_0f,
					                         ternary_77538,
					                         t0,
					                         t1,
					                         G->vr_fling_gibhits,
					                         G->vr_fling_gibspared,
					                         t94));
					t0 = qbi::cvar_hget (G->cvarh_vr_prop_drop_grace);
					t1 = qbi::cvar_hget (G->cvarh_vr_prop_drop_falls_only);
					float t95 = qbi::cvar_hget (G->cvarh_vr_prop_drop_pass_inside);
					bi::bprint (bi::sprintf (qstr::sgibtest_underfoot_drops_flung_hits_on,
					                         G->vr_fling_drophits,
					                         G->vr_fling_dropspared,
					                         t0,
					                         t1,
					                         t95));
					G->vr_sgib_test = 0.0f;
				}
			}
			else if (G->vr_sgib_test == 22.0f)
			{
				qc::VR_SmallGib_StickFrame ();
			}
			else if (G->vr_sgib_test == 12.0f)
			{
				if (t >= 1.0f)
				{
					int g1 = G->vr_sgib_test_g.ofs ();
					int g2 = G->vr_sgib_test_m.ofs ();
					int g3 = G->vr_sgib_test_e.ofs ();
					bi::bprint (bi::sprintf (qstr::sgibtest_thrown_into_a_wall_a,
					                         float (E (g1)->vr_gib_stuck != 0.0f),
					                         float (!E (g1)->vr_gib),
					                         float (E (g2)->vr_gib_stuck != 0.0f)));
					float t96 = qbi::cvar_hget (G->cvarh_vr_gib_splat_speed);
					bi::bprint (bi::sprintf (qstr::sgibtest_thrown_into_a_wall_a_2,
					                         t96,
					                         float (E (g3)->vr_gib_stuck != 0.0f),
					                         float (!E (g3)->vr_gib)));
					bi::cvar_set (qstr::vr_gore_stick_thrown, qstr::n0_5);
					G->vr_sgib_test = 0.0f;
				}
			}
			else if (G->vr_sgib_test == 13.0f)
			{
				int pg = bi::find (G->world, fld::classname, qstr::vr_smallgib).ofs ();
				while (frame.turn () && pg)
				{
					glm::vec3 pv = E (pg)->velocity;
					pv.z = 0.0f;
					t0 = E (pg)->vr_sgib_id;
					t1 = (t0 != 0.0f) && ((G->time - E (pg)->vr_sgib_born) < 1.0f);
					if (t0 && t1 && (E (pg)->carry_player == G->world) && (qbi::vlen (pv) > E (pg)->vr_sgib_peak))
					{
						Ent (pg).set (&qfields::vr_sgib_peak, qbi::vlen (pv));
						Ent (pg).set (&qfields::vr_sgib_peakt, G->time - E (pg)->vr_sgib_born);
					}
					pg = bi::find (Ent (pg), fld::classname, qstr::vr_smallgib).ofs ();
				}
				if (t < 0.0f)
				{
				}
				else if (!QI (G->vr_sgib_test_a))
				{
					qc::VR_SmallGib_TestSpeedLaunch (Ent (m), G->vr_sgib_test_step + 1.0f);
					G->vr_sgib_test_a = 1.0f;
					G->vr_sgib_test_t = G->time;
				}
				else if (t >= 2.5f)
				{
					qc::VR_SmallGib_TestSpeedLanded (Ent (m), G->vr_sgib_test_step + 1.0f);
					G->vr_sgib_test_a = 0.0f;
					G->vr_sgib_test_step = G->vr_sgib_test_step + 1.0f;
					if (G->vr_sgib_test_step >= 9.0f)
					{
						G->vr_sgib_test = 0.0f;
					}
				}
			}
			else if (G->vr_sgib_test == 10.0f)
			{
				if ((G->vr_sgib_test_step == 0.0f) || (G->vr_sgib_test_step == 2.0f))
				{
					if (G->vr_sgib_test_step == 2.0f)
					{
						bi::cvar_set (qstr::vr_smallgibs_grace, qstr::n0);
					}
					glm::vec3 mid2 = (E (m)->absmin + E (m)->absmax) * 0.5f;
					glm::vec3 out = qbi::normalize (E (G->self)->origin - E (m)->origin);
					out.z = 0.0f;
					g_ = qc::VR_SmallGib_Spawn (mid2 - (out * (E (m)->maxs.x + 6.0f)),
					                            (out * 300.0f) + glm::vec3 (0.0f, 0.0f, 60.0f),
					                            Ent (m))
					         .ofs ();
					G->vr_sgib_test_g = Ent (g_);
					G->vr_sgib_test_id = E (g_)->vr_sgib_id;
					G->vr_sgib_test_t = G->time;
					G->vr_sgib_test_a = 0.0f;
					G->vr_sgib_test_b = 0.0f;
					G->vr_sgib_test_step = G->vr_sgib_test_step + 1.0f;
				}
				else if ((t >= 0.0500000007f) && (t < 0.0700000003f))
				{
					G->vr_sgib_test_b = E (g_)->owner.ofs () == m;
				}
				else if (t >= 0.300000012f)
				{
					glm::vec3 o = ((E (g_)->absmin + E (g_)->absmax) * 0.5f) - ((E (m)->absmin + E (m)->absmax) * 0.5f);
					glm::vec3 way = qbi::normalize (E (G->self)->origin - E (m)->origin);
					way.z = 0.0f;
					t0 = qbi::cvar_hget (G->cvarh_vr_smallgibs_grace);
					t2 = qbi::fabs (qdot (o, way));
					int ternary_77559 = qdot (o, way) > 0.0f ? qstr::in_front_of.id () : qstr::behind.id ();
					bi::bprint (bi::sprintf (qstr::sgibtest_grace_2f_from_behind_it,
					                         t0,
					                         G->vr_sgib_test_b,
					                         t2,
					                         ternary_77559,
					                         qbi::fabs (qdot (E (g_)->velocity, way)),
					                         qdot (E (g_)->velocity, way) > 0.0f ? qstr::on.id () : qstr::back.id ()));
					G->vr_sgib_test_step = G->vr_sgib_test_step + 1.0f;
					if (G->vr_sgib_test_step >= 4.0f)
					{
						bi::cvar_set (qstr::vr_smallgibs_grace, qstr::n0_15);
						G->vr_sgib_test = 0.0f;
					}
				}
			}
		}
	}
	G->self = Ent (oself);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
