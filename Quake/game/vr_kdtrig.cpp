// vr_kdtrig.cpp -- the game code of QuakeC's vr_kdtrig.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
#include "vr_radiuslist.h"
#include "console.h"
#include "vr_dmgflags.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int vr_kdt_name = 23204;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int vr_kdt_trial_from_x = 2933;
} // namespace fld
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


// vr_kdtrig.qc:68
void VR_KdTrig_Def (float i, game::Str xName, float xOnH, float xChanceH, float xMinH, float xPushH, float xEdge, float xThrow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Def);
	game::ref (G->vr_kdt_name, i) = xName.id ();
	game::ref (G->vr_kdt_on_h, i) = xOnH;
	game::ref (G->vr_kdt_chance_h, i) = xChanceH;
	game::ref (G->vr_kdt_min_h, i) = xMinH;
	game::ref (G->vr_kdt_push_h, i) = xPushH;
	game::ref (G->vr_kdt_edge, i) = xEdge;
	game::ref (G->vr_kdt_throw, i) = xThrow;
}

// vr_kdtrig.qc:80
void VR_AD_Splash (float xSplash)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Splash);
	G->vr_ad_splash = xSplash;
}

// vr_kdtrig.qc:86
void VR_KdTrig_Init ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Init);
	qc::VR_KdTrig_Def (0.0f,
	                   qstr::ledge,
	                   G->cvarh_vr_kdtrig_ledge_on,
	                   G->cvarh_vr_kdtrig_ledge,
	                   G->cvarh_vr_kdtrig_ledge_min,
	                   G->cvarh_vr_kdtrig_ledge_push,
	                   1.0f,
	                   16.0f);
	qc::VR_KdTrig_Def (1.0f,
	                   qstr::stairs,
	                   G->cvarh_vr_kdtrig_stairs_on,
	                   G->cvarh_vr_kdtrig_stairs,
	                   G->cvarh_vr_kdtrig_stairs_min,
	                   G->cvarh_vr_kdtrig_stairs_push,
	                   1.0f,
	                   16.0f);
	qc::VR_KdTrig_Def (2.0f,
	                   qstr::slope,
	                   G->cvarh_vr_kdtrig_slope_on,
	                   G->cvarh_vr_kdtrig_slope,
	                   G->cvarh_vr_kdtrig_slope_min,
	                   G->cvarh_vr_kdtrig_slope_push,
	                   0.0f,
	                   16.0f);
	qc::VR_KdTrig_Def (3.0f,
	                   qstr::shotgun,
	                   G->cvarh_vr_kdtrig_shotgun_on,
	                   G->cvarh_vr_kdtrig_shotgun,
	                   0.0f,
	                   G->cvarh_vr_kdtrig_shotgun_push,
	                   0.0f,
	                   16.0f);
	qc::VR_KdTrig_Def (4.0f,
	                   qstr::wounded,
	                   G->cvarh_vr_kdtrig_wounded_on,
	                   G->cvarh_vr_kdtrig_wounded,
	                   G->cvarh_vr_kdtrig_wounded_min,
	                   G->cvarh_vr_kdtrig_wounded_push,
	                   0.0f,
	                   16.0f);
	qc::VR_KdTrig_Def (5.0f,
	                   qstr::blow,
	                   G->cvarh_vr_kdtrig_blow_on,
	                   G->cvarh_vr_kdtrig_blow,
	                   G->cvarh_vr_kdtrig_blow_min,
	                   G->cvarh_vr_kdtrig_blow_push,
	                   0.0f,
	                   16.0f);
	qc::VR_KdTrig_Def (6.0f,
	                   qstr::blast,
	                   G->cvarh_vr_kdtrig_blast_on,
	                   G->cvarh_vr_kdtrig_blast,
	                   G->cvarh_vr_kdtrig_blast_min,
	                   G->cvarh_vr_kdtrig_blast_push,
	                   0.0f,
	                   48.0f);
	qc::VR_KdTrig_Def (7.0f,
	                   qstr::thrown,
	                   G->cvarh_vr_kdtrig_thrown_on,
	                   G->cvarh_vr_kdtrig_thrown,
	                   0.0f,
	                   G->cvarh_vr_kdtrig_thrown_push,
	                   0.0f,
	                   32.0f);
	qc::VR_KdTrig_Def (qk::FL_CLIENT,
	                   qstr::tackle,
	                   G->cvarh_vr_kdtrig_tackle,
	                   G->cvarh_vr_kdtrig_tackle,
	                   0.0f,
	                   G->cvarh_vr_kdtrig_tackle_push,
	                   0.0f,
	                   32.0f);
	G->vr_kdt_ready = 1.0f;
}

// vr_kdtrig.qc:112
void VR_KdTrig_Behind (Ent e, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Behind);
	G->vr_kdt_steps = 0.0f;
	G->vr_kdt_first = 0.0f;
	G->vr_kdt_fall = 0.0f;
	G->vr_kdt_ledge = 0.0f;
	G->vr_kdt_past = 0.0f;
	float half = qbi::max_ (E (e)->maxs.x, E (e)->maxs.y);
	float reach = half + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_look));
	float height = qbi::max_ (24.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_ledge_drop));
	glm::vec3 start = E (e)->origin + glm::vec3 (0.0f, 0.0f, 1.0f);
	bi::tracebox (start, E (e)->mins, E (e)->maxs, start + (dir * reach), 1.0f, e);
	if (G->trace_startsolid != 0.0f)
	{
		return;
	}
	float clear = G->trace_fraction * reach;
	if (clear < half)
	{
		return;
	}
	float feet = E (e)->origin.z + E (e)->mins.z;
	float ground = feet;
	float lowest = feet;
	float d = 0.0f;
	while (frame.turn () && (d < reach))
	{
		d = qbi::min_ (reach, d + 8.0f);
		glm::vec3 p = E (e)->origin + (dir * d);
		// (a step's height over the last ground: no step up past it)
		p.z = ground + 18.0f;
		bi::traceline (p, p - (glm::vec3 (0.0f, 0.0f, 1.0f) * (18.0f + height)), 1.0f, e);
		if (G->trace_startsolid != 0.0f)
		{
			// (a wall or a step up)
			return;
		}
		if (G->trace_fraction == 1.0f)
		{
			glm::vec3 q = p + (dir * half);
			q.z = (ground - E (e)->mins.z) + 1.0f;
			bi::tracebox (q, E (e)->mins, E (e)->maxs, q - (glm::vec3 (0.0f, 0.0f, 1.0f) * height), 1.0f, e);
			if ((!G->trace_startsolid) && (G->trace_fraction == 1.0f))
			{
				G->vr_kdt_ledge = 1.0f;
				G->vr_kdt_past = d + half;
				G->vr_kdt_fall = feet - (ground - height);
			}
			return;
		}
		float step = ground - G->trace_endpos.z;
		if (step >= 6.0f)
		{
			if (!QI (G->vr_kdt_steps))
			{
				G->vr_kdt_first = d;
				G->vr_kdt_past = d + half;
			}
			G->vr_kdt_steps = G->vr_kdt_steps + 1.0f;
		}
		ground = G->trace_endpos.z;
		lowest = qbi::min_ (lowest, ground);
		G->vr_kdt_fall = feet - lowest;
	}
}

// vr_kdtrig.qc:182
float VR_KdTrig_Blunt (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Blunt);
	float r, ternary;
	if (G->vr_melee_blunt && (inflictor == attacker))
	{
		r = 1.0f;
		return r;
	}
	if (inflictor == attacker && ((G->vr_kdt_test_weapon > 0.0f) || (G->hit_hand < 0.0f)))
	{
		if (G->vr_kdt_test_weapon > 0.0f)
		{
			ternary = G->vr_kdt_test_weapon - 1.0f;
		}
		else
		{
			float ternary_77504 = G->vr_mdmg_core > 0.0f ? G->vr_mdmg_hand : qk::cVR_MainHand;
			ternary = (E (attacker)->weapon * (ternary_77504 != 0.0f)) + (E (attacker)->weapon2 * (ternary_77504 == 0.0f));
		}
		float w = ternary;
		// r = (w != WID_AXE && w != WID_SUPERAXE && w != WID_SWORD && w != WID_CHAINSAW);
		r = (w != WID_AXE) && (w != 18.0f) && (w != WID_SWORD) && (w != WID_CHAINSAW);
		return r;
	}
	r = qc::VR_Hit_Class (inflictor, attacker) != qk::QVR_HITCLASS_BLADE;
	return r;
}

