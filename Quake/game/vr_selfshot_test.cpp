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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// vr_sst_s = s;
	G->vr_sst_s = s;
	// vr_sst_wait = frames;
	G->vr_sst_wait = frames;
	// vr_sst_t0 = time;
	G->vr_sst_t0 = G->time;
	// };
}

// vr_selfshot_test.qc:40
void VR_SST_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_End);
	bool t0;
	// if(cvar_hget(cvarh_vr_selfshot_debug) >= 3)
	t0 = qbi::cvar_hget (G->cvarh_vr_selfshot_debug) >= 3.0f;
	if (t0)
	{
		// localcmd("vr_mock_look 55 0; gl_cshiftpercent 0; wait; wait; vr_eyeshot 1; screenshot; vr_mock_look 0 0\n");
		bi::localcmd (qstr::vr_mock_look_55_0_gl);
	}
	// localcmd("vr_mock_hand main; vr_mock_hand off; vr_selfshot 1\n");
	bi::localcmd (qstr::vr_mock_hand_main_vr_mock);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_sst_on = 0;
	G->vr_sst_on = 0.0f;
	// cvar_set("vr_selfshot_test", "0");
	bi::cvar_set (qstr::vr_selfshot_test, qstr::n0);
	// };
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
	// vr_sst_hits0 = vr_ss_hits;
	G->vr_sst_hits0 = G->vr_ss_hits;
	// vr_sst_hp0 = VR_SST_Hp(p);
	G->vr_sst_hp0 = qc::VR_SST_Hp (p);
	// vr_sst_felt0 = vr_ss_felt;
	G->vr_sst_felt0 = G->vr_ss_felt;
	// vr_sst_wounds0 = selfhit_info(1);
	G->vr_sst_wounds0 = bi::selfhit_info (1.0f);
	// };
}

// vr_selfshot_test.qc:64
float VR_SST_Part (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Part);
	// if(xCase == 0) { return QVR_SS_PART_OFF_HAND; }
	if (xCase == 0.0f)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(xCase == 1) { return QVR_SS_PART_OFF_FOREARM; }
	if (xCase == 1.0f)
	{
		return qk::QVR_SS_PART_OFF_FOREARM;
	}
	// return QVR_SS_PART_LEGS;
	return qk::QVR_SS_PART_LEGS;
}

// vr_selfshot_test.qc:70
float VR_SST_Along (float xCase)
{
	const FnFrame frame (fnum::VR_SST_Along);
	// if(xCase == 0) { return 0.6; }
	if (xCase == 0.0f)
	{
		return 0.600000024f;
	}
	// if(xCase == 1) { return 0.5; }
	if (xCase == 1.0f)
	{
		return 0.5f;
	}
	// return 0.5; // (the legs' capsule from the knees' height up to the hips: the thigh)
	return 0.5f;
}

// vr_selfshot_test.qc:76
Str VR_SST_Name (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Name);
	// if(xCase == 0) { return "off hand's palm"; }
	if (xCase == 0.0f)
	{
		return qstr::off_hand_s_palm;
	}
	// if(xCase == 1) { return "off forearm"; }
	if (xCase == 1.0f)
	{
		return qstr::off_forearm;
	}
	// if(xCase == 2) { return "thigh"; }
	if (xCase == 2.0f)
	{
		return qstr::thigh;
	}
	// if(xCase == 3) { return "nail at the off forearm"; }
	if (xCase == 3.0f)
	{
		return qstr::nail_at_the_off_forearm;
	}
	// if(xCase == 5) { return "flare at the off forearm"; }
	if (xCase == 5.0f)
	{
		return qstr::flare_at_the_off_forearm;
	}
	// return "nail started inside the off forearm";
	return qstr::nail_started_inside_the_off_forearm;
}

// vr_selfshot_test.qc:88
Ent VR_SST_Flare (Ent p, glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Flare);
	int f;
	// entity oldSelf = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// entity f = VR_Flare_Launch(xFrom, xDir, cvar_hget(cvarh_vr_flaregun_speed), '0 0 0');
		f = qc::VR_Flare_Launch (game::self (),
		                         xFrom,
		                         xDir,
		                         qbi::cvar_hget (G->cvarh_vr_flaregun_speed),
		                         glm::vec3 (0.0f, 0.0f, 0.0f))
		        .ofs ();
		// VR_ShotLaunched(f, cVR_MainHand);
		qc::VR_ShotLaunched (game::self (), Ent (f), qk::cVR_MainHand);
		// setorigin(f, xFrom);
		bi::setorigin (Ent (f), xFrom);
		// self = oldSelf;
	}
	// return f;
	return Ent (f);
}

