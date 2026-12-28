// vr_meleerules_test.cpp -- the game code of QuakeC's vr_meleerules_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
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
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_meleerules_test.qc:24
void VR_MRT_Spawn (float choice, glm::vec3 at)
{
	QCPP_FN (VR_MRT_Spawn);
	int os = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (G->vr_agt_player)->origin - at);
	QSETF (G->self, fld::angles_y, 713457, F (OFS_RETURN));
	qc::VR_EnemyDispenser_Spawn (choice);
	G->self = Ent (os);
}

// vr_meleerules_test.qc:35
void VR_MRT_HuntAll (Ent p)
{
	QCPP_FN (VR_MRT_HuntAll);
	RadiusList inRange (E (p)->origin, 800.0f);
	int m = inRange.next ();
	while (frame.turn () && m)
	{
		if ((float)((int)E (m)->flags & (int)qk::FL_MONSTER) && (E (m)->health > 0.0f))
		{
			qc::VR_AGT_Hunt (Ent (m));
		}
		m = inRange.next ();
	}
}

// vr_meleerules_test.qc:49
Ent VR_MRT_Shown (Ent p, float rule)
{
	QCPP_FN (VR_MRT_Shown);
	RadiusList inRange (E (p)->origin, 800.0f);
	int m = inRange.next ();
	while (frame.turn () && m)
	{
		float t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		float t1 = (t0 != 0.0f) && (E (m)->health > 0.0f);
		if (t0 && t1 && (E (m)->vr_melee_rule == rule) && (E (m)->vr_melee_shown > (G->time - 0.5f)) &&
		    (E (m)->vr_melee_reach > 0.0f))
		{
			return Ent (m);
		}
		m = inRange.next ();
	}
	return G->world;
}

