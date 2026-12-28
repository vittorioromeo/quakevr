// vr_playerplates_test.cpp -- the game code of QuakeC's vr_playerplates_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_mg3.h"
#include "gview/vr_playerplates_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS
	#include "../vr/vr_view_probes.hpp"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
constexpr int invincible_finished = 477;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PPT_To = 4199;
constexpr int VR_PPT_Client = 4200;
constexpr int VR_PPT_Set = 4201;
constexpr int VR_PPT_CleanDebris = 4202;
constexpr int VR_PPT_Hit = 4203;
constexpr int VR_PPT_Counts = 4204;
constexpr int VR_PPT_Hits = 4205;
constexpr int VR_PPT_Absorb = 4206;
constexpr int VR_PPT_Pick = 4207;
constexpr int VR_PPT_Crooked = 4209;
constexpr int VR_PPT_Shots = 4210;
constexpr int VR_PPT_LookClean = 4211;
constexpr int VR_PPT_Halves = 4212;
constexpr int VR_PPT_LookWearer = 4213;
constexpr int VR_PPT_Look = 4214;
constexpr int VR_PPT_Live = 4215;
constexpr int VR_PP_TestFrame = 4216;
constexpr int VR_Test_Check = 543;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_damaged_red_yellow_and_green {59532}; // "a damaged red, yellow and green lose pieces at the same pace"
constexpr game::StrImm a_hit_from_above_the_helmet {59541}; // "a hit from above: the helmet, no debris round your eyes (..."
constexpr game::StrImm a_hit_from_the_left_one {59533}; // "a hit from the left: one piece, on the left (piece %g, ar..."
constexpr game::StrImm a_hit_from_the_right_one {59540}; // "a hit from the right: one piece, on the right (piece %g)"
constexpr game::StrImm a_morph_begun {59554}; // "... a morph begun"
constexpr game::StrImm a_piece_coming_in_not_drawn {59555}; // "... a piece coming in not drawn whole meanwhile"
constexpr game::StrImm a_pulse_in_the_hands {59535}; // "... a pulse in the hands"
constexpr game::StrImm a_shard_armour_g_the_one {59552}; // "a shard (armour %g): the one piece it restores morphing i..."
constexpr game::StrImm after_the_save_the_pieces_are {59611}; // "after the save the pieces are others (%g)"
constexpr game::StrImm an_upgrade_every_piece_in_red {59553}; // "an upgrade: every piece in red morphing in, the old green..."
constexpr game::StrImm and_as_the_old_rule_has {59560}; // "... and as the old rule has it (off by %g, %g)"
constexpr game::StrImm and_gone_last_mask_g_last {59543}; // "... and gone last (mask %g, last piece %g)"
constexpr game::StrImm damage_absorbed_the_same_with_the {59559}; // "damage absorbed the same with the plates on and off (%g, %g)"
constexpr game::StrImm drawn_g {59621}; // "drawn (%g)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flat_screen {59562}; // "flat-screen"
constexpr game::StrImm from_outside_the_helmet_with_the {59565}; // "from outside: the helmet with the head (drawn %g)"
constexpr game::StrImm from_the_eyes_s_the_helmet {59561}; // "from the eyes (%s): the helmet worn, not drawn (drawn %g)"
constexpr game::StrImm hit_down_to_nothing_the_cuirass {59542}; // "hit down to nothing: the cuirass on while any armour's left"
constexpr game::StrImm item_armor_shard {53901}; // "item_armor_shard"
constexpr game::StrImm its_crack {59534}; // "... its crack"
constexpr game::StrImm its_debris_g_g {59536}; // "... its debris (%g, %g)"
constexpr game::StrImm its_progress_climbing {59557}; // "... its progress climbing"
constexpr game::StrImm load_pp_test_wait_vr_pp {59612}; // "load pp_test; wait; vr_pp_test 21\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm new_armour_every_piece_morphing_in {59551}; // "new armour: every piece morphing in, none popped in (comi..."
constexpr game::StrImm no_morph_for_it_begun_g {59620}; // "no morph for it (begun %g, was %g; coming %g)"
constexpr game::StrImm nothing_drawn_with_the_head {59563}; // "... nothing drawn with the head"
constexpr game::StrImm over_time_not_a_frame_g {59556}; // "... over time, not a frame: %g frames, %g s (of %g), prog..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pp {59547}; // "pp"
constexpr game::StrImm pp_armour_g_debug_tests_nl {59616}; // "pp: armour %g (Debug > Tests)\n"
constexpr game::StrImm pplevel {59613}; // "pplevel"
constexpr game::StrImm pplevel_leaving_with_mask_g_armour {59614}; // "pplevel: leaving with mask %g, armour %g\n"
constexpr game::StrImm ppsave {59608}; // "ppsave"
constexpr game::StrImm ppsave_saving_mask_g_armour_g {59609}; // "ppsave: saving mask %g, armour %g\n"
constexpr game::StrImm ppshot_done_nl {59571}; // "ppshot: done\n"
constexpr game::StrImm ppshot_fail_timed_out_the_corpse {59596}; // "ppshot: FAIL timed out: the corpse's monster never took d..."
constexpr game::StrImm ppshot_fail_timed_out_the_corpse_2 {59597}; // "ppshot: FAIL timed out: the corpse never settled\n"
constexpr game::StrImm ppshot_g_drawn_g_coming_g {59570}; // "ppshot: %g: drawn %g, coming %g, eyes %g, head %g\n"
constexpr game::StrImm ppshot_halves_of_s_g_made {59587}; // "ppshot: halves of %s: %g made\n"
constexpr game::StrImm ppshot_split_g_g_plates_split {59599}; // "ppshot: split %g: %g plates split so far, %g debris made\n"
constexpr game::StrImm pptest {59606}; // "pptest"
constexpr game::StrImm pptest_god_mode_g_and_the {59607}; // "pptest: god mode (%g) and the Pentagram (%g s) off for th..."
constexpr game::StrImm progs_vrbody_mdl {57956}; // "progs/vrbody.mdl"
constexpr game::StrImm progs_vrenforcer_mdl {57901}; // "progs/vrenforcer.mdl"
constexpr game::StrImm progs_vrgrunt_mdl {57967}; // "progs/vrgrunt.mdl"
constexpr game::StrImm progs_vrhknight_mdl {57945}; // "progs/vrhknight.mdl"
constexpr game::StrImm progs_vrknight_mdl {57934}; // "progs/vrknight.mdl"
constexpr game::StrImm scratch1 {51103}; // "scratch1"
constexpr game::StrImm scratch2 {51104}; // "scratch2"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm the_client_has_the_word_colour {59549}; // "the client has the word (colour %g, pieces %g)"
constexpr game::StrImm the_client_told_g {59619}; // "the client told (%g)"
constexpr game::StrImm the_colour_kept_g {59618}; // "the colour kept (%g)"
constexpr game::StrImm the_plates_model_is_made_on {59548}; // "the plates' model is made on the body (%g bones)"
constexpr game::StrImm the_very_pieces_kept_g_was {59617}; // "the very pieces kept (%g, was %g; armour %g)"
constexpr game::StrImm then_settled_g_want_g {59558}; // "... then settled (%g, want %g)"
constexpr game::StrImm tier_g_at_0_none_mask {59530}; // "tier %g at 0: none (mask %g)"
constexpr game::StrImm tier_g_at_1_the_torso {59529}; // "tier %g at 1: the torso only (mask %g)"
constexpr game::StrImm tier_g_at_g_every_piece {59525}; // "tier %g at %g: every piece (mask %g, colour %g)"
constexpr game::StrImm tier_g_at_half_5_pieces {59526}; // "tier %g at half: 5 pieces (%g)"
constexpr game::StrImm tier_g_at_half_the_cuirass {59527}; // "tier %g at half: the cuirass on"
constexpr game::StrImm tier_g_the_count_follows_the {59528}; // "tier %g: the count follows the armour down, the cuirass s..."
constexpr game::StrImm timed_out_in_state_g {58939}; // "timed out in state %g"
constexpr game::StrImm vr {57421}; // "VR"
constexpr game::StrImm vr_agarmor_bend_0_01_vr {59589}; // "vr_agarmor_bend 0.01; vr_eyeshot 1\n"
constexpr game::StrImm vr_agarmor_bend_0_nl {59586}; // "vr_agarmor_bend 0\n"
constexpr game::StrImm vr_agarmor_bend_100_vr_eyeshot {59588}; // "vr_agarmor_bend 100; vr_eyeshot 1\n"
constexpr game::StrImm vr_agarmor_headcam_4_26_0 {59600}; // "vr_agarmor_headcam 4 26 0 17\n"
constexpr game::StrImm vr_agarmor_headcam_g_30_0 {59601}; // "vr_agarmor_headcam %g 30 0 0 %g\n"
constexpr game::StrImm vr_agarmor_pop_report_nl {59605}; // "vr_agarmor_pop_report\n"
constexpr game::StrImm vr_agarmor_pop_sample_nl {59604}; // "vr_agarmor_pop_sample\n"
constexpr game::StrImm vr_agarmor_split {51209}; // "vr_agarmor_split"
constexpr game::StrImm vr_ar_debris {57979}; // "vr_ar_debris"
constexpr game::StrImm vr_body_build_g_vr_mock {59595}; // "vr_body_build %g; vr_mock_camera 0.9 0.95 -1.1 0 140\n"
constexpr game::StrImm vr_mock_camera_0_0_8 {59577}; // "vr_mock_camera 0 0.8 -1.8 0 180\n"
constexpr game::StrImm vr_mock_camera_0_0_8_2 {59580}; // "vr_mock_camera 0 0.8 -1.3 0 180\n"
constexpr game::StrImm vr_mock_camera_0_0_8_3 {59582}; // "vr_mock_camera 0 0.8 -1.3 0 0\n"
constexpr game::StrImm vr_mock_camera_0_0_95 {59573}; // "vr_mock_camera 0 0.95 -1.95 0 180\n"
constexpr game::StrImm vr_mock_camera_0_0_95_2 {59574}; // "vr_mock_camera 0 0.95 -0.9 0 0\n"
constexpr game::StrImm vr_mock_camera_0_0_95_3 {59594}; // "vr_mock_camera 0 0.95 -1.45 0 0\n"
constexpr game::StrImm vr_mock_camera_0_1_0 {59568}; // "vr_mock_camera 0 1.0 -1.7 0 180\n"
constexpr game::StrImm vr_mock_camera_0_1_0_2 {59569}; // "vr_mock_camera 0 1.0 1.7 0 0\n"
constexpr game::StrImm vr_mock_camera_0_1_0_3 {59585}; // "vr_mock_camera 0 1.0 -2.0 35 0\n"
constexpr game::StrImm vr_mock_camera_0_1_0_4 {59591}; // "vr_mock_camera 0.1 0.7 -1.85 8 0\n"
constexpr game::StrImm vr_mock_camera_0_1_3 {59564}; // "vr_mock_camera 0 1.3 -1.8 0 180\n"
constexpr game::StrImm vr_mock_camera_0_1_3_2 {59593}; // "vr_mock_camera 0 1.3 -1.2 8 0\n"
constexpr game::StrImm vr_mock_camera_0_2_0 {59584}; // "vr_mock_camera 0.2 0.4 -1.75 0 0\n"
constexpr game::StrImm vr_mock_camera_0_3_0 {59583}; // "vr_mock_camera 0.3 0.95 -1.85 0 0\n"
constexpr game::StrImm vr_mock_camera_0_6_0 {59592}; // "vr_mock_camera 0.6 0.9 -2.3 35 30\n"
constexpr game::StrImm vr_mock_camera_0_8_0 {59581}; // "vr_mock_camera 0.8 0.5 -0.5 0 110\n"
constexpr game::StrImm vr_mock_camera_1_8_0 {59578}; // "vr_mock_camera 1.8 0.8 0 0 90\n"
constexpr game::StrImm vr_mock_camera_2_0_0 {59579}; // "vr_mock_camera 2.0 0.95 -3.3 0 90\n"
constexpr game::StrImm vr_mock_camera_nl {59566}; // "vr_mock_camera\n"
constexpr game::StrImm vr_mock_camera_vr_agarmor_bend {59602}; // "vr_mock_camera; vr_agarmor_bend 0; vr_agarmor_headcam 0; ..."
constexpr game::StrImm vr_mock_hand_main_0_18 {59576}; // "vr_mock_hand main 0.18 1.0 -0.25 0 0 0;vr_mock_hand off -..."
constexpr game::StrImm vr_mock_look_55_0_nl {59567}; // "vr_mock_look 55 0\n"
constexpr game::StrImm vr_player_plates {52793}; // "vr_player_plates"
constexpr game::StrImm vr_pp_test {52799}; // "vr_pp_test"
constexpr game::StrImm vr_ppt_half {59572}; // "vr_ppt_half"
constexpr game::StrImm vr_ppt_inflictor {59524}; // "vr_ppt_inflictor"
constexpr game::StrImm wait_wait_changelevel_e1m1_wait_vr {59615}; // "wait; wait; changelevel e1m1; wait; vr_pp_test 30\n"
constexpr game::StrImm wait_wait_save_pp_test_wait {59610}; // "wait; wait; save pp_test; wait; vr_pp_test 20\n"
constexpr game::StrImm where_it_was_g_from_you {59537}; // "... where it was (%g from you)"
constexpr game::StrImm your_plates {59538}; // "your plates"
constexpr game::StrImm your_plates_vr_agarmor_split_0 {59539}; // "your plates, vr_agarmor_split 0"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_playerplates_test.qc:30
void VR_PPT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_To);
	G->vr_ppt_s = s;
	G->vr_ppt_wait = frames;
	G->vr_ppt_t0 = G->time;
}

