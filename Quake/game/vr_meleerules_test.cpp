// vr_meleerules_test.cpp -- the game code of QuakeC's vr_meleerules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/weapons.h"
#include "gview/vr_meleerules_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MRT_Spawn = 20945;
constexpr int VR_MRT_HuntAll = 20946;
constexpr int VR_MRT_Shown = 20947;
constexpr int VR_MRT_Frame = 20948;
constexpr int VR_MRT_SwingFrame = 20949;
constexpr int VR_MRT_ParryFrame = 20950;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm meleerules_a_side_step_out_of {72845}; // "meleerules: a side-step out of a sword's swing dodges it ..."
constexpr game::StrImm meleerules_a_sword_s_blow_from {72844}; // "meleerules: a sword's blow from ahead lands (%.0f damage)"
constexpr game::StrImm meleerules_case_g_timed_out_no {72846}; // "meleerules: case %g timed out (no blow struck)"
constexpr game::StrImm meleerules_near_you_s_health_g {72856}; // "meleerules: near you %s health %g takedamage %g"
constexpr game::StrImm meleerules_no_lost_soul_to_bite {72857}; // "meleerules: no lost soul to bite you"
constexpr game::StrImm meleerules_s_armed_g_0f_units {72847}; // "meleerules: %s armed %g, %.0f units, after you %g, rule %..."
constexpr game::StrImm meleerules_s_s_bite_parried_g {72860}; // "meleerules: %s's bite parried (%g bites parried, %g other..."
constexpr game::StrImm meleerules_show_melee_arcs_a_leap {72849}; // "meleerules: Show Melee Arcs: a leap (%s, reach %.0f)"
constexpr game::StrImm meleerules_show_melee_arcs_a_shove {72851}; // "meleerules: Show Melee Arcs: a shove's cone (%s, cone %.1..."
constexpr game::StrImm meleerules_show_melee_arcs_all_round {72850}; // "meleerules: Show Melee Arcs: all round (%s, reach %.0f, a..."
constexpr game::StrImm meleerules_show_melee_arcs_an_arc {72848}; // "meleerules: Show Melee Arcs: an arc (%s), the armed sword..."
constexpr game::StrImm meleerules_show_melee_arcs_off_its {72854}; // "meleerules: Show Melee Arcs off: its swing neither sent n..."
constexpr game::StrImm meleerules_show_melee_arcs_on_an {72853}; // "meleerules: Show Melee Arcs on: an armed sword's swing dr..."
constexpr game::StrImm meleerules_stepped_aside_0f_units_100 {72843}; // "meleerules: stepped aside (%.0f units, 100 deg off its fa..."
constexpr game::StrImm meleerules_the_lost_soul_spawns_g {72855}; // "meleerules: the lost soul spawns %g away, %g degrees left..."
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_lostsoul {57087}; // "monster_lostsoul"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm through_ad_s_marker_above_it {72859}; // " (through AD's marker above it)"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_enemy_melee_arc_show {52130}; // "vr_enemy_melee_arc_show"
constexpr game::StrImm vr_enemy_melee_arc_status_nl {72852}; // "vr_enemy_melee_arc_status\n"
constexpr game::StrImm vr_mock_hand_main_0_15 {72765}; // "vr_mock_hand main 0.15 1.35 -0.35 0 90 0\n"
constexpr game::StrImm vr_mock_hand_main_0_25 {72858}; // "vr_mock_hand main 0.25 0.8 -0.05 70 0 0\n"
constexpr game::StrImm vr_parry_test_guard {52764}; // "vr_parry_test_guard"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_meleerules_test.qc:24
void VR_MRT_Spawn (float choice, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MRT_Spawn);
	int os;
	// entity os = self;
	os = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(vr_agt_player.origin - at);
	bi::vectoyaw (E (G->vr_agt_player)->origin - at);
	QSETF (G->self, fld::angles_y, 713457, F (OFS_RETURN));
	// VR_EnemyDispenser_Spawn(choice);
	qc::VR_EnemyDispenser_Spawn (choice);
	// self = os;
	G->self = Ent (os);
	// };
}

