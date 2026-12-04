// vr_kdtrig.cpp -- the game code of QuakeC's vr_kdtrig.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_ad.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_kdtrig.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_dmgflags.h"

namespace
{
namespace g
{
constexpr int vr_kdt_min_h = 23231;
constexpr int vr_kdt_edge = 23249;
constexpr int vr_kdt_throw = 23258;
constexpr int vr_kdt_on_h = 23213;
constexpr int vr_kdt_chance_h = 23222;
constexpr int vr_kdt_name = 23204;
constexpr int vr_kdt_push_h = 23240;
constexpr int vr_kdt_took = 23345;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int vr_kdt_trial_from_x = 2933;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_KdTrig_Def = 9374;
constexpr int VR_AD_Splash = 9375;
constexpr int VR_KdTrig_Init = 9376;
constexpr int VR_KdTrig_Behind = 9377;
constexpr int VR_KdTrig_Blunt = 9378;
constexpr int VR_KdTrig_Match = 9379;
constexpr int VR_KdTrig_Resist = 9380;
constexpr int VR_KdTrig_Can = 9381;
constexpr int VR_KdTrig_Down = 9382;
constexpr int VR_Parry_Ragdoll = 9383;
constexpr int VR_KdTrig_Hit = 9384;
constexpr int VR_KdTrig_Class = 9385;
constexpr int VR_KdTrig_Stagger = 9386;
constexpr int VR_KdTrig_Stands = 9387;
constexpr int VR_KdTrig_WhyNot = 9388;
constexpr int VR_KdTrig_Bump = 9389;
constexpr int VR_KdTrig_BodyHit = 9390;
constexpr int VR_RagKnock_Stance = 9391;
constexpr int VR_KdTrig_ChargeStrict = 9392;
constexpr int VR_KdTrig_ChargeStand = 9393;
constexpr int VR_KdTrig_ChargePose = 9394;
constexpr int VR_KdTrig_ChargeSample = 9395;
constexpr int VR_KdTrig_BoxGap = 9396;
constexpr int VR_KdTrig_ChargeFind = 9397;
constexpr int VR_KdTrig_SlideCharge = 9398;
constexpr int VR_KdTrig_Tackle = 9399;
constexpr int VR_KdTrig_ChargeStamina = 9400;
constexpr int VR_KdTrig_ChargeHit = 9401;
constexpr int VR_KdTrig_TestTarget = 9402;
constexpr int VR_KdTrig_TestSpawn = 9403;
constexpr int VR_KdTrig_TestHit = 9404;
constexpr int VR_KdTrig_TestClear = 9405;
constexpr int VR_KdTrig_TestFling = 9406;
constexpr int VR_KdTrig_TrialThink = 9407;
constexpr int VR_KdTrig_Frame = 9408;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_boss {63843}; // "a boss"
constexpr game::StrImm a_hand_high_0f_units_below {63857}; // "a hand high (%.0f units below the head)"
constexpr game::StrImm a_hand_out_from_the_body {63858}; // "a hand out from the body (%.0f units)"
constexpr game::StrImm a_hand_reaching_ahead_0f_units {63859}; // "a hand reaching ahead (%.0f units)"
constexpr game::StrImm a_heavier_class {63852}; // ": a heavier class"
constexpr game::StrImm a_ledge {63828}; // "a ledge"
constexpr game::StrImm a_s_at_0f_u_s {63853}; // "a %s at %.0f u/s%s"
constexpr game::StrImm a_shoulder_charge {63879}; // "a shoulder charge"
constexpr game::StrImm a_shove_or_a_bash_going {63856}; // "a shove or a bash going"
constexpr game::StrImm a_slide_s_charge {63878}; // "a slide's charge"
constexpr game::StrImm a_slope {63829}; // "a slope"
constexpr game::StrImm a_test_charge {63891}; // "a test charge"
constexpr game::StrImm blast {63823}; // "blast"
constexpr game::StrImm blow {54630}; // "blow"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm charge {63861}; // "charge"
constexpr game::StrImm charge_hd {63862}; // "charge_hd"
constexpr game::StrImm charge_ok {63863}; // "charge_ok"
constexpr game::StrImm charge_rs {63864}; // "charge_rs"
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm down_2 {63898}; // ", down"
constexpr game::StrImm down_staggering_or_cooling_down {63844}; // "down, staggering or cooling down"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hands_not_tracked {63855}; // "hands not tracked"
constexpr game::StrImm its_group_s_share_0 {63845}; // "its group's share 0"
constexpr game::StrImm its_monster_group_takes_no_triggers {63842}; // "its monster group takes no triggers"
constexpr game::StrImm its_stance_2fx {63854}; // ", its stance %.2fx"
constexpr game::StrImm kdtrig_charge_contact_1f_units_between {
    63882}; // "kdtrig: charge contact: %.1f units between the boxes, %.1..."
constexpr game::StrImm kdtrig_charge_on_s_none_0f {63875}; // "kdtrig: charge on %s: none (%.0f u/s, the pose held %.2f ..."
constexpr game::StrImm kdtrig_charge_on_s_not_side {63870}; // "kdtrig: charge on %s: not side-on yet (the hands %.0f deg..."
constexpr game::StrImm kdtrig_charge_on_s_s_cry {63884}; // "kdtrig: charge on %s: %s, cry \"%s\"\n"
constexpr game::StrImm kdtrig_charge_pose_no_s_turn {63869}; // "kdtrig: charge pose: no (%s; turn %.0f deg, drop %.0f, re..."
constexpr game::StrImm kdtrig_s_on_s_0f_damage {63835}; // "kdtrig: %s on %s (%.0f damage): chance %.2f, roll %.2f: s..."
constexpr game::StrImm kdtrig_s_on_s_0f_damage_2 {63839}; // "kdtrig: %s on %s (%.0f damage, %g pellets): chance %.2f, ..."
constexpr game::StrImm kdtrig_s_on_s_chance_2f {63850}; // "kdtrig: %s on %s: chance %.2f, roll %.2f: staggers instead\n"
constexpr game::StrImm kdtrig_s_on_s_down_s {63849}; // "kdtrig: %s on %s: down (%s; push %.2f, carried %.0f units..."
constexpr game::StrImm kdtrig_s_on_s_no_ragdoll {63838}; // "kdtrig: %s on %s: no ragdoll (no room)\n"
constexpr game::StrImm kdtrig_s_on_s_staggers_s {63851}; // "kdtrig: %s on %s: staggers (%s%s; back %.0f units)\n"
constexpr game::StrImm kdtrig_s_on_s_stands_s {63841}; // "kdtrig: %s on %s: stands (%s)\n"
constexpr game::StrImm kdtrig_shoulder_charge_on_the_training {
    63883}; // "kdtrig: shoulder charge on the training dummy (it stands)..."
constexpr game::StrImm kdtrig_slide_charge_on_s_s {63867}; // "kdtrig: slide charge on %s: %s\n"
constexpr game::StrImm kdtrig_test_13_s_killed_nl {63905}; // "kdtrig test 13: %s killed\n"
constexpr game::StrImm kdtrig_test_g_of_g_ledge {63902}; // "kdtrig test: %g of %g (ledge %g, stairs %g, slope %g"
constexpr game::StrImm kdtrig_test_g_s_0f_units {63908}; // "kdtrig test %g: %s %.0f units off\n"
constexpr game::StrImm kdtrig_test_g_s_flung_at {63892}; // "kdtrig test %g: %s flung at %s %.0f units off at %.0f u/s..."
constexpr game::StrImm kdtrig_test_its_blow_of_10 {63890}; // "kdtrig test: its blow of 10 on you: health %g -> %g\n"
constexpr game::StrImm kdtrig_test_no_live_monster_nl {63907}; // "kdtrig test: no live monster\n"
constexpr game::StrImm kdtrig_test_no_ragdoll_or_no {63904}; // "kdtrig test: no ragdoll, or no live monster to fling it at\n"
constexpr game::StrImm kdtrig_test_thrown_0f_u_s {63895}; // "kdtrig test thrown: %.0f u/s: down %g, staggered %g, stoo..."
constexpr game::StrImm kdtrig_the_charge_cost_g_stamina {63880}; // "kdtrig: the charge cost %g stamina, %g left\n"
constexpr game::StrImm kdtrig_trial_s_at_v_health {63896}; // "kdtrig trial: %s at %v health %g: %s%s\n"
constexpr game::StrImm kdtrig_trial_thrown_at_0f_u {63894}; // "kdtrig trial: thrown at %.0f u/s on %s: %s, pushed %.0f u..."
constexpr game::StrImm kdtrig_trial_thrown_no_corpse_ragdoll {63893}; // "kdtrig trial: thrown: no corpse ragdoll to fling\n"
constexpr game::StrImm ledge {63819}; // "ledge"
constexpr game::StrImm left {60612}; // "left"
constexpr game::StrImm level_ground_it_stays_up {63831}; // "level ground: it stays up"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_boglord {57109}; // "monster_boglord"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm no_run_up_2f_s_at {63873}; // "no run-up: %.2f s at speed, %.2f asked"
constexpr game::StrImm not_running_the_way_you_look {63868}; // "not running the way you look (a sidestep)"
constexpr game::StrImm not_standing_tall_the_head_at {63874}; // "not standing tall: the head at %.2f of your height, %.2f ..."
constexpr game::StrImm parry_ragdoll_s_staggers_back_as {63830}; // "parry ragdoll: %s staggers back as a ragdoll (%s), push %..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm resistance_2f_steps_g_fall_0f {63840}; // " (resistance %.2f, steps %g, fall %.0f, past %.0f, push %..."
constexpr game::StrImm right {60611}; // "right"
constexpr game::StrImm rising {63899}; // ", rising"
constexpr game::StrImm running_0f_u_s_for_1f {63876}; // "running %.0f u/s for %.1f s, %s shoulder, turn %.0f deg, ..."
constexpr game::StrImm s_0f_kg_against_its_0f {63846}; // "%s, %.0f kg against its %.0f kg, strike %.2f"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm shotgun_g_wounded_g_blow_g {63903}; // ", shotgun %g, wounded %g, blow %g, blast %g)\n"
constexpr game::StrImm shouldercharge {63877}; // "shouldercharge"
constexpr game::StrImm slidecharge {63866}; // "slidecharge"
constexpr game::StrImm sliding_0f_u_s_0f_the {63865}; // "sliding %.0f u/s (%.0f the least)"
constexpr game::StrImm slope {63821}; // "slope"
constexpr game::StrImm staggered {55917}; // "staggered"
constexpr game::StrImm staggering {63897}; // ", staggering"
constexpr game::StrImm staggers {58336}; // "staggers"
constexpr game::StrImm stairs {63820}; // "stairs"
constexpr game::StrImm stands {63885}; // "stands"
constexpr game::StrImm tackle {63824}; // "tackle"
constexpr game::StrImm the_head_up_tipped_0f_deg {63860}; // "the head up (tipped %.0f deg down)"
constexpr game::StrImm the_pose_not_held_long_enough {63872}; // "the pose not held long enough"
constexpr game::StrImm thrown {55241}; // "thrown"
constexpr game::StrImm too_heavy_s {63847}; // "too heavy: %s"
constexpr game::StrImm too_slow {63871}; // "too slow"
constexpr game::StrImm too_weak_s {63848}; // "too weak: %s"
constexpr game::StrImm up_again_in_2f_s {63832}; // ", up again in %.2f s"
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_kdtrig_test {52523}; // "vr_kdtrig_test"
constexpr game::StrImm vr_kdtrig_testblast {63889}; // "vr_kdtrig_testblast"
constexpr game::StrImm vr_kdtrig_trials {63906}; // "vr_kdtrig_trials"
constexpr game::StrImm vr_shove {53750}; // "vr_shove"
constexpr game::StrImm vr_shove_wav {54567}; // "vr/shove.wav"
constexpr game::StrImm wounded {63822}; // "wounded"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_kdtrig.qc:37
void ArraySet_vr_kdt_name (float indexs___, int value___)
{
	QCPP_ENTERF (24937);
	// string vr_kdt_name[9];  // (the hits' seven, then the thrown body and the tackle: VR_KDT_THROWN, VR_KDT_TACKLE)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_name[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_name[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_name[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_name[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_name[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_name[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_name[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_name[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_name[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_kdtrig.qc:38
void ArraySet_vr_kdt_on_h (float indexs___, float value___)
{
	QCPP_ENTERF (24938);
	// float vr_kdt_on_h[9];     // its switch's cvar
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_on_h[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_on_h[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_on_h[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_on_h[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_on_h[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_on_h[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_on_h[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_on_h[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_on_h[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_kdtrig.qc:39
void ArraySet_vr_kdt_chance_h (float indexs___, float value___)
{
	QCPP_ENTERF (24939);
	// float vr_kdt_chance_h[9]; // its chance's cvar
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_chance_h[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_chance_h[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_chance_h[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_chance_h[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_chance_h[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_chance_h[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_chance_h[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_chance_h[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_chance_h[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_kdtrig.qc:40
void ArraySet_vr_kdt_min_h (float indexs___, float value___)
{
	QCPP_ENTERF (24940);
	// float vr_kdt_min_h[9];    // its least damage's cvar (0: none)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_min_h[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_min_h[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_min_h[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_min_h[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_min_h[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_min_h[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_min_h[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_min_h[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_min_h[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_kdtrig.qc:41
void ArraySet_vr_kdt_push_h (float indexs___, float value___)
{
	QCPP_ENTERF (24941);
	// float vr_kdt_push_h[9];   // its push's cvar
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_push_h[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_push_h[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_push_h[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_push_h[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_push_h[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_push_h[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_push_h[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_push_h[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_push_h[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_kdtrig.qc:42
void ArraySet_vr_kdt_edge (float indexs___, float value___)
{
	QCPP_ENTERF (24942);
	// float vr_kdt_edge[9];     // TRUE: pushed whole over an edge (ragdollshovetopple's ledge); FALSE: toppled where it stands
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_edge[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_edge[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_edge[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_edge[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_edge[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_edge[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_edge[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_edge[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_edge[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_kdtrig.qc:43
void ArraySet_vr_kdt_throw (float indexs___, float value___)
{
	QCPP_ENTERF (24943);
	// float vr_kdt_throw[9];    // toppled: units it is carried per push (a blast's throw farther)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_throw[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_throw[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_throw[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_throw[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_throw[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_throw[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_throw[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_throw[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_throw[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_kdtrig.qc:40
void ArrayGet_vr_kdt_min_h (float __indexg)
{
	QCPP_ENTERF (24944);
	// float vr_kdt_min_h[9];    // its least damage's cvar (0: none)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_min_h);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_min_h + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_min_h + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_min_h + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_min_h + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_min_h + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_min_h + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_min_h + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_min_h + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_min_h + 8);
	return;
}

// vr_kdtrig.qc:42
void ArrayGet_vr_kdt_edge (float __indexg)
{
	QCPP_ENTERF (24945);
	// float vr_kdt_edge[9];     // TRUE: pushed whole over an edge (ragdollshovetopple's ledge); FALSE: toppled where it stands
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_edge);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_edge + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_edge + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_edge + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_edge + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_edge + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_edge + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_edge + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_edge + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_edge + 8);
	return;
}

// vr_kdtrig.qc:43
void ArrayGet_vr_kdt_throw (float __indexg)
{
	QCPP_ENTERF (24946);
	// float vr_kdt_throw[9];    // toppled: units it is carried per push (a blast's throw farther)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_throw);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_throw + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_throw + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_throw + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_throw + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_throw + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_throw + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_throw + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_throw + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_throw + 8);
	return;
}

// vr_kdtrig.qc:38
void ArrayGet_vr_kdt_on_h (float __indexg)
{
	QCPP_ENTERF (24947);
	// float vr_kdt_on_h[9];     // its switch's cvar
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_on_h);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_on_h + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_on_h + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_on_h + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_on_h + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_on_h + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_on_h + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_on_h + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_on_h + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_on_h + 8);
	return;
}

// vr_kdtrig.qc:39
void ArrayGet_vr_kdt_chance_h (float __indexg)
{
	QCPP_ENTERF (24948);
	// float vr_kdt_chance_h[9]; // its chance's cvar
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_chance_h);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_chance_h + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_chance_h + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_chance_h + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_chance_h + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_chance_h + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_chance_h + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_chance_h + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_chance_h + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_chance_h + 8);
	return;
}

// vr_kdtrig.qc:37
void ArrayGet_vr_kdt_name (float __indexg)
{
	QCPP_ENTERF (24949);
	// string vr_kdt_name[9];  // (the hits' seven, then the thrown body and the tackle: VR_KDT_THROWN, VR_KDT_TACKLE)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_name);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_name + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_name + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_name + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_name + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_name + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_name + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_name + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_name + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_name + 8);
	return;
}

// vr_kdtrig.qc:41
void ArrayGet_vr_kdt_push_h (float __indexg)
{
	QCPP_ENTERF (24950);
	// float vr_kdt_push_h[9];   // its push's cvar
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_push_h);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_push_h + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_push_h + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_push_h + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_push_h + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_push_h + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_push_h + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_push_h + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_push_h + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_push_h + 8);
	return;
}

// vr_kdtrig.qc:1302
void ArrayGet_vr_kdt_took (float __indexg)
{
	QCPP_ENTERF (24951);
	// float vr_kdt_took[9]; // the trials' (one run at a time): how many each situation took
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_kdt_took);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_kdt_took + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::vr_kdt_took + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_kdt_took + 3);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_kdt_took + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_kdt_took + 5);
				return;
			}
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::vr_kdt_took + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::vr_kdt_took + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::vr_kdt_took + 8);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 9.0f));
	QCPP_RETURNG (g::vr_kdt_took + 8);
	return;
}

// vr_kdtrig.qc:1302
void ArraySet_vr_kdt_took (float indexs___, float value___)
{
	QCPP_ENTERF (24952);
	// float vr_kdt_took[9]; // the trials' (one run at a time): how many each situation took
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 9.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_kdt_took[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_kdt_took[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_kdt_took[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_kdt_took[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				if (indexs___ < 5.0f)
				{
					G->vr_kdt_took[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_kdt_took[5] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 7.0f)
			{
				G->vr_kdt_took[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_kdt_took[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->vr_kdt_took[8] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_kdtrig.qc:68
void VR_KdTrig_Def (float i, game::Str xName, float xOnH, float xChanceH, float xMinH, float xPushH, float xEdge, float xThrow)
{
	const FnFrame frame (fnum::VR_KdTrig_Def);
	// vr_kdt_name[i] = xName;
	qc::ArraySet_vr_kdt_name (i, xName.id ());
	// vr_kdt_on_h[i] = xOnH;
	qc::ArraySet_vr_kdt_on_h (i, xOnH);
	// vr_kdt_chance_h[i] = xChanceH;
	qc::ArraySet_vr_kdt_chance_h (i, xChanceH);
	// vr_kdt_min_h[i] = xMinH;
	qc::ArraySet_vr_kdt_min_h (i, xMinH);
	// vr_kdt_push_h[i] = xPushH;
	qc::ArraySet_vr_kdt_push_h (i, xPushH);
	// vr_kdt_edge[i] = xEdge;
	qc::ArraySet_vr_kdt_edge (i, xEdge);
	// vr_kdt_throw[i] = xThrow;
	qc::ArraySet_vr_kdt_throw (i, xThrow);
	// };
}

// vr_kdtrig.qc:80
void VR_AD_Splash (float xSplash)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Splash);
	// vr_ad_splash = xSplash;
	G->vr_ad_splash = xSplash;
	// };
}

// vr_kdtrig.qc:86
void VR_KdTrig_Init ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Init);
	// cvarh_vr_kdtrig_ledge_push, TRUE, 16);
	qc::VR_KdTrig_Def (0.0f,
	                   qstr::ledge,
	                   G->cvarh_vr_kdtrig_ledge_on,
	                   G->cvarh_vr_kdtrig_ledge,
	                   G->cvarh_vr_kdtrig_ledge_min,
	                   G->cvarh_vr_kdtrig_ledge_push,
	                   G->TRUE_,
	                   16.0f);
	// cvarh_vr_kdtrig_stairs_push, TRUE, 16);
	qc::VR_KdTrig_Def (1.0f,
	                   qstr::stairs,
	                   G->cvarh_vr_kdtrig_stairs_on,
	                   G->cvarh_vr_kdtrig_stairs,
	                   G->cvarh_vr_kdtrig_stairs_min,
	                   G->cvarh_vr_kdtrig_stairs_push,
	                   G->TRUE_,
	                   16.0f);
	// cvarh_vr_kdtrig_slope_push, FALSE, 16);
	qc::VR_KdTrig_Def (2.0f,
	                   qstr::slope,
	                   G->cvarh_vr_kdtrig_slope_on,
	                   G->cvarh_vr_kdtrig_slope,
	                   G->cvarh_vr_kdtrig_slope_min,
	                   G->cvarh_vr_kdtrig_slope_push,
	                   G->cVR_OffHand,
	                   16.0f);
	// FALSE, 16);
	qc::VR_KdTrig_Def (3.0f,
	                   qstr::shotgun,
	                   G->cvarh_vr_kdtrig_shotgun_on,
	                   G->cvarh_vr_kdtrig_shotgun,
	                   0.0f,
	                   G->cvarh_vr_kdtrig_shotgun_push,
	                   G->cVR_OffHand,
	                   16.0f);
	// cvarh_vr_kdtrig_wounded_push, FALSE, 16);
	qc::VR_KdTrig_Def (4.0f,
	                   qstr::wounded,
	                   G->cvarh_vr_kdtrig_wounded_on,
	                   G->cvarh_vr_kdtrig_wounded,
	                   G->cvarh_vr_kdtrig_wounded_min,
	                   G->cvarh_vr_kdtrig_wounded_push,
	                   G->cVR_OffHand,
	                   16.0f);
	// cvarh_vr_kdtrig_blow_push, FALSE, 16);
	qc::VR_KdTrig_Def (5.0f,
	                   qstr::blow,
	                   G->cvarh_vr_kdtrig_blow_on,
	                   G->cvarh_vr_kdtrig_blow,
	                   G->cvarh_vr_kdtrig_blow_min,
	                   G->cvarh_vr_kdtrig_blow_push,
	                   G->cVR_OffHand,
	                   16.0f);
	// cvarh_vr_kdtrig_blast_push, FALSE, 48);
	qc::VR_KdTrig_Def (6.0f,
	                   qstr::blast,
	                   G->cvarh_vr_kdtrig_blast_on,
	                   G->cvarh_vr_kdtrig_blast,
	                   G->cvarh_vr_kdtrig_blast_min,
	                   G->cvarh_vr_kdtrig_blast_push,
	                   G->cVR_OffHand,
	                   48.0f);
	// FALSE, 32);
	qc::VR_KdTrig_Def (G->AID_PLASMA_,
	                   qstr::thrown,
	                   G->cvarh_vr_kdtrig_thrown_on,
	                   G->cvarh_vr_kdtrig_thrown,
	                   0.0f,
	                   G->cvarh_vr_kdtrig_thrown_push,
	                   G->cVR_OffHand,
	                   32.0f);
	// FALSE, 32);
	qc::VR_KdTrig_Def (G->FL_CLIENT_,
	                   qstr::tackle,
	                   G->cvarh_vr_kdtrig_tackle,
	                   G->cvarh_vr_kdtrig_tackle,
	                   0.0f,
	                   G->cvarh_vr_kdtrig_tackle_push,
	                   G->cVR_OffHand,
	                   32.0f);
	// vr_kdt_ready = TRUE;
	G->vr_kdt_ready = G->TRUE_;
	// };
}

// vr_kdtrig.qc:112
void VR_KdTrig_Behind (Ent e, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Behind);
	float half, reach, height, clear, feet, ground, lowest, d, step;
	glm::vec3 start, p, q;
	// vr_kdt_steps = 0;
	G->vr_kdt_steps = 0.0f;
	// vr_kdt_first = 0;
	G->vr_kdt_first = 0.0f;
	// vr_kdt_fall = 0;
	G->vr_kdt_fall = 0.0f;
	// vr_kdt_ledge = FALSE;
	G->vr_kdt_ledge = G->cVR_OffHand;
	// vr_kdt_past = 0;
	G->vr_kdt_past = 0.0f;
	// float half = max(e.maxs_x, e.maxs_y);
	half = qbi::max_ (E (e)->maxs.x, E (e)->maxs.y);
	// float reach = half + max(0, cvar_hget(cvarh_vr_kdtrig_look));
	reach = half + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_look));
	// float height = max(24, cvar_hget(cvarh_vr_kdtrig_ledge_drop));
	height = qbi::max_ (24.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_ledge_drop));
	// vector start = e.origin + '0 0 1';
	start = E (e)->origin + glm::vec3 (0.0f, 0.0f, 1.0f);
	// tracebox(start, e.mins, e.maxs, start + dir * reach, TRUE, e);
	bi::tracebox (start, E (e)->mins, E (e)->maxs, start + (dir * reach), G->TRUE_, e);
	// if(trace_startsolid)
	if (G->trace_startsolid != 0.0f)
	{
		// return;
		return;
	}
	// float clear = trace_fraction * reach;
	clear = G->trace_fraction * reach;
	// if(clear < half)
	if (clear < half)
	{
		// return;
		return;
	}
	// float feet = e.origin_z + e.mins_z;
	feet = E (e)->origin.z + E (e)->mins.z;
	// float ground = feet;
	ground = feet;
	// float lowest = feet;
	lowest = feet;
	// float d = 0;
	d = 0.0f;
	// while(d < reach)
	for (;;)
	{
		frame.loop ();
		if (!(d < reach))
			break;
		// d = min(reach, d + 8);
		d = qbi::min_ (reach, d + 8.0f);
		// vector p = e.origin + dir * d;
		p = E (e)->origin + (dir * d);
		// p_z = ground + 18; // (a step's height over the last ground: no step up past it)
		p.z = ground + 18.0f;
		// traceline(p, p - '0 0 1' * (18 + height), TRUE, e);
		bi::traceline (p, p - (glm::vec3 (0.0f, 0.0f, 1.0f) * (18.0f + height)), G->TRUE_, e);
		// if(trace_startsolid)
		if (G->trace_startsolid != 0.0f)
		{
			// return; // (a wall or a step up)
			return;
		}
		// if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// vector q = p + dir * half;
			q = p + (dir * half);
			// q_z = ground - e.mins_z + 1;
			q.z = (ground - E (e)->mins.z) + 1.0f;
			// tracebox(q, e.mins, e.maxs, q - '0 0 1' * height, TRUE, e);
			bi::tracebox (q, E (e)->mins, E (e)->maxs, q - (glm::vec3 (0.0f, 0.0f, 1.0f) * height), G->TRUE_, e);
			// if(!trace_startsolid && trace_fraction == 1)
			if ((!G->trace_startsolid) && (G->trace_fraction == 1.0f))
			{
				// vr_kdt_ledge = TRUE;
				G->vr_kdt_ledge = G->TRUE_;
				// vr_kdt_past = d + half;
				G->vr_kdt_past = d + half;
				// vr_kdt_fall = feet - (ground - height);
				G->vr_kdt_fall = feet - (ground - height);
			}
			// return;
			return;
		}
		// float step = ground - trace_endpos_z;
		step = ground - G->trace_endpos.z;
		// if(step >= 6)
		if (step >= 6.0f)
		{
			// if(!vr_kdt_steps)
			if (!QI (G->vr_kdt_steps))
			{
				// vr_kdt_first = d;
				G->vr_kdt_first = d;
				// vr_kdt_past = d + half;
				G->vr_kdt_past = d + half;
			}
			// vr_kdt_steps = vr_kdt_steps + 1;
			G->vr_kdt_steps = G->vr_kdt_steps + 1.0f;
		}
		// ground = trace_endpos_z;
		ground = G->trace_endpos.z;
		// lowest = min(lowest, ground);
		lowest = qbi::min_ (lowest, ground);
		// vr_kdt_fall = feet - lowest;
		G->vr_kdt_fall = feet - lowest;
	}
	// }
	// };
}

// vr_kdtrig.qc:182
float VR_KdTrig_Blunt (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Blunt);
	float r, w, ternary, ternary_77504, t4;
	// if(vr_melee_blunt && inflictor == attacker)
	if (G->vr_melee_blunt && (inflictor == attacker))
	{
		// r = TRUE;
		r = G->TRUE_;
		// return r;
		return r;
	}
	// else if(inflictor == attacker && (vr_kdt_test_weapon > 0 || hit_hand < 0))
	if (inflictor == attacker && ((G->vr_kdt_test_weapon > 0.0f) || (G->hit_hand < 0.0f)))
	{
		// float w = vr_kdt_test_weapon > 0 ? vr_kdt_test_weapon - 1 :
		if (G->vr_kdt_test_weapon > 0.0f)
		{
			ternary = G->vr_kdt_test_weapon - 1.0f;
			// VRGetEntWeapon(attacker, vr_mdmg_core > 0 ? vr_mdmg_hand : cVR_MainHand);
		}
		else
		{
			if (G->vr_mdmg_core > 0.0f)
			{
				ternary_77504 = G->vr_mdmg_hand;
			}
			else
			{
				ternary_77504 = G->TRUE_;
			}
			ternary = (E (attacker)->weapon * (ternary_77504 != G->cVR_OffHand)) +
			          (E (attacker)->weapon2 * (ternary_77504 == G->cVR_OffHand));
		}
		w = ternary;
		// r = (w != WID_AXE && w != WID_SUPERAXE && w != WID_SWORD && w != WID_CHAINSAW);
		t4 = (w != 2.0f) && (w != 18.0f);
		t4 = t4 && (w != 13.0f);
		r = t4 && (w != 14.0f);
		// return r;
		return r;
	}
	// r = VR_Hit_Class(inflictor, attacker) != QVR_HITCLASS_BLADE;
	F (OFS_RETURN) = qc::VR_Hit_Class (inflictor, attacker);
	r = F (OFS_RETURN) != G->VR_ATT_DAGGER_;
	// return r;
	return r;
}

// vr_kdtrig.qc:203
float VR_KdTrig_Match (float i, Ent e, Ent inflictor, Ent attacker, float xDamage, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Match);
	float t7 = F (86395); // (read before written on a path: the VM's slot)
	float t8 = F (86396); // (read before written on a path: the VM's slot)
	float least, ternary, half, hand, ternary_77514, w, ternary_77516, range, dist, ternary_77519, ref, full,
	    ternary_77522, below, share, ternary_77525, ternary_77526, dist_77536, range_77537, t0, t1, t4;
	glm::vec3 down, centre, ternary_77530, away;
	// vr_kdt_way = dir;
	G->vr_kdt_way = dir;
	// float least = vr_kdt_min_h[i] ? max(1, cvar_hget(vr_kdt_min_h[i]) * vr_kdt_resist) : 1;
	t0 = (qc::ArrayGet_vr_kdt_min_h (i), F (OFS_RETURN)) != 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget ((qc::ArrayGet_vr_kdt_min_h (i), F (OFS_RETURN)));
		t0 = qbi::max_ (1.0f, F (OFS_RETURN) * G->vr_kdt_resist);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	least = ternary;
	// vr_kdt_weight = min(1.5, max(1, xDamage / least)); // (stronger hits, up to half again)
	F (OFS_RETURN) = qbi::max_ (1.0f, xDamage / least);
	G->vr_kdt_weight = qbi::min_ (1.5f, F (OFS_RETURN));
	// if(vr_kdt_min_h[i] && xDamage < least)
	t0 = (qc::ArrayGet_vr_kdt_min_h (i), F (OFS_RETURN));
	t1 = xDamage < least;
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float half = max(e.maxs_x, e.maxs_y);
	half = qbi::max_ (E (e)->maxs.x, E (e)->maxs.y);
	// if(i == 0) // ledge
	if (i == 0.0f)
	{
		// return vr_kdt_ledge;
		return G->vr_kdt_ledge;
	}
	// if(i == 1) // stairs
	if (i == 1.0f)
	{
		// return !vr_kdt_ledge && vr_kdt_steps >= 2 && vr_kdt_fall >= 24 && vr_kdt_first <= half + 16;
		t0 = (!G->vr_kdt_ledge) && (G->vr_kdt_steps >= 2.0f);
		t1 = G->vr_kdt_fall >= 24.0f;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = G->vr_kdt_first <= (half + 16.0f);
		}
		return t0 && t1;
	}
	// if(i == 2) // slope
	if (i == 2.0f)
	{
		// traceline(e.origin, e.origin + '0 0 1' * (e.mins_z - 16), TRUE, e);
		bi::traceline (E (e)->origin, E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (e)->mins.z - 16.0f)), G->TRUE_, e);
		// if(trace_fraction == 1 || trace_plane_normal_z >= cos(max(1, cvar_hget(cvarh_vr_kdtrig_slope_angle)) * 0.0174533))
		t0 = G->trace_fraction == 1.0f;
		if (!QI (t0))
		{
			t1 = G->trace_plane_normal.z >=
			     qbi::cos (qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_slope_angle)) * 0.0174532998f);
		}
		if (t0 || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// vector down = trace_plane_normal;
		down = G->trace_plane_normal;
		// down_z = 0;
		down.z = 0.0f;
		// down = normalize(down);
		down = qbi::normalize (down);
		// if(down * dir < 0.5)
		if (qdot (down, dir) < 0.5f)
		{
			// return FALSE;
			return 0.0f;
		}
		// vr_kdt_way = normalize(dir + down);
		G->vr_kdt_way = qbi::normalize (dir + down);
		// return TRUE;
		return G->TRUE_;
	}
	// if(i == 3) // shotgun
	if (i == 3.0f)
	{
		// if(!(inflictor == attacker && (attacker.flags & FL_CLIENT) && VR_Hit_Pellets() > 0))
		t0 = inflictor == attacker;
		if (QI (t0))
		{
			t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qc::VR_Hit_Pellets () > 0.0f;
		}
		if (!(t0 && t1))
		{
			// return FALSE;
			return 0.0f;
		}
		// float hand = hit_hand >= 0 ? hit_hand : cVR_MainHand;
		if (G->hit_hand >= 0.0f)
		{
			ternary_77514 = G->hit_hand;
		}
		else
		{
			ternary_77514 = G->TRUE_;
		}
		hand = ternary_77514;
		// float w = vr_kdt_test_weapon > 0 ? vr_kdt_test_weapon - 1 : VRGetEntWeapon(attacker, hand);
		if (G->vr_kdt_test_weapon > 0.0f)
		{
			ternary_77516 = G->vr_kdt_test_weapon - 1.0f;
		}
		else
		{
			ternary_77516 = (E (attacker)->weapon * (hand != G->cVR_OffHand)) +
			                (E (attacker)->weapon2 * (hand == G->cVR_OffHand));
		}
		w = ternary_77516;
		// if(w != WID_SHOTGUN && w != WID_GRUNTGUN && w != WID_SUPER_SHOTGUN)
		t4 = (w != 4.0f) && (w != 15.0f);
		t7 = w != 5.0f;
		if (t4 && t7)
		{
			// return FALSE;
			return 0.0f;
		}
		// float range = max(1, cvar_hget(cvarh_vr_kdtrig_shotgun_range));
		range = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_shotgun_range));
		// float dist = vr_kdt_test_dist > 0 ? vr_kdt_test_dist : vlen(vr_hr_at - (attacker.origin + attacker.view_ofs));
		if (G->vr_kdt_test_dist > 0.0f)
		{
			ternary_77519 = G->vr_kdt_test_dist;
		}
		else
		{
			ternary_77519 = qbi::vlen (G->vr_hr_at - (E (attacker)->origin + E (attacker)->view_ofs));
		}
		dist = ternary_77519;
		// float ref = max(1, cvar_hget(cvarh_vr_kdtrig_shotgun_pellets));
		ref = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_shotgun_pellets));
		// if(dist > range || VR_Hit_Pellets() * 2 < ref)
		t4 = dist > range;
		if (!QI (t4))
		{
			t7 = qc::VR_Hit_Pellets () * 2.0f;
			t7 = t7 < ref;
		}
		if (t4 || t7)
		{
			// return FALSE;
			return 0.0f;
		}
		// vr_kdt_weight = (VR_Hit_Pellets() / ref) * (1 - 0.5 * dist / range);
		t4 = qc::VR_Hit_Pellets () / ref;
		G->vr_kdt_weight = t4 * (1.0f - ((0.5f * dist) / range));
		// return TRUE;
		return G->TRUE_;
	}
	// if(i == 4) // wounded
	if (i == 4.0f)
	{
		// float full = e.max_health > 0 ? e.max_health : e.health;
		if (E (e)->max_health > 0.0f)
		{
			ternary_77522 = E (e)->max_health;
		}
		else
		{
			ternary_77522 = E (e)->health;
		}
		full = ternary_77522;
		// float below = max(0, cvar_hget(cvarh_vr_kdtrig_wounded_health));
		below = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_wounded_health));
		// float share = full > 0 ? e.health / full : 1;
		if (full > 0.0f)
		{
			ternary_77525 = E (e)->health / full;
		}
		else
		{
			ternary_77525 = 1.0f;
		}
		share = ternary_77525;
		// if(share >= below)
		if (share >= below)
		{
			// return FALSE;
			return 0.0f;
		}
		// vr_kdt_weight = 0.5 + 0.5 * (1 - share / below);
		G->vr_kdt_weight = 0.5f + (0.5f * (1.0f - (share / below)));
		// return TRUE;
		return G->TRUE_;
	}
	// if(i == 5) // blow
	if (i == 5.0f)
	{
		// if(!(attacker.flags & FL_CLIENT) ||
		t4 = !(float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
		if (!QI (t4))
		{
			// !(hit_kind == QVR_HITKIND_MELEE || (inflictor != attacker && inflictor.vr_fling_hit == time)))
			t7 = G->hit_kind == G->TRUE_;
			if (!QI (t7))
			{
				t8 = inflictor != attacker && E (inflictor)->vr_fling_hit == G->time;
			}
			t7 = !(t7 || t8);
		}
		if (t4 || t7)
		{
			// return FALSE;
			return 0.0f;
		}
		// vr_kdt_weight = min(2, xDamage / least) *
		// (VR_KdTrig_Blunt(inflictor, attacker) ? 1 : max(0, cvar_hget(cvarh_vr_kdtrig_blow_blade)));
		t4 = qbi::min_ (2.0f, xDamage / least);
		t7 = qc::VR_KdTrig_Blunt (inflictor, attacker) != 0.0f;
		if (QI (t7))
		{
			ternary_77526 = 1.0f;
		}
		else
		{
			ternary_77526 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_blow_blade));
		}
		G->vr_kdt_weight = t4 * ternary_77526;
		// return TRUE;
		return G->TRUE_;
	}
	// if(i == 6) // blast
	if (i == 6.0f)
	{
		// if(hit_kind != QVR_HITKIND_SPLASH && !vr_ad_splash)
		if ((G->hit_kind != G->QVR_HS_RIGHT_HIP_HOLSTER_) && (!G->vr_ad_splash))
		{
			// return FALSE;
			return 0.0f;
		}
		// vector centre = inflictor.solid == SOLID_BSP ? (inflictor.absmin + inflictor.absmax) * 0.5 : inflictor.origin;
		if (E (inflictor)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			ternary_77530 = (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
		}
		else
		{
			ternary_77530 = E (inflictor)->origin;
		}
		centre = ternary_77530;
		// vector away = (e.absmin + e.absmax) * 0.5 - centre;
		away = ((E (e)->absmin + E (e)->absmax) * 0.5f) - centre;
		// float dist = vlen(away);
		dist_77536 = qbi::vlen (away);
		// float range = max(1, cvar_hget(cvarh_vr_kdtrig_blast_range));
		range_77537 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_blast_range));
		// if(dist > range)
		if (dist_77536 > range_77537)
		{
			// return FALSE;
			return 0.0f;
		}
		// away_z = 0;
		away.z = 0.0f;
		// if(vlen(away) > 1)
		t4 = qbi::vlen (away) > 1.0f;
		if (QI (t4))
		{
			// vr_kdt_way = normalize(away);
			G->vr_kdt_way = qbi::normalize (away);
		}
		// vr_kdt_weight = min(2, xDamage / least) * (1 - 0.5 * dist / range);
		G->vr_kdt_weight = qbi::min_ (2.0f, xDamage / least) * (1.0f - ((0.5f * dist_77536) / range_77537));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_kdtrig.qc:311
float VR_KdTrig_Resist (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Resist);
	float own, volume, t0;
	// float own = monstergroupget(e, MGP_RESIST);
	own = bi::monstergroupget (e, G->TRUE_);
	// if(own > 0)
	if (own > 0.0f)
	{
		// return own;
		return own;
	}
	// float volume = max(1, e.size_x * e.size_y * e.size_z) / (32 * 32 * 64);
	t0 = E (e)->size.x * E (e)->size.y;
	volume = qbi::max_ (1.0f, t0 * E (e)->size.z) / 65536.0f;
	// return max(0.25, pow(max(1, volume), max(0, cvar_hget(cvarh_vr_kdtrig_resist_size))));
	t0 = qbi::max_ (1.0f, volume);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_resist_size);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	return qbi::max_ (0.25f, bi::pow (t0, F (OFS_RETURN)));
}

// vr_kdtrig.qc:323
float VR_KdTrig_Can (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Can);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float full, ternary, t0;
	// if(!cvar_hget(cvarh_vr_kdtrig) || !cvar_hget(cvarh_vr_knockdown) || !(e.flags & FL_MONSTER) || e.health <= 0 ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_kdtrig);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_knockdown);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = (t0 || t1) || E (e)->health <= 0.0f;
	// e.vr_knockdown || e.vr_corpse || e.vr_corpse_dying || !e.vr_kd_chance_h || (e.flags & (FL_FLY | FL_SWIM)) ||
	t0 = t0 || E (e)->vr_knockdown;
	t0 = t0 || E (e)->vr_corpse;
	t1 = E (e)->vr_corpse_dying;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !E (e)->vr_kd_chance_h;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (e)->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.solid == SOLID_BSP || e.vr_parry_stagger_until > time || time < e.vr_kdt_next ||
		t1 = E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->vr_parry_stagger_until > G->time;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = G->time < E (e)->vr_kdt_next;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (VR_IsDummy(e) && cvar_hget(cvarh_vr_dummy_anchored)))
		t1 = qc::VR_IsDummy (e);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float full = e.max_health > 0 ? e.max_health : e.health;
	if (E (e)->max_health > 0.0f)
	{
		ternary = E (e)->max_health;
	}
	else
	{
		ternary = E (e)->health;
	}
	full = ternary;
	// return full < VR_HST_BOSS && monstergroupget(e, MGP_KDTRIG) && canragdoll(e);
	t0 = full < G->VR_DUMMY_HEALTH_;
	if (QI (t0))
	{
		bi::monstergroupget (e, G->cVR_OffHand);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::canragdoll (e);
	}
	return t0 && F (OFS_RETURN);
}

// vr_kdtrig.qc:338
float VR_KdTrig_Down (Ent e, float i, float xPush)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Down);
	float room, edge, reach, ternary, ternary_77509, t0;
	glm::vec3 wasVel, v0, v1;
	// vr_kd_room_dead_only = TRUE;
	G->vr_kd_room_dead_only = G->TRUE_;
	// float room = VR_Knockdown_MakeRoom(e);
	room = qc::VR_Knockdown_MakeRoom (e);
	// vr_kd_room_dead_only = FALSE;
	G->vr_kd_room_dead_only = G->cVR_OffHand;
	// if(!room)
	if (!QI (room))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector wasVel = e.velocity;
	wasVel = E (e)->velocity;
	// if(vr_kdt_launch > 0)
	if (G->vr_kdt_launch > 0.0f)
	{
		// e.velocity = vr_kdt_way * vr_kdt_launch + '0 0 1' * max(e.velocity_z, 60);
		v0 = G->vr_kdt_way * G->vr_kdt_launch;
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::max_ (E (e)->velocity.z, 60.0f);
		e.set (&qfields::velocity, v0 + v1);
	}
	// if(!VR_Knockdown_Start(e))
	t0 = qc::VR_Knockdown_Start (e);
	if (!QI (t0))
	{
		// e.velocity = wasVel;
		e.set (&qfields::velocity, wasVel);
		// return FALSE;
		return 0.0f;
	}
	// float edge = vr_kdt_edge[i] && vr_kdt_past > 0;
	t0 = (qc::ArrayGet_vr_kdt_edge (i), F (OFS_RETURN));
	edge = t0 && (G->vr_kdt_past > 0.0f);
	// float reach = edge ? vr_kdt_past : vr_kdt_reach_set > 0 ? vr_kdt_reach_set : 8 + vr_kdt_throw[i] * xPush;
	if (edge != 0.0f)
	{
		ternary = G->vr_kdt_past;
	}
	else
	{
		if (G->vr_kdt_reach_set > 0.0f)
		{
			ternary_77509 = G->vr_kdt_reach_set;
		}
		else
		{
			t0 = (qc::ArrayGet_vr_kdt_throw (i), F (OFS_RETURN)) * xPush;
			ternary_77509 = 8.0f + t0;
		}
		ternary = ternary_77509;
	}
	reach = ternary;
	// ragdollshovetopple(e, vr_kdt_way, xPush, edge, reach);
	bi::ragdollshovetopple (e, G->vr_kdt_way, xPush, edge, reach);
	// e.vr_kdt_next = e.vr_kd_until + max(0, cvar_hget(cvarh_vr_kdtrig_cooldown));
	t0 = E (e)->vr_kd_until;
	t0 = t0 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_cooldown));
	e.set (&qfields::vr_kdt_next, t0);
	// e.vr_kdt_fired = i + 1;
	e.set (&qfields::vr_kdt_fired, i + 1.0f);
	// e.vr_kdt_fired_time = time;
	e.set (&qfields::vr_kdt_fired_time, G->time);
	// return TRUE;
	return G->TRUE_;
}

// vr_kdtrig.qc:385
float VR_Parry_Ragdoll (Ent m, Ent p, float xHold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Ragdoll);
	float t2 = F (86395); // (read before written on a path: the VM's slot)
	float full, ternary, level, room, wasFlags, push, ternary_77521, balance, ternary_77523, reach, ternary_77525,
	    ternary_77526, t0;
	int what, ternary_77527, ternary_77528;
	glm::vec3 dir, way, ternary_77512, wasVel;
	// if(!cvar_hget(cvarh_vr_parry_ragdoll) || !cvar_hget(cvarh_vr_knockdown) || !(m.flags & FL_MONSTER) ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_parry_ragdoll);
	if (!QI (t0))
	{
		t2 = !qbi::cvar_hget (G->cvarh_vr_knockdown);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		// m.health <= 0 || m.vr_knockdown || m.vr_corpse || !m.vr_kd_chance_h || (m.flags & (FL_FLY | FL_SWIM)) ||
		t2 = E (m)->health <= 0.0f;
	}
	t0 = t0 || t2;
	t0 = t0 || E (m)->vr_knockdown;
	t2 = E (m)->vr_corpse;
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !E (m)->vr_kd_chance_h;
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = (float)((int)E (m)->flags & (int)3.0f);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		// VR_IsDummy(m) || !monstergroupget(m, MGP_KDTRIG) || !canragdoll(m) || !ragdollcanstagger(m))
		F (OFS_RETURN) = qc::VR_IsDummy (m);
	}
	t0 = t0 || F (OFS_RETURN);
	if (!QI (t0))
	{
		t2 = !bi::monstergroupget (m, G->cVR_OffHand);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !bi::canragdoll (m);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !bi::ragdollcanstagger (m);
	}
	if (t0 || t2)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!(m.flags & FL_ONGROUND))
	if (!QI ((float)((int)E (m)->flags & (int)G->FL_ONGROUND_)))
	{
		// tracebox(m.origin, m.mins, m.maxs, m.origin - '0 0 6', FALSE, m);
		bi::tracebox (E (m)->origin, E (m)->mins, E (m)->maxs, E (m)->origin - glm::vec3 (0.0f, 0.0f, 6.0f), G->cVR_OffHand, m);
		// if(trace_fraction >= 1 || trace_startsolid || trace_plane_normal_z < 0.7)
		if (((G->trace_fraction >= 1.0f) || G->trace_startsolid) || (G->trace_plane_normal.z < 0.699999988f))
		{
			// return FALSE;
			return 0.0f;
		}
		// float full = m.max_health > 0 ? m.max_health : m.health;
	}
	if (E (m)->max_health > 0.0f)
	{
		ternary = E (m)->max_health;
	}
	else
	{
		ternary = E (m)->health;
	}
	full = ternary;
	// if(full >= VR_HST_BOSS)
	if (full >= G->VR_DUMMY_HEALTH_)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!vr_kdt_ready)
	if (!QI (G->vr_kdt_ready))
	{
		// VR_KdTrig_Init();
		qc::VR_KdTrig_Init ();
	}
	// vector dir = m.origin - p.origin;
	dir = E (m)->origin - E (p)->origin;
	// if(vr_parry_way != '0 0 0')
	if (qvne (G->vr_parry_way, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = vr_parry_way;
		dir = G->vr_parry_way;
	}
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makevectors(m.angles);
		bi::makevectors (E (m)->angles);
		// dir = v_forward * -1;
		dir = G->v_forward * -1.0f;
	}
	// vr_kdt_resist = 1;
	G->vr_kdt_resist = 1.0f;
	// string what = "";
	what = qstr::empty.id ();
	// if(!vr_parry_rag_nofall)
	if (!QI (G->vr_parry_rag_nofall))
	{
		// VR_KdTrig_Behind(m, dir);
		qc::VR_KdTrig_Behind (m, dir);
		// if(VR_KdTrig_Match(0, m, p, p, 1000, dir))
		t0 = qc::VR_KdTrig_Match (0.0f, m, p, p, 1000.0f, dir) != 0.0f;
		if (QI (t0))
		{
			// what = "a ledge";
			what = qstr::a_ledge.id ();
			// else if(VR_KdTrig_Match(1, m, p, p, 1000, dir))
		}
		else
		{
			t0 = qc::VR_KdTrig_Match (1.0f, m, p, p, 1000.0f, dir) != 0.0f;
			if (QI (t0))
			{
				// what = "stairs";
				what = qstr::stairs.id ();
				// else if(VR_KdTrig_Match(2, m, p, p, 1000, dir))
			}
			else
			{
				t0 = qc::VR_KdTrig_Match (2.0f, m, p, p, 1000.0f, dir) != 0.0f;
				if (QI (t0))
				{
					// what = "a slope";
					what = qstr::a_slope.id ();
				}
				// float level = what == "";
			}
		}
	}
	level = QCPP_SEQ (what, qstr::empty);
	// vector way = level ? dir : vr_kdt_way;
	if (level != 0.0f)
	{
		ternary_77512 = dir;
	}
	else
	{
		ternary_77512 = G->vr_kdt_way;
	}
	way = ternary_77512;
	// vr_kd_room_dead_only = TRUE;
	G->vr_kd_room_dead_only = G->TRUE_;
	// float room = VR_Knockdown_MakeRoom(m);
	room = qc::VR_Knockdown_MakeRoom (m);
	// vr_kd_room_dead_only = FALSE;
	G->vr_kd_room_dead_only = G->cVR_OffHand;
	// if(!room)
	if (!QI (room))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector wasVel = m.velocity;
	wasVel = E (m)->velocity;
	// float wasFlags = m.flags;
	wasFlags = E (m)->flags;
	// m.velocity = '0 0 0';
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// m.flags = m.flags | FL_ONGROUND;
	m.set (&qfields::flags, (float)((int)E (m)->flags | (int)G->FL_ONGROUND_));
	// if(!VR_Knockdown_Start(m))
	t0 = qc::VR_Knockdown_Start (m);
	if (!QI (t0))
	{
		// m.velocity = wasVel;
		m.set (&qfields::velocity, wasVel);
		// m.flags = wasFlags;
		m.set (&qfields::flags, wasFlags);
		// return FALSE;
		return 0.0f;
	}
	// float push = level ? VR_PARRY_RAG_PUSH : VR_PARRY_RAG_SLOPE_PUSH;
	if (level != 0.0f)
	{
		ternary_77521 = G->VR_MELEE_POMMEL_RUN_;
	}
	else
	{
		ternary_77521 = G->VR_SLAP_RADIAL_;
	}
	push = ternary_77521;
	// float balance = level ? 1 : VR_PARRY_RAG_BALANCE + random() * VR_PARRY_RAG_SWAY;
	if (level != 0.0f)
	{
		ternary_77523 = 1.0f;
	}
	else
	{
		F (OFS_RETURN) = qbi::random ();
		ternary_77523 = G->VR_CARRY_GRIP_WINDOW_ + (F (OFS_RETURN) * G->cVR_Forcegrab_AfterFoe);
	}
	balance = ternary_77523;
	// float reach = level ? VR_PARRY_RAG_REACH : VR_PARRY_RAG_SLOPE_REACH;
	if (level != 0.0f)
	{
		ternary_77525 = G->IID_EMPATHY_SHIELDS_;
	}
	else
	{
		ternary_77525 = G->SVC_FOUNDSECRET_;
	}
	reach = ternary_77525;
	// if(vr_parry_rag_push_set > 0) // (a thrown body's or a charge's stagger: harder and farther, VR_KdTrig_Bump)
	if (G->vr_parry_rag_push_set > 0.0f)
	{
		// push = max(push, vr_parry_rag_push_set);
		push = qbi::max_ (push, G->vr_parry_rag_push_set);
		// reach = max(reach, vr_parry_rag_reach_set);
		reach = qbi::max_ (reach, G->vr_parry_rag_reach_set);
	}
	// if(!ragdollstagger(m, way, push, balance, reach, level ? xHold : 0, level))
	if (level != 0.0f)
	{
		ternary_77526 = xHold;
	}
	else
	{
		ternary_77526 = 0.0f;
	}
	t0 = bi::ragdollstagger (m, way, push, balance, reach, ternary_77526, level);
	if (!QI (t0))
	{
		// ragdollshovetopple(m, way, push, FALSE, reach); // (its ragdoll made, no stagger: down, as a shove's)
		bi::ragdollshovetopple (m, way, push, G->cVR_OffHand, reach);
		// return TRUE;
		return G->TRUE_;
	}
	// m.vr_kd_stagger = 1;
	m.set (&qfields::vr_kd_stagger, 1.0f);
	// m.vr_kd_balance = balance;
	m.set (&qfields::vr_kd_balance, balance);
	// m.vr_kd_dir = way;
	m.set (&qfields::vr_kd_dir, way);
	// m.vr_kd_parry = 1;
	m.set (&qfields::vr_kd_parry, 1.0f);
	// m.nextthink = time + 0.05;
	m.set (&qfields::nextthink, G->time + 0.0500000007f);
	// level ? "level ground: it stays up" : what, push, balance, level ? sprintf(", up again in %.2f s", xHold) : ""));
	if (level != 0.0f)
	{
		ternary_77527 = qstr::level_ground_it_stays_up.id ();
	}
	else
	{
		ternary_77527 = what;
	}
	if (level != 0.0f)
	{
		t0 = bi::sprintf (qstr::up_again_in_2f_s, xHold).bits ();
		ternary_77528 = QI (t0);
	}
	else
	{
		ternary_77528 = qstr::empty.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::parry_ragdoll_s_staggers_back_as, E (m)->classname.bits (), ternary_77527, push, balance, ternary_77528));
	// return TRUE;
	return G->TRUE_;
}

// vr_kdtrig.qc:489
float VR_KdTrig_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Hit);
	float dmg, ternary, ternary_77505, loud, poiseF, flung, looked, i, base, ternary_77515, chance, ternary_77517, roll,
	    push, t0, t2;
	glm::vec3 dir;
	// if(take <= 0 || inflictor == world || attacker == world || hit_kind == QVR_HITKIND_BLEED ||
	t0 = (take <= 0.0f) || (inflictor == G->world);
	t0 = t0 || (attacker == G->world);
	t2 = G->hit_kind == G->AID_PLASMA_;
	t0 = t0 || t2;
	if (!QI (t0))
	{
		// inflictor.classname == "vr_burn" || !VR_KdTrig_Can(targ))
		t2 = qc::VR_Hit_NoImpulse (inflictor); // (sysdmg: by the hit's flags: a burn's tick, AD's flame)
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !qc::VR_KdTrig_Can (targ);
	}
	if (t0 || t2)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!vr_kdt_ready)
	if (!QI (G->vr_kdt_ready))
	{
		// VR_KdTrig_Init();
		qc::VR_KdTrig_Init ();
	}
	// float dmg = vr_kdt_test_strength > 0 ? vr_kdt_test_strength : vr_kdt_test_damage > 0 ? vr_kdt_test_damage : take;
	if (G->vr_kdt_test_strength > 0.0f)
	{
		ternary = G->vr_kdt_test_strength;
	}
	else
	{
		if (G->vr_kdt_test_damage > 0.0f)
		{
			ternary_77505 = G->vr_kdt_test_damage;
		}
		else
		{
			ternary_77505 = take;
		}
		ternary = ternary_77505;
	}
	dmg = ternary;
	// VR_HitReact_Where(targ, inflictor, attacker);
	qc::VR_HitReact_Where (targ, inflictor, attacker);
	// vector dir = vr_hr_dir;
	dir = G->vr_hr_dir;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = targ.origin - attacker.origin;
		dir = E (targ)->origin - E (attacker)->origin;
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
	}
	// float loud = cvar_hget(cvarh_vr_kdtrig_debug);
	loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	// vr_kdt_resist = VR_KdTrig_Resist(targ);
	G->vr_kdt_resist = qc::VR_KdTrig_Resist (targ);
	// float poiseF = 1;
	poiseF = 1.0f;
	// float flung = inflictor != attacker && inflictor.vr_fling_hit == time;
	t0 = inflictor != attacker;
	if (QI (t0))
	{
		t2 = E (inflictor)->vr_fling_hit == G->time;
	}
	flung = t0 && t2;
	// if(hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT || hit_kind == QVR_HITKIND_BASH ||
	t0 = (G->hit_kind == G->TRUE_) || (G->hit_kind == G->VR_ATT_DAGGER_);
	t0 = t0 || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// hit_kind == QVR_HITKIND_SHOVE || flung)
	if ((t0 || (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)) || flung)
	{
		// poiseF = VR_Poise_Factor(targ);
		poiseF = qc::VR_Poise_Factor (targ);
	}
	// float looked = FALSE;
	looked = 0.0f;
	// for(i = 0; i < VR_KDT_COUNT; i = i + 1)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->AID_PLASMA_))
			break;
		// float base = cvar_hget(vr_kdt_on_h[i]) ? max(0, cvar_hget(vr_kdt_chance_h[i])) : 0;
		t0 = qbi::cvar_hget ((qc::ArrayGet_vr_kdt_on_h (i), F (OFS_RETURN))) != 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qbi::cvar_hget ((qc::ArrayGet_vr_kdt_chance_h (i), F (OFS_RETURN)));
			t0 = qbi::max_ (0.0f, F (OFS_RETURN));
			ternary_77515 = t0;
		}
		else
		{
			ternary_77515 = 0.0f;
		}
		base = ternary_77515;
		// base = base * max(0, monstergroupget(targ, MGP_LEDGE + i)) * VR_KD_Scale(targ); // (its monster group's share of
		t0 = base * qbi::max_ (0.0f, bi::monstergroupget (targ, G->VR_ATT_DAGGER_ + i));
		base = t0 * qc::VR_KD_Scale (targ);
		// if(base <= 0)
		if (base <= 0.0f)
		{
			// continue;
			// if(vr_kdt_edge[i] && !looked)
		}
		else
		{
			t0 = (qc::ArrayGet_vr_kdt_edge (i), F (OFS_RETURN));
			if (t0 && (!looked))
			{
				// VR_KdTrig_Behind(targ, dir);
				qc::VR_KdTrig_Behind (targ, dir);
				// looked = TRUE;
				looked = G->TRUE_;
			}
			// if(!VR_KdTrig_Match(i, targ, inflictor, attacker, dmg, dir))
			t0 = qc::VR_KdTrig_Match (i, targ, inflictor, attacker, dmg, dir);
			if (!QI (t0))
			{
				// continue;
				// float chance = min(1, base * vr_kdt_weight / vr_kdt_resist * ((i == 3 || i == 6) ? 1 : poiseF));
			}
			else
			{
				t0 = (base * G->vr_kdt_weight) / G->vr_kdt_resist;
				if ((i == 3.0f) || (i == 6.0f))
				{
					ternary_77517 = 1.0f;
				}
				else
				{
					ternary_77517 = poiseF;
				}
				chance = qbi::min_ (1.0f, t0 * ternary_77517);
				// float roll = random();
				roll = qbi::random ();
				// if(roll >= chance)
				if (roll >= chance)
				{
					// if(loud >= 2)
					if (loud >= 2.0f)
					{
						// dprint(sprintf("kdtrig: %s on %s (%.0f damage): chance %.2f, roll %.2f: stands\n", vr_kdt_name[i],
						qc::ArrayGet_vr_kdt_name (i);
						// targ.classname, dmg, chance, roll));
						bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_0f_damage,
						                         F (OFS_RETURN),
						                         E (targ)->classname.bits (),
						                         dmg,
						                         chance,
						                         roll));
					}
					// continue;
					// float push = min(1.25, max(0.6, 0.6 * vr_kdt_weight)) * max(0, cvar_hget(vr_kdt_push_h[i]));
				}
				else
				{
					F (OFS_RETURN) = qbi::max_ (0.600000024f, 0.600000024f * G->vr_kdt_weight);
					F (OFS_RETURN) = qbi::min_ (1.25f, F (OFS_RETURN));
					t0 = F (OFS_RETURN);
					F (OFS_RETURN) = qbi::cvar_hget ((qc::ArrayGet_vr_kdt_push_h (i), F (OFS_RETURN)));
					push = t0 * qbi::max_ (0.0f, F (OFS_RETURN));
					// if(!VR_KdTrig_Down(targ, i, push))
					t0 = qc::VR_KdTrig_Down (targ, i, push);
					if (!QI (t0))
					{
						// if(loud)
						if (loud != 0.0f)
						{
							// dprint(sprintf("kdtrig: %s on %s: no ragdoll (no room)\n", vr_kdt_name[i], targ.classname));
							qc::ArrayGet_vr_kdt_name (i);
							bi::dprint (
							    bi::sprintf (qstr::kdtrig_s_on_s_no_ragdoll, F (OFS_RETURN), E (targ)->classname.bits ()));
						}
						// return FALSE;
						return 0.0f;
					}
					// if(loud)
					if (loud != 0.0f)
					{
						// dprint(sprintf("kdtrig: %s on %s (%.0f damage, %g pellets): chance %.2f, roll %.2f: down", vr_kdt_name[i],
						// targ.classname, dmg, VR_Hit_Pellets(), chance, roll));
						t0 = (qc::ArrayGet_vr_kdt_name (i), F (OFS_RETURN));
						F (OFS_RETURN) = qc::VR_Hit_Pellets ();
						bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_0f_damage_2,
						                         t0,
						                         E (targ)->classname.bits (),
						                         dmg,
						                         F (OFS_RETURN),
						                         chance,
						                         roll));
						// vr_kdt_fall, vr_kdt_past, push));
						bi::dprint (bi::sprintf (qstr::resistance_2f_steps_g_fall_0f,
						                         G->vr_kdt_resist,
						                         G->vr_kdt_steps,
						                         G->vr_kdt_fall,
						                         G->vr_kdt_past,
						                         push));
					}
					// return TRUE;
					return G->TRUE_;
					// }
				}
			}
		}
		i = i + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_kdtrig.qc:588
