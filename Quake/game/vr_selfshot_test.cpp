// vr_selfshot_test.cpp -- the game code of QuakeC's vr_selfshot_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_selfshot_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SST_To = 4493;
constexpr int VR_SST_End = 4494;
constexpr int VR_SST_Hp = 4495;
constexpr int VR_SST_Mark = 4496;
constexpr int VR_SST_Part = 4497;
constexpr int VR_SST_Along = 4498;
constexpr int VR_SST_Name = 4499;
constexpr int VR_SST_Flare = 4500;
constexpr int VR_SST_Nail = 4501;
constexpr int VR_SST_Shoot = 4502;
constexpr int VR_SST_Aimed = 4503;
constexpr int VR_SST_Pose = 4504;
constexpr int VR_SST_FireHand = 4505;
constexpr int VR_SST_Ordinary = 4506;
constexpr int VR_SelfShotTest_Frame = 4507;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_grunt_s_hit_mid_fire {60695}; // "a grunt's hit mid-fire: the pain sound played (%s), no pa..."
constexpr game::StrImm a_line_through_your_own_head {60691}; // "a line through your own head: met (%g, part %g)"
constexpr game::StrImm a_second_hit_at_once_rate {60696}; // "a second hit at once: rate-limited, not played again (%s)"
constexpr game::StrImm a_shot_ahead_from_in_front {60697}; // "a shot ahead from in front of your face: not met (%g)"
constexpr game::StrImm a_shot_at_your_head_struck {60692}; // "a shot at your head: struck part %g"
constexpr game::StrImm another_player_s_segment_through_your {60699}; // "another player's segment through your hand: not met (%g)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flare_at_the_off_forearm {60683}; // "flare at the off forearm"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nail_at_the_off_forearm {60682}; // "nail at the off forearm"
constexpr game::StrImm nail_started_inside_the_off_forearm {60684}; // "nail started inside the off forearm"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm off_forearm {60680}; // "off forearm"
constexpr game::StrImm off_hand_s_palm {60679}; // "off hand's palm"
constexpr game::StrImm ordinary_firing_g_poses_both_hands {60711}; // "ordinary firing, %g poses, both hands, blasts, nails and ..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pose_g_a_hitscan_self_hit {60710}; // "pose %g: a hitscan self-hit (part %g at %v)"
constexpr game::StrImm s_damage_taken_g {60687}; // "%s: damage taken %g"
constexpr game::StrImm s_struck_part_g_aimed_at {60686}; // "%s: struck part %g (aimed at %g)"
constexpr game::StrImm s_the_off_hand_buzzed_g {60688}; // "%s: the off hand buzzed (%g, hand %g)"
constexpr game::StrImm s_wound_2f_units_from_the {60689}; // "%s: wound %.2f units from the hit, on part %g"
constexpr game::StrImm s_you_catch_fire_vr_flare {60690}; // "%s: you catch fire (vr_flare_burn %g)"
constexpr game::StrImm selfshot {60712}; // "selfshot"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm the_drawn_body_g_parts {60685}; // "the drawn body: %g parts"
constexpr game::StrImm the_test {54858}; // "the test"
constexpr game::StrImm thigh {60681}; // "thigh"
constexpr game::StrImm timed_out_test_g_case_g {60644}; // "timed out: test %g, case %g, state %g"
constexpr game::StrImm vr_mock_hand_main_0_05 {60703}; // "vr_mock_hand main 0.05 1.2 -0.4 70 0 0; vr_mock_hand off ..."
constexpr game::StrImm vr_mock_hand_main_0_1 {60702}; // "vr_mock_hand main -0.1 1.22 -0.42 70 0 0; vr_mock_hand of..."
constexpr game::StrImm vr_mock_hand_main_0_15 {60701}; // "vr_mock_hand main 0.15 1.25 -0.45 70 0 0; vr_mock_hand of..."
constexpr game::StrImm vr_mock_hand_main_0_2 {60700}; // "vr_mock_hand main 0.2 1.2 -0.4 70 0 0; vr_mock_hand off -..."
constexpr game::StrImm vr_mock_hand_main_0_22 {60706}; // "vr_mock_hand main 0.22 0.95 -0.25 70 0 0; vr_mock_hand of..."
constexpr game::StrImm vr_mock_hand_main_0_2_2 {60704}; // "vr_mock_hand main 0.2 1.1 -0.4 25 0 0; vr_mock_hand off -..."
constexpr game::StrImm vr_mock_hand_main_0_2_3 {60705}; // "vr_mock_hand main 0.2 1.25 -0.4 105 0 0; vr_mock_hand off..."
constexpr game::StrImm vr_mock_hand_main_0_2_4 {60708}; // "vr_mock_hand main 0.2 1.25 -0.45 70 25 0; vr_mock_hand of..."
constexpr game::StrImm vr_mock_hand_main_0_2_5 {60709}; // "vr_mock_hand main 0.2 1.1 -0.35 0 0 0; vr_mock_hand off -..."
constexpr game::StrImm vr_mock_hand_main_0_35 {60707}; // "vr_mock_hand main 0.35 1.2 -0.25 70 -60 0; vr_mock_hand o..."
constexpr game::StrImm vr_mock_hand_main_vr_mock {60678}; // "vr_mock_hand main; vr_mock_hand off; vr_selfshot 1\n"
constexpr game::StrImm vr_mock_look_55_0_gl {60677}; // "vr_mock_look 55 0; gl_cshiftpercent 0; wait; wait; vr_eye..."
constexpr game::StrImm vr_selfshot {53075}; // "vr_selfshot"
constexpr game::StrImm vr_selfshot_0_the_palm_shot {60698}; // "vr_selfshot 0: the palm shot does nothing"
constexpr game::StrImm vr_selfshot_1_s_nl {60713}; // "vr_selfshot 1; %s\n"
constexpr game::StrImm vr_selfshot_test {53078}; // "vr_selfshot_test"
constexpr game::StrImm your_head_damage_g_a_pellet {60693}; // "your head: damage %g (a pellet's times the headshot multi..."
constexpr game::StrImm your_head_mid_fire_the_pain {60694}; // "your head, mid-fire: the pain sound played (%s)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_selfshot_test.qc:33
void VR_SST_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_To);
	G->vr_sst_s = s;
	G->vr_sst_wait = frames;
	G->vr_sst_t0 = G->time;
}

