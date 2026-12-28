// vr_armedgrunt_close_test.cpp -- the game code of QuakeC's vr_armedgrunt_close_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_close_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int velocity_y = 17;
constexpr int v_angle_y = 71;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGCT_Share = 21119;
constexpr int VR_AGCT_Speed = 21120;
constexpr int VR_AGCT_Name = 21121;
constexpr int VR_AGCT_Point = 21122;
constexpr int VR_AGCT_Grab = 21123;
constexpr int VR_AGCT_Lying = 21124;
constexpr int VR_AGCT_Frame = 21125;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm an_axe_swung_at_its_chest {73405}; // "an axe swung at its chest at 4.5 m/s"
constexpr game::StrImm as_shipped {73413}; // "as shipped"
constexpr game::StrImm grab_anywhere_s_its_parry_raised {73408}; // "grab anywhere: %s: its parry raised %.2f, parried %g, dis..."
constexpr game::StrImm grab_anywhere_s_the_fist_1f {73409}; // "grab anywhere: %s: the fist %.1f cm off it after %.1f uni..."
constexpr game::StrImm grab_anywhere_the_hand_1f_units {73407}; // "grab anywhere: the hand %.1f units from the point (%.1f a..."
constexpr game::StrImm grab_anywhere_the_hand_at_1f {73406}; // "grab anywhere: the hand at %.1f m/s (tracked), a strike %..."
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59145}; // "+grabmain\n"
constexpr game::StrImm its_barrel_an_open_hand_at {73404}; // "its barrel, an open hand at 3.5 m/s"
constexpr game::StrImm its_barrel_slowly {73400}; // "its barrel, slowly"
constexpr game::StrImm its_body_slowly {73402}; // "its body, slowly"
constexpr game::StrImm its_grip_slowly {73403}; // "its grip, slowly"
constexpr game::StrImm its_parry_raised_2f_parried_g {73410}; // ", its parry raised %.2f, parried %g, disarmed %g:"
constexpr game::StrImm its_stock_slowly {73401}; // "its stock, slowly"
constexpr game::StrImm lying_down_knockdown_g_it_holds {73411}; // "lying: down (knockdown %g), it holds %s"
constexpr game::StrImm lying_s_walked_up_and_reached {73412}; // "lying (%s): walked up and reached for its weapon: it hold..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n4f {72828}; // "%.4f"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm the_old_rules {73414}; // "the old rules"
constexpr game::StrImm vr_agrunt_debug {51260}; // "vr_agrunt_debug"
constexpr game::StrImm vr_agrunt_disarm_deliberate {51263}; // "vr_agrunt_disarm_deliberate"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_parry_chance {51303}; // "vr_agrunt_parry_chance"
constexpr game::StrImm vr_agrunt_parry_react {51308}; // "vr_agrunt_parry_react"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_close_test.qc:20
float VR_AGCT_Share (float i)
{
	const FnFrame frame (fnum::VR_AGCT_Share);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// float(float i) VR_AGCT_Share = { return i == 0 ? 0.8 : i == 1 ? -0.5 : i == 2 ? 0.4 : i == 3 ? 0 : i == 4 ? 0.8 : 0; };
	if (i == 0.0f)
	{
		ternary = 0.800000012f;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = -0.5f;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = 0.400000006f;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = 0.0f;
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = 0.800000012f;
				}
				else
				{
					ternary_77504 = 0.0f;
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

// vr_armedgrunt_close_test.qc:21
float VR_AGCT_Speed (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCT_Speed);
	float ternary, ternary_77501;
	// float(float i) VR_AGCT_Speed = { return i == 4 ? 3.5 : i == VR_AGCT_FIST ? 4.5 : 0.8; };
	if (i == 4.0f)
	{
		ternary = 3.5f;
		return ternary;
	}
	if (i == qk::VR_AGCT_FIST)
	{
		ternary_77501 = 4.5f;
	}
	else
	{
		ternary_77501 = 0.800000012f;
	}
	ternary = ternary_77501;
	return ternary;
}

// The axe's run-up beyond VR_AGCT_REACH (testfix2): a blow seen coming, as a real swing is.
float VR_AGCT_RunUp (bool fist)
{
	return fist ? 24.0f : 0.0f; // (vr_agct_case == VR_AGCT_FIST)
}

// vr_armedgrunt_close_test.qc:23
Str VR_AGCT_Name (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCT_Name);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	if (i == 0.0f)
	{
		ternary = qstr::its_barrel_slowly.id ();
		return Str (ternary);
	}
	if (i == 1.0f)
	{
		ternary_77501 = qstr::its_stock_slowly.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = qstr::its_body_slowly.id ();
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = qstr::its_grip_slowly.id ();
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = qstr::its_barrel_an_open_hand_at.id ();
				}
				else
				{
					ternary_77504 = qstr::an_axe_swung_at_its_chest.id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_close_test.qc:31
glm::vec3 VR_AGCT_Point (Ent g_, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCT_Point);
	glm::vec3 ternary;
	int w = E (g_)->vr_ag_prop.ofs ();
	qc::VR_AG_WeaponLine (Ent (w));
	if (i == qk::VR_AGCT_FIST)
	{
		qc::VR_AGP_Body (g_);
		glm::vec3 v0 = E (g_)->origin;
		v0 = v0 + qc::VR_AGP_ToWorld (qc::VR_AGPar_Chest (g_));
		return v0;
	}
	float sh = qc::VR_AGCT_Share (i);
	if (sh < 0.0f)
	{
		ternary = E (w)->origin + ((G->vr_ag_wa - E (w)->origin) * (0.0f - sh));
		return ternary;
	}
	ternary = E (w)->origin + ((G->vr_ag_wb - E (w)->origin) * sh);
	return ternary;
}

// vr_armedgrunt_close_test.qc:44
void VR_AGCT_Grab ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCT_Grab);
	float t0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_agct_case == 0.0f)
		{
			G->vr_agct_keep1 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_chance);
			G->vr_agct_keep2 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_react);
			// (it sees every blow coming: a real one is always seen)
			bi::cvar_set (qstr::vr_agrunt_parry_chance, qstr::n1);
			bi::cvar_set (qstr::vr_agrunt_parry_react, qstr::n0);
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::localcmd (qstr::grabmain_nl);
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// (no grab before its press)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_debug)))
		{
			// (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
		}
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		qc::VR_AGPT_Fresh ();
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.400000006f;
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 fw = G->v_forward;
	if (G->vr_agt_step == 1.0f)
	{
		Ent (g_).set (&qfields::think, game::Fn (fnum::SUB_Null));
		Ent (g_).set (&qfields::nextthink, -1.0f);
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (g_).set (&qfields::enemy, Ent (p));
		QSETF (g_, fld::angles_y, 729654, E (p)->angles.y + (G->vr_agct_case == qk::VR_AGCT_FIST ? 180.0f : -90.0f));
		G->vr_agt_step = 2.0f;
		G->vr_agt_until = G->time + 0.100000001f;
		return;
	}
	if ((G->vr_agt_step == 2.0f) || (G->vr_agt_step == 3.0f))
	{
		glm::vec3 pt = qc::VR_AGCT_Point (Ent (g_), G->vr_agct_case);
		qc::VR_AGT_HandToHeight (Ent (p), pt.z);
		// vector off = p.handpos + fw * (VR_AGCT_REACH + VR_AGCT_RunUp(vr_agct_case)) - pt;
		// (the axe: a run-up of 24 units more, a full swing: from 7 units its blow was seen one frame before it struck the
		// gun (the tracked speed 0, then 1.1 m/s), parry 0.12, disarmed instead: flaky 1/5, then 0/3; +16: 0.38 and
		// still disarmed; +24: raised 1.00; testfix2)
		glm::vec3 off = (E (p)->handpos + (fw * (7.0f + qc::VR_AGCT_RunUp (G->vr_agct_case == 5.0f)))) - pt;
		off.z = 0.0f;
		bi::setorigin (Ent (g_), E (g_)->origin + off);
		qc::VR_AG_PlaceProp (Ent (g_), E (g_)->vr_ag_prop);
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		G->vr_agt_until = G->time + 0.200000003f;
		if (G->vr_agt_step == 4.0f)
		{
			G->vr_agct_d = 0.0f;
			G->vr_agct_w = 0.0f;
			G->vr_agct_par = E (g_)->vr_agpar_last;
			G->vr_agct_dis = E (g_)->vr_ag_disarms;
			if (G->vr_agct_case == qk::VR_AGCT_FIST)
			{
				G->vr_agct_keep3 = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
				bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
				qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_AXE, 0.0f, 0.0f);
				G->vr_agt_until = G->time + 0.300000012f;
			}
		}
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		G->vr_agct_w = qbi::max_ (G->vr_agct_w, E (g_)->vr_agpar_w);
		glm::vec3 pn = qc::VR_AGCT_Point (Ent (g_), G->vr_agct_case);
		qc::VR_AGT_HandToHeight (Ent (p), pn.z);
		// (on it, a little in)
		float on = (G->vr_agct_case != qk::VR_AGCT_FIST) && (G->vr_agct_d > 2.0f) &&
		           (qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap) < -0.25f);
		// if(!on && vr_agct_d < VR_AGCT_REACH + VR_AGCT_RunUp(vr_agct_case) + 6)
		int t5 = QI (G->vr_agct_d < 13.0f + qc::VR_AGCT_RunUp (G->vr_agct_case == 5.0f));
		if ((!on) && QF (t5))
		{
			if ((G->vr_agct_case == qk::VR_AGCT_FIST) && (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 1.0f))
			{
				t0 = qc::VR_AG_SwingSpeed (Ent (p), qk::cVR_MainHand);
				float t90 = qc::VR_AG_HandStrikes (Ent (p), qk::cVR_MainHand);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::grab_anywhere_the_hand_at_1f, t0, t90, E (g_)->vr_agpar_w, E (p)->vrbits0).bits ())));
			}
			F (OFS_RETURN) = qc::VR_AGCT_Speed (G->vr_agct_case);
			float step = F (OFS_RETURN) * G->frametime;
			bi::sprintf (qstr::n4f, qbi::cvar_hget (G->cvarh_vr_mock_hand_pull) - step);
			bi::cvar_set (qstr::vr_mock_hand_pull, Str (QI (F (OFS_RETURN))));
			t0 = step * qc::VRMetersToUnits ();
			G->vr_agct_d = G->vr_agct_d + t0;
			return;
		}
		if ((!on) && (G->vr_agct_case != qk::VR_AGCT_FIST) && (G->vr_agt_index < 60.0f))
		{
			G->vr_agt_index = G->vr_agt_index + 1.0f;
			bi::setorigin (Ent (g_), E (g_)->origin - (fw * 0.5f));
			qc::VR_AG_PlaceProp (Ent (g_), E (g_)->vr_ag_prop);
			return;
		}
		G->vr_agt_index = 0.0f;
		glm::vec3 pe = qc::VR_AGCT_Point (Ent (g_), G->vr_agct_case);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::grab_anywhere_the_hand_1f_units,
		                                        qbi::vlen (pe - E (p)->handpos),
		                                        qdot (pe - E (p)->handpos, fw),
		                                        pe.z - E (p)->handpos.z)
		                               .bits ())));
		G->vr_agt_step = 5.0f;
		// (still a moment: a grab is a hand at rest closing)
		G->vr_agt_until = G->time + 0.25f;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		G->vr_agct_w = qbi::max_ (G->vr_agct_w, E (g_)->vr_agpar_w);
		if (G->vr_agct_case != qk::VR_AGCT_FIST)
		{
			G->vr_agt_clip = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
			bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
			bi::localcmd (qstr::grabmain_nl_2);
			Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
			Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		}
		G->vr_agt_step = 6.0f;
		G->vr_agt_until = G->time + 0.200000003f;
		return;
	}
	G->vr_agct_w = qbi::max_ (G->vr_agct_w, E (g_)->vr_agpar_w);
	float parried = E (g_)->vr_agpar_last != G->vr_agct_par;
	float dis = E (g_)->vr_ag_disarms - G->vr_agct_dis;
	if (G->vr_agct_case == qk::VR_AGCT_FIST)
	{
		I (OFS_RETURN) = qc::VR_AGCT_Name (G->vr_agct_case).id ();
		bi::sprintf (qstr::grab_anywhere_s_its_parry_raised, F (OFS_RETURN), G->vr_agct_w, parried, dis);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agct_w > 0.200000003f));
	}
	else
	{
		float taken = qc::VR_AGPT_Taken (Ent (g_), Ent (p));
		I (OFS_RETURN) = qc::VR_AGCT_Name (G->vr_agct_case).id ();
		bi::sprintf (qstr::grab_anywhere_s_the_fist_1f,
		             F (OFS_RETURN),
		             G->vr_agt_clip,
		             G->vr_agct_d,
		             taken,
		             float (E (g_)->vr_ag_tug_pl.ofs () == p));
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::its_parry_raised_2f_parried_g, G->vr_agct_w, parried, dis);
		t0 = bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float ((taken && (G->vr_agct_w == 0.0f)) && (!parried) && (dis == 0.0f)));
	}
	bi::localcmd (qstr::grabmain_nl);
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	qc::VR_AGPT_EmptyHand (Ent (p));
	G->vr_agct_case = G->vr_agct_case + 1.0f;
	G->vr_agt_step = 0.0f;
	if (G->vr_agct_case > qk::VR_AGCT_FIST)
	{
		G->vr_agct_case = 0.0f;
		qc::VR_AGPT_Fresh ();
		qc::VR_AGPT_Clear ();
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) == 0.5f)
		{
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0);
		}
		bi::cvar_set (qstr::vr_agrunt_parry_chance, Str (QI (bi::ftos (G->vr_agct_keep1).bits ())));
		bi::cvar_set (qstr::vr_agrunt_parry_react, Str (QI (bi::ftos (G->vr_agct_keep2).bits ())));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_agct_keep3).bits ())));
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
}

