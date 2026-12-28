// vr_armedgrunt_raggrab_test.cpp -- the game code of QuakeC's vr_armedgrunt_raggrab_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_raggrab_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRB_Trig = 20994;
constexpr int VR_AGRB_Point = 20995;
constexpr int VR_AGRB_Pt = 20996;
constexpr int VR_AGRB_Bone = 20997;
constexpr int VR_AGRB_Next = 20998;
constexpr int VR_AGRB_End = 20999;
constexpr int VR_AGRB_Frame = 21000;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_raggrab_test.qc:34
Str VR_AGRB_Trig (float c)
{
	QCPP_FN (VR_AGRB_Trig);
	int ternary;
	// string(float c) VR_AGRB_Trig = { return (c == 10 || floor(c / 5) == 0) ? "lying" : "staggering"; };
	if (c == 10.0f || qbi::floor (c / 5.0f) == 0.0f)
	{
		ternary = QS ("lying").id ();
		return Str (ternary);
	}
	ternary = QS ("staggering").id ();
	return Str (ternary);
}

// vr_armedgrunt_raggrab_test.qc:36
Str VR_AGRB_Point (float c)
{
	QCPP_FN (VR_AGRB_Point);
	if (c == 10.0f)
	{
		return QS ("grip+forearm");
	}
	float k = c - (qbi::floor (c / 5.0f) * 5.0f);
	if (k == 0.0f)
	{
		return QS ("grip");
	}
	return Str (k == 1.0f ? QS ("barrel").id ()
	                      : (k == 2.0f ? QS ("hand").id () : (k == 3.0f ? QS ("forearm").id () : QS ("6cm-off").id ())));
}

// vr_armedgrunt_raggrab_test.qc:41
float VR_AGRB_Pt (float c)
{
	const FnFrame frame (fnum::VR_AGRB_Pt);
	// float(float c) VR_AGRB_Pt = { return c == 10 ? 0 : c - floor(c / 5) * 5; };
	if (c == 10.0f)
	{
		return 0.0f;
	}
	return c - (qbi::floor (c / 5.0f) * 5.0f);
}

// vr_armedgrunt_raggrab_test.qc:46
float VR_AGRB_Bone (Ent g_, float c)
{
	QCPP_FN (VR_AGRB_Bone);
	int p = E (g_)->vr_ag_prop.ofs ();
	if (QCPP_ENOT (p) || !E (p)->vr_ag_rb)
	{
		return -1.0f;
	}
	float holder = bi::ragdolllimbs (g_, 7.0f, E (p)->vr_ag_rb - 1.0f);
	float forearm = bi::ragdolllimbs (g_, 5.0f, holder);
	float hand = holder;
	if ((holder == bi::ragdolllimbs (g_, 6.0f, 4.0f)) || (holder == bi::ragdolllimbs (g_, 6.0f, 5.0f)))
	{
		forearm = holder;
		float b = 0.0f;
		while (frame.turn () && (b < 32.0f))
		{
			float t0 = bi::ragdolllimbs (g_, 5.0f, b) == forearm;
			if (QI (t0))
			{
				hand = b;
				break;
			}
			b = b + 1.0f;
		}
	}
	if ((qc::VR_AGRB_Pt (c) == 3.0f) || (c == 10.0f))
	{
		return forearm;
	}
	return hand;
}

// vr_armedgrunt_raggrab_test.qc:74
float VR_AGRB_Next ()
{
	QCPP_FN (VR_AGRB_Next);
	float a, t1;
	bool t0;
	a = qbi::cvar_hget (G->cvarh_scratch1);
	do
	{
		frame.loop ();
		G->vr_agrb_case = G->vr_agrb_case + 1.0f;
		if (G->vr_agrb_case > 10.0f)
		{
			return 0.0f;
		}
		t1 = G->vr_agrb_case != 9.0f;
		t0 = (a <= 0.0f) && t1;
		if (!t0)
		{
			t1 = G->vr_agrb_case == (a - 1.0f);
		}
	} while (!(t0 || t1));
	// (not 9, staggering 6 cm off: up again before the search ends; scratch1 10 runs it)
	return 1.0f;
}