// vr_kdtrig.qc:203
float VR_KdTrig_Match (float i, Ent e, Ent inflictor, Ent attacker, float xDamage, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Match);
	float t4;
	G->vr_kdt_way = dir;
	float least = game::at (G->vr_kdt_min_h, i) != 0.0f
	                  ? qbi::max_ (1.0f, qbi::cvar_hget (game::at (G->vr_kdt_min_h, i)) * G->vr_kdt_resist)
	                  : 1.0f;
	// (stronger hits, up to half again)
	G->vr_kdt_weight = qbi::min_ (1.5f, qbi::max_ (1.0f, xDamage / least));
	if (game::at (G->vr_kdt_min_h, i) && (xDamage < least))
	{
		return 0.0f;
	}
	float half = qbi::max_ (E (e)->maxs.x, E (e)->maxs.y);
	// ledge
	if (i == 0.0f)
	{
		return G->vr_kdt_ledge;
	}
	// stairs
	if (i == 1.0f)
	{
		return float ((!G->vr_kdt_ledge) && (G->vr_kdt_steps >= 2.0f)) && (G->vr_kdt_fall >= 24.0f) &&
		       (G->vr_kdt_first <= (half + 16.0f));
	}
	// slope
	if (i == 2.0f)
	{
		bi::traceline (E (e)->origin, E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (e)->mins.z - 16.0f)), 1.0f, e);
		if ((G->trace_fraction == 1.0f) ||
		    (G->trace_plane_normal.z >=
		     qbi::cos (qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_slope_angle)) * 0.0174532998f)))
		{
			return 0.0f;
		}
		glm::vec3 down = G->trace_plane_normal;
		down.z = 0.0f;
		down = qbi::normalize (down);
		if (qdot (down, dir) < 0.5f)
		{
			return 0.0f;
		}
		G->vr_kdt_way = qbi::normalize (dir + down);
		return 1.0f;
	}
	// shotgun
	if (i == 3.0f)
	{
		if (!((inflictor == attacker) && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) &&
		      (qc::VR_Hit_Pellets () > 0.0f)))
		{
			return 0.0f;
		}
		float hand = G->hit_hand >= 0.0f ? G->hit_hand : qk::cVR_MainHand;
		float w = G->vr_kdt_test_weapon > 0.0f
		              ? G->vr_kdt_test_weapon - 1.0f
		              : (E (attacker)->weapon * (hand != qk::cVR_OffHand)) +
		                    (E (attacker)->weapon2 * (hand == qk::cVR_OffHand));
		t4 = (w != WID_SHOTGUN) && (w != WID_GRUNTGUN);
		float t7 = w != WID_SUPER_SHOTGUN;
		if (t4 && t7)
		{
			return 0.0f;
		}
		float range = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_shotgun_range));
		float dist = G->vr_kdt_test_dist > 0.0f
		                 ? G->vr_kdt_test_dist
		                 : qbi::vlen (G->vr_hr_at - (E (attacker)->origin + E (attacker)->view_ofs));
		float ref = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_shotgun_pellets));
		t4 = dist > range;
		if (!QI (t4))
		{
			t7 = qc::VR_Hit_Pellets () * 2.0f;
			t7 = t7 < ref;
		}
		if (t4 || t7)
		{
			return 0.0f;
		}
		G->vr_kdt_weight = (qc::VR_Hit_Pellets () / ref) * (1.0f - ((0.5f * dist) / range));
		return 1.0f;
	}
	// wounded
	if (i == 4.0f)
	{
		float full = E (e)->max_health > 0.0f ? E (e)->max_health : E (e)->health;
		float below = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_wounded_health));
		float share = full > 0.0f ? E (e)->health / full : 1.0f;
		if (share >= below)
		{
			return 0.0f;
		}
		G->vr_kdt_weight = 0.5f + (0.5f * (1.0f - (share / below)));
		return 1.0f;
	}
	// blow
	if (i == 5.0f)
	{
		if (!(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) ||
		    !((G->hit_kind == qk::QVR_HITKIND_MELEE) || (inflictor != attacker && E (inflictor)->vr_fling_hit == G->time)))
		{
			return 0.0f;
		}
		t4 = qbi::min_ (2.0f, xDamage / least);
		G->vr_kdt_weight = t4 * (qc::VR_KdTrig_Blunt (inflictor, attacker) != 0.0f
		                             ? 1.0f
		                             : qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_blow_blade)));
		return 1.0f;
	}
	// blast
	if (i == 6.0f)
	{
		if ((G->hit_kind != qk::QVR_HITKIND_SPLASH) && (!G->vr_ad_splash))
		{
			return 0.0f;
		}
		glm::vec3 centre = E (inflictor)->solid == qk::SOLID_BSP ? (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f
		                                                         : E (inflictor)->origin;
		glm::vec3 away = ((E (e)->absmin + E (e)->absmax) * 0.5f) - centre;
		float dist_77536 = qbi::vlen (away);
		float range_77537 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_blast_range));
		if (dist_77536 > range_77537)
		{
			return 0.0f;
		}
		away.z = 0.0f;
		if (qbi::vlen (away) > 1.0f)
		{
			G->vr_kdt_way = qbi::normalize (away);
		}
		G->vr_kdt_weight = qbi::min_ (2.0f, xDamage / least) * (1.0f - ((0.5f * dist_77536) / range_77537));
		return 1.0f;
	}
	return 0.0f;
}

// vr_kdtrig.qc:311
float VR_KdTrig_Resist (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Resist);
	float own = bi::monstergroupget (e, qk::MGP_RESIST);
	if (own > 0.0f)
	{
		return own;
	}
	float volume = qbi::max_ (1.0f, (E (e)->size.x * E (e)->size.y) * E (e)->size.z) / 65536.0f;
	return qbi::max_ (0.25f,
	                  bi::pow (qbi::max_ (1.0f, volume), qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_resist_size))));
}

// vr_kdtrig.qc:323
float VR_KdTrig_Can (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Can);
	// e.vr_knockdown || e.vr_corpse || e.vr_corpse_dying || !e.vr_kd_chance_h || (e.flags & (FL_FLY | FL_SWIM)) ||
	float t0 = (!qbi::cvar_hget (G->cvarh_vr_kdtrig) || !qbi::cvar_hget (G->cvarh_vr_knockdown) ||
	            !(float)((int)E (e)->flags & (int)qk::FL_MONSTER)) ||
	           E (e)->health <= 0.0f || E (e)->vr_knockdown || E (e)->vr_corpse;
	float t1 = E (e)->vr_corpse_dying;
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
		t1 = E (e)->solid == qk::SOLID_BSP;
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
		t1 = qc::VR_IsDummy (e);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	float full = E (e)->max_health > 0.0f ? E (e)->max_health : E (e)->health;
	t0 = full < qk::VR_HST_BOSS;
	if (QI (t0))
	{
		bi::monstergroupget (e, qk::MGP_KDTRIG);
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
	float ternary, ternary_77509;
	G->vr_kd_room_dead_only = 1.0f;
	float room = qc::VR_Knockdown_MakeRoom (e);
	G->vr_kd_room_dead_only = 0.0f;
	if (!QI (room))
	{
		return 0.0f;
	}
	glm::vec3 wasVel = E (e)->velocity;
	if (G->vr_kdt_launch > 0.0f)
	{
		e.set (&qfields::velocity,
		       (G->vr_kdt_way * G->vr_kdt_launch) + (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::max_ (E (e)->velocity.z, 60.0f)));
	}
	if (!QI (qc::VR_Knockdown_Start (e)))
	{
		e.set (&qfields::velocity, wasVel);
		return 0.0f;
	}
	float edge = game::at (G->vr_kdt_edge, i) && (G->vr_kdt_past > 0.0f);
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
			float t0 = game::at (G->vr_kdt_throw, i) * xPush;
			ternary_77509 = 8.0f + t0;
		}
		ternary = ternary_77509;
	}
	float reach = ternary;
	bi::ragdollshovetopple (e, G->vr_kdt_way, xPush, edge, reach);
	e.set (&qfields::vr_kdt_next, E (e)->vr_kd_until + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_cooldown)));
	e.set (&qfields::vr_kdt_fired, i + 1.0f);
	e.set (&qfields::vr_kdt_fired_time, G->time);
	return 1.0f;
}

// vr_kdtrig.qc:385
float VR_Parry_Ragdoll (Ent m, Ent p, float xHold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Ragdoll);
	int ternary_77528;
	// m.health <= 0 || m.vr_knockdown || m.vr_corpse || !m.vr_kd_chance_h || (m.flags & (FL_FLY | FL_SWIM)) ||
	float t0 = !qbi::cvar_hget (G->cvarh_vr_parry_ragdoll) || !qbi::cvar_hget (G->cvarh_vr_knockdown) ||
	           !(float)((int)E (m)->flags & (int)qk::FL_MONSTER) || (E (m)->health <= 0.0f) || E (m)->vr_knockdown ||
	           E (m)->vr_corpse || !E (m)->vr_kd_chance_h || (float)((int)E (m)->flags & (int)3.0f);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_IsDummy (m);
	}
	if (t0 || F (OFS_RETURN) || !bi::monstergroupget (m, qk::MGP_KDTRIG) || !bi::canragdoll (m) ||
	    !bi::ragdollcanstagger (m))
	{
		return 0.0f;
	}
	if (!QI ((float)((int)E (m)->flags & (int)qk::FL_ONGROUND)))
	{
		bi::tracebox (E (m)->origin, E (m)->mins, E (m)->maxs, E (m)->origin - glm::vec3 (0.0f, 0.0f, 6.0f), 0.0f, m);
		if (((G->trace_fraction >= 1.0f) || G->trace_startsolid) || (G->trace_plane_normal.z < 0.699999988f))
		{
			return 0.0f;
		}
	}
	float full = E (m)->max_health > 0.0f ? E (m)->max_health : E (m)->health;
	if (full >= qk::VR_HST_BOSS)
	{
		return 0.0f;
	}
	if (!QI (G->vr_kdt_ready))
	{
		qc::VR_KdTrig_Init ();
	}
	glm::vec3 dir = E (m)->origin - E (p)->origin;
	if (qvne (G->vr_parry_way, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		dir = G->vr_parry_way;
	}
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (E (m)->angles);
		dir = G->v_forward * -1.0f;
	}
	G->vr_kdt_resist = 1.0f;
	int what = qstr::empty.id ();
	if (!QI (G->vr_parry_rag_nofall))
	{
		qc::VR_KdTrig_Behind (m, dir);
		if (qc::VR_KdTrig_Match (0.0f, m, p, p, 1000.0f, dir) != 0.0f)
		{
			what = qstr::a_ledge.id ();
		}
		else
		{
			if (qc::VR_KdTrig_Match (1.0f, m, p, p, 1000.0f, dir) != 0.0f)
			{
				what = qstr::stairs.id ();
			}
			else
			{
				if (qc::VR_KdTrig_Match (2.0f, m, p, p, 1000.0f, dir) != 0.0f)
				{
					what = qstr::a_slope.id ();
				}
			}
		}
	}
	float level = QCPP_SEQ (what, qstr::empty);
	glm::vec3 way = level != 0.0f ? dir : G->vr_kdt_way;
	G->vr_kd_room_dead_only = 1.0f;
	float room = qc::VR_Knockdown_MakeRoom (m);
	G->vr_kd_room_dead_only = 0.0f;
	if (!QI (room))
	{
		return 0.0f;
	}
	glm::vec3 wasVel = E (m)->velocity;
	float wasFlags = E (m)->flags;
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	m.set (&qfields::flags, (float)((int)E (m)->flags | (int)qk::FL_ONGROUND));
	if (!QI (qc::VR_Knockdown_Start (m)))
	{
		m.set (&qfields::velocity, wasVel);
		m.set (&qfields::flags, wasFlags);
		return 0.0f;
	}
	float push = level != 0.0f ? qk::VR_PARRY_RAG_PUSH : qk::VR_PARRY_RAG_SLOPE_PUSH;
	float balance = level != 0.0f ? 1.0f : qk::VR_PARRY_RAG_BALANCE + (qbi::random () * qk::VR_PARRY_RAG_SWAY);
	float reach = level != 0.0f ? qk::VR_PARRY_RAG_REACH : qk::VR_PARRY_RAG_SLOPE_REACH;
	// (a thrown body's or a charge's stagger: harder and farther, VR_KdTrig_Bump)
	if (G->vr_parry_rag_push_set > 0.0f)
	{
		push = qbi::max_ (push, G->vr_parry_rag_push_set);
		reach = qbi::max_ (reach, G->vr_parry_rag_reach_set);
	}
	if (!QI (bi::ragdollstagger (m, way, push, balance, reach, level != 0.0f ? xHold : 0.0f, level)))
	{
		// (its ragdoll made, no stagger: down, as a shove's)
		bi::ragdollshovetopple (m, way, push, 0.0f, reach);
		return 1.0f;
	}
	m.set (&qfields::vr_kd_stagger, 1.0f);
	m.set (&qfields::vr_kd_balance, balance);
	m.set (&qfields::vr_kd_dir, way);
	m.set (&qfields::vr_kd_parry, 1.0f);
	m.set (&qfields::nextthink, G->time + 0.0500000007f);
	int ternary_77527 = level != 0.0f ? qstr::level_ground_it_stays_up.id () : what;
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
	return 1.0f;
}