// vr_playerplates_test.qc:37
float VR_PPT_Client (Ent p, float what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Client);
	#ifdef QVR_DEDICATED
	(void)p;
	(void)what;
	return -1.0f;
	#else
	// return ragdollbone(p, [what, 0, 0], QVR_ARMOR_CLIENT);
	return qvr::viewprobes::playerPlates (NUM_FOR_EDICT (p.ed ()), static_cast<int> (what));
	#endif
}

// vr_playerplates_test.qc:43
void VR_PPT_Set (Ent p, float tier, float value)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Set);
	float ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	if (tier == 3.0f)
	{
		ternary = 0.800000012f;
	}
	else
	{
		if (tier == 2.0f)
		{
			ternary_77503 = 0.600000024f;
		}
		else
		{
			if (tier == 1.0f)
			{
				ternary_77504 = 0.300000012f;
			}
			else
			{
				ternary_77504 = 0.0f;
			}
			ternary_77503 = ternary_77504;
		}
		ternary = ternary_77503;
	}
	p.set (&qfields::armortype, ternary);
	p.set (&qfields::armorvalue, value);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem (p, qk::IID_ARMOR3);
	if (tier > 0.0f)
	{
		// VR_ItemUtil_EntAddItem(p, tier == 3 ? IID_ARMOR3 : tier == 2 ? IID_ARMOR2 : IID_ARMOR1);
		if (tier == 3.0f)
		{
			ternary_77505 = 3.0f;
		}
		else
		{
			if (tier == 2.0f)
			{
				ternary_77506 = qk::IID_ARMOR2;
			}
			else
			{
				ternary_77506 = qk::IID_ARMOR1;
			}
			ternary_77505 = ternary_77506;
		}
		qc::VR_ItemUtil_EntAddItem (p, ternary_77505);
	}
}

// vr_playerplates_test.qc:56
void VR_PPT_CleanDebris ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_CleanDebris);
	int e = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::find (Ent (e), fld::classname, qstr::vr_ar_debris).ofs ();
		bi::remove (Ent (e));
		e = next;
	}
}

// vr_playerplates_test.qc:67
void VR_PPT_Hit (Ent p, glm::vec3 at, float dmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Hit);
	int inf = bi::spawn ().ofs ();
	Ent (inf).set (&qfields::classname, qstr::vr_ppt_inflictor);
	bi::setorigin (Ent (inf), at);
	p.set (&qfields::health, 10000.0f);
	qc::T_Damage (p, Ent (inf), G->world, dmg);
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::remove (Ent (inf));
}

// vr_playerplates_test.qc:79
void VR_PPT_Counts (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Counts);
	float tier = 1.0f;
	while (frame.turn () && (tier <= 3.0f))
	{
		float most = 50.0f + (50.0f * tier);
		qc::VR_PPT_Set (p, tier, most);
		qc::VR_PP_Frame (p);
		float t0 = (E (p)->vr_pp_mask == 1023.0f) && (E (p)->vr_pp_type == tier);
		bi::sprintf (qstr::tier_g_at_g_every_piece, tier, most, E (p)->vr_pp_mask, E (p)->vr_pp_type);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PPT_Set (p, tier, most * 0.5f);
		qc::VR_PP_Frame (p);
		t0 = qc::VR_PP_CountOf (E (p)->vr_pp_mask) == 5.0f;
		F (OFS_RETURN) = qc::VR_PP_CountOf (E (p)->vr_pp_mask);
		bi::sprintf (qstr::tier_g_at_half_5_pieces, tier, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (float)((int)E (p)->vr_pp_mask & (int)1.0f) != 0.0f;
		bi::sprintf (qstr::tier_g_at_half_the_cuirass, tier);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float ok = 1.0f;
		float last = 11.0f;
		float v = most;
		while (frame.turn () && (v >= 1.0f))
		{
			qc::VR_PPT_Set (p, tier, v);
			qc::VR_PP_Frame (p);
			float n = qc::VR_PP_CountOf (E (p)->vr_pp_mask);
			if (n != qc::VR_PP_Count (tier, v) || !(float)((int)E (p)->vr_pp_mask & (int)1.0f) || (n > last))
			{
				ok = 0.0f;
			}
			last = n;
			v = v + -1.0f;
		}
		bi::sprintf (qstr::tier_g_the_count_follows_the, tier);
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		qc::VR_PPT_Set (p, tier, 1.0f);
		qc::VR_PP_Frame (p);
		t0 = E (p)->vr_pp_mask == 1.0f;
		bi::sprintf (qstr::tier_g_at_1_the_torso, tier, E (p)->vr_pp_mask);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PPT_Set (p, 0.0f, 0.0f);
		qc::VR_PP_Frame (p);
		t0 = (E (p)->vr_pp_mask == 0.0f) && (E (p)->vr_pp_type == 0.0f);
		bi::sprintf (qstr::tier_g_at_0_none_mask, tier, E (p)->vr_pp_mask);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		tier = tier + 1.0f;
	}
	float same = 1.0f;
	float pct = 0.0500000007f;
	while (frame.turn () && (pct < 1.00999999f))
	{
		float c1 = qc::VR_PP_Count (1.0f, 100.0f * pct);
		float c2 = qc::VR_PP_Count (2.0f, 150.0f * pct);
		float c3 = qc::VR_PP_Count (3.0f, 200.0f * pct);
		if ((c1 != c2) || (c2 != c3))
		{
			same = 0.0f;
		}
		pct = pct + 0.0500000007f;
	}
	qc::VR_Test_Check (same, qstr::a_damaged_red_yellow_and_green);
	qc::VR_PPT_CleanDebris ();
}

