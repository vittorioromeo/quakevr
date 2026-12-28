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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm barrel {61311}; // "barrel"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm forearm {72990}; // "forearm"
constexpr game::StrImm gone {57367}; // "gone"
constexpr game::StrImm grabmain_nl {59145}; // "+grabmain\n"
constexpr game::StrImm grabmain_nl_graboff_nl {60269}; // "-grabmain\n-graboff\n"
constexpr game::StrImm graboff_nl {59093}; // "+graboff\n"
constexpr game::StrImm grip {72989}; // "grip"
constexpr game::StrImm grip_forearm {72988}; // "grip+forearm"
constexpr game::StrImm hand {57368}; // "hand"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm it_dropped_its_weapon {72998}; // "it dropped its weapon"
constexpr game::StrImm its_weapon_gone {71486}; // "its weapon gone"
constexpr game::StrImm limb_held {73008}; // "limb held"
constexpr game::StrImm lost {71805}; // "lost"
constexpr game::StrImm lying {58570}; // "lying"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n6cm_off {72991}; // "6cm-off"
constexpr game::StrImm never_got_there {72997}; // "never got there"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm raggrab_g_g_won_limb_held {72994}; // "raggrab: %g/%g won (limb held or kept %g; %g no state):"
constexpr game::StrImm raggrab_s_s {72995}; // "raggrab %s %s"
constexpr game::StrImm s_its_weapon_rides_part_g {72999}; // "%s: its weapon rides part %g; its hand %g, forearm %g"
constexpr game::StrImm s_no_state_s_before_the {73000}; // "%s: no state (%s before the press, %.2f s on)"
constexpr game::StrImm s_no_state_s_knockdown_g {72996}; // "%s: no state (%s; knockdown %g, ragdoll %g)"
constexpr game::StrImm s_no_state_the_hand_never {73005}; // "%s: no state (the hand never got there: bone %g, nearest ..."
constexpr game::StrImm s_s_after_2f_s_s {73010}; // "%s: %s after %.2f s (%s; ragdoll at the press %g, gap %.1..."
constexpr game::StrImm staggering {59348}; // "staggering"
constexpr game::StrImm stuck {73009}; // "STUCK"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm tug_progress_2f_eased_g_knockdown {73012}; // "    tug: progress %.2f, eased %g, knockdown %g stagger %g..."
constexpr game::StrImm tune_vr_agrunt_disarm_damage_9999 {72992}; // "tune vr_agrunt_disarm_damage 9999\n"
constexpr game::StrImm tune_vr_agrunt_disarm_damage_g {72993}; // "tune vr_agrunt_disarm_damage %g\n"
constexpr game::StrImm two_hands_g_your_hand_holds {73011}; // "; two hands %g; your hand holds %s, its weapon %s)"
constexpr game::StrImm up_again {73001}; // "up again"
constexpr game::StrImm vr_agrunt_debug {51260}; // "vr_agrunt_debug"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_fall_drop {51272}; // "vr_agrunt_fall_drop"
constexpr game::StrImm vr_agrunt_fall_keep_impact {51279}; // "vr_agrunt_fall_keep_impact"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_tug_downed_scale {51457}; // "vr_agrunt_tug_downed_scale"
constexpr game::StrImm vr_debug_disarm {51810}; // "vr_debug_disarm"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_mock_hand_pull_off {72958}; // "vr_mock_hand_pull_off"
constexpr game::StrImm vr_mock_hand_to_absolute {72504}; // "vr_mock_hand_to_absolute"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm {73003}; // "vr_mock_hand_to main agweaponpalm 0.85 %g\n"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm_2 {73004}; // "vr_mock_hand_to main agweaponpalm %g 0 either\n"
constexpr game::StrImm vr_mock_hand_to_main_ragdoll {73002}; // "vr_mock_hand_to main ragdoll %g\n"
constexpr game::StrImm vr_mock_hand_to_off_ragdoll {73006}; // "vr_mock_hand_to off ragdoll %g\n"
constexpr game::StrImm won {71804}; // "won"
constexpr game::StrImm yours_at_once {73007}; // "yours at once"
} // namespace qstr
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
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Trig);
	int ternary;
	// string(float c) VR_AGRB_Trig = { return (c == 10 || floor(c / 5) == 0) ? "lying" : "staggering"; };
	if (c == 10.0f || qbi::floor (c / 5.0f) == 0.0f)
	{
		ternary = qstr::lying.id ();
		return Str (ternary);
	}
	ternary = qstr::staggering.id ();
	return Str (ternary);
}

