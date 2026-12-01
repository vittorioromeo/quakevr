// vr_armedgrunt_spear_test.cpp -- the game code of QuakeC's vr_armedgrunt_spear_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_util.h"
#include "gview/vr_armedgrunt_spear_test.h"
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
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGSP_Local = 20951;
constexpr int VR_AGSP_KeyCase = 20952;
constexpr int VR_AGSP_Frame = 20953;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agspear_and_not_the_sword_grunt {72866}; // "agspear: ... and not the sword grunt's sword (class %g; m..."
constexpr game::StrImm agspear_held_in_both_hands_two {72872}; // "agspear: held in both hands (two-handed %g)"
constexpr game::StrImm agspear_it_holds_the_spear_weapon {72871}; // "agspear: it holds the spear (weapon %g, kind %g, a pole w..."
constexpr game::StrImm agspear_its_thrust_hurts_you_0f {72877}; // "agspear: its thrust hurts you (%.0f damage, %g strikes)"
constexpr game::StrImm agspear_ready_its_head_at_its {72873}; // "agspear: ready, its head at its enemy (%.1f deg off, at m..."
constexpr game::StrImm agspear_the_grunt_is_gone {72870}; // "agspear: the grunt is gone"
constexpr game::StrImm agspear_the_pole_class_s_ready {72865}; // "agspear: the pole class's Ready key moves the spear grunt..."
constexpr game::StrImm agspear_the_spear_grunt_s_class {72867}; // "agspear: the spear grunt's class is the pole weapon's (%g)"
constexpr game::StrImm agspear_timed_out_no_blow_struck {72878}; // "agspear: timed out: no blow struck"
constexpr game::StrImm agspear_timed_out_on_the_pole {72869}; // "agspear: timed out on the pole class's key (step %g, swor..."
constexpr game::StrImm agspear_timed_out_readying_prop_g {72875}; // "agspear: timed out readying (prop %g, ready %.2f, act %g)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g_0_0_1_0_0 {72862}; // "%g 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
constexpr game::StrImm g_0_0_6_0_0 {72864}; // "%g 0 0 6 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm vr_agholds_report_nl {72868}; // "vr_agholds_report\n"
constexpr game::StrImm vr_agholds_report_nl_vr_eyeshot {72874}; // "vr_agholds_report\nvr_eyeshot 1\n"
constexpr game::StrImm vr_agrunt_poses {72861}; // "vr_agrunt_poses"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_eyeshot_1_nl {72876}; // "vr_eyeshot 1\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_spear_test.qc:29
glm::vec3 VR_AGSP_Local (Ent g_, Ent w)
{
	const FnFrame frame (fnum::VR_AGSP_Local);
	// VR_AGP_Body(g);
	qc::VR_AGP_Body (g_);
	// return VR_AGP_ToLocal(w.origin - g.origin);
	return qc::VR_AGP_ToLocal (E (w)->origin - E (g_)->origin);
}

