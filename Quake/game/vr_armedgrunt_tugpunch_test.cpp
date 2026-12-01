// vr_armedgrunt_tugpunch_test.cpp -- the game code of QuakeC's vr_armedgrunt_tugpunch_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedgrunt_tugpunch_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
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
	int p, g_, ternary, ro, ternary_77506, t4;
	glm::vec3 ds;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	Ent (p).set (&qfields::flags,
	             (float)((int)(float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                     (int)G->VR_HANDGUARD_MAIN_));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agtp_yank = cvar_hget(cvarh_vr_agrunt_disarm_yank);
		G->vr_agtp_yank = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab by the hands' own touches: the test's grab)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// VR_AGT_NeedsDrawn();
		qc::VR_AGT_NeedsDrawn ();
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// p.weapon2 = WID_FIST;
		Ent (p).set (&qfields::weapon2, 0.0f);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_pull_off", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 60.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 5) { return; }
	if ((G->time < G->vr_agt_until) && (G->vr_agt_step != 5.0f))
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// vr_agtp_s0 = VR_AGK_TugStretch(g); // (no tug yet: 1)
		G->vr_agtp_s0 = qc::VR_AGK_TugStretch (Ent (g_));
		// VR_AGPT_ToHand(g, p);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.15;
		G->vr_agt_until = G->time + 0.150000006f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// VR_AG_GrabBy(g, p, cVR_MainHand);
		qc::VR_AG_GrabBy (Ent (g_), Ent (p), G->TRUE_);
		// VR_AGT_Check(sprintf("tugpunch: your main hand holds its gun: tug %g", g.vr_ag_tug_pl == p), g.vr_ag_tug_pl == p);
		bi::sprintf (qstr::tugpunch_your_main_hand_holds_its, float (E (g_)->vr_ag_tug_pl.ofs () == p));
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_tug_pl.ofs () == p));
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// vr_agtp_mid = (vr_ag_wa + vr_ag_wb) * 0.5;
		G->vr_agtp_mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		// makevectors('0 1 0' * p.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// VR_AGTP_Xyz(vr_agtp_mid - v_right * 28)));
		I (OFS_RETURN) = qc::VR_AGTP_Xyz (G->vr_agtp_mid - (G->v_right * 28.0f)).id ();
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl, F (OFS_RETURN)));
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// VR_AGT_Check(sprintf("tugpunch: held 0.3 s, the fist beside it: tug %g, second hand %g, it holds %s", g.vr_ag_tug_pl == p,
		t3 = E (g_)->vr_ag_tug_pl.ofs () == p;
		// g.vr_ag_tug_two, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_tug_pl == p && g.vr_ag_prop != world &&
		if (E (g_)->vr_ag_prop)
		{
			ternary = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
		}
		bi::sprintf (qstr::tugpunch_held_0_3_s_the, t3, E (g_)->vr_ag_tug_two, ternary);
		t3 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t4 = QI (F (OFS_RETURN));
		if (QI (t3))
		{
			t5 = QI (E (g_)->vr_ag_prop != G->world);
		}
		t3 = t3 && QF (t5);
		if (QI (t3))
		{
			// !g.vr_ag_tug_two);
			t5 = QI (!E (g_)->vr_ag_tug_two);
		}
		qc::VR_AGT_Check (Str (t4), float (t3 && QF (t5)));
		// VR_AGT_Check(sprintf("tugpunch: no tug IK stretch before the grab (x%.3f)", vr_agtp_s0), vr_agtp_s0 == 1);
		bi::sprintf (qstr::tugpunch_no_tug_ik_stretch_before, G->vr_agtp_s0);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agtp_s0 == 1.0f));
		// vector ds = weapondrawnpose(g, cVR_MainHand, 39);
		ds = bi::weapondrawnpose (Ent (g_), G->TRUE_, 39.0f);
		// "the held point %.2f units from your hand (%.2f without)", g.vr_agk_tugw, vr_agk_tugs, ds_x, ds_y, ds_z),
		bi::sprintf (qstr::tugpunch_the_tug_s_arm_stretch, E (g_)->vr_agk_tugw, G->vr_agk_tugs, ds.x, ds.y, ds.z);
		// g.vr_agk_tugw > 0.99 && ds_x > 1 && ds_y < ds_z);
		t3 = (E (g_)->vr_agk_tugw > 0.99000001f) && (ds.x > 1.0f);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t3 && (ds.y < ds.z)));
		// string ro = VR_AG_TugReadout(g);
		ro = qc::VR_AG_TugReadout (Ent (g_)).id ();
		// VR_AGT_Print(sprintf("tugpunch: the tug readout: %s", ro));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::tugpunch_the_tug_readout_s, ro).bits ())));
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// vr_agtp_mid = (vr_ag_wa + vr_ag_wb) * 0.5;
		G->vr_agtp_mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		// makevectors('0 1 0' * p.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// localcmd(sprintf("vr_mock_hand_glide 0.2\nvr_mock_hand_to off %s\n", VR_AGTP_Xyz(vr_agtp_mid + v_right * 10)));
		bi::localcmd (
		    bi::sprintf (qstr::vr_mock_hand_glide_0_2, qc::VR_AGTP_Xyz (G->vr_agtp_mid + (G->v_right * 10.0f)).bits ()));
		// vr_agtp_frames = 0;
		G->vr_agtp_frames = 0.0f;
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// vr_agtp_frames = vr_agtp_frames + 1;
		G->vr_agtp_frames = G->vr_agtp_frames + 1.0f;
		// if(g.vr_ag_prop && time < vr_agt_until)
		if (E (g_)->vr_ag_prop.bits () && (G->time < G->vr_agt_until))
		{
			// return;
			return;
		}
		// "hand %g (%s; strike: %s)", vr_agtp_frames, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing",
		if (E (g_)->vr_ag_prop)
		{
			ternary_77506 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77506 = qstr::nothing.id ();
			// VR_AGT_Name(p.weapon), g.vr_ag_tug_two, vr_ag_tug_why, vr_ag_strike_why), !g.vr_ag_prop && p.weapon == WID_SHOTGUN);
		}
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
		// localcmd("vr_mock_button off grip 0\nvr_mock_hand_glide 0\n");
		bi::localcmd (qstr::vr_mock_button_off_grip_0);
		// cvar_set("vr_agrunt_disarm_yank", ftos(vr_agtp_yank));
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, Str (QI (bi::ftos (G->vr_agtp_yank).bits ())));
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET));
		t3 = E (p)->flags - (float)((int)E (p)->flags & (int)192.0f);
		Ent (p).set (&qfields::flags, t3);
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGTP_Xyz ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGTP_Xyz (QV (OFS_PARM0)).id ();
}
void VR_AGTP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTP_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
