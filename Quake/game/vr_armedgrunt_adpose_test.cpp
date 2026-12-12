// vr_armedgrunt_adpose_test.cpp -- the game code of QuakeC's vr_armedgrunt_adpose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedgrunt_adpose_test.h"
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
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGAP_Set = 21622;
constexpr int VR_AGAP_Key = 21623;
constexpr int VR_AGAP_End = 21624;
constexpr int VR_AGAP_Fail = 21625;
constexpr int VR_AGAP_Frame = 21626;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm adkey_g_g_g_g_v {75276}; // "adkey %g %g %g %g %v %v %v"
constexpr game::StrImm adpose {75271}; // "adpose"
constexpr game::StrImm adpose_g_keys_held_on_ad {75269}; // "adpose: %g keys held on AD's knights"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm keys_held {75270}; // "keys held"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm n1_2 {54853}; // "1"
constexpr game::StrImm needs_ad_s_data_vr_campaign {75272}; // "needs AD's data (vr_campaign_native ad first)"
constexpr game::StrImm row_g_set_g_its_subject {75273}; // "row %g set %g: its subject gone"
constexpr game::StrImm s_reach_short_right_2f_left {75275}; // "%s: reach short right %.2f left %.2f, off its second grip..."
constexpr game::StrImm tag_g_row_g_s_class {75274}; // "tag %g: row %g %s class %g pose %g phase %g"
constexpr game::StrImm tag_g_row_g_set_g {75277}; // "tag %g (row %g set %g class %g pose %g phase %g): timed o..."
constexpr game::StrImm vr_agrunt_freeze {51281}; // "vr_agrunt_freeze"
constexpr game::StrImm vr_agrunt_ik_err_nl {72446}; // "vr_agrunt_ik_err\n"
constexpr game::StrImm vr_agrunt_ik_tag {72445}; // "vr_agrunt_ik_tag"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
// (bugsweep) His promoted crossbow knight Second grip (5d700748e: turned -2.2 -0.5 -40.2, the death guard's unturned)
// leaves the off hand of the crossbow knight's shove keys (pose 20; tag 804, the laser cannon's first, 3.63) further
// off its grip than VR_AGAP_TOL: intended, so these keys' off hand gets VR_AGAP_TOL_SECOND's 4.5.
constexpr float xbowRow = 5.0f, shovePose = 20.0f, xbowShoveOffTol = 4.5f;
} // namespace

namespace qc
{

// vr_armedgrunt_adpose_test.qc:37
float VR_AGAP_Set (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_Set);
	// vr_agap_w2 = 0;
	G->vr_agap_w2 = 0.0f;
	// if(s == 0) { return -1; }
	if (s == 0.0f)
	{
		return -1.0f;
	}
	// if(s == 1) { return WID_SWORD; }
	if (s == 1.0f)
	{
		return 13.0f;
	}
	// if(s == 2) { return WID_AXE; }
	if (s == 2.0f)
	{
		return 2.0f;
	}
	// if(s == 3) { return WID_SHOTGUN; }
	if (s == 3.0f)
	{
		return 4.0f;
	}
	// if(s == 4) { return WID_NAILPISTOL; }
	if (s == 4.0f)
	{
		return 29.0f;
	}
	// if(s == 5) { return WID_ROCKET_LAUNCHER; }
	if (s == 5.0f)
	{
		return 10.0f;
	}
	// if(s == 6) { return WID_LASER_CANNON; }
	if (s == 6.0f)
	{
		return 12.0f;
	}
	// if(s == 7) { vr_agap_w2 = WID_SHOTGUN; return WID_SHOTGUN; }
	if (s == 7.0f)
	{
		G->vr_agap_w2 = 4.0f;
		return 4.0f;
	}
	// if(s == 8) { vr_agap_w2 = WID_AXE; return WID_AXE; }
	if (s == 8.0f)
	{
		G->vr_agap_w2 = 2.0f;
		return 2.0f;
	}
	// return WID_CHAINSAW;
	return 14.0f;
}