float VR_KdTrig_Class (Ent e, float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Class);
	float ratio, t0;
	// vr_kdt_tweight = max(1, cvar_hget(cvarh_vr_kdtrig_weight)) * VR_KdTrig_Resist(e);
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_weight));
	G->vr_kdt_tweight = t0 * qc::VR_KdTrig_Resist (e);
	// float ratio = vr_kdt_tweight / max(1, xMass);
	ratio = G->vr_kdt_tweight / qbi::max_ (1.0f, xMass);
	// if(ratio <= max(0, cvar_hget(cvarh_vr_kdtrig_weight_topple)))
	t0 = ratio <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_weight_topple));
	if (QI (t0))
	{
		// return 2;
		return 2.0f;
	}
	// if(ratio <= max(0, cvar_hget(cvarh_vr_kdtrig_weight_stagger)))
	t0 = ratio <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_weight_stagger));
	if (QI (t0))
	{
		// return 1;
		return 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_kdtrig.qc:605
void VR_KdTrig_Stagger (Ent m, Ent by, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Stagger);
	float hold;
	// float hold = min(3, max(0.1, cvar_hget(cvarh_vr_kdtrig_bump_stagger)));
	hold = qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_kdtrig_bump_stagger)));
	// vr_parry_way = dir;
	G->vr_parry_way = dir;
	// VR_Parry_InterruptFor(m, by, hold);
	qc::VR_Parry_InterruptFor (m, by, hold);
	// vr_parry_way = '0 0 0';
	G->vr_parry_way = glm::vec3 (0.0f, 0.0f, 0.0f);
	// m.vr_kdt_next = time + hold + 0.5;
	m.set (&qfields::vr_kdt_next, (G->time + hold) + 0.5f);
	// };
}