// vr_selfshot_test.qc:100
Ent VR_SST_Nail (Ent p, glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Nail);
	int n;
	// entity oldSelf = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// entity n = launch_spike(xFrom, xDir);
		n = qc::launch_spike (xFrom, xDir).ofs ();
		// VR_ShotLaunched(n, cVR_MainHand);
		qc::VR_ShotLaunched (game::self (), Ent (n), qk::cVR_MainHand);
		// setorigin(n, xFrom); // (where it starts: VR_ShotPlace moves it back only for something solid along the gun)
		bi::setorigin (Ent (n), xFrom);
		// self = oldSelf;
	}
	// return n;
	return Ent (n);
}

// vr_selfshot_test.qc:111
void VR_SST_Shoot (Ent p, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Shoot);
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// FireBullets(cVR_MainHand, 1, xDir, '0 0 0');
	qc::FireBullets (qk::cVR_MainHand, 1.0f, xDir, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self = oldSelf;
	// };
}

// vr_selfshot_test.qc:121
void VR_SST_Aimed (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Aimed);
	float t1 = F (77533); // (read before written on a path: the VM's slot)
	float part, ternary, ternary_77513, fh, headDmg, want, ternary_77523, frame0, firstFinished, firstFrame, fa, f, t0;
	int n, ternary_77512, grunt, firstNoise, guest;
	glm::vec3 muzzle, target, mid, m, head, v6, v7;
	// if(vr_sst_s == 0)
	if (G->vr_sst_s == 0.0f)
	{
		// p.health = 100;
		p.set (&qfields::health, 100.0f);
		// p.armorvalue = 0;
		p.set (&qfields::armorvalue, 0.0f);
		// if(selfhit_info(4) < 7)
		t0 = bi::selfhit_info (4.0f) < 7.0f;
		if (QI (t0))
		{
			// return; // (the body and both forearms posed: the next frames)
			return;
		}
		// VR_Test_Check(TRUE, sprintf("the drawn body: %g parts", selfhit_info(4)));
		bi::sprintf (qstr::the_drawn_body_g_parts, bi::selfhit_info (4.0f));
		qc::VR_Test_Check (1.0f, Str (QI (F (OFS_RETURN))));
		// vr_sst_case = 0;
		G->vr_sst_case = 0.0f;
		// VR_SST_To(1, 0);
		qc::VR_SST_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_sst_s == 1)
	if (G->vr_sst_s == 1.0f)
	{
		// p.health = 100;
		p.set (&qfields::health, 100.0f);
		// VR_SST_Mark(p);
		qc::VR_SST_Mark (p);
		// vector muzzle = VRGetMuzzlePos(cVR_MainHand);
		muzzle = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		// if(vr_sst_case <= 2)
		if (G->vr_sst_case <= 2.0f)
		{
			// vector target = selfhit_point(VR_SST_Part(vr_sst_case), VR_SST_Along(vr_sst_case));
			t0 = qc::VR_SST_Part (G->vr_sst_case);
			target = bi::selfhit_point (t0, qc::VR_SST_Along (G->vr_sst_case));
			// VR_SST_Shoot(p, normalize(target - muzzle));
			qc::VR_SST_Shoot (p, qbi::normalize (target - muzzle));
			// VR_SST_To(2, 0);
			qc::VR_SST_To (2.0f, 0.0f);
			// return;
			return;
		}
		// else if(vr_sst_case == 3)
		if (G->vr_sst_case == 3.0f)
		{
			// vr_sst_nail = VR_SST_Nail(p, muzzle, normalize(selfhit_point(QVR_SS_PART_OFF_FOREARM, 0.5) - muzzle));
			G->vr_sst_nail = qc::VR_SST_Nail (p,
			                                  muzzle,
			                                  qbi::normalize (bi::selfhit_point (qk::QVR_SS_PART_OFF_FOREARM, 0.5f) - muzzle));
			// VR_SST_To(2, 0);
			qc::VR_SST_To (2.0f, 0.0f);
			// return;
			return;
		}
		// else if(vr_sst_case == 5)
		if (G->vr_sst_case == 5.0f)
		{
			// vr_sst_nail = VR_SST_Flare(p, muzzle, normalize(selfhit_point(QVR_SS_PART_OFF_FOREARM, 0.5) - muzzle));
			G->vr_sst_nail = qc::VR_SST_Flare (p,
			                                   muzzle,
			                                   qbi::normalize (bi::selfhit_point (qk::QVR_SS_PART_OFF_FOREARM, 0.5f) - muzzle));
			// VR_SST_To(2, 0);
			qc::VR_SST_To (2.0f, 0.0f);
			// return;
			return;
		}
		// vector mid = selfhit_point(QVR_SS_PART_OFF_FOREARM, 0.5);
		mid = bi::selfhit_point (qk::QVR_SS_PART_OFF_FOREARM, 0.5f);
		// vr_sst_nail = VR_SST_Nail(p, mid, '0 0 1'); // (going up out of it)
		G->vr_sst_nail = qc::VR_SST_Nail (p, mid, glm::vec3 (0.0f, 0.0f, 1.0f));
		// VR_SST_To(2, 0);
		qc::VR_SST_To (2.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_sst_s == 2)
	if (G->vr_sst_s == 2.0f)
	{
		// float part = vr_sst_case <= 2 ? VR_SST_Part(vr_sst_case) : QVR_SS_PART_OFF_FOREARM;
		if (G->vr_sst_case <= 2.0f)
		{
			t0 = qc::VR_SST_Part (G->vr_sst_case);
			ternary = t0;
		}
		else
		{
			ternary = qk::QVR_SS_PART_OFF_FOREARM;
		}
		part = ternary;
		// if(vr_ss_hits == vr_sst_hits0)
		if (G->vr_ss_hits == G->vr_sst_hits0)
		{
			// return; // (a nail: its flight's next frames)
			return;
		}
		// if(selfhit_info(1) == vr_sst_wounds0)
		bi::selfhit_info (1.0f);
		if (F (OFS_RETURN) == G->vr_sst_wounds0)
		{
			// return; // (its wound: painted by the client the next frame)
			return;
		}
		// string n = VR_SST_Name(vr_sst_case);
		n = qc::VR_SST_Name (G->vr_sst_case).id ();
		// VR_Test_Check(vr_ss_part == part, sprintf("%s: struck part %g (aimed at %g)", n, vr_ss_part, part));
		t0 = G->vr_ss_part == part;
		bi::sprintf (qstr::s_struck_part_g_aimed_at, n, G->vr_ss_part, part);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_SST_Hp(p) < vr_sst_hp0, sprintf("%s: damage taken %g", n, vr_sst_hp0 - VR_SST_Hp(p)));
		F (OFS_RETURN) = qc::VR_SST_Hp (p);
		t0 = F (OFS_RETURN) < G->vr_sst_hp0;
		F (OFS_RETURN) = qc::VR_SST_Hp (p);
		t1 = G->vr_sst_hp0 - F (OFS_RETURN);
		bi::sprintf (qstr::s_damage_taken_g, n, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_sst_case == 0)
		if (G->vr_sst_case == 0.0f)
		{
			// vr_sst_palm = vr_sst_hp0 - VR_SST_Hp(p); // (the head's reference)
			F (OFS_RETURN) = qc::VR_SST_Hp (p);
			G->vr_sst_palm = G->vr_sst_hp0 - F (OFS_RETURN);
		}
		// if(part != QVR_SS_PART_LEGS)
		if (part != qk::QVR_SS_PART_LEGS)
		{
			// VR_Test_Check(vr_ss_felt > vr_sst_felt0 && vr_ss_felt_hand == cVR_OffHand,
			t0 = (G->vr_ss_felt > G->vr_sst_felt0) && (G->vr_ss_felt_hand == qk::cVR_OffHand);
			// sprintf("%s: the off hand buzzed (%g, hand %g)", n, vr_ss_felt - vr_sst_felt0, vr_ss_felt_hand));
			t1 = G->vr_ss_felt - G->vr_sst_felt0;
			bi::sprintf (qstr::s_the_off_hand_buzzed_g, n, t1, G->vr_ss_felt_hand);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// VR_Test_Check(selfhit_info(2) >= 0 && selfhit_info(2) < 1.5 && selfhit_info(3) == part,
		t0 = bi::selfhit_info (2.0f) >= 0.0f;
		if (QI (t0))
		{
			t1 = bi::selfhit_info (2.0f) < 1.5f;
		}
		t0 = (t0 && t1) && bi::selfhit_info (3.0f) == part;
		// sprintf("%s: wound %.2f units from the hit, on part %g", n, selfhit_info(2), selfhit_info(3)));
		t1 = bi::selfhit_info (2.0f);
		bi::sprintf (qstr::s_wound_2f_units_from_the, n, t1, bi::selfhit_info (3.0f));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_sst_case == 5)
		if (G->vr_sst_case == 5.0f)
		{
			// VR_Test_Check(p.burn_fire != world, sprintf("%s: you catch fire (vr_flare_burn %g)", n, cvar_hget(cvarh_vr_flare_burn)));
			t0 = E (p)->burn_fire != G->world;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flare_burn);
			bi::sprintf (qstr::s_you_catch_fire_vr_flare, n, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// if(p.burn_fire != world)
			if (E (p)->burn_fire != G->world)
			{
				// VR_Burn_Out(p.burn_fire, "the test"); // (the head's damage next: no burn in it)
				qc::VR_Burn_Out (E (p)->burn_fire, qstr::the_test);
			}
			// vr_sst_case++;
		}
		G->vr_sst_case = G->vr_sst_case + 1.0f;
		// if(vr_sst_case == 2 || vr_sst_case == 3)
		if ((G->vr_sst_case == 2.0f) || (G->vr_sst_case == 3.0f))
		{
			// localcmd(strcat(vr_sst_case == 2 ? VR_SST_THIGH_POSE : VR_SST_AIM_POSE, "\n"));
			if (G->vr_sst_case == 2.0f)
			{
				ternary_77512 = G->VR_SST_THIGH_POSE_;
			}
			else
			{
				ternary_77512 = G->VR_SST_AIM_POSE_;
			}
			bi::localcmd (bi::strcat (Str (ternary_77512), qstr::nl));
		}
		// VR_SST_To(vr_sst_case <= 5 ? 1 : 3, VR_SST_POSE_FRAMES);
		if (G->vr_sst_case <= 5.0f)
		{
			ternary_77513 = 1.0f;
		}
		else
		{
			ternary_77513 = 3.0f;
		}
		qc::VR_SST_To (ternary_77513, qk::VR_SST_POSE_FRAMES);
		// return;
		return;
	}
	// if(vr_sst_s == 3)
	if (G->vr_sst_s == 3.0f)
	{
		// vector m = VRGetMuzzlePos(cVR_MainHand);
		m = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		// vector head = selfhit_point(QVR_SS_PART_HEAD, 0.5);
		head = bi::selfhit_point (qk::QVR_SS_PART_HEAD, 0.5f);
		// makevectors(p.v_angle);
		bi::makevectors (E (p)->v_angle);
		// float fh = selfhit_segment(p, head + v_right * 24, head - v_right * 24, 0, 0);
		fh = bi::selfhit_segment (p, head + (G->v_right * 24.0f), head - (G->v_right * 24.0f), 0.0f, 0.0f);
		// VR_Test_Check(fh >= 0 && selfhit_info(0) == QVR_SS_PART_HEAD,
		t0 = fh >= 0.0f;
		if (QI (t0))
		{
			bi::selfhit_info (0.0f);
			t1 = F (OFS_RETURN) == qk::QVR_SS_PART_HEAD;
		}
		t0 = t0 && t1;
		// sprintf("a line through your own head: met (%g, part %g)", fh, selfhit_info(0)));
		bi::selfhit_info (0.0f);
		bi::sprintf (qstr::a_line_through_your_own_head, fh, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// p.health = 100;
		p.set (&qfields::health, 100.0f);
		// p.weaponframe = 2; // (mid-fire: player_pain skips its frames)
		p.set (&qfields::weaponframe, 2.0f);
		// p.pain_finished = 0;
		p.set (&qfields::pain_finished, 0.0f);
		// VR_SST_Mark(p);
		qc::VR_SST_Mark (p);
		// VR_SST_Shoot(p, normalize(head - m));
		qc::VR_SST_Shoot (p, qbi::normalize (head - m));
		// float headDmg = vr_sst_hp0 - VR_SST_Hp(p);
		F (OFS_RETURN) = qc::VR_SST_Hp (p);
		headDmg = G->vr_sst_hp0 - F (OFS_RETURN);
		// float want = 4 * cvar_hget(cvarh_vr_selfshot_damage) *
		t0 = 4.0f * qbi::cvar_hget (G->cvarh_vr_selfshot_damage);
		// (cvar_hget(cvarh_vr_positional_damage) ? cvar_hget(cvarh_vr_headshot_mult) : 1);
		t1 = qbi::cvar_hget (G->cvarh_vr_positional_damage) != 0.0f;
		if (QI (t1))
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_headshot_mult);
			ternary_77523 = t1;
		}
		else
		{
			ternary_77523 = 1.0f;
		}
		want = t0 * ternary_77523;
		// VR_Test_Check(vr_ss_hits > vr_sst_hits0 && vr_ss_part == QVR_SS_PART_HEAD,
		t0 = (G->vr_ss_hits > G->vr_sst_hits0) && (G->vr_ss_part == qk::QVR_SS_PART_HEAD);
		// sprintf("a shot at your head: struck part %g", vr_ss_part));
		bi::sprintf (qstr::a_shot_at_your_head_struck, G->vr_ss_part);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(fabs(headDmg - want) <= 1 && headDmg > vr_sst_palm,
		t0 = qbi::fabs (headDmg - want) <= 1.0f;
		t0 = t0 && (headDmg > G->vr_sst_palm);
		// vr_sst_palm));
		bi::sprintf (qstr::your_head_damage_g_a_pellet, headDmg, want, G->vr_sst_palm);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.pain_finished > time, sprintf("your head, mid-fire: the pain sound played (%s)", p.noise));
		t0 = E (p)->pain_finished > G->time;
		bi::sprintf (qstr::your_head_mid_fire_the_pain, E (p)->noise.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity grunt = spawn();
		grunt = bi::spawn ().ofs ();
		// grunt.classname = "monster_army";
		Ent (grunt).set (&qfields::classname, qstr::monster_army);
		// grunt.flags = FL_MONSTER;
		Ent (grunt).set (&qfields::flags, qk::FL_MONSTER);
		// p.health = 100;
		p.set (&qfields::health, 100.0f);
		// p.weaponframe = 3;
		p.set (&qfields::weaponframe, 3.0f);
		// p.pain_finished = 0;
		p.set (&qfields::pain_finished, 0.0f);
		// p.noise = "";
		p.set (&qfields::noise, qstr::empty);
		// float frame0 = p.frame;
		frame0 = E (p)->frame;
		// T_Damage(p, grunt, grunt, 1);
		qc::T_Damage (p, Ent (grunt), Ent (grunt), 1.0f);
		// string firstNoise = p.noise;
		firstNoise = E (p)->noise.id ();
		// float firstFinished = p.pain_finished;
		firstFinished = E (p)->pain_finished;
		// float firstFrame = p.frame;
		firstFrame = E (p)->frame;
		// p.noise = "none";
		p.set (&qfields::noise, qstr::none);
		// T_Damage(p, grunt, grunt, 1);
		qc::T_Damage (p, Ent (grunt), Ent (grunt), 1.0f);
		// remove(grunt);
		bi::remove (Ent (grunt));
		// VR_Test_Check(firstFinished > time && firstNoise != "" && firstFrame == frame0 && p.weaponframe == 3,
		t0 = (firstFinished > G->time) && QCPP_SNE (firstNoise, qstr::empty);
		t1 = firstFrame == frame0;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (p)->weaponframe == 3.0f;
		}
		t0 = t0 && t1;
		// firstFrame, frame0));
		bi::sprintf (qstr::a_grunt_s_hit_mid_fire, firstNoise, firstFrame, frame0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.noise == "none" && p.pain_finished == firstFinished,
		t0 = QCPP_SEQ (E (p)->noise, qstr::none);
		if (QI (t0))
		{
			t1 = E (p)->pain_finished == firstFinished;
		}
		t0 = t0 && t1;
		// sprintf("a second hit at once: rate-limited, not played again (%s)", p.noise));
		bi::sprintf (qstr::a_second_hit_at_once_rate, E (p)->noise.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// p.weaponframe = 0;
		p.set (&qfields::weaponframe, 0.0f);
		// p.health = 100;
		p.set (&qfields::health, 100.0f);
		// float fa = selfhit_segment(p, head + v_forward * 8, head + v_forward * 600, 0, 0);
		fa = bi::selfhit_segment (p, head + (G->v_forward * 8.0f), head + (G->v_forward * 600.0f), 0.0f, 0.0f);
		// VR_Test_Check(fa < 0, sprintf("a shot ahead from in front of your face: not met (%g)", fa));
		t0 = fa < 0.0f;
		bi::sprintf (qstr::a_shot_ahead_from_in_front, fa);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_selfshot", "0");
		bi::cvar_set (qstr::vr_selfshot, qstr::n0);
		// VR_SST_Mark(p);
		qc::VR_SST_Mark (p);
		// VR_SST_Shoot(p, normalize(selfhit_point(QVR_SS_PART_OFF_HAND, 0.6) - m));
		qc::VR_SST_Shoot (p, qbi::normalize (bi::selfhit_point (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.600000024f) - m));
		// VR_Test_Check(vr_ss_hits == vr_sst_hits0 && VR_SST_Hp(p) == vr_sst_hp0, "vr_selfshot 0: the palm shot does nothing");
		t0 = G->vr_ss_hits == G->vr_sst_hits0;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_SST_Hp (p);
			t1 = F (OFS_RETURN) == G->vr_sst_hp0;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::vr_selfshot_0_the_palm_shot);
		// cvar_set("vr_selfshot", "1");
		bi::cvar_set (qstr::vr_selfshot, qstr::n1);
		// entity guest = spawn();
		guest = bi::spawn ().ofs ();
		// guest.flags = FL_CLIENT;
		Ent (guest).set (&qfields::flags, qk::FL_CLIENT);
		// float f = selfhit_segment(guest, m, selfhit_point(QVR_SS_PART_OFF_HAND, 0.6) + (selfhit_point(QVR_SS_PART_OFF_HAND, 0.6) - m), 0, 0);
		v6 = bi::selfhit_point (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.600000024f);
		v7 = bi::selfhit_point (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.600000024f) - m;
		f = bi::selfhit_segment (Ent (guest), m, v6 + v7, 0.0f, 0.0f);
		// remove(guest);
		bi::remove (Ent (guest));
		// VR_Test_Check(f < 0, sprintf("another player's segment through your hand: not met (%g)", f));
		t0 = f < 0.0f;
		bi::sprintf (qstr::another_player_s_segment_through_your, f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_SST_End();
		qc::VR_SST_End ();
	}
	// };
}