// vr_meleerules_test.qc:35
void VR_MRT_HuntAll (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MRT_HuntAll);
	float t0, t1;
	int m;
	// entity m = findradius(p.origin, 800);
	RadiusList inRange (E (p)->origin, 800.0f);
	m = inRange.next ();
	// while(m)
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if((m.flags & FL_MONSTER) && m.health > 0)
		t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (m)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// VR_AGT_Hunt(m);
			qc::VR_AGT_Hunt (Ent (m));
		}
		// m = m.chain;
		m = inRange.next ();
	}
	// }
	// };
}

// vr_meleerules_test.qc:49
Ent VR_MRT_Shown (Ent p, float rule)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MRT_Shown);
	float t0, t1;
	int m;
	// entity m = findradius(p.origin, 800);
	RadiusList inRange (E (p)->origin, 800.0f);
	m = inRange.next ();
	// while(m)
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if((m.flags & FL_MONSTER) && m.health > 0 && m.vr_melee_rule == rule && m.vr_melee_shown > time - 0.5 &&
		t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (m)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (m)->vr_melee_rule == rule;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (m)->vr_melee_shown > (G->time - 0.5f);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// m.vr_melee_reach > 0)
			t1 = E (m)->vr_melee_reach > 0.0f;
		}
		if (t0 && t1)
		{
			// return m;
			return Ent (m);
		}
		// m = m.chain;
		m = inRange.next ();
	}
	// }
	// return world;
	return G->world;
}