// vr_playerplates_test.qc:129
void VR_PPT_Hits (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Hits);
	float ternary_77513;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 left = (E (p)->origin + (G->v_up * 8.0f)) - (G->v_right * 400.0f);
	glm::vec3 right = (E (p)->origin + (G->v_up * 8.0f)) + (G->v_right * 400.0f);
	float cracks = G->vr_pp_cracks;
	float pulses = G->vr_pp_pulses;
	float made = G->vr_ar_debris_made;
	qc::VR_PPT_Set (p, 1.0f, 100.0f);
	qc::VR_PP_Frame (p);
	qc::VR_PPT_Hit (p, left, 30.0f);
	qc::VR_PP_Frame (p);
	float i = G->vr_pp_last_pop;
	// VR_Test_Check(VR_PP_CountOf(p.vr_pp_mask) == 9 && (i == 2 || i == 4 || i == 6 || i == 8), sprintf("a hit from the left: one piece, on the left (piece %g, armour
	float t0 = (qc::VR_PP_CountOf (E (p)->vr_pp_mask) == 9.0f) &&
	           ((i == 2.0f) || (i == 4.0f) || (i == 6.0f) || (i == 8.0f));
	bi::sprintf (qstr::a_hit_from_the_left_one, i, E (p)->armorvalue);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Check (float (G->vr_pp_cracks == (cracks + 1.0f)), qstr::its_crack);
	qc::VR_Test_Check (float (G->vr_pp_pulses > pulses), qstr::a_pulse_in_the_hands);
	float halves = qbi::cvar_hget (G->cvarh_vr_agarmor_split) != 0.0f ? 2.0f : 1.0f;
	t0 = G->vr_ar_debris_made == (made + halves);
	bi::sprintf (qstr::its_debris_g_g, G->vr_ar_debris_made - made, halves);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	int d = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	t0 = d != G->world.ofs () && qbi::vlen (E (d)->origin - E (p)->origin) < 80.0f;
	float t1 = d != G->world.ofs ();
	if (QI (t1))
	{
		t1 = qbi::vlen (E (d)->origin - E (p)->origin);
		ternary_77513 = t1;
	}
	else
	{
		ternary_77513 = -1.0f;
	}
	bi::sprintf (qstr::where_it_was_g_from_you, ternary_77513);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float split0 = qbi::cvar_hget (G->cvarh_vr_agarmor_split);
	bi::cvar_set (qstr::vr_agarmor_split, qstr::n1);
	qc::VR_PPT_Set (p, 2.0f, 150.0f);
	qc::VR_PP_Frame (p);
	// (the hit's above: its piece's halves)
	qc::VR_PPT_CleanDebris ();
	float sp = 0.0f;
	while (frame.turn () && (sp < qk::VR_AR_PIECES))
	{
		t0 = sp != qk::VR_AR_HELMET;
		if (QI (t0))
		{
			t1 = E (p)->vr_pp_mask;
			t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit (sp));
		}
		if (t0 && t1)
		{
			qc::VR_PP_Shed (p, sp, 2.0f, 0.0f);
			qc::VR_ART_SplitCheckBy (game::Fn (fnum::VR_Test_Check), qstr::your_plates, qstr::progs_vrbody_mdl, sp);
		}
		sp = sp + 1.0f;
	}
	bi::cvar_set (qstr::vr_agarmor_split, qstr::n0);
	qc::VR_PPT_Set (p, 2.0f, 150.0f);
	qc::VR_PP_Frame (p);
	qc::VR_PP_Shed (p, 0.0f, 2.0f, 0.0f);
	qc::VR_ART_SplitCheckBy (game::Fn (fnum::VR_Test_Check), qstr::your_plates_vr_agarmor_split_0, qstr::progs_vrbody_mdl, 0.0f);
	bi::cvar_set (qstr::vr_agarmor_split, Str (QI (bi::ftos (split0).bits ())));
	qc::VR_PPT_Set (p, 1.0f, 100.0f);
	qc::VR_PP_Frame (p);
	qc::VR_PPT_Hit (p, right, 30.0f);
	qc::VR_PP_Frame (p);
	i = G->vr_pp_last_pop;
	// VR_Test_Check(VR_PP_CountOf(p.vr_pp_mask) == 9 && (i == 3 || i == 5 || i == 7 || i == 9), sprintf("a hit from the right: one piece, on the right (piece %g)", i)
	t0 = (qc::VR_PP_CountOf (E (p)->vr_pp_mask) == 9.0f) && ((i == 3.0f) || (i == 5.0f) || (i == 7.0f) || (i == 9.0f));
	bi::sprintf (qstr::a_hit_from_the_right_one, i);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_PPT_Set (p, 1.0f, 100.0f);
	qc::VR_PP_Frame (p);
	qc::VR_PPT_CleanDebris ();
	made = G->vr_ar_debris_made;
	qc::VR_PPT_Hit (p, E (p)->origin + glm::vec3 (0.0f, 0.0f, 400.0f), 30.0f);
	qc::VR_PP_Frame (p);
	// VR_Test_Check(vr_pp_last_pop == 1 && vr_ar_debris_made == made, sprintf("a hit from above: the helmet, no debris round your eyes (piece %g, debris %g)", vr_pp_l
	t0 = (G->vr_pp_last_pop == 1.0f) && (G->vr_ar_debris_made == made);
	t1 = G->vr_ar_debris_made - made;
	bi::sprintf (qstr::a_hit_from_above_the_helmet, G->vr_pp_last_pop, t1);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_PPT_Set (p, 1.0f, 100.0f);
	qc::VR_PP_Frame (p);
	float ok = 1.0f;
	while (frame.turn () && (E (p)->armorvalue > 0.0f))
	{
		qc::VR_PPT_Hit (p, left, 20.0f);
		qc::VR_PP_Frame (p);
		t0 = E (p)->armorvalue > 0.0f;
		if (QI (t0))
		{
			t1 = !(float)((int)E (p)->vr_pp_mask & (int)1.0f);
		}
		if (!(t0 && t1))
			continue;
		ok = 0.0f;
	}
	qc::VR_Test_Check (ok, qstr::hit_down_to_nothing_the_cuirass);
	t0 = (E (p)->vr_pp_mask == 0.0f) && (G->vr_pp_last_pop == 0.0f);
	bi::sprintf (qstr::and_gone_last_mask_g_last, E (p)->vr_pp_mask, G->vr_pp_last_pop);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_PPT_CleanDebris ();
}

// vr_playerplates_test.qc:207
float VR_PPT_Absorb (Ent p, float on)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Absorb);
	float t1 = F (77521); // (read before written on a path: the VM's slot)
	bi::cvar_set (qstr::vr_player_plates, Str (on != 0.0f ? qstr::n1.id () : qstr::n0.id ()));
	float sum = 0.0f;
	float bad = 0.0f;
	float tier = 1.0f;
	while (frame.turn () && (tier <= 3.0f))
	{
		float frac = tier == 3.0f ? 0.800000012f : (tier == 2.0f ? 0.600000024f : 0.300000012f);
		float value = 50.0f + (50.0f * tier);
		qc::VR_PPT_Set (p, tier, value);
		qc::VR_PP_Frame (p);
		float k = 0.0f;
		while (frame.turn () && (k < 8.0f))
		{
			float dmg = k == 0.0f
			                ? 5.0f
			                : (k == 1.0f
			                       ? 17.0f
			                       : (k == 2.0f
			                              ? 33.0f
			                              : (k == 3.0f ? 60.0f
			                                           : (k == 4.0f ? 120.0f
			                                                        : (k == 5.0f ? 3.0f : (k == 6.0f ? 250.0f : 40.0f))))));
			qc::VR_PPT_Hit (p, E (p)->origin + glm::vec3 (300.0f, 0.0f, 0.0f), dmg);
			qc::VR_PP_Frame (p);
			float save = frac > 0.0f ? qbi::ceil (frac * dmg) : 0.0f;
			if (save >= value)
			{
				save = value;
				frac = 0.0f;
			}
			value = value - save;
			float t0 = E (p)->armorvalue != value;
			if (!QI (t0))
			{
				t1 = E (p)->health;
				t1 = t1 != (10000.0f - qbi::ceil (dmg - save));
			}
			if (t0 || t1)
			{
				bad = bad + 1.0f;
			}
			float t90 = qc::mod (sum * 3.0f, 65536.0f);
			t0 = (t90 + E (p)->armorvalue) + E (p)->health;
			t1 = E (p)->armortype * 100.0f;
			sum = t0 + t1;
			k = k + 1.0f;
		}
		tier = tier + 1.0f;
	}
	G->vr_ppt_mask = bad;
	return sum;
}