// vr_selfshot_test.qc:40
void VR_SST_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_End);
	if (qbi::cvar_hget (G->cvarh_vr_selfshot_debug) >= 3.0f)
	{
		bi::localcmd (qstr::vr_mock_look_55_0_gl);
	}
	bi::localcmd (qstr::vr_mock_hand_main_vr_mock);
	qc::VR_Test_Verdict ();
	G->vr_sst_on = 0.0f;
	bi::cvar_set (qstr::vr_selfshot_test, qstr::n0);
}

// vr_selfshot_test.qc:52
float VR_SST_Hp (Ent p)
{
	const FnFrame frame (fnum::VR_SST_Hp);
	// float(entity p) VR_SST_Hp = { return p.health + p.armorvalue; };
	return E (p)->health + E (p)->armorvalue;
}

// vr_selfshot_test.qc:55
void VR_SST_Mark (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Mark);
	G->vr_sst_hits0 = G->vr_ss_hits;
	G->vr_sst_hp0 = qc::VR_SST_Hp (p);
	G->vr_sst_felt0 = G->vr_ss_felt;
	G->vr_sst_wounds0 = bi::selfhit_info (1.0f);
}

// vr_selfshot_test.qc:64
float VR_SST_Part (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Part);
	if (xCase == 0.0f)
	{
		return qk::QVR_SS_PART_OFF_HAND;
	}
	if (xCase == 1.0f)
	{
		return qk::QVR_SS_PART_OFF_FOREARM;
	}
	return qk::QVR_SS_PART_LEGS;
}