// vr_kdtrig.qc:616
void VR_KdTrig_Stands (float i, Ent m, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Stands);
	float t0, t1;
	// if(cvar_hget(cvarh_vr_kdtrig_debug) && time >= m.vr_kdt_said)
	t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (m)->vr_kdt_said;
	}
	if (t0 && t1)
	{
		// m.vr_kdt_said = time + 0.5;
		m.set (&qfields::vr_kdt_said, G->time + 0.5f);
		// dprint(sprintf("kdtrig: %s on %s: stands (%s)\n", vr_kdt_name[i], m.classname, xWhy));
		qc::ArrayGet_vr_kdt_name (i);
		bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_stands_s, F (OFS_RETURN), E (m)->classname.bits (), xWhy));
	}
	// };
}

// vr_kdtrig.qc:626
game::Str VR_KdTrig_WhyNot (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_WhyNot);
	float full, ternary, t0;
	// if(!monstergroupget(m, MGP_KDTRIG))
	t0 = bi::monstergroupget (m, G->cVR_OffHand);
	if (!QI (t0))
	{
		// return "its monster group takes no triggers";
		return qstr::its_monster_group_takes_no_triggers;
	}
	// float full = m.max_health > 0 ? m.max_health : m.health;
	if (E (m)->max_health > 0.0f)
	{
		ternary = E (m)->max_health;
	}
	else
	{
		ternary = E (m)->health;
	}
	full = ternary;
	// if(full >= VR_HST_BOSS)
	if (full >= G->VR_DUMMY_HEALTH_)
	{
		// return "a boss";
		return qstr::a_boss;
	}
	// return "down, staggering or cooling down";
	return qstr::down_staggering_or_cooling_down;
}