// vr_meleerules_test.qc:64
void VR_MRT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MRT_Frame);
	float c, d, dmg, cone, t0, t1, t4;
	int p, g_, arc, ag, m, leap, round, shove;
	glm::vec3 to, a, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_mrt_case;
	c = G->vr_mrt_case;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c == 0)
		if (c == 0.0f)
		{
			// vr_mrt_keep_show = cvar_hget(cvarh_vr_enemy_melee_arc_show);
			G->vr_mrt_keep_show = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show);
		}
		// if(c <= 1)
		if (c <= 1.0f)
		{
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// vr_agt_grunt = g = VR_AGT_Spawn(WID_SWORD, 56);
			I (OFS_RETURN) = qc::VR_AGT_Spawn (13.0f, 56.0f).ofs ();
			g_ = I (OFS_RETURN);
			G->vr_agt_grunt = Ent (I (OFS_RETURN));
			// VR_AGT_Hunt(g);
			qc::VR_AGT_Hunt (Ent (g_));
			// vr_mrt_s0 = g.vr_ag_strikes;
			G->vr_mrt_s0 = E (g_)->vr_ag_strikes;
			// vr_mrt_d0 = vr_ag_player_dmg;
			G->vr_mrt_d0 = G->vr_ag_player_dmg;
			// vr_mrt_stepped = 0;
			G->vr_mrt_stepped = 0.0f;
			// vr_agt_until = time + 8;
			G->vr_agt_until = G->time + 8.0f;
			// else
			// cvar_set("vr_enemy_melee_arc_show", "1");
		}
		else
		{
			bi::cvar_set (qstr::vr_enemy_melee_arc_show, qstr::n1);
			// makevectors('0 1 0' * p.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			// VR_MRT_Spawn(11, p.origin - v_right * 160);
			qc::VR_MRT_Spawn (11.0f, E (p)->origin - (G->v_right * 160.0f));
			// makevectors('0 1 0' * p.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			// VR_MRT_Spawn(10, p.origin + v_right * 140);
			qc::VR_MRT_Spawn (10.0f, E (p)->origin + (G->v_right * 140.0f));
			// makevectors('0 1 0' * p.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			// VR_MRT_Spawn(19, p.origin + v_forward * 300 + '0 0 96');
			qc::VR_MRT_Spawn (19.0f, (E (p)->origin + (G->v_forward * 300.0f)) + glm::vec3 (0.0f, 0.0f, 96.0f));
			// vr_agt_until = time + 1;
			G->vr_agt_until = G->time + 1.0f;
			// vr_agt_step = 1;
		}
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(c == 2 && vr_agt_step == 1)
	if ((c == 2.0f) && (G->vr_agt_step == 1.0f))
	{
		// if(time >= vr_agt_until)
		if (G->time >= G->vr_agt_until)
		{
			// VR_MRT_HuntAll(p);
			qc::VR_MRT_HuntAll (Ent (p));
			// vr_agt_until = time + 1;
			G->vr_agt_until = G->time + 1.0f;
			// vr_agt_step = 2;
			G->vr_agt_step = 2.0f;
		}
		// return;
		return;
	}
	// if(c <= 1)
	if (c <= 1.0f)
	{
		// if(c == 1 && !vr_mrt_stepped && g.vr_ag_act == VR_AGP_SWING)
		t1 = !G->vr_mrt_stepped;
		t0 = (c == 1.0f) && t1;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_act == qk::VR_AGP_SWING;
		}
		if (t0 && t1)
		{
			// vector to = p.origin - g.origin;
			to = E (p)->origin - E (g_)->origin;
			// to_z = 0;
			to.z = 0.0f;
			// float d = vlen(to);
			d = qbi::vlen (to);
			// vector a = '0 0 0';
			a = glm::vec3 (0.0f, 0.0f, 0.0f);
			// a_y = g.angles_y - 100;
			a.y = E (g_)->angles.y - 100.0f;
			// makevectors(a);
			bi::makevectors (a);
			// setorigin(p, g.origin + v_forward * d + '0 0 1' * (p.origin_z - g.origin_z));
			v0 = E (g_)->origin + (G->v_forward * d);
			bi::setorigin (Ent (p), v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (p)->origin.z - E (g_)->origin.z)));
			// vr_mrt_stepped = time;
			G->vr_mrt_stepped = G->time;
			// VR_AGT_Print(sprintf("meleerules: stepped aside (%.0f units, 100 deg off its facing)", d));
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::meleerules_stepped_aside_0f_units_100, d).bits ())));
		}
		// if(g.vr_ag_strikes > vr_mrt_s0)
		if (E (g_)->vr_ag_strikes > G->vr_mrt_s0)
		{
			// float dmg = vr_ag_player_dmg - vr_mrt_d0;
			dmg = G->vr_ag_player_dmg - G->vr_mrt_d0;
			// if(c == 0)
			if (c == 0.0f)
			{
				// VR_AGT_Check(sprintf("meleerules: a sword's blow from ahead lands (%.0f damage)", dmg), dmg > 0);
				bi::sprintf (qstr::meleerules_a_sword_s_blow_from, dmg);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (dmg > 0.0f));
				// else
				// vr_mrt_stepped > 0, dmg), vr_mrt_stepped > 0 && dmg == 0);
			}
			else
			{
				bi::sprintf (qstr::meleerules_a_side_step_out_of, float (G->vr_mrt_stepped > 0.0f), dmg);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_mrt_stepped > 0.0f) && (dmg == 0.0f)));
				// vr_mrt_case = c + 1;
			}
			G->vr_mrt_case = c + 1.0f;
			// vr_agt_step = 0;
			G->vr_agt_step = 0.0f;
			// return;
			return;
		}
		// if(time >= vr_agt_until)
		if (G->time >= G->vr_agt_until)
		{
			// VR_AGT_Check(sprintf("meleerules: case %g timed out (no blow struck)", c), FALSE);
			F (OFS_PARM0) = bi::sprintf (qstr::meleerules_case_g_timed_out_no, c).bits ();
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (713656, 2, qct::VR_AGT_Check);
			// vr_mrt_case = c + 1;
			G->vr_mrt_case = c + 1.0f;
			// vr_agt_step = 0;
			G->vr_agt_step = 0.0f;
		}
		// return;
		return;
	}
	// if(time < vr_agt_until)
	if (G->time < G->vr_agt_until)
	{
		// return;
		return;
	}
	// entity arc = VR_MRT_Shown(p, VR_MELEE_RULE_ARC);
	arc = qc::VR_MRT_Shown (Ent (p), qk::VR_MELEE_RULE_ARC).ofs ();
	// entity ag = world;
	ag = G->world.ofs ();
	// entity m = findradius(p.origin, 800);
	RadiusList inRange (E (p)->origin, 800.0f);
	m = inRange.next ();
	// while(m)
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if(m.flags & FL_MONSTER)
		if ((float)((int)E (m)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// m.vr_ag, vlen(m.origin - p.origin), m.enemy == p, m.vr_melee_rule, time - m.vr_melee_shown));
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - E (p)->origin);
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::meleerules_s_armed_g_0f_units,
			                 E (m)->classname.bits (),
			                 E (m)->vr_ag,
			                 F (OFS_RETURN),
			                 float (E (m)->enemy.ofs () == p),
			                 E (m)->vr_melee_rule,
			                 G->time - E (m)->vr_melee_shown)
			        .bits ())));
		}
		// if(m.vr_ag && m.vr_melee_shown > time - 0.5 && m.vr_melee_rule == VR_MELEE_RULE_ARC)
		t0 = E (m)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (m)->vr_melee_shown > (G->time - 0.5f);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (m)->vr_melee_rule == qk::VR_MELEE_RULE_ARC;
		}
		if (t0 && t1)
		{
			// ag = m;
			ag = m;
		}
		// m = m.chain;
		m = inRange.next ();
	}
	// }
	// entity leap = VR_MRT_Shown(p, VR_MELEE_RULE_LEAP);
	leap = qc::VR_MRT_Shown (Ent (p), qk::VR_MELEE_RULE_LEAP).ofs ();
	// entity round = VR_MRT_Shown(p, VR_MELEE_RULE_ROUND);
	round = qc::VR_MRT_Shown (Ent (p), qk::VR_MELEE_RULE_ROUND).ofs ();
	// entity shove = VR_MRT_Shown(p, VR_MELEE_RULE_SHOVE);
	shove = qc::VR_MRT_Shown (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_).ofs ();
	// arc.classname, ag.vr_melee_reach, ag.vr_melee_arc), arc != world && ag != world && ag.vr_melee_reach > 62);
	bi::sprintf (qstr::meleerules_show_melee_arcs_an_arc, E (arc)->classname.bits (), E (ag)->vr_melee_reach, E (ag)->vr_melee_arc);
	t1 = F (OFS_RETURN);
	t4 = ag != G->world.ofs ();
	t0 = (arc != G->world.ofs ()) && t4;
	if (QI (t0))
	{
		t4 = E (ag)->vr_melee_reach > 62.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t4));
	// VR_AGT_Check(sprintf("meleerules: Show Melee Arcs: a leap (%s, reach %.0f)", leap.classname, leap.vr_melee_reach),
	bi::sprintf (qstr::meleerules_show_melee_arcs_a_leap, E (leap)->classname.bits (), E (leap)->vr_melee_reach);
	// leap.classname == "monster_tarbaby");
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (QCPP_SEQ (E (leap)->classname, qstr::monster_tarbaby)));
	// round.vr_melee_reach, round.vr_melee_arc), round.classname == "monster_dragon" && round.vr_melee_arc == 180);
	bi::sprintf (qstr::meleerules_show_melee_arcs_all_round,
	             E (round)->classname.bits (),
	             E (round)->vr_melee_reach,
	             E (round)->vr_melee_arc);
	t0 = QCPP_SEQ (E (round)->classname, qstr::monster_dragon);
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t4 = E (round)->vr_melee_arc == 180.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t4));
	// entity os = self;
	// self = g;
	{
		const SelfScope selfScope {Ent (g_)};
		// float cone = VR_MeleeArc_ShoveAngle();
		cone = qc::VR_MeleeArc_ShoveAngle ();
		// self = os;
	}
	// shove.classname, shove.vr_melee_arc, shove.vr_melee_reach, cone),
	bi::sprintf (qstr::meleerules_show_melee_arcs_a_shove,
	             E (shove)->classname.bits (),
	             E (shove)->vr_melee_arc,
	             E (shove)->vr_melee_reach,
	             cone);
	// shove != world && shove.vr_melee_arc > 0 && fabs(cone - 60) < 1);
	t0 = shove != G->world.ofs ();
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t4 = E (shove)->vr_melee_arc > 0.0f;
	}
	t0 = t0 && t4;
	if (QI (t0))
	{
		t4 = qbi::fabs (cone - 60.0f) < 1.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t4));
	// localcmd("vr_enemy_melee_arc_status\n");
	bi::localcmd (qstr::vr_enemy_melee_arc_status_nl);
	// cvar_set("vr_enemy_melee_arc_show", ftos(vr_mrt_keep_show));
	bi::cvar_set (qstr::vr_enemy_melee_arc_show, Str (QI (bi::ftos (G->vr_mrt_keep_show).bits ())));
	// vr_mrt_case = 0;
	G->vr_mrt_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_meleerules_test.qc:199