// vr_armedgrunt_raggrab_test.qc:36
Str VR_AGRB_Point (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Point);
	if (c == 10.0f)
	{
		return qstr::grip_forearm;
	}
	float k = c - (qbi::floor (c / 5.0f) * 5.0f);
	if (k == 0.0f)
	{
		return qstr::grip;
	}
	return Str (k == 1.0f ? qstr::barrel.id ()
	                      : (k == 2.0f ? qstr::hand.id () : (k == 3.0f ? qstr::forearm.id () : qstr::n6cm_off.id ())));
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
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Bone);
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
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Next);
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
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_End);
	float ternary;
	if (E (g_)->vr_ag_tug_pl)
	{
		qc::VR_AG_TugEnd (g_, 0.0f, qstr::test);
	}
	bi::localcmd (qstr::grabmain_nl_graboff_nl);
	bi::ragdollrelease (p, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ragdollrelease(p, cVR_OffHand, '0 0 0');
	bi::ragdollrelease (p, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
	bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
	bi::cvar_set (qstr::vr_debug_disarm, Str (QI (bi::ftos (G->vr_agrb_keep_dv).bits ())));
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
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Frame);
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
			bi::localcmd (qstr::tune_vr_agrunt_disarm_damage_9999);
			// (as shipped: a downed one's weapon needs a tug)
			bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, qstr::n0_5);
			// (its weapon kept however hard it lands)
			bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, qstr::n100);
			bi::cvar_set (qstr::vr_agrunt_fall_drop, qstr::n0);
			if (!QI (G->vr_agrb_keep_dbg))
			{
				// (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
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
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		// (no grab before the press)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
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
		bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_disarm_damage_g, G->vr_agrb_keep_dmg));
		G->vr_agt_step = 11.0f;
		return;
	}
	if (G->vr_agt_step == 11.0f)
	{
		bi::sprintf (qstr::raggrab_g_g_won_limb_held, G->vr_agrb_won, G->vr_agrb_n, G->vr_agrb_bad, G->vr_agrb_nost);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
		                  float ((G->vr_agrb_n > 0.0f) && (G->vr_agrb_won == G->vr_agrb_n) && (G->vr_agrb_bad == 0.0f)));
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
		bi::cvar_set (qstr::vr_agrunt_debug, Str (QI (bi::ftos (G->vr_agrb_keep_dbg).bits ())));
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, Str (QI (bi::ftos (G->vr_agrb_keep_scale).bits ())));
		bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, Str (QI (bi::ftos (G->vr_agrb_keep_impact).bits ())));
		bi::cvar_set (qstr::vr_agrunt_fall_drop, Str (QI (bi::ftos (G->vr_agrb_keep_drop).bits ())));
		bi::cvar_set (qstr::vr_debug_disarm, Str (QI (bi::ftos (G->vr_agrb_keep_dv).bits ())));
		bi::setorigin (Ent (p), G->vr_agrb_home);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
		G->vr_agrb_case = 0.0f;
		G->vr_agrb_won = 0.0f;
		G->vr_agrb_n = 0.0f;
		G->vr_agrb_bad = 0.0f;
		G->vr_agrb_nost = 0.0f;
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		return;
	}
	float t0 = qc::VR_AGRB_Trig (c).bits ();
	I (OFS_RETURN) = qc::VR_AGRB_Point (c).id ();
	int name = bi::sprintf (qstr::raggrab_s_s, t0, F (OFS_RETURN)).id ();
	float lying = QCPP_SEQ (qc::VR_AGRB_Trig (c), qstr::lying);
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
			int ternary = E (g_)->vr_ag_prop ? qstr::never_got_there.id () : qstr::it_dropped_its_weapon.id ();
			bi::isragdoll (Ent (g_));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::s_no_state_s_knockdown_g, name, ternary, E (g_)->vr_knockdown, F (OFS_RETURN)).bits ())));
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
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_its_weapon_rides_part_g, name, rb, t0, t91).bits ())));
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		glm::vec3 mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		glm::vec3 out = G->vr_agrb_home - E (g_)->origin;
		out.z = 0.0f;
		glm::vec3 at = mid + (qbi::normalize (out) * 28.0f);
		at.z = E (p)->origin.z;
		bi::setorigin (Ent (p), at);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
		if (pt == 4.0f)
		{
			// (Show Disarm Volumes: its hover printed)
			bi::cvar_set (qstr::vr_debug_disarm, qstr::n2);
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
			    Str (QI (bi::sprintf (qstr::s_no_state_s_before_the,
			                          name,
			                          E (g_)->vr_ag_prop ? qstr::up_again.id () : qstr::its_weapon_gone.id (),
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
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_ragdoll, bone));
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
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm, G->vr_agrb_h));
			}
		}
		else
		{
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm_2, pt == 0.0f ? 0.25f : 0.850000024f));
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
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::s_no_state_the_hand_never, name, bone, t0, qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap))
			        .bits ())));
			G->vr_agrb_nost = G->vr_agrb_nost + 1.0f;
			qc::VR_AGRB_End (Ent (p), Ent (g_));
			return;
		}
		G->vr_agrb_gap = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		G->vr_agrb_rag = bi::isragdoll (Ent (g_));
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// (the grip pressed as the engine presses it: every touch that frame racing for it)
		bi::localcmd (qstr::grabmain_nl);
		G->vr_agrb_press = G->time;
		G->vr_agrb_press2 = 0.0f;
		G->vr_ag_tug_why = qstr::empty;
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
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_ragdoll, qc::VR_AGRB_Bone (Ent (g_), c)));
		if (tp >= 0.300000012f)
		{
			bi::localcmd (qstr::graboff_nl);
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
	int outcome = qstr::empty.id ();
	if (yours != 0.0f)
	{
		outcome = G->vr_agrb_tugged != 0.0f ? qstr::won.id () : qstr::yours_at_once.id ();
	}
	else if (limb && (tp > 0.100000001f))
	{
		outcome = qstr::limb_held.id ();
	}
	else
	{
		if (((!tug) && (tp > 0.150000006f)) && G->vr_agrb_tugged)
		{
			outcome = qstr::lost.id ();
		}
		else
		{
			if ((!tug) && (tp > 0.300000012f) && !G->vr_agrb_tugged)
			{
				outcome = qstr::nothing.id ();
			}
			else if (tp > 5.0f)
			{
				outcome = qstr::stuck.id ();
			}
		}
	}
	if (QCPP_SEQ (outcome, qstr::empty))
	{
		return;
	}
	int s1 = bi::sprintf (qstr::s_s_after_2f_s_s, name, outcome, tp, G->vr_ag_tug_why, G->vr_agrb_rag, G->vr_agrb_gap).id ();
	int s2 = bi::sprintf (qstr::two_hands_g_your_hand_holds,
	                      G->vr_agrb_two,
	                      E (p)->mainhand_held ? E (E (p)->mainhand_held)->classname.id () : qstr::nothing.id (),
	                      E (g_)->vr_ag_prop ? qstr::held.id () : qstr::gone.id ())
	             .id ();
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (s1), Str (s2)).bits ())));
	if (QI (QCPP_SNE (outcome, qstr::won)))
	{
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::tug_progress_2f_eased_g_knockdown,
		                 E (g_)->vr_ag_tug_prog,
		                 E (g_)->vr_ag_tug_down,
		                 E (g_)->vr_knockdown,
		                 E (g_)->vr_kd_stagger,
		                 G->vr_ag_raggrabs)
		        .bits ())));
	}
	G->vr_agrb_n = G->vr_agrb_n + 1.0f;
	if (QCPP_SEQ (outcome, qstr::won) && ((c != 10.0f) || G->vr_agrb_two))
	{
		G->vr_agrb_won = G->vr_agrb_won + 1.0f;
	}
	else
	{
		if (QCPP_SEQ (outcome, qstr::limb_held) || QCPP_SEQ (outcome, qstr::lost) || QCPP_SEQ (outcome, qstr::stuck))
		{
			G->vr_agrb_bad = G->vr_agrb_bad + 1.0f;
		}
	}
	qc::VR_AGRB_End (Ent (p), Ent (g_));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