// vr_playerplates_test.qc:242
void VR_PPT_Pick (Ent p, float which)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Pick);
	int ternary, ternary_77503;
	int it = bi::spawn ().ofs ();
	// it.classname = which == 1 ? ITEM_NAME_ARMOR1 : which == 3 ? ITEM_NAME_ARMORINV : "item_armor_shard";
	if (which == 1.0f)
	{
		ternary = G->ITEM_NAME_ARMOR1_;
	}
	else
	{
		if (which == 3.0f)
		{
			ternary_77503 = G->ITEM_NAME_ARMORINV_;
		}
		else
		{
			ternary_77503 = qstr::item_armor_shard.id ();
		}
		ternary = ternary_77503;
	}
	Ent (it).set (&qfields::classname, game::Str (ternary));
	Ent (it).set (&qfields::model, qstr::pp);
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	G->self = Ent (it);
	G->other = p;
	if (which == 2.0f)
	{
		qc::MG3_armor_shard_touch ();
	}
	else
	{
		qc::armor_touch ();
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	bi::remove (Ent (it));
}

// vr_playerplates_test.qc:264
void VR_PPT_Main (Ent p)
{
	QCPP_ENTERF (4208);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float t0;
	float t = G->time - G->vr_ppt_t0;
	if (G->vr_ppt_wait > 0.0f)
	{
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (t > qk::VR_PPT_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_in_state_g, G->vr_ppt_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		G->vr_ppt_s = 100.0f;
	}
	if (G->vr_ppt_s == 0.0f)
	{
		t0 = qc::VR_PPT_Client (p, 17.0f) > 0.0f;
		F (OFS_RETURN) = qc::VR_PPT_Client (p, 17.0f);
		bi::sprintf (qstr::the_plates_model_is_made_on, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PPT_Counts (p);
		qc::VR_PPT_Hits (p);
		qc::VR_PPT_Set (p, 2.0f, 75.0f);
		qc::VR_PP_Frame (p);
		G->vr_ppt_mask = E (p)->vr_pp_mask;
		qc::VR_PPT_To (1.0f, 3.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 1.0f)
	{
		// VR_Test_Check(VR_PPT_Client(p, 0) == 2 && VR_PPT_Client(p, 1) == vr_ppt_mask, sprintf("the client has the word (colour %g, pieces %g)", VR_PPT_Client(p, 0), VR_
		t0 = qc::VR_PPT_Client (p, 0.0f) == 2.0f;
		if (QI (t0))
		{
			float t90 = qc::VR_PPT_Client (p, 1.0f);
			t1 = t90 == G->vr_ppt_mask;
		}
		t0 = t0 && t1;
		t1 = qc::VR_PPT_Client (p, 0.0f);
		F (OFS_RETURN) = qc::VR_PPT_Client (p, 1.0f);
		bi::sprintf (qstr::the_client_has_the_word_colour, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PPT_Set (p, 0.0f, 0.0f);
		G->vr_ppt_case = 1.0f;
		qc::VR_PPT_To (10.0f, 3.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 10.0f)
	{
		if (G->vr_ppt_case == 2.0f)
		{
			qc::VR_PPT_Set (p, 1.0f, 42.0f);
			// (its own morph out of the way)
			qc::VR_PPT_To (11.0f, 3.0f + qbi::rint (57.6000023f));
			QCPP_LEAVE ();
			return;
		}
		if (G->vr_ppt_case == 3.0f)
		{
			qc::VR_PPT_Set (p, 1.0f, 42.0f);
			qc::VR_PPT_To (11.0f, 3.0f);
			QCPP_LEAVE ();
			return;
		}
		qc::VR_PPT_To (11.0f, 3.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 11.0f)
	{
		G->vr_ppt_mask = E (p)->vr_pp_mask;
		G->vr_ppt_begun = qc::VR_PPT_Client (p, 14.0f);
		G->vr_ppt_frames = 0.0f;
		qc::VR_PPT_Pick (p, G->vr_ppt_case);
		qc::VR_PPT_To (12.0f, 0.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 12.0f)
	{
		float coming = qc::VR_PPT_Client (p, 11.0f);
		if (!(coming != 0.0f))
		{
			QCPP_LEAVE ();
			return;
		}
		G->vr_ppt_start = G->time;
		G->vr_ppt_prog0 = qc::VR_PPT_Client (p, 13.0f);
		G->vr_ppt_prog = G->vr_ppt_prog0;
		G->vr_ppt_frames = 1.0f;
		float want = E (p)->vr_pp_mask;
		if (G->vr_ppt_case == 1.0f)
		{
			// VR_Test_Check(coming == want && want == 1023 && VR_PPT_Client(p, 10) == 0, sprintf("new armour: every piece morphing in, none popped in (coming %g, settled %g)"
			t1 = want == 1023.0f;
			t0 = (coming == want) && t1 && (qc::VR_PPT_Client (p, 10.0f) == 0.0f);
			F (OFS_RETURN) = qc::VR_PPT_Client (p, 10.0f);
			bi::sprintf (qstr::new_armour_every_piece_morphing_in, coming, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else if (G->vr_ppt_case == 2.0f)
		{
			// VR_Test_Check(VR_PP_CountOf(coming) == 1 && (coming | VR_PPT_Client(p, 10)) == want && p.armorvalue == 47, sprintf("a shard (armour %g): the one piece it restor
			t0 = qc::VR_PP_CountOf (coming) == 1.0f;
			if (QI (t0))
			{
				t1 = (float)((int)coming | (int)qc::VR_PPT_Client (p, 10.0f));
				t1 = t1 == want;
			}
			t0 = t0 && t1 && (E (p)->armorvalue == 47.0f);
			F (OFS_RETURN) = qc::VR_PPT_Client (p, 10.0f);
			bi::sprintf (qstr::a_shard_armour_g_the_one, E (p)->armorvalue, coming, F (OFS_RETURN), want);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(coming == 1023 && VR_PPT_Client(p, 12) == vr_ppt_mask && VR_PPT_Client(p, 18) == 3, sprintf("an upgrade: every piece in red morphing in, the old g
		}
		else
		{
			t0 = coming == 1023.0f;
			if (QI (t0))
			{
				float t92 = qc::VR_PPT_Client (p, 12.0f);
				t1 = t92 == G->vr_ppt_mask;
			}
			t0 = (t0 && t1) && qc::VR_PPT_Client (p, 18.0f) == 3.0f;
			t1 = qc::VR_PPT_Client (p, 12.0f);
			F (OFS_RETURN) = qc::VR_PPT_Client (p, 18.0f);
			bi::sprintf (qstr::an_upgrade_every_piece_in_red, coming, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		float t94 = qc::VR_PPT_Client (p, 14.0f);
		qc::VR_Test_Check (float (t94 > G->vr_ppt_begun), qstr::a_morph_begun);
		qc::VR_PPT_To (13.0f, 0.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 13.0f)
	{
		float now = qc::VR_PPT_Client (p, 11.0f);
		if (now != 0.0f)
		{
			G->vr_ppt_frames = G->vr_ppt_frames + 1.0f;
			G->vr_ppt_prog = qc::VR_PPT_Client (p, 13.0f);
			if (!(G->vr_ppt_frames == 10.0f))
			{
				QCPP_LEAVE ();
				return;
			}
			qc::VR_Test_Check (float (((float)((int)qc::VR_PPT_Client (p, 10.0f) & (int)now)) == 0.0f),
			                   qstr::a_piece_coming_in_not_drawn);
			QCPP_LEAVE ();
			return;
		}
		float took = G->time - G->vr_ppt_start;
		float expect = qbi::cvar_hget (G->cvarh_vr_player_plates_morph_time);
		// VR_Test_Check(vr_ppt_frames > 10 && took > expect * 0.8, sprintf("... over time, not a frame: %g frames, %g s (of %g), progress %g to %g per mille", vr_ppt_fram
		t0 = (G->vr_ppt_frames > 10.0f) && (took > (expect * 0.800000012f));
		bi::sprintf (qstr::over_time_not_a_frame_g, G->vr_ppt_frames, took, expect, G->vr_ppt_prog0, G->vr_ppt_prog);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (G->vr_ppt_prog > (G->vr_ppt_prog0 + 500.0f)), qstr::its_progress_climbing);
		F (OFS_RETURN) = qc::VR_PPT_Client (p, 10.0f);
		t0 = (F (OFS_RETURN) == E (p)->vr_pp_mask) && (qc::VR_PPT_Client (p, 12.0f) == 0.0f);
		F (OFS_RETURN) = qc::VR_PPT_Client (p, 10.0f);
		bi::sprintf (qstr::then_settled_g_want_g, F (OFS_RETURN), E (p)->vr_pp_mask);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_ppt_case = G->vr_ppt_case + 1.0f;
		qc::VR_PPT_To (G->vr_ppt_case > 3.0f ? 20.0f : 10.0f, 0.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 20.0f)
	{
		float on = qc::VR_PPT_Absorb (p, 1.0f);
		float badOn = G->vr_ppt_mask;
		float off = qc::VR_PPT_Absorb (p, 0.0f);
		float badOff = G->vr_ppt_mask;
		bi::cvar_set (qstr::vr_player_plates, qstr::n1);
		qc::VR_PP_Frame (p);
		t0 = on == off;
		bi::sprintf (qstr::damage_absorbed_the_same_with_the, on, off);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (badOn == 0.0f) && (badOff == 0.0f);
		bi::sprintf (qstr::and_as_the_old_rule_has, badOn, badOff);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PPT_CleanDebris ();
		qc::VR_PPT_Set (p, 3.0f, 200.0f);
		qc::VR_PPT_To (30.0f, 3.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 30.0f)
	{
		if (!((qc::VR_PPT_Client (p, 10.0f) == 1023.0f) && (qc::VR_PPT_Client (p, 11.0f) == 0.0f)))
		{
			QCPP_LEAVE ();
			return;
		}
		qc::VR_PPT_To (31.0f, 3.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 31.0f)
	{
		float eyes = qc::VR_PPT_Client (p, 15.0f);
		// VR_Test_Check((p.vr_pp_mask & 2) && (eyes & 1) && !(eyes & 2), sprintf("from the eyes (%s): the helmet worn, not drawn (drawn %g)", p.vr_flatscreen ? "flat-scre
		t0 = (float)((int)E (p)->vr_pp_mask & (int)2.0f) && ((float)((int)eyes & (int)1.0f)) &&
		     !(float)((int)eyes & (int)2.0f);
		bi::sprintf (qstr::from_the_eyes_s_the_helmet,
		             E (p)->vr_flatscreen != 0.0f ? qstr::flat_screen.id () : qstr::vr.id (),
		             eyes);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (qc::VR_PPT_Client (p, 16.0f) == 0.0f), qstr::nothing_drawn_with_the_head);
		if (E (p)->vr_flatscreen != 0.0f)
		{
			qc::VR_PPT_To (100.0f, 0.0f);
			QCPP_LEAVE ();
			return;
		}
		bi::localcmdfirst (qstr::vr_mock_camera_0_1_3);
		qc::VR_PPT_To (32.0f, 4.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 32.0f)
	{
		t0 = (float)((int)qc::VR_PPT_Client (p, 16.0f) & (int)2.0f);
		t0 = t0 != 0.0f;
		F (OFS_RETURN) = qc::VR_PPT_Client (p, 16.0f);
		bi::sprintf (qstr::from_outside_the_helmet_with_the, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmdfirst (qstr::vr_mock_camera_nl);
		qc::VR_PPT_To (100.0f, 2.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_ppt_s == 100.0f)
	{
		qc::VR_PPT_Set (p, 0.0f, 0.0f);
		QSETF (p, fld::flags, 297954, (float)((int)E (p)->flags | (int)G->vr_ppt_god));
		QSETF (p, fld::invincible_finished, 297956, G->vr_ppt_invinc);
		qc::VR_Test_Verdict ();
		G->vr_ppt_on = 0.0f;
	}
	QCPP_LEAVE ();
	return;
}

// vr_playerplates_test.qc:426
void VR_PPT_Crooked (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Crooked);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	qc::VR_PPT_Set (p, 3.0f, 200.0f);
	qc::VR_PP_Frame (p);
	while (frame.turn () && (E (p)->armorvalue > 105.0f))
	{
		qc::VR_PPT_Hit (p, E (p)->origin - (G->v_right * 400.0f), 30.0f);
		qc::VR_PP_Frame (p);
	}
	G->vr_ppt_mask = E (p)->vr_pp_mask;
	qc::VR_PPT_CleanDebris ();
}

// vr_playerplates_test.qc:441
void VR_PPT_Shots (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Shots);
	float n = G->vr_ppt_on == 9.0f ? 1.0f : 6.0f;
	if (G->vr_ppt_wait > 0.0f)
	{
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		return;
	}
	if (G->vr_ppt_s == 0.0f)
	{
		float level = qbi::floor (G->vr_ppt_shot / 2.0f);
		qc::VR_PPT_Set (p, 3.0f, level == 0.0f ? 200.0f : (level == 1.0f ? 100.0f : 1.0f));
		p.set (&qfields::health, 100.0f);
		bi::localcmd (Str (G->vr_ppt_on == 9.0f
		                       ? qstr::vr_mock_look_55_0_nl.id ()
		                       : (qc::mod (G->vr_ppt_shot, 2.0f) == 0.0f ? qstr::vr_mock_camera_0_1_0.id ()
		                                                                 : qstr::vr_mock_camera_0_1_0_2.id ())));
		qc::VR_PPT_To (1.0f, qbi::rint (57.6000023f));
		return;
	}
	if (G->vr_ppt_s == 1.0f)
	{
		// dprint(sprintf("ppshot: %g: drawn %g, coming %g, eyes %g, head %g\n", vr_ppt_shot, VR_PPT_Client(p, 10), VR_PPT_Client(p, 11), VR_PPT_Client(p, 15), VR_PPT_Clie
		float t0 = qc::VR_PPT_Client (p, 10.0f);
		float t1 = qc::VR_PPT_Client (p, 11.0f);
		float t2 = qc::VR_PPT_Client (p, 15.0f);
		float t90 = qc::VR_PPT_Client (p, 16.0f);
		bi::dprint (bi::sprintf (qstr::ppshot_g_drawn_g_coming_g, G->vr_ppt_shot, t0, t1, t2, t90));
		bi::localcmd (qstr::screenshot_nl);
		qc::VR_PPT_To (2.0f, 4.0f);
		return;
	}
	if (G->vr_ppt_s == 2.0f)
	{
		G->vr_ppt_shot = G->vr_ppt_shot + 1.0f;
		qc::VR_PPT_To (0.0f, 0.0f);
		if (G->vr_ppt_shot >= n)
		{
			bi::localcmd (qstr::vr_mock_camera_nl);
			bi::bprint (qstr::ppshot_done_nl);
			G->vr_ppt_on = 0.0f;
		}
	}
}

// vr_playerplates_test.qc:482
void VR_PPT_LookClean ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_LookClean);
	int h = bi::find (G->world, fld::classname, qstr::vr_ppt_half).ofs ();
	while (frame.turn () && h)
	{
		int nx = bi::find (Ent (h), fld::classname, qstr::vr_ppt_half).ofs ();
		bi::remove (Ent (h));
		h = nx;
	}
	if (G->vr_ppt_g0)
	{
		bi::remove (G->vr_ppt_g0);
	}
	if (G->vr_ppt_g1)
	{
		bi::remove (G->vr_ppt_g1);
	}
	if (G->vr_ppt_g2)
	{
		bi::remove (G->vr_ppt_g2);
	}
	G->vr_ppt_g0 = G->world;
	G->vr_ppt_g1 = G->world;
	G->vr_ppt_g2 = G->world;
}

// vr_playerplates_test.qc:502
float VR_PPT_Halves (Ent p, Str base, float back)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Halves);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::model, base);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	float made = 0.0f;
	float cell = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		if (i == qk::VR_AR_HELMET)
		{
		}
		else
		{
			glm::vec3 v0 = E (p)->origin + (G->v_forward * 72.0f);
			int t0 = QI (qc::mod (cell, 3.0f) - 1.0f);
			glm::vec3 at = (v0 + ((G->v_right * QF (t0)) * 34.0f)) +
			               (G->v_up * (48.0f - (qbi::floor (cell / 3.0f) * 19.0f)));
			cell = cell + 1.0f;
			float half = 0.0f;
			while (frame.turn () && (half < 2.0f))
			{
				int m = bi::limbmodel (Ent (t), qk::QVR_ARMOR_HALF - ((2.0f * i) + half)).id ();
				if (QCPP_SEQ (m, qstr::empty))
				{
				}
				else
				{
					bi::precache_model (Str (m));
					int h = bi::spawn ().ofs ();
					Ent (h).set (&qfields::classname, qstr::vr_ppt_half);
					bi::setmodel (Ent (h), Str (m));
					Ent (h).set (&qfields::skin, 1.0f);
					Ent (h).set (&qfields::movetype, qk::MOVETYPE_NONE);
					Ent (h).set (&qfields::solid, qk::SOLID_NOT);
					Ent (h).set (&qfields::angles,
					             glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + (back != 0.0f ? 0.0f : 180.0f)));
					bi::setorigin (Ent (h),
					               at + ((G->v_right * (half != 0.0f ? 1.0f : -1.0f)) * (i == 0.0f ? 8.0f : 5.0f)));
					made = made + 1.0f;
				}
				half = half + 1.0f;
			}
		}
		i = i + 1.0f;
	}
	bi::remove (Ent (t));
	return made;
}

// vr_playerplates_test.qc:540
Ent VR_PPT_LookWearer (Ent p, float kind, float type, float side, float ahead)
{
	const FnFrame frame (fnum::VR_PPT_LookWearer);
	int g_ = qc::VR_ART_SpawnKind (p, side, kind, ahead).ofs ();
	qc::VR_AgArmor_Give (Ent (g_), type, 1023.0f);
	return Ent (g_);
}

// vr_playerplates_test.qc:547
void VR_PPT_Look (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Look);
	float n, ternary, ternary_77502, ternary_77503, ternary_77504, k, ternary_77506, ternary_77507, ternary_77510,
	    ternary_77511, ternary_77515, ternary_77516, mask, ternary_77518, ternary_77519, made, kind, ternary_77529,
	    ternary_77530, h, ternary_77534, view, ternary_77536, ternary_77537, ternary_77539, t0;
	int ternary_77508, ternary_77509, ternary_77512, ternary_77513, ternary_77514, ternary_77520, ternary_77521, base,
	    ternary_77523, ternary_77524, ternary_77525, ternary_77527, ternary_77531, ternary_77532, ternary_77538,
	    ternary_77540;
	glm::vec3 v0;
	if (G->vr_ppt_on == 10.0f)
	{
		ternary = 7.0f;
	}
	else
	{
		if (G->vr_ppt_on == 12.0f)
		{
			ternary_77502 = 4.0f;
		}
		else
		{
			if (G->vr_ppt_on == 16.0f)
			{
				ternary_77503 = 3.0f;
			}
			else
			{
				if (G->vr_ppt_on == 17.0f)
				{
					ternary_77504 = 14.0f;
				}
				else
				{
					ternary_77504 = 12.0f;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	n = ternary;
	k = G->vr_ppt_shot;
	if (G->vr_ppt_g0)
	{
		v0.x = G->vr_ppt_at0.x;
		v0.y = G->vr_ppt_at0.y;
		v0.z = E (G->vr_ppt_g0)->origin.z;
		bi::setorigin (G->vr_ppt_g0, v0);
	}
	if (G->vr_ppt_g1)
	{
		v0.x = G->vr_ppt_at1.x;
		v0.y = G->vr_ppt_at1.y;
		v0.z = E (G->vr_ppt_g1)->origin.z;
		bi::setorigin (G->vr_ppt_g1, v0);
	}
	if (G->vr_ppt_g2)
	{
		v0.x = G->vr_ppt_at2.x;
		v0.y = G->vr_ppt_at2.y;
		v0.z = E (G->vr_ppt_g2)->origin.z;
		bi::setorigin (G->vr_ppt_g2, v0);
	}
	if (G->vr_ppt_wait > 0.0f)
	{
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		return;
	}
	if (G->vr_ppt_s == 0.0f)
	{
		qc::VR_PPT_LookClean ();
		switch (qcpp_case (G->vr_ppt_on))
		{
			case 10:
				if (k < 3.0f)
				{
					ternary_77506 = k + 1.0f;
				}
				else
				{
					ternary_77506 = 0.0f;
				}
				if (k < 3.0f)
				{
					ternary_77507 = 50.0f + (50.0f * (k + 1.0f));
				}
				else
				{
					ternary_77507 = 0.0f;
				}
				qc::VR_PPT_Set (p, ternary_77506, ternary_77507);
				if (k < 3.0f)
				{
					ternary_77508 = qstr::vr_mock_camera_0_0_95.id ();
				}
				else
				{
					if (k < 6.0f)
					{
						ternary_77509 = qstr::vr_mock_camera_0_0_95_2.id ();
					}
					else
					{
						ternary_77509 = qstr::vr_mock_camera_nl.id ();
					}
					ternary_77508 = ternary_77509;
				}
				bi::localcmd (Str (ternary_77508));
				if ((k >= 3.0f) && (k < 6.0f))
				{
					G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, 0.0f, k - 2.0f, 0.0f, 100.0f);
				}
				if (k == 6.0f)
				{
					G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, 0.0f, 1.0f, -60.0f, 262.0f);
					G->vr_ppt_g1 = qc::VR_PPT_LookWearer (p, 0.0f, 2.0f, 0.0f, 262.0f);
					G->vr_ppt_g2 = qc::VR_PPT_LookWearer (p, 0.0f, 3.0f, 60.0f, 262.0f);
				}
				break;
			case 12:
				if (k < 2.0f)
				{
					ternary_77510 = 2.0f;
				}
				else
				{
					ternary_77510 = 0.0f;
				}
				if (k < 2.0f)
				{
					ternary_77511 = 150.0f;
				}
				else
				{
					ternary_77511 = 0.0f;
				}
				qc::VR_PPT_Set (p, ternary_77510, ternary_77511);
				bi::localcmd (qstr::vr_mock_hand_main_0_18);
				// localcmd(k == 0 ? "vr_mock_camera 0 0.8 -1.8 0 180\n" : k == 1 ? "vr_mock_camera 1.8 0.8 0 0 90\n" : k == 2 ? "vr_mock_camera 0 0.95 -0.9 0 0\n" : "vr_mock_came
				if (k == 0.0f)
				{
					ternary_77512 = qstr::vr_mock_camera_0_0_8.id ();
				}
				else
				{
					if (k == 1.0f)
					{
						ternary_77513 = qstr::vr_mock_camera_1_8_0.id ();
					}
					else
					{
						if (k == 2.0f)
						{
							ternary_77514 = qstr::vr_mock_camera_0_0_95_2.id ();
						}
						else
						{
							ternary_77514 = qstr::vr_mock_camera_2_0_0.id ();
						}
						ternary_77513 = ternary_77514;
					}
					ternary_77512 = ternary_77513;
				}
				bi::localcmd (Str (ternary_77512));
				if (k >= 2.0f)
				{
					G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, 0.0f, 2.0f, 0.0f, 100.0f);
				}
				break;
			case 13:
				if (k >= 10.0f)
				{
					ternary_77515 = 2.0f;
				}
				else
				{
					ternary_77515 = 0.0f;
				}
				if (k >= 10.0f)
				{
					ternary_77516 = 150.0f;
				}
				else
				{
					ternary_77516 = 0.0f;
				}
				qc::VR_PPT_Set (p, ternary_77515, ternary_77516);
				bi::localcmd (qstr::vr_mock_hand_main_0_18);
				if (k == 10.0f)
				{
					bi::localcmd (qstr::vr_mock_camera_0_0_8_2);
				}
				else if (k == 11.0f)
				{
					bi::localcmd (qstr::vr_mock_camera_0_8_0);
				}
				else if (k < 2.0f)
				{
					bi::localcmd (qstr::vr_mock_camera_0_0_8_3);
				}
				else
				{
					t0 = (k == 2.0f) || (k == 4.0f);
					if (t0 || (k == 5.0f))
					{
						bi::localcmd (qstr::vr_mock_camera_0_3_0);
					}
					else
					{
						bi::localcmd (qstr::vr_mock_camera_0_2_0);
					}
				}
				if (k < 10.0f)
				{
					mask = 1023.0f;
					if ((k == 4.0f) || (k == 6.0f))
					{
						mask = 12.0f;
					}
					if ((k == 5.0f) || (k == 7.0f))
					{
						mask = 48.0f;
					}
					if (k == 8.0f)
					{
						mask = 192.0f;
					}
					if (k == 9.0f)
					{
						mask = 768.0f;
					}
					G->vr_ppt_g0 = qc::VR_ART_SpawnKind (p, 0.0f, 0.0f, 100.0f);
					qc::VR_AgArmor_Give (G->vr_ppt_g0, 1.0f, mask);
					if (k == 1.0f)
					{
						QSETF (G->vr_ppt_g0, fld::angles_y, 298458, E (G->vr_ppt_g0)->angles.y + 180.0f);
						G->vr_ppt_g0.set (&qfields::ideal_yaw, E (G->vr_ppt_g0)->angles.y);
					}
				}
				break;
			default:
				if (G->vr_ppt_on == 16.0f)
				{
					if (k == 0.0f)
					{
						ternary_77518 = 2.0f;
					}
					else
					{
						ternary_77518 = 0.0f;
					}
					if (k == 0.0f)
					{
						ternary_77519 = 150.0f;
					}
					else
					{
						ternary_77519 = 0.0f;
					}
					qc::VR_PPT_Set (p, ternary_77518, ternary_77519);
					if (k == 0.0f)
					{
						ternary_77520 = qstr::vr_mock_camera_0_0_95.id ();
					}
					else
					{
						if (k == 1.0f)
						{
							ternary_77521 = qstr::vr_mock_camera_0_0_95_2.id ();
						}
						else
						{
							ternary_77521 = qstr::vr_mock_camera_0_1_0_3.id ();
						}
						ternary_77520 = ternary_77521;
					}
					bi::localcmd (Str (ternary_77520));
					if (k > 0.0f)
					{
						G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, 0.0f, 2.0f, 0.0f, 100.0f);
					}
					G->vr_ppt_at0 = E (G->vr_ppt_g0)->origin;
					qc::VR_PPT_To (4.0f, 36.0f);
					return;
				}
				if (G->vr_ppt_on == 17.0f)
				{
					qc::VR_PPT_Set (p, 0.0f, 0.0f);
					bi::localcmd (qstr::vr_mock_camera_nl);
					if (k < 8.0f)
					{
						bi::localcmd (qstr::vr_agarmor_bend_0_nl);
						if (k < 2.0f)
						{
							ternary_77523 = qstr::progs_vrgrunt_mdl.id ();
						}
						else
						{
							if (k < 4.0f)
							{
								ternary_77524 = qstr::progs_vrenforcer_mdl.id ();
							}
							else
							{
								if (k < 6.0f)
								{
									ternary_77525 = qstr::progs_vrknight_mdl.id ();
								}
								else
								{
									ternary_77525 = qstr::progs_vrhknight_mdl.id ();
								}
								ternary_77524 = ternary_77525;
							}
							ternary_77523 = ternary_77524;
						}
						base = ternary_77523;
						made = qc::VR_PPT_Halves (p, Str (base), qc::mod (k, 2.0f));
						bi::dprint (bi::sprintf (qstr::ppshot_halves_of_s_g_made, base, made));
						goto s298694;
					}
					if (k >= 11.0f)
					{
						ternary_77527 = qstr::vr_agarmor_bend_100_vr_eyeshot.id ();
					}
					else
					{
						ternary_77527 = qstr::vr_agarmor_bend_0_01_vr.id ();
					}
					bi::localcmd (Str (ternary_77527));
					G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, 0.0f, 2.0f, -40.0f, 80.0f);
					G->vr_ppt_g1 = qc::VR_PPT_LookWearer (p, 1.0f, 2.0f, 40.0f, 80.0f);
					G->vr_ppt_at0 = E (G->vr_ppt_g0)->origin;
					G->vr_ppt_at1 = E (G->vr_ppt_g1)->origin;
					qc::VR_PPT_To (6.0f, qbi::rint (93.5999985f));
					return;
				}
				if (G->vr_ppt_on == 15.0f)
				{
					qc::VR_PPT_Set (p, 0.0f, 0.0f);
					if (k < 8.0f)
					{
						t0 = qbi::floor (k / 2.0f);
						ternary_77529 = t0;
					}
					else
					{
						if (k == 9.0f)
						{
							ternary_77530 = 3.0f;
						}
						else
						{
							ternary_77530 = 0.0f;
						}
						ternary_77529 = ternary_77530;
					}
					kind = ternary_77529;
					if ((k == 8.0f) || (k == 9.0f))
					{
						bi::localcmd (qstr::vr_mock_camera_0_1_0_4);
					}
					else if (k >= 10.0f)
					{
						if (k == 10.0f)
						{
							ternary_77531 = qstr::vr_mock_camera_0_1_0_3.id ();
						}
						else
						{
							ternary_77531 = qstr::vr_mock_camera_0_6_0.id ();
						}
						bi::localcmd (Str (ternary_77531));
					}
					else
					{
						if (kind == 3.0f)
						{
							ternary_77532 = qstr::vr_mock_camera_0_1_3_2.id ();
						}
						else
						{
							ternary_77532 = qstr::vr_mock_camera_0_0_95_3.id ();
						}
						bi::localcmd (Str (ternary_77532));
					}
					G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, kind, 2.0f, 0.0f, 100.0f);
					t0 = qc::mod (k, 2.0f);
					if (t0 && (k < 8.0f))
					{
						QSETF (G->vr_ppt_g0, fld::angles_y, 298640, E (G->vr_ppt_g0)->angles.y + 180.0f);
						G->vr_ppt_g0.set (&qfields::ideal_yaw, E (G->vr_ppt_g0)->angles.y);
					}
					if (!(k >= 10.0f))
						goto s298694;
					G->vr_ppt_at0 = E (G->vr_ppt_g0)->origin;
					G->vr_ppt_frames = 0.0f;
					qc::VR_PPT_To (3.0f, 0.0f);
					return;
				}
				if (k < 8.0f)
				{
					qc::VR_PPT_Set (p, 0.0f, 0.0f);
					bi::localcmd (qstr::vr_mock_camera_0_0_95_2);
					G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, qbi::floor (k / 2.0f), 3.0f, 0.0f, 100.0f);
					t0 = qc::mod (k, 2.0f) != 0.0f;
					if (QI (t0))
					{
						QSETF (G->vr_ppt_g0, fld::angles_y, 298678, E (G->vr_ppt_g0)->angles.y + 180.0f);
						G->vr_ppt_g0.set (&qfields::ideal_yaw, E (G->vr_ppt_g0)->angles.y);
					}
				}
				else
				{
					qc::VR_PPT_Set (p, 3.0f, 200.0f);
					bi::localcmd (bi::sprintf (qstr::vr_body_build_g_vr_mock, k - 8.0f));
				}
				break;
		}
	s298694:
		G->vr_ppt_at0 = E (G->vr_ppt_g0)->origin;
		G->vr_ppt_at1 = E (G->vr_ppt_g1)->origin;
		G->vr_ppt_at2 = E (G->vr_ppt_g2)->origin;
		qc::VR_PPT_To (1.0f, qbi::rint (93.5999985f));
		return;
	}
	if (G->vr_ppt_s == 3.0f)
	{
		if (E (G->vr_ppt_g0)->health > 0.0f)
		{
			if (E (G->vr_ppt_g0)->takedamage == qk::DAMAGE_NO)
			{
				if ((G->time - G->vr_ppt_t0) > 5.0f)
				{
					bi::bprint (bi::sprintf (qstr::ppshot_fail_timed_out_the_corpse,
					                         E (G->vr_ppt_g0)->classname.bits (),
					                         E (G->vr_ppt_g0)->nextthink - G->time,
					                         E (G->vr_ppt_g0)->health));
					qc::VR_PPT_To (2.0f, 0.0f);
				}
				return;
			}
			G->vr_ppt_g0.set (&qfields::health, 1.0f);
			qc::T_Damage (G->vr_ppt_g0, p, p, 20.0f);
			G->vr_ppt_prog = E (G->vr_ppt_g0)->frame;
			return;
		}
		if (E (G->vr_ppt_g0)->frame != G->vr_ppt_prog)
		{
			G->vr_ppt_prog = E (G->vr_ppt_g0)->frame;
			G->vr_ppt_frames = 0.0f;
			return;
		}
		G->vr_ppt_frames = G->vr_ppt_frames + 1.0f;
		if (G->vr_ppt_frames >= 36.0f)
		{
			qc::VR_PPT_To (1.0f, 0.0f);
			return;
		}
		if (!((G->time - G->vr_ppt_t0) > 10.0f))
		{
			return;
		}
		bi::bprint (qstr::ppshot_fail_timed_out_the_corpse_2);
		qc::VR_PPT_To (1.0f, 0.0f);
		return;
	}
	if (G->vr_ppt_s == 4.0f)
	{
		if (k == 0.0f)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			h = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(h < 4.0f))
					goto s298806;
				v0 = E (p)->origin + (G->v_up * 8.0f);
				t0 = qc::mod (h, 2.0f) != 0.0f;
				if (QI (t0))
				{
					ternary_77534 = 400.0f;
				}
				else
				{
					ternary_77534 = -400.0f;
				}
				qc::VR_PPT_Hit (p, v0 + (G->v_right * ternary_77534), 30.0f);
				qc::VR_PP_Frame (p);
				h = h + 1.0f;
			}
		}
		if (G->vr_ppt_g0)
		{
			qc::VR_AgArmor_Break (G->vr_ppt_g0, 0.0f);
			qc::VR_AgArmor_Break (G->vr_ppt_g0, 3.0f);
			qc::VR_AgArmor_Break (G->vr_ppt_g0, 4.0f);
			qc::VR_AgArmor_Break (G->vr_ppt_g0, 7.0f);
			qc::VR_AgArmor_Break (G->vr_ppt_g0, 8.0f);
		}
	s298806:
		bi::dprint (bi::sprintf (qstr::ppshot_split_g_g_plates_split, k, G->vr_ar_split_made, G->vr_ar_debris_made));
		qc::VR_PPT_To (1.0f, qbi::rint (108.0f));
		return;
	}
	if (G->vr_ppt_s == 6.0f)
	{
		t0 = qc::mod (k, 3.0f) == 0.0f;
		if (QI (t0))
		{
			ternary_77536 = 2.0f;
		}
		else
		{
			t0 = qc::mod (k, 3.0f) == 1.0f;
			if (QI (t0))
			{
				ternary_77537 = 5.0f;
			}
			else
			{
				ternary_77537 = 4.0f;
			}
			ternary_77536 = ternary_77537;
		}
		view = ternary_77536;
		if (view == 4.0f)
		{
			ternary_77538 = qstr::vr_agarmor_headcam_4_26_0.id ();
		}
		else
		{
			if (view == 2.0f)
			{
				ternary_77539 = 2.0f;
			}
			else
			{
				ternary_77539 = 1.0f;
			}
			ternary_77538 = bi::sprintf (qstr::vr_agarmor_headcam_g_30_0, view, ternary_77539).id ();
		}
		bi::localcmd (Str (ternary_77538));
		qc::VR_PPT_To (1.0f, 3.0f);
		return;
	}
	if (G->vr_ppt_s == 1.0f)
	{
		bi::localcmd (qstr::screenshot_nl);
		qc::VR_PPT_To (2.0f, 4.0f);
		return;
	}
	if (G->vr_ppt_s == 2.0f)
	{
		G->vr_ppt_shot = G->vr_ppt_shot + 1.0f;
		qc::VR_PPT_To (0.0f, 0.0f);
		if (G->vr_ppt_shot >= n)
		{
			qc::VR_PPT_LookClean ();
			qc::VR_PPT_Set (p, 0.0f, 0.0f);
			if (G->vr_ppt_on == 17.0f)
			{
				ternary_77540 = qstr::vr_mock_camera_vr_agarmor_bend.id ();
			}
			else
			{
				ternary_77540 = qstr::vr_mock_camera_nl.id ();
			}
			bi::localcmd (Str (ternary_77540));
			bi::bprint (qstr::ppshot_done_nl);
			G->vr_ppt_on = 0.0f;
		}
	}
}

// vr_playerplates_test.qc:798
void VR_PPT_Live (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PPT_Live);
	glm::vec3 v0;
	if (G->vr_ppt_g0)
	{
		v0.x = G->vr_ppt_at0.x;
		v0.y = G->vr_ppt_at0.y;
		v0.z = E (G->vr_ppt_g0)->origin.z;
		bi::setorigin (G->vr_ppt_g0, v0);
	}
	if (G->vr_ppt_g1)
	{
		v0.x = G->vr_ppt_at1.x;
		v0.y = G->vr_ppt_at1.y;
		v0.z = E (G->vr_ppt_g1)->origin.z;
		bi::setorigin (G->vr_ppt_g1, v0);
	}
	if (G->vr_ppt_g2)
	{
		v0.x = G->vr_ppt_at2.x;
		v0.y = G->vr_ppt_at2.y;
		v0.z = E (G->vr_ppt_g2)->origin.z;
		bi::setorigin (G->vr_ppt_g2, v0);
	}
	if (G->vr_ppt_wait > 0.0f)
	{
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		return;
	}
	if (G->vr_ppt_s == 0.0f)
	{
		G->vr_ppt_g0 = qc::VR_PPT_LookWearer (p, 0.0f, 1.0f, -80.0f, 200.0f);
		G->vr_ppt_g1 = qc::VR_PPT_LookWearer (p, 1.0f, 1.0f, 0.0f, 200.0f);
		G->vr_ppt_g2 = qc::VR_PPT_LookWearer (p, 3.0f, 1.0f, 80.0f, 200.0f);
		G->vr_ppt_at0 = E (G->vr_ppt_g0)->origin;
		G->vr_ppt_at1 = E (G->vr_ppt_g1)->origin;
		G->vr_ppt_at2 = E (G->vr_ppt_g2)->origin;
		G->vr_ppt_samples = 0.0f;
		qc::VR_PPT_To (1.0f, 72.0f);
		return;
	}
	bi::localcmd (qstr::vr_agarmor_pop_sample_nl);
	G->vr_ppt_samples = G->vr_ppt_samples + 1.0f;
	qc::VR_PPT_To (1.0f, 6.0f);
	if (G->vr_ppt_samples >= 80.0f)
	{
		qc::VR_PPT_LookClean ();
		bi::localcmd (qstr::vr_agarmor_pop_report_nl);
		G->vr_ppt_on = 0.0f;
	}
}

// vr_playerplates_test.qc:831
void VR_PP_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_TestFrame);
	float t0;
	float ask = qbi::cvar_hget (G->cvarh_vr_pp_test);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// (the request kept for when the player is in: `map x; vr_pp_test n` asks in the level's first frames)
	if (ask && QF (p))
	{
		bi::cvar_set (qstr::vr_pp_test, qstr::n0);
		if (ask == 1.0f)
		{
			qc::VR_Test_BeginFlags (qstr::pptest, qk::VR_TEST_LOUD);
			G->vr_ppt_on = 1.0f;
			G->vr_ppt_god = (float)((int)E (p)->flags & (int)qk::FL_GODMODE);
			G->vr_ppt_invinc = E (p)->invincible_finished;
			if (G->vr_ppt_god || (G->vr_ppt_invinc > G->time))
			{
				float ternary = G->vr_ppt_god != 0.0f ? 1.0f : 0.0f;
				F (OFS_RETURN) = qbi::max_ (0.0f, G->vr_ppt_invinc - G->time);
				bi::bprint (bi::sprintf (qstr::pptest_god_mode_g_and_the, ternary, F (OFS_RETURN)));
			}
			Ent (p).set (&qfields::flags, E (p)->flags - G->vr_ppt_god);
			Ent (p).set (&qfields::invincible_finished, 0.0f);
			qc::VR_PPT_To (0.0f, 110.0f);
		}
		if (ask == 2.0f)
		{
			qc::VR_Test_BeginFlags (qstr::ppsave, qk::VR_TEST_LOUD);
			qc::VR_PPT_Crooked (Ent (p));
			Ent (p).set (&qfields::vr_pp_type, 3.0f);
			G->vr_ppt_begun = qc::VR_PPT_Client (Ent (p), 14.0f);
			bi::bprint (bi::sprintf (qstr::ppsave_saving_mask_g_armour_g, G->vr_ppt_mask, E (p)->armorvalue));
			bi::localcmd (qstr::wait_wait_save_pp_test_wait);
		}
		if (ask == 20.0f)
		{
			qc::VR_PPT_Set (Ent (p), 1.0f, 3.0f);
			qc::VR_PP_Frame (Ent (p));
			t0 = E (p)->vr_pp_mask != G->vr_ppt_mask;
			bi::sprintf (qstr::after_the_save_the_pieces_are, E (p)->vr_pp_mask);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::load_pp_test_wait_vr_pp);
		}
		if (ask == 21.0f)
		{
			G->vr_ppt_on = 21.0f;
			qc::VR_PPT_To (0.0f, 3.0f);
		}
		if (ask == 3.0f)
		{
			qc::VR_Test_BeginFlags (qstr::pplevel, qk::VR_TEST_LOUD);
			qc::VR_PPT_Crooked (Ent (p));
			bi::cvar_set (qstr::scratch1, Str (QI (bi::ftos (G->vr_ppt_mask).bits ())));
			bi::cvar_set (qstr::scratch2, Str (QI (bi::ftos (qc::VR_PPT_Client (Ent (p), 14.0f)).bits ())));
			bi::bprint (bi::sprintf (qstr::pplevel_leaving_with_mask_g_armour, G->vr_ppt_mask, E (p)->armorvalue));
			bi::localcmd (qstr::wait_wait_changelevel_e1m1_wait_vr);
		}
		if (ask == 30.0f)
		{
			qc::VR_Test_BeginFlags (qstr::pplevel, qk::VR_TEST_LOUD);
			G->vr_ppt_on = 30.0f;
			qc::VR_PPT_To (0.0f, 3.0f);
		}
		if ((ask == 5.0f) || (ask == 6.0f) || (ask == 7.0f))
		{
			qc::VR_PPT_Set (Ent (p), 3.0f, ask == 5.0f ? 200.0f : (ask == 6.0f ? 100.0f : 1.0f));
			bi::bprint (bi::sprintf (qstr::pp_armour_g_debug_tests_nl, E (p)->armorvalue));
		}
		if ((ask == 8.0f) || (ask == 9.0f) || (ask == 10.0f) || (ask == 11.0f) || (ask == 12.0f) || (ask == 13.0f) ||
		    (ask == 14.0f) || (ask == 15.0f) || (ask == 16.0f) || (ask == 17.0f))
		{
			G->vr_ppt_on = ask;
			G->vr_ppt_shot = 0.0f;
			qc::VR_PPT_To (0.0f, 110.0f);
		}
	}
	if ((!G->vr_ppt_on) || QCPP_ENOT (p))
	{
		return;
	}
	if (G->vr_ppt_on == 1.0f)
	{
		qc::VR_PPT_Main (Ent (p));
		return;
	}
	if (G->vr_ppt_on == 14.0f)
	{
		qc::VR_PPT_Live (Ent (p));
		return;
	}
	if ((G->vr_ppt_on == 10.0f) || (G->vr_ppt_on == 11.0f) || (G->vr_ppt_on == 12.0f) || (G->vr_ppt_on == 13.0f) ||
	    (G->vr_ppt_on == 15.0f) || (G->vr_ppt_on == 16.0f) || (G->vr_ppt_on == 17.0f))
	{
		qc::VR_PPT_Look (Ent (p));
		return;
	}
	if ((G->vr_ppt_on == 8.0f) || (G->vr_ppt_on == 9.0f))
	{
		qc::VR_PPT_Shots (Ent (p));
		return;
	}
	if ((G->vr_ppt_on == 21.0f) || (G->vr_ppt_on == 30.0f))
	{
		if (G->vr_ppt_wait > 0.0f)
		{
			G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
			return;
		}
		float mask = G->vr_ppt_on == 21.0f ? G->vr_ppt_mask : qbi::cvar_hget (G->cvarh_scratch1);
		float begun = G->vr_ppt_on == 21.0f ? G->vr_ppt_begun : qbi::cvar_hget (G->cvarh_scratch2);
		float told = qc::VR_PPT_Client (Ent (p), 1.0f);
		if ((G->vr_ppt_s == 0.0f) && (told != mask) && ((G->time - G->vr_ppt_t0) < qk::VR_PPT_GIVEUP))
		{
			// (the client's not told yet)
			return;
		}
		if (G->vr_ppt_s == 0.0f)
		{
			qc::VR_PPT_To (1.0f, 10.0f);
			return;
		}
		t0 = E (p)->vr_pp_mask == mask;
		bi::sprintf (qstr::the_very_pieces_kept_g_was, E (p)->vr_pp_mask, mask, E (p)->armorvalue);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (p)->vr_pp_type == 3.0f) && (qc::VR_PPT_Client (Ent (p), 0.0f) == 3.0f);
		bi::sprintf (qstr::the_colour_kept_g, E (p)->vr_pp_type);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = told == mask;
		bi::sprintf (qstr::the_client_told_g, told);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_PPT_Client(p, 14) == begun && VR_PPT_Client(p, 11) == 0, sprintf("no morph for it (begun %g, was %g; coming %g)", VR_PPT_Client(p, 14), begun,
		t0 = (qc::VR_PPT_Client (Ent (p), 14.0f) == begun) && (qc::VR_PPT_Client (Ent (p), 11.0f) == 0.0f);
		int t1 = QI (qc::VR_PPT_Client (Ent (p), 14.0f));
		F (OFS_RETURN) = qc::VR_PPT_Client (Ent (p), 11.0f);
		bi::sprintf (qstr::no_morph_for_it_begun_g, t1, begun, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_PPT_Client (Ent (p), 10.0f) == mask;
		F (OFS_RETURN) = qc::VR_PPT_Client (Ent (p), 10.0f);
		bi::sprintf (qstr::drawn_g, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		G->vr_ppt_on = 0.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