// vr_meleerules_test.qc:64
void VR_MRT_Frame ()
{
	QCPP_FN (VR_MRT_Frame);
	float cone;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_mrt_case;
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0.0f)
		{
			G->vr_mrt_keep_show = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show);
		}
		if (c <= 1.0f)
		{
			qc::VR_AGPT_Clear ();
			int t90 = qc::VR_AGT_Spawn (WID_SWORD, 56.0f).ofs ();
			g_ = t90;
			G->vr_agt_grunt = Ent (t90);
			qc::VR_AGT_Hunt (Ent (g_));
			G->vr_mrt_s0 = E (g_)->vr_ag_strikes;
			G->vr_mrt_d0 = G->vr_ag_player_dmg;
			G->vr_mrt_stepped = 0.0f;
			G->vr_agt_until = G->time + 8.0f;
		}
		else
		{
			bi::cvar_set (QS ("vr_enemy_melee_arc_show"), QS ("1"));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			qc::VR_MRT_Spawn (11.0f, E (p)->origin - (G->v_right * 160.0f));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			qc::VR_MRT_Spawn (10.0f, E (p)->origin + (G->v_right * 140.0f));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			qc::VR_MRT_Spawn (19.0f, (E (p)->origin + (G->v_forward * 300.0f)) + glm::vec3 (0.0f, 0.0f, 96.0f));
			G->vr_agt_until = G->time + 1.0f;
		}
		G->vr_agt_step = 1.0f;
		return;
	}
	if ((c == 2.0f) && (G->vr_agt_step == 1.0f))
	{
		if (G->time >= G->vr_agt_until)
		{
			qc::VR_MRT_HuntAll (Ent (p));
			G->vr_agt_until = G->time + 1.0f;
			G->vr_agt_step = 2.0f;
		}
		return;
	}
	if (c <= 1.0f)
	{
		if ((c == 1.0f) && !G->vr_mrt_stepped && (E (g_)->vr_ag_act == qk::VR_AGP_SWING))
		{
			glm::vec3 to = E (p)->origin - E (g_)->origin;
			to.z = 0.0f;
			float d = qbi::vlen (to);
			glm::vec3 a = glm::vec3 (0.0f, 0.0f, 0.0f);
			a.y = E (g_)->angles.y - 100.0f;
			bi::makevectors (a);
			bi::setorigin (Ent (p),
			               (E (g_)->origin + (G->v_forward * d)) +
			                   (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (p)->origin.z - E (g_)->origin.z)));
			G->vr_mrt_stepped = G->time;
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (QS ("meleerules: stepped aside (%.0f units, 100 deg off its facing)"), d).bits ())));
		}
		if (E (g_)->vr_ag_strikes > G->vr_mrt_s0)
		{
			float dmg = G->vr_ag_player_dmg - G->vr_mrt_d0;
			if (c == 0.0f)
			{
				bi::sprintf (QS ("meleerules: a sword's blow from ahead lands (%.0f damage)"), dmg);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (dmg > 0.0f));
			}
			else
			{
				bi::sprintf (QS ("meleerules: a side-step out of a sword's swing dodges it (stepped %g, %.0f damage)"),
				             float (G->vr_mrt_stepped > 0.0f),
				             dmg);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_mrt_stepped > 0.0f) && (dmg == 0.0f)));
			}
			G->vr_mrt_case = c + 1.0f;
			G->vr_agt_step = 0.0f;
			return;
		}
		if (G->time >= G->vr_agt_until)
		{
			F (OFS_PARM0) = bi::sprintf (QS ("meleerules: case %g timed out (no blow struck)"), c).bits ();
			F (OFS_PARM1) = 0.0f;
			QCPP_CALL (713656, 2, game::entry<qc::VR_AGT_Check>);
			G->vr_mrt_case = c + 1.0f;
			G->vr_agt_step = 0.0f;
		}
		return;
	}
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	int arc = qc::VR_MRT_Shown (Ent (p), qk::VR_MELEE_RULE_ARC).ofs ();
	int ag = G->world.ofs ();
	RadiusList inRange (E (p)->origin, 800.0f);
	int m = inRange.next ();
	while (frame.turn () && m)
	{
		if ((float)((int)E (m)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - E (p)->origin);
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("meleerules: %s armed %g, %.0f units, after you %g, rule %g shown %.2f s ago"),
			                 E (m)->classname.bits (),
			                 E (m)->vr_ag,
			                 F (OFS_RETURN),
			                 float (E (m)->enemy.ofs () == p),
			                 E (m)->vr_melee_rule,
			                 G->time - E (m)->vr_melee_shown)
			        .bits ())));
		}
		if (E (m)->vr_ag && (E (m)->vr_melee_shown > (G->time - 0.5f)) && (E (m)->vr_melee_rule == qk::VR_MELEE_RULE_ARC))
		{
			ag = m;
		}
		m = inRange.next ();
	}
	int leap = qc::VR_MRT_Shown (Ent (p), qk::VR_MELEE_RULE_LEAP).ofs ();
	int round = qc::VR_MRT_Shown (Ent (p), qk::VR_MELEE_RULE_ROUND).ofs ();
	int shove = qc::VR_MRT_Shown (Ent (p), qk::VR_MELEE_RULE_SHOVE).ofs ();
	bi::sprintf (QS ("meleerules: Show Melee Arcs: an arc (%s), the armed sword's (reach %.0f, arc %.0f)"),
	             E (arc)->classname.bits (),
	             E (ag)->vr_melee_reach,
	             E (ag)->vr_melee_arc);
	float t1 = F (OFS_RETURN);
	float t4 = ag != G->world.ofs ();
	float t0 = (arc != G->world.ofs ()) && t4;
	if (QI (t0))
	{
		t4 = E (ag)->vr_melee_reach > 62.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t4));
	bi::sprintf (QS ("meleerules: Show Melee Arcs: a leap (%s, reach %.0f)"),
	             E (leap)->classname.bits (),
	             E (leap)->vr_melee_reach);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (QCPP_SEQ (E (leap)->classname, QS ("monster_tarbaby"))));
	bi::sprintf (QS ("meleerules: Show Melee Arcs: all round (%s, reach %.0f, arc %.0f)"),
	             E (round)->classname.bits (),
	             E (round)->vr_melee_reach,
	             E (round)->vr_melee_arc);
	t0 = QCPP_SEQ (E (round)->classname, QS ("monster_dragon"));
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t4 = E (round)->vr_melee_arc == 180.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t4));
	{
		const SelfScope selfScope {Ent (g_)};
		cone = qc::VR_MeleeArc_ShoveAngle ();
	}
	bi::sprintf (QS ("meleerules: Show Melee Arcs: a shove's cone (%s, cone %.1f, reach %.0f; a grunt-sized one's %.1f)"),
	             E (shove)->classname.bits (),
	             E (shove)->vr_melee_arc,
	             E (shove)->vr_melee_reach,
	             cone);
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
	bi::localcmd (QS ("vr_enemy_melee_arc_status\n"));
	bi::cvar_set (QS ("vr_enemy_melee_arc_show"), Str (QI (bi::ftos (G->vr_mrt_keep_show).bits ())));
	G->vr_mrt_case = 0.0f;
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_meleerules_test.qc:199
void VR_MRT_SwingFrame ()
{
	QCPP_FN (VR_MRT_SwingFrame);
	float t0;
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_mrt_case;
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0.0f)
		{
			G->vr_mrt_keep_show = qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_show);
		}
		bi::cvar_set (QS ("vr_enemy_melee_arc_show"), Str (c == 0.0f ? QS ("1").id () : QS ("0").id ()));
		qc::VR_AGPT_Clear ();
		int t90 = qc::VR_AGT_Spawn (WID_SWORD, 56.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_mrt_s0 = E (g_)->vr_ag_strikes;
		G->vr_mrt_sent0 = G->vr_meleearc_swing_sent;
		G->vr_mrt_fast0 = G->vr_meleearc_swing_fast;
		G->vr_mrt_drawn0 = bi::meleeshowfoe (G->world, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
		G->vr_agt_until = G->time + 8.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	float struck = E (g_)->vr_ag_strikes > G->vr_mrt_s0;
	if ((!struck) && (G->time < G->vr_agt_until))
	{
		return;
	}
	float sent = G->vr_meleearc_swing_sent - G->vr_mrt_sent0;
	float fast = G->vr_meleearc_swing_fast - G->vr_mrt_fast0;
	bi::meleeshowfoe (G->world, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	float drawn = F (OFS_RETURN) - G->vr_mrt_drawn0;
	if (c == 0.0f)
	{
		t0 = bi::sprintf (QS ("meleerules: Show Melee Arcs on: an armed sword's swing drawn (struck %g; %g frames sent, %g in its swing-through; drawn %g frames)"),
		                  struck,
		                  sent,
		                  fast,
		                  drawn)
		         .bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float ((struck && (sent > 0.0f)) && (fast > 0.0f) && (drawn > 0.0f)));
		G->vr_mrt_case = 1.0f;
		G->vr_agt_step = 0.0f;
		return;
	}
	float remote = bi::meleeshowfoe (G->world, -2.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	t0 = bi::sprintf (QS ("meleerules: Show Melee Arcs off: its swing neither sent nor drawn (struck %g; %g sent, %g drawn; remote client drawing them %g)"),
	                  struck,
	                  sent,
	                  drawn,
	                  remote)
	         .bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float ((struck && ((sent == 0.0f) || remote)) && (drawn == 0.0f)));
	bi::cvar_set (QS ("vr_enemy_melee_arc_show"), Str (QI (bi::ftos (G->vr_mrt_keep_show).bits ())));
	G->vr_mrt_case = 0.0f;
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}

// vr_meleerules_test.qc:255
void VR_MRT_ParryFrame ()
{
	QCPP_FN (VR_MRT_ParryFrame);
	float woke;
	int p = G->vr_agt_player.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		if (!QI (G->vr_mrt_wait))
		{
			G->vr_mrt_wait = G->time + 3.0f;
			{
				const SelfScope selfScope {Ent (p)};
				qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_CROWBAR, 0.0f, qc::WeaponIdToBaseClipSize (WID_CROWBAR));
				qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			}
			G->vr_mrt_grip0 = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
			bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
			float d = 0.0f;
			float bestyaw = 0.0f;
			float a = 0.0f;
			while (frame.turn () && (a < 360.0f))
			{
				bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + a));
				bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
				               (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 400.0f),
				               1.0f,
				               Ent (p));
				if (qbi::min_ (300.0f, (G->trace_fraction * 400.0f) - 48.0f) > (d + 1.0f))
				{
					d = qbi::min_ (300.0f, (G->trace_fraction * 400.0f) - 48.0f);
					bestyaw = a;
				}
				a = a + 45.0f;
			}
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + bestyaw));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("meleerules: the lost soul spawns %g away, %g degrees left of ahead (its ram range 200-400)"),
			                 d,
			                 bestyaw)
			        .bits ())));
			// (AD's monster readies itself a moment after it spawns)
			qc::VR_MRT_Spawn (207.0f, (E (p)->origin + (G->v_forward * d)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		}
		G->vr_mrt_mon = G->world;
		float best = 1000.0f;
		int m = bi::nextent (G->world).ofs ();
		while (frame.turn () && m)
		{
			if (QCPP_SEQ (E (m)->classname, QS ("monster_lostsoul")) && E (m)->health > 0.0f && E (m)->takedamage &&
			    (qbi::vlen (E (m)->origin - E (p)->origin) < best))
			{
				G->vr_mrt_mon = Ent (m);
				best = qbi::vlen (E (m)->origin - E (p)->origin);
			}
			m = bi::nextent (Ent (m)).ofs ();
		}
		if (!G->vr_mrt_mon)
		{
			if (G->time >= G->vr_mrt_wait)
			{
				RadiusList inRange (E (p)->origin, 400.0f);
				m = inRange.next ();
				while (frame.turn () && m)
				{
					qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("meleerules: near you %s health %g takedamage %g"),
					                                        E (m)->classname.bits (),
					                                        E (m)->health,
					                                        E (m)->takedamage)
					                               .bits ())));
					m = inRange.next ();
				}
				qc::VR_AGT_Check (QS ("meleerules: no lost soul to bite you"), 0.0f);
				G->vr_mrt_wait = 0.0f;
				bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			}
			return;
		}
		{
			const SelfScope selfScope2 (G->vr_mrt_mon);
			woke = qc::AD_TestWake (game::self (), Ent (p));
		}
		if (!QI (woke))
		{
			qc::VR_AGT_Hunt (G->vr_mrt_mon);
		}
		G->vr_mrt_wait = 0.0f;
		G->vr_mrt_p0 = G->vr_parry_count;
		G->vr_mrt_others = 0.0f;
		G->vr_mrt_bites = 0.0f;
		G->vr_mrt_guard = qbi::cvar_hget (G->cvarh_vr_parry_test_guard);
		bi::cvar_set (QS ("vr_parry_test_guard"), QS ("0"));
		bi::localcmd (QS ("vr_mock_hand main 0.25 0.8 -0.05 70 0 0\n"));
		G->vr_agt_until = G->time + 8.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	int mon = G->vr_mrt_mon.ofs ();
	// float chomp = mon.frame - ad_LOST_MELEE * ad_LOST_ANIMBLOCK;
	float chomp = E (mon)->frame - 48.0f;
	// (ad_lost_melee2's frames)
	float chomping = (chomp >= 0.0f) && (chomp < qk::ad_LOST_ANIMBLOCK);
	// if(mon.frame >= ad_LOST_CHARGE * ad_LOST_ANIMBLOCK && chomp < ad_LOST_ANIMBLOCK)
	if ((E (mon)->frame >= 42.0f) && (chomp < qk::ad_LOST_ANIMBLOCK))
	{
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (The player turns to what bites them: a ram that missed, off an edge of the floor, leaves the soul biting from the side,
	// where a guard held across the front rightly parries nothing.)
	if (chomping && E (mon)->frame == 48.0f)
	{
		Ent (p).set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (E (mon)->origin - E (p)->origin), 0.0f));
		Ent (p).set (&qfields::fixangle, 1.0f);
	}
	if (chomping && !qbi::cvar_hget (G->cvarh_vr_parry_test_guard))
	{
		bi::cvar_set (QS ("vr_parry_test_guard"), QS ("1"));
		// (the crowbar across again)
		bi::localcmd (QS ("vr_mock_hand main 0.15 1.35 -0.35 0 90 0\n"));
	}
	if (G->vr_parry_count > G->vr_mrt_p0)
	{
		G->vr_mrt_p0 = G->vr_parry_count;
		if ((G->vr_parry_count_by.ofs () == mon) && chomping)
		{
			G->vr_mrt_bites = G->vr_mrt_bites + 1.0f;
		}
		else
		{
			G->vr_mrt_others = G->vr_mrt_others + 1.0f;
		}
	}
	if ((G->vr_mrt_bites > 0.0f) || (G->time >= G->vr_agt_until))
	{
		int en = E (mon)->enemy.ofs ();
		int via = QS ("").id ();
		if (E (en)->ad_classtype == qk::ad_CT_ENEMYTARGET && E (en)->state == qk::ad_STATE_ON)
		{
			en = E (en)->enemy.ofs ();
			via = QS (" (through AD's marker above it)").id ();
		}
		F (OFS_RETURN) = qbi::vlen (E (mon)->origin - E (G->vr_agt_player)->origin);
		bi::sprintf (QS ("meleerules: %s's bite parried (%g bites parried, %g other parries; it is %g away, health %g, enemy %s%s)"),
		             E (mon)->classname.bits (),
		             G->vr_mrt_bites,
		             G->vr_mrt_others,
		             F (OFS_RETURN),
		             E (mon)->health,
		             E (en)->classname.bits (),
		             via);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_mrt_bites > 0.0f));
		bi::cvar_set (QS ("vr_parry_test_guard"), Str (QI (bi::ftos (G->vr_mrt_guard).bits ())));
		bi::cvar_set (QS ("vr_weapon_grip_mode"), Str (QI (bi::ftos (G->vr_mrt_grip0).bits ())));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