// vr_armedgrunt_adpose_test.qc:55
float VR_AGAP_Key (float cls_, float armed, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_Key);
	float first, n, s, ternary;
	// vr_agap_phase = 0;
	G->vr_agap_phase = 0.0f;
	// if(i < 3) { vr_agap_pose = i; return TRUE; } // Carry, Aim, Run
	if (i < 3.0f)
	{
		G->vr_agap_pose = i;
		return G->TRUE_;
	}
	// i = i - 3;
	i = i - 3.0f;
	// if(armed)
	if (armed != 0.0f)
	{
		// if(i == 0) { vr_agap_pose = VR_AGK_PICKUP; return TRUE; }
		if (i == 0.0f)
		{
			G->vr_agap_pose = 3.0f;
			return G->TRUE_;
		}
		// i = i - 1;
		i = i - 1.0f;
	}
	// float first = 0;
	first = 0.0f;
	// float n = 0;
	n = 0.0f;
	// if(cls == VR_AGK_FISTS) { first = VR_AGK_JAB; n = 4; }
	if (cls_ == 0.0f)
	{
		first = 10.0f;
		n = 4.0f;
		// else if(cls == VR_AGK_MELEE2 || (cls >= VR_AGK_SWORD && cls <= VR_AGK_HAMMER)) { first = VR_AGK_OVERHEAD; n = 4; }
	}
	else if ((cls_ == 3.0f) || ((cls_ >= 23.0f) && (cls_ <= 25.0f)))
	{
		first = 14.0f;
		n = 4.0f;
		// else if(cls == VR_AGK_TWOMELEE) { first = VR_AGK_OVERHEAD; n = 5; } // (the scissor, VR_AGK_DUAL, after the four)
	}
	else if (cls_ == 5.0f)
	{
		first = 14.0f;
		n = 5.0f;
		// else if(cls == VR_AGK_SAW) { first = VR_AGK_SAWTHRUST; n = 1; }
	}
	else if (cls_ == 4.0f)
	{
		first = 18.0f;
		n = 1.0f;
	}
	// float s = floor(i / 3);
	s = qbi::floor (i / 3.0f);
	// vr_agap_phase = i - s * 3;
	G->vr_agap_phase = i - (s * 3.0f);
	// if(s < n)
	if (s < n)
	{
		// vr_agap_pose = (cls == VR_AGK_TWOMELEE && s == 4) ? VR_AGK_DUAL : first + s;
		if ((cls_ == 5.0f) && (s == 4.0f))
		{
			ternary = 19.0f;
		}
		else
		{
			ternary = first + s;
		}
		G->vr_agap_pose = ternary;
		// return TRUE;
		return G->TRUE_;
	}
	// if(s == n)
	if (s == n)
	{
		// vr_agap_pose = VR_AGK_SHOVE;
		G->vr_agap_pose = 20.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_adpose_test.qc:87
void VR_AGAP_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_End);
	int t0 = I (87731); // (read before written on a path: the VM's slot)
	// if(vr_agt_grunt && vr_agt_grunt.classname != "") { VR_AGT_Remove(vr_agt_grunt); }
	if (G->vr_agt_grunt)
	{
		t0 = QI (QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty));
	}
	if (G->vr_agt_grunt.bits () && QF (t0))
	{
		qc::VR_AGT_Remove (G->vr_agt_grunt);
	}
	// vr_agk_test_hold = 0;
	G->vr_agk_test_hold = 0.0f;
	// vr_agk_test_phase = 0;
	G->vr_agk_test_phase = 0.0f;
	// cvar_set("vr_agrunt_ik_tag", "-1");
	bi::cvar_set (qstr::vr_agrunt_ik_tag, qstr::n1);
	// cvar_set("vr_agrunt_freeze", "0");
	bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
	// cvar_set("vr_agrunt_test_kind", "0");
	bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
	// vr_agt_player.flags = vr_agt_player.flags - (vr_agt_player.flags & FL_GODMODE);
	t0 = QI (E (G->vr_agt_player)->flags -
	         (float)((int)E (G->vr_agt_player)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	G->vr_agt_player.set (&qfields::flags, QF (t0));
	// VR_AGT_Print(sprintf("adpose: %g keys held on AD's knights", vr_agap_keys));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::adpose_g_keys_held_on_ad, G->vr_agap_keys).bits ())));
	// VR_Test_Check(vr_agap_keys > 0, "keys held");
	qc::VR_Test_Check (float (G->vr_agap_keys > 0.0f), qstr::keys_held);
	// vr_agap_step = 0;
	G->vr_agap_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_adpose_test.qc:102
void VR_AGAP_Fail (Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_Fail);
	// VR_Test_Check(FALSE, what);
	qc::VR_Test_Check (G->cVR_OffHand, what);
	// };
}

// vr_armedgrunt_adpose_test.qc:107
void VR_AGAP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_Frame);
	float t5 = F (87733); // (read before written on a path: the VM's slot)
	float ternary, ternary_77501, w1, cls_, tag, take, tol, ternary_77511, ok, drawn, ternary_77521, t0;
	int pl, g_, what, t1;
	glm::vec3 m, r, l, v0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// pl.flags = pl.flags | FL_GODMODE | FL_NOTARGET;
	t1 = QCPP_ADDRESS (pl, fld::flags, 769768);
	QCPP_STOREP (t1,
	             QI ((float)((int)(float)((int)E (pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                         (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agap_step == 0)
	if (G->vr_agap_step == 0.0f)
	{
		// vr_agap_row = 0;
		G->vr_agap_row = 0.0f;
		// vr_agap_first = cvar_hget(cvarh_scratch1) > 0 ? cvar_hget(cvarh_scratch1) - 1 : VR_AM_DGUARD;
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			ternary = qbi::cvar_hget (G->cvarh_scratch1) - 1.0f;
		}
		else
		{
			ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		G->vr_agap_first = ternary;
		// vr_agap_last = cvar_hget(cvarh_scratch1) > 0 ? vr_agap_first : VR_AM_DCROSSBOW;
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			ternary_77501 = G->vr_agap_first;
		}
		else
		{
			ternary_77501 = G->AID_LAVA_NAILS_;
		}
		G->vr_agap_last = ternary_77501;
		// vr_agap_set = 0;
		G->vr_agap_set = 0.0f;
		// VR_Test_BeginFlags("adpose", VR_TEST_LOUD | VR_TEST_QUIET);
		qc::VR_Test_BeginFlags (qstr::adpose, 3.0f);
		// vr_agap_keys = 0;
		G->vr_agap_keys = 0.0f;
		// if(vr_agap_last >= VR_AM_DGUARD && !cvar_hget(cvarh_vr_ad_mounted))
		t0 = G->vr_agap_last >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		if (QI (t0))
		{
			t1 = QI (!qbi::cvar_hget (G->cvarh_vr_ad_mounted));
		}
		if (t0 && QF (t1))
		{
			// VR_AGAP_Fail("needs AD's data (vr_campaign_native ad first)");
			qc::VR_AGAP_Fail (qstr::needs_ad_s_data_vr_campaign);
			// VR_AGAP_End();
			qc::VR_AGAP_End ();
			// return;
			return;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// cvar_set("vr_agrunt_freeze", "1");
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n1_2);
		// localcmd("vr_agrunt_ik_err\n"); // (counted afresh)
		bi::localcmd (qstr::vr_agrunt_ik_err_nl);
		// vr_agap_step = 1;
		G->vr_agap_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agap_step == 1)
	t0 = G->vr_agap_step == 1.0f;
	if (QI (t0))
	{
		// if(vr_agt_grunt && vr_agt_grunt.classname != "") { VR_AGT_Remove(vr_agt_grunt); }
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty);
		}
		if (G->vr_agt_grunt.bits () && t0)
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		// cvar_set("vr_agrunt_test_kind", ftos(vr_agap_first + vr_agap_row));
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agap_first + G->vr_agap_row).bits ())));
		// float w1 = VR_AGAP_Set(vr_agap_set);
		w1 = qc::VR_AGAP_Set (G->vr_agap_set);
		// vr_agt_weapon2 = vr_agap_w2;
		G->vr_agt_weapon2 = G->vr_agap_w2;
		// vr_agt_grunt = VR_AGT_Spawn(w1, 160);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (w1, 160.0f);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_agap_key = 0;
		G->vr_agap_key = 0.0f;
		// vr_agap_step = 2;
		G->vr_agap_step = 2.0f;
		// vr_agap_at = time;
		G->vr_agap_at = G->time;
		// vr_agap_still = 0;
		G->vr_agap_still = 0.0f;
		// vr_agap_meas = -1;
		G->vr_agap_meas = -1.0f;
		// return;
		return;
	}
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(!g || g.health <= 0)
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		// VR_AGAP_Fail(sprintf("row %g set %g: its subject gone", vr_agap_first + vr_agap_row, vr_agap_set));
		qc::VR_AGAP_Fail (Str (
		    QI (bi::sprintf (qstr::row_g_set_g_its_subject, G->vr_agap_first + G->vr_agap_row, G->vr_agap_set).bits ())));
		// VR_AGAP_End();
		qc::VR_AGAP_End ();
		// return;
		return;
	}
	// float cls = VR_AGK_Class(g, g.vr_ag_prop);
	cls_ = qc::VR_AGK_Class (Ent (g_), E (g_)->vr_ag_prop);
	// if(!VR_AGAP_Key(cls, g.vr_ag_prop != world, vr_agap_key))
	t0 = qc::VR_AGAP_Key (cls_, float (E (g_)->vr_ag_prop != G->world), G->vr_agap_key);
	if (!QI (t0))
	{
		// vr_agap_set = vr_agap_set + 1;
		G->vr_agap_set = G->vr_agap_set + 1.0f;
		// if(vr_agap_set >= VR_AGAP_SETS)
		if (G->vr_agap_set >= G->MOVETYPE_BOUNCE_)
		{
			// vr_agap_set = 0;
			G->vr_agap_set = 0.0f;
			// vr_agap_row = vr_agap_row + 1;
			G->vr_agap_row = G->vr_agap_row + 1.0f;
		}
		// if(vr_agap_first + vr_agap_row > vr_agap_last)
		if ((G->vr_agap_first + G->vr_agap_row) > G->vr_agap_last)
		{
			// VR_AGAP_End();
			qc::VR_AGAP_End ();
			// return;
			return;
		}
		// vr_agap_step = 1;
		G->vr_agap_step = 1.0f;
		// return;
		return;
	}
	// vr_agk_test_hold = vr_agap_pose + 1;
	G->vr_agk_test_hold = G->vr_agap_pose + 1.0f;
	// vr_agk_test_phase = vr_agap_phase;
	G->vr_agk_test_phase = G->vr_agap_phase;
	// float tag = vr_agap_row * 512 + vr_agap_set * 48 + vr_agap_key;
	t1 = QI (G->vr_agap_set * 48.0f);
	tag = ((G->vr_agap_row * 512.0f) + QF (t1)) + G->vr_agap_key;
	// if(vr_agap_meas >= 0)
	if (G->vr_agap_meas >= 0.0f)
	{
		// vr_agap_meas = vr_agap_meas + 1;
		G->vr_agap_meas = G->vr_agap_meas + 1.0f;
		// if(vr_agap_meas >= 4)
		if (G->vr_agap_meas >= 4.0f)
		{
			// cvar_set("vr_agrunt_ik_tag", "-1");
			bi::cvar_set (qstr::vr_agrunt_ik_tag, qstr::n1);
			// vector m = weapondrawnpose(world, tag, 54);
			m = bi::weapondrawnpose (G->world, tag, 54.0f);
			// float take = vr_agap_pose == VR_AGK_PICKUP;
			take = G->vr_agap_pose == 3.0f;
			// float tol = take ? VR_AGAP_TOL_TAKE : VR_AGAP_TOL;
			if (take != 0.0f)
			{
				ternary_77511 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			else
			{
				ternary_77511 = G->VR_MELEE_WRIST_POMMEL_;
			}
			tol = ternary_77511;
			// float ok = m_x >= 0 && m_x <= tol && (m_y <= tol || (take && vr_agap_w2)) && m_z <= VR_AGAP_TOL_SECOND;
			t1 = QI (m.x <= tol);
			t0 = (m.x >= 0.0f) && QF (t1);
			if (QI (t0))
			{
				t1 = QI (m.y <= tol);
				if (!t1)
				{
					t5 = take && G->vr_agap_w2;
					// (bugsweep: the crossbow knight's shove keys, his turned Second grip: xbowShoveOffTol)
					const bool xbowShove = G->vr_agap_first + G->vr_agap_row == xbowRow &&
					                       G->vr_agap_pose == shovePose && m.y <= xbowShoveOffTol;
					t5 = t5 != 0.0f || xbowShove ? 1.0f : 0.0f;
				}
				t1 = QI (QF (t1) || t5);
			}
			t0 = t0 && QF (t1);
			ok = t0 && (m.z <= G->VR_AGIT_IMPACT_);
			// string what = sprintf("tag %g: row %g %s class %g pose %g phase %g", tag, vr_agap_first + vr_agap_row,
			t0 = G->vr_agap_first + G->vr_agap_row;
			// VR_AGT_Name(VR_AGAP_Set(vr_agap_set)), cls, vr_agap_pose, vr_agap_phase);
			I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGAP_Set (G->vr_agap_set)).id ();
			what = bi::sprintf (qstr::tag_g_row_g_s_class, tag, t0, F (OFS_RETURN), cls_, G->vr_agap_pose, G->vr_agap_phase)
			           .id ();
			// VR_Test_Check(ok, sprintf("%s: reach short right %.2f left %.2f, off its second grip %.2f", what, m_x, m_y, m_z));
			bi::sprintf (qstr::s_reach_short_right_2f_left, what, m.x, m.y, m.z);
			qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
			// VR_AGT_Print(sprintf("adkey %g %g %g %g %v %v %v", tag, vr_agap_first + vr_agap_row, cls,
			t0 = G->vr_agap_first + G->vr_agap_row;
			// vr_agap_pose * 10 + vr_agap_phase, m, weapondrawnpose(world, tag, 55), weapondrawnpose(world, tag, 56)));
			t1 = QI ((G->vr_agap_pose * 10.0f) + G->vr_agap_phase);
			v0 = bi::weapondrawnpose (G->world, tag, 55.0f);
			bi::weapondrawnpose (G->world, tag, 56.0f);
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::adkey_g_g_g_g_v, tag, t0, cls_, t1, m, v0, QV (OFS_RETURN)).bits ())));
			// vr_agap_keys = vr_agap_keys + 1;
			G->vr_agap_keys = G->vr_agap_keys + 1.0f;
			// vr_agap_key = vr_agap_key + 1;
			G->vr_agap_key = G->vr_agap_key + 1.0f;
			// vr_agap_meas = -1;
			G->vr_agap_meas = -1.0f;
			// vr_agap_still = 0;
			G->vr_agap_still = 0.0f;
			// vr_agap_at = time;
			G->vr_agap_at = G->time;
		}
		// return;
		return;
	}
	// vector r = weapondrawnpose(g, 0, 29);
	r = bi::weapondrawnpose (Ent (g_), 0.0f, 29.0f);
	// vector l = weapondrawnpose(g, 1, 29);
	l = bi::weapondrawnpose (Ent (g_), 1.0f, 29.0f);
	// float drawn = vlen(r) > 0.001 && vlen(l) > 0.001;
	t0 = qbi::vlen (r) > 0.00100000005f;
	if (QI (t0))
	{
		t1 = QI (qbi::vlen (l) > 0.00100000005f);
	}
	drawn = t0 && QF (t1);
	// vr_agap_still = (drawn && vlen(r - vr_agap_lastR) < 0.02 && vlen(l - vr_agap_lastL) < 0.02) ? vr_agap_still + 1 : 0;
	t0 = drawn != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::vlen (r - G->vr_agap_lastR) < 0.0199999996f;
	}
	t0 = drawn && t0;
	if (QI (t0))
	{
		t1 = QI (qbi::vlen (l - G->vr_agap_lastL) < 0.0199999996f);
	}
	if (t0 && QF (t1))
	{
		ternary_77521 = G->vr_agap_still + 1.0f;
	}
	else
	{
		ternary_77521 = 0.0f;
	}
	G->vr_agap_still = ternary_77521;
	// vr_agap_lastR = r;
	G->vr_agap_lastR = r;
	// vr_agap_lastL = l;
	G->vr_agap_lastL = l;
	// if(vr_agap_still >= 6 || (drawn && time - vr_agap_at > 1))
	t0 = G->vr_agap_still >= 6.0f;
	if (!QI (t0))
	{
		t1 = QI (drawn != 0.0f);
		if (t1)
		{
			t1 = QI ((G->time - G->vr_agap_at) > 1.0f);
		}
		t1 = QI (drawn && QF (t1));
	}
	if (t0 || QF (t1))
	{
		// cvar_set("vr_agrunt_ik_tag", ftos(tag));
		bi::cvar_set (qstr::vr_agrunt_ik_tag, Str (QI (bi::ftos (tag).bits ())));
		// vr_agap_meas = 0;
		G->vr_agap_meas = 0.0f;
		// };
		return;
	}
	// else if(time - vr_agap_at > 3)
	if ((G->time - G->vr_agap_at) > 3.0f)
	{
		// vr_agap_first + vr_agap_row, vr_agap_set, cls, vr_agap_pose, vr_agap_phase));
		qc::VR_AGAP_Fail (Str (QI (
		    bi::sprintf (qstr::tag_g_row_g_set_g, tag, G->vr_agap_first + G->vr_agap_row, G->vr_agap_set, cls_, G->vr_agap_pose, G->vr_agap_phase)
		        .bits ())));
		// vr_agap_key = vr_agap_key + 1;
		G->vr_agap_key = G->vr_agap_key + 1.0f;
		// vr_agap_still = 0;
		G->vr_agap_still = 0.0f;
		// vr_agap_at = time;
		G->vr_agap_at = G->time;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGAP_Set ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAP_Set (F (OFS_PARM0));
}
void VR_AGAP_Key ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAP_Key (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_AGAP_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGAP_End ();
	QCPP_DONEG ();
}
void VR_AGAP_Fail ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGAP_Fail (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGAP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGAP_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
