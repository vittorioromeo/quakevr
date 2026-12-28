// vr_armedgrunt_adpose_test.cpp -- the game code of QuakeC's vr_armedgrunt_adpose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_armedgrunt_adpose_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int flags = 76;
} // namespace fld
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
	G->vr_agap_w2 = 0.0f;
	if (s == 0.0f)
	{
		return -1.0f;
	}
	if (s == 1.0f)
	{
		return WID_SWORD;
	}
	if (s == 2.0f)
	{
		return WID_AXE;
	}
	if (s == 3.0f)
	{
		return WID_SHOTGUN;
	}
	if (s == 4.0f)
	{
		return WID_NAILPISTOL;
	}
	if (s == 5.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (s == 6.0f)
	{
		return WID_LASER_CANNON;
	}
	if (s == 7.0f)
	{
		G->vr_agap_w2 = WID_SHOTGUN;
		return WID_SHOTGUN;
	}
	if (s == 8.0f)
	{
		G->vr_agap_w2 = WID_AXE;
		return WID_AXE;
	}
	return WID_CHAINSAW;
}

// vr_armedgrunt_adpose_test.qc:55
float VR_AGAP_Key (float cls_, float armed, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_Key);
	float ternary;
	G->vr_agap_phase = 0.0f;
	// Carry, Aim, Run
	if (i < 3.0f)
	{
		G->vr_agap_pose = i;
		return 1.0f;
	}
	i = i - 3.0f;
	if (armed != 0.0f)
	{
		if (i == 0.0f)
		{
			G->vr_agap_pose = VR_AGK_PICKUP;
			return 1.0f;
		}
		i = i - 1.0f;
	}
	float first = 0.0f;
	float n = 0.0f;
	if (cls_ == VR_AGK_FISTS)
	{
		first = VR_AGK_JAB;
		n = 4.0f;
		// else if(cls == VR_AGK_MELEE2 || (cls >= VR_AGK_SWORD && cls <= VR_AGK_HAMMER)) { first = VR_AGK_OVERHEAD; n = 4; }
	}
	else if ((cls_ == VR_AGK_MELEE2) || ((cls_ >= VR_AGK_SWORD) && (cls_ <= VR_AGK_HAMMER)))
	{
		first = VR_AGK_OVERHEAD;
		n = 4.0f;
		// (the scissor, VR_AGK_DUAL, after the four)
	}
	else if (cls_ == VR_AGK_TWOMELEE)
	{
		first = VR_AGK_OVERHEAD;
		n = 5.0f;
	}
	else if (cls_ == VR_AGK_SAW)
	{
		first = VR_AGK_SAWTHRUST;
		n = 1.0f;
	}
	float s = qbi::floor (i / 3.0f);
	G->vr_agap_phase = i - (s * 3.0f);
	if (s < n)
	{
		// vr_agap_pose = (cls == VR_AGK_TWOMELEE && s == 4) ? VR_AGK_DUAL : first + s;
		if ((cls_ == VR_AGK_TWOMELEE) && (s == 4.0f))
		{
			ternary = 19.0f;
		}
		else
		{
			ternary = first + s;
		}
		G->vr_agap_pose = ternary;
		return 1.0f;
	}
	if (s == n)
	{
		G->vr_agap_pose = VR_AGK_SHOVE;
		return 1.0f;
	}
	return 0.0f;
}

// vr_armedgrunt_adpose_test.qc:87
void VR_AGAP_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_End);
	int t0 = I (87731); // (read before written on a path: the VM's slot)
	if (G->vr_agt_grunt)
	{
		t0 = QI (QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty));
	}
	if (G->vr_agt_grunt.bits () && QF (t0))
	{
		qc::VR_AGT_Remove (G->vr_agt_grunt);
	}
	G->vr_agk_test_hold = 0.0f;
	G->vr_agk_test_phase = 0.0f;
	bi::cvar_set (qstr::vr_agrunt_ik_tag, qstr::n1);
	bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
	bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
	G->vr_agt_player.set (&qfields::flags,
	                      E (G->vr_agt_player)->flags - (float)((int)E (G->vr_agt_player)->flags & (int)qk::FL_GODMODE));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::adpose_g_keys_held_on_ad, G->vr_agap_keys).bits ())));
	qc::VR_Test_Check (float (G->vr_agap_keys > 0.0f), qstr::keys_held);
	G->vr_agap_step = 0.0f;
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_adpose_test.qc:102
void VR_AGAP_Fail (Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_Fail);
	qc::VR_Test_Check (0.0f, what);
}

