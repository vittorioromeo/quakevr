// vr_armedgrunt_close_test.cpp -- the game code of QuakeC's vr_armedgrunt_close_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_close_test.h"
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
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int velocity_y = 17;
constexpr int v_angle_y = 71;
} // namespace fld
namespace qb
{
} // namespace qb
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
	if (i == G->AID_LAVA_NAILS_)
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
	// return i == 0 ? "its barrel, slowly" : i == 1 ? "its stock, slowly" : i == 2 ? "its body, slowly" :
	if (i == 0.0f)
	{
		ternary = qstr::its_barrel_slowly.id ();
		// "an axe swung at its chest at 4.5 m/s";
		return Str (ternary);
	}
	// return i == 0 ? "its barrel, slowly" : i == 1 ? "its stock, slowly" : i == 2 ? "its body, slowly" :
	if (i == 1.0f)
	{
		ternary_77501 = qstr::its_stock_slowly.id ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = qstr::its_body_slowly.id ();
			// i == 3 ? "its grip, slowly" : i == 4 ? "its barrel, an open hand at 3.5 m/s" :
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
					// "an axe swung at its chest at 4.5 m/s";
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
	float sh;
	int w;
	glm::vec3 ternary, v0;
	// entity w = g.vr_ag_prop;
	w = E (g_)->vr_ag_prop.ofs ();
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine (Ent (w));
	// if(i == VR_AGCT_FIST)
	if (i == G->AID_LAVA_NAILS_)
	{
		// VR_AGP_Body(g);
		qc::VR_AGP_Body (g_);
		// return g.origin + VR_AGP_ToWorld(VR_AGPar_Chest(g));
		v0 = E (g_)->origin;
		v0 = v0 + qc::VR_AGP_ToWorld (qc::VR_AGPar_Chest (g_));
		return v0;
	}
	// float sh = VR_AGCT_Share(i);
	sh = qc::VR_AGCT_Share (i);
	// return sh < 0 ? w.origin + (vr_ag_wa - w.origin) * -sh : w.origin + (vr_ag_wb - w.origin) * sh;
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
	float ternary, on, step, parried, dis, taken, t0;
	int p, g_, t5;
	glm::vec3 fw, pt, off, pn, pe;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agct_case == 0)
		if (G->vr_agct_case == 0.0f)
		{
			// vr_agct_keep1 = cvar_hget(cvarh_vr_agrunt_parry_chance);
			G->vr_agct_keep1 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_chance);
			// vr_agct_keep2 = cvar_hget(cvarh_vr_agrunt_parry_react);
			G->vr_agct_keep2 = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_react);
			// cvar_set("vr_agrunt_parry_chance", "1"); // (it sees every blow coming: a real one is always seen)
			bi::cvar_set (qstr::vr_agrunt_parry_chance, qstr::n1);
			// cvar_set("vr_agrunt_parry_react", "0");
			bi::cvar_set (qstr::vr_agrunt_parry_react, qstr::n0);
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// if(!cvar_hget(cvarh_vr_agrunt_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
		if (!QI (t0))
		{
			// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
		}
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// VR_AGPT_Fresh();
		qc::VR_AGPT_Fresh ();
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.4;
		G->vr_agt_until = G->time + 0.400000006f;
		// return;
		return;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vector fw = v_forward;
	fw = G->v_forward;
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// g.think = SUB_Null;
		Ent (g_).set (&qfields::think, G->SUB_Null);
		// g.nextthink = -1;
		Ent (g_).set (&qfields::nextthink, -1.0f);
		// g.velocity = '0 0 0';
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// g.enemy = p;
		Ent (g_).set (&qfields::enemy, Ent (p));
		// g.angles_y = p.angles_y + (vr_agct_case == VR_AGCT_FIST ? 180 : -90);
		t0 = E (p)->angles.y;
		if (G->vr_agct_case == G->AID_LAVA_NAILS_)
		{
			ternary = 180.0f;
		}
		else
		{
			ternary = -90.0f;
		}
		QSETF (g_, fld::angles_y, 729654, t0 + ternary);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// return;
		return;
	}
	// if(vr_agt_step == 2 || vr_agt_step == 3)
	if ((G->vr_agt_step == 2.0f) || (G->vr_agt_step == 3.0f))
	{
		// vector pt = VR_AGCT_Point(g, vr_agct_case);
		pt = qc::VR_AGCT_Point (Ent (g_), G->vr_agct_case);
		// VR_AGT_HandToHeight(p, pt_z);
		qc::VR_AGT_HandToHeight (Ent (p), pt.z);
		// vector off = p.handpos + fw * (VR_AGCT_REACH + VR_AGCT_RunUp(vr_agct_case)) - pt;
		// (the axe: a run-up of 24 units more, a full swing: from 7 units its blow was seen one frame before it struck the
		// gun (the tracked speed 0, then 1.1 m/s), parry 0.12, disarmed instead: flaky 1/5, then 0/3; +16: 0.38 and
		// still disarmed; +24: raised 1.00; testfix2)
		off = (E (p)->handpos + (fw * (G->AID_PLASMA_ + qc::VR_AGCT_RunUp (G->vr_agct_case == G->AID_LAVA_NAILS_)))) - pt;
		// off_z = 0;
		off.z = 0.0f;
		// setorigin(g, g.origin + off);
		bi::setorigin (Ent (g_), E (g_)->origin + off);
		// VR_AG_PlaceProp(g, g.vr_ag_prop);
		qc::VR_AG_PlaceProp (Ent (g_), E (g_)->vr_ag_prop);
		// vr_agt_step = vr_agt_step + 1;
		G->vr_agt_step = G->vr_agt_step + 1.0f;
		// vr_agt_until = time + 0.2;
		G->vr_agt_until = G->time + 0.200000003f;
		// if(vr_agt_step == 4)
		if (G->vr_agt_step == 4.0f)
		{
			// vr_agct_d = 0;
			G->vr_agct_d = 0.0f;
			// vr_agct_w = 0;
			G->vr_agct_w = 0.0f;
			// vr_agct_par = g.vr_agpar_last;
			G->vr_agct_par = E (g_)->vr_agpar_last;
			// vr_agct_dis = g.vr_ag_disarms;
			G->vr_agct_dis = E (g_)->vr_ag_disarms;
			// if(vr_agct_case == VR_AGCT_FIST)
			if (G->vr_agct_case == G->AID_LAVA_NAILS_)
			{
				// vr_agct_keep3 = cvar_hget(cvarh_vr_weapon_grip_mode);
				G->vr_agct_keep3 = qbi::cvar_hget (G->cvarh_vr_weapon_grip_mode);
				// cvar_set("vr_weapon_grip_mode", "1");
				bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
				// VRGiveEntWeapon(p, cVR_MainHand, WID_AXE, 0, 0);
				qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 2.0f, 0.0f, 0.0f);
				// vr_agt_until = time + 0.3;
				G->vr_agt_until = G->time + 0.300000012f;
			}
			// return;
		}
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// vr_agct_w = max(vr_agct_w, g.vr_agpar_w);
		G->vr_agct_w = qbi::max_ (G->vr_agct_w, E (g_)->vr_agpar_w);
		// vector pn = VR_AGCT_Point(g, vr_agct_case);
		pn = qc::VR_AGCT_Point (Ent (g_), G->vr_agct_case);
		// VR_AGT_HandToHeight(p, pn_z);
		qc::VR_AGT_HandToHeight (Ent (p), pn.z);
		// float on = vr_agct_case != VR_AGCT_FIST && vr_agct_d > 2 && cvar_hget(cvarh_vr_agrunt_grab_gap) < -0.25; // (on it, a little in)
		t5 = QI (G->vr_agct_d > 2.0f);
		t0 = (G->vr_agct_case != G->AID_LAVA_NAILS_) && QF (t5);
		if (QI (t0))
		{
			t5 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap) < -0.25f);
		}
		on = t0 && QF (t5);
		// if(!on && vr_agct_d < VR_AGCT_REACH + VR_AGCT_RunUp(vr_agct_case) + 6)
		t5 = QI (G->vr_agct_d < 13.0f + qc::VR_AGCT_RunUp (G->vr_agct_case == G->AID_LAVA_NAILS_));
		if ((!on) && QF (t5))
		{
			// if(vr_agct_case == VR_AGCT_FIST && cvar_hget(cvarh_vr_agrunt_debug) >= 1)
			t0 = G->vr_agct_case == G->AID_LAVA_NAILS_;
			if (QI (t0))
			{
				t5 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 1.0f);
			}
			if (t0 && QF (t5))
			{
				// VR_AG_SwingSpeed(p, cVR_MainHand), VR_AG_HandStrikes(p, cVR_MainHand), g.vr_agpar_w, p.vrbits0));
				t0 = qc::VR_AG_SwingSpeed (Ent (p), G->TRUE_);
				F (OFS_RETURN) = qc::VR_AG_HandStrikes (Ent (p), G->TRUE_);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::grab_anywhere_the_hand_at_1f, t0, F (OFS_RETURN), E (g_)->vr_agpar_w, E (p)->vrbits0)
				        .bits ())));
			}
			// float step = VR_AGCT_Speed(vr_agct_case) * frametime;
			F (OFS_RETURN) = qc::VR_AGCT_Speed (G->vr_agct_case);
			step = F (OFS_RETURN) * G->frametime;
			// cvar_set("vr_mock_hand_pull", sprintf("%.4f", cvar_hget(cvarh_vr_mock_hand_pull) - step));
			t0 = qbi::cvar_hget (G->cvarh_vr_mock_hand_pull) - step;
			bi::sprintf (qstr::n4f, t0);
			bi::cvar_set (qstr::vr_mock_hand_pull, Str (QI (F (OFS_RETURN))));
			// vr_agct_d = vr_agct_d + step * VRMetersToUnits();
			t0 = step * qc::VRMetersToUnits ();
			G->vr_agct_d = G->vr_agct_d + t0;
			// return;
			return;
		}
		// if(!on && vr_agct_case != VR_AGCT_FIST && vr_agt_index < 60)
		t0 = (!on) && (G->vr_agct_case != G->AID_LAVA_NAILS_);
		if (t0 && (G->vr_agt_index < 60.0f))
		{
			// vr_agt_index = vr_agt_index + 1;
			G->vr_agt_index = G->vr_agt_index + 1.0f;
			// setorigin(g, g.origin - fw * 0.5);
			bi::setorigin (Ent (g_), E (g_)->origin - (fw * 0.5f));
			// VR_AG_PlaceProp(g, g.vr_ag_prop);
			qc::VR_AG_PlaceProp (Ent (g_), E (g_)->vr_ag_prop);
			// return;
			return;
		}
		// vr_agt_index = 0;
		G->vr_agt_index = 0.0f;
		// vector pe = VR_AGCT_Point(g, vr_agct_case);
		pe = qc::VR_AGCT_Point (Ent (g_), G->vr_agct_case);
		// vlen(pe - p.handpos), (pe - p.handpos) * fw, pe_z - p.handpos_z));
		F (OFS_RETURN) = qbi::vlen (pe - E (p)->handpos);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::grab_anywhere_the_hand_1f_units,
		                                        F (OFS_RETURN),
		                                        qdot (pe - E (p)->handpos, fw),
		                                        pe.z - E (p)->handpos.z)
		                               .bits ())));
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_agt_until = time + 0.25; // (still a moment: a grab is a hand at rest closing)
		G->vr_agt_until = G->time + 0.25f;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// vr_agct_w = max(vr_agct_w, g.vr_agpar_w);
		G->vr_agct_w = qbi::max_ (G->vr_agct_w, E (g_)->vr_agpar_w);
		// if(vr_agct_case != VR_AGCT_FIST)
		if (G->vr_agct_case != G->AID_LAVA_NAILS_)
		{
			// vr_agt_clip = cvar_hget(cvarh_vr_agrunt_grab_gap);
			G->vr_agt_clip = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
			// cvar_set("vr_agrunt_disarm_yank", "1");
			bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
			// localcmd("+grabmain\n");
			bi::localcmd (qstr::grabmain_nl_2);
			// p.mainhand_lastgrabtime = time;
			Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
			// p.mainhand_lastreleasetime = time - 1;
			Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		}
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_agt_until = time + 0.2;
		G->vr_agt_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// vr_agct_w = max(vr_agct_w, g.vr_agpar_w);
	G->vr_agct_w = qbi::max_ (G->vr_agct_w, E (g_)->vr_agpar_w);
	// float parried = g.vr_agpar_last != vr_agct_par;
	parried = E (g_)->vr_agpar_last != G->vr_agct_par;
	// float dis = g.vr_ag_disarms - vr_agct_dis;
	dis = E (g_)->vr_ag_disarms - G->vr_agct_dis;
	// if(vr_agct_case == VR_AGCT_FIST)
	if (G->vr_agct_case == G->AID_LAVA_NAILS_)
	{
		// VR_AGT_Check(sprintf("grab anywhere: %s: its parry raised %.2f, parried %g, disarmed %g:", VR_AGCT_Name(vr_agct_case),
		I (OFS_RETURN) = qc::VR_AGCT_Name (G->vr_agct_case).id ();
		// vr_agct_w, parried, dis), vr_agct_w > 0.2);
		bi::sprintf (qstr::grab_anywhere_s_its_parry_raised, F (OFS_RETURN), G->vr_agct_w, parried, dis);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agct_w > 0.200000003f));
		// else
		// float taken = VR_AGPT_Taken(g, p);
	}
	else
	{
		taken = qc::VR_AGPT_Taken (Ent (g_), Ent (p));
		// VR_AGCT_Name(vr_agct_case), vr_agt_clip, vr_agct_d, taken, g.vr_ag_tug_pl == p),
		I (OFS_RETURN) = qc::VR_AGCT_Name (G->vr_agct_case).id ();
		bi::sprintf (qstr::grab_anywhere_s_the_fist_1f,
		             F (OFS_RETURN),
		             G->vr_agt_clip,
		             G->vr_agct_d,
		             taken,
		             float (E (g_)->vr_ag_tug_pl.ofs () == p));
		// sprintf(", its parry raised %.2f, parried %g, disarmed %g:", vr_agct_w, parried, dis)),
		t0 = F (OFS_RETURN);
		bi::sprintf (qstr::its_parry_raised_2f_parried_g, G->vr_agct_w, parried, dis);
		// taken && vr_agct_w == 0 && !parried && dis == 0);
		t0 = bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ();
		t5 = QI ((taken && (G->vr_agct_w == 0.0f)) && (!parried));
		qc::VR_AGT_Check (Str (QI (t0)), float (QF (t5) && (dis == 0.0f)));
		// localcmd("-grabmain\n");
	}
	bi::localcmd (qstr::grabmain_nl);
	// cvar_set("vr_mock_hand_pull", "0");
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	// cvar_set("vr_mock_hand_lift", "0");
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (Ent (p));
	// vr_agct_case = vr_agct_case + 1;
	G->vr_agct_case = G->vr_agct_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(vr_agct_case > VR_AGCT_FIST)
	if (G->vr_agct_case > G->AID_LAVA_NAILS_)
	{
		// vr_agct_case = 0;
		G->vr_agct_case = 0.0f;
		// VR_AGPT_Fresh();
		qc::VR_AGPT_Fresh ();
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// if(cvar_hget(cvarh_vr_agrunt_debug) == 0.5)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) == 0.5f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_debug", "0");
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0);
		}
		// cvar_set("vr_agrunt_parry_chance", ftos(vr_agct_keep1));
		bi::cvar_set (qstr::vr_agrunt_parry_chance, Str (QI (bi::ftos (G->vr_agct_keep1).bits ())));
		// cvar_set("vr_agrunt_parry_react", ftos(vr_agct_keep2));
		bi::cvar_set (qstr::vr_agrunt_parry_react, Str (QI (bi::ftos (G->vr_agct_keep2).bits ())));
		// cvar_set("vr_weapon_grip_mode", ftos(vr_agct_keep3));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_agct_keep3).bits ())));
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_close_test.qc:214
void VR_AGCT_Lying ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGCT_Lying);
	float u, step, dis, t0, t1;
	int p, g_, ternary, ternary_77503, s, ternary_77516, ternary_77517;
	glm::vec3 at, ternary_77507, to;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agct_case == 0 && !vr_agct_repeat)
		if ((G->vr_agct_case == 0.0f) && (!G->vr_agct_repeat))
		{
			// vr_agct_keep1 = cvar_hget(cvarh_vr_agrunt_disarm_deliberate);
			G->vr_agct_keep1 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_deliberate);
			// vr_agct_keep3 = cvar_hget(cvarh_vr_agrunt_disarm_yank);
			G->vr_agct_keep3 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
		}
		// cvar_set("vr_agrunt_disarm_deliberate", vr_agct_case == 0 ? ftos(vr_agct_keep1) : "0");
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
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (a grab would take it: only blows and falls here)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 110);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 110.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 3) { return; }
	t1 = G->vr_agt_step != 3.0f;
	if ((G->time < G->vr_agt_until) && t1)
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_Knockdown_Start(g);
		qc::VR_Knockdown_Start (Ent (g_));
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// ragdollshovetopple(g, v_forward * -1, 1, FALSE, 40);
		bi::ragdollshovetopple (Ent (g_), G->v_forward * -1.0f, 1.0f, G->cVR_OffHand, 40.0f);
		// vr_agct_dis = g.vr_ag_disarms;
		G->vr_agct_dis = E (g_)->vr_ag_disarms;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 1.6; // (down and still)
		G->vr_agt_until = G->time + 1.60000002f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AGT_Print(sprintf("lying: down (knockdown %g), it holds %s", g.vr_knockdown, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"));
		if (E (g_)->vr_ag_prop)
		{
			ternary_77503 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77503 = qstr::nothing.id ();
		}
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::lying_down_knockdown_g_it_holds, E (g_)->vr_knockdown, ternary_77503).bits ())));
		// vr_agct_d = 0;
		G->vr_agct_d = 0.0f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 3;
		G->vr_agt_until = G->time + 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// vector at = g.vr_ag_prop ? g.vr_ag_prop.origin : g.origin;
		if (E (g_)->vr_ag_prop)
		{
			ternary_77507 = E (E (g_)->vr_ag_prop)->origin;
		}
		else
		{
			ternary_77507 = E (g_)->origin;
		}
		at = ternary_77507;
		// vector to = at - p.origin;
		to = at - E (p)->origin;
		// to_z = 0;
		to.z = 0.0f;
		// if(vlen(to) > 20 && (p.flags & FL_ONGROUND))
		t0 = qbi::vlen (to) > 20.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
		}
		if (t0 && t1)
		{
			// to = normalize(to) * 150;
			to = qbi::normalize (to) * 150.0f;
			// p.velocity_x = to_x;
			QSETF (p, fld::velocity, 730060, to.x);
			// p.velocity_y = to_y;
			QSETF (p, fld::velocity_y, 730062, to.y);
		}
		// p.angles_y = vectoyaw(to);
		bi::vectoyaw (to);
		QSETF (p, fld::angles_y, 730066, F (OFS_RETURN));
		// p.v_angle_y = p.angles_y;
		QSETF (p, fld::v_angle_y, 730069, E (p)->angles.y);
		// p.fixangle = TRUE;
		Ent (p).set (&qfields::fixangle, G->TRUE_);
		// VR_AGT_HandToHeight(p, at_z);
		qc::VR_AGT_HandToHeight (Ent (p), at.z);
		// if(vr_agct_d < 24)
		if (G->vr_agct_d < 24.0f)
		{
			// float step = 0.8 * frametime;
			step = 0.800000012f * G->frametime;
			// cvar_set("vr_mock_hand_pull", sprintf("%.4f", cvar_hget(cvarh_vr_mock_hand_pull) - step));
			t0 = qbi::cvar_hget (G->cvarh_vr_mock_hand_pull) - step;
			bi::sprintf (qstr::n4f, t0);
			bi::cvar_set (qstr::vr_mock_hand_pull, Str (QI (F (OFS_RETURN))));
			// vr_agct_d = vr_agct_d + step * u;
			G->vr_agct_d = G->vr_agct_d + (step * u);
		}
		// if(g.vr_ag_prop && time < vr_agt_until)
		t1 = G->time < G->vr_agt_until;
		if (E (g_)->vr_ag_prop.bits () && t1)
		{
			// return; // (on until the 3 s are up, or it lets go)
			return;
		}
		// float dis = g.vr_ag_disarms - vr_agct_dis;
	}
	dis = E (g_)->vr_ag_disarms - G->vr_agct_dis;
	// vr_agct_case == 0 ? "as shipped" : "the old rules", g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", dis,
	if (G->vr_agct_case == 0.0f)
	{
		ternary_77516 = qstr::as_shipped.id ();
	}
	else
	{
		ternary_77516 = qstr::the_old_rules.id ();
	}
	if (E (g_)->vr_ag_prop)
	{
		ternary_77517 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77517 = qstr::nothing.id ();
		// g.vr_knockdown, g.vr_ag_fall_fling / u, vr_agct_d, vlen(p.origin - g.origin));
	}
	t0 = E (g_)->vr_ag_fall_fling / u;
	F (OFS_RETURN) = qbi::vlen (E (p)->origin - E (g_)->origin);
	s = bi::sprintf (qstr::lying_s_walked_up_and_reached,
	                 ternary_77516,
	                 ternary_77517,
	                 dis,
	                 E (g_)->vr_knockdown,
	                 t0,
	                 G->vr_agct_d,
	                 F (OFS_RETURN))
	        .id ();
	// if(vr_agct_case == 0)
	if (G->vr_agct_case == 0.0f)
	{
		// VR_AGT_Check(s, g.vr_ag_prop != world && dis == 0);
		t1 = dis == 0.0f;
		qc::VR_AGT_Check (Str (s), float ((E (g_)->vr_ag_prop != G->world) && t1));
		// else
		// VR_AGT_Print(s);
	}
	else
	{
		qc::VR_AGT_Print (Str (s));
		// cvar_set("vr_mock_hand_pull", "0");
	}
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	// cvar_set("vr_mock_hand_lift", "0");
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(vr_agct_case == 0 && vr_agct_repeat + 1 < cvar_hget(cvarh_scratch1))
	t0 = G->vr_agct_case == 0.0f;
	if (QI (t0))
	{
		t1 = G->vr_agct_repeat + 1.0f;
		t1 = t1 < qbi::cvar_hget (G->cvarh_scratch1);
	}
	if (t0 && t1)
	{
		// vr_agct_repeat = vr_agct_repeat + 1;
		G->vr_agct_repeat = G->vr_agct_repeat + 1.0f;
		// return;
		return;
	}
	// vr_agct_case = vr_agct_case + 1;
	G->vr_agct_case = G->vr_agct_case + 1.0f;
	// if(vr_agct_case > 1)
	if (G->vr_agct_case > 1.0f)
	{
		// vr_agct_case = 0;
		G->vr_agct_case = 0.0f;
		// vr_agct_repeat = 0;
		G->vr_agct_repeat = 0.0f;
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// cvar_set("vr_agrunt_disarm_deliberate", ftos(vr_agct_keep1));
		bi::cvar_set (qstr::vr_agrunt_disarm_deliberate, Str (QI (bi::ftos (G->vr_agct_keep1).bits ())));
		// cvar_set("vr_agrunt_disarm_yank", ftos(vr_agct_keep3));
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, Str (QI (bi::ftos (G->vr_agct_keep3).bits ())));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_close_test.qc:318
void VR_AGCT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGCT_Frame);
	// if(t == 65) { VR_AGCT_Grab(); }
	if (t == 65.0f)
	{
		qc::VR_AGCT_Grab ();
		// };
		return;
	}
	// else if(t == 66) { VR_AGCT_Lying(); }
	if (t == 66.0f)
	{
		qc::VR_AGCT_Lying ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGCT_Share ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGCT_Share (F (OFS_PARM0));
}
void VR_AGCT_Speed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGCT_Speed (F (OFS_PARM0));
}
void VR_AGCT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGCT_Name (F (OFS_PARM0)).id ();
}
void VR_AGCT_Point ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGCT_Point (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AGCT_Grab ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGCT_Grab ();
	QCPP_DONEG ();
}
void VR_AGCT_Lying ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGCT_Lying ();
	QCPP_DONEG ();
}
void VR_AGCT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGCT_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