// vr_kdtrig.qc:489
float VR_KdTrig_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Hit);
	float t2;
	float t0 = (take <= 0.0f) || (inflictor == G->world) || (attacker == G->world) ||
	           float (G->hit_kind == qk::QVR_HITKIND_BLEED);
	if (!QI (t0))
	{
		t2 = qc::VR_Hit_NoImpulse (inflictor); // (sysdmg: by the hit's flags: a burn's tick, AD's flame)
	}
	if (t0 || t2 || !qc::VR_KdTrig_Can (targ))
	{
		return 0.0f;
	}
	if (!QI (G->vr_kdt_ready))
	{
		qc::VR_KdTrig_Init ();
	}
	float dmg = G->vr_kdt_test_strength > 0.0f ? G->vr_kdt_test_strength
	                                           : (G->vr_kdt_test_damage > 0.0f ? G->vr_kdt_test_damage : take);
	qc::VR_HitReact_Where (targ, inflictor, attacker);
	glm::vec3 dir = G->vr_hr_dir;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		dir = E (targ)->origin - E (attacker)->origin;
		dir.z = 0.0f;
		dir = qbi::normalize (dir);
	}
	float loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	G->vr_kdt_resist = qc::VR_KdTrig_Resist (targ);
	float poiseF = 1.0f;
	float flung = (inflictor != attacker) && (E (inflictor)->vr_fling_hit == G->time);
	if (((G->hit_kind == qk::QVR_HITKIND_MELEE) || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT) ||
	     (G->hit_kind == qk::QVR_HITKIND_BASH) || (G->hit_kind == qk::QVR_HITKIND_SHOVE)) ||
	    flung)
	{
		poiseF = qc::VR_Poise_Factor (targ);
	}
	float looked = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_KDT_COUNT))
	{
		float base = qbi::cvar_hget (game::at (G->vr_kdt_on_h, i)) != 0.0f
		                 ? qbi::max_ (0.0f, qbi::cvar_hget (game::at (G->vr_kdt_chance_h, i)))
		                 : 0.0f;
		// (its monster group's share of
		t0 = base * qbi::max_ (0.0f, bi::monstergroupget (targ, qk::MGP_LEDGE + i));
		base = t0 * qc::VR_KD_Scale (targ);
		if (base <= 0.0f)
		{
		}
		else
		{
			if (game::at (G->vr_kdt_edge, i) && (!looked))
			{
				qc::VR_KdTrig_Behind (targ, dir);
				looked = 1.0f;
			}
			if (!QI (qc::VR_KdTrig_Match (i, targ, inflictor, attacker, dmg, dir)))
			{
			}
			else
			{
				float chance = qbi::min_ (1.0f,
				                          ((base * G->vr_kdt_weight) / G->vr_kdt_resist) *
				                              ((i == 3.0f) || (i == 6.0f) ? 1.0f : poiseF));
				float roll = qbi::random ();
				if (roll >= chance)
				{
					if (loud >= 2.0f)
					{
						int t91 = game::at (G->vr_kdt_name, i);
						bi::dprint (
						    bi::sprintf (qstr::kdtrig_s_on_s_0f_damage, QF (t91), E (targ)->classname.bits (), dmg, chance, roll));
					}
				}
				else
				{
					t0 = qbi::min_ (1.25f, qbi::max_ (0.600000024f, 0.600000024f * G->vr_kdt_weight));
					float push = t0 * qbi::max_ (0.0f, qbi::cvar_hget (game::at (G->vr_kdt_push_h, i)));
					if (!QI (qc::VR_KdTrig_Down (targ, i, push)))
					{
						if (loud != 0.0f)
						{
							int t95 = game::at (G->vr_kdt_name, i);
							bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_no_ragdoll, QF (t95), E (targ)->classname.bits ()));
						}
						return 0.0f;
					}
					if (loud != 0.0f)
					{
						t0 = F (g::vr_kdt_name + game::arrayIndex (i, 9));
						float t96 = qc::VR_Hit_Pellets ();
						bi::dprint (
						    bi::sprintf (qstr::kdtrig_s_on_s_0f_damage_2, t0, E (targ)->classname.bits (), dmg, t96, chance, roll));
						bi::dprint (bi::sprintf (qstr::resistance_2f_steps_g_fall_0f,
						                         G->vr_kdt_resist,
						                         G->vr_kdt_steps,
						                         G->vr_kdt_fall,
						                         G->vr_kdt_past,
						                         push));
					}
					return 1.0f;
				}
			}
		}
		i = i + 1.0f;
	}
	return 0.0f;
}

// vr_kdtrig.qc:588
float VR_KdTrig_Class (Ent e, float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Class);
	float t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_weight));
	G->vr_kdt_tweight = t0 * qc::VR_KdTrig_Resist (e);
	float ratio = G->vr_kdt_tweight / qbi::max_ (1.0f, xMass);
	if (ratio <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_weight_topple)))
	{
		return 2.0f;
	}
	if (ratio <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_weight_stagger)))
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_kdtrig.qc:605
void VR_KdTrig_Stagger (Ent m, Ent by, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Stagger);
	float hold = qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_kdtrig_bump_stagger)));
	G->vr_parry_way = dir;
	qc::VR_Parry_InterruptFor (m, by, hold);
	G->vr_parry_way = glm::vec3 (0.0f, 0.0f, 0.0f);
	m.set (&qfields::vr_kdt_next, (G->time + hold) + 0.5f);
}

// vr_kdtrig.qc:616
void VR_KdTrig_Stands (float i, Ent m, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Stands);
	if (qbi::cvar_hget (G->cvarh_vr_kdtrig_debug) && (G->time >= E (m)->vr_kdt_said))
	{
		m.set (&qfields::vr_kdt_said, G->time + 0.5f);
		int t90 = game::at (G->vr_kdt_name, i);
		bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_stands_s, QF (t90), E (m)->classname.bits (), xWhy));
	}
}

// vr_kdtrig.qc:626
game::Str VR_KdTrig_WhyNot (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_WhyNot);
	float ternary;
	if (!QI (bi::monstergroupget (m, qk::MGP_KDTRIG)))
	{
		return qstr::its_monster_group_takes_no_triggers;
	}
	if (E (m)->max_health > 0.0f)
	{
		ternary = E (m)->max_health;
	}
	else
	{
		ternary = E (m)->health;
	}
	float full = ternary;
	if (full >= qk::VR_HST_BOSS)
	{
		return qstr::a_boss;
	}
	return qstr::down_staggering_or_cooling_down;
}