void VR_MRT_SwingFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MRT_SwingFrame);
	float c, struck, sent, fast, drawn, remote, t0, t1;
	int g_, ternary;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_mrt_case;
	c = G->vr_mrt_case;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c == 0)
		if (c == 0.0f)
		{
			// vr_mrt_keep_show = cvar_hget(cvarh_vr_enemy_melee_arc_show);
			G->vr_mrt_keep_show = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show);
		}
		// cvar_set("vr_enemy_melee_arc_show", c == 0 ? "1" : "0");
		if (c == 0.0f)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_enemy_melee_arc_show, Str (ternary));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SWORD, 56);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (13.0f, 56.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_mrt_s0 = g.vr_ag_strikes;
		G->vr_mrt_s0 = E (g_)->vr_ag_strikes;
		// vr_mrt_sent0 = vr_meleearc_swing_sent;
		G->vr_mrt_sent0 = G->vr_meleearc_swing_sent;
		// vr_mrt_fast0 = vr_meleearc_swing_fast;
		G->vr_mrt_fast0 = G->vr_meleearc_swing_fast;
		// vr_mrt_drawn0 = meleeshowfoe(world, -1, '0 0 0', '0 0 0', 0);
		G->vr_mrt_drawn0 = bi::meleeshowfoe (G->world, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
		// vr_agt_until = time + 8;
		G->vr_agt_until = G->time + 8.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// float struck = g.vr_ag_strikes > vr_mrt_s0;
	struck = E (g_)->vr_ag_strikes > G->vr_mrt_s0;
	// if(!struck && time < vr_agt_until)
	if ((!struck) && (G->time < G->vr_agt_until))
	{
		// return;
		return;
	}
	// float sent = vr_meleearc_swing_sent - vr_mrt_sent0;
	sent = G->vr_meleearc_swing_sent - G->vr_mrt_sent0;
	// float fast = vr_meleearc_swing_fast - vr_mrt_fast0;
	fast = G->vr_meleearc_swing_fast - G->vr_mrt_fast0;
	// float drawn = meleeshowfoe(world, -1, '0 0 0', '0 0 0', 0) - vr_mrt_drawn0;
	bi::meleeshowfoe (G->world, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	drawn = F (OFS_RETURN) - G->vr_mrt_drawn0;
	// if(c == 0)
	if (c == 0.0f)
	{
		// "its swing-through; drawn %g frames)", struck, sent, fast, drawn), struck && sent > 0 && fast > 0 && drawn > 0);
		t0 = bi::sprintf (qstr::meleerules_show_melee_arcs_on_an, struck, sent, fast, drawn).bits ();
		t1 = (struck && (sent > 0.0f)) && (fast > 0.0f);
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && (drawn > 0.0f)));
		// vr_mrt_case = 1;
		G->vr_mrt_case = 1.0f;
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// return;
		return;
	}
	// float remote = meleeshowfoe(world, -2, '0 0 0', '0 0 0', 0);
	remote = bi::meleeshowfoe (G->world, -2.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// "remote client drawing them %g)", struck, sent, drawn, remote), struck && (sent == 0 || remote) && drawn == 0);
	t0 = bi::sprintf (qstr::meleerules_show_melee_arcs_off_its, struck, sent, drawn, remote).bits ();
	t1 = struck != 0.0f;
	if (QI (t1))
	{
		t1 = (sent == 0.0f) || remote;
	}
	qc::VR_AGT_Check (Str (QI (t0)), float ((struck && t1) && (drawn == 0.0f)));
	// cvar_set("vr_enemy_melee_arc_show", ftos(vr_mrt_keep_show));
	bi::cvar_set (qstr::vr_enemy_melee_arc_show, Str (QI (bi::ftos (G->vr_mrt_keep_show).bits ())));
	// vr_mrt_case = 0;
	G->vr_mrt_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_meleerules_test.qc:255
void VR_MRT_ParryFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MRT_ParryFrame);
	float t1 = F (87690); // (read before written on a path: the VM's slot)
	float d, bestyaw, a, best, woke, chomp, chomping, t0;
	int p, m, mon, en, via;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(!vr_mrt_wait)
		if (!QI (G->vr_mrt_wait))
		{
			// vr_mrt_wait = time + 3;
			G->vr_mrt_wait = G->time + 3.0f;
			// entity wasGive = self;
			// self = p;
			{
				const SelfScope selfScope {Ent (p)};
				// VRGiveEntWeapon(p, cVR_MainHand, WID_CROWBAR, 0, WeaponIdToBaseClipSize(WID_CROWBAR));
				F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (17.0f);
				qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 17.0f, 0.0f, F (OFS_RETURN));
				// W_SetCurrentAmmoFor(cVR_MainHand);
				qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
				// self = wasGive;
			}
			// vr_mrt_grip0 = cvar_hget(cvarh_vr_weapon_grip_mode);
			G->vr_mrt_grip0 = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
			// cvar_set("vr_weapon_grip_mode", "1");
			bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
			// float d = 0;
			d = 0.0f;
			// float bestyaw = 0;
			bestyaw = 0.0f;
			// for(float a = 0; a < 360; a += 45)
			a = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(a < 360.0f))
					break;
				// makevectors('0 1 0' * (p.angles_y + a));
				bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + a));
				// traceline(p.origin + '0 0 16', p.origin + '0 0 16' + v_forward * 400, TRUE, p);
				bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
				               (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 400.0f),
				               1.0f,
				               Ent (p));
				// if(min(300, trace_fraction * 400 - 48) > d + 1)
				if (qbi::min_ (300.0f, (G->trace_fraction * 400.0f) - 48.0f) > (d + 1.0f))
				{
					// d = min(300, trace_fraction * 400 - 48);
					d = qbi::min_ (300.0f, (G->trace_fraction * 400.0f) - 48.0f);
					// bestyaw = a;
					bestyaw = a;
				}
				// }
				a = a + 45.0f;
			}
			// makevectors('0 1 0' * (p.angles_y + bestyaw));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + bestyaw));
			// "200-400)", d, bestyaw));
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::meleerules_the_lost_soul_spawns_g, d, bestyaw).bits ())));
			// VR_MRT_Spawn(207, p.origin + v_forward * d + '0 0 16'); // (AD's monster readies itself a moment after it spawns)
			qc::VR_MRT_Spawn (207.0f, (E (p)->origin + (G->v_forward * d)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		}
		// vr_mrt_mon = world;
		G->vr_mrt_mon = G->world;
		// float best = 1000;
		best = 1000.0f;
		// entity m = nextent(world);
		m = bi::nextent (G->world).ofs ();
		// while(m)
		for (;;)
		{
			frame.loop ();
			if (!m)
				break;
			// if(m.classname == "monster_lostsoul" && m.health > 0 && m.takedamage && vlen(m.origin - p.origin) < best)
			t0 = QCPP_SEQ (E (m)->classname, qstr::monster_lostsoul) && E (m)->health > 0.0f;
			t1 = E (m)->takedamage;
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (m)->origin - E (p)->origin) < best;
			}
			if (t0 && t1)
			{
				// vr_mrt_mon = m;
				G->vr_mrt_mon = Ent (m);
				// best = vlen(m.origin - p.origin);
				best = qbi::vlen (E (m)->origin - E (p)->origin);
			}
			// m = nextent(m);
			m = bi::nextent (Ent (m)).ofs ();
		}
		// }
		// if(!vr_mrt_mon)
		if (!G->vr_mrt_mon)
		{
			// if(time >= vr_mrt_wait)
			if (G->time >= G->vr_mrt_wait)
			{
				// m = findradius(p.origin, 400);
				RadiusList inRange (E (p)->origin, 400.0f);
				m = inRange.next ();
				// while(m)
				for (;;)
				{
					frame.loop ();
					if (!m)
						break;
					// m.takedamage));
					qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::meleerules_near_you_s_health_g,
					                                        E (m)->classname.bits (),
					                                        E (m)->health,
					                                        E (m)->takedamage)
					                               .bits ())));
					// m = m.chain;
					m = inRange.next ();
				}
				// }
				// VR_AGT_Check("meleerules: no lost soul to bite you", FALSE);
				qc::VR_AGT_Check (qstr::meleerules_no_lost_soul_to_bite, 0.0f);
				// vr_mrt_wait = 0;
				G->vr_mrt_wait = 0.0f;
				// cvar_set("vr_agrunt_test", "0");
				bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			}
			// return;
			return;
		}
		// entity os = self;
		// self = vr_mrt_mon;
		{
			const SelfScope selfScope2 (G->vr_mrt_mon);
			// float woke = AD_TestWake(p);
			woke = qc::AD_TestWake (game::self (), Ent (p));
			// self = os;
		}
		// if(!woke)
		if (!QI (woke))
		{
			// VR_AGT_Hunt(vr_mrt_mon);
			qc::VR_AGT_Hunt (G->vr_mrt_mon);
		}
		// vr_mrt_wait = 0;
		G->vr_mrt_wait = 0.0f;
		// vr_mrt_p0 = vr_parry_count;
		G->vr_mrt_p0 = G->vr_parry_count;
		// vr_mrt_bites = vr_mrt_others = 0;
		G->vr_mrt_others = 0.0f;
		G->vr_mrt_bites = 0.0f;
		// vr_mrt_guard = cvar_hget(cvarh_vr_parry_test_guard);
		G->vr_mrt_guard = qbi::cvar_hget (G->cvarh_vr_parry_test_guard);
		// cvar_set("vr_parry_test_guard", "0");
		bi::cvar_set (qstr::vr_parry_test_guard, qstr::n0);
		// localcmd("vr_mock_hand main 0.25 0.8 -0.05 70 0 0\n");
		bi::localcmd (qstr::vr_mock_hand_main_0_25);
		// vr_agt_until = time + 8;
		G->vr_agt_until = G->time + 8.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// entity mon = vr_mrt_mon;
	mon = G->vr_mrt_mon.ofs ();
	// float chomp = mon.frame - ad_LOST_MELEE * ad_LOST_ANIMBLOCK;
	chomp = E (mon)->frame - 48.0f;
	// float chomping = chomp >= 0 && chomp < ad_LOST_ANIMBLOCK; // (ad_lost_melee2's frames)
	chomping = (chomp >= 0.0f) && (chomp < qk::ad_LOST_ANIMBLOCK);
	// if(mon.frame >= ad_LOST_CHARGE * ad_LOST_ANIMBLOCK && chomp < ad_LOST_ANIMBLOCK)
	if ((E (mon)->frame >= 42.0f) && (chomp < qk::ad_LOST_ANIMBLOCK))
	{
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (The player turns to what bites them: a ram that missed, off an edge of the floor, leaves the soul biting from the side,
	// where a guard held across the front rightly parries nothing.)
	if (chomping && E (mon)->frame == 48.0f)
	{
		Ent (p).set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (E (mon)->origin - E (p)->origin), 0.0f));
		Ent (p).set (&qfields::fixangle, 1.0f);
	}
	// if(chomping && !cvar_hget(cvarh_vr_parry_test_guard))
	t0 = chomping != 0.0f;
	if (QI (t0))
	{
		t0 = !qbi::cvar_hget (G->cvarh_vr_parry_test_guard);
	}
	if (chomping && t0)
	{
		// cvar_set("vr_parry_test_guard", "1");
		bi::cvar_set (qstr::vr_parry_test_guard, qstr::n1);
		// localcmd("vr_mock_hand main 0.15 1.35 -0.35 0 90 0\n"); // (the crowbar across again)
		bi::localcmd (qstr::vr_mock_hand_main_0_15);
	}
	// if(vr_parry_count > vr_mrt_p0)
	if (G->vr_parry_count > G->vr_mrt_p0)
	{
		// vr_mrt_p0 = vr_parry_count;
		G->vr_mrt_p0 = G->vr_parry_count;
		// if(vr_parry_count_by == mon && chomping)
		if ((G->vr_parry_count_by.ofs () == mon) && chomping)
		{
			// vr_mrt_bites = vr_mrt_bites + 1;
			G->vr_mrt_bites = G->vr_mrt_bites + 1.0f;
			// else
			// vr_mrt_others = vr_mrt_others + 1;
		}
		else
		{
			G->vr_mrt_others = G->vr_mrt_others + 1.0f;
			// if(vr_mrt_bites > 0 || time >= vr_agt_until)
		}
	}
	t1 = G->time >= G->vr_agt_until;
	if ((G->vr_mrt_bites > 0.0f) || t1)
	{
		// entity en = mon.enemy;
		en = E (mon)->enemy.ofs ();
		// string via = "";
		via = qstr::empty.id ();
		// if(en.ad_classtype == ad_CT_ENEMYTARGET && en.state == ad_STATE_ON)
		if (E (en)->ad_classtype == qk::ad_CT_ENEMYTARGET && E (en)->state == qk::ad_STATE_ON)
		{
			// en = en.enemy;
			en = E (en)->enemy.ofs ();
			// via = " (through AD's marker above it)";
			via = qstr::through_ad_s_marker_above_it.id ();
		}
		// "%g, enemy %s%s)", mon.classname, vr_mrt_bites, vr_mrt_others, vlen(mon.origin - vr_agt_player.origin),
		F (OFS_RETURN) = qbi::vlen (E (mon)->origin - E (G->vr_agt_player)->origin);
		// mon.health, en.classname, via), vr_mrt_bites > 0);
		bi::sprintf (qstr::meleerules_s_s_bite_parried_g,
		             E (mon)->classname.bits (),
		             G->vr_mrt_bites,
		             G->vr_mrt_others,
		             F (OFS_RETURN),
		             E (mon)->health,
		             E (en)->classname.bits (),
		             via);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_mrt_bites > 0.0f));
		// cvar_set("vr_parry_test_guard", ftos(vr_mrt_guard));
		bi::cvar_set (qstr::vr_parry_test_guard, Str (QI (bi::ftos (G->vr_mrt_guard).bits ())));
		// cvar_set("vr_weapon_grip_mode", ftos(vr_mrt_grip0));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_mrt_grip0).bits ())));
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MRT_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_MRT_Spawn (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_MRT_HuntAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_MRT_HuntAll (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MRT_Shown ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_MRT_Shown (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_MRT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_MRT_Frame ();
	QCPP_DONEG ();
}
void VR_MRT_SwingFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_MRT_SwingFrame ();
	QCPP_DONEG ();
}
void VR_MRT_ParryFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_MRT_ParryFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