// vr_kdtrig.qc:643
float VR_KdTrig_Bump (float i, Ent m, Ent by, float xMass, glm::vec3 dir, float xStrike, game::Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Bump);
	float base, cls_, loud, rk, weakest, least, ternary, pushK, knock, chance, rkDown, rkSure, ternary_77521, roll,
	    push, down, ternary_77525, light, ternary_77527, ternary_77528, back, t0, t1;
	int about, ternary_77530;
	// if(!vr_kdt_ready)
	if (!QI (G->vr_kdt_ready))
	{
		// VR_KdTrig_Init();
		qc::VR_KdTrig_Init ();
	}
	// if(!cvar_hget(vr_kdt_on_h[i]))
	t0 = qbi::cvar_hget ((qc::ArrayGet_vr_kdt_on_h (i), F (OFS_RETURN)));
	if (!QI (t0))
	{
		// return 0;
		return 0.0f;
	}
	// if(!VR_KdTrig_Can(m))
	t0 = qc::VR_KdTrig_Can (m);
	if (!QI (t0))
	{
		// VR_KdTrig_Stands(i, m, VR_KdTrig_WhyNot(m));
		I (OFS_RETURN) = qc::VR_KdTrig_WhyNot (m).id ();
		qc::VR_KdTrig_Stands (i, m, game::Str (QI (F (OFS_RETURN))));
		// return 0;
		return 0.0f;
	}
	// float base = max(0, cvar_hget(vr_kdt_chance_h[i])) * max(0, monstergroupget(m, MGP_LEDGE + i)) * VR_KD_Scale(m);
	F (OFS_RETURN) = qbi::cvar_hget ((qc::ArrayGet_vr_kdt_chance_h (i), F (OFS_RETURN)));
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	I (OFS_PARM0) = m.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_ + i;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (422423, 2, 165); // monstergroupget
	t0 = t0 * qbi::max_ (0.0f, F (OFS_RETURN));
	base = t0 * qc::VR_KD_Scale (m);
	// if(base <= 0)
	if (base <= 0.0f)
	{
		// VR_KdTrig_Stands(i, m, "its group's share 0");
		qc::VR_KdTrig_Stands (i, m, qstr::its_group_s_share_0);
		// return 0;
		return 0.0f;
	}
	// float cls = VR_KdTrig_Class(m, xMass);
	cls_ = qc::VR_KdTrig_Class (m, xMass);
	// float loud = cvar_hget(cvarh_vr_kdtrig_debug);
	loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	// string about = sprintf("%s, %.0f kg against its %.0f kg, strike %.2f", xHow, xMass, vr_kdt_tweight, xStrike);
	about = bi::sprintf (qstr::s_0f_kg_against_its_0f, xHow, xMass, G->vr_kdt_tweight, xStrike).id ();
	// if(cls == 0)
	if (cls_ == 0.0f)
	{
		// VR_KdTrig_Stands(i, m, sprintf("too heavy: %s", about));
		bi::sprintf (qstr::too_heavy_s, about);
		qc::VR_KdTrig_Stands (i, m, game::Str (QI (F (OFS_RETURN))));
		// return 0;
		return 0.0f;
	}
	// float rk = i == VR_KDT_THROWN && cvar_hget(cvarh_vr_ragknock);
	t0 = i == G->AID_PLASMA_;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ragknock);
	}
	rk = t0 && F (OFS_RETURN);
	// float weakest = max(0, cvar_hget(cvarh_vr_kdtrig_thrown_least));
	weakest = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_least));
	// if(rk)
	if (rk != 0.0f)
	{
		// weakest = max(weakest, cvar_hget(cvarh_vr_ragknock_stagger));
		weakest = qbi::max_ (weakest, qbi::cvar_hget (G->cvarh_vr_ragknock_stagger));
	}
	// if(xStrike < weakest && i == VR_KDT_THROWN)
	if ((xStrike < weakest) && (i == G->AID_PLASMA_))
	{
		// VR_KdTrig_Stands(i, m, sprintf("too weak: %s", about));
		bi::sprintf (qstr::too_weak_s, about);
		qc::VR_KdTrig_Stands (i, m, game::Str (QI (F (OFS_RETURN))));
		// return 0;
		return 0.0f;
	}
	// float least = i == VR_KDT_THROWN ? max(0, cvar_hget(cvarh_vr_kdtrig_thrown_least)) : 0;
	if (i == G->AID_PLASMA_)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_least);
		t0 = qbi::max_ (0.0f, F (OFS_RETURN));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	least = ternary;
	// float pushK = max(0, cvar_hget(vr_kdt_push_h[i]));
	F (OFS_RETURN) = qbi::cvar_hget ((qc::ArrayGet_vr_kdt_push_h (i), F (OFS_RETURN)));
	pushK = qbi::max_ (0.0f, F (OFS_RETURN));
	// float knock = 0;
	knock = 0.0f;
	// if(i == VR_KDT_TACKLE)
	if (i == G->FL_CLIENT_)
	{
		// knock = max(0, cvar_hget(cvarh_vr_kdtrig_tackle_knock)) * min(1.5, xMass / vr_kdt_tweight) * pushK;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_knock);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		F (OFS_PARM0) = 1.5f;
		F (OFS_PARM1) = xMass / G->vr_kdt_tweight;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (422525, 2, 57); // min
		knock = (t0 * F (OFS_RETURN)) * pushK;
	}
	// if(cls == 2)
	if (cls_ == 2.0f)
	{
		// float chance = min(1, base) * min(1, max(0, (xStrike - least) / max(0.01, 1 - least)));
		F (OFS_RETURN) = qbi::min_ (1.0f, base);
		t0 = xStrike - least;
		F (OFS_PARM0) = 0.00999999978f;
		F (OFS_PARM1) = 1.0f - least;
		t1 = F (OFS_RETURN);
		QCPP_BUILTIN (422538, 2, 58); // max
		chance = t1 * qbi::min_ (1.0f, qbi::max_ (0.0f, t0 / F (OFS_RETURN)));
		// if(rk)
		if (rk != 0.0f)
		{
			// float rkDown = max(weakest, cvar_hget(cvarh_vr_ragknock_down));
			rkDown = qbi::max_ (weakest, qbi::cvar_hget (G->cvarh_vr_ragknock_down));
			// float rkSure = max(rkDown + 0.01, cvar_hget(cvarh_vr_ragknock_sure));
			t0 = rkDown + 0.00999999978f;
			rkSure = qbi::max_ (t0, qbi::cvar_hget (G->cvarh_vr_ragknock_sure));
			// chance = xStrike < rkDown ? 0 : min(1, base) * min(1, 0.5 + 0.5 * (xStrike - rkDown) / (rkSure - rkDown));
			if (xStrike < rkDown)
			{
				ternary_77521 = 0.0f;
			}
			else
			{
				F (OFS_RETURN) = qbi::min_ (1.0f, base);
				F (OFS_PARM0) = 1.0f;
				F (OFS_PARM1) = 0.5f + ((0.5f * (xStrike - rkDown)) / (rkSure - rkDown));
				t0 = F (OFS_RETURN);
				QCPP_BUILTIN (422577, 2, 57); // min
				ternary_77521 = t0 * F (OFS_RETURN);
			}
			chance = ternary_77521;
		}
		// float roll = random();
		roll = qbi::random ();
		// impacts: a slide's or a shoulder charge's knock taken as a shove's (VR_Knockdown_Tackle: over a ledge as a
		// shove sends one, turning and flailing; else down as a stagger losing its balance), not the old topple.
		if (i == G->FL_CLIENT_) // (VR_KDT_TACKLE)
		{
			const float tPush = qbi::min_ (1.5f, qbi::max_ (0.600000024f, 0.600000024f * xStrike)) * pushK;
			const float tLaunch = qbi::min_ (450.0f, 150.0f + 100.0f * xStrike * qbi::max_ (0.5f, pushK));
			if (qc::VR_Knockdown_Tackle (m, dir, tPush, tLaunch, chance, roll) == 2.0f)
			{
				m.set (&qfields::vr_kdt_next,
				       E (m)->vr_kd_until + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_cooldown)));
				m.set (&qfields::vr_kdt_fired, i + 1.0f);
				m.set (&qfields::vr_kdt_fired_time, G->time);
				m.set (&qfields::vr_kdt_bump, 2.0f);
				if (loud != 0.0f)
				{
					Con_Printf ("kdtrig: tackle on %s: down as a shove (%s, push %.2f, launch %.0f)\n",
					            E (m)->classname.c_str (),
					            game::Str (about).c_str (),
					            tPush,
					            tLaunch);
				}
				return 2.0f;
			}
		}
		// if(roll < chance)
		if (roll < chance)
		{
			// float push = min(1.5, max(0.6, 0.6 * xStrike)) * pushK;
			push = qbi::min_ (1.5f, qbi::max_ (0.600000024f, 0.600000024f * xStrike)) * pushK;
			// vr_kdt_way = dir;
			G->vr_kdt_way = dir;
			// vr_kdt_past = 0;
			G->vr_kdt_past = 0.0f;
			// vr_kdt_reach_set = knock;
			G->vr_kdt_reach_set = knock;
			// vr_kdt_launch = min(450, 150 + 100 * xStrike * max(0.5, pushK)); // (the push-back: with the strike)
			t0 = 100.0f * xStrike;
			t0 = t0 * qbi::max_ (0.5f, pushK);
			G->vr_kdt_launch = qbi::min_ (450.0f, 150.0f + t0);
			// float down = VR_KdTrig_Down(m, i, push);
			down = qc::VR_KdTrig_Down (m, i, push);
			// if(down && loud)
			if (down && loud)
			{
				// vr_kdt_name[i], m.classname, about, push, knock > 0 ? knock : 8 + vr_kdt_throw[i] * push,
				qc::ArrayGet_vr_kdt_name (i);
				t1 = F (OFS_RETURN);
				if (knock > 0.0f)
				{
					ternary_77525 = knock;
				}
				else
				{
					t0 = (qc::ArrayGet_vr_kdt_throw (i), F (OFS_RETURN)) * push;
					ternary_77525 = 8.0f + t0;
					// vr_kdt_launch, vectoyaw(dir)));
				}
				bi::vectoyaw (dir);
				bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_down_s,
				                         t1,
				                         E (m)->classname.bits (),
				                         about,
				                         push,
				                         ternary_77525,
				                         G->vr_kdt_launch,
				                         F (OFS_RETURN)));
			}
			// vr_kdt_reach_set = 0;
			G->vr_kdt_reach_set = 0.0f;
			// vr_kdt_launch = 0;
			G->vr_kdt_launch = 0.0f;
			// if(down)
			if (down != 0.0f)
			{
				// m.vr_kdt_bump = 2;
				m.set (&qfields::vr_kdt_bump, 2.0f);
				// return 2;
				return 2.0f;
			}
			// if(loud)
			if (loud != 0.0f)
			{
				// dprint(sprintf("kdtrig: %s on %s: no ragdoll (no room)\n", vr_kdt_name[i], m.classname));
				qc::ArrayGet_vr_kdt_name (i);
				bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_no_ragdoll, F (OFS_RETURN), E (m)->classname.bits ()));
			}
			// else if(loud >= 2)
		}
		else if (loud >= 2.0f)
		{
			// dprint(sprintf("kdtrig: %s on %s: chance %.2f, roll %.2f: staggers instead\n", vr_kdt_name[i], m.classname,
			qc::ArrayGet_vr_kdt_name (i);
			// chance, roll));
			bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_chance_2f, F (OFS_RETURN), E (m)->classname.bits (), chance, roll));
		}
		// float light = cls == 2 ? 1 : 0.6;
	}
	if (cls_ == 2.0f)
	{
		ternary_77527 = 1.0f;
	}
	else
	{
		ternary_77527 = 0.600000024f;
	}
	light = ternary_77527;
	// vr_parry_rag_push_set = min(1, (0.25 + 0.3 * xStrike) * light * max(0.5, pushK));
	t0 = (0.25f + (0.300000012f * xStrike)) * light;
	t0 = t0 * qbi::max_ (0.5f, pushK);
	G->vr_parry_rag_push_set = qbi::min_ (1.0f, t0);
	// vr_parry_rag_reach_set = knock > 0 ? min(128, 12 + 0.6 * knock) : min(96, 12 + 20 * xStrike * light * pushK);
	if (knock > 0.0f)
	{
		t0 = qbi::min_ (128.0f, 12.0f + (0.600000024f * knock));
		ternary_77528 = t0;
	}
	else
	{
		ternary_77528 = qbi::min_ (96.0f, 12.0f + (((20.0f * xStrike) * light) * pushK));
	}
	G->vr_parry_rag_reach_set = ternary_77528;
	// float back = vr_parry_rag_reach_set;
	back = G->vr_parry_rag_reach_set;
	// VR_KdTrig_Stagger(m, by, dir);
	qc::VR_KdTrig_Stagger (m, by, dir);
	// vr_parry_rag_push_set = 0;
	G->vr_parry_rag_push_set = 0.0f;
	// vr_parry_rag_reach_set = 0;
	G->vr_parry_rag_reach_set = 0.0f;
	// if(loud)
	if (loud != 0.0f)
	{
		// dprint(sprintf("kdtrig: %s on %s: staggers (%s%s; back %.0f units)\n", vr_kdt_name[i], m.classname, about,
		qc::ArrayGet_vr_kdt_name (i);
		// cls == 1 ? ": a heavier class" : "", back));
		t1 = F (OFS_RETURN);
		if (cls_ == 1.0f)
		{
			ternary_77530 = qstr::a_heavier_class.id ();
		}
		else
		{
			ternary_77530 = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_staggers_s, t1, E (m)->classname.bits (), about, ternary_77530, back));
	}
	// m.vr_kdt_bump = 1;
	m.set (&qfields::vr_kdt_bump, 1.0f);
	// return 1;
	return 1.0f;
}

// vr_kdtrig.qc:763
void VR_KdTrig_BodyHit (Ent m, Ent body, float xMass, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_BodyHit);
	float t2 = F (86395); // (read before written on a path: the VM's slot)
	float speed, strike, stance, ternary, t0;
	int ternary_77512;
	glm::vec3 dir;
	// if(m.vr_mount)
	if (E (m)->vr_mount != 0.0f)
	{
		// VR_Mount_BodyHit(m, body, xMass, xVel); // (a wall-mounted thing: its mount's detach rule, vr_mount.qc)
		qc::VR_Mount_BodyHit (m, body, xMass, xVel);
		// return;
		return;
	}
	// if(m == body || m.health <= 0 || m.vr_knockdown || !(m.flags & FL_MONSTER))
	t0 = m == body || E (m)->health <= 0.0f;
	t2 = E (m)->vr_knockdown;
	if ((t0 || t2) || !(float)((int)E (m)->flags & (int)G->FL_MONSTER_))
	{
		// return;
		return;
	}
	// if(!vr_kdt_ready)
	if (!QI (G->vr_kdt_ready))
	{
		// VR_KdTrig_Init();
		qc::VR_KdTrig_Init ();
	}
	// vector dir = xVel;
	dir = xVel;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = m.origin - body.origin;
		dir = E (m)->origin - E (body)->origin;
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
	}
	// float speed = vlen(xVel);
	speed = qbi::vlen (xVel);
	// VR_KdTrig_Class(m, xMass); // (its weight)
	qc::VR_KdTrig_Class (m, xMass);
	// float strike = xMass * speed / (vr_kdt_tweight * max(1, cvar_hget(cvarh_vr_kdtrig_thrown_speed)));
	t0 = xMass * speed;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_speed);
	strike = t0 / (G->vr_kdt_tweight * qbi::max_ (1.0f, F (OFS_RETURN)));
	// float stance = (cvar_hget(cvarh_vr_ragknock) ? VR_RagKnock_Stance(m) : 1) * VR_Attr_Mult(m, VR_ATTR_ST_STEADY); // (an elite's: vr_elite_steady)
	t0 = qbi::cvar_hget (G->cvarh_vr_ragknock) != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_RagKnock_Stance (m);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	stance = ternary * qc::VR_Attr_Mult (m, G->IID_EMPATHY_SHIELDS_);
	// strike = strike / stance;
	strike = strike / stance;
	// stance != 1 ? sprintf(", its stance %.2fx", stance) : ""));
	if (stance != 1.0f)
	{
		t0 = bi::sprintf (qstr::its_stance_2fx, stance).bits ();
		ternary_77512 = QI (t0);
	}
	else
	{
		ternary_77512 = qstr::empty.id ();
	}
	bi::sprintf (qstr::a_s_at_0f_u_s, E (body)->classname.bits (), speed, ternary_77512);
	qc::VR_KdTrig_Bump (G->AID_PLASMA_, m, body, xMass, dir, strike, game::Str (QI (F (OFS_RETURN))));
	// };
}

// vr_kdtrig.qc:799
float VR_RagKnock_Stance (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagKnock_Stance);
	float s, wide, t0;
	// float s = 1;
	s = 1.0f;
	// if(!(m.flags & FL_ONGROUND))
	if (!QI ((float)((int)E (m)->flags & (int)G->FL_ONGROUND_)))
	{
		// s = s * max(0.1, cvar_hget(cvarh_vr_ragknock_air));
		s = s * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragknock_air));
	}
	// float wide = max(1, m.maxs_x - m.mins_x);
	wide = qbi::max_ (1.0f, E (m)->maxs.x - E (m)->mins.x);
	// if((m.maxs_z - m.mins_z) / wide < cvar_hget(cvarh_vr_ragknock_low_ratio))
	t0 = (E (m)->maxs.z - E (m)->mins.z) / wide;
	t0 = t0 < qbi::cvar_hget (G->cvarh_vr_ragknock_low_ratio);
	if (QI (t0))
	{
		// s = s * max(0.1, cvar_hget(cvarh_vr_ragknock_low));
		s = s * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragknock_low));
	}
	// return s;
	return s;
}