// vr_kdtrig.qc:643
float VR_KdTrig_Bump (float i, Ent m, Ent by, float xMass, glm::vec3 dir, float xStrike, game::Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Bump);
	float ternary_77521, ternary_77525;
	if (!QI (G->vr_kdt_ready))
	{
		qc::VR_KdTrig_Init ();
	}
	if (!QI (qbi::cvar_hget (game::at (G->vr_kdt_on_h, i))))
	{
		return 0.0f;
	}
	if (!QI (qc::VR_KdTrig_Can (m)))
	{
		qc::VR_KdTrig_Stands (i, m, qc::VR_KdTrig_WhyNot (m));
		return 0.0f;
	}
	F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (game::at (G->vr_kdt_chance_h, i)));
	I (OFS_PARM0) = m.ofs ();
	F (OFS_PARM1) = qk::MGP_LEDGE + i;
	float t0 = F (OFS_RETURN);
	QCPP_BUILTIN (422423, 2, 165); // monstergroupget
	t0 = t0 * qbi::max_ (0.0f, F (OFS_RETURN));
	float base = t0 * qc::VR_KD_Scale (m);
	if (base <= 0.0f)
	{
		qc::VR_KdTrig_Stands (i, m, qstr::its_group_s_share_0);
		return 0.0f;
	}
	float cls_ = qc::VR_KdTrig_Class (m, xMass);
	float loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	int about = bi::sprintf (qstr::s_0f_kg_against_its_0f, xHow, xMass, G->vr_kdt_tweight, xStrike).id ();
	if (cls_ == 0.0f)
	{
		bi::sprintf (qstr::too_heavy_s, about);
		qc::VR_KdTrig_Stands (i, m, game::Str (QI (F (OFS_RETURN))));
		return 0.0f;
	}
	// (vr_ragknock retired 2026-12-08: ragdoll knocks always on)
	t0 = i == qk::VR_KDT_THROWN;
	if (QI (t0))
	{
		F (OFS_RETURN) = 1.0f;
	}
	float rk = t0 && F (OFS_RETURN);
	float weakest = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_least));
	if (rk != 0.0f)
	{
		weakest = qbi::max_ (weakest, qbi::cvar_hget (G->cvarh_vr_ragknock_stagger));
	}
	if ((xStrike < weakest) && (i == qk::VR_KDT_THROWN))
	{
		bi::sprintf (qstr::too_weak_s, about);
		qc::VR_KdTrig_Stands (i, m, game::Str (QI (F (OFS_RETURN))));
		return 0.0f;
	}
	float least = i == qk::VR_KDT_THROWN ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_least)) : 0.0f;
	float pushK = qbi::max_ (0.0f, qbi::cvar_hget (game::at (G->vr_kdt_push_h, i)));
	float knock = 0.0f;
	if (i == qk::VR_KDT_TACKLE)
	{
		F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_knock));
		F (OFS_PARM0) = 1.5f;
		F (OFS_PARM1) = xMass / G->vr_kdt_tweight;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (422525, 2, 57); // min
		knock = (t0 * F (OFS_RETURN)) * pushK;
	}
	if (cls_ == 2.0f)
	{
		F (OFS_RETURN) = qbi::min_ (1.0f, base);
		t0 = xStrike - least;
		F (OFS_PARM0) = 0.00999999978f;
		F (OFS_PARM1) = 1.0f - least;
		float t1 = F (OFS_RETURN);
		QCPP_BUILTIN (422538, 2, 58); // max
		float chance = t1 * qbi::min_ (1.0f, qbi::max_ (0.0f, t0 / F (OFS_RETURN)));
		if (rk != 0.0f)
		{
			float rkDown = qbi::max_ (weakest, qbi::cvar_hget (G->cvarh_vr_ragknock_down));
			float rkSure = qbi::max_ (rkDown + 0.00999999978f, qbi::cvar_hget (G->cvarh_vr_ragknock_sure));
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
		float roll = qbi::random ();
		// impacts: a slide's or a shoulder charge's knock taken as a shove's (VR_Knockdown_Tackle: over a ledge as a
		// shove sends one, turning and flailing; else down as a stagger losing its balance), not the old topple.
		if (i == qk::FL_CLIENT) // (VR_KDT_TACKLE)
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
		if (roll < chance)
		{
			float push = qbi::min_ (1.5f, qbi::max_ (0.600000024f, 0.600000024f * xStrike)) * pushK;
			G->vr_kdt_way = dir;
			G->vr_kdt_past = 0.0f;
			G->vr_kdt_reach_set = knock;
			// (the push-back: with the strike)
			G->vr_kdt_launch = qbi::min_ (450.0f, 150.0f + ((100.0f * xStrike) * qbi::max_ (0.5f, pushK)));
			float down = qc::VR_KdTrig_Down (m, i, push);
			if (down && loud)
			{
				I (OFS_RETURN) = game::at (G->vr_kdt_name, i);
				t1 = F (OFS_RETURN);
				if (knock > 0.0f)
				{
					ternary_77525 = knock;
				}
				else
				{
					t0 = game::at (G->vr_kdt_throw, i) * push;
					ternary_77525 = 8.0f + t0;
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
			G->vr_kdt_reach_set = 0.0f;
			G->vr_kdt_launch = 0.0f;
			if (down != 0.0f)
			{
				m.set (&qfields::vr_kdt_bump, 2.0f);
				return 2.0f;
			}
			if (loud != 0.0f)
			{
				int t95 = game::at (G->vr_kdt_name, i);
				bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_no_ragdoll, QF (t95), E (m)->classname.bits ()));
			}
		}
		else if (loud >= 2.0f)
		{
			int t96 = game::at (G->vr_kdt_name, i);
			bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_chance_2f, QF (t96), E (m)->classname.bits (), chance, roll));
		}
	}
	float light = cls_ == 2.0f ? 1.0f : 0.600000024f;
	G->vr_parry_rag_push_set = qbi::min_ (1.0f, ((0.25f + (0.300000012f * xStrike)) * light) * qbi::max_ (0.5f, pushK));
	G->vr_parry_rag_reach_set = knock > 0.0f ? qbi::min_ (128.0f, 12.0f + (0.600000024f * knock))
	                                         : qbi::min_ (96.0f, 12.0f + (((20.0f * xStrike) * light) * pushK));
	float back = G->vr_parry_rag_reach_set;
	qc::VR_KdTrig_Stagger (m, by, dir);
	G->vr_parry_rag_push_set = 0.0f;
	G->vr_parry_rag_reach_set = 0.0f;
	if (loud != 0.0f)
	{
		int t97 = game::at (G->vr_kdt_name, i);
		bi::dprint (bi::sprintf (qstr::kdtrig_s_on_s_staggers_s,
		                         QF (t97),
		                         E (m)->classname.bits (),
		                         about,
		                         cls_ == 1.0f ? qstr::a_heavier_class.id () : qstr::empty.id (),
		                         back));
	}
	m.set (&qfields::vr_kdt_bump, 1.0f);
	return 1.0f;
}

// vr_kdtrig.qc:763
void VR_KdTrig_BodyHit (Ent m, Ent body, float xMass, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_BodyHit);
	int ternary_77512;
	if (E (m)->vr_mount != 0.0f)
	{
		// (a wall-mounted thing: its mount's detach rule, vr_mount.qc)
		qc::VR_Mount_BodyHit (m, body, xMass, xVel);
		return;
	}
	if ((m == body || E (m)->health <= 0.0f || E (m)->vr_knockdown) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER))
	{
		return;
	}
	if (!QI (G->vr_kdt_ready))
	{
		qc::VR_KdTrig_Init ();
	}
	glm::vec3 dir = xVel;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		dir = E (m)->origin - E (body)->origin;
		dir.z = 0.0f;
		dir = qbi::normalize (dir);
	}
	float speed = qbi::vlen (xVel);
	// (its weight)
	qc::VR_KdTrig_Class (m, xMass);
	float t0 = xMass * speed;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_speed);
	float strike = t0 / (G->vr_kdt_tweight * qbi::max_ (1.0f, F (OFS_RETURN)));
	// (an elite's: vr_elite_steady)
	// (vr_ragknock retired 2026-12-08: the stance always counts)
	float ternary = qc::VR_RagKnock_Stance (m);
	float stance = ternary * qc::VR_Attr_Mult (m, qk::VR_ATTR_ST_STEADY);
	strike = strike / stance;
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
	qc::VR_KdTrig_Bump (7.0f, m, body, xMass, dir, strike, game::Str (QI (F (OFS_RETURN))));
}

// vr_kdtrig.qc:799
float VR_RagKnock_Stance (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagKnock_Stance);
	float s = 1.0f;
	if (!QI ((float)((int)E (m)->flags & (int)qk::FL_ONGROUND)))
	{
		s = s * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragknock_air));
	}
	float wide = qbi::max_ (1.0f, E (m)->maxs.x - E (m)->mins.x);
	if (((E (m)->maxs.z - E (m)->mins.z) / wide) < qbi::cvar_hget (G->cvarh_vr_ragknock_low_ratio))
	{
		s = s * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ragknock_low));
	}
	return s;
}

// vr_kdtrig.qc:851
float VR_KdTrig_ChargeStrict ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeStrict);
	return 1.5f - qc::clamp (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_leniency), 0.0f, 1.0f);
}

// vr_kdtrig.qc:858
float VR_KdTrig_ChargeStand (Ent p)
{
	const FnFrame frame (fnum::VR_KdTrig_ChargeStand);
	float ternary;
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
	glm::vec3 right;
	G->vr_kdt_charge_why = qstr::empty;
	G->vr_kdt_charge_sideon = 0.0f;
	G->vr_kdt_charge_m = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_kdt_charge_out = 0.0f;
	G->vr_kdt_charge_head = self->v_viewangle.x;
	if (!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))
	{
		G->vr_kdt_charge_why = qstr::hands_not_tracked;
		return 0.0f;
	}
	// if(VR_Blow(cVR_MainHand).mh_pushing || VR_Blow(cVR_OffHand).mh_pushing)
	float t3 = E (qc::VR_Blow (self, qk::cVR_MainHand))->mh_pushing;
	float t11 = t3 != 0.0f;
	if (!QI (t11))
	{
		t11 = E (qc::VR_Blow (self, 0.0f))->mh_pushing;
	}
	if (t3 || t11)
	{
		G->vr_kdt_charge_why = qstr::a_shove_or_a_bash_going;
		return 0.0f;
	}
	right.x = run.y;
	right.y = 0.0f - run.x;
	right.z = 0.0f;
	glm::vec3 head = qc::VRGetHeadPos (self);
	// vector m = VRGetEntHandPos(self, cVR_MainHand) - head;
	glm::vec3 m = ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) - head;
	// vector o = VRGetEntHandPos(self, cVR_OffHand) - head;
	glm::vec3 o = ((self->handpos * 0.0f) + (self->offhandpos * 1.0f)) - head;
	glm::vec3 mid = (m + o) * 0.5f;
	float ahead = qdot (mid, run);
	float side = qdot (mid, right);
	float yaw = bi::vectoyaw ((glm::vec3 (1.0f, 0.0f, 0.0f) * ahead) + (glm::vec3 (0.0f, 1.0f, 0.0f) * side));
	float turn = yaw > 180.0f ? 360.0f - yaw : yaw;
	float drop = qbi::min_ (0.0f - m.z, 0.0f - o.z);
	glm::vec3 ml = m;
	ml.z = 0.0f;
	glm::vec3 ol = o;
	ol.z = 0.0f;
	float far_ = qbi::max_ (qbi::vlen (ml), qbi::vlen (ol));
	t11 = qdot (o, run);
	float out = qbi::max_ (qdot (m, run), t11);
	G->vr_kdt_charge_m = ((glm::vec3 (1.0f, 0.0f, 0.0f) * turn) + (glm::vec3 (0.0f, 1.0f, 0.0f) * drop)) +
	                     (glm::vec3 (0.0f, 0.0f, 1.0f) * far_);
	G->vr_kdt_charge_out = out;
	// (the hands to the right of the run: the left shoulder leads)
	G->vr_kdt_charge_side = side >= 0.0f ? 1.0f : -1.0f;
	float k = qc::VR_KdTrig_ChargeStrict ();
	float reach = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_reach)) / k;
	t3 = qbi::vlen ((glm::vec3 (1.0f, 0.0f, 0.0f) * ahead) + (glm::vec3 (0.0f, 1.0f, 0.0f) * side)) <=
	     qk::VR_KDT_CHARGE_UNDER;
	if (!QI (t3))
	{
		t11 = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_turn) * k;
		t11 = turn >= t11;
	}
	G->vr_kdt_charge_sideon = t3 || t11;
	if (drop < (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_low) * k))
	{
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::a_hand_high_0f_units_below, drop).id ());
		return 0.0f;
	}
	if (far_ > reach)
	{
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::a_hand_out_from_the_body, far_).id ());
		return 0.0f;
	}
	if (out > (reach * qk::VR_KDT_CHARGE_AHEAD))
	{
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::a_hand_reaching_ahead_0f_units, out).id ());
		return 0.0f;
	}
	if (G->vr_kdt_charge_head < (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_head) * k))
	{
		G->vr_kdt_charge_why = game::Str (bi::sprintf (qstr::the_head_up_tipped_0f_deg, G->vr_kdt_charge_head).id ());
		return 0.0f;
	}
	return 1.0f;
}