// vr_selfshot_test.qc:70
float VR_SST_Along (float xCase)
{
	const FnFrame frame (fnum::VR_SST_Along);
	if (xCase == 0.0f)
	{
		return 0.600000024f;
	}
	if (xCase == 1.0f)
	{
		return 0.5f;
	}
	// (the legs' capsule from the knees' height up to the hips: the thigh)
	return 0.5f;
}

// vr_selfshot_test.qc:76
Str VR_SST_Name (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Name);
	if (xCase == 0.0f)
	{
		return qstr::off_hand_s_palm;
	}
	if (xCase == 1.0f)
	{
		return qstr::off_forearm;
	}
	if (xCase == 2.0f)
	{
		return qstr::thigh;
	}
	if (xCase == 3.0f)
	{
		return qstr::nail_at_the_off_forearm;
	}
	if (xCase == 5.0f)
	{
		return qstr::flare_at_the_off_forearm;
	}
	return qstr::nail_started_inside_the_off_forearm;
}

// vr_selfshot_test.qc:88
Ent VR_SST_Flare (Ent p, glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Flare);
	int f;
	{
		const SelfScope selfScope (p);
		f = qc::VR_Flare_Launch (game::self (),
		                         xFrom,
		                         xDir,
		                         qbi::cvar_hget (G->cvarh_vr_flaregun_speed),
		                         glm::vec3 (0.0f, 0.0f, 0.0f))
		        .ofs ();
		qc::VR_ShotLaunched (game::self (), Ent (f), qk::cVR_MainHand);
		bi::setorigin (Ent (f), xFrom);
	}
	return Ent (f);
}

// vr_selfshot_test.qc:100
Ent VR_SST_Nail (Ent p, glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Nail);
	int n;
	{
		const SelfScope selfScope (p);
		n = qc::launch_spike (xFrom, xDir).ofs ();
		qc::VR_ShotLaunched (game::self (), Ent (n), qk::cVR_MainHand);
		// (where it starts: VR_ShotPlace moves it back only for something solid along the gun)
		bi::setorigin (Ent (n), xFrom);
	}
	return Ent (n);
}