// vr_selfshot_test.qc:276
Str VR_SST_Pose (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Pose);
	// if(xCase == 0) { return "vr_mock_hand main 0.2 1.2 -0.4 70 0 0; vr_mock_hand off -0.25 1.0 -0.2 70 0 0"; } // one hand forward
	if (xCase == 0.0f)
	{
		return qstr::vr_mock_hand_main_0_2;
	}
	// if(xCase == 1) { return "vr_mock_hand main 0.15 1.25 -0.45 70 0 0; vr_mock_hand off -0.15 1.25 -0.45 70 0 0"; } // dual, side by side
	if (xCase == 1.0f)
	{
		return qstr::vr_mock_hand_main_0_15;
	}
	// if(xCase == 2) { return "vr_mock_hand main -0.1 1.22 -0.42 70 0 0; vr_mock_hand off 0.1 1.15 -0.38 70 0 0"; } // dual, arms crossed
	if (xCase == 2.0f)
	{
		return qstr::vr_mock_hand_main_0_1;
	}
	// if(xCase == 3) { return "vr_mock_hand main 0.05 1.2 -0.4 70 0 0; vr_mock_hand off 0.03 1.16 -0.37 70 0 0"; } // the off hand cupping the grip
	if (xCase == 3.0f)
	{
		return qstr::vr_mock_hand_main_0_05;
	}
	// if(xCase == 4) { return "vr_mock_hand main 0.2 1.1 -0.4 25 0 0; vr_mock_hand off -0.2 1.1 -0.4 25 0 0"; } // pointing down ahead
	if (xCase == 4.0f)
	{
		return qstr::vr_mock_hand_main_0_2_2;
	}
	// if(xCase == 5) { return "vr_mock_hand main 0.2 1.25 -0.4 105 0 0; vr_mock_hand off -0.2 1.25 -0.4 105 0 0"; } // kicked up (recoil)
	if (xCase == 5.0f)
	{
		return qstr::vr_mock_hand_main_0_2_3;
	}
	// if(xCase == 6) { return "vr_mock_hand main 0.22 0.95 -0.25 70 0 0; vr_mock_hand off -0.22 0.95 -0.25 70 0 0"; } // from the hip
	if (xCase == 6.0f)
	{
		return qstr::vr_mock_hand_main_0_22;
	}
	// if(xCase == 7) { return "vr_mock_hand main 0.35 1.2 -0.25 70 -60 0; vr_mock_hand off -0.35 1.2 -0.25 70 60 0"; } // turned out
	if (xCase == 7.0f)
	{
		return qstr::vr_mock_hand_main_0_35;
	}
	// if(xCase == 8) { return "vr_mock_hand main 0.2 1.25 -0.45 70 25 0; vr_mock_hand off -0.2 1.0 -0.25 50 -25 0"; } // turned in, the other low
	if (xCase == 8.0f)
	{
		return qstr::vr_mock_hand_main_0_2_4;
	}
	// if(xCase == 9) { return "vr_mock_hand main 0.2 1.1 -0.35 0 0 0; vr_mock_hand off -0.25 1.0 -0.15 0 0 0"; } // at the floor ahead of the feet
	if (xCase == 9.0f)
	{
		return qstr::vr_mock_hand_main_0_2_5;
	}
	// return "";
	return qstr::empty;
}