// vr_kdtrig.qc:940
void VR_KdTrig_ChargeSample (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeSample);
	float ternary, ternary_77506;
	glm::vec3 run = self->velocity;
	run.z = 0.0f;
	float speed = qbi::vlen (run);
	if (speed < 1.0f)
	{
		run = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
		run.z = 0.0f;
	}
	float ok = qc::VR_KdTrig_ChargePose (self, qbi::normalize (run)) && G->vr_kdt_charge_sideon;
	bi::motionvalue (qstr::charge, G->vr_kdt_charge_m);
	glm::vec3 v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * G->vr_kdt_charge_head) +
	               (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_kdt_charge_out);
	glm::vec3 v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qc::VR_KdTrig_ChargeStrict ();
	bi::motionvalue (qstr::charge_hd, v0 + v1);
	v0 = (glm::vec3 (1.0f, 0.0f, 0.0f) * (ok * G->vr_kdt_charge_side)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * speed);
	if (self->vr_kdt_charge_since != 0.0f)
	{
		ternary = G->time - self->vr_kdt_charge_since;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::motionvalue (qstr::charge_ok, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ternary));
	float fast = self->vr_kdt_charge_fast && ((G->time - self->vr_kdt_charge_fast) <= qk::VR_KDT_CHARGE_GRACE);
	if (fast && self->vr_kdt_charge_runfrom)
	{
		ternary_77506 = G->time - self->vr_kdt_charge_runfrom;
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * ternary_77506;
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qc::VR_KdTrig_ChargeStand (self);
	bi::motionvalue (qstr::charge_rs, v0 + v1);
}

// vr_kdtrig.qc:964
float VR_KdTrig_BoxGap (Ent a, Ent b)
{
	const FnFrame frame (fnum::VR_KdTrig_BoxGap);
	float gx = qbi::max_ (0.0f, qbi::max_ (E (b)->absmin.x - E (a)->absmax.x, E (a)->absmin.x - E (b)->absmax.x));
	float gy = qbi::max_ (0.0f, qbi::max_ (E (b)->absmin.y - E (a)->absmax.y, E (a)->absmin.y - E (b)->absmax.y));
	return qbi::sqrt ((gx * gx) + (gy * gy));
}

// vr_kdtrig.qc:974
Ent VR_KdTrig_ChargeFind (Ent self, glm::vec3 run, float speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeFind);
	float reach = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_contact)) +
	              (speed * qbi::max_ (G->frametime, 0.00999999978f));
	int best = G->world.ofs ();
	float bestD = 100000.0f;
	RadiusList inRange (self->origin + (run * reach), reach + 96.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if (((e == self.ofs ()) || !(float)((int)E (e)->flags & (int)qk::FL_MONSTER) || (E (e)->health <= 0.0f)) ||
		    E (e)->solid == qk::SOLID_NOT || E (e)->vr_knockdown)
		{
		}
		else
		{
			glm::vec3 to = E (e)->origin - self->origin;
			to.z = 0.0f;
			float t0 = qdot (to, run);
			if ((t0 < (qbi::vlen (to) * qk::VR_KDT_CHARGE_CONE)) || (self->absmin.z > E (e)->absmax.z) ||
			    (self->absmax.z < E (e)->absmin.z))
			{
			}
			else
			{
				if (bi::bodygap (self, Ent (e)) > reach)
				{
				}
				else
				{
					float d = qbi::vlen (E (e)->origin - self->origin);
					if (d < bestD)
					{
						bestD = d;
						best = e;
					}
				}
			}
		}
		e = inRange.next ();
	}
	return Ent (best);
}

// vr_kdtrig.qc:1018
float VR_KdTrig_SlideCharge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_SlideCharge);
	const Ent self = game::self ();
	if (!qbi::cvar_hget (G->cvarh_vr_flat_slide_charge) || self->health <= 0.0f)
	{
		return 0.0f;
	}
	glm::vec3 run = self->velocity;
	run.z = 0.0f;
	float speed = qbi::vlen (run);
	float least = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_flat_slide_charge_speed));
	if (self->vr_sliding && (speed >= least))
	{
		self.set (&qfields::vr_kdt_slide_fast, G->time);
		self.set (&qfields::vr_kdt_slide_speed, speed);
		self.set (&qfields::vr_kdt_slide_run, run * (1.0f / speed));
	}
	if ((!self->vr_kdt_slide_fast || ((G->time - self->vr_kdt_slide_fast) > qk::VR_KDT_CHARGE_GRACE)) ||
	    G->time < self->vr_kdt_tackle_next)
	{
		return 0.0f;
	}
	run = self->vr_kdt_slide_run;
	speed = self->vr_kdt_slide_speed;
	int best = qc::VR_KdTrig_ChargeFind (self, run, speed).ofs ();
	if (!best)
	{
		return 0.0f;
	}
	float dummy = qc::VR_IsDummy (Ent (best));
	if (!dummy && (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle) <= 0.0f || !qbi::cvar_hget (G->cvarh_vr_kdtrig)))
	{
		return 0.0f;
	}
	int how = bi::sprintf (qstr::sliding_0f_u_s_0f_the, speed, least).id ();
	qc::VR_Motion_Event (qstr::slidecharge,
	                     qstr::empty,
	                     -1.0f,
	                     speed,
	                     (E (best)->absmin + E (best)->absmax) * 0.5f,
	                     Ent (best),
	                     game::Str (how));
	self.set (&qfields::vr_kdt_tackle_next,
	          G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_cooldown)));
	self.set (&qfields::vr_kdt_charge_since, 0.0f);
	// (one knock a slide's meeting)
	self.set (&qfields::vr_kdt_slide_fast, 0.0f);
	if (qbi::cvar_hget (G->cvarh_vr_kdtrig_debug) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::kdtrig_slide_charge_on_s_s, E (best)->classname.bits (), how));
	}
	G->vr_kdt_charge_slide = 1.0f;
	qc::VR_KdTrig_ChargeHit (Ent (best), run, speed, least, game::Str (how), dummy);
	G->vr_kdt_charge_slide = 0.0f;
	return 1.0f;
}

// vr_kdtrig.qc:1073
void VR_KdTrig_Tackle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Tackle);
	const Ent self = game::self ();
	if (qc::VR_KdTrig_SlideCharge () != 0.0f)
	{
		return;
	}
	glm::vec3 run = self->velocity;
	run.z = 0.0f;
	float speed = qbi::vlen (run);
	float k = qc::VR_KdTrig_ChargeStrict ();
	float t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_sv_maxspeed));
	float least = t0 * qc::clamp (1.0f - ((1.0f - qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_speed)) / k), 0.0f, 1.0f);
	if ((self->health > 0.0f) && (speed >= least))
	{
		if (!self->vr_kdt_charge_fast || ((G->time - self->vr_kdt_charge_fast) > qk::VR_KDT_CHARGE_GRACE))
		{
			self.set (&qfields::vr_kdt_charge_runfrom, G->time);
		}
		self.set (&qfields::vr_kdt_charge_fast, G->time);
	}
	if (((self->health <= 0.0f) || (G->time < self->vr_kdt_tackle_next)) ||
	    !(float)((int)self->flags & (int)qk::FL_ONGROUND))
	{
		self.set (&qfields::vr_kdt_charge_since, 0.0f);
		return;
	}
	float loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	glm::vec3 fwd = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	fwd.z = 0.0f;
	fwd = qbi::normalize (fwd);
	float fast = self->vr_kdt_charge_fast && ((G->time - self->vr_kdt_charge_fast) <= qk::VR_KDT_CHARGE_GRACE);
	run = speed < (least * 0.5f) ? fwd : run * (1.0f / speed);
	float pose = qc::VR_KdTrig_ChargePose (self, run);
	if ((speed < (least * 0.5f)) && !fast)
	{
		if (!QI (pose))
		{
			self.set (&qfields::vr_kdt_charge_since, 0.0f);
			return;
		}
		if (!QI (self->vr_kdt_charge_since))
		{
			self.set (&qfields::vr_kdt_charge_since, G->time);
		}
		return;
	}
	t0 = pose != 0.0f;
	if (QI (t0))
	{
		t0 = qdot (fwd, run);
		t0 = t0 < qbi::cos (qbi::min_ (90.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_face)) / k));
	}
	if (pose && t0)
	{
		pose = 0.0f;
		G->vr_kdt_charge_why = qstr::not_running_the_way_you_look;
	}
	if (!QI (pose))
	{
		self.set (&qfields::vr_kdt_charge_since, 0.0f);
		if ((loud >= 2.0f) && (speed >= least) && (G->time >= self->vr_kdt_charge_said))
		{
			self.set (&qfields::vr_kdt_charge_said, G->time + 0.5f);
			bi::dprint (bi::sprintf (qstr::kdtrig_charge_pose_no_s_turn,
			                         G->vr_kdt_charge_why,
			                         G->vr_kdt_charge_m.x,
			                         G->vr_kdt_charge_m.y,
			                         G->vr_kdt_charge_m.z,
			                         speed));
		}
		return;
	}
	if (!QI (self->vr_kdt_charge_since))
	{
		self.set (&qfields::vr_kdt_charge_since, G->time);
	}
	int best = qc::VR_KdTrig_ChargeFind (self, run, speed).ofs ();
	if (!best)
	{
		return;
	}
	float dummy = qc::VR_IsDummy (Ent (best));
	if (!dummy && (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle) <= 0.0f || !qbi::cvar_hget (G->cvarh_vr_kdtrig)))
	{
		return;
	}
	if (!QI (G->vr_kdt_charge_sideon))
	{
		if (loud != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::kdtrig_charge_on_s_not_side, E (best)->classname.bits (), G->vr_kdt_charge_m.x));
		}
		return;
	}
	// (a strike that did nothing: not every frame)
	self.set (&qfields::vr_kdt_tackle_next, G->time + 0.300000012f);
	float held = G->time - self->vr_kdt_charge_since;
	float runup = fast && self->vr_kdt_charge_runfrom ? G->time - self->vr_kdt_charge_runfrom : 0.0f;
	float stand = qc::VR_KdTrig_ChargeStand (G->self);
	float needRun = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_runup));
	float needStand = qc::clamp (qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_stand), 0.0f, 1.0f);
	int no = qstr::empty.id ();
	if (!QI (fast))
	{
		no = qstr::too_slow.id ();
	}
	else
	{
		if (held < (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_hold)) * k))
		{
			no = qstr::the_pose_not_held_long_enough.id ();
		}
		else if (runup < needRun)
		{
			no = bi::sprintf (qstr::no_run_up_2f_s_at, runup, needRun).id ();
		}
		else if (stand < needStand)
		{
			no = bi::sprintf (qstr::not_standing_tall_the_head_at, stand, needStand).id ();
		}
	}
	if (QI (QCPP_SNE (no, qstr::empty)))
	{
		if (loud != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::kdtrig_charge_on_s_none_0f, E (best)->classname.bits (), speed, held, no));
		}
		return;
	}
	// (a dip of the grace's: the run's speed)
	speed = qbi::max_ (speed, least);
	int side = G->vr_kdt_charge_side > 0.0f ? qstr::left.id () : qstr::right.id ();
	int how = bi::sprintf (qstr::running_0f_u_s_for_1f,
	                       speed,
	                       runup,
	                       side,
	                       G->vr_kdt_charge_m.x,
	                       G->vr_kdt_charge_m.y,
	                       G->vr_kdt_charge_m.z,
	                       stand)
	              .id ();
	qc::VR_Motion_Event (qstr::shouldercharge,
	                     game::Str (side),
	                     -1.0f,
	                     speed,
	                     (E (best)->absmin + E (best)->absmax) * 0.5f,
	                     Ent (best),
	                     game::Str (how));
	self.set (&qfields::vr_kdt_tackle_next,
	          G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_cooldown)));
	self.set (&qfields::vr_kdt_charge_since, 0.0f);
	qc::VR_KdTrig_ChargeHit (Ent (best), run, speed, least, game::Str (how), dummy);
}

