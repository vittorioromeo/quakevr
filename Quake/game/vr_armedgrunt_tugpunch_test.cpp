// vr_armedgrunt_tugpunch_test.cpp -- the game code of QuakeC's vr_armedgrunt_tugpunch_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedgrunt_tugpunch_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGTP_Xyz = 20992;
constexpr int VR_AGTP_Frame = 20993;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm g_g_g {71196}; // "%g %g %g"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm tugpunch_held_0_3_s_the {72981}; // "tugpunch: held 0.3 s, the fist beside it: tug %g, second ..."
constexpr game::StrImm tugpunch_no_tug_ik_stretch_before {72982}; // "tugpunch: no tug IK stretch before the grab (x%.3f)"
constexpr game::StrImm tugpunch_the_other_fist_s_punch {72986}; // "tugpunch: the other fist's punch (%g frames): the grunt h..."
constexpr game::StrImm tugpunch_the_tug_readout_s {72984}; // "tugpunch: the tug readout: %s"
constexpr game::StrImm tugpunch_the_tug_s_arm_stretch {72983}; // "tugpunch: the tug's arm stretch in the physical tug: shar..."
constexpr game::StrImm tugpunch_your_main_hand_holds_its {72979}; // "tugpunch: your main hand holds its gun: tug %g"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_mock_button_off_grip_0 {72987}; // "vr_mock_button off grip 0\nvr_mock_hand_glide 0\n"
constexpr game::StrImm vr_mock_hand_glide_0_2 {72985}; // "vr_mock_hand_glide 0.2\nvr_mock_hand_to off %s\n"
constexpr game::StrImm vr_mock_hand_glide_0_nl {72980}; // "vr_mock_hand_glide 0\nvr_mock_hand_to off %s\nvr_mock_but..."
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_mock_hand_pull_off {72958}; // "vr_mock_hand_pull_off"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_tugpunch_test.qc:16
Str VR_AGTP_Xyz (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTP_Xyz);
	// string(vector v) VR_AGTP_Xyz = { return sprintf("%g %g %g", v_x, v_y, v_z); };
	return bi::sprintf (qstr::g_g_g, v.x, v.y, v.z);
}

// vr_armedgrunt_tugpunch_test.qc:19
void VR_AGTP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTP_Frame);
	float t3;
	int t5 = I (87702); // (read before written on a path: the VM's slot)
	int t4;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	Ent (p).set (&qfields::flags, (float)((int)(float)((int)E (p)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET));
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agtp_yank = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
		// (no grab by the hands' own touches: the test's grab)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		qc::VR_AGT_NeedsDrawn ();
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		Ent (p).set (&qfields::weapon2, WID_FIST);
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 1.0f;
		return;
	}
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 5.0f))
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGT_Hunt (Ent (g_));
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		// (no tug yet: 1)
		G->vr_agtp_s0 = qc::VR_AGK_TugStretch (Ent (g_));
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 0.150000006f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		qc::VR_AG_GrabBy (Ent (g_), Ent (p), qk::cVR_MainHand);
		bi::sprintf (qstr::tugpunch_your_main_hand_holds_its, float (E (g_)->vr_ag_tug_pl.ofs () == p));
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_tug_pl.ofs () == p));
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		G->vr_agtp_mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		int t90 = qc::VR_AGTP_Xyz (G->vr_agtp_mid - (G->v_right * 28.0f)).id ();
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl, QF (t90)));
		G->vr_agt_step = 4.0f;
		G->vr_agt_until = G->time + 0.300000012f;
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		bi::sprintf (qstr::tugpunch_held_0_3_s_the,
		             float (E (g_)->vr_ag_tug_pl.ofs () == p),
		             E (g_)->vr_ag_tug_two,
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id ());
		t3 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t4 = QI (F (OFS_RETURN));
		if (QI (t3))
		{
			t5 = QI (E (g_)->vr_ag_prop != G->world);
		}
		t3 = t3 && QF (t5);
		if (QI (t3))
		{
			t5 = QI (!E (g_)->vr_ag_tug_two);
		}
		qc::VR_AGT_Check (Str (t4), float (t3 && QF (t5)));
		bi::sprintf (qstr::tugpunch_no_tug_ik_stretch_before, G->vr_agtp_s0);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agtp_s0 == 1.0f));
		glm::vec3 ds = bi::weapondrawnpose (Ent (g_), qk::cVR_MainHand, 39.0f);
		bi::sprintf (qstr::tugpunch_the_tug_s_arm_stretch, E (g_)->vr_agk_tugw, G->vr_agk_tugs, ds.x, ds.y, ds.z);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
		                  float ((E (g_)->vr_agk_tugw > 0.99000001f) && (ds.x > 1.0f) && (ds.y < ds.z)));
		int ro = qc::VR_AG_TugReadout (Ent (g_)).id ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::tugpunch_the_tug_readout_s, ro).bits ())));
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		G->vr_agtp_mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		bi::localcmd (
		    bi::sprintf (qstr::vr_mock_hand_glide_0_2, qc::VR_AGTP_Xyz (G->vr_agtp_mid + (G->v_right * 10.0f)).bits ()));
		G->vr_agtp_frames = 0.0f;
		G->vr_agt_step = 5.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		G->vr_agtp_frames = G->vr_agtp_frames + 1.0f;
		if (E (g_)->vr_ag_prop.bits () && (G->time < G->vr_agt_until))
		{
			return;
		}
		// VR_AGT_Name(p.weapon), g.vr_ag_tug_two, vr_ag_tug_why, vr_ag_strike_why), !g.vr_ag_prop && p.weapon == WID_SHOTGUN);
		int ternary_77506 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id ();
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
		bi::sprintf (qstr::tugpunch_the_other_fist_s_punch,
		             G->vr_agtp_frames,
		             ternary_77506,
		             F (OFS_RETURN),
		             E (g_)->vr_ag_tug_two,
		             G->vr_ag_tug_why,
		             G->vr_ag_strike_why);
		t3 = QCPP_ENOT (E (g_)->vr_ag_prop);
		t4 = QI (F (OFS_RETURN));
		if (QI (t3))
		{
			t5 = QI (E (p)->weapon == 4.0f);
		}
		qc::VR_AGT_Check (Str (t4), float (t3 && QF (t5)));
		bi::localcmd (qstr::vr_mock_button_off_grip_0);
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, Str (QI (bi::ftos (G->vr_agtp_yank).bits ())));
		qc::VR_AGT_Remove (Ent (g_));
		G->vr_agt_grunt = G->world;
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)192.0f));
		G->vr_agt_step = 0.0f;
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