// vr_selfshot_test.qc:293
void VR_SST_FireHand (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_FireHand);
	int n;
	glm::vec3 fwd, muzzle;
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// vector fwd = VRGetWeaponFireRotFwd(xHand);
	fwd = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	// vector muzzle = VRGetMuzzlePos(xHand);
	muzzle = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	         (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	// FireBullets(xHand, 6, fwd, '0.04 0.04 0');
	qc::FireBullets (xHand, 6.0f, fwd, glm::vec3 (0.0399999991f, 0.0399999991f, 0.0f));
	// entity n = launch_spike(muzzle, fwd);
	n = qc::launch_spike (muzzle, fwd).ofs ();
	// VR_ShotLaunched(n, xHand);
	qc::VR_ShotLaunched (game::self (), Ent (n), xHand);
	// vr_sst_nail = n;
	G->vr_sst_nail = Ent (n);
	// VR_SelfShot_Segment(p, xHand, muzzle, muzzle + fwd * 600);
	qc::VR_SelfShot_Segment (p, xHand, muzzle, muzzle + (fwd * 600.0f));
	// self = oldSelf;
	// };
}

// vr_selfshot_test.qc:308
void VR_SST_Ordinary (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SST_Ordinary);
	float before, aOn, bOn, t0;
	int mainNail, a, b;
	// if(vr_sst_s == 0)
	if (G->vr_sst_s == 0.0f)
	{
		// p.health = 100;
		p.set (&qfields::health, 100.0f);
		// if(vr_sst_case == 0)
		if (G->vr_sst_case == 0.0f)
		{
			// vr_sst_hits0 = vr_ss_hits;
			G->vr_sst_hits0 = G->vr_ss_hits;
		}
		// localcmd(strcat(VR_SST_Pose(vr_sst_case), "\n"));
		bi::localcmd (bi::strcat (Str (QI (qc::VR_SST_Pose (G->vr_sst_case).bits ())), qstr::nl));
		// VR_SST_To(1, VR_SST_POSE_FRAMES);
		qc::VR_SST_To (1.0f, qk::VR_SST_POSE_FRAMES);
		// return;
		return;
	}
	// if(vr_sst_s == 1)
	if (G->vr_sst_s == 1.0f)
	{
		// p.health = 100;
		p.set (&qfields::health, 100.0f);
		// if(selfhit_info(4) < 7)
		t0 = bi::selfhit_info (4.0f) < 7.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// float before = vr_ss_hits;
		before = G->vr_ss_hits;
		// VR_SST_FireHand(p, cVR_MainHand);
		qc::VR_SST_FireHand (p, qk::cVR_MainHand);
		// entity mainNail = vr_sst_nail;
		mainNail = G->vr_sst_nail.ofs ();
		// VR_SST_FireHand(p, cVR_OffHand);
		qc::VR_SST_FireHand (p, qk::cVR_OffHand);
		// vr_sst_nail.enemy = mainNail; // (both awaited)
		G->vr_sst_nail.set (&qfields::enemy, Ent (mainNail));
		// if(vr_ss_hits != before)
		if (G->vr_ss_hits != before)
		{
			// VR_Test_Check(FALSE, sprintf("pose %g: a hitscan self-hit (part %g at %v)", vr_sst_case, vr_ss_part, vr_ss_at));
			bi::sprintf (qstr::pose_g_a_hitscan_self_hit, G->vr_sst_case, G->vr_ss_part, G->vr_ss_at);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		}
		// VR_SST_To(2, 0);
		qc::VR_SST_To (2.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_sst_s == 2)
	if (G->vr_sst_s == 2.0f)
	{
		// entity a = vr_sst_nail, b = vr_sst_nail.enemy;
		a = G->vr_sst_nail.ofs ();
		b = E (G->vr_sst_nail)->enemy.ofs ();
		// float aOn = a.classname == "spike" && vlen(a.origin - p.origin) < 96;
		aOn = QCPP_SEQ (E (a)->classname, qstr::spike) && qbi::vlen (E (a)->origin - E (p)->origin) < 96.0f;
		// float bOn = b.classname == "spike" && vlen(b.origin - p.origin) < 96;
		bOn = QCPP_SEQ (E (b)->classname, qstr::spike) && qbi::vlen (E (b)->origin - E (p)->origin) < 96.0f;
		// if(aOn || bOn)
		if (aOn || bOn)
		{
			// return;
			return;
		}
		// vr_sst_case++;
		G->vr_sst_case = G->vr_sst_case + 1.0f;
		// if(vr_sst_case < VR_SST_POSES)
		if (G->vr_sst_case < qk::VR_SST_POSES)
		{
			// VR_SST_To(0, 0);
			qc::VR_SST_To (0.0f, 0.0f);
			// return;
			return;
		}
		// VR_Test_Check(vr_ss_hits == vr_sst_hits0,
		t0 = G->vr_ss_hits == G->vr_sst_hits0;
		// vr_ss_hits - vr_sst_hits0));
		bi::sprintf (qstr::ordinary_firing_g_poses_both_hands, 10.0f, G->vr_ss_hits - G->vr_sst_hits0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_SST_End();
		qc::VR_SST_End ();
	}
	// };
}

// vr_selfshot_test.qc:363
void VR_SelfShotTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShotTest_Frame);
	float ask;
	int p;
	// float ask = cvar_hget(cvarh_vr_selfshot_test);
	ask = qbi::cvar_hget (G->cvarh_vr_selfshot_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(vr_sst_on != ask)
	if (G->vr_sst_on != ask)
	{
		// VR_Test_Begin("selfshot");
		qc::VR_Test_Begin (qstr::selfshot);
		// vr_sst_on = ask;
		G->vr_sst_on = ask;
		// vr_sst_case = 0;
		G->vr_sst_case = 0.0f;
		// localcmd(sprintf("vr_selfshot 1; %s\n", VR_SST_AIM_POSE)); // (the ordinary poses set their own)
		bi::localcmd (bi::sprintf (qstr::vr_selfshot_1_s_nl, G->VR_SST_AIM_POSE_));
		// VR_SST_To(0, VR_SST_POSE_FRAMES);
		qc::VR_SST_To (0.0f, qk::VR_SST_POSE_FRAMES);
	}
	// if(vr_sst_wait > 0)
	if (G->vr_sst_wait > 0.0f)
	{
		// vr_sst_wait = vr_sst_wait - 1;
		G->vr_sst_wait = G->vr_sst_wait - 1.0f;
		// return;
		return;
	}
	// if(time - vr_sst_t0 > VR_SST_GIVEUP)
	if ((G->time - G->vr_sst_t0) > qk::VR_SST_GIVEUP)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: test %g, case %g, state %g", ask, vr_sst_case, vr_sst_s));
		bi::sprintf (qstr::timed_out_test_g_case_g, ask, G->vr_sst_case, G->vr_sst_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_SST_End();
		qc::VR_SST_End ();
		// return;
		return;
	}
	// entity oldSelf = self;
	// self = p; // (the hands' getters read self)
	const SelfScope selfScope {Ent (p)};
	// if(ask == 1) { VR_SST_Aimed(p); }
	if (ask == 1.0f)
	{
		qc::VR_SST_Aimed (Ent (p));
		// else if(ask == 2) { VR_SST_Ordinary(p); }
	}
	else if (ask == 2.0f)
	{
		qc::VR_SST_Ordinary (Ent (p));
		// else { VR_SST_End(); }
	}
	else
	{
		qc::VR_SST_End ();
		// self = oldSelf;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SST_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_SST_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SST_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_SST_End ();
	QCPP_DONEG ();
}
void VR_SST_Hp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SST_Hp (Ent (I (OFS_PARM0)));
}
void VR_SST_Mark ()
{
	float* const qg = qcvm->globals;
	qc::VR_SST_Mark (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SST_Part ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SST_Part (F (OFS_PARM0));
}
void VR_SST_Along ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SST_Along (F (OFS_PARM0));
}
void VR_SST_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SST_Name (F (OFS_PARM0)).id ();
}
void VR_SST_Flare ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SST_Flare (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_SST_Nail ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SST_Nail (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_SST_Shoot ()
{
	float* const qg = qcvm->globals;
	qc::VR_SST_Shoot (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SST_Aimed ()
{
	float* const qg = qcvm->globals;
	qc::VR_SST_Aimed (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SST_Pose ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_SST_Pose (F (OFS_PARM0)).id ();
}
void VR_SST_FireHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_SST_FireHand (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SST_Ordinary ()
{
	float* const qg = qcvm->globals;
	qc::VR_SST_Ordinary (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SelfShotTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_SelfShotTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