// vr_kdtrig.qc:1211
void VR_KdTrig_ChargeStamina (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeStamina);
	float ternary;
	int ternary_77501;
	if (qc::VR_Stamina_On () != 0.0f)
	{
		if (G->vr_kdt_charge_slide != 0.0f)
		{
			ternary = G->cvarh_vr_flat_slide_charge_stamina;
		}
		else
		{
			ternary = G->cvarh_vr_kdtrig_tackle_stamina;
		}
		float cost = qbi::cvar_hget (ternary);
		if (G->vr_kdt_charge_slide && (cost <= 0.0f))
		{
			return;
		}
		if (G->vr_kdt_charge_slide != 0.0f)
		{
			ternary_77501 = qstr::a_slide_s_charge.id ();
		}
		else
		{
			ternary_77501 = qstr::a_shoulder_charge.id ();
		}
		qc::VR_Stamina_Effort (self, cost, game::Str (ternary_77501));
		bi::dprint (bi::sprintf (qstr::kdtrig_the_charge_cost_g_stamina, cost, qbi::rint (qc::VR_Stamina_Left (self))));
	}
}

// vr_kdtrig.qc:1229
void VR_KdTrig_ChargeHit (Ent best, glm::vec3 run, float speed, float least, game::Str how, float dummy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_ChargeHit);
	const Ent self = game::self ();
	float t1 = F (77532); // (read before written on a path: the VM's slot)
	float t0;
	int ternary_77528;
	float loud = qbi::cvar_hget (G->cvarh_vr_kdtrig_debug);
	glm::vec3 v0 = run * (0.0f - qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_bump)));
	self.set (&qfields::velocity, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->velocity.z));
	float feel = qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_feel);
	if (feel != 0.0f)
	{
		qc::sound (best, qk::CHAN_AUTO, qstr::vr_shove_wav, 1.0f, qk::ATTN_NORM);
		bi::haptic (qk::cVR_MainHand, 0.0f, 0.25f, 50.0f, 1.0f);
		bi::haptic (qk::cVR_OffHand, 0.0f, 0.25f, 50.0f, 1.0f);
	}
	if (loud != 0.0f)
	{
		glm::vec3 head = qc::VRGetHeadPos (G->self);
		glm::vec3 toMid = ((E (best)->absmin + E (best)->absmax) * 0.5f) - head;
		toMid.z = 0.0f;
		float m2u = 26.2467003f *
		            (qbi::cvar_hget (G->cvarh_vr_world_scale) > 0.0f ? qbi::cvar_hget (G->cvarh_vr_world_scale) : 1.0f);
		float model = -1.0f;
		float i = 0.0f;
		while (frame.turn () && (i < 2.0f))
		{
			glm::vec3 at = head - (glm::vec3 (0.0f, 0.0f, 1.0f) * (m2u * (i != 0.0f ? 0.5f : 0.25f)));
			float f = bi::hitmodel_any (best, at, at + (run * 96.0f), 0.0f);
			t0 = f >= 0.0f;
			if (QI (t0))
			{
				t1 = model < 0.0f || (f * 96.0f) < model;
			}
			if (t0 && t1)
			{
				model = f * 96.0f;
			}
			i = i + 1.0f;
		}
		t0 = qc::VR_KdTrig_BoxGap (G->self, best);
		t1 = bi::bodygap (G->self, best);
		bi::dprint (bi::sprintf (qstr::kdtrig_charge_contact_1f_units_between,
		                         t0,
		                         t1,
		                         qbi::vlen (toMid),
		                         model,
		                         model < 0.0f ? -1.0f : model - (0.180000007f * m2u)));
	}
	if (dummy != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::kdtrig_shoulder_charge_on_the_training, how));
		qc::VR_KdTrig_ChargeStamina (self);
		return;
	}
	float weight = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_weight));
	float got = qc::VR_KdTrig_Bump (qk::VR_KDT_TACKLE, best, G->self, weight, run, speed / least, how);
	qc::VR_KdTrig_ChargeStamina (self);
	if (feel && (got > 0.0f))
	{
		t0 = qc::VR_PainCrySound (best).bits ();
		ternary_77528 = QI (t0);
	}
	else
	{
		ternary_77528 = qstr::empty.id ();
	}
	int cry = ternary_77528;
	if (QI (QCPP_SNE (cry, qstr::empty)))
	{
		qc::sound (best, qk::CHAN_VOICE, game::Str (cry), 1.0f, qk::ATTN_NORM);
	}
	if (loud != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::kdtrig_charge_on_s_s_cry,
		                 E (best)->classname.bits (),
		                 got == 2.0f ? qstr::down.id () : (got != 0.0f ? qstr::staggered.id () : qstr::stands.id ()),
		                 cry));
	}
}

// vr_kdtrig.qc:1311
Ent VR_KdTrig_TestTarget (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestTarget);
	int best = G->world.ofs ();
	float bestD = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		float t1 = (t0 != 0.0f) && (E (e)->health > 0.0f);
		if (t0 && t1 && !qc::VR_IsDummy (Ent (e)) && (qbi::vlen (E (e)->origin - E (pl)->origin) < bestD))
		{
			bestD = qbi::vlen (E (e)->origin - E (pl)->origin);
			best = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return Ent (best);
}

// vr_kdtrig.qc:1327
Ent VR_KdTrig_TestSpawn (Ent pl, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestSpawn);
	glm::vec3 v0;
	// (vr_kdtrig_test_x, _y, _z all 0: 64 units ahead of the player, along the view's yaw)
	if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		v0 = E (pl)->origin;
		glm::vec3 v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (E (pl)->v_viewangle.y * 0.0174532998f);
		at = v0 + ((v1 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (E (pl)->v_viewangle.y * 0.0174532998f))) * 64.0f);
	}
	// (a grunt's hull: on stairs, the
	bi::tracebox (at + glm::vec3 (0.0f, 0.0f, 64.0f),
	              glm::vec3 (-16.0f, -16.0f, -24.0f),
	              glm::vec3 (16.0f, 16.0f, 40.0f),
	              at - glm::vec3 (0.0f, 0.0f, 512.0f),
	              1.0f,
	              G->world);
	// highest step under it)
	at = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f);
	int oldSelf = G->self.ofs ();
	int m = bi::spawn ().ofs ();
	G->self = Ent (m);
	bi::setorigin (Ent (m), at);
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (pl)->origin - at);
	Ent (m).set (&qfields::angles, v0);
	if (qbi::cvar_hget (G->cvarh_vr_kdtrig_test_yaw) != 0.0f)
	{
		Ent (m).set (&qfields::angles,
		             glm::vec3 (0.0f, 1.0f, 0.0f) * (qbi::cvar_hget (G->cvarh_vr_kdtrig_test_yaw) + 180.0f));
	}
	// (facing away: hit from behind)
	if (qbi::cvar_hget (G->cvarh_vr_kdtrig_test_face) == 1.0f)
	{
		QSETF (m, fld::angles_y, 423929, E (m)->angles.y + 180.0f);
	}
	float k = G->vr_kdt_spawn_grunt != 0.0f ? 0.0f : qbi::cvar_hget (G->cvarh_vr_kdtrig_test_class);
	switch (qcpp_case (k))
	{
		case 6:
			Ent (m).set (&qfields::classname, qstr::monster_knight);
			// (the stock knight, as these tests' class 6 has always been)
			G->vr_agr_hold = G->vr_agr_hold + 1.0f;
			qc::monster_knight ();
			G->vr_agr_hold = G->vr_agr_hold - 1.0f;
			break;
		case 7:
			Ent (m).set (&qfields::classname, qstr::monster_enforcer);
			qc::monster_enforcer ();
			break;
		case 3:
			Ent (m).set (&qfields::classname, qstr::monster_hell_knight);
			// (the stock death knight, as above)
			G->vr_agr_hold = G->vr_agr_hold + 1.0f;
			qc::monster_hell_knight ();
			G->vr_agr_hold = G->vr_agr_hold - 1.0f;
			break;
		case 5:
			// (a grunt named for a boss: the group is by classname)
			Ent (m).set (&qfields::classname, qstr::monster_army);
			qc::monster_army ();
			Ent (m).set (&qfields::classname, qstr::monster_boglord);
			break;
		case 4:
			Ent (m).set (&qfields::classname, qstr::monster_ogre);
			qc::VR_AGR_StockOgre (game::self ());
			break;
		case 8:
			Ent (m).set (&qfields::classname, qstr::monster_shambler);
			qc::monster_shambler (game::self ());
			break;
		default:
			Ent (m).set (&qfields::classname, qstr::monster_army);
			qc::monster_army ();
			break;
	}
	float h = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_health);
	if (h > 1.0f)
	{
		Ent (m).set (&qfields::health, h);
		Ent (m).set (&qfields::max_health, h);
	}
	else if (h > 0.0f)
	{
		Ent (m).set (&qfields::max_health, E (m)->max_health > 0.0f ? E (m)->max_health : E (m)->health);
		Ent (m).set (&qfields::health, qbi::max_ (1.0f, qbi::ceil (E (m)->max_health * h)));
	}
	G->self = Ent (oldSelf);
	return Ent (m);
}