// vr_selfshot_test.qc:111
void VR_SST_Shoot (Ent p, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Shoot);
	const SelfScope selfScope (p);
	qc::FireBullets (qk::cVR_MainHand, 1.0f, xDir, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_selfshot_test.qc:121
void VR_SST_Aimed (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Aimed);
	float t1 = F (77533); // (read before written on a path: the VM's slot)
	float t0;
	if (G->vr_sst_s == 0.0f)
	{
		p.set (&qfields::health, 100.0f);
		p.set (&qfields::armorvalue, 0.0f);
		if (bi::selfhit_info (4.0f) < 7.0f)
		{
			// (the body and both forearms posed: the next frames)
			return;
		}
		bi::sprintf (qstr::the_drawn_body_g_parts, bi::selfhit_info (4.0f));
		qc::VR_Test_Check (1.0f, Str (QI (F (OFS_RETURN))));
		G->vr_sst_case = 0.0f;
		qc::VR_SST_To (1.0f, 0.0f);
		return;
	}
	if (G->vr_sst_s == 1.0f)
	{
		p.set (&qfields::health, 100.0f);
		qc::VR_SST_Mark (p);
		// vector muzzle = VRGetMuzzlePos(cVR_MainHand);
		glm::vec3 muzzle = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		if (G->vr_sst_case <= 2.0f)
		{
			t0 = qc::VR_SST_Part (G->vr_sst_case);
			glm::vec3 target = bi::selfhit_point (t0, qc::VR_SST_Along (G->vr_sst_case));
			qc::VR_SST_Shoot (p, qbi::normalize (target - muzzle));
			qc::VR_SST_To (2.0f, 0.0f);
			return;
		}
		if (G->vr_sst_case == 3.0f)
		{
			G->vr_sst_nail = qc::VR_SST_Nail (p,
			                                  muzzle,
			                                  qbi::normalize (bi::selfhit_point (qk::QVR_SS_PART_OFF_FOREARM, 0.5f) - muzzle));
			qc::VR_SST_To (2.0f, 0.0f);
			return;
		}
		if (G->vr_sst_case == 5.0f)
		{
			G->vr_sst_nail = qc::VR_SST_Flare (p,
			                                   muzzle,
			                                   qbi::normalize (bi::selfhit_point (qk::QVR_SS_PART_OFF_FOREARM, 0.5f) - muzzle));
			qc::VR_SST_To (2.0f, 0.0f);
			return;
		}
		glm::vec3 mid = bi::selfhit_point (qk::QVR_SS_PART_OFF_FOREARM, 0.5f);
		// (going up out of it)
		G->vr_sst_nail = qc::VR_SST_Nail (p, mid, glm::vec3 (0.0f, 0.0f, 1.0f));
		qc::VR_SST_To (2.0f, 0.0f);
		return;
	}
	if (G->vr_sst_s == 2.0f)
	{
		float part = G->vr_sst_case <= 2.0f ? qc::VR_SST_Part (G->vr_sst_case) : qk::QVR_SS_PART_OFF_FOREARM;
		if (G->vr_ss_hits == G->vr_sst_hits0)
		{
			// (a nail: its flight's next frames)
			return;
		}
		bi::selfhit_info (1.0f);
		if (F (OFS_RETURN) == G->vr_sst_wounds0)
		{
			// (its wound: painted by the client the next frame)
			return;
		}
		int n = qc::VR_SST_Name (G->vr_sst_case).id ();
		t0 = G->vr_ss_part == part;
		bi::sprintf (qstr::s_struck_part_g_aimed_at, n, G->vr_ss_part, part);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float t90 = qc::VR_SST_Hp (p);
		t0 = t90 < G->vr_sst_hp0;
		F (OFS_RETURN) = qc::VR_SST_Hp (p);
		bi::sprintf (qstr::s_damage_taken_g, n, G->vr_sst_hp0 - F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_sst_case == 0.0f)
		{
			// (the head's reference)
			F (OFS_RETURN) = qc::VR_SST_Hp (p);
			G->vr_sst_palm = G->vr_sst_hp0 - F (OFS_RETURN);
		}
		if (part != qk::QVR_SS_PART_LEGS)
		{
			t0 = (G->vr_ss_felt > G->vr_sst_felt0) && (G->vr_ss_felt_hand == qk::cVR_OffHand);
			bi::sprintf (qstr::s_the_off_hand_buzzed_g, n, G->vr_ss_felt - G->vr_sst_felt0, G->vr_ss_felt_hand);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		t0 = ((bi::selfhit_info (2.0f) >= 0.0f) && (bi::selfhit_info (2.0f) < 1.5f)) && bi::selfhit_info (3.0f) == part;
		t1 = bi::selfhit_info (2.0f);
		bi::sprintf (qstr::s_wound_2f_units_from_the, n, t1, bi::selfhit_info (3.0f));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_sst_case == 5.0f)
		{
			t0 = E (p)->burn_fire != G->world;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flare_burn);
			bi::sprintf (qstr::s_you_catch_fire_vr_flare, n, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			if (E (p)->burn_fire != G->world)
			{
				// (the head's damage next: no burn in it)
				qc::VR_Burn_Out (E (p)->burn_fire, qstr::the_test);
			}
		}
		G->vr_sst_case = G->vr_sst_case + 1.0f;
		if ((G->vr_sst_case == 2.0f) || (G->vr_sst_case == 3.0f))
		{
			// localcmd(strcat(vr_sst_case == 2 ? VR_SST_THIGH_POSE : VR_SST_AIM_POSE, "\n"));
			bi::localcmd (bi::strcat (Str (G->vr_sst_case == 2.0f ? G->VR_SST_THIGH_POSE_ : G->VR_SST_AIM_POSE_), qstr::nl));
		}
		qc::VR_SST_To (G->vr_sst_case <= 5.0f ? 1.0f : 3.0f, qk::VR_SST_POSE_FRAMES);
		return;
	}
	if (G->vr_sst_s == 3.0f)
	{
		// vector m = VRGetMuzzlePos(cVR_MainHand);
		glm::vec3 m = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		glm::vec3 head = bi::selfhit_point (qk::QVR_SS_PART_HEAD, 0.5f);
		bi::makevectors (E (p)->v_angle);
		float fh = bi::selfhit_segment (p, head + (G->v_right * 24.0f), head - (G->v_right * 24.0f), 0.0f, 0.0f);
		t0 = fh >= 0.0f;
		if (QI (t0))
		{
			bi::selfhit_info (0.0f);
			t1 = F (OFS_RETURN) == qk::QVR_SS_PART_HEAD;
		}
		t0 = t0 && t1;
		bi::selfhit_info (0.0f);
		bi::sprintf (qstr::a_line_through_your_own_head, fh, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		p.set (&qfields::health, 100.0f);
		// (mid-fire: player_pain skips its frames)
		p.set (&qfields::weaponframe, 2.0f);
		p.set (&qfields::pain_finished, 0.0f);
		qc::VR_SST_Mark (p);
		qc::VR_SST_Shoot (p, qbi::normalize (head - m));
		F (OFS_RETURN) = qc::VR_SST_Hp (p);
		float headDmg = G->vr_sst_hp0 - F (OFS_RETURN);
		t0 = 4.0f * qbi::cvar_hget (G->cvarh_vr_selfshot_damage);
		float want = t0 * (qbi::cvar_hget (G->cvarh_vr_positional_damage) != 0.0f
		                       ? qbi::cvar_hget (G->cvarh_vr_headshot_mult)
		                       : 1.0f);
		t0 = (G->vr_ss_hits > G->vr_sst_hits0) && (G->vr_ss_part == qk::QVR_SS_PART_HEAD);
		bi::sprintf (qstr::a_shot_at_your_head_struck, G->vr_ss_part);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (qbi::fabs (headDmg - want) <= 1.0f) && (headDmg > G->vr_sst_palm);
		bi::sprintf (qstr::your_head_damage_g_a_pellet, headDmg, want, G->vr_sst_palm);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (p)->pain_finished > G->time;
		bi::sprintf (qstr::your_head_mid_fire_the_pain, E (p)->noise.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int grunt = bi::spawn ().ofs ();
		Ent (grunt).set (&qfields::classname, qstr::monster_army);
		Ent (grunt).set (&qfields::flags, qk::FL_MONSTER);
		p.set (&qfields::health, 100.0f);
		p.set (&qfields::weaponframe, 3.0f);
		p.set (&qfields::pain_finished, 0.0f);
		p.set (&qfields::noise, qstr::empty);
		float frame0 = E (p)->frame;
		qc::T_Damage (p, Ent (grunt), Ent (grunt), 1.0f);
		int firstNoise = E (p)->noise.id ();
		float firstFinished = E (p)->pain_finished;
		float firstFrame = E (p)->frame;
		p.set (&qfields::noise, qstr::none);
		qc::T_Damage (p, Ent (grunt), Ent (grunt), 1.0f);
		bi::remove (Ent (grunt));
		t0 = (firstFinished > G->time) && QCPP_SNE (firstNoise, qstr::empty);
		t1 = firstFrame == frame0;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (p)->weaponframe == 3.0f;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::a_grunt_s_hit_mid_fire, firstNoise, firstFrame, frame0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = QCPP_SEQ (E (p)->noise, qstr::none);
		if (QI (t0))
		{
			t1 = E (p)->pain_finished == firstFinished;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::a_second_hit_at_once_rate, E (p)->noise.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		p.set (&qfields::weaponframe, 0.0f);
		p.set (&qfields::health, 100.0f);
		float fa = bi::selfhit_segment (p, head + (G->v_forward * 8.0f), head + (G->v_forward * 600.0f), 0.0f, 0.0f);
		t0 = fa < 0.0f;
		bi::sprintf (qstr::a_shot_ahead_from_in_front, fa);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_selfshot, qstr::n0);
		qc::VR_SST_Mark (p);
		qc::VR_SST_Shoot (p, qbi::normalize (bi::selfhit_point (qk::QVR_SS_PART_OFF_HAND, 0.600000024f) - m));
		t0 = G->vr_ss_hits == G->vr_sst_hits0;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_SST_Hp (p);
			t1 = F (OFS_RETURN) == G->vr_sst_hp0;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::vr_selfshot_0_the_palm_shot);
		bi::cvar_set (qstr::vr_selfshot, qstr::n1);
		int guest = bi::spawn ().ofs ();
		Ent (guest).set (&qfields::flags, qk::FL_CLIENT);
		glm::vec3 v6 = bi::selfhit_point (qk::QVR_SS_PART_OFF_HAND, 0.600000024f);
		float f = bi::selfhit_segment (Ent (guest),
		                               m,
		                               v6 + (bi::selfhit_point (qk::QVR_SS_PART_OFF_HAND, 0.600000024f) - m),
		                               0.0f,
		                               0.0f);
		bi::remove (Ent (guest));
		t0 = f < 0.0f;
		bi::sprintf (qstr::another_player_s_segment_through_your, f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_SST_End ();
	}
}

// vr_selfshot_test.qc:276
Str VR_SST_Pose (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Pose);
	// one hand forward
	if (xCase == 0.0f)
	{
		return qstr::vr_mock_hand_main_0_2;
	}
	// dual, side by side
	if (xCase == 1.0f)
	{
		return qstr::vr_mock_hand_main_0_15;
	}
	// dual, arms crossed
	if (xCase == 2.0f)
	{
		return qstr::vr_mock_hand_main_0_1;
	}
	// the off hand cupping the grip
	if (xCase == 3.0f)
	{
		return qstr::vr_mock_hand_main_0_05;
	}
	// pointing down ahead
	if (xCase == 4.0f)
	{
		return qstr::vr_mock_hand_main_0_2_2;
	}
	// kicked up (recoil)
	if (xCase == 5.0f)
	{
		return qstr::vr_mock_hand_main_0_2_3;
	}
	// from the hip
	if (xCase == 6.0f)
	{
		return qstr::vr_mock_hand_main_0_22;
	}
	// turned out
	if (xCase == 7.0f)
	{
		return qstr::vr_mock_hand_main_0_35;
	}
	// turned in, the other low
	if (xCase == 8.0f)
	{
		return qstr::vr_mock_hand_main_0_2_4;
	}
	// at the floor ahead of the feet
	if (xCase == 9.0f)
	{
		return qstr::vr_mock_hand_main_0_2_5;
	}
	return qstr::empty;
}

// vr_selfshot_test.qc:293
void VR_SST_FireHand (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_FireHand);
	const SelfScope selfScope (p);
	glm::vec3 fwd = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	glm::vec3 muzzle = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	qc::FireBullets (xHand, 6.0f, fwd, glm::vec3 (0.0399999991f, 0.0399999991f, 0.0f));
	int n = qc::launch_spike (muzzle, fwd).ofs ();
	qc::VR_ShotLaunched (game::self (), Ent (n), xHand);
	G->vr_sst_nail = Ent (n);
	qc::VR_SelfShot_Segment (p, xHand, muzzle, muzzle + (fwd * 600.0f));
}