// vr_armedgrunt_spear_test.qc:36
float VR_AGSP_KeyCase (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSP_KeyCase);
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float ternary;
	int t1 = I (77510); // (read before written on a path: the VM's slot)
	int s, t0;
	glm::vec3 d, ds;
	// entity s = vr_agsp_sw;
	s = G->vr_agsp_sw.ofs ();
	// if(s)
	if (s)
	{
		// s.enemy = vr_agsp_tgt;
		Ent (s).set (&qfields::enemy, G->vr_agsp_tgt);
		// s.nextthink = time + 1;
		t1 = QCPP_ADDRESS (s, fld::nextthink, 714160);
		QCPP_STOREP (t1, QI (G->time + 1.0f));
		// s.angles_y = vectoyaw(vr_agsp_tgt.origin - s.origin);
		bi::vectoyaw (E (G->vr_agsp_tgt)->origin - E (s)->origin);
		QSETF (s, fld::angles_y, 714166, F (OFS_RETURN));
	}
	// vr_agsp_n = vr_agsp_n + 1;
	G->vr_agsp_n = G->vr_agsp_n + 1.0f;
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!s)
		if (!s)
		{
			// makevectors('0 1 0' * g.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			// vr_agsp_sw = s = VR_AGT_Spawn(WID_SWORD, 60);
			I (OFS_RETURN) = qc::VR_AGT_Spawn (13.0f, 60.0f).ofs ();
			s = I (OFS_RETURN);
			G->vr_agsp_sw = Ent (I (OFS_RETURN));
			// setorigin(s, g.origin + v_right * 70); // (beside it, the same way)
			bi::setorigin (Ent (s), E (g_)->origin + (G->v_right * 70.0f));
			// return FALSE;
			return 0.0f;
		}
		// if(s.vr_ag_prop && s.vr_agp_rdy >= 0.99 && g.vr_agp_rdy >= 0.99 && !g.vr_ag_act && !s.vr_ag_act)
		t0 = E (s)->vr_ag_prop.ofs ();
		if (t0)
		{
			t1 = QI (E (s)->vr_agp_rdy >= 0.99000001f);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (E (g_)->vr_agp_rdy >= 0.99000001f);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (!E (g_)->vr_ag_act);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (!E (s)->vr_ag_act);
		}
		if (QF (t0) && QF (t1))
		{
			// g.vr_ag_kind * VR_AGK_KIND + VR_AGK_POLE * VR_AGK_CLASS + VR_AGK_AIM * VR_AGK_POSE));
			bi::sprintf (qstr::g_0_0_1_0_0, ((E (g_)->vr_ag_kind * 100000.0f) + 22000.0f) + 10.0f);
			bi::cvar_set (qstr::vr_agrunt_poses, Str (QI (F (OFS_RETURN))));
			// vr_agsp_n = 0;
			G->vr_agsp_n = 0.0f;
			// vr_agt_step = 1.5;
			G->vr_agt_step = 1.5f;
		}
		// return FALSE;
		return 0.0f;
	}
	// if(vr_agt_step == 1.5 && vr_agsp_n >= 4)
	if ((G->vr_agt_step == 1.5f) && (G->vr_agsp_n >= 4.0f))
	{
		// vr_agsp_at = VR_AGSP_Local(g, w);
		G->vr_agsp_at = qc::VR_AGSP_Local (g_, w);
		// vr_agsp_swat = VR_AGSP_Local(s, s.vr_ag_prop);
		G->vr_agsp_swat = qc::VR_AGSP_Local (Ent (s), E (s)->vr_ag_prop);
		// g.vr_ag_kind * VR_AGK_KIND + VR_AGK_POLE * VR_AGK_CLASS + VR_AGK_AIM * VR_AGK_POSE));
		bi::sprintf (qstr::g_0_0_6_0_0, ((E (g_)->vr_ag_kind * 100000.0f) + 22000.0f) + 10.0f);
		bi::cvar_set (qstr::vr_agrunt_poses, Str (QI (F (OFS_RETURN))));
		// vr_agsp_n = 0;
		G->vr_agsp_n = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return FALSE;
		return 0.0f;
	}
	// if(vr_agt_step == 2 && vr_agsp_n >= 4)
	if ((G->vr_agt_step == 2.0f) && (G->vr_agsp_n >= 4.0f))
	{
		// vector d = VR_AGSP_Local(g, w) - vr_agsp_at;
		QSETV (OFS_RETURN, qc::VR_AGSP_Local (g_, w));
		d = QV (OFS_RETURN) - G->vr_agsp_at;
		// vector ds = VR_AGSP_Local(s, s.vr_ag_prop) - vr_agsp_swat;
		QSETV (OFS_RETURN, qc::VR_AGSP_Local (Ent (s), E (s)->vr_ag_prop));
		ds = QV (OFS_RETURN) - G->vr_agsp_swat;
		// VR_AGT_Check(sprintf("agspear: the pole class's Ready key moves the spear grunt's spear (moved %v, want '0 0 5')", d),
		bi::sprintf (qstr::agspear_the_pole_class_s_ready, d);
		// vlen(d - '0 0 5') < 1);
		t0 = QI (F (OFS_RETURN));
		t1 = QI (qbi::vlen (d - glm::vec3 (0.0f, 0.0f, 5.0f)) < 1.0f);
		qc::VR_AGT_Check (Str (t0), QF (t1));
		// VR_AGT_Check(sprintf("agspear: ... and not the sword grunt's sword (class %g; moved %.2f)", VR_AGK_Class(s, s.vr_ag_prop),
		// vlen(ds)), vlen(ds) < 0.25 && VR_AGK_Class(s, s.vr_ag_prop) != VR_AGK_POLE);
		t0 = QI (qc::VR_AGK_Class (Ent (s), E (s)->vr_ag_prop));
		F (OFS_RETURN) = qbi::vlen (ds);
		bi::sprintf (qstr::agspear_and_not_the_sword_grunt, t0, F (OFS_RETURN));
		t0 = QI (F (OFS_RETURN));
		t1 = QI (qbi::vlen (ds) < 0.25f);
		if (t1)
		{
			t2 = qc::VR_AGK_Class (Ent (s), E (s)->vr_ag_prop) != 22.0f;
		}
		qc::VR_AGT_Check (Str (t0), float (QF (t1) && t2));
		// VR_AGT_Check(sprintf("agspear: the spear grunt's class is the pole weapon's (%g)", VR_AGK_Class(g, w)),
		F (OFS_RETURN) = qc::VR_AGK_Class (g_, w);
		bi::sprintf (qstr::agspear_the_spear_grunt_s_class, F (OFS_RETURN));
		// VR_AGK_Class(g, w) == VR_AGK_POLE);
		t0 = QI (F (OFS_RETURN));
		t1 = QI (qc::VR_AGK_Class (g_, w) == 22.0f);
		qc::VR_AGT_Check (Str (t0), QF (t1));
		// localcmd("vr_agholds_report\n"); // (its off hand rode the shaft: `both on the shaft` again)
		bi::localcmd (qstr::vr_agholds_report_nl);
		// vr_agsp_n = 0;
		G->vr_agsp_n = 0.0f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return FALSE;
		return 0.0f;
	}
	// if(vr_agt_step == 3 && vr_agsp_n >= 4)
	if ((G->vr_agt_step == 3.0f) && (G->vr_agsp_n >= 4.0f))
	{
		// cvar_set("vr_agrunt_poses", ""); // (the run starts with none: agspear_test.sh)
		bi::cvar_set (qstr::vr_agrunt_poses, qstr::empty);
		// s.think = SUB_Null; // (held still out of the hunt's way: case 1 counts the spear's blows' damage)
		Ent (s).set (&qfields::think, G->SUB_Null);
		// s.nextthink = -1;
		Ent (s).set (&qfields::nextthink, -1.0f);
		// s.enemy = world;
		Ent (s).set (&qfields::enemy, G->world);
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// setorigin(s, s.origin + v_right * 200);
		bi::setorigin (Ent (s), E (s)->origin + (G->v_right * 200.0f));
		// vr_agsp_sw = world;
		G->vr_agsp_sw = G->world;
		// return TRUE;
		return G->TRUE_;
	}
	// if(time >= vr_agt_until)
	if (G->time >= G->vr_agt_until)
	{
		// s ? s.vr_agp_rdy : -1), FALSE);
		if (s)
		{
			ternary = E (s)->vr_agp_rdy;
		}
		else
		{
			ternary = -1.0f;
		}
		F (OFS_PARM0) = bi::sprintf (qstr::agspear_timed_out_on_the_pole, G->vr_agt_step, ternary).bits ();
		F (OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL (714343, 2, qct::VR_AGT_Check);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_spear_test.qc:113
void VR_AGSP_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSP_Frame);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t2 = F (87691); // (read before written on a path: the VM's slot)
	float off, dmg, t0;
	int p, g_, w;
	glm::vec3 tip, to;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = g = VR_AGT_Spawn(VR_AG_CODE_SPEAR, 130);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (G->VR_BMT_FRAME_STOP_, 130.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// if(!vr_agsp_tgt)
		if (!G->vr_agsp_tgt)
		{
			// vr_agsp_tgt = spawn();
			G->vr_agsp_tgt = Ent (bi::spawn ().ofs ());
		}
		// makevectors('0 1 0' * p.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// setorigin(vr_agsp_tgt, g.origin + v_right * 80);
		bi::setorigin (G->vr_agsp_tgt, E (g_)->origin + (G->v_right * 80.0f));
		// setsize(vr_agsp_tgt, '-8 -8 -24', '8 8 32');
		bi::setsize (G->vr_agsp_tgt, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
		// vr_agsp_case = 0;
		G->vr_agsp_case = 0.0f;
		// vr_agsp_shot = 0;
		G->vr_agsp_shot = 0.0f;
		// vr_agt_until = time + 8;
		G->vr_agt_until = G->time + 8.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(!g || g.health <= 0)
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = E (g_)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// VR_AGT_Check("agspear: the grunt is gone", FALSE);
		qc::VR_AGT_Check (qstr::agspear_the_grunt_is_gone, G->cVR_OffHand);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// entity w = g.vr_ag_prop;
	w = E (g_)->vr_ag_prop.ofs ();
	// if(vr_agsp_case == 0)
	if (G->vr_agsp_case == 0.0f)
	{
		// g.enemy = vr_agsp_tgt;
		Ent (g_).set (&qfields::enemy, G->vr_agsp_tgt);
		// g.nextthink = time + 1;
		t1 = QF (QCPP_ADDRESS (g_, fld::nextthink, 714398));
		QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
		// g.angles_y = vectoyaw(vr_agsp_tgt.origin - g.origin);
		bi::vectoyaw (E (G->vr_agsp_tgt)->origin - E (g_)->origin);
		t0 = QF (QCPP_ADDRESS (g_, fld::angles_y, 714404));
		QCPP_STOREP (QI (t0), I (OFS_RETURN));
		// if(w && g.vr_agp_rdy >= 0.99 && !g.vr_ag_act && vr_agt_step == 1)
		if (w)
		{
			t0 = E (g_)->vr_agp_rdy >= 0.99000001f;
		}
		t0 = QF (w) && t0;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_ag_act;
		}
		t0 = t0 && t1;
		if (t0 && (G->vr_agt_step == 1.0f))
		{
			// vector tip = normalize(weaponmuzzle(w) - w.origin);
			QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (w)));
			tip = qbi::normalize (QV (OFS_RETURN) - E (w)->origin);
			// vector to = normalize(vr_agsp_tgt.origin + '0 0 4' - w.origin);
			to = qbi::normalize ((E (G->vr_agsp_tgt)->origin + glm::vec3 (0.0f, 0.0f, 4.0f)) - E (w)->origin);
			// float off = atan2(vlen(VR_Cross(tip, to)), tip * to) * (180 / 3.14159265);
			F (OFS_RETURN) = qbi::vlen (qc::VR_Cross (tip, to));
			off = bi::atan2 (F (OFS_RETURN), qdot (tip, to)) * 57.2957764f;
			// VR_ADMelee_Kind(w.weaponflags), VR_AGP_Pole(w)), w.weapon == WID_SWORD &&
			F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (w)->weaponflags);
			t0 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VR_AGP_Pole (Ent (w));
			bi::sprintf (qstr::agspear_it_holds_the_spear_weapon, E (w)->weapon, t0, F (OFS_RETURN));
			t0 = E (w)->weapon == 13.0f;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				// VR_ADMelee_Kind(w.weaponflags) == VR_SWORDKIND_SPEAR && VR_AGP_Pole(w));
				F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (w)->weaponflags);
				t2 = F (OFS_RETURN) == G->IID_HORN_OF_CONJURING_;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AGP_Pole (Ent (w));
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
			// VR_AGT_Check(sprintf("agspear: held in both hands (two-handed %g)", VR_AGP_TwoHanded(w)), VR_AGP_TwoHanded(w));
			F (OFS_RETURN) = qc::VR_AGP_TwoHanded (Ent (w));
			bi::sprintf (qstr::agspear_held_in_both_hands_two, F (OFS_RETURN));
			t0 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VR_AGP_TwoHanded (Ent (w));
			qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
			// VR_AGT_Check(sprintf("agspear: ready, its head at its enemy (%.1f deg off, at most %g)", off, VR_AGSP_AIM), off <= VR_AGSP_AIM);
			bi::sprintf (qstr::agspear_ready_its_head_at_its, off, G->IID_ROCKETS_);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (off <= G->IID_ROCKETS_));
			// localcmd("vr_agholds_report\nvr_eyeshot 1\n"); // (the eyes' view: <gamedir>/eyeshots)
			bi::localcmd (qstr::vr_agholds_report_nl_vr_eyeshot);
			// vr_agt_step = 2;
			G->vr_agt_step = 2.0f;
			// vr_agt_until = time + 0.5; // (the report and the screenshot's frames: the pose held)
			G->vr_agt_until = G->time + 0.5f;
			// return;
			return;
		}
		// if(vr_agt_step == 2 && time >= vr_agt_until)
		if ((G->vr_agt_step == 2.0f) && (G->time >= G->vr_agt_until))
		{
			// vr_agsp_case = 2;
			G->vr_agsp_case = 2.0f;
			// vr_agt_step = 1;
			G->vr_agt_step = 1.0f;
			// vr_agt_until = time + 8;
			G->vr_agt_until = G->time + 8.0f;
			// return;
			return;
		}
		// if(time >= vr_agt_until)
		if (G->time >= G->vr_agt_until)
		{
			// VR_AGT_Check(sprintf("agspear: timed out readying (prop %g, ready %.2f, act %g)", w != world, g.vr_agp_rdy, g.vr_ag_act), FALSE);
			F (OFS_PARM0) = bi::sprintf (qstr::agspear_timed_out_readying_prop_g,
			                             float (w != G->world.ofs ()),
			                             E (g_)->vr_agp_rdy,
			                             E (g_)->vr_ag_act)
			                    .bits ();
			F (OFS_PARM1) = G->cVR_OffHand;
			QCPP_CALL (714506, 2, qct::VR_AGT_Check);
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		}
		// return;
		return;
	}
	// if(vr_agsp_case == 2)
	if (G->vr_agsp_case == 2.0f)
	{
		// g.enemy = vr_agsp_tgt;
		Ent (g_).set (&qfields::enemy, G->vr_agsp_tgt);
		// g.nextthink = time + 1;
		Ent (g_).set (&qfields::nextthink, G->time + 1.0f);
		// g.angles_y = vectoyaw(vr_agsp_tgt.origin - g.origin);
		bi::vectoyaw (E (G->vr_agsp_tgt)->origin - E (g_)->origin);
		QSETF (g_, fld::angles_y, 714522, F (OFS_RETURN));
		// if(VR_AGSP_KeyCase(g, w))
		t0 = qc::VR_AGSP_KeyCase (Ent (g_), Ent (w)) != 0.0f;
		if (QI (t0))
		{
			// vr_agsp_case = 1;
			G->vr_agsp_case = 1.0f;
			// vr_agt_step = 1;
			G->vr_agt_step = 1.0f;
			// g.enemy = p;
			Ent (g_).set (&qfields::enemy, Ent (p));
			// vr_agsp_s0 = g.vr_ag_strikes;
			G->vr_agsp_s0 = E (g_)->vr_ag_strikes;
			// vr_agsp_d0 = vr_ag_player_dmg;
			G->vr_agsp_d0 = G->vr_ag_player_dmg;
			// vr_agt_until = time + 10;
			G->vr_agt_until = G->time + 10.0f;
			// VR_AGT_Hunt(g);
			qc::VR_AGT_Hunt (Ent (g_));
		}
		// return; // (its time-out: VR_AGSP_KeyCase's)
		return;
	}
	// if(!vr_agsp_shot && g.vr_ag_act == VR_AGP_SWING && g.vr_ag_act_hit)
	t0 = !G->vr_agsp_shot && E (g_)->vr_ag_act == G->VR_ATT_DAGGER_;
	if (t0 && E (g_)->vr_ag_act_hit)
	{
		// vr_agsp_shot = 1;
		G->vr_agsp_shot = 1.0f;
		// localcmd("vr_eyeshot 1\n");
		bi::localcmd (qstr::vr_eyeshot_1_nl);
	}
	// if(g.vr_ag_strikes > vr_agsp_s0)
	if (E (g_)->vr_ag_strikes > G->vr_agsp_s0)
	{
		// float dmg = vr_ag_player_dmg - vr_agsp_d0;
		dmg = G->vr_ag_player_dmg - G->vr_agsp_d0;
		// VR_AGT_Check(sprintf("agspear: its thrust hurts you (%.0f damage, %g strikes)", dmg, g.vr_ag_strikes - vr_agsp_s0), dmg > 0);
		bi::sprintf (qstr::agspear_its_thrust_hurts_you_0f, dmg, E (g_)->vr_ag_strikes - G->vr_agsp_s0);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (dmg > 0.0f));
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// if(time >= vr_agt_until)
	if (G->time >= G->vr_agt_until)
	{
		// VR_AGT_Check("agspear: timed out: no blow struck", FALSE);
		qc::VR_AGT_Check (qstr::agspear_timed_out_no_blow_struck, G->cVR_OffHand);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGSP_Local ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGSP_Local (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QSETV (OFS_RETURN, r);
}
void VR_AGSP_KeyCase ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGSP_KeyCase (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AGSP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGSP_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