// vr_kdtrig.qc:851
float VR_KdTrig_ChargeStrict ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeStrict);
	float t0;
	// return 1.5 - clamp(cvar_hget(cvarh_vr_kdtrig_tackle_leniency), 0, 1);
	t0 = 1.5f - qc::clamp (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_leniency), 0.0f, 1.0f);
	return t0;
}

// vr_kdtrig.qc:858
float VR_KdTrig_ChargeStand (Ent p)
{
	const FnFrame frame (fnum::VR_KdTrig_ChargeStand);
	float ternary;
	// return p.vr_stand > 0 ? p.vr_stand : 1;
	if (E (p)->vr_stand > 0.0f)
	{
		ternary = E (p)->vr_stand;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_kdtrig.qc:865
float VR_KdTrig_ChargePose (Ent self, glm::vec3 run)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargePose);
	float ahead, side, yaw, turn, ternary, drop, far_, out, ternary_77531, k, reach, t3, t11;
	glm::vec3 right, head, m, o, mid, ml, ol, v6;
	// vr_kdt_charge_why = "";
	G->vr_kdt_charge_why = qstr::empty;
	// vr_kdt_charge_sideon = FALSE;
	G->vr_kdt_charge_sideon = G->cVR_OffHand;
	// vr_kdt_charge_m = '0 0 0';
	G->vr_kdt_charge_m = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_kdt_charge_out = 0;
	G->vr_kdt_charge_out = 0.0f;
	// vr_kdt_charge_head = self.v_viewangle_x;
	G->vr_kdt_charge_head = self->v_viewangle.x;
	// if(!VRHandsTracked(self))
	if (!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// vr_kdt_charge_why = "hands not tracked";
		G->vr_kdt_charge_why = qstr::hands_not_tracked;
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Blow(cVR_MainHand).mh_pushing || VR_Blow(cVR_OffHand).mh_pushing)
	t3 = E (qc::VR_Blow (self, G->TRUE_))->mh_pushing;
	t11 = t3 != 0.0f;
	if (!QI (t11))
	{
		t11 = E (qc::VR_Blow (self, G->cVR_OffHand))->mh_pushing;
	}
	if (t3 || t11)
	{
		// vr_kdt_charge_why = "a shove or a bash going";
		G->vr_kdt_charge_why = qstr::a_shove_or_a_bash_going;
		// return FALSE;
		return 0.0f;
	}
	// right_x = run_y;
	right.x = run.y;
	// right_y = -run_x;
	right.y = 0.0f - run.x;
	// right_z = 0;
	right.z = 0.0f;
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos (self);
	// vector m = VRGetEntHandPos(self, cVR_MainHand) - head;
	m = ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) - head;
	// vector o = VRGetEntHandPos(self, cVR_OffHand) - head;
	o = ((self->handpos * 0.0f) + (self->offhandpos * 1.0f)) - head;
	// vector mid = (m + o) * 0.5;
	mid = (m + o) * 0.5f;
	// float ahead = mid * run;
	ahead = qdot (mid, run);
	// float side = mid * right;
	side = qdot (mid, right);
	// float yaw = vectoyaw('1 0 0' * ahead + '0 1 0' * side);
	yaw = bi::vectoyaw ((glm::vec3 (1.0f, 0.0f, 0.0f) * ahead) + (glm::vec3 (0.0f, 1.0f, 0.0f) * side));
	// float turn = yaw > 180 ? 360 - yaw : yaw;
	if (yaw > 180.0f)
	{
		ternary = 360.0f - yaw;
	}
	else
	{
		ternary = yaw;
	}
	turn = ternary;
	// float drop = min(-m_z, -o_z);
	drop = qbi::min_ (0.0f - m.z, 0.0f - o.z);
	// vector ml = m;
	ml = m;
	// ml_z = 0;
	ml.z = 0.0f;
	// vector ol = o;
	ol = o;
	// ol_z = 0;
	ol.z = 0.0f;
	// float far = max(vlen(ml), vlen(ol));
	t3 = qbi::vlen (ml);
	far_ = qbi::max_ (t3, qbi::vlen (ol));
	// float out = max(m * run, o * run);
	t11 = qdot (o, run);
	out = qbi::max_ (qdot (m, run), t11);
	// vr_kdt_charge_m = '1 0 0' * turn + '0 1 0' * drop + '0 0 1' * far;
	v6 = (glm::vec3 (1.0f, 0.0f, 0.0f) * turn) + (glm::vec3 (0.0f, 1.0f, 0.0f) * drop);
	G->vr_kdt_charge_m = v6 + (glm::vec3 (0.0f, 0.0f, 1.0f) * far_);
	// vr_kdt_charge_out = out;
	G->vr_kdt_charge_out = out;
	// vr_kdt_charge_side = side >= 0 ? 1 : -1; // (the hands to the right of the run: the left shoulder leads)
	if (side >= 0.0f)
	{
		ternary_77531 = 1.0f;
	}
	else
	{
		ternary_77531 = -1.0f;
	}
	G->vr_kdt_charge_side = ternary_77531;
	// float k = VR_KdTrig_ChargeStrict();
	k = qc::VR_KdTrig_ChargeStrict ();
	// float reach = max(1, cvar_hget(cvarh_vr_kdtrig_tackle_reach)) / k;
	reach = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_reach)) / k;
	// vr_kdt_charge_sideon = (vlen('1 0 0' * ahead + '0 1 0' * side) <= VR_KDT_CHARGE_UNDER ||
	t3 = qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * ahead) + (glm::vec3 (0.0f, 1.0f, 0.0f) * side)) <= G->VR_ATT_DAGGER_;
	if (!QI (t3))
	{
		// turn >= cvar_hget(cvarh_vr_kdtrig_tackle_turn) * k);
		t11 = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_turn) * k;
		t11 = turn >= t11;
	}
	G->vr_kdt_charge_sideon = t3 || t11;
	// if(drop < cvar_hget(cvarh_vr_kdtrig_tackle_low) * k)
	t3 = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_low) * k;
	if (drop < t3)
	{
		// vr_kdt_charge_why = sprintf("a hand high (%.0f units below the head)", drop);
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::a_hand_high_0f_units_below, drop).id ());
		// return FALSE;
		return 0.0f;
	}
	// if(far > reach)
	if (far_ > reach)
	{
		// vr_kdt_charge_why = sprintf("a hand out from the body (%.0f units)", far);
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::a_hand_out_from_the_body, far_).id ());
		// return FALSE;
		return 0.0f;
	}
	// if(out > reach * VR_KDT_CHARGE_AHEAD)
	if (out > (reach * G->VR_RAGDOLL_LETGO_SPARE_))
	{
		// vr_kdt_charge_why = sprintf("a hand reaching ahead (%.0f units)", out);
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::a_hand_reaching_ahead_0f_units, out).id ());
		// return FALSE;
		return 0.0f;
	}
	// if(vr_kdt_charge_head < cvar_hget(cvarh_vr_kdtrig_tackle_head) * k)
	t3 = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_head) * k;
	if (G->vr_kdt_charge_head < t3)
	{
		// vr_kdt_charge_why = sprintf("the head up (tipped %.0f deg down)", vr_kdt_charge_head);
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::the_head_up_tipped_0f_deg, G->vr_kdt_charge_head).id ());
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_kdtrig.qc:940
void VR_KdTrig_ChargeSample (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeSample);
	float speed, ok, ternary, fast, ternary_77506, t1, t2;
	glm::vec3 run, v0, v1;
	// vector run = self.velocity;
	run = self->velocity;
	// run_z = 0;
	run.z = 0.0f;
	// float speed = vlen(run);
	speed = qbi::vlen (run);
	// if(speed < 1)
	if (speed < 1.0f)
	{
		// run = VRForwardOf('0 1 0' * self.v_viewangle_y);
		run = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
		// run_z = 0;
		run.z = 0.0f;
	}
	// float ok = (VR_KdTrig_ChargePose(normalize(run)) && vr_kdt_charge_sideon);
	t1 = qc::VR_KdTrig_ChargePose (self, qbi::normalize (run));
	ok = t1 && G->vr_kdt_charge_sideon;
	// motionvalue("charge", vr_kdt_charge_m);
	bi::motionvalue (qstr::charge, G->vr_kdt_charge_m);
	// motionvalue("charge_hd", '1 0 0' * vr_kdt_charge_head + '0 1 0' * vr_kdt_charge_out + '0 0 1' * VR_KdTrig_ChargeStrict());
	v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * G->vr_kdt_charge_head) + (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_kdt_charge_out);
	v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qc::VR_KdTrig_ChargeStrict ();
	bi::motionvalue (qstr::charge_hd, v0 + v1);
	// motionvalue("charge_ok", '1 0 0' * (ok * vr_kdt_charge_side) + '0 1 0' * speed +
	v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * (ok * G->vr_kdt_charge_side)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * speed);
	// '0 0 1' * (self.vr_kdt_charge_since ? time - self.vr_kdt_charge_since : 0));
	if (self->vr_kdt_charge_since != 0.0f)
	{
		ternary = G->time - self->vr_kdt_charge_since;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::motionvalue (qstr::charge_ok, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary));
	// float fast = self.vr_kdt_charge_fast && time - self.vr_kdt_charge_fast <= VR_KDT_CHARGE_GRACE;
	t1 = self->vr_kdt_charge_fast;
	t2 = t1 != 0.0f;
	if (QI (t2))
	{
		t2 = (G->time - self->vr_kdt_charge_fast) <= G->VR_COUNTER_PULSE_EVERY_;
	}
	fast = t1 && t2;
	// motionvalue("charge_rs", '1 0 0' * ((fast && self.vr_kdt_charge_runfrom) ? time - self.vr_kdt_charge_runfrom : 0) +
	if (fast && self->vr_kdt_charge_runfrom)
	{
		ternary_77506 = G->time - self->vr_kdt_charge_runfrom;
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * ternary_77506;
	// '0 1 0' * VR_KdTrig_ChargeStand(self));
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::VR_KdTrig_ChargeStand (self);
	bi::motionvalue (qstr::charge_rs, v0 + v1);
	// };
}

// vr_kdtrig.qc:964
float VR_KdTrig_BoxGap (Ent a, Ent b)
{
	const FnFrame frame (fnum::VR_KdTrig_BoxGap);
	float gx, gy, t0;
	// float gx = max(0, max(b.absmin_x - a.absmax_x, a.absmin_x - b.absmax_x));
	t0 = E (b)->absmin.x - E (a)->absmax.x;
	gx = qbi::max_ (0.0f, qbi::max_ (t0, E (a)->absmin.x - E (b)->absmax.x));
	// float gy = max(0, max(b.absmin_y - a.absmax_y, a.absmin_y - b.absmax_y));
	t0 = E (b)->absmin.y - E (a)->absmax.y;
	gy = qbi::max_ (0.0f, qbi::max_ (t0, E (a)->absmin.y - E (b)->absmax.y));
	// return sqrt(gx * gx + gy * gy);
	return qbi::sqrt ((gx * gx) + (gy * gy));
}

// vr_kdtrig.qc:974
Ent VR_KdTrig_ChargeFind (Ent self, glm::vec3 run, float speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeFind);
	float reach, bestD, d, t0, t2;
	int best, e;
	glm::vec3 to;
	// float reach = max(0, cvar_hget(cvarh_vr_kdtrig_tackle_contact)) + speed * max(frametime, 0.01);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_contact));
	t2 = speed * qbi::max_ (G->frametime, 0.00999999978f);
	reach = t0 + t2;
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 100000;
	bestD = 100000.0f;
	// for(entity e = findradius(self.origin + run * reach, reach + 96); e; e = e.chain)
	e = bi::findradius (self->origin + (run * reach), reach + 96.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e == self || !(e.flags & FL_MONSTER) || e.health <= 0 || e.solid == SOLID_NOT || e.vr_knockdown)
		t0 = e == self.ofs ();
		if (!QI (t0))
		{
			t2 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = t0 || t2;
		if (!QI (t0))
		{
			t2 = E (e)->health <= 0.0f;
		}
		t0 = (t0 || t2) || E (e)->solid == G->cVR_OffHand;
		t2 = E (e)->vr_knockdown;
		if (t0 || t2)
		{
			// continue;
			// vector to = e.origin - self.origin;
		}
		else
		{
			to = E (e)->origin - self->origin;
			// to_z = 0;
			to.z = 0.0f;
			// if(to * run < vlen(to) * VR_KDT_CHARGE_CONE || self.absmin_z > e.absmax_z || self.absmax_z < e.absmin_z)
			t0 = qdot (to, run);
			t2 = qbi::vlen (to) * G->cVR_Forcegrab_AfterFoe;
			t0 = t0 < t2;
			if (!QI (t0))
			{
				t2 = self->absmin.z > E (e)->absmax.z;
			}
			t0 = t0 || t2;
			if (!QI (t0))
			{
				t2 = self->absmax.z < E (e)->absmin.z;
			}
			if (t0 || t2)
			{
				// continue;
				// if(bodygap(self, e) > reach)
			}
			else
			{
				t0 = bi::bodygap (self, Ent (e)) > reach;
				if (QI (t0))
				{
					// continue;
					// float d = vlen(e.origin - self.origin);
				}
				else
				{
					d = qbi::vlen (E (e)->origin - self->origin);
					// if(d < bestD)
					if (d < bestD)
					{
						// bestD = d;
						bestD = d;
						// best = e;
						best = e;
					}
					// }
				}
			}
		}
		e = E (e)->chain.ofs ();
	}
	// return best;
	return Ent (best);
}

// vr_kdtrig.qc:1018
float VR_KdTrig_SlideCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_SlideCharge);
	const Ent self = game::self ();
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float speed, least, dummy, t0;
	int best, how;
	glm::vec3 run, v0;
	// if(!cvar_hget(cvarh_vr_flat_slide_charge) || self.health <= 0)
	if (!qbi::cvar_hget (G->cvarh_vr_flat_slide_charge) || self->health <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector run = self.velocity;
	run = self->velocity;
	// run_z = 0;
	run.z = 0.0f;
	// float speed = vlen(run);
	speed = qbi::vlen (run);
	// float least = max(1, cvar_hget(cvarh_vr_flat_slide_charge_speed));
	least = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_flat_slide_charge_speed));
	// if(self.vr_sliding && speed >= least)
	t0 = self->vr_sliding;
	t1 = speed >= least;
	if (t0 && t1)
	{
		// self.vr_kdt_slide_fast = time;
		self.set (&qfields::vr_kdt_slide_fast, G->time);
		// self.vr_kdt_slide_speed = speed;
		self.set (&qfields::vr_kdt_slide_speed, speed);
		// self.vr_kdt_slide_run = run * (1 / speed);
		v0 = run * (1.0f / speed);
		self.set (&qfields::vr_kdt_slide_run, v0);
	}
	// if(!self.vr_kdt_slide_fast || time - self.vr_kdt_slide_fast > VR_KDT_CHARGE_GRACE || time < self.vr_kdt_tackle_next)
	t0 = !self->vr_kdt_slide_fast;
	if (!QI (t0))
	{
		t1 = (G->time - self->vr_kdt_slide_fast) > G->VR_COUNTER_PULSE_EVERY_;
	}
	if ((t0 || t1) || G->time < self->vr_kdt_tackle_next)
	{
		// return FALSE;
		return 0.0f;
	}
	// run = self.vr_kdt_slide_run;
	run = self->vr_kdt_slide_run;
	// speed = self.vr_kdt_slide_speed;
	speed = self->vr_kdt_slide_speed;
	// entity best = VR_KdTrig_ChargeFind(run, speed);
	best = qc::VR_KdTrig_ChargeFind (self, run, speed).ofs ();
	// if(!best)
	if (!best)
	{
		// return FALSE;
		return 0.0f;
	}
	// float dummy = VR_IsDummy(best);
	dummy = qc::VR_IsDummy (Ent (best));
	// if(!dummy && (cvar_hget(cvarh_vr_kdtrig_tackle) <= 0 || !cvar_hget(cvarh_vr_kdtrig)))
	if (!dummy && (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle) <= 0.0f || !qbi::cvar_hget (G->cvarh_vr_kdtrig)))
	{
		// return FALSE;
		return 0.0f;
	}
	// string how = sprintf("sliding %.0f u/s (%.0f the least)", speed, least);
	how = bi::sprintf (qstr::sliding_0f_u_s_0f_the, speed, least).id ();
	// VR_Motion_Event("slidecharge", "", -1, speed, (best.absmin + best.absmax) * 0.5, best, how);
	qc::VR_Motion_Event (qstr::slidecharge,
	                     qstr::empty,
	                     -1.0f,
	                     speed,
	                     (E (best)->absmin + E (best)->absmax) * 0.5f,
	                     Ent (best),
	                     game::Str (how));
	// self.vr_kdt_tackle_next = time + max(0, cvar_hget(cvarh_vr_kdtrig_tackle_cooldown));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_cooldown);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	self.set (&qfields::vr_kdt_tackle_next, G->time + F (OFS_RETURN));
	// self.vr_kdt_charge_since = 0;
	self.set (&qfields::vr_kdt_charge_since, 0.0f);
	// self.vr_kdt_slide_fast = 0; // (one knock a slide's meeting)
	self.set (&qfields::vr_kdt_slide_fast, 0.0f);
	// if(cvar_hget(cvarh_vr_kdtrig_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("kdtrig: slide charge on %s: %s\n", best.classname, how));
		bi::dprint (bi::sprintf (qstr::kdtrig_slide_charge_on_s_s, E (best)->classname.bits (), how));
	}
	// vr_kdt_charge_slide = TRUE;
	G->vr_kdt_charge_slide = G->TRUE_;
	// VR_KdTrig_ChargeHit(best, run, speed, least, how, dummy);
	qc::VR_KdTrig_ChargeHit (Ent (best), run, speed, least, game::Str (how), dummy);
	// vr_kdt_charge_slide = FALSE;
	G->vr_kdt_charge_slide = G->cVR_OffHand;
	// return TRUE;
	return G->TRUE_;
}