// vr_armedgrunt_raggrab_test.qc:92
void VR_AGRB_End (Ent p, Ent g_)
{
	QCPP_FN (VR_AGRB_End);
	float ternary;
	if (E (g_)->vr_ag_tug_pl)
	{
		qc::VR_AG_TugEnd (g_, 0.0f, QS ("test"));
	}
	bi::localcmd (QS ("-grabmain\n-graboff\n"));
	bi::ragdollrelease (p, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ragdollrelease(p, cVR_OffHand, '0 0 0');
	bi::ragdollrelease (p, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
	bi::cvar_set (QS ("vr_mock_hand_pull_off"), QS ("0"));
	bi::cvar_set (QS ("vr_mock_hand_to_absolute"), QS ("0"));
	bi::cvar_set (QS ("vr_debug_disarm"), Str (QI (bi::ftos (G->vr_agrb_keep_dv).bits ())));
	qc::VR_AGPT_EmptyHand (p);
	p.set (&qfields::weapon2, WID_FIST);
	if (qc::VR_AGRB_Next () != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 9.0f;
	}
	G->vr_agt_step = ternary;
}

// vr_armedgrunt_raggrab_test.qc:110
void VR_AGRB_Frame ()
{
	QCPP_FN (VR_AGRB_Frame);
	float t1 = F (77544); // (read before written on a path: the VM's slot)
	float t5 = F (87702); // (read before written on a path: the VM's slot)
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float u = qc::VRMetersToUnits ();
	float c = G->vr_agrb_case;
	if (G->vr_agt_step == 0.0f)
	{
		if ((c == 0.0f) && ((G->vr_agrb_n + G->vr_agrb_nost) == 0.0f))
		{
			G->vr_agrb_home = E (p)->origin;
			G->vr_agrb_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale);
			G->vr_agrb_keep_impact = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agrb_keep_drop = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop);
			G->vr_agrb_keep_dbg = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
			G->vr_agrb_keep_dv = qbi::cvar_hget (G->cvarh_vr_debug_disarm);
			G->vr_agrb_keep_dmg = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_damage);
			// (a tunable: the mock hand's jump onto it is no blow that disarms)
			bi::localcmd (QS ("tune vr_agrunt_disarm_damage 9999\n"));
			// (as shipped: a downed one's weapon needs a tug)
			bi::cvar_set (QS ("vr_agrunt_tug_downed_scale"), QS ("0.5"));
			// (its weapon kept however hard it lands)
			bi::cvar_set (QS ("vr_agrunt_fall_keep_impact"), QS ("100"));
			bi::cvar_set (QS ("vr_agrunt_fall_drop"), QS ("0"));
			if (!QI (G->vr_agrb_keep_dbg))
			{
				// (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				bi::cvar_set (QS ("vr_agrunt_debug"), QS ("0.5"));
			}
			float a = qbi::cvar_hget (G->cvarh_scratch1);
			if (a > 0.0f)
			{
				G->vr_agrb_case = -1.0f;
				if (!QI (qc::VR_AGRB_Next ()))
				{
					G->vr_agt_step = 9.0f;
					return;
				}
				c = G->vr_agrb_case;
			}
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		Ent (p).set (&qfields::weapon2, WID_FIST);
		bi::localcmd (QS ("-grabmain\n-graboff\n"));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_pull_off"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_lift"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_to_absolute"), QS ("0"));
		// (no grab before the press)
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		Ent (p).set (&qfields::offhand_lastgrabtime, G->time - 2.0f);
		Ent (p).set (&qfields::offhand_lastreleasetime, G->time - 1.0f);
		qc::VR_AGPT_Clear ();
		bi::setorigin (Ent (p), G->vr_agrb_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		int t90 = qc::VR_AGT_Spawn (WID_SHOTGUN, 80.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		// (a landing's impact damage never kills it)
		Ent (g_).set (&qfields::health, 400.0f);
		if (E (g_)->vr_wp_pack)
		{
			bi::remove (E (g_)->vr_wp_pack);
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		G->vr_agrb_t0 = G->time;
		G->vr_agrb_still = 0.0f;
		G->vr_agrb_tugged = 0.0f;
		G->vr_agrb_two = 0.0f;
		G->vr_agrb_h = 3.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 9.0f)
	{
		bi::localcmd (bi::sprintf (QS ("tune vr_agrunt_disarm_damage %g\n"), G->vr_agrb_keep_dmg));
		G->vr_agt_step = 11.0f;
		return;
	}
	if (G->vr_agt_step == 11.0f)
	{
		bi::sprintf (QS ("raggrab: %g/%g won (limb held or kept %g; %g no state):"),
		             G->vr_agrb_won,
		             G->vr_agrb_n,
		             G->vr_agrb_bad,
		             G->vr_agrb_nost);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
		                  float ((G->vr_agrb_n > 0.0f) && (G->vr_agrb_won == G->vr_agrb_n) && (G->vr_agrb_bad == 0.0f)));
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::localcmd (QS ("-grabmain\n-graboff\n"));
		bi::cvar_set (QS ("vr_mock_hand_to_absolute"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_pull"), QS ("0"));
		bi::cvar_set (QS ("vr_mock_hand_pull_off"), QS ("0"));
		bi::cvar_set (QS ("vr_agrunt_debug"), Str (QI (bi::ftos (G->vr_agrb_keep_dbg).bits ())));
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		bi::cvar_set (QS ("vr_agrunt_tug_downed_scale"), Str (QI (bi::ftos (G->vr_agrb_keep_scale).bits ())));
		bi::cvar_set (QS ("vr_agrunt_fall_keep_impact"), Str (QI (bi::ftos (G->vr_agrb_keep_impact).bits ())));
		bi::cvar_set (QS ("vr_agrunt_fall_drop"), Str (QI (bi::ftos (G->vr_agrb_keep_drop).bits ())));
		bi::cvar_set (QS ("vr_debug_disarm"), Str (QI (bi::ftos (G->vr_agrb_keep_dv).bits ())));
		bi::setorigin (Ent (p), G->vr_agrb_home);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		G->vr_agrb_case = 0.0f;
		G->vr_agrb_won = 0.0f;
		G->vr_agrb_n = 0.0f;
		G->vr_agrb_bad = 0.0f;
		G->vr_agrb_nost = 0.0f;
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
		return;
	}
	float t0 = qc::VR_AGRB_Trig (c).bits ();
	I (OFS_RETURN) = qc::VR_AGRB_Point (c).id ();
	int name = bi::sprintf (QS ("raggrab %s %s"), t0, F (OFS_RETURN)).id ();
	float lying = QCPP_SEQ (qc::VR_AGRB_Trig (c), QS ("lying"));
	float pt = qc::VR_AGRB_Pt (c);
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || (G->time < (G->vr_agrb_t0 + 0.300000012f)))
		{
			// (started)
			return;
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		glm::vec3 back = G->v_forward * -1.0f;
		if (lying != 0.0f)
		{
			qc::VR_Knockdown_Start (Ent (g_));
			bi::ragdollshovetopple (Ent (g_), back, 1.0f, 0.0f, 40.0f);
		}
		else
		{
			qc::VR_Knockdown_Stagger (Ent (g_), back, 0.5f, 0.949999988f);
		}
		G->vr_agrb_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	float t = G->time - G->vr_agrb_t0;
	if (G->vr_agt_step == 2.0f)
	{
		if (QCPP_ENOT (E (g_)->vr_ag_prop) || (t > 6.0f))
		{
			int ternary = E (g_)->vr_ag_prop ? QS ("never got there").id () : QS ("it dropped its weapon").id ();
			bi::isragdoll (Ent (g_));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("%s: no state (%s; knockdown %g, ragdoll %g)"), name, ternary, E (g_)->vr_knockdown, F (OFS_RETURN))
			        .bits ())));
			G->vr_agrb_nost = G->vr_agrb_nost + 1.0f;
			qc::VR_AGRB_End (Ent (p), Ent (g_));
			return;
		}
		float there = 0.0f;
		if (lying != 0.0f)
		{
			G->vr_agrb_still = float (((E (g_)->vr_knockdown == 1.0f) && !E (g_)->vr_kd_stagger) &&
			                          qbi::vlen (E (g_)->vr_ag_fall_v) < 10.0f) &&
			                           float (t > 0.5f)
			                       ? G->vr_agrb_still + 1.0f
			                       : 0.0f;
			there = (G->vr_agrb_still >= 15.0f) && E (E (g_)->vr_ag_prop)->vr_ag_rb;
		}
		else
		{
			there = bi::isragdoll (Ent (g_)) && E (g_)->vr_kd_stagger && E (E (g_)->vr_ag_prop)->vr_ag_rb &&
			        (t > 0.0500000007f);
		}
		if (!QI (there))
		{
			return;
		}
		float rb = E (E (g_)->vr_ag_prop)->vr_ag_rb - 1.0f;
		t0 = qc::VR_AGRB_Bone (Ent (g_), 2.0f);
		float t91 = qc::VR_AGRB_Bone (Ent (g_), 3.0f);
		qc::VR_AGT_Print (Str (
		    QI (bi::sprintf (QS ("%s: its weapon rides part %g; its hand %g, forearm %g"), name, rb, t0, t91).bits ())));
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		glm::vec3 mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		glm::vec3 out = G->vr_agrb_home - E (g_)->origin;
		out.z = 0.0f;
		glm::vec3 at = mid + (qbi::normalize (out) * 28.0f);
		at.z = E (p)->origin.z;
		bi::setorigin (Ent (p), at);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::cvar_set (QS ("vr_mock_hand_to_absolute"), QS ("1"));
		if (pt == 4.0f)
		{
			// (Show Disarm Volumes: its hover printed)
			bi::cvar_set (QS ("vr_debug_disarm"), QS ("2"));
		}
		G->vr_agrb_track = 0.0f;
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if (QCPP_ENOT (E (g_)->vr_ag_prop) || !bi::isragdoll (Ent (g_)))
		{
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (QS ("%s: no state (%s before the press, %.2f s on)"),
			                          name,
			                          E (g_)->vr_ag_prop ? QS ("up again").id () : QS ("its weapon gone").id (),
			                          t)
			                 .bits ())));
			G->vr_agrb_nost = G->vr_agrb_nost + 1.0f;
			qc::VR_AGRB_End (Ent (p), Ent (g_));
			return;
		}
		float bone = qc::VR_AGRB_Bone (Ent (g_), c);
		float near_ = 0.0f;
		G->vr_agrb_track = G->vr_agrb_track + 1.0f;
		// (the hand put there is no blow on its weapon or hand: a grab's approach)
		Ent (p).set (&qfields::vr_ag_knock_at, G->time + 0.300000012f);
		Ent (p).set (&qfields::vr_ag_knock_off, G->time + 0.300000012f);
		t1 = pt == 3.0f;
		if ((pt == 2.0f) || t1)
		{
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main ragdoll %g\n"), bone));
			near_ = (bone >= 0.0f) && (bi::ragdollbone (Ent (g_), E (p)->handpos) == bone);
		}
		else if (pt == 4.0f)
		{
			t0 = G->vr_agrb_track >= 12.0f;
			if (QI (t0))
			{
				t1 = qbi::floor (G->vr_agrb_track / 3.0f) * 3.0f;
				t1 = (G->vr_agrb_track - t1) == 0.0f;
			}
			if (t0 && t1)
			{
				float gp = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
				if ((gp >= 5.5f) && (gp <= 7.5f))
				{
					near_ = 1.0f;
				}
				else if (gp < 5.5f)
				{
					G->vr_agrb_h = G->vr_agrb_h + 0.5f;
				}
				else
				{
					G->vr_agrb_h = qbi::max_ (0.0f, G->vr_agrb_h - 0.5f);
				}
			}
			if (!QI (near_))
			{
				bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to main agweaponpalm 0.85 %g\n"), G->vr_agrb_h));
			}
		}
		else
		{
			bi::localcmd (
			    bi::sprintf (QS ("vr_mock_hand_to main agweaponpalm %g 0 either\n"), pt == 0.0f ? 0.25f : 0.850000024f));
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			near_ = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb) <= 5.0f;
		}
		if ((G->vr_agrb_track < (lying != 0.0f ? 12.0f : 4.0f)) || ((!near_) && (G->vr_agrb_track < 150.0f)))
		{
			return;
		}
		if (!QI (near_))
		{
			t0 = bi::ragdollbone (Ent (g_), E (p)->handpos);
			qc::VR_AGT_Print (Str (
			    QI (bi::sprintf (QS ("%s: no state (the hand never got there: bone %g, nearest %g, gap %.1f cm)"),
			                     name,
			                     bone,
			                     t0,
			                     qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap))
			            .bits ())));
			G->vr_agrb_nost = G->vr_agrb_nost + 1.0f;
			qc::VR_AGRB_End (Ent (p), Ent (g_));
			return;
		}
		G->vr_agrb_gap = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		G->vr_agrb_rag = bi::isragdoll (Ent (g_));
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		// (the grip pressed as the engine presses it: every touch that frame racing for it)
		bi::localcmd (QS ("+grabmain\n"));
		G->vr_agrb_press = G->time;
		G->vr_agrb_press2 = 0.0f;
		G->vr_ag_tug_why = QS ("");
		G->vr_agt_step = 4.0f;
		return;
	}
	float tp = G->time - G->vr_agrb_press;
	float tug = E (g_)->vr_ag_tug_pl.ofs () == p;
	// (not the physical tug's hold)
	t0 = !tug;
	if (QI (t0))
	{
		t1 = bi::ragdollheld (Ent (p), qk::cVR_MainHand) == 1.0f;
		if (!QI (t1))
		{
			t5 = bi::ragdollheld (Ent (p), qk::cVR_OffHand) == 1.0f;
		}
		t1 = t1 || t5;
	}
	float limb = t0 && t1;
	// float yours = (p.weapon == WID_SHOTGUN) || (c == 10 && p.weapon2 == WID_SHOTGUN);
	t0 = E (p)->weapon == 4.0f;
	if (!QI (t0))
	{
		t1 = c == 10.0f;
		if (QI (t1))
		{
			t5 = E (p)->weapon2 == 4.0f;
		}
		t1 = t1 && t5;
	}
	float yours = t0 || t1;
	// (the grab and the pull are no blow on its weapon or hand)
	Ent (p).set (&qfields::vr_ag_knock_at, G->time + 0.300000012f);
	Ent (p).set (&qfields::vr_ag_knock_off, G->time + 0.300000012f);
	if (tug != 0.0f)
	{
		G->vr_agrb_tugged = 1.0f;
		G->vr_agrb_two = qbi::max_ (G->vr_agrb_two, E (g_)->vr_ag_tug_two);
	}
	t0 = ((c == 10.0f) && tug) && (!G->vr_agrb_press2);
	t1 = tp >= 0.100000001f;
	if (t0 && t1)
	{
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to off ragdoll %g\n"), qc::VR_AGRB_Bone (Ent (g_), c)));
		if (tp >= 0.300000012f)
		{
			bi::localcmd (QS ("+graboff\n"));
			G->vr_agrb_press2 = G->time;
		}
		return;
	}
	t0 = tp > 0.0500000007f;
	if (QI (t0))
	{
		t1 = c != 10.0f;
		if (!QI (t1))
		{
			t5 = (G->vr_agrb_press2 != 0.0f) && (G->time > (G->vr_agrb_press2 + 0.100000001f));
			t5 = G->vr_agrb_press2 && t5;
		}
		t1 = t1 || t5;
	}
	if (t0 && t1)
	{
		glm::vec3 away = E (p)->handpos - E (g_)->origin;
		away.z = 0.0f;
		away = qbi::normalize (away);
		bi::setorigin (Ent (p), E (p)->origin + (((away * 0.600000024f) * G->frametime) * u));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	int outcome = QS ("").id ();
	if (yours != 0.0f)
	{
		outcome = G->vr_agrb_tugged != 0.0f ? QS ("won").id () : QS ("yours at once").id ();
	}
	else if (limb && (tp > 0.100000001f))
	{
		outcome = QS ("limb held").id ();
	}
	else
	{
		if (((!tug) && (tp > 0.150000006f)) && G->vr_agrb_tugged)
		{
			outcome = QS ("lost").id ();
		}
		else
		{
			if ((!tug) && (tp > 0.300000012f) && !G->vr_agrb_tugged)
			{
				outcome = QS ("nothing").id ();
			}
			else if (tp > 5.0f)
			{
				outcome = QS ("STUCK").id ();
			}
		}
	}
	if (QCPP_SEQ (outcome, QS ("")))
	{
		return;
	}
	int s1 = bi::sprintf (QS ("%s: %s after %.2f s (%s; ragdoll at the press %g, gap %.1f cm"),
	                      name,
	                      outcome,
	                      tp,
	                      G->vr_ag_tug_why,
	                      G->vr_agrb_rag,
	                      G->vr_agrb_gap)
	             .id ();
	int s2 = bi::sprintf (QS ("; two hands %g; your hand holds %s, its weapon %s)"),
	                      G->vr_agrb_two,
	                      E (p)->mainhand_held ? E (E (p)->mainhand_held)->classname.id () : QS ("nothing").id (),
	                      E (g_)->vr_ag_prop ? QS ("held").id () : QS ("gone").id ())
	             .id ();
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (s1), Str (s2)).bits ())));
	if (QI (QCPP_SNE (outcome, QS ("won"))))
	{
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (QS ("    tug: progress %.2f, eased %g, knockdown %g stagger %g; raggrabs %g"),
		                 E (g_)->vr_ag_tug_prog,
		                 E (g_)->vr_ag_tug_down,
		                 E (g_)->vr_knockdown,
		                 E (g_)->vr_kd_stagger,
		                 G->vr_ag_raggrabs)
		        .bits ())));
	}
	G->vr_agrb_n = G->vr_agrb_n + 1.0f;
	if (QCPP_SEQ (outcome, QS ("won")) && ((c != 10.0f) || G->vr_agrb_two))
	{
		G->vr_agrb_won = G->vr_agrb_won + 1.0f;
	}
	else
	{
		if (QCPP_SEQ (outcome, QS ("limb held")) || QCPP_SEQ (outcome, QS ("lost")) || QCPP_SEQ (outcome, QS ("STUCK")))
		{
			G->vr_agrb_bad = G->vr_agrb_bad + 1.0f;
		}
	}
	qc::VR_AGRB_End (Ent (p), Ent (g_));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