// vr_kdtrig.qc:1407
void VR_KdTrig_TestHit (Ent pl, Ent best, float xMode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestHit);
	float before, full, t0;
	glm::vec3 eye = E (pl)->origin + E (pl)->view_ofs;
	glm::vec3 chest = ((E (best)->absmin + E (best)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 6.0f);
	glm::vec3 dir = chest - eye;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	float yaw = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_yaw);
	if (yaw != 0.0f)
	{
		dir = (glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw * 0.0174532998f)) +
		      (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw * 0.0174532998f));
	}
	G->vr_kdt_test_dist = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_dist);
	G->vr_kdt_test_strength = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_damage);
	int oldSelf = G->self.ofs ();
	G->self = pl;
	if ((xMode == 1.0f) || (xMode == 2.0f))
	{
		G->vr_kdt_test_weapon = 1.0f + (xMode == 2.0f ? WID_SUPER_SHOTGUN : WID_SHOTGUN);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, chest, dir);
		G->hit_blast = 1.0f;
		G->hit_pellets = xMode == 2.0f ? 14.0f : 6.0f;
		G->hit_pelparts = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->vr_kdt_test_damage = qc::VR_Hit_Pellets () * 4.0f;
		qc::T_Damage (best, pl, pl, E (best)->health > G->vr_kdt_test_damage ? G->vr_kdt_test_damage : 1.0f);
		G->hit_blast = 0.0f;
		G->vr_kdt_test_weapon = 0.0f;
	}
	else if ((xMode == 5.0f) || (xMode == 6.0f))
	{
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, chest, dir);
		G->vr_kdt_test_damage = 30.0f;
		G->vr_melee_blunt = xMode == 5.0f;
		G->vr_kdt_test_weapon = 1.0f + (xMode == 5.0f ? WID_FIST : WID_AXE);
		qc::T_Damage_VRMelee (best, pl, pl, E (best)->health > G->vr_kdt_test_damage ? G->vr_kdt_test_damage : 1.0f);
		G->vr_melee_blunt = 0.0f;
		G->vr_kdt_test_weapon = 0.0f;
	}
	else if (xMode == 7.0f)
	{
		int blast = bi::spawn ().ofs ();
		Ent (blast).set (&qfields::classname, qstr::vr_kdtrig_testblast);
		bi::setorigin (Ent (blast), E (best)->origin - (dir * 48.0f));
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SPLASH, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_kdt_test_damage = 60.0f;
		qc::T_Damage (best, Ent (blast), pl, E (best)->health > G->vr_kdt_test_damage ? G->vr_kdt_test_damage : 1.0f);
		bi::remove (Ent (blast));
	}
	else if (xMode >= 8.0f)
	{
		best.set (&qfields::enemy,
		          Ent (qbi::cvar_hget (G->cvarh_vr_kdtrig_test_aware) != 0.0f ? pl.ofs () : G->world.ofs ()));
		switch (qcpp_case (xMode))
		{
			case 8:
				G->vr_bash_exhaust_dmg = 0.0f;
				G->vr_bash_exhaust_push = 0.0f;
				qc::VR_Bash_Hit (best, chest, dir, qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f, qc::VR_Shove_HandsPush (1.0f));
				break;
			case 9:
				// (a forced parry: combat.qc VR_Parry)
				G->vr_parry_test_force = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_parry);
				before = E (pl)->health;
				qc::T_Damage (pl, best, best, 10.0f);
				G->vr_parry_test_force = 0.0f;
				bi::dprint (bi::sprintf (qstr::kdtrig_test_its_blow_of_10, before, E (pl)->health));
				// (11: its shove on you, vr_enemyshove.qc's: parried as your pose is)
				break;
			case 11:
			{
				const SelfScope selfScope (best);
				game::self ().set (&qfields::vr_eshove_target, pl);
				G->vr_parry_test_force = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_parry);
				qc::VR_EnemyShove_Hit ();
				G->vr_parry_test_force = 0.0f;
			}
			// (14: your shoulder charge connecting at full speed: its feel, knock and cry)
			break;
			case 14:
				full = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_sv_maxspeed));
				qc::VR_KdTrig_ChargeHit (best, dir, full, full, qstr::a_test_charge, qc::VR_IsDummy (best));
				break;
			default:
				t0 = bi::canragdoll (best);
				if (t0 != 0.0f)
				{
					F (OFS_RETURN) = qc::VR_Knockdown_MakeRoom (best);
				}
				if (t0 && F (OFS_RETURN))
				{
					best.set (&qfields::velocity, (dir * 220.0f) + glm::vec3 (0.0f, 0.0f, 120.0f));
					qc::VR_Knockdown_Start (best);
				}
				break;
		}
	}
	qc::VR_Hit_End ();
	G->vr_kdt_test_damage = 0.0f;
	G->vr_kdt_test_strength = 0.0f;
	G->vr_kdt_test_dist = 0.0f;
	G->self = Ent (oldSelf);
}

// vr_kdtrig.qc:1505
void VR_KdTrig_TestClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestClear);
	int t1 = I (86398); // (read before written on a path: the VM's slot)
	int next = G->world.ofs ();
	int mon = bi::nextent (G->world).ofs ();
	while (frame.turn () && mon)
	{
		next = bi::nextent (Ent (mon)).ofs ();
		if ((float)((int)E (mon)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			float t0 = E (mon)->vr_shove != G->world;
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
				bi::remove (E (mon)->vr_shove);
			}
			qc::VR_Knockdown_RemoveBody (Ent (mon));
		}
		mon = next;
	}
}

// vr_kdtrig.qc:1523
float VR_KdTrig_TestFling (Ent body, Ent aim, float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TestFling);
	float spd = qbi::max_ (10.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_test_speed));
	glm::vec3 to = ((E (aim)->absmin + E (aim)->absmax) * 0.5f) - E (body)->origin;
	float flight = qbi::vlen (to) / spd;
	glm::vec3 vel = (qbi::normalize (to) * spd) +
	                (glm::vec3 (0.0f, 0.0f, 1.0f) * ((0.5f * qbi::cvar_hget (G->cvarh_sv_gravity)) * flight));
	float ok = bi::ragdollfling (body, vel);
	bi::dprint (bi::sprintf (qstr::kdtrig_test_g_s_flung_at,
	                         xTest,
	                         E (body)->classname.bits (),
	                         E (aim)->classname.bits (),
	                         qbi::vlen (to),
	                         spd,
	                         ok));
	return ok;
}