// vr_kdtrig.qc:1073
void VR_KdTrig_Tackle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Tackle);
	const Ent self = game::self ();
	float speed, k, least, loud, fast, pose, dummy, held, runup, ternary_77518, stand, needRun, needStand, t0, t1;
	int best, no, side, ternary_77524, how;
	glm::vec3 run, fwd, ternary;
	// if(VR_KdTrig_SlideCharge())
	t0 = qc::VR_KdTrig_SlideCharge () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// vector run = self.velocity;
	run = self->velocity;
	// run_z = 0;
	run.z = 0.0f;
	// float speed = vlen(run);
	speed = qbi::vlen (run);
	// float k = VR_KdTrig_ChargeStrict();
	k = qc::VR_KdTrig_ChargeStrict ();
	// float least = max(1, cvar_hget(cvarh_sv_maxspeed)) * clamp(1 - (1 - cvar_hget(cvarh_vr_kdtrig_tackle_speed)) / k, 0, 1);
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_sv_maxspeed));
	t1 = 1.0f - qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_speed);
	least = t0 * qc::clamp (1.0f - (t1 / k), 0.0f, 1.0f);
	// if(self.health > 0 && speed >= least)
	t1 = speed >= least;
	if ((self->health > 0.0f) && t1)
	{
		// if(!self.vr_kdt_charge_fast || time - self.vr_kdt_charge_fast > VR_KDT_CHARGE_GRACE)
		t0 = !self->vr_kdt_charge_fast;
		if (!QI (t0))
		{
			t1 = (G->time - self->vr_kdt_charge_fast) > G->VR_COUNTER_PULSE_EVERY_;
		}
		if (t0 || t1)
		{
			// self.vr_kdt_charge_runfrom = time;
			self.set (&qfields::vr_kdt_charge_runfrom, G->time);
		}
		// self.vr_kdt_charge_fast = time;
		self.set (&qfields::vr_kdt_charge_fast, G->time);
	}
	// if(self.health <= 0 || time < self.vr_kdt_tackle_next || !(self.flags & FL_ONGROUND))
	t0 = self->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time < self->vr_kdt_tackle_next;
	}
	if ((t0 || t1) || !(float)((int)self->flags & (int)G->FL_ONGROUND_))
	{
		// self.vr_kdt_charge_since = 0;
		self.set (&qfields::vr_kdt_charge_since, 0.0f);
		// return;
		return;
	}
	// float loud = cvar_hget(cvarh_vr_kdtrig_debug);
	loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	// vector fwd = VRForwardOf('0 1 0' * self.v_viewangle_y);
	fwd = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// fwd_z = 0;
	fwd.z = 0.0f;
	// fwd = normalize(fwd);
	fwd = qbi::normalize (fwd);
	// float fast = self.vr_kdt_charge_fast && time - self.vr_kdt_charge_fast <= VR_KDT_CHARGE_GRACE;
	t0 = self->vr_kdt_charge_fast;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (G->time - self->vr_kdt_charge_fast) <= G->VR_COUNTER_PULSE_EVERY_;
	}
	fast = t0 && t1;
	// run = speed < least * 0.5 ? fwd : run * (1 / speed);
	if (speed < (least * 0.5f))
	{
		ternary = fwd;
	}
	else
	{
		ternary = run * (1.0f / speed);
	}
	run = ternary;
	// float pose = VR_KdTrig_ChargePose(run);
	pose = qc::VR_KdTrig_ChargePose (self, run);
	// if(speed < least * 0.5 && !fast)
	t1 = !fast;
	if ((speed < (least * 0.5f)) && t1)
	{
		// if(!pose)
		if (!QI (pose))
		{
			// self.vr_kdt_charge_since = 0;
			self.set (&qfields::vr_kdt_charge_since, 0.0f);
			// return;
			return;
		}
		// else if(!self.vr_kdt_charge_since)
		if (!QI (self->vr_kdt_charge_since))
		{
			// self.vr_kdt_charge_since = time;
			self.set (&qfields::vr_kdt_charge_since, G->time);
		}
		// return;
		return;
	}
	// if(pose && fwd * run < cos(min(90, max(0, cvar_hget(cvarh_vr_kdtrig_tackle_face)) / k)))
	t0 = pose != 0.0f;
	if (QI (t0))
	{
		t0 = qdot (fwd, run);
		t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_face)) / k;
		t0 = t0 < qbi::cos (qbi::min_ (90.0f, t1));
	}
	if (pose && t0)
	{
		// pose = FALSE;
		pose = G->cVR_OffHand;
		// vr_kdt_charge_why = "not running the way you look (a sidestep)";
		G->vr_kdt_charge_why = qstr::not_running_the_way_you_look;
	}
	// if(!pose)
	if (!QI (pose))
	{
		// self.vr_kdt_charge_since = 0;
		self.set (&qfields::vr_kdt_charge_since, 0.0f);
		// if(loud >= 2 && speed >= least && time >= self.vr_kdt_charge_said)
		t1 = speed >= least;
		t0 = (loud >= 2.0f) && t1;
		if (QI (t0))
		{
			t1 = G->time >= self->vr_kdt_charge_said;
		}
		if (t0 && t1)
		{
			// self.vr_kdt_charge_said = time + 0.5;
			self.set (&qfields::vr_kdt_charge_said, G->time + 0.5f);
			// vr_kdt_charge_why, vr_kdt_charge_m_x, vr_kdt_charge_m_y, vr_kdt_charge_m_z, speed));
			bi::dprint (bi::sprintf (qstr::kdtrig_charge_pose_no_s_turn,
			                         G->vr_kdt_charge_why,
			                         G->vr_kdt_charge_m.x,
			                         G->vr_kdt_charge_m.y,
			                         G->vr_kdt_charge_m.z,
			                         speed));
		}
		// return;
		return;
	}
	// if(!self.vr_kdt_charge_since)
	if (!QI (self->vr_kdt_charge_since))
	{
		// self.vr_kdt_charge_since = time;
		self.set (&qfields::vr_kdt_charge_since, G->time);
	}
	// entity best = VR_KdTrig_ChargeFind(run, speed);
	best = qc::VR_KdTrig_ChargeFind (self, run, speed).ofs ();
	// if(!best)
	if (!best)
	{
		// return;
		return;
	}
	// float dummy = VR_IsDummy(best);
	dummy = qc::VR_IsDummy (Ent (best));
	// if(!dummy && (cvar_hget(cvarh_vr_kdtrig_tackle) <= 0 || !cvar_hget(cvarh_vr_kdtrig)))
	t0 = !dummy;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle) <= 0.0f || !qbi::cvar_hget (G->cvarh_vr_kdtrig);
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(!vr_kdt_charge_sideon)
	if (!QI (G->vr_kdt_charge_sideon))
	{
		// if(loud)
		if (loud != 0.0f)
		{
			// best.classname, vr_kdt_charge_m_x));
			bi::dprint (bi::sprintf (qstr::kdtrig_charge_on_s_not_side, E (best)->classname.bits (), G->vr_kdt_charge_m.x));
		}
		// return;
		return;
	}
	// self.vr_kdt_tackle_next = time + 0.3; // (a strike that did nothing: not every frame)
	self.set (&qfields::vr_kdt_tackle_next, G->time + 0.300000012f);
	// float held = time - self.vr_kdt_charge_since;
	held = G->time - self->vr_kdt_charge_since;
	// float runup = (fast && self.vr_kdt_charge_runfrom) ? time - self.vr_kdt_charge_runfrom : 0;
	if (fast && self->vr_kdt_charge_runfrom)
	{
		ternary_77518 = G->time - self->vr_kdt_charge_runfrom;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	runup = ternary_77518;
	// float stand = VR_KdTrig_ChargeStand(self);
	stand = qc::VR_KdTrig_ChargeStand (G->self);
	// float needRun = max(0, cvar_hget(cvarh_vr_kdtrig_tackle_runup));
	needRun = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_runup));
	// float needStand = clamp(cvar_hget(cvarh_vr_kdtrig_tackle_stand), 0, 1);
	needStand = qc::clamp (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_stand), 0.0f, 1.0f);
	// string no = "";
	no = qstr::empty.id ();
	// if(!fast)
	if (!QI (fast))
	{
		// no = "too slow";
		no = qstr::too_slow.id ();
		// else if(held < max(0, cvar_hget(cvarh_vr_kdtrig_tackle_hold)) * k)
	}
	else
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_hold)) * k;
		if (held < t0)
		{
			// no = "the pose not held long enough";
			no = qstr::the_pose_not_held_long_enough.id ();
			// else if(runup < needRun)
		}
		else if (runup < needRun)
		{
			// no = sprintf("no run-up: %.2f s at speed, %.2f asked", runup, needRun);
			no = bi::sprintf (qstr::no_run_up_2f_s_at, runup, needRun).id ();
			// else if(stand < needStand)
		}
		else if (stand < needStand)
		{
			// no = sprintf("not standing tall: the head at %.2f of your height, %.2f asked", stand, needStand);
			no = bi::sprintf (qstr::not_standing_tall_the_head_at, stand, needStand).id ();
		}
		// if(no != "")
	}
	if (QI (QCPP_SNE (no, qstr::empty)))
	{
		// if(loud)
		if (loud != 0.0f)
		{
			// no));
			bi::dprint (bi::sprintf (qstr::kdtrig_charge_on_s_none_0f, E (best)->classname.bits (), speed, held, no));
		}
		// return;
		return;
	}
	// speed = max(speed, least); // (a dip of the grace's: the run's speed)
	speed = qbi::max_ (speed, least);
	// string side = vr_kdt_charge_side > 0 ? "left" : "right";
	if (G->vr_kdt_charge_side > 0.0f)
	{
		ternary_77524 = qstr::left.id ();
	}
	else
	{
		ternary_77524 = qstr::right.id ();
	}
	side = ternary_77524;
	// "head at %.2f of your height", speed, runup, side, vr_kdt_charge_m_x, vr_kdt_charge_m_y, vr_kdt_charge_m_z, stand);
	how = bi::sprintf (qstr::running_0f_u_s_for_1f,
	                   speed,
	                   runup,
	                   side,
	                   G->vr_kdt_charge_m.x,
	                   G->vr_kdt_charge_m.y,
	                   G->vr_kdt_charge_m.z,
	                   stand)
	          .id ();
	// VR_Motion_Event("shouldercharge", side, -1, speed, (best.absmin + best.absmax) * 0.5, best, how);
	qc::VR_Motion_Event (qstr::shouldercharge,
	                     game::Str (side),
	                     -1.0f,
	                     speed,
	                     (E (best)->absmin + E (best)->absmax) * 0.5f,
	                     Ent (best),
	                     game::Str (how));
	// self.vr_kdt_tackle_next = time + max(0, cvar_hget(cvarh_vr_kdtrig_tackle_cooldown));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_cooldown);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	self.set (&qfields::vr_kdt_tackle_next, G->time + F (OFS_RETURN));
	// self.vr_kdt_charge_since = 0;
	self.set (&qfields::vr_kdt_charge_since, 0.0f);
	// VR_KdTrig_ChargeHit(best, run, speed, least, how, dummy);
	qc::VR_KdTrig_ChargeHit (Ent (best), run, speed, least, game::Str (how), dummy);
	// };
}

// vr_kdtrig.qc:1211
void VR_KdTrig_ChargeStamina (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeStamina);
	float cost, ternary;
	int ternary_77501;
	bool t0;
	// if(VR_Stamina_On())
	t0 = qc::VR_Stamina_On () != 0.0f;
	if (t0)
	{
		// float cost = cvar_hget(vr_kdt_charge_slide ? cvarh_vr_flat_slide_charge_stamina : cvarh_vr_kdtrig_tackle_stamina);
		if (G->vr_kdt_charge_slide != 0.0f)
		{
			ternary = G->cvarh_vr_flat_slide_charge_stamina;
		}
		else
		{
			ternary = G->cvarh_vr_kdtrig_tackle_stamina;
		}
		cost = qbi::cvar_hget (ternary);
		// if(vr_kdt_charge_slide && cost <= 0)
		if (G->vr_kdt_charge_slide && (cost <= 0.0f))
		{
			// return;
			return;
		}
		// VR_Stamina_Effort(cost, vr_kdt_charge_slide ? "a slide's charge" : "a shoulder charge");
		if (G->vr_kdt_charge_slide != 0.0f)
		{
			ternary_77501 = qstr::a_slide_s_charge.id ();
		}
		else
		{
			ternary_77501 = qstr::a_shoulder_charge.id ();
		}
		qc::VR_Stamina_Effort (self, cost, game::Str (ternary_77501));
		// dprint(sprintf("kdtrig: the charge cost %g stamina, %g left\n", cost, rint(VR_Stamina_Left(self))));
		bi::dprint (bi::sprintf (qstr::kdtrig_the_charge_cost_g_stamina, cost, qbi::rint (qc::VR_Stamina_Left (self))));
	}
	// };
}

// vr_kdtrig.qc:1229
void VR_KdTrig_ChargeHit (Ent best, glm::vec3 run, float speed, float least, game::Str how, float dummy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeHit);
	const Ent self = game::self ();
	float t1 = F (77532); // (read before written on a path: the VM's slot)
	float loud, feel, m2u, ternary, model, i, ternary_77522, f, ternary_77524, weight, got, t0, t4;
	int cry, ternary_77528, ternary_77529, ternary_77530;
	glm::vec3 head, toMid, at, v0;
	// float loud = cvar_hget(cvarh_vr_kdtrig_debug);
	loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	// self.velocity = run * (-max(0, cvar_hget(cvarh_vr_kdtrig_tackle_bump))) + '0 0 1' * self.velocity_z;
	t0 = 0.0f - qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_bump));
	v0 = run * t0;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->velocity.z);
	self.set (&qfields::velocity, v0);
	// float feel = cvar_hget(cvarh_vr_kdtrig_tackle_feel);
	feel = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_feel);
	// if(feel)
	if (feel != 0.0f)
	{
		// sound(best, CHAN_AUTO, "vr/shove.wav", 1, ATTN_NORM);
		qc::sound (best, G->cVR_OffHand, qstr::vr_shove_wav, 1.0f, G->TRUE_);
		// haptic(cVR_MainHand, 0.0, 0.25, 50, 1.0);
		bi::haptic (G->TRUE_, 0.0f, 0.25f, 50.0f, 1.0f);
		// haptic(cVR_OffHand, 0.0, 0.25, 50, 1.0);
		bi::haptic (G->cVR_OffHand, 0.0f, 0.25f, 50.0f, 1.0f);
	}
	// if(loud)
	if (loud != 0.0f)
	{
		// vector head = VRGetHeadPos(self);
		head = qc::VRGetHeadPos (G->self);
		// vector toMid = (best.absmin + best.absmax) * 0.5 - head;
		toMid = ((E (best)->absmin + E (best)->absmax) * 0.5f) - head;
		// toMid_z = 0;
		toMid.z = 0.0f;
		// float m2u = 26.2467 * (cvar_hget(cvarh_vr_world_scale) > 0 ? cvar_hget(cvarh_vr_world_scale) : 1);
		t0 = qbi::cvar_hget (G->cvarh_vr_world_scale) > 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_world_scale);
			ternary = t0;
		}
		else
		{
			ternary = 1.0f;
		}
		m2u = 26.2467003f * ternary;
		// float model = -1;
		model = -1.0f;
		// for(float i = 0; i < 2; ++i)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 2.0f))
				break;
			// vector at = head - '0 0 1' * (m2u * (i ? 0.5 : 0.25));
			if (i != 0.0f)
			{
				ternary_77522 = 0.5f;
			}
			else
			{
				ternary_77522 = 0.25f;
			}
			at = head - (glm::vec3 (0.0f, 0.0f, 1.0f) * (m2u * ternary_77522));
			// float f = hitmodel_any(best, at, at + run * 96, 0);
			f = bi::hitmodel_any (best, at, at + (run * 96.0f), 0.0f);
			// if(f >= 0 && (model < 0 || f * 96 < model))
			t0 = f >= 0.0f;
			if (QI (t0))
			{
				t1 = model < 0.0f || (f * 96.0f) < model;
			}
			if (t0 && t1)
			{
				// model = f * 96;
				model = f * 96.0f;
			}
			// }
			i = i + 1.0f;
		}
		// "to its middle, body to model %.1f, shoulder to model %.1f\n", VR_KdTrig_BoxGap(self, best),
		// bodygap(self, best), vlen(toMid), model, model < 0 ? -1 : model - 0.18 * m2u));
		t0 = qc::VR_KdTrig_BoxGap (G->self, best);
		t1 = bi::bodygap (G->self, best);
		t4 = qbi::vlen (toMid);
		if (model < 0.0f)
		{
			ternary_77524 = -1.0f;
		}
		else
		{
			ternary_77524 = model - (0.180000007f * m2u);
		}
		bi::dprint (bi::sprintf (qstr::kdtrig_charge_contact_1f_units_between, t0, t1, t4, model, ternary_77524));
	}
	// if(dummy)
	if (dummy != 0.0f)
	{
		// dprint(sprintf("kdtrig: shoulder charge on the training dummy (it stands): %s\n", how));
		bi::dprint (bi::sprintf (qstr::kdtrig_shoulder_charge_on_the_training, how));
		// VR_KdTrig_ChargeStamina();
		qc::VR_KdTrig_ChargeStamina (self);
		// return;
		return;
	}
	// float weight = max(1, cvar_hget(cvarh_vr_kdtrig_tackle_weight));
	weight = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_weight));
	// float got = VR_KdTrig_Bump(VR_KDT_TACKLE, best, self, weight, run, speed / least, how);
	got = qc::VR_KdTrig_Bump (G->FL_CLIENT_, best, G->self, weight, run, speed / least, how);
	// VR_KdTrig_ChargeStamina();
	qc::VR_KdTrig_ChargeStamina (self);
	// string cry = (feel && got > 0) ? VR_PainCrySound(best) : "";
	if (feel && (got > 0.0f))
	{
		t0 = qc::VR_PainCrySound (best).bits ();
		ternary_77528 = QI (t0);
	}
	else
	{
		ternary_77528 = qstr::empty.id ();
	}
	cry = ternary_77528;
	// if(cry != "")
	if (QI (QCPP_SNE (cry, qstr::empty)))
	{
		// sound(best, CHAN_VOICE, cry, 1, ATTN_NORM);
		qc::sound (best, G->VR_ATT_DAGGER_, game::Str (cry), 1.0f, G->TRUE_);
	}
	// if(loud)
	if (loud != 0.0f)
	{
		// dprint(sprintf("kdtrig: charge on %s: %s, cry \"%s\"\n", best.classname, got == 2 ? "down" : (got ? "staggered" : "stands"),
		if (got == 2.0f)
		{
			ternary_77529 = qstr::down.id ();
		}
		else
		{
			if (got != 0.0f)
			{
				ternary_77530 = qstr::staggered.id ();
			}
			else
			{
				ternary_77530 = qstr::stands.id ();
			}
			ternary_77529 = ternary_77530;
			// cry));
		}
		bi::dprint (bi::sprintf (qstr::kdtrig_charge_on_s_s_cry, E (best)->classname.bits (), ternary_77529, cry));
	}
	// };
}

// vr_kdtrig.qc:1311
Ent VR_KdTrig_TestTarget (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestTarget);
	float bestD, t0, t1;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 100000;
	bestD = 100000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e.health > 0 && !VR_IsDummy(e) && vlen(e.origin - pl.origin) < bestD)
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_IsDummy (Ent (e));
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (pl)->origin) < bestD;
		}
		if (t0 && t1)
		{
			// bestD = vlen(e.origin - pl.origin);
			bestD = qbi::vlen (E (e)->origin - E (pl)->origin);
			// best = e;
			best = e;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return best;
	return Ent (best);
}

// vr_kdtrig.qc:1327
Ent VR_KdTrig_TestSpawn (Ent pl, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestSpawn);
	float k, ternary, h, ternary_77508, t0;
	int oldSelf, m;
	glm::vec3 v0, v1, v2;
	// if(at == '0 0 0') // (vr_kdtrig_test_x, _y, _z all 0: 64 units ahead of the player, along the view's yaw)
	if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// at = pl.origin + ('1 0 0' * cos(pl.v_viewangle_y * 0.0174533) + '0 1 0' * sin(pl.v_viewangle_y * 0.0174533)) * 64;
		v0 = E (pl)->origin;
		v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (E (pl)->v_viewangle.y * 0.0174532998f);
		v2 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (E (pl)->v_viewangle.y * 0.0174532998f);
		at = v0 + ((v1 + v2) * 64.0f);
	}
	// tracebox(at + '0 0 64', '-16 -16 -24', '16 16 40', at - '0 0 512', TRUE, world); // (a grunt's hull: on stairs, the
	bi::tracebox (at + glm::vec3 (0.0f, 0.0f, 64.0f),
	              glm::vec3 (-16.0f, -16.0f, -24.0f),
	              glm::vec3 (16.0f, 16.0f, 40.0f),
	              at - glm::vec3 (0.0f, 0.0f, 512.0f),
	              G->TRUE_,
	              G->world);
	// at = trace_endpos + '0 0 1';                                                         // highest step under it)
	at = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity m = spawn();
	m = bi::spawn ().ofs ();
	// self = m;
	G->self = Ent (m);
	// setorigin(m, at);
	bi::setorigin (Ent (m), at);
	// m.angles = '0 1 0' * vectoyaw(pl.origin - at);
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (pl)->origin - at);
	Ent (m).set (&qfields::angles, v0);
	// if(cvar_hget(cvarh_vr_kdtrig_test_yaw) != 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_yaw) != 0.0f;
	if (QI (t0))
	{
		// m.angles = '0 1 0' * (cvar_hget(cvarh_vr_kdtrig_test_yaw) + 180);
		t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_yaw) + 180.0f;
		v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * t0;
		Ent (m).set (&qfields::angles, v0);
	}
	// if(cvar_hget(cvarh_vr_kdtrig_test_face) == 1) // (facing away: hit from behind)
	t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_face) == 1.0f;
	if (QI (t0))
	{
		// m.angles_y = m.angles_y + 180;
		QSETF (m, fld::angles_y, 423929, E (m)->angles.y + 180.0f);
	}
	// float k = vr_kdt_spawn_grunt ? 0 : cvar_hget(cvarh_vr_kdtrig_test_class);
	if (G->vr_kdt_spawn_grunt != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_class);
	}
	k = ternary;
	// if(k == 6)
	switch (qcpp_case (k))
	{
		case 6:
			// m.classname = "monster_knight";
			Ent (m).set (&qfields::classname, qstr::monster_knight);
			// vr_agr_hold = vr_agr_hold + 1; // (the stock knight, as these tests' class 6 has always been)
			G->vr_agr_hold = G->vr_agr_hold + 1.0f;
			// monster_knight();
			qc::monster_knight ();
			// vr_agr_hold = vr_agr_hold - 1;
			G->vr_agr_hold = G->vr_agr_hold - 1.0f;
			// else if(k == 7)
			break;
		case 7:
			// m.classname = "monster_enforcer";
			Ent (m).set (&qfields::classname, qstr::monster_enforcer);
			// monster_enforcer();
			qc::monster_enforcer ();
			// else if(k == 3)
			break;
		case 3:
			// m.classname = "monster_hell_knight";
			Ent (m).set (&qfields::classname, qstr::monster_hell_knight);
			// vr_agr_hold = vr_agr_hold + 1; // (the stock death knight, as above)
			G->vr_agr_hold = G->vr_agr_hold + 1.0f;
			// monster_hell_knight();
			qc::monster_hell_knight ();
			// vr_agr_hold = vr_agr_hold - 1;
			G->vr_agr_hold = G->vr_agr_hold - 1.0f;
			// else if(k == 5)
			break;
		case 5:
			// m.classname = "monster_army"; // (a grunt named for a boss: the group is by classname)
			Ent (m).set (&qfields::classname, qstr::monster_army);
			// monster_army();
			qc::monster_army ();
			// m.classname = "monster_boglord";
			Ent (m).set (&qfields::classname, qstr::monster_boglord);
			// else if(k == 4)
			break;
		case 4:
			// m.classname = "monster_ogre";
			Ent (m).set (&qfields::classname, qstr::monster_ogre);
			// monster_ogre();
			qc::monster_ogre (game::self ());
			// else if(k == 8)
			break;
		case 8:
			// m.classname = "monster_shambler";
			Ent (m).set (&qfields::classname, qstr::monster_shambler);
			// monster_shambler();
			qc::monster_shambler (game::self ());
			// else
			// m.classname = "monster_army";
			break;
		default:
			Ent (m).set (&qfields::classname, qstr::monster_army);
			// monster_army();
			qc::monster_army ();
			// float h = cvar_hget(cvarh_vr_kdtrig_test_health);
			break;
	}
	h = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_health);
	// if(h > 1)
	if (h > 1.0f)
	{
		// m.health = h;
		Ent (m).set (&qfields::health, h);
		// m.max_health = h;
		Ent (m).set (&qfields::max_health, h);
		// else if(h > 0)
	}
	else if (h > 0.0f)
	{
		// m.max_health = m.max_health > 0 ? m.max_health : m.health;
		if (E (m)->max_health > 0.0f)
		{
			ternary_77508 = E (m)->max_health;
		}
		else
		{
			ternary_77508 = E (m)->health;
		}
		Ent (m).set (&qfields::max_health, ternary_77508);
		// m.health = max(1, ceil(m.max_health * h));
		F (OFS_RETURN) = qbi::ceil (E (m)->max_health * h);
		F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
		Ent (m).set (&qfields::health, F (OFS_RETURN));
	}
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// return m;
	return Ent (m);
}