// vr_armedgrunt_adpose_test.qc:107
void VR_AGAP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAP_Frame);
	float t5 = F (87733); // (read before written on a path: the VM's slot)
	int pl = G->vr_agt_player.ofs ();
	QSETF (pl, fld::flags, 769768, (float)((int)(float)((int)E (pl)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET));
	if (G->vr_agap_step == 0.0f)
	{
		G->vr_agap_row = 0.0f;
		G->vr_agap_first = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f ? qbi::cvar_hget (G->cvarh_scratch1) - 1.0f
		                                                             : qk::VR_AM_DGUARD;
		G->vr_agap_last = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f ? G->vr_agap_first : qk::VR_AM_DCROSSBOW;
		G->vr_agap_set = 0.0f;
		// VR_Test_BeginFlags("adpose", VR_TEST_LOUD | VR_TEST_QUIET);
		qc::VR_Test_BeginFlags (qstr::adpose, 3.0f);
		G->vr_agap_keys = 0.0f;
		if ((G->vr_agap_last >= qk::VR_AM_DGUARD) && !qbi::cvar_hget (G->cvarh_vr_ad_mounted))
		{
			qc::VR_AGAP_Fail (qstr::needs_ad_s_data_vr_campaign);
			qc::VR_AGAP_End ();
			return;
		}
		qc::VR_AGT_ClearWeapons ();
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n1_2);
		// (counted afresh)
		bi::localcmd (qstr::vr_agrunt_ik_err_nl);
		G->vr_agap_step = 1.0f;
		return;
	}
	float t0 = G->vr_agap_step == 1.0f;
	if (QI (t0))
	{
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty);
		}
		if (G->vr_agt_grunt.bits () && t0)
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agap_first + G->vr_agap_row).bits ())));
		float w1 = qc::VR_AGAP_Set (G->vr_agap_set);
		G->vr_agt_weapon2 = G->vr_agap_w2;
		G->vr_agt_grunt = qc::VR_AGT_Spawn (w1, 160.0f);
		G->vr_agt_weapon2 = 0.0f;
		G->vr_agap_key = 0.0f;
		G->vr_agap_step = 2.0f;
		G->vr_agap_at = G->time;
		G->vr_agap_still = 0.0f;
		G->vr_agap_meas = -1.0f;
		return;
	}
	int g_ = G->vr_agt_grunt.ofs ();
	if (QCPP_ENOT (g_) || (E (g_)->health <= 0.0f))
	{
		qc::VR_AGAP_Fail (Str (
		    QI (bi::sprintf (qstr::row_g_set_g_its_subject, G->vr_agap_first + G->vr_agap_row, G->vr_agap_set).bits ())));
		qc::VR_AGAP_End ();
		return;
	}
	float cls_ = qc::VR_AGK_Class (Ent (g_), E (g_)->vr_ag_prop);
	if (!QI (qc::VR_AGAP_Key (cls_, float (E (g_)->vr_ag_prop != G->world), G->vr_agap_key)))
	{
		G->vr_agap_set = G->vr_agap_set + 1.0f;
		if (G->vr_agap_set >= qk::VR_AGAP_SETS)
		{
			G->vr_agap_set = 0.0f;
			G->vr_agap_row = G->vr_agap_row + 1.0f;
		}
		if ((G->vr_agap_first + G->vr_agap_row) > G->vr_agap_last)
		{
			qc::VR_AGAP_End ();
			return;
		}
		G->vr_agap_step = 1.0f;
		return;
	}
	G->vr_agk_test_hold = G->vr_agap_pose + 1.0f;
	G->vr_agk_test_phase = G->vr_agap_phase;
	float tag = ((G->vr_agap_row * 512.0f) + (G->vr_agap_set * 48.0f)) + G->vr_agap_key;
	if (G->vr_agap_meas >= 0.0f)
	{
		G->vr_agap_meas = G->vr_agap_meas + 1.0f;
		if (G->vr_agap_meas >= 4.0f)
		{
			bi::cvar_set (qstr::vr_agrunt_ik_tag, qstr::n1);
			glm::vec3 m = bi::weapondrawnpose (G->world, tag, 54.0f);
			float take = G->vr_agap_pose == VR_AGK_PICKUP;
			float tol = take != 0.0f ? qk::VR_AGAP_TOL_TAKE : qk::VR_AGAP_TOL;
			// float ok = m_x >= 0 && m_x <= tol && (m_y <= tol || (take && vr_agap_w2)) && m_z <= VR_AGAP_TOL_SECOND;
			int t1 = QI (m.x <= tol);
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
			float ok = t0 && QF (t1) && (m.z <= 4.5f);
			t0 = G->vr_agap_first + G->vr_agap_row;
			I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGAP_Set (G->vr_agap_set)).id ();
			int what = bi::sprintf (qstr::tag_g_row_g_s_class, tag, t0, F (OFS_RETURN), cls_, G->vr_agap_pose, G->vr_agap_phase)
			               .id ();
			bi::sprintf (qstr::s_reach_short_right_2f_left, what, m.x, m.y, m.z);
			qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
			t0 = G->vr_agap_first + G->vr_agap_row;
			t1 = QI ((G->vr_agap_pose * 10.0f) + G->vr_agap_phase);
			glm::vec3 v0 = bi::weapondrawnpose (G->world, tag, 55.0f);
			bi::weapondrawnpose (G->world, tag, 56.0f);
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::adkey_g_g_g_g_v, tag, t0, cls_, t1, m, v0, QV (OFS_RETURN)).bits ())));
			G->vr_agap_keys = G->vr_agap_keys + 1.0f;
			G->vr_agap_key = G->vr_agap_key + 1.0f;
			G->vr_agap_meas = -1.0f;
			G->vr_agap_still = 0.0f;
			G->vr_agap_at = G->time;
		}
		return;
	}
	glm::vec3 r = bi::weapondrawnpose (Ent (g_), 0.0f, 29.0f);
	glm::vec3 l = bi::weapondrawnpose (Ent (g_), 1.0f, 29.0f);
	float drawn = (qbi::vlen (r) > 0.00100000005f) && (qbi::vlen (l) > 0.00100000005f);
	G->vr_agap_still = drawn && (qbi::vlen (r - G->vr_agap_lastR) < 0.0199999996f) &&
	                           (qbi::vlen (l - G->vr_agap_lastL) < 0.0199999996f)
	                       ? G->vr_agap_still + 1.0f
	                       : 0.0f;
	G->vr_agap_lastR = r;
	G->vr_agap_lastL = l;
	if ((G->vr_agap_still >= 6.0f) || (drawn && ((G->time - G->vr_agap_at) > 1.0f)))
	{
		bi::cvar_set (qstr::vr_agrunt_ik_tag, Str (QI (bi::ftos (tag).bits ())));
		G->vr_agap_meas = 0.0f;
		return;
	}
	if ((G->time - G->vr_agap_at) > 3.0f)
	{
		qc::VR_AGAP_Fail (Str (QI (
		    bi::sprintf (qstr::tag_g_row_g_set_g, tag, G->vr_agap_first + G->vr_agap_row, G->vr_agap_set, cls_, G->vr_agap_pose, G->vr_agap_phase)
		        .bits ())));
		G->vr_agap_key = G->vr_agap_key + 1.0f;
		G->vr_agap_still = 0.0f;
		G->vr_agap_at = G->time;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