// vr_kdtrig.qc:1541
void VR_KdTrig_TrialThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_TrialThink);
	float t0;
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!pl)
	{
		bi::remove (G->self);
		return;
	}
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_x);
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_y));
	glm::vec3 at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_z));
	int tm = E (G->self)->vr_kdt_trial_mon.ofs ();
	if ((E (G->self)->vr_kdt_trial_mode == qk::VR_KDT_TRIAL_THROWN) && (E (G->self)->vr_kdt_trial_phase == 0.0f))
	{
		if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			v0 = E (pl)->origin;
			glm::vec3 v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (E (pl)->v_viewangle.y * 0.0174532998f);
			at = v0 + ((v1 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (E (pl)->v_viewangle.y * 0.0174532998f))) * 192.0f);
		}
		tm = qc::VR_KdTrig_TestSpawn (Ent (pl), at).ofs ();
		game::self ().set (&qfields::vr_kdt_trial_mon, Ent (tm));
		glm::vec3 back = E (pl)->origin - E (tm)->origin;
		back.z = 0.0f;
		back = qbi::normalize (back);
		G->vr_kdt_spawn_grunt = 1.0f;
		int c = qc::VR_KdTrig_TestSpawn (Ent (pl), E (tm)->origin + (back * 128.0f)).ofs ();
		G->vr_kdt_spawn_grunt = 0.0f;
		game::self ().set (&qfields::vr_kdt_trial_body, Ent (c));
		// (the target stands where it is: its push is the strike's alone)
		Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)qk::FL_NOTARGET));
		game::self ().set (&qfields::vr_kdt_trial_phase, 10.0f);
		game::self ().set (&qfields::nextthink, G->time + 0.5f);
		return;
	}
	// (its AI begun: killed)
	if ((E (G->self)->vr_kdt_trial_mode == qk::VR_KDT_TRIAL_THROWN) && (E (G->self)->vr_kdt_trial_phase == 10.0f))
	{
		qc::T_Damage (Ent (QI (E (G->self)->vr_kdt_trial_body.bits ())),
		              Ent (pl),
		              Ent (pl),
		              E (E (G->self)->vr_kdt_trial_body)->health + 1.0f);
		// (until then the corpse may still be dying)
		QSETF (G->self, fld::vr_kdt_trial_from_x, 424411, G->time + 4.0f);
		game::self ().set (&qfields::vr_kdt_trial_phase, 1.0f);
		game::self ().set (&qfields::nextthink, G->time + 0.5f);
		return;
	}
	if ((E (G->self)->vr_kdt_trial_mode == qk::VR_KDT_TRIAL_THROWN) && (E (G->self)->vr_kdt_trial_phase == 1.0f))
	{
		// (its death's frames first)
		if (!bi::isragdoll (E (G->self)->vr_kdt_trial_body) && (G->time < E (G->self)->vr_kdt_trial_from.x))
		{
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			return;
		}
		Ent (tm).set (&qfields::vr_kdt_fired, 0.0f);
		Ent (tm).set (&qfields::vr_kdt_bump, 0.0f);
		QSETV3 (G->self, fld::vr_kdt_trial_from_x, 424443, E (tm)->origin);
		if (!bi::isragdoll (E (G->self)->vr_kdt_trial_body) ||
		    !qc::VR_KdTrig_TestFling (Ent (QI (E (G->self)->vr_kdt_trial_body.bits ())), Ent (tm), 44.0f))
		{
			bi::dprint (qstr::kdtrig_trial_thrown_no_corpse_ragdoll);
		}
		game::self ().set (&qfields::vr_kdt_trial_phase, 2.0f);
		game::self ().set (&qfields::nextthink,
		                   G->time + (qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait) > 0.0f
		                                  ? qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait)
		                                  : 1.20000005f));
		return;
	}
	if (E (G->self)->vr_kdt_trial_mode == qk::VR_KDT_TRIAL_THROWN)
	{
		// (down: its pelvis)
		glm::vec3 now = bi::isragdoll (Ent (tm)) != 0.0f
		                    ? bi::ragdollpoint (Ent (tm), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f)
		                    : E (tm)->origin;
		glm::vec3 moved = now - E (G->self)->vr_kdt_trial_from;
		moved.z = 0.0f;
		int what = E (tm)->vr_kdt_bump == 2.0f
		               ? qstr::down.id ()
		               : (E (tm)->vr_kdt_bump == 1.0f ? qstr::staggers.id () : qstr::stands.id ());
		t0 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_speed);
		bi::dprint (bi::sprintf (qstr::kdtrig_trial_thrown_at_0f_u, t0, E (tm)->classname.bits (), what, qbi::vlen (moved)));
		G->vr_kdt_trial_push = G->vr_kdt_trial_push + qbi::vlen (moved);
		G->vr_kdt_trial_downs = G->vr_kdt_trial_downs + (E (tm)->vr_kdt_bump == 2.0f);
		G->vr_kdt_trial_staggers = G->vr_kdt_trial_staggers + (E (tm)->vr_kdt_bump == 1.0f);
		qc::VR_KdTrig_TestClear ();
		game::self ().set (&qfields::vr_kdt_trial_left, E (G->self)->vr_kdt_trial_left - 1.0f);
		if (E (G->self)->vr_kdt_trial_left > 0.0f)
		{
			game::self ().set (&qfields::vr_kdt_trial_phase, 0.0f);
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			return;
		}
		float tn = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_test_n));
		float t92 = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_speed);
		bi::dprint (bi::sprintf (qstr::kdtrig_test_thrown_0f_u_s,
		                         t92,
		                         G->vr_kdt_trial_downs,
		                         G->vr_kdt_trial_staggers,
		                         (tn - G->vr_kdt_trial_downs) - G->vr_kdt_trial_staggers,
		                         tn,
		                         G->vr_kdt_trial_push / tn));
		Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_NOTARGET));
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->vr_kdt_trial_phase == 0.0f)
	{
		int t93 = qc::VR_KdTrig_TestSpawn (Ent (pl), at).ofs ();
		game::self ().set (&qfields::vr_kdt_trial_mon, Ent (t93));
		game::self ().set (&qfields::vr_kdt_trial_phase, 1.0f);
		game::self ().set (&qfields::nextthink, G->time + 0.600000024f);
		return;
	}
	int m = E (G->self)->vr_kdt_trial_mon.ofs ();
	if (E (G->self)->vr_kdt_trial_phase == 1.0f)
	{
		Ent (m).set (&qfields::vr_kdt_fired, 0.0f);
		qc::VR_KdTrig_TestHit (Ent (pl), Ent (m), E (G->self)->vr_kdt_trial_mode);
		game::self ().set (&qfields::vr_kdt_trial_phase, 2.0f);
		game::self ().set (&qfields::nextthink,
		                   G->time + (qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait) > 0.0f
		                                  ? qbi::cvar_hget (G->cvarh_vr_kdtrig_test_wait)
		                                  : 0.200000003f));
		return;
	}
	float k = E (m)->vr_kdt_fired;
	int ternary_77525 = k != 0.0f ? QI (F (g::vr_kdt_name + game::arrayIndex (k - 1.0f, 9))) : qstr::stands.id ();
	int ternary_77527 = E (m)->vr_knockdown == 1.0f
	                        ? (E (m)->vr_kd_stagger != 0.0f ? qstr::staggering.id () : qstr::down_2.id ())
	                        : (E (m)->vr_knockdown == 2.0f ? qstr::rising.id () : qstr::empty.id ());
	bi::dprint (bi::sprintf (qstr::kdtrig_trial_s_at_v_health,
	                         E (m)->classname.bits (),
	                         E (m)->origin,
	                         E (m)->health,
	                         ternary_77525,
	                         ternary_77527));
	if (k != 0.0f)
	{
		game::self ().set (&qfields::vr_kdt_trial_fired, E (G->self)->vr_kdt_trial_fired + 1.0f);
		t0 = k - 1.0f;
		float t1 = game::at (G->vr_kdt_took, k - 1.0f) + 1.0f;
		game::ref (G->vr_kdt_took, t0) = t1;
	}
	qc::VR_KdTrig_TestClear ();
	game::self ().set (&qfields::vr_kdt_trial_left, E (G->self)->vr_kdt_trial_left - 1.0f);
	if (E (G->self)->vr_kdt_trial_left > 0.0f)
	{
		game::self ().set (&qfields::vr_kdt_trial_phase, 0.0f);
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	float n = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_test_n));
	bi::dprint (bi::sprintf (qstr::kdtrig_test_g_of_g_ledge,
	                         E (G->self)->vr_kdt_trial_fired,
	                         n,
	                         G->vr_kdt_took[0],
	                         G->vr_kdt_took[1],
	                         G->vr_kdt_took[2]));
	bi::dprint (bi::sprintf (qstr::shotgun_g_wounded_g_blow_g,
	                         G->vr_kdt_took[3],
	                         G->vr_kdt_took[4],
	                         G->vr_kdt_took[5],
	                         G->vr_kdt_took[6]));
	bi::remove (G->self);
}

// vr_kdtrig.qc:1669
void VR_KdTrig_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KdTrig_Frame);
	float t2 = F (86398); // (read before written on a path: the VM's slot)
	float t0;
	float want = qbi::cvar_hget (G->cvarh_vr_kdtrig_test);
	if (want < 1.0f)
	{
		return;
	}
	bi::cvar_set (qstr::vr_kdtrig_test, qstr::n0);
	if (!QI (G->vr_kdt_ready))
	{
		qc::VR_KdTrig_Init ();
	}
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!pl)
	{
		return;
	}
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_x);
	v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_y));
	glm::vec3 at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_kdtrig_test_z));
	if (want == 20.0f)
	{
		qc::VR_KdTrig_TestSpawn (Ent (pl), at);
		return;
	}
	// (every monster gone: a clean slate between cases)
	if (want == 22.0f)
	{
		qc::VR_KdTrig_TestClear ();
		return;
	}
	if (want == 21.0f)
	{
		glm::vec3 ahead = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->v_viewangle.y);
		ahead.z = 0.0f;
		qc::VR_KdTrig_TestSpawn (Ent (pl), E (pl)->origin + (qbi::normalize (ahead) * 160.0f));
		return;
	}
	if (want == 12.0f)
	{
		int body = G->world.ofs ();
		float bd = 100000.0f;
		int r = bi::nextent (G->world).ofs ();
		while (frame.turn () && r)
		{
			t0 = bi::isragdoll (Ent (r));
			t2 = (t0 != 0.0f) && (qbi::vlen (E (r)->origin - E (pl)->origin) < bd);
			if (t0 && t2)
			{
				bd = qbi::vlen (E (r)->origin - E (pl)->origin);
				body = r;
			}
			r = bi::nextent (Ent (r)).ofs ();
		}
		int aim = G->world.ofs ();
		float ad = 100000.0f;
		int t = bi::nextent (G->world).ofs ();
		while (frame.turn () && t)
		{
			t0 = t != body;
			if (QI (t0))
			{
				t2 = (float)((int)E (t)->flags & (int)qk::FL_MONSTER);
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
				ad = qbi::vlen (E (t)->origin - E (body)->origin);
				aim = t;
			}
			t = bi::nextent (Ent (t)).ofs ();
		}
		if (QCPP_ENOT (body) || QCPP_ENOT (aim))
		{
			bi::dprint (qstr::kdtrig_test_no_ragdoll_or_no);
			return;
		}
		qc::VR_KdTrig_TestFling (Ent (body), Ent (aim), 12.0f);
		return;
	}
	if (want == 13.0f)
	{
		int dead = qc::VR_KdTrig_TestTarget (Ent (pl)).ofs ();
		if (dead)
		{
			bi::dprint (bi::sprintf (qstr::kdtrig_test_13_s_killed_nl, E (dead)->classname.bits ()));
			qc::T_Damage (Ent (dead), Ent (pl), Ent (pl), E (dead)->health + 1.0f);
		}
		return;
	}
	if (want > 30.0f)
	{
		qc::VR_KdTrig_TestClear ();
		float j = 0.0f;
		while (frame.turn () && (j < qk::VR_KDT_COUNT))
		{
			game::ref (G->vr_kdt_took, j) = 0.0f;
			j = j + 1.0f;
		}
		G->vr_kdt_trial_push = 0.0f;
		G->vr_kdt_trial_downs = 0.0f;
		G->vr_kdt_trial_staggers = 0.0f;
		int c = bi::spawn ().ofs ();
		Ent (c).set (&qfields::classname, qstr::vr_kdtrig_trials);
		Ent (c).set (&qfields::vr_kdt_trial_mode, want - 30.0f);
		Ent (c).set (&qfields::vr_kdt_trial_left, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_test_n)));
		Ent (c).set (&qfields::think, game::Fn (fnum::VR_KdTrig_TrialThink));
		Ent (c).set (&qfields::nextthink, G->time + 0.0500000007f);
		return;
	}
	int best = qc::VR_KdTrig_TestTarget (Ent (pl)).ofs ();
	if (!best)
	{
		bi::dprint (qstr::kdtrig_test_no_live_monster_nl);
		return;
	}
	bi::dprint (bi::sprintf (qstr::kdtrig_test_g_s_0f_units,
	                         want,
	                         E (best)->classname.bits (),
	                         qbi::vlen (E (best)->origin - E (pl)->origin)));
	qc::VR_KdTrig_TestHit (Ent (pl), Ent (best), want);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