// vr_selfshot_test.qc:308
void VR_SST_Ordinary (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Ordinary);
	if (G->vr_sst_s == 0.0f)
	{
		p.set (&qfields::health, 100.0f);
		if (G->vr_sst_case == 0.0f)
		{
			G->vr_sst_hits0 = G->vr_ss_hits;
		}
		bi::localcmd (bi::strcat (Str (QI (qc::VR_SST_Pose (G->vr_sst_case).bits ())), qstr::nl));
		qc::VR_SST_To (1.0f, qk::VR_SST_POSE_FRAMES);
		return;
	}
	if (G->vr_sst_s == 1.0f)
	{
		p.set (&qfields::health, 100.0f);
		if (bi::selfhit_info (4.0f) < 7.0f)
		{
			return;
		}
		float before = G->vr_ss_hits;
		qc::VR_SST_FireHand (p, qk::cVR_MainHand);
		int mainNail = G->vr_sst_nail.ofs ();
		qc::VR_SST_FireHand (p, qk::cVR_OffHand);
		// (both awaited)
		G->vr_sst_nail.set (&qfields::enemy, Ent (mainNail));
		if (G->vr_ss_hits != before)
		{
			bi::sprintf (qstr::pose_g_a_hitscan_self_hit, G->vr_sst_case, G->vr_ss_part, G->vr_ss_at);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_SST_To (2.0f, 0.0f);
		return;
	}
	if (G->vr_sst_s == 2.0f)
	{
		int a = G->vr_sst_nail.ofs ();
		int b = E (G->vr_sst_nail)->enemy.ofs ();
		float aOn = QCPP_SEQ (E (a)->classname, qstr::spike) && qbi::vlen (E (a)->origin - E (p)->origin) < 96.0f;
		float bOn = QCPP_SEQ (E (b)->classname, qstr::spike) && qbi::vlen (E (b)->origin - E (p)->origin) < 96.0f;
		if (aOn || bOn)
		{
			return;
		}
		G->vr_sst_case = G->vr_sst_case + 1.0f;
		if (G->vr_sst_case < qk::VR_SST_POSES)
		{
			qc::VR_SST_To (0.0f, 0.0f);
			return;
		}
		float t0 = G->vr_ss_hits == G->vr_sst_hits0;
		bi::sprintf (qstr::ordinary_firing_g_poses_both_hands, 10.0f, G->vr_ss_hits - G->vr_sst_hits0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_SST_End ();
	}
}

// vr_selfshot_test.qc:363
void VR_SelfShotTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShotTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_selfshot_test);
	if (!QI (ask))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (G->vr_sst_on != ask)
	{
		qc::VR_Test_Begin (qstr::selfshot);
		G->vr_sst_on = ask;
		G->vr_sst_case = 0.0f;
		// localcmd(sprintf("vr_selfshot 1; %s\n", VR_SST_AIM_POSE)); // (the ordinary poses set their own)
		bi::localcmd (bi::sprintf (qstr::vr_selfshot_1_s_nl, G->VR_SST_AIM_POSE_));
		qc::VR_SST_To (0.0f, qk::VR_SST_POSE_FRAMES);
	}
	if (G->vr_sst_wait > 0.0f)
	{
		G->vr_sst_wait = G->vr_sst_wait - 1.0f;
		return;
	}
	if ((G->time - G->vr_sst_t0) > qk::VR_SST_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_test_g_case_g, ask, G->vr_sst_case, G->vr_sst_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_SST_End ();
		return;
	}
	// (the hands' getters read self)
	const SelfScope selfScope {Ent (p)};
	if (ask == 1.0f)
	{
		qc::VR_SST_Aimed (Ent (p));
	}
	else if (ask == 2.0f)
	{
		qc::VR_SST_Ordinary (Ent (p));
	}
	else
	{
		qc::VR_SST_End ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