// vr_armedgrunt_close_test.qc:214
void VR_AGCT_Lying ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCT_Lying);
	float t0;
	int ternary;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float u = qc::VRMetersToUnits ();
	if (G->vr_agt_step == 0.0f)
	{
		if ((G->vr_agct_case == 0.0f) && (!G->vr_agct_repeat))
		{
			G->vr_agct_keep1 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_deliberate);
			G->vr_agct_keep3 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
		}
		if (G->vr_agct_case == 0.0f)
		{
			t0 = bi::ftos (G->vr_agct_keep1).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_agrunt_disarm_deliberate, Str (ternary));
		// (a grab would take it: only blows and falls here)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::localcmd (qstr::grabmain_nl);
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		qc::VR_AGPT_Clear ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 110.0f);
		G->vr_agt_step = 1.0f;
		G->vr_agt_until = G->time + 0.5f;
		return;
	}
	float t1 = G->vr_agt_step != 3.0f;
	if ((G->time < G->vr_agt_until) && t1)
	{
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_Knockdown_Start (Ent (g_));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, 0.0f, 40.0f);
		G->vr_agct_dis = E (g_)->vr_ag_disarms;
		G->vr_agt_step = 2.0f;
		// (down and still)
		G->vr_agt_until = G->time + 1.60000002f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::lying_down_knockdown_g_it_holds,
		                          E (g_)->vr_knockdown,
		                          E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id ())
		                 .bits ())));
		G->vr_agct_d = 0.0f;
		G->vr_agt_step = 3.0f;
		G->vr_agt_until = G->time + 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		glm::vec3 at = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->origin : E (g_)->origin;
		glm::vec3 to = at - E (p)->origin;
		to.z = 0.0f;
		if ((qbi::vlen (to) > 20.0f) && (float)((int)E (p)->flags & (int)qk::FL_ONGROUND))
		{
			to = qbi::normalize (to) * 150.0f;
			QSETF (p, fld::velocity, 730060, to.x);
			QSETF (p, fld::velocity_y, 730062, to.y);
		}
		bi::vectoyaw (to);
		QSETF (p, fld::angles_y, 730066, F (OFS_RETURN));
		QSETF (p, fld::v_angle_y, 730069, E (p)->angles.y);
		Ent (p).set (&qfields::fixangle, 1.0f);
		qc::VR_AGT_HandToHeight (Ent (p), at.z);
		if (G->vr_agct_d < 24.0f)
		{
			float step = 0.800000012f * G->frametime;
			bi::sprintf (qstr::n4f, qbi::cvar_hget (G->cvarh_vr_mock_hand_pull) - step);
			bi::cvar_set (qstr::vr_mock_hand_pull, Str (QI (F (OFS_RETURN))));
			G->vr_agct_d = G->vr_agct_d + (step * u);
		}
		t1 = G->time < G->vr_agt_until;
		if (E (g_)->vr_ag_prop.bits () && t1)
		{
			// (on until the 3 s are up, or it lets go)
			return;
		}
	}
	float dis = E (g_)->vr_ag_disarms - G->vr_agct_dis;
	int ternary_77516 = G->vr_agct_case == 0.0f ? qstr::as_shipped.id () : qstr::the_old_rules.id ();
	int ternary_77517 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id ();
	int s = bi::sprintf (qstr::lying_s_walked_up_and_reached,
	                     ternary_77516,
	                     ternary_77517,
	                     dis,
	                     E (g_)->vr_knockdown,
	                     E (g_)->vr_ag_fall_fling / u,
	                     G->vr_agct_d,
	                     qbi::vlen (E (p)->origin - E (g_)->origin))
	            .id ();
	if (G->vr_agct_case == 0.0f)
	{
		t1 = dis == 0.0f;
		qc::VR_AGT_Check (Str (s), float ((E (g_)->vr_ag_prop != G->world) && t1));
	}
	else
	{
		qc::VR_AGT_Print (Str (s));
	}
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	G->vr_agt_step = 0.0f;
	t0 = G->vr_agct_case == 0.0f;
	if (QI (t0))
	{
		t1 = G->vr_agct_repeat + 1.0f;
		t1 = t1 < qbi::cvar_hget (G->cvarh_scratch1);
	}
	if (t0 && t1)
	{
		G->vr_agct_repeat = G->vr_agct_repeat + 1.0f;
		return;
	}
	G->vr_agct_case = G->vr_agct_case + 1.0f;
	if (G->vr_agct_case > 1.0f)
	{
		G->vr_agct_case = 0.0f;
		G->vr_agct_repeat = 0.0f;
		qc::VR_AGPT_Clear ();
		bi::cvar_set (qstr::vr_agrunt_disarm_deliberate, Str (QI (bi::ftos (G->vr_agct_keep1).bits ())));
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, Str (QI (bi::ftos (G->vr_agct_keep3).bits ())));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
}

// vr_armedgrunt_close_test.qc:318
void VR_AGCT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGCT_Frame);
	if (t == 65.0f)
	{
		qc::VR_AGCT_Grab ();
		return;
	}
	if (t == 66.0f)
	{
		qc::VR_AGCT_Lying ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