// vr_kdtrig.qc:1407
void VR_KdTrig_TestHit (Ent pl, Ent best, float xMode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestHit);
	float yaw, ternary, ternary_77514, ternary_77515, ternary_77516, ternary_77517, ternary_77519, before, full, t0;
	int oldSelf, blast, ternary_77520;
	glm::vec3 eye, chest, dir, v0, v1;
	// vector eye = pl.origin + pl.view_ofs;
	eye = E (pl)->origin + E (pl)->view_ofs;
	// vector chest = (best.absmin + best.absmax) * 0.5 + '0 0 6';
	chest = ((E (best)->absmin + E (best)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 6.0f);
	// vector dir = chest - eye;
	dir = chest - eye;
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// float yaw = cvar_hget(cvarh_vr_kdtrig_test_yaw);
	yaw = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_yaw);
	// if(yaw != 0)
	if (yaw != 0.0f)
	{
		// dir = '1 0 0' * cos(yaw * 0.0174533) + '0 1 0' * sin(yaw * 0.0174533);
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw * 0.0174532998f);
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw * 0.0174532998f);
		dir = v0 + v1;
	}
	// vr_kdt_test_dist = cvar_hget(cvarh_vr_kdtrig_test_dist);
	G->vr_kdt_test_dist = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_dist);
	// vr_kdt_test_strength = cvar_hget(cvarh_vr_kdtrig_test_damage);
	G->vr_kdt_test_strength = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_damage);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = pl;
	G->self = pl;
	// if(xMode == 1 || xMode == 2)
	if ((xMode == 1.0f) || (xMode == 2.0f))
	{
		// vr_kdt_test_weapon = 1 + (xMode == 2 ? WID_SUPER_SHOTGUN : WID_SHOTGUN);
		if (xMode == 2.0f)
		{
			ternary = 5.0f;
		}
		else
		{
			ternary = 4.0f;
		}
		G->vr_kdt_test_weapon = 1.0f + ternary;
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, chest, dir);
		qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, chest, dir);
		// hit_blast = TRUE;
		G->hit_blast = G->TRUE_;
		// hit_pellets = xMode == 2 ? 14 : 6;
		if (xMode == 2.0f)
		{
			ternary_77514 = 14.0f;
		}
		else
		{
			ternary_77514 = 6.0f;
		}
		G->hit_pellets = ternary_77514;
		// hit_pelparts = '0 0 0';
		G->hit_pelparts = glm::vec3 (0.0f, 0.0f, 0.0f);
		// vr_kdt_test_damage = VR_Hit_Pellets() * 4;
		G->vr_kdt_test_damage = qc::VR_Hit_Pellets () * 4.0f;
		// T_Damage(best, pl, pl, best.health > vr_kdt_test_damage ? vr_kdt_test_damage : 1);
		if (E (best)->health > G->vr_kdt_test_damage)
		{
			ternary_77515 = G->vr_kdt_test_damage;
		}
		else
		{
			ternary_77515 = 1.0f;
		}
		qc::T_Damage (best, pl, pl, ternary_77515);
		// hit_blast = FALSE;
		G->hit_blast = G->cVR_OffHand;
		// vr_kdt_test_weapon = 0;
		G->vr_kdt_test_weapon = 0.0f;
		// else if(xMode == 5 || xMode == 6)
	}
	else if ((xMode == 5.0f) || (xMode == 6.0f))
	{
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, chest, dir);
		qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, chest, dir);
		// vr_kdt_test_damage = 30;
		G->vr_kdt_test_damage = 30.0f;
		// vr_melee_blunt = xMode == 5;
		G->vr_melee_blunt = xMode == 5.0f;
		// vr_kdt_test_weapon = 1 + (xMode == 5 ? WID_FIST : WID_AXE);
		if (xMode == 5.0f)
		{
			ternary_77516 = 0.0f;
		}
		else
		{
			ternary_77516 = 2.0f;
		}
		G->vr_kdt_test_weapon = 1.0f + ternary_77516;
		// T_Damage_VRMelee(best, pl, pl, best.health > vr_kdt_test_damage ? vr_kdt_test_damage : 1);
		if (E (best)->health > G->vr_kdt_test_damage)
		{
			ternary_77517 = G->vr_kdt_test_damage;
		}
		else
		{
			ternary_77517 = 1.0f;
		}
		qc::T_Damage_VRMelee (best, pl, pl, ternary_77517);
		// vr_melee_blunt = FALSE;
		G->vr_melee_blunt = G->cVR_OffHand;
		// vr_kdt_test_weapon = 0;
		G->vr_kdt_test_weapon = 0.0f;
		// else if(xMode == 7)
	}
	else if (xMode == 7.0f)
	{
		// entity blast = spawn();
		blast = bi::spawn ().ofs ();
		// blast.classname = "vr_kdtrig_testblast";
		Ent (blast).set (&qfields::classname, qstr::vr_kdtrig_testblast);
		// setorigin(blast, best.origin - dir * 48);
		bi::setorigin (Ent (blast), E (best)->origin - (dir * 48.0f));
		// VR_Hit_Begin(QVR_HITKIND_SPLASH, -1, '0 0 0', '0 0 0');
		qc::VR_Hit_Begin (G->QVR_HS_RIGHT_HIP_HOLSTER_, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_kdt_test_damage = 60;
		G->vr_kdt_test_damage = 60.0f;
		// T_Damage(best, blast, pl, best.health > vr_kdt_test_damage ? vr_kdt_test_damage : 1);
		if (E (best)->health > G->vr_kdt_test_damage)
		{
			ternary_77519 = G->vr_kdt_test_damage;
		}
		else
		{
			ternary_77519 = 1.0f;
		}
		qc::T_Damage (best, Ent (blast), pl, ternary_77519);
		// remove(blast);
		bi::remove (Ent (blast));
		// else if(xMode >= 8)
	}
	else if (xMode >= 8.0f)
	{
		// best.enemy = cvar_hget(cvarh_vr_kdtrig_test_aware) ? pl : world;
		t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_aware) != 0.0f;
		if (QI (t0))
		{
			ternary_77520 = pl.ofs ();
		}
		else
		{
			ternary_77520 = G->world.ofs ();
		}
		best.set (&qfields::enemy, Ent (ternary_77520));
		// if(xMode == 8)
		switch (qcpp_case (xMode))
		{
			case 8:
				// vr_bash_exhaust_dmg = 0;
				G->vr_bash_exhaust_dmg = 0.0f;
				// vr_bash_exhaust_push = 0;
				G->vr_bash_exhaust_push = 0.0f;
				// VR_Bash_Hit(best, chest, dir, QVR_HITKIND_SHOVE, -1, 1, VR_Shove_HandsPush(TRUE));
				F (OFS_RETURN) = qc::VR_Shove_HandsPush (G->TRUE_);
				qc::VR_Bash_Hit (best, chest, dir, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, -1.0f, 1.0f, F (OFS_RETURN));
				// else if(xMode == 9)
				break;
			case 9:
				// vr_parry_test_force = cvar_hget(cvarh_vr_kdtrig_test_parry); // (a forced parry: combat.qc VR_Parry)
				G->vr_parry_test_force = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_parry);
				// float before = pl.health;
				before = E (pl)->health;
				// T_Damage(pl, best, best, 10);
				qc::T_Damage (pl, best, best, 10.0f);
				// vr_parry_test_force = 0;
				G->vr_parry_test_force = 0.0f;
				// dprint(sprintf("kdtrig test: its blow of 10 on you: health %g -> %g\n", before, pl.health));
				bi::dprint (bi::sprintf (qstr::kdtrig_test_its_blow_of_10, before, E (pl)->health));
				// else if(xMode == 11) // (11: its shove on you, vr_enemyshove.qc's: parried as your pose is)
				break;
			case 11:
				// entity was = self;
				// self = best;
				{
					const SelfScope selfScope (best);
					// self.vr_eshove_target = pl;
					game::self ().set (&qfields::vr_eshove_target, pl);
					// vr_parry_test_force = cvar_hget(cvarh_vr_kdtrig_test_parry);
					G->vr_parry_test_force = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_parry);
					// VR_EnemyShove_Hit();
					qc::VR_EnemyShove_Hit ();
					// vr_parry_test_force = 0;
					G->vr_parry_test_force = 0.0f;
					// self = was;
				}
				// else if(xMode == 14) // (14: your shoulder charge connecting at full speed: its feel, knock and cry)
				break;
			case 14:
				// float full = max(1, cvar_hget(cvarh_sv_maxspeed));
				full = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_sv_maxspeed));
				// VR_KdTrig_ChargeHit(best, dir, full, full, "a test charge", VR_IsDummy(best));
				qc::VR_KdTrig_ChargeHit (best, dir, full, full, qstr::a_test_charge, qc::VR_IsDummy (best));
				// else if(canragdoll(best) && VR_Knockdown_MakeRoom(best))
				break;
			default:
				t0 = bi::canragdoll (best);
				if (t0 != 0.0f)
				{
					F (OFS_RETURN) = qc::VR_Knockdown_MakeRoom (best);
				}
				if (t0 && F (OFS_RETURN))
				{
					// best.velocity = dir * 220 + '0 0 120';
					best.set (&qfields::velocity, (dir * 220.0f) + glm::vec3 (0.0f, 0.0f, 120.0f));
					// VR_Knockdown_Start(best);
					qc::VR_Knockdown_Start (best);
				}
				// VR_Hit_End();
				break;
		}
	}
	qc::VR_Hit_End ();
	// vr_kdt_test_damage = 0;
	G->vr_kdt_test_damage = 0.0f;
	// vr_kdt_test_strength = 0;
	G->vr_kdt_test_strength = 0.0f;
	// vr_kdt_test_dist = 0;
	G->vr_kdt_test_dist = 0.0f;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_kdtrig.qc:1505
void VR_KdTrig_TestClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestClear);
	float t0;
	int t1 = I (86398); // (read before written on a path: the VM's slot)
	int next, mon;
	// entity next = world;
	next = G->world.ofs ();
	// for(entity mon = nextent(world); mon; mon = next)
	mon = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!mon)
			break;
		// next = nextent(mon);
		next = bi::nextent (Ent (mon)).ofs ();
		// if(mon.flags & FL_MONSTER)
		if ((float)((int)E (mon)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if(mon.vr_shove != world && mon.vr_shove.classname == "vr_shove" && mon.vr_shove.owner == mon)
			t0 = E (mon)->vr_shove != G->world;
			if (QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (E (mon)->vr_shove)->classname, qstr::vr_shove));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (E (mon)->vr_shove)->owner.ofs () == mon);
			}
			if (t0 && QF (t1))
			{
				// remove(mon.vr_shove);
				bi::remove (E (mon)->vr_shove);
			}
			// VR_Knockdown_RemoveBody(mon);
			qc::VR_Knockdown_RemoveBody (Ent (mon));
		}
		// }
		mon = next;
	}
	// };
}

// vr_kdtrig.qc:1523
float VR_KdTrig_TestFling (Ent body, Ent aim, float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestFling);
	float spd, flight, ok, t0;
	glm::vec3 to, vel, v0;
	// float spd = max(10, cvar_hget(cvarh_vr_kdtrig_test_speed));
	spd = qbi::max_ (10.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_test_speed));
	// vector to = (aim.absmin + aim.absmax) * 0.5 - body.origin;
	v0 = (E (aim)->absmin + E (aim)->absmax) * 0.5f;
	to = v0 - E (body)->origin;
	// float flight = vlen(to) / spd;
	flight = qbi::vlen (to) / spd;
	// vector vel = normalize(to) * spd + '0 0 1' * (0.5 * cvar_hget(cvarh_sv_gravity) * flight);
	v0 = qbi::normalize (to) * spd;
	t0 = 0.5f * qbi::cvar_hget (G->cvarh_sv_gravity);
	vel = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (t0 * flight));
	// float ok = ragdollfling(body, vel);
	ok = bi::ragdollfling (body, vel);
	// vlen(to), spd, ok));
	bi::dprint (bi::sprintf (qstr::kdtrig_test_g_s_flung_at,
	                         xTest,
	                         E (body)->classname.bits (),
	                         E (aim)->classname.bits (),
	                         qbi::vlen (to),
	                         spd,
	                         ok));
	// return ok;
	return ok;
}

// vr_kdtrig.qc:1541
void VR_KdTrig_TrialThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TrialThink);
	float t1 = F (77531); // (read before written on a path: the VM's slot)
	float ternary, tn, ternary_77523, k, n, t0;
	int pl, tm, c, what, ternary_77519, ternary_77520, m, ternary_77525, ternary_77526, ternary_77527, ternary_77528;
	glm::vec3 at, back, now, ternary_77512, moved, v0, v1, v2;
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!pl)
	if (!pl)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// vector at = '1 0 0' * cvar_hget(cvarh_vr_kdtrig_test_x) + '0 1 0' * cvar_hget(cvarh_vr_kdtrig_test_y) + '0 0 1' * cvar_hget(cvarh_vr_kdtrig_test_z);
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_x);
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_y);
	v0 = v0 + v1;
	v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_z);
	at = v0 + v1;
	// entity tm = self.vr_kdt_trial_mon;
	tm = E (G->self)->vr_kdt_trial_mon.ofs ();
	// if(self.vr_kdt_trial_mode == VR_KDT_TRIAL_THROWN && self.vr_kdt_trial_phase == 0)
	t0 = E (G->self)->vr_kdt_trial_mode == G->VR_GRAB_GRENADE_POUCH_;
	if (QI (t0))
	{
		t1 = E (G->self)->vr_kdt_trial_phase == 0.0f;
	}
	if (t0 && t1)
	{
		// if(at == '0 0 0')
		if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// at = pl.origin + ('1 0 0' * cos(pl.v_viewangle_y * 0.0174533) + '0 1 0' * sin(pl.v_viewangle_y * 0.0174533)) * 192;
			v0 = E (pl)->origin;
			v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (E (pl)->v_viewangle.y * 0.0174532998f);
			v2 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (E (pl)->v_viewangle.y * 0.0174532998f);
			at = v0 + ((v1 + v2) * 192.0f);
		}
		// tm = VR_KdTrig_TestSpawn(pl, at);
		tm = qc::VR_KdTrig_TestSpawn (Ent (pl), at).ofs ();
		// self.vr_kdt_trial_mon = tm;
		game::self ().set (&qfields::vr_kdt_trial_mon, Ent (tm));
		// vector back = pl.origin - tm.origin;
		back = E (pl)->origin - E (tm)->origin;
		// back_z = 0;
		back.z = 0.0f;
		// back = normalize(back);
		back = qbi::normalize (back);
		// vr_kdt_spawn_grunt = TRUE;
		G->vr_kdt_spawn_grunt = G->TRUE_;
		// entity c = VR_KdTrig_TestSpawn(pl, tm.origin + back * 128);
		c = qc::VR_KdTrig_TestSpawn (Ent (pl), E (tm)->origin + (back * 128.0f)).ofs ();
		// vr_kdt_spawn_grunt = FALSE;
		G->vr_kdt_spawn_grunt = G->cVR_OffHand;
		// self.vr_kdt_trial_body = c;
		game::self ().set (&qfields::vr_kdt_trial_body, Ent (c));
		// pl.flags = pl.flags | FL_NOTARGET; // (the target stands where it is: its push is the strike's alone)
		Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// self.vr_kdt_trial_phase = 10;
		game::self ().set (&qfields::vr_kdt_trial_phase, 10.0f);
		// self.nextthink = time + 0.5;
		game::self ().set (&qfields::nextthink, G->time + 0.5f);
		// return;
		return;
	}
	// if(self.vr_kdt_trial_mode == VR_KDT_TRIAL_THROWN && self.vr_kdt_trial_phase == 10) // (its AI begun: killed)
	t0 = E (G->self)->vr_kdt_trial_mode == G->VR_GRAB_GRENADE_POUCH_;
	if (QI (t0))
	{
		t1 = E (G->self)->vr_kdt_trial_phase == 10.0f;
	}
	if (t0 && t1)
	{
		// T_Damage(self.vr_kdt_trial_body, pl, pl, self.vr_kdt_trial_body.health + 1);
		qc::T_Damage (Ent (QI (E (G->self)->vr_kdt_trial_body.bits ())),
		              Ent (pl),
		              Ent (pl),
		              E (E (G->self)->vr_kdt_trial_body)->health + 1.0f);
		// self.vr_kdt_trial_from_x = time + 4; // (until then the corpse may still be dying)
		QSETF (G->self, fld::vr_kdt_trial_from_x, 424411, G->time + 4.0f);
		// self.vr_kdt_trial_phase = 1;
		game::self ().set (&qfields::vr_kdt_trial_phase, 1.0f);
		// self.nextthink = time + 0.5;
		game::self ().set (&qfields::nextthink, G->time + 0.5f);
		// return;
		return;
	}
	// if(self.vr_kdt_trial_mode == VR_KDT_TRIAL_THROWN && self.vr_kdt_trial_phase == 1)
	t0 = E (G->self)->vr_kdt_trial_mode == G->VR_GRAB_GRENADE_POUCH_;
	if (QI (t0))
	{
		t1 = E (G->self)->vr_kdt_trial_phase == 1.0f;
	}
	if (t0 && t1)
	{
		// if(!isragdoll(self.vr_kdt_trial_body) && time < self.vr_kdt_trial_from_x) // (its death's frames first)
		t0 = !bi::isragdoll (E (G->self)->vr_kdt_trial_body);
		if (QI (t0))
		{
			t1 = G->time < E (G->self)->vr_kdt_trial_from.x;
		}
		if (t0 && t1)
		{
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			// return;
			return;
		}
		// tm.vr_kdt_fired = 0;
		Ent (tm).set (&qfields::vr_kdt_fired, 0.0f);
		// tm.vr_kdt_bump = 0;
		Ent (tm).set (&qfields::vr_kdt_bump, 0.0f);
		// self.vr_kdt_trial_from = tm.origin;
		QSETV3 (G->self, fld::vr_kdt_trial_from_x, 424443, E (tm)->origin);
		// if(!isragdoll(self.vr_kdt_trial_body) || !VR_KdTrig_TestFling(self.vr_kdt_trial_body, tm, 44))
		t0 = !bi::isragdoll (E (G->self)->vr_kdt_trial_body);
		if (!QI (t0))
		{
			t1 = !qc::VR_KdTrig_TestFling (Ent (QI (E (G->self)->vr_kdt_trial_body.bits ())), Ent (tm), 44.0f);
		}
		if (t0 || t1)
		{
			// dprint("kdtrig trial: thrown: no corpse ragdoll to fling\n");
			bi::dprint (qstr::kdtrig_trial_thrown_no_corpse_ragdoll);
		}
		// self.vr_kdt_trial_phase = 2;
		game::self ().set (&qfields::vr_kdt_trial_phase, 2.0f);
		// self.nextthink = time + (cvar_hget(cvarh_vr_kdtrig_test_wait) > 0 ? cvar_hget(cvarh_vr_kdtrig_test_wait) : 1.2);
		t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait) > 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait);
			ternary = t0;
		}
		else
		{
			ternary = 1.20000005f;
		}
		game::self ().set (&qfields::nextthink, G->time + ternary);
		// return;
		return;
	}
	// if(self.vr_kdt_trial_mode == VR_KDT_TRIAL_THROWN)
	if (E (G->self)->vr_kdt_trial_mode == G->VR_GRAB_GRENADE_POUCH_)
	{
		// vector now = isragdoll(tm) ? ragdollpoint(tm, 0, '0 0 0', TRUE) : tm.origin; // (down: its pelvis)
		t0 = bi::isragdoll (Ent (tm)) != 0.0f;
		if (QI (t0))
		{
			v0 = bi::ragdollpoint (Ent (tm), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), G->TRUE_);
			ternary_77512 = v0;
		}
		else
		{
			ternary_77512 = E (tm)->origin;
		}
		now = ternary_77512;
		// vector moved = now - self.vr_kdt_trial_from;
		moved = now - E (G->self)->vr_kdt_trial_from;
		// moved_z = 0;
		moved.z = 0.0f;
		// string what = tm.vr_kdt_bump == 2 ? "down" : tm.vr_kdt_bump == 1 ? "staggers" : "stands";
		if (E (tm)->vr_kdt_bump == 2.0f)
		{
			ternary_77519 = qstr::down.id ();
		}
		else
		{
			if (E (tm)->vr_kdt_bump == 1.0f)
			{
				ternary_77520 = qstr::staggers.id ();
			}
			else
			{
				ternary_77520 = qstr::stands.id ();
			}
			ternary_77519 = ternary_77520;
		}
		what = ternary_77519;
		// dprint(sprintf("kdtrig trial: thrown at %.0f u/s on %s: %s, pushed %.0f units\n", cvar_hget(cvarh_vr_kdtrig_test_speed),
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_speed);
		// tm.classname, what, vlen(moved)));
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qbi::vlen (moved);
		bi::dprint (bi::sprintf (qstr::kdtrig_trial_thrown_at_0f_u, t0, E (tm)->classname.bits (), what, F (OFS_RETURN)));
		// vr_kdt_trial_push = vr_kdt_trial_push + vlen(moved);
		G->vr_kdt_trial_push = G->vr_kdt_trial_push + qbi::vlen (moved);
		// vr_kdt_trial_downs = vr_kdt_trial_downs + (tm.vr_kdt_bump == 2);
		G->vr_kdt_trial_downs = G->vr_kdt_trial_downs + (E (tm)->vr_kdt_bump == 2.0f);
		// vr_kdt_trial_staggers = vr_kdt_trial_staggers + (tm.vr_kdt_bump == 1);
		G->vr_kdt_trial_staggers = G->vr_kdt_trial_staggers + (E (tm)->vr_kdt_bump == 1.0f);
		// VR_KdTrig_TestClear();
		qc::VR_KdTrig_TestClear ();
		// self.vr_kdt_trial_left = self.vr_kdt_trial_left - 1;
		game::self ().set (&qfields::vr_kdt_trial_left, E (G->self)->vr_kdt_trial_left - 1.0f);
		// if(self.vr_kdt_trial_left > 0)
		if (E (G->self)->vr_kdt_trial_left > 0.0f)
		{
			// self.vr_kdt_trial_phase = 0;
			game::self ().set (&qfields::vr_kdt_trial_phase, 0.0f);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			// return;
			return;
		}
		// float tn = max(1, cvar_hget(cvarh_vr_kdtrig_test_n));
		tn = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_test_n));
		// cvar_hget(cvarh_vr_kdtrig_test_speed), vr_kdt_trial_downs, vr_kdt_trial_staggers,
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_speed);
		// tn - vr_kdt_trial_downs - vr_kdt_trial_staggers, tn, vr_kdt_trial_push / tn));
		bi::dprint (bi::sprintf (qstr::kdtrig_test_thrown_0f_u_s,
		                         F (OFS_RETURN),
		                         G->vr_kdt_trial_downs,
		                         G->vr_kdt_trial_staggers,
		                         (tn - G->vr_kdt_trial_downs) - G->vr_kdt_trial_staggers,
		                         tn,
		                         G->vr_kdt_trial_push / tn));
		// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
		t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (pl).set (&qfields::flags, t0);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(self.vr_kdt_trial_phase == 0)
	if (E (G->self)->vr_kdt_trial_phase == 0.0f)
	{
		// self.vr_kdt_trial_mon = VR_KdTrig_TestSpawn(pl, at);
		I (OFS_RETURN) = qc::VR_KdTrig_TestSpawn (Ent (pl), at).ofs ();
		game::self ().set (&qfields::vr_kdt_trial_mon, Ent (I (OFS_RETURN)));
		// self.vr_kdt_trial_phase = 1;
		game::self ().set (&qfields::vr_kdt_trial_phase, 1.0f);
		// self.nextthink = time + 0.6;
		game::self ().set (&qfields::nextthink, G->time + 0.600000024f);
		// return;
		return;
	}
	// entity m = self.vr_kdt_trial_mon;
	m = E (G->self)->vr_kdt_trial_mon.ofs ();
	// if(self.vr_kdt_trial_phase == 1)
	if (E (G->self)->vr_kdt_trial_phase == 1.0f)
	{
		// m.vr_kdt_fired = 0;
		Ent (m).set (&qfields::vr_kdt_fired, 0.0f);
		// VR_KdTrig_TestHit(pl, m, self.vr_kdt_trial_mode);
		qc::VR_KdTrig_TestHit (Ent (pl), Ent (m), E (G->self)->vr_kdt_trial_mode);
		// self.vr_kdt_trial_phase = 2;
		game::self ().set (&qfields::vr_kdt_trial_phase, 2.0f);
		// self.nextthink = time + (cvar_hget(cvarh_vr_kdtrig_test_wait) > 0 ? cvar_hget(cvarh_vr_kdtrig_test_wait) : 0.2);
		t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait) > 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait);
			ternary_77523 = t0;
		}
		else
		{
			ternary_77523 = 0.200000003f;
		}
		game::self ().set (&qfields::nextthink, G->time + ternary_77523);
		// return;
		return;
	}
	// float k = m.vr_kdt_fired;
	k = E (m)->vr_kdt_fired;
	// k ? vr_kdt_name[k - 1] : "stands", m.vr_knockdown == 1 ? (m.vr_kd_stagger ? ", staggering" : ", down") :
	if (k != 0.0f)
	{
		t0 = (qc::ArrayGet_vr_kdt_name (k - 1.0f), F (OFS_RETURN));
		ternary_77525 = QI (t0);
	}
	else
	{
		ternary_77525 = qstr::stands.id ();
	}
	if (E (m)->vr_knockdown == 1.0f)
	{
		if (E (m)->vr_kd_stagger != 0.0f)
		{
			ternary_77526 = qstr::staggering.id ();
		}
		else
		{
			ternary_77526 = qstr::down_2.id ();
		}
		ternary_77527 = ternary_77526;
		// m.vr_knockdown == 2 ? ", rising" : ""));
	}
	else
	{
		if (E (m)->vr_knockdown == 2.0f)
		{
			ternary_77528 = qstr::rising.id ();
		}
		else
		{
			ternary_77528 = qstr::empty.id ();
		}
		ternary_77527 = ternary_77528;
	}
	bi::dprint (bi::sprintf (qstr::kdtrig_trial_s_at_v_health,
	                         E (m)->classname.bits (),
	                         E (m)->origin,
	                         E (m)->health,
	                         ternary_77525,
	                         ternary_77527));
	// if(k)
	if (k != 0.0f)
	{
		// self.vr_kdt_trial_fired = self.vr_kdt_trial_fired + 1;
		game::self ().set (&qfields::vr_kdt_trial_fired, E (G->self)->vr_kdt_trial_fired + 1.0f);
		// vr_kdt_took[k - 1] = vr_kdt_took[k - 1] + 1;
		t0 = k - 1.0f;
		t1 = (qc::ArrayGet_vr_kdt_took (k - 1.0f), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_vr_kdt_took (t0, t1);
	}
	// VR_KdTrig_TestClear();
	qc::VR_KdTrig_TestClear ();
	// self.vr_kdt_trial_left = self.vr_kdt_trial_left - 1;
	game::self ().set (&qfields::vr_kdt_trial_left, E (G->self)->vr_kdt_trial_left - 1.0f);
	// if(self.vr_kdt_trial_left > 0)
	if (E (G->self)->vr_kdt_trial_left > 0.0f)
	{
		// self.vr_kdt_trial_phase = 0;
		game::self ().set (&qfields::vr_kdt_trial_phase, 0.0f);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// float n = max(1, cvar_hget(cvarh_vr_kdtrig_test_n));
	n = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_test_n));
	// vr_kdt_took[1], vr_kdt_took[2]));
	bi::dprint (bi::sprintf (qstr::kdtrig_test_g_of_g_ledge,
	                         E (G->self)->vr_kdt_trial_fired,
	                         n,
	                         G->vr_kdt_took[0],
	                         G->vr_kdt_took[1],
	                         G->vr_kdt_took[2]));
	// vr_kdt_took[6]));
	bi::dprint (bi::sprintf (qstr::shotgun_g_wounded_g_blow_g,
	                         G->vr_kdt_took[3],
	                         G->vr_kdt_took[4],
	                         G->vr_kdt_took[5],
	                         G->vr_kdt_took[6]));
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_kdtrig.qc:1669
void VR_KdTrig_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Frame);
	float t2 = F (86398); // (read before written on a path: the VM's slot)
	float want, bd, ad, j, t0;
	int pl, body, r, aim, t, dead, c, best;
	glm::vec3 at, ahead, v0, v1;
	// float want = cvar_hget(cvarh_vr_kdtrig_test);
	want = qbi::cvar_hget (G->cvarh_vr_kdtrig_test);
	// if(want < 1)
	if (want < 1.0f)
	{
		// return;
		return;
	}
	// cvar_set("vr_kdtrig_test", "0");
	bi::cvar_set (qstr::vr_kdtrig_test, qstr::n0);
	// if(!vr_kdt_ready)
	if (!QI (G->vr_kdt_ready))
	{
		// VR_KdTrig_Init();
		qc::VR_KdTrig_Init ();
	}
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!pl)
	if (!pl)
	{
		// return;
		return;
	}
	// vector at = '1 0 0' * cvar_hget(cvarh_vr_kdtrig_test_x) + '0 1 0' * cvar_hget(cvarh_vr_kdtrig_test_y) + '0 0 1' * cvar_hget(cvarh_vr_kdtrig_test_z);
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_x);
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_y);
	v0 = v0 + v1;
	v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_z);
	at = v0 + v1;
	// if(want == 20)
	if (want == 20.0f)
	{
		// VR_KdTrig_TestSpawn(pl, at);
		qc::VR_KdTrig_TestSpawn (Ent (pl), at);
		// return;
		return;
	}
	// if(want == 22) // (every monster gone: a clean slate between cases)
	if (want == 22.0f)
	{
		// VR_KdTrig_TestClear();
		qc::VR_KdTrig_TestClear ();
		// return;
		return;
	}
	// if(want == 21)
	if (want == 21.0f)
	{
		// vector ahead = VRForwardOf('0 1 0' * pl.v_viewangle_y);
		ahead = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->v_viewangle.y);
		// ahead_z = 0;
		ahead.z = 0.0f;
		// VR_KdTrig_TestSpawn(pl, pl.origin + normalize(ahead) * 160);
		v0 = E (pl)->origin;
		v1 = qbi::normalize (ahead) * 160.0f;
		qc::VR_KdTrig_TestSpawn (Ent (pl), v0 + v1);
		// return;
		return;
	}
	// if(want == 12)
	if (want == 12.0f)
	{
		// entity body = world;
		body = G->world.ofs ();
		// float bd = 100000;
		bd = 100000.0f;
		// for(entity r = nextent(world); r; r = nextent(r))
		r = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!r)
				break;
			// if(isragdoll(r) && vlen(r.origin - pl.origin) < bd)
			t0 = bi::isragdoll (Ent (r));
			t2 = t0 != 0.0f;
			if (QI (t2))
			{
				t2 = qbi::vlen (E (r)->origin - E (pl)->origin) < bd;
			}
			if (t0 && t2)
			{
				// bd = vlen(r.origin - pl.origin);
				bd = qbi::vlen (E (r)->origin - E (pl)->origin);
				// body = r;
				body = r;
			}
			// }
			r = bi::nextent (Ent (r)).ofs ();
		}
		// entity aim = world;
		aim = G->world.ofs ();
		// float ad = 100000;
		ad = 100000.0f;
		// for(entity t = nextent(world); t; t = nextent(t))
		t = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// if(t != body && (t.flags & FL_MONSTER) && t.health > 0 && !t.vr_knockdown && vlen(t.origin - body.origin) < ad)
			t0 = t != body;
			if (QI (t0))
			{
				t2 = (float)((int)E (t)->flags & (int)G->FL_MONSTER_);
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = E (t)->health > 0.0f;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = !E (t)->vr_knockdown;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = qbi::vlen (E (t)->origin - E (body)->origin) < ad;
			}
			if (t0 && t2)
			{
				// ad = vlen(t.origin - body.origin);
				ad = qbi::vlen (E (t)->origin - E (body)->origin);
				// aim = t;
				aim = t;
			}
			// }
			t = bi::nextent (Ent (t)).ofs ();
		}
		// if(!body || !aim)
		if (QCPP_ENOT (body) || QCPP_ENOT (aim))
		{
			// dprint("kdtrig test: no ragdoll, or no live monster to fling it at\n");
			bi::dprint (qstr::kdtrig_test_no_ragdoll_or_no);
			// return;
			return;
		}
		// VR_KdTrig_TestFling(body, aim, 12);
		qc::VR_KdTrig_TestFling (Ent (body), Ent (aim), 12.0f);
		// return;
		return;
	}
	// if(want == 13)
	if (want == 13.0f)
	{
		// entity dead = VR_KdTrig_TestTarget(pl);
		dead = qc::VR_KdTrig_TestTarget (Ent (pl)).ofs ();
		// if(dead)
		if (dead)
		{
			// dprint(sprintf("kdtrig test 13: %s killed\n", dead.classname));
			bi::dprint (bi::sprintf (qstr::kdtrig_test_13_s_killed_nl, E (dead)->classname.bits ()));
			// T_Damage(dead, pl, pl, dead.health + 1);
			qc::T_Damage (Ent (dead), Ent (pl), Ent (pl), E (dead)->health + 1.0f);
		}
		// return;
		return;
	}
	// if(want > 30)
	if (want > 30.0f)
	{
		// VR_KdTrig_TestClear();
		qc::VR_KdTrig_TestClear ();
		// for(j = 0; j < VR_KDT_COUNT; j = j + 1)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < G->AID_PLASMA_))
				break;
			// vr_kdt_took[j] = 0;
			qc::ArraySet_vr_kdt_took (j, 0.0f);
			// }
			j = j + 1.0f;
		}
		// vr_kdt_trial_push = 0;
		G->vr_kdt_trial_push = 0.0f;
		// vr_kdt_trial_downs = 0;
		G->vr_kdt_trial_downs = 0.0f;
		// vr_kdt_trial_staggers = 0;
		G->vr_kdt_trial_staggers = 0.0f;
		// entity c = spawn();
		c = bi::spawn ().ofs ();
		// c.classname = "vr_kdtrig_trials";
		Ent (c).set (&qfields::classname, qstr::vr_kdtrig_trials);
		// c.vr_kdt_trial_mode = want - 30;
		Ent (c).set (&qfields::vr_kdt_trial_mode, want - 30.0f);
		// c.vr_kdt_trial_left = max(1, cvar_hget(cvarh_vr_kdtrig_test_n));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_n);
		F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
		Ent (c).set (&qfields::vr_kdt_trial_left, F (OFS_RETURN));
		// c.think = VR_KdTrig_TrialThink;
		Ent (c).set (&qfields::think, G->VR_KdTrig_TrialThink);
		// c.nextthink = time + 0.05;
		Ent (c).set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// entity best = VR_KdTrig_TestTarget(pl);
	best = qc::VR_KdTrig_TestTarget (Ent (pl)).ofs ();
	// if(!best)
	if (!best)
	{
		// dprint("kdtrig test: no live monster\n");
		bi::dprint (qstr::kdtrig_test_no_live_monster_nl);
		// return;
		return;
	}
	// dprint(sprintf("kdtrig test %g: %s %.0f units off\n", want, best.classname, vlen(best.origin - pl.origin)));
	bi::dprint (bi::sprintf (qstr::kdtrig_test_g_s_0f_units,
	                         want,
	                         E (best)->classname.bits (),
	                         qbi::vlen (E (best)->origin - E (pl)->origin)));
	// VR_KdTrig_TestHit(pl, best, want);
	qc::VR_KdTrig_TestHit (Ent (pl), Ent (best), want);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_kdt_name ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_name (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_kdt_on_h ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_on_h (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_kdt_chance_h ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_chance_h (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_kdt_min_h ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_min_h (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_kdt_push_h ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_push_h (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_kdt_edge ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_edge (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_kdt_throw ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_throw (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_kdt_min_h ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_min_h (F (OFS_PARM0));
}
void ArrayGet_vr_kdt_edge ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_edge (F (OFS_PARM0));
}
void ArrayGet_vr_kdt_throw ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_throw (F (OFS_PARM0));
}
void ArrayGet_vr_kdt_on_h ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_on_h (F (OFS_PARM0));
}
void ArrayGet_vr_kdt_chance_h ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_chance_h (F (OFS_PARM0));
}
void ArrayGet_vr_kdt_name ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_name (F (OFS_PARM0));
}
void ArrayGet_vr_kdt_push_h ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_push_h (F (OFS_PARM0));
}
void ArrayGet_vr_kdt_took ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_kdt_took (F (OFS_PARM0));
}
void ArraySet_vr_kdt_took ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_kdt_took (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_KdTrig_Def ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_Def (F (OFS_PARM0),
	                   game::Str (I (OFS_PARM1)),
	                   F (OFS_PARM2),
	                   F (OFS_PARM3),
	                   F (OFS_PARM4),
	                   F (OFS_PARM5),
	                   F (OFS_PARM6),
	                   F (OFS_PARM7));
	QCPP_DONEG ();
}
void VR_AD_Splash ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Splash (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_KdTrig_Init ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_Init ();
	QCPP_DONEG ();
}
void VR_KdTrig_Behind ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_Behind (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_KdTrig_Blunt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Blunt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_KdTrig_Match ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Match (F (OFS_PARM0),
	                                      Ent (I (OFS_PARM1)),
	                                      Ent (I (OFS_PARM2)),
	                                      Ent (I (OFS_PARM3)),
	                                      F (OFS_PARM4),
	                                      QV (OFS_PARM5));
}
void VR_KdTrig_Resist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Resist (Ent (I (OFS_PARM0)));
}
void VR_KdTrig_Can ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Can (Ent (I (OFS_PARM0)));
}
void VR_KdTrig_Down ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Down (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Parry_Ragdoll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_Ragdoll (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_KdTrig_Hit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_KdTrig_Class ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Class (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_KdTrig_Stagger ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_Stagger (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_KdTrig_Stands ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_Stands (F (OFS_PARM0), Ent (I (OFS_PARM1)), game::Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_KdTrig_WhyNot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KdTrig_WhyNot (Ent (I (OFS_PARM0))).id ();
}
void VR_KdTrig_Bump ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_Bump (F (OFS_PARM0),
	                                     Ent (I (OFS_PARM1)),
	                                     Ent (I (OFS_PARM2)),
	                                     F (OFS_PARM3),
	                                     QV (OFS_PARM4),
	                                     F (OFS_PARM5),
	                                     game::Str (I (OFS_PARM6)));
}
void VR_KdTrig_BodyHit ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_BodyHit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_RagKnock_Stance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RagKnock_Stance (Ent (I (OFS_PARM0)));
}
void VR_KdTrig_ChargeStrict ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_ChargeStrict ();
}
void VR_KdTrig_ChargeStand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_ChargeStand (Ent (I (OFS_PARM0)));
}
void VR_KdTrig_ChargePose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_ChargePose (game::self (), QV (OFS_PARM0));
}
void VR_KdTrig_ChargeSample ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_ChargeSample (game::self ());
	QCPP_DONEG ();
}
void VR_KdTrig_BoxGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_BoxGap (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_KdTrig_ChargeFind ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KdTrig_ChargeFind (game::self (), QV (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_KdTrig_SlideCharge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_SlideCharge ();
}
void VR_KdTrig_Tackle ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_Tackle ();
	QCPP_DONEG ();
}
void VR_KdTrig_ChargeStamina ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_ChargeStamina (game::self ());
	QCPP_DONEG ();
}
void VR_KdTrig_ChargeHit ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_ChargeHit (Ent (I (OFS_PARM0)),
	                         QV (OFS_PARM1),
	                         F (OFS_PARM2),
	                         F (OFS_PARM3),
	                         game::Str (I (OFS_PARM4)),
	                         F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_KdTrig_TestTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KdTrig_TestTarget (Ent (I (OFS_PARM0))).ofs ();
}
void VR_KdTrig_TestSpawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KdTrig_TestSpawn (Ent (I (OFS_PARM0)), QV (OFS_PARM1)).ofs ();
}
void VR_KdTrig_TestHit ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_TestHit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_KdTrig_TestClear ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_TestClear ();
	QCPP_DONEG ();
}
void VR_KdTrig_TestFling ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KdTrig_TestFling (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_KdTrig_TrialThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_TrialThink ();
	QCPP_DONEG ();
}
void VR_KdTrig_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_KdTrig_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
