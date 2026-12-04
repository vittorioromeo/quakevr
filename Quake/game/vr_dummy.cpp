// vr_dummy.cpp -- the game code of QuakeC's vr_dummy.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_dummy.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_axestick.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_dummy_board = 2693;
constexpr int classname = 28;
constexpr int vr_dummy_streak_damage = 2688;
constexpr int vr_dummy_lean_x = 2682;
constexpr int vr_dummy_lean_z = 2684;
constexpr int nextthink = 46;
constexpr int vr_dummy_pose_x = 2714;
constexpr int angles = 19;
constexpr int vr_dummy_home_z = 2678;
constexpr int origin_z = 12;
constexpr int target = 90;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Dummy_Facing = 4638;
constexpr int VR_Dummy_ProjectileName = 4639;
constexpr int VR_Dummy_HandName = 4640;
constexpr int VR_Dummy_Speed = 4641;
constexpr int VR_Dummy_Kind = 4642;
constexpr int VR_Dummy_RegionName = 4643;
constexpr int VR_Dummy_Part = 4644;
constexpr int VR_Dummy_HitPoint = 4645;
constexpr int VR_Dummy_FullHealth = 4646;
constexpr int VR_Dummy_Health = 4647;
constexpr int VR_Dummy_Name = 4648;
constexpr int VR_IsDummy = 4649;
constexpr int VR_Dummy_Wanted = 4650;
constexpr int VR_Dummy_Bar = 4651;
constexpr int VR_Dummy_ShowBoard = 4652;
constexpr int VR_Dummy_HealthThink = 4653;
constexpr int VR_Dummy_Hit = 4654;
constexpr int VR_DamageNumber = 4655;
constexpr int VR_Dummy_Victim = 4656;
constexpr int VR_Dummy_Reach = 4657;
constexpr int VR_Dummy_Windup = 4658;
constexpr int VR_Dummy_NextWindup = 4659;
constexpr int VR_Dummy_WindUp = 4660;
constexpr int VR_Dummy_Strike = 4661;
constexpr int VR_Dummy_ReplayEvent = 4662;
constexpr int VR_Dummy_Replay = 4663;
constexpr int VR_Dummy_Attack = 4664;
constexpr int VR_Dummy_AttackFrame = 4665;
constexpr int vr_dummy_pain = 4666;
constexpr int vr_dummy_die = 4667;
constexpr int vr_dummy_think = 4668;
constexpr int VR_Dummy_Setup = 4669;
constexpr int VR_Dummy_Place = 4670;
constexpr int VR_Dummy_Keep = 4671;
constexpr int VR_Dummy_Blocked = 4672;
constexpr int VR_Dummy_Retype = 4673;
constexpr int VR_Dummy_RetypeAll = 4674;
constexpr int VR_Dummy_Return = 4675;
constexpr int VR_Dummy_Die = 4676;
constexpr int VR_Dummy_Killed = 4677;
constexpr int vr_dummy_start = 4678;
constexpr int vr_dummy = 4679;
constexpr int vr_dummy_attack_toggle_show = 4680;
constexpr int vr_dummy_attack_toggle_think = 4681;
constexpr int vr_dummy_attack_toggle_use = 4682;
constexpr int vr_dummy_attack_toggle = 4683;
constexpr int VR_Dummy_Nearest = 4684;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm armour_took_g {61254}; // ", armour took %g"
constexpr game::StrImm at_the_s {61232}; // ", at the %s"
constexpr game::StrImm bash_with_the_s_s {61203}; // "bash with the %s, %s"
constexpr game::StrImm blow {54630}; // "blow"
constexpr game::StrImm body {57788}; // "body"
constexpr game::StrImm c {61236}; // "%c"
constexpr game::StrImm caught_and_thrown_s {61221}; // "caught and thrown %s"
constexpr game::StrImm corpse_of_s {61251}; // "corpse of %s"
constexpr game::StrImm counter_s_x_2f {61204}; // "counter %s (x%.2f)"
constexpr game::StrImm crate_piece {61252}; // "crate piece"
constexpr game::StrImm d_hits_g {61242}; // " [%d hits: %g]"
constexpr game::StrImm d_pellet_s {61227}; // ", %d pellet%s"
constexpr game::StrImm damage_g_to_s_s_s {61255}; // "Damage: %g to %s%s - %s%s\n"
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm deflected_s {61224}; // "deflected %s"
constexpr game::StrImm discharge {61201}; // "discharge"
constexpr game::StrImm dissolution_of_eternity {61235}; // "Dissolution of Eternity"
constexpr game::StrImm dummy_attacks_off {61274}; // "Dummy attacks OFF"
constexpr game::StrImm dummy_attacks_on {61275}; // "Dummy attacks ON"
constexpr game::StrImm dummy_attacks_on_a_blow_of {61276}; // "Dummy attacks on: a blow of %g every %g s (give or take %..."
constexpr game::StrImm dummy_g_damage_s_s_s {61249}; // "Dummy: %g damage - %s%s%s%s%s\n"
constexpr game::StrImm dummy_killed_as_its_enemy_s {61271}; // "dummy: killed as its enemy, %s (%g health before the blow..."
constexpr game::StrImm dummy_misses_nobody_within_reach_2f {61261}; // "dummy: misses: nobody within reach (%.2f)\n"
constexpr game::StrImm dummy_nl_attacks_nl_off {61273}; // "dummy\nattacks\noff"
constexpr game::StrImm dummy_nl_attacks_nl_on {61272}; // "dummy\nattacks\non"
constexpr game::StrImm dummy_stands_as_s_s_nl {61269}; // "dummy: stands as %s (%s)\n"
constexpr game::StrImm dummy_strikes_s_for_g_0f {61265}; // "dummy: strikes %s for %g, %.0f units away%s (%.2f)\n"
constexpr game::StrImm dummy_winds_up_s_2f_nl {61258}; // "dummy: winds up%s (%.2f)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explosion_s {61200}; // "explosion: %s"
constexpr game::StrImm fire {55238}; // "fire"
constexpr game::StrImm g_left_s {61253}; // " (%g left%s)"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm grappling_hook {61188}; // "grappling hook"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm headbutt_1f_m_s_x_2f {61202}; // "headbutt, %.1f m/s (x%.2f)"
constexpr game::StrImm health_g_g_s {61246}; // " - health %g/%g%s"
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm hit {53771}; // "hit"
constexpr game::StrImm hitscan {61214}; // "hitscan"
constexpr game::StrImm hook {54432}; // "hook"
constexpr game::StrImm killed {61247}; // " - killed"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm laser {55220}; // "laser"
constexpr game::StrImm lava_nail {58142}; // "lava nail"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm legs {61226}; // "legs"
constexpr game::StrImm limb {58042}; // "limb"
constexpr game::StrImm main_hand {55897}; // "main hand"
constexpr game::StrImm melee {55239}; // "melee"
constexpr game::StrImm melee_s_s_1f_m_s {61211}; // "melee: %s, %s, %.1f m/s (x%.2f)"
constexpr game::StrImm minigrenade {55217}; // "MiniGrenade"
constexpr game::StrImm miss {61022}; // "miss"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm monster {57159}; // "monster_"
constexpr game::StrImm multi_grenade {54683}; // "multi-grenade"
constexpr game::StrImm multi_rocket {61184}; // "multi-rocket"
constexpr game::StrImm multigrenade {54666}; // "MultiGrenade"
constexpr game::StrImm multirocket {55216}; // "MultiRocket"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm off_hand {55896}; // "off hand"
constexpr game::StrImm one_hand {54525}; // "one hand"
constexpr game::StrImm parried {61263}; // "parried"
constexpr game::StrImm parried_with_the_arms {61264}; // "parried with the arms"
constexpr game::StrImm plasma {53560}; // "plasma"
constexpr game::StrImm plasma_bolt {61187}; // "plasma bolt"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_soldier_mdl {55480}; // "progs/soldier.mdl"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm proximity_mine {61185}; // "proximity mine"
constexpr game::StrImm replay {61259}; // " (replay)"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm s {54571}; // "s"
constexpr game::StrImm s_2 {61266}; // ": %s"
constexpr game::StrImm s_counter_x_2f {61212}; // "%s, counter x%.2f"
constexpr game::StrImm s_d_head_x_2f {61228}; // "%s, %d head (x%.2f)"
constexpr game::StrImm s_d_legs_x_2f {61230}; // "%s, %d legs (x%.2f)"
constexpr game::StrImm s_d_limb_x_2f {61229}; // "%s, %d limb (x%.2f)"
constexpr game::StrImm s_exhausted_damage_x_2f_knockback {61205}; // "%s, exhausted (damage x%.2f, knockback x%.2f)"
constexpr game::StrImm s_exhausted_x_2f {61213}; // "%s, exhausted x%.2f"
constexpr game::StrImm s_nl_killed_nl_stands_again {61238}; // "%s\nkilled\n(stands again)"
constexpr game::StrImm s_nl_s_nl_g_g {61240}; // "%s\n%s\n%g / %g"
constexpr game::StrImm s_of_s {61225}; // "%s of %s"
constexpr game::StrImm s_s {61208}; // "%s (%s)"
constexpr game::StrImm s_s_2 {60272}; // "%s, %s"
constexpr game::StrImm s_s_3 {61243}; // " - %s (%s)"
constexpr game::StrImm s_s_attack {61216}; // "%s's attack"
constexpr game::StrImm s_with_a_box_in_hand {61209}; // "%s with a box in hand"
constexpr game::StrImm s_with_s {61210}; // "%s with %s"
constexpr game::StrImm s_x_2f {61231}; // ", %s (x%.2f)"
constexpr game::StrImm scourge_of_armagon {61234}; // "Scourge of Armagon"
constexpr game::StrImm shove_with_both_hands {61207}; // "shove with both hands"
constexpr game::StrImm shove_with_the_s {61206}; // "shove with the %s"
constexpr game::StrImm something {61190}; // "something"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm strike {54500}; // "strike"
constexpr game::StrImm super_nail {61186}; // "super nail"
constexpr game::StrImm the_blow_in_2f_s {61260}; // ", the blow in %.2f s"
constexpr game::StrImm thrown_box_s_1f_m_s {61223}; // "thrown box (%s), %.1f m/s"
constexpr game::StrImm thrown_s {61189}; // "thrown %s"
constexpr game::StrImm thrown_s_1f_m_s {61222}; // "thrown %s, %.1f m/s"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm thrown_weapon_s_1f_m_s {61217}; // "thrown weapon: %s, %.1f m/s"
constexpr game::StrImm training_dummy {61268}; // "training dummy"
constexpr game::StrImm training_dummy_s_nl_damage_in {61239}; // "Training dummy: %s\n(damage in the console)"
constexpr game::StrImm training_dummy_the_s_needs_s {61233}; // "Training dummy: the %s needs %s; a grunt instead\n"
constexpr game::StrImm two_hands {53828}; // "two hands"
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_dummy_attacks {51949}; // "vr_dummy_attacks"
constexpr game::StrImm vr_dummy_gibbed {61270}; // "vr_dummy_gibbed"
constexpr game::StrImm vr_dummy_windup_wav {61256}; // "vr/dummy_windup.wav"
constexpr game::StrImm was_beaten_by_the_training_dummy {61262}; // "was beaten by the training dummy"
constexpr game::StrImm weapon_fire_s {61215}; // "weapon fire: %s"
constexpr game::StrImm windup {61257}; // "windup"
constexpr game::StrImm would_behead {61244}; // "would behead"
constexpr game::StrImm would_kill {61248}; // " - would kill"
constexpr game::StrImm would_not_behead {61245}; // "would not behead"
constexpr game::StrImm you {55862}; // "you"
constexpr game::StrImm yourself {61250}; // "yourself"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_dummy.qc:76
glm::vec3 VR_Dummy_Facing (Ent e)
{
	const FnFrame frame (fnum::VR_Dummy_Facing);
	// return e.vr_dummy_angles + '0 1 0' * e.vr_dummy_turn;
	return E (e)->vr_dummy_angles + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (e)->vr_dummy_turn);
}

// vr_dummy.qc:85
Str VR_Dummy_ProjectileName (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_ProjectileName);
	int c, ternary;
	// string c = e.classname;
	c = E (e)->classname.id ();
	// if(c == "missile")           { return "rocket"; }
	if (QCPP_SEQ (c, qstr::missile))
	{
		return qstr::rocket;
	}
	// if(c == "MultiRocket")       { return "multi-rocket"; }
	if (QCPP_SEQ (c, qstr::multirocket))
	{
		return qstr::multi_rocket;
	}
	// if(c == "grenade")           { return "grenade"; }
	if (QCPP_SEQ (c, qstr::grenade))
	{
		return qstr::grenade;
	}
	// if(c == "MiniGrenade" || c == "MultiGrenade") { return "multi-grenade"; }
	if (QCPP_SEQ (c, qstr::minigrenade) || QCPP_SEQ (c, qstr::multigrenade))
	{
		return qstr::multi_grenade;
	}
	// if(c == "proximity_grenade") { return "proximity mine"; }
	if (QCPP_SEQ (c, qstr::proximity_grenade))
	{
		return qstr::proximity_mine;
	}
	// if(c == "spike")             { return e.touch == superspike_touch ? "super nail" : "nail"; }
	if (QCPP_SEQ (c, qstr::spike))
	{
		if (E (e)->touch == G->superspike_touch)
		{
			ternary = qstr::super_nail.id ();
			return Str (ternary);
		}
		ternary = qstr::nail.id ();
		return Str (ternary);
	}
	// if(c == "lava_spike")        { return "lava nail"; }
	if (QCPP_SEQ (c, qstr::lava_spike))
	{
		return qstr::lava_nail;
	}
	// if(c == "vr_burn")           { return "fire"; }
	if (QCPP_SEQ (c, qstr::vr_burn))
	{
		return qstr::fire;
	}
	// if(c == "plasma")            { return "plasma bolt"; }
	if (QCPP_SEQ (c, qstr::plasma))
	{
		return qstr::plasma_bolt;
	}
	// if(c == "hiplaser")          { return "laser"; }
	if (QCPP_SEQ (c, qstr::hiplaser))
	{
		return qstr::laser;
	}
	// if(c == "hook")              { return "grappling hook"; }
	if (QCPP_SEQ (c, qstr::hook))
	{
		return qstr::grappling_hook;
	}
	// if(c == "thrown_weapon")     { return sprintf("thrown %s", e.netname); }
	if (QCPP_SEQ (c, qstr::thrown_weapon))
	{
		return bi::sprintf (qstr::thrown_s, E (e)->netname.bits ());
	}
	// if(c == "")                  { return "something"; }
	if (QCPP_SEQ (c, qstr::empty))
	{
		return qstr::something;
	}
	// return c;
	return Str (c);
}

// vr_dummy.qc:104
Str VR_Dummy_HandName (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_HandName);
	int ternary;
	if (xHand == qc::VR_HAND_FOOT)
	{
		return Str (PR_SetEngineString ("foot")); // (kickmelee2: the kick's foot)
	}
	// return xHand == cVR_OffHand ? "off hand" : "main hand";
	if (xHand == G->cVR_OffHand)
	{
		ternary = qstr::off_hand.id ();
		return Str (ternary);
	}
	ternary = qstr::main_hand.id ();
	return Str (ternary);
}

// vr_dummy.qc:110
float VR_Dummy_Speed (Ent e)
{
	const FnFrame frame (fnum::VR_Dummy_Speed);
	float t0;
	// return vlen(e.velocity) / VRMetersToUnits();
	t0 = qbi::vlen (E (e)->velocity);
	t0 = t0 / qc::VRMetersToUnits ();
	return t0;
}

// vr_dummy.qc:116
Str VR_Dummy_Kind (Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Kind);
	float lunge, threshold, ternary_77512, ternary_77513, wid, t6, t9, t12, t20, t21;
	int ternary, bash, ternary_77514, ternary_77515, ternary_77516, shove, ternary_77518, ternary_77519, ternary_77520,
	    b, what, weapon, ternary_77526, gib, ternary_77528;
	glm::vec3 orange, cyan;
	// vector orange = '1 0.6 0.15';
	orange = glm::vec3 (1.0f, 0.600000024f, 0.150000006f);
	// vector cyan = '0.4 0.9 1';
	cyan = glm::vec3 (0.400000006f, 0.899999976f, 1.0f);
	// vr_dummy_colour = '1 1 1';
	G->vr_dummy_colour = glm::vec3 (1.0f, 1.0f, 1.0f);
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// vr_dummy_colour = '1 0.35 0.25';
		G->vr_dummy_colour = glm::vec3 (1.0f, 0.349999994f, 0.25f);
		// if(inflictor == attacker)
		if (inflictor == attacker)
		{
			// return sprintf("explosion: %s", (attacker.flags & FL_CLIENT) ? "discharge" : attacker.classname);
			if ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				ternary = qstr::discharge.id ();
			}
			else
			{
				ternary = E (attacker)->classname.id ();
			}
			return bi::sprintf (qstr::explosion_s, ternary);
		}
		// return sprintf("explosion: %s", VR_Dummy_ProjectileName(inflictor));
		I (OFS_RETURN) = qc::VR_Dummy_ProjectileName (inflictor).id ();
		return bi::sprintf (qstr::explosion_s, F (OFS_RETURN));
	}
	// if(hit_kind == QVR_HITKIND_HEADBUTT)
	if (G->hit_kind == G->VR_ATT_DAGGER_)
	{
		// vr_dummy_colour = orange;
		G->vr_dummy_colour = orange;
		// float lunge = vlen(attacker.headbutt_max_vec);
		lunge = qbi::vlen (E (attacker)->headbutt_max_vec);
		// float threshold = max(0.3, cvar_hget(cvarh_vr_headbutt_speed));
		threshold = qbi::max_ (0.300000012f, qbi::cvar_hget (G->cvarh_vr_headbutt_speed));
		// return sprintf("headbutt, %.1f m/s (x%.2f)", lunge, min(3, lunge / threshold));
		F (OFS_RETURN) = qbi::min_ (3.0f, lunge / threshold);
		return bi::sprintf (qstr::headbutt_1f_m_s_x_2f, lunge, F (OFS_RETURN));
	}
	// if(hit_kind == QVR_HITKIND_BASH)
	if (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// vr_dummy_colour = orange;
		G->vr_dummy_colour = orange;
		// WeaponNameOf(VRGetEntWeapon(attacker, hit_hand >= 0 ? hit_hand : cVR_MainHand),
		if (G->hit_hand >= 0.0f)
		{
			ternary_77512 = G->hit_hand;
		}
		else
		{
			ternary_77512 = G->TRUE_;
		}
		t6 = (E (attacker)->weapon * (ternary_77512 != G->cVR_OffHand)) +
		     (E (attacker)->weapon2 * (ternary_77512 == G->cVR_OffHand));
		// VRGetEntWeaponFlags(attacker, hit_hand >= 0 ? hit_hand : cVR_MainHand)),
		if (G->hit_hand >= 0.0f)
		{
			ternary_77513 = G->hit_hand;
		}
		else
		{
			ternary_77513 = G->TRUE_;
		}
		// vr_bash_both ? "two hands" : "one hand");
		t9 = qc::WeaponNameOf (t6,
		                       (E (attacker)->weaponflags * (ternary_77513 != G->cVR_OffHand)) +
		                           (E (attacker)->weaponflags2 * (ternary_77513 == G->cVR_OffHand)))
		         .bits ();
		if (G->vr_bash_both != 0.0f)
		{
			ternary_77514 = qstr::two_hands.id ();
		}
		else
		{
			ternary_77514 = qstr::one_hand.id ();
		}
		bash = bi::sprintf (qstr::bash_with_the_s_s, t9, ternary_77514).id ();
		// bash = vr_bash_counter ? sprintf("counter %s (x%.2f)", bash, vr_bash_counter) : bash;
		if (G->vr_bash_counter != 0.0f)
		{
			t6 = bi::sprintf (qstr::counter_s_x_2f, bash, G->vr_bash_counter).bits ();
			ternary_77515 = QI (t6);
		}
		else
		{
			ternary_77515 = bash;
		}
		bash = ternary_77515;
		// return vr_bash_exhaust_dmg > 0 ? sprintf("%s, exhausted (damage x%.2f, knockback x%.2f)", bash, vr_bash_exhaust_dmg,
		if (G->vr_bash_exhaust_dmg > 0.0f)
		{
			// vr_bash_exhaust_push) : bash;
			t6 = bi::sprintf (qstr::s_exhausted_damage_x_2f_knockback, bash, G->vr_bash_exhaust_dmg, G->vr_bash_exhaust_push)
			         .bits ();
			ternary_77516 = QI (t6);
			return Str (ternary_77516);
		}
		ternary_77516 = bash;
		return Str (ternary_77516);
	}
	// if(hit_kind == QVR_HITKIND_SHOVE)
	if (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// vr_dummy_colour = orange;
		G->vr_dummy_colour = orange;
		// string shove = hit_hand >= 0 ? sprintf("shove with the %s", VR_Dummy_HandName(hit_hand)) : "shove with both hands";
		if (G->hit_hand >= 0.0f)
		{
			I (OFS_RETURN) = qc::VR_Dummy_HandName (G->hit_hand).id ();
			t6 = bi::sprintf (qstr::shove_with_the_s, F (OFS_RETURN)).bits ();
			ternary_77518 = QI (t6);
		}
		else
		{
			ternary_77518 = qstr::shove_with_both_hands.id ();
		}
		shove = ternary_77518;
		// shove = vr_bash_counter ? sprintf("counter %s (x%.2f)", shove, vr_bash_counter) : shove;
		if (G->vr_bash_counter != 0.0f)
		{
			t6 = bi::sprintf (qstr::counter_s_x_2f, shove, G->vr_bash_counter).bits ();
			ternary_77519 = QI (t6);
		}
		else
		{
			ternary_77519 = shove;
		}
		shove = ternary_77519;
		// return vr_bash_exhaust_dmg > 0 ? sprintf("%s, exhausted (damage x%.2f, knockback x%.2f)", shove, vr_bash_exhaust_dmg,
		if (G->vr_bash_exhaust_dmg > 0.0f)
		{
			// vr_bash_exhaust_push) : shove;
			t6 = bi::sprintf (qstr::s_exhausted_damage_x_2f_knockback, shove, G->vr_bash_exhaust_dmg, G->vr_bash_exhaust_push)
			         .bits ();
			ternary_77520 = QI (t6);
			return Str (ternary_77520);
		}
		ternary_77520 = shove;
		return Str (ternary_77520);
	}
	// if(hit_kind == QVR_HITKIND_MELEE)
	if (G->hit_kind == G->TRUE_)
	{
		// vr_dummy_colour = orange;
		G->vr_dummy_colour = orange;
		// float wid = VRGetEntWeapon(attacker, hit_hand);
		wid = (E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
		      (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand));
		if (G->hit_hand == qc::VR_HAND_FOOT)
		{
			wid = 0.0f; // (kickmelee2: the kick's foot, unarmed)
		}
		// entity oldSelf = self;
		// self = attacker;
		{
			const SelfScope selfScope (attacker);
			// entity b = VR_Blow(hit_hand);
			b = qc::VR_Blow (game::self (), G->hit_hand).ofs ();
			// self = oldSelf;
		}
		// string what = VR_Melee_KindName(b.mh_kind, b.mh_thing);
		what = qc::VR_Melee_KindName (E (b)->mh_kind, E (b)->mh_thing).id ();
		// if(b.mh_way != "")
		if (QI (QCPP_SNE (E (b)->mh_way, qstr::empty)))
		{
			// what = sprintf("%s (%s)", what, b.mh_way);
			what = bi::sprintf (qstr::s_s, what, E (b)->mh_way.bits ()).id ();
		}
		// if(wid == WID_FIST)
		if (wid == 0.0f)
		{
			// if(VR_Carry_IsHolding(attacker, hit_hand))
			t12 = qc::VR_Carry_IsHolding (attacker, G->hit_hand) != 0.0f;
			if (QI (t12))
			{
				// what = sprintf("%s with a box in hand", what);
				// blades2: a blade carried (the loose bayonet) is named as one: its thrust is a blade's stab, not a fist's
				const Ent held = qc::VR_Carry_Held (attacker, G->hit_hand);
				if (held != G->world && qvr::axestick::bladeHow (held.ed ()) > 0)
					what = bi::sprintf (qstr::s_with_s, what, game::Str::engine ("a loose blade in hand").bits ()).id ();
				else
					what = bi::sprintf (qstr::s_with_a_box_in_hand, what).id ();
			}
			// else
			// what = sprintf("%s, %s", WeaponIdToWeaponName(wid), what);
		}
		else
		{
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (wid).id ();
			what = bi::sprintf (qstr::s_s_2, F (OFS_RETURN), what).id ();
			// if(b.mh_part != "")
		}
		if (QI (QCPP_SNE (E (b)->mh_part, qstr::empty)))
		{
			// what = sprintf("%s with %s", what, b.mh_part);
			what = bi::sprintf (qstr::s_with_s, what, E (b)->mh_part.bits ()).id ();
		}
		// what = sprintf("melee: %s, %s, %.1f m/s (x%.2f)", what, VR_Dummy_HandName(hit_hand), b.mh_dmgspeed, b.mh_strength);
		I (OFS_RETURN) = qc::VR_Dummy_HandName (G->hit_hand).id ();
		what = bi::sprintf (qstr::melee_s_s_1f_m_s, what, F (OFS_RETURN), E (b)->mh_dmgspeed, E (b)->mh_strength).id ();
		// if(b.mh_counter > 0)
		if (E (b)->mh_counter > 0.0f)
		{
			// what = sprintf("%s, counter x%.2f", what, b.mh_counter); // after a parry (vr_counter)
			what = bi::sprintf (qstr::s_counter_x_2f, what, E (b)->mh_counter).id ();
		}
		// if(b.mh_exhaust > 0)
		if (E (b)->mh_exhaust > 0.0f)
		{
			// what = sprintf("%s, exhausted x%.2f", what, b.mh_exhaust); // short of stamina (vr_strike_stamina)
			what = bi::sprintf (qstr::s_exhausted_x_2f, what, E (b)->mh_exhaust).id ();
		}
		// return what;
		return Str (what);
	}
	// if(hit_kind == QVR_HITKIND_SHOT)
	if (G->hit_kind == G->AID_LAVA_NAILS_)
	{
		// string weapon = hit_weapon;
		weapon = G->hit_weapon.id ();
		// if(weapon == "")
		if (QCPP_SEQ (weapon, qstr::empty))
		{
			// weapon = hit_hand >= 0 ? WeaponNameOf(VRGetEntWeapon(attacker, hit_hand), VRGetEntWeaponFlags(attacker, hit_hand)) : "hitscan";
			if (G->hit_hand >= 0.0f)
			{
				t20 = (E (attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) +
				      (E (attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand));
				t20 = qc::WeaponNameOf (t20,
				                        (E (attacker)->weaponflags * (G->hit_hand != G->cVR_OffHand)) +
				                            (E (attacker)->weaponflags2 * (G->hit_hand == G->cVR_OffHand)))
				          .bits ();
				ternary_77526 = QI (t20);
			}
			else
			{
				ternary_77526 = qstr::hitscan.id ();
			}
			weapon = ternary_77526;
		}
		// return sprintf("weapon fire: %s", weapon);
		return bi::sprintf (qstr::weapon_fire_s, weapon);
	}
	// if(isVRMelee)
	if (isVRMelee != 0.0f)
	{
		// vr_dummy_colour = orange;
		G->vr_dummy_colour = orange;
		// return "melee"; // a flat-screen player's swing
		return qstr::melee;
	}
	// if(inflictor == attacker || inflictor == world)
	if ((inflictor == attacker) || (inflictor == G->world))
	{
		// if(attacker.flags & FL_CLIENT)
		if ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// return "hit";
			return qstr::hit;
		}
		// return sprintf("%s's attack", attacker.classname);
		return bi::sprintf (qstr::s_s_attack, E (attacker)->classname.bits ());
	}
	// if(inflictor.classname == "thrown_weapon")
	if (QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon))
	{
		// vr_dummy_colour = cyan;
		G->vr_dummy_colour = cyan;
		// return sprintf("thrown weapon: %s, %.1f m/s", inflictor.netname, VR_Dummy_Speed(inflictor));
		F (OFS_RETURN) = qc::VR_Dummy_Speed (inflictor);
		return bi::sprintf (qstr::thrown_weapon_s_1f_m_s, E (inflictor)->netname.bits (), F (OFS_RETURN));
	}
	// if(inflictor.vr_grenade && inflictor.vr_gren_set && !inflictor.vr_deflect_time && (attacker.flags & FL_CLIENT))
	t20 = E (inflictor)->vr_grenade;
	t21 = E (inflictor)->vr_gren_set;
	t20 = t20 && t21;
	if (QI (t20))
	{
		t21 = !E (inflictor)->vr_deflect_time;
	}
	t20 = t20 && t21;
	if (QI (t20))
	{
		t21 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t20 && t21)
	{
		// vr_dummy_colour = '0.5 1 0.5';
		G->vr_dummy_colour = glm::vec3 (0.5f, 1.0f, 0.5f);
		// return sprintf("caught and thrown %s", inflictor.classname); // (vr_grenade.qc; before a thrown box's)
		return bi::sprintf (qstr::caught_and_thrown_s, E (inflictor)->classname.bits ());
	}
	// if(inflictor.vr_gib)
	if (E (inflictor)->vr_gib != 0.0f)
	{
		// vr_dummy_colour = cyan;
		G->vr_dummy_colour = cyan;
		// string gib = substring(inflictor.classname, 0, 8) == "monster_" ? "head" : "gib";
		t20 = QCPP_SEQ (bi::substring (E (inflictor)->classname, 0.0f, 8.0f).id (), qstr::monster);
		if (QI (t20))
		{
			ternary_77528 = qstr::head.id ();
		}
		else
		{
			ternary_77528 = qstr::gib.id ();
		}
		gib = ternary_77528;
		// return sprintf("thrown %s, %.1f m/s", gib, VR_Dummy_Speed(inflictor));
		F (OFS_RETURN) = qc::VR_Dummy_Speed (inflictor);
		return bi::sprintf (qstr::thrown_s_1f_m_s, gib, F (OFS_RETURN));
	}
	// if(inflictor.carry_use && !inflictor.vr_grenade)
	t20 = E (inflictor)->carry_use.bits ();
	if (QI (t20))
	{
		t21 = !E (inflictor)->vr_grenade;
	}
	if (t20 && t21)
	{
		// vr_dummy_colour = cyan;
		G->vr_dummy_colour = cyan;
		// return sprintf("thrown box (%s), %.1f m/s", inflictor.classname, VR_Dummy_Speed(inflictor));
		F (OFS_RETURN) = qc::VR_Dummy_Speed (inflictor);
		return bi::sprintf (qstr::thrown_box_s_1f_m_s, E (inflictor)->classname.bits (), F (OFS_RETURN));
	}
	// if(inflictor.vr_deflect_time > 0 && (attacker.flags & FL_CLIENT))
	if (E (inflictor)->vr_deflect_time > 0.0f && (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_))
	{
		// vr_dummy_colour = '0.5 1 0.5';
		G->vr_dummy_colour = glm::vec3 (0.5f, 1.0f, 0.5f);
		// return sprintf("deflected %s", inflictor.classname);
		return bi::sprintf (qstr::deflected_s, E (inflictor)->classname.bits ());
	}
	// if(attacker.flags & FL_CLIENT)
	if ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return sprintf("weapon fire: %s", VR_Dummy_ProjectileName(inflictor));
		I (OFS_RETURN) = qc::VR_Dummy_ProjectileName (inflictor).id ();
		return bi::sprintf (qstr::weapon_fire_s, F (OFS_RETURN));
	}
	// return sprintf("%s of %s", VR_Dummy_ProjectileName(inflictor), attacker.classname);
	I (OFS_RETURN) = qc::VR_Dummy_ProjectileName (inflictor).id ();
	return bi::sprintf (qstr::s_of_s, F (OFS_RETURN), E (attacker)->classname.bits ());
}

// vr_dummy.qc:268
Str VR_Dummy_RegionName (float xRegion)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_RegionName);
	// if(xRegion == 1) { return "head"; }
	if (xRegion == 1.0f)
	{
		return qstr::head;
	}
	// if(xRegion == 2) { return "limb"; }
	if (xRegion == 2.0f)
	{
		return qstr::limb;
	}
	// if(xRegion == 3) { return "legs"; }
	if (xRegion == 3.0f)
	{
		return qstr::legs;
	}
	// return "body";
	return qstr::body;
}

// vr_dummy.qc:277
Str VR_Dummy_Part (Ent targ, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Part);
	float region, t0;
	int s, ternary;
	bool t1;
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return "";
		return qstr::empty;
	}
	// if(VR_Hit_Pellets() > 0)
	t0 = qc::VR_Hit_Pellets () > 0.0f;
	if (QI (t0))
	{
		// string s = sprintf(", %d pellet%s", VR_Hit_Pellets(), VR_Hit_Pellets() == 1 ? "" : "s");
		t0 = qc::VR_Hit_Pellets ();
		t1 = qc::VR_Hit_Pellets () == 1.0f;
		if (t1)
		{
			ternary = qstr::empty.id ();
		}
		else
		{
			ternary = qstr::s.id ();
		}
		s = bi::sprintf (qstr::d_pellet_s, t0, ternary).id ();
		// if(hit_pelparts_x > 0)
		if (G->hit_pelparts.x > 0.0f)
		{
			// s = sprintf("%s, %d head (x%.2f)", s, hit_pelparts_x, PositionalDamageFactor(1));
			F (OFS_RETURN) = qc::PositionalDamageFactor (1.0f);
			s = bi::sprintf (qstr::s_d_head_x_2f, s, G->hit_pelparts.x, F (OFS_RETURN)).id ();
			// vr_dummy_colour = '1 0.85 0.2';
			G->vr_dummy_colour = glm::vec3 (1.0f, 0.850000024f, 0.200000003f);
		}
		// if(hit_pelparts_y > 0)
		if (G->hit_pelparts.y > 0.0f)
		{
			// s = sprintf("%s, %d limb (x%.2f)", s, hit_pelparts_y, PositionalDamageFactor(2));
			F (OFS_RETURN) = qc::PositionalDamageFactor (2.0f);
			s = bi::sprintf (qstr::s_d_limb_x_2f, s, G->hit_pelparts.y, F (OFS_RETURN)).id ();
		}
		// if(hit_pelparts_z > 0)
		if (G->hit_pelparts.z > 0.0f)
		{
			// s = sprintf("%s, %d legs (x%.2f)", s, hit_pelparts_z, PositionalDamageFactor(3));
			F (OFS_RETURN) = qc::PositionalDamageFactor (3.0f);
			s = bi::sprintf (qstr::s_d_legs_x_2f, s, G->hit_pelparts.z, F (OFS_RETURN)).id ();
		}
		// return s;
		return Str (s);
	}
	// if(isVRMelee || hit_kind == QVR_HITKIND_BASH || hit_kind == QVR_HITKIND_SHOVE)
	if ((isVRMelee || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)) ||
	    (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// if(VR_Hit_On(targ) && hit_zone >= 0)
		t0 = qc::VR_Hit_On (targ);
		if (t0 && (G->hit_zone >= 0.0f))
		{
			// if(hit_zone == VR_REGION_HEAD)
			if (G->hit_zone == 1.0f)
			{
				// vr_dummy_colour = '1 0.85 0.2';
				G->vr_dummy_colour = glm::vec3 (1.0f, 0.850000024f, 0.200000003f);
			}
			// return sprintf(", %s (x%.2f)", VR_Dummy_RegionName(hit_zone), PositionalDamageFactor(hit_zone));
			t0 = qc::VR_Dummy_RegionName (G->hit_zone).bits ();
			F (OFS_RETURN) = qc::PositionalDamageFactor (G->hit_zone);
			return bi::sprintf (qstr::s_x_2f, t0, F (OFS_RETURN));
		}
		// if(hit_pos != '0 0 0' && hit_dir != '0 0 0')
		if (qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)) && qvne (G->hit_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// float region = PositionalRegion(targ, hit_pos, hit_dir);
			region = qc::PositionalRegion (targ, G->hit_pos, G->hit_dir);
			// if(region >= 0)
			if (region >= 0.0f)
			{
				// return sprintf(", at the %s", VR_Dummy_RegionName(region));
				I (OFS_RETURN) = qc::VR_Dummy_RegionName (region).id ();
				return bi::sprintf (qstr::at_the_s, F (OFS_RETURN));
			}
			// return "";
		}
		return qstr::empty;
	}
	// if(VR_Hit_On(targ) && hit_zone >= 0)
	t0 = qc::VR_Hit_On (targ);
	if (t0 && (G->hit_zone >= 0.0f))
	{
		// if(hit_zone == VR_REGION_HEAD)
		if (G->hit_zone == 1.0f)
		{
			// vr_dummy_colour = '1 0.85 0.2';
			G->vr_dummy_colour = glm::vec3 (1.0f, 0.850000024f, 0.200000003f);
		}
		// return sprintf(", %s (x%.2f)", VR_Dummy_RegionName(hit_zone), PositionalDamageFactor(hit_zone));
		t0 = qc::VR_Dummy_RegionName (G->hit_zone).bits ();
		F (OFS_RETURN) = qc::PositionalDamageFactor (G->hit_zone);
		return bi::sprintf (qstr::s_x_2f, t0, F (OFS_RETURN));
	}
	// return "";
	return qstr::empty;
}

// vr_dummy.qc:342
glm::vec3 VR_Dummy_HitPoint (Ent targ, Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_HitPoint);
	glm::vec3 p;
	bool t3;
	// if(hit_kind != QVR_HITKIND_NONE && hit_pos != '0 0 0')
	if ((G->hit_kind != G->cVR_OffHand) && qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// p = hit_pos;
		p = G->hit_pos;
		// else if(VR_Hit_On(targ))
	}
	else
	{
		t3 = qc::VR_Hit_On (targ) != 0.0f;
		if (t3)
		{
			// p = hit_at;
			p = G->hit_at;
			// else if(inflictor != attacker && inflictor != world)
		}
		else if ((inflictor != attacker) && (inflictor != G->world))
		{
			// p = inflictor.origin;
			p = E (inflictor)->origin;
			// else
			// p = attacker.origin + attacker.view_ofs;
		}
		else
		{
			p = E (attacker)->origin + E (attacker)->view_ofs;
			// p_x = min(targ.absmax_x, max(targ.absmin_x, p_x));
		}
	}
	p.x = qbi::min_ (E (targ)->absmax.x, qbi::max_ (E (targ)->absmin.x, p.x));
	// p_y = min(targ.absmax_y, max(targ.absmin_y, p_y));
	p.y = qbi::min_ (E (targ)->absmax.y, qbi::max_ (E (targ)->absmin.y, p.y));
	// p_z = min(targ.absmax_z, max(targ.absmin_z, p_z));
	p.z = qbi::min_ (E (targ)->absmax.z, qbi::max_ (E (targ)->absmin.z, p.z));
	// return p;
	return p;
}

// vr_dummy.qc:372
float VR_Dummy_FullHealth (Ent d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_FullHealth);
	float h, ternary;
	// float h = cvar_hget(cvarh_vr_dummy_health);
	h = qbi::cvar_hget (G->cvarh_vr_dummy_health);
	// return h < 1 ? d.vr_dummy_own_health : rint(h); // (the menu: its leftmost step, Its Own, -1 or 0)
	if (h < 1.0f)
	{
		ternary = E (d)->vr_dummy_own_health;
		return ternary;
	}
	ternary = qbi::rint (h);
	return ternary;
}

// vr_dummy.qc:379
void VR_Dummy_Health (Ent d)
{
	const FnFrame frame (fnum::VR_Dummy_Health);
	float full;
	// float full = VR_Dummy_FullHealth(d);
	full = qc::VR_Dummy_FullHealth (d);
	// if(full != d.vr_dummy_hpmax)
	if (full != E (d)->vr_dummy_hpmax)
	{
		// d.vr_dummy_hpmax = full;
		d.set (&qfields::vr_dummy_hpmax, full);
		// d.vr_dummy_hp = full;
		d.set (&qfields::vr_dummy_hp, full);
	}
	// };
}

// vr_dummy.qc:390
Str VR_Dummy_Name (Ent d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Name);
	// VR_Dummy_Type(d.vr_dummy_enemy);
	qc::VR_Dummy_Type (E (d)->vr_dummy_enemy);
	// return vr_dt_name;
	return G->vr_dt_name;
}

// vr_dummy.qc:397
float VR_IsDummy (Ent e)
{
	const FnFrame frame (fnum::VR_IsDummy);
	// return e.vr_dummy_kind > 0;
	return E (e)->vr_dummy_kind > 0.0f;
}

// vr_dummy.qc:405
float VR_Dummy_Wanted ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Wanted);
	float t, t0;
	int ternary, ternary_77501;
	// float t = rint(cvar_hget(cvarh_vr_dummy_type));
	t = qbi::rint (qbi::cvar_hget (G->cvarh_vr_dummy_type));
	// if(t < 0 || t >= VR_DUMMY_TYPES)
	if ((t < 0.0f) || (t >= G->VR_DUMMY_TYPES_))
	{
		// t = 0;
		t = 0.0f;
	}
	// if(!VR_Dummy_Available(t))
	t0 = qc::VR_Dummy_Available (t);
	if (!QI (t0))
	{
		// if(vr_dummy_warned != t + 1)
		if (G->vr_dummy_warned != (t + 1.0f))
		{
			// vr_dummy_warned = t + 1;
			G->vr_dummy_warned = t + 1.0f;
			// VR_Dummy_Type(t);
			qc::VR_Dummy_Type (t);
			// vr_dt_pack == 1 ? "Scourge of Armagon" : (vr_dt_pack == 3 ? "Dawn of the Machine" : "Dissolution of Eternity")));
			if (G->vr_dt_pack == 1.0f)
			{
				ternary = qstr::scourge_of_armagon.id ();
			}
			else
			{
				if (G->vr_dt_pack == 3.0f)
				{
					ternary_77501 = qstr::dawn_of_the_machine.id ();
				}
				else
				{
					ternary_77501 = qstr::dissolution_of_eternity.id ();
				}
				ternary = ternary_77501;
			}
			bi::bprint (bi::sprintf (qstr::training_dummy_the_s_needs_s, G->vr_dt_name, ternary));
		}
		// t = 0;
		t = 0.0f;
	}
	// return t;
	return t;
}

// vr_dummy.qc:427
Str VR_Dummy_Bar (float xFrac)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Bar);
	float n, ternary, i, c, t0;
	int s;
	// float n = xFrac > 0 ? max(1, rint(xFrac * VR_DUMMY_BAR_CELLS)) : 0;
	if (xFrac > 0.0f)
	{
		t0 = qbi::max_ (1.0f, qbi::rint (xFrac * G->IID_EMPATHY_SHIELDS_));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	n = ternary;
	// string s = "";
	s = qstr::empty.id ();
	// for(float i = 0; i < VR_DUMMY_BAR_CELLS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_EMPATHY_SHIELDS_))
			break;
		// float c = 139;
		c = 139.0f;
		// if(i < n)
		if (i < n)
		{
			// c = 11;
			c = 11.0f;
		}
		// s = strcat(s, sprintf("%c", c));
		bi::sprintf (qstr::c, c);
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		// }
		i = i + 1.0f;
	}
	// return s;
	return Str (s);
}

// vr_dummy.qc:445
void VR_Dummy_ShowBoard (Ent d, float xDead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_ShowBoard);
	float t4 = F (86251); // (read before written on a path: the VM's slot)
	float wth, shown, z, yaw, best, off, t0;
	int t3 = I (86250); // (read before written on a path: the VM's slot)
	int text, p;
	glm::vec3 at, to;
	// if(!d.vr_dummy_board)
	if (!QI (E (d)->vr_dummy_board))
	{
		// d.vr_dummy_board = 1 + worldtext_hmake();
		t0 = 1.0f + bi::worldtext_hmake ();
		t3 = QCPP_ADDRESS (d, fld::vr_dummy_board, 340751);
		QCPP_STOREP (t3, QI (t0));
		// worldtext_hsethalign(d.vr_dummy_board - 1, 1);
		bi::worldtext_hsethalign (E (d)->vr_dummy_board - 1.0f, 1.0f);
		// worldtext_hsetscale(d.vr_dummy_board - 1, 0.3);
		bi::worldtext_hsetscale (E (d)->vr_dummy_board - 1.0f, 0.300000012f);
		// d.vr_dummy_board_hp = -1;
		d.set (&qfields::vr_dummy_board_hp, -1.0f);
		// d.vr_dummy_board_z = -100000;
		d.set (&qfields::vr_dummy_board_z, -100000.0f);
		// d.vr_dummy_board_yaw = -1000;
		d.set (&qfields::vr_dummy_board_yaw, -1000.0f);
	}
	// float wth = d.vr_dummy_board - 1;
	wth = E (d)->vr_dummy_board - 1.0f;
	// float shown = ceil(d.vr_dummy_hp);
	shown = qbi::ceil (E (d)->vr_dummy_hp);
	// if(xDead)
	if (xDead != 0.0f)
	{
		// shown = -2;
		shown = -2.0f;
		// else if(!cvar_hget(cvarh_vr_dummy_healthbar))
	}
	else
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_dummy_healthbar);
		if (!QI (t0))
		{
			// shown = -3;
			shown = -3.0f;
		}
		// if(shown != d.vr_dummy_board_hp || (shown >= 0 && d.vr_dummy_hpmax != d.vr_dummy_board_max))
	}
	t0 = shown != E (d)->vr_dummy_board_hp;
	if (!QI (t0))
	{
		t3 = QI (shown >= 0.0f);
		if (t3)
		{
			t4 = E (d)->vr_dummy_hpmax != E (d)->vr_dummy_board_max;
		}
		t3 = QI (QF (t3) && t4);
	}
	if (t0 || QF (t3))
	{
		// d.vr_dummy_board_hp = shown;
		d.set (&qfields::vr_dummy_board_hp, shown);
		// d.vr_dummy_board_max = d.vr_dummy_hpmax;
		d.set (&qfields::vr_dummy_board_max, E (d)->vr_dummy_hpmax);
		// if(shown == -2)
		if (shown == -2.0f)
		{
			// text = sprintf("%s\nkilled\n(stands again)", VR_Dummy_Name(d));
			I (OFS_RETURN) = qc::VR_Dummy_Name (d).id ();
			text = bi::sprintf (qstr::s_nl_killed_nl_stands_again, F (OFS_RETURN)).id ();
			// else if(shown == -3)
		}
		else if (shown == -3.0f)
		{
			// text = sprintf("Training dummy: %s\n(damage in the console)", VR_Dummy_Name(d));
			I (OFS_RETURN) = qc::VR_Dummy_Name (d).id ();
			text = bi::sprintf (qstr::training_dummy_s_nl_damage_in, F (OFS_RETURN)).id ();
			// else
			// text = sprintf("%s\n%s\n%g / %g", VR_Dummy_Name(d), VR_Dummy_Bar(d.vr_dummy_hp / d.vr_dummy_hpmax), shown,
		}
		else
		{
			I (OFS_RETURN) = qc::VR_Dummy_Name (d).id ();
			F (OFS_PARM0) = E (d)->vr_dummy_hp / E (d)->vr_dummy_hpmax;
			t0 = F (OFS_RETURN);
			QCPP_CALL (340821, 1, qct::VR_Dummy_Bar);
			// d.vr_dummy_hpmax);
			text = bi::sprintf (qstr::s_nl_s_nl_g_g, t0, F (OFS_RETURN), shown, E (d)->vr_dummy_hpmax).id ();
			// worldtext_hsettext(wth, text);
		}
		bi::worldtext_hsettext (wth, Str (text));
	}
	// float z = d.vr_dummy_home_z + d.maxs_z + 17; // (a stand-in has its box)
	t3 = QI (E (d)->maxs.z);
	z = (E (d)->vr_dummy_home.z + QF (t3)) + 17.0f;
	// if(z != d.vr_dummy_board_z)
	if (z != E (d)->vr_dummy_board_z)
	{
		// d.vr_dummy_board_z = z;
		d.set (&qfields::vr_dummy_board_z, z);
		// vector at = d.vr_dummy_home;
		at = E (d)->vr_dummy_home;
		// at_z = z;
		at.z = z;
		// worldtext_hsetpos(wth, at);
		bi::worldtext_hsetpos (wth, at);
	}
	// float yaw = d.vr_dummy_angles_y;
	yaw = E (d)->vr_dummy_angles.y;
	// float best = 100000;
	best = 100000.0f;
	// for(entity p = VR_Player(); p != world; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(p != G->world.ofs ()))
			break;
		// vector to = p.origin - d.vr_dummy_home;
		to = E (p)->origin - E (d)->vr_dummy_home;
		// to_z = 0;
		to.z = 0.0f;
		// if(vlen(to) < best && vlen(to) > 1)
		t0 = qbi::vlen (to) < best;
		if (QI (t0))
		{
			t3 = QI (qbi::vlen (to) > 1.0f);
		}
		if (t0 && QF (t3))
		{
			// best = vlen(to);
			best = qbi::vlen (to);
			// yaw = vectoyaw(to);
			yaw = bi::vectoyaw (to);
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// float off = anglemod(yaw - d.vr_dummy_board_yaw);
	off = bi::anglemod (yaw - E (d)->vr_dummy_board_yaw);
	// if(off > 4 && off < 356)
	if ((off > 4.0f) && (off < 356.0f))
	{
		// d.vr_dummy_board_yaw = yaw;
		d.set (&qfields::vr_dummy_board_yaw, yaw);
		// worldtext_hsetangles(wth, '0 1 0' * (yaw + 180));
		bi::worldtext_hsetangles (wth, glm::vec3 (0.0f, 1.0f, 0.0f) * (yaw + 180.0f));
	}
	// };
}

// vr_dummy.qc:520
void VR_Dummy_HealthThink (Ent d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_HealthThink);
	float regen, t0, t1;
	// VR_Dummy_Health(d);
	qc::VR_Dummy_Health (d);
	// float regen = cvar_hget(cvarh_vr_dummy_regen);
	regen = qbi::cvar_hget (G->cvarh_vr_dummy_regen);
	// if(d.vr_dummy_hp < d.vr_dummy_hpmax && regen > 0 && time - d.vr_dummy_hit_time >= regen)
	t0 = E (d)->vr_dummy_hp < E (d)->vr_dummy_hpmax;
	t1 = regen > 0.0f;
	if ((t0 && t1) && (G->time - E (d)->vr_dummy_hit_time) >= regen)
	{
		// d.vr_dummy_hp = min(d.vr_dummy_hpmax, d.vr_dummy_hp + d.vr_dummy_hpmax * 0.05 / VR_DUMMY_REFILL);
		d.set (&qfields::vr_dummy_hp,
		       qbi::min_ (E (d)->vr_dummy_hpmax,
		                  E (d)->vr_dummy_hp + ((E (d)->vr_dummy_hpmax * 0.0500000007f) / G->VR_RAGDOLL_LETGO_SPARE_)));
	}
	// VR_Dummy_ShowBoard(d, FALSE);
	qc::VR_Dummy_ShowBoard (d, G->cVR_OffHand);
	// };
}

// vr_dummy.qc:538
float VR_Dummy_Hit (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Hit);
	float shown, gruntLeft, lethal, killed, judged, lean, t0;
	int kind, part, streak, decap, ternary, hpText, ternary_77528, ternary_77529, line, t4;
	glm::vec3 oldForward, oldRight, oldUp, at, dir, ternary_77534, v0;
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// string kind = VR_Dummy_Kind(inflictor, attacker, isVRMelee);
	kind = qc::VR_Dummy_Kind (inflictor, attacker, isVRMelee).id ();
	// string part = VR_Dummy_Part(targ, isVRMelee);
	part = qc::VR_Dummy_Part (targ, isVRMelee).id ();
	// vector at = VR_Dummy_HitPoint(targ, inflictor, attacker);
	at = qc::VR_Dummy_HitPoint (targ, inflictor, attacker);
	// float shown = rint(damage * 10) / 10;
	shown = qbi::rint (damage * 10.0f) / 10.0f;
	// if(time - targ.vr_dummy_streak_time > 1)
	if ((G->time - E (targ)->vr_dummy_streak_time) > 1.0f)
	{
		// targ.vr_dummy_streak_hits = 0;
		targ.set (&qfields::vr_dummy_streak_hits, 0.0f);
		// targ.vr_dummy_streak_damage = 0;
		targ.set (&qfields::vr_dummy_streak_damage, 0.0f);
	}
	// targ.vr_dummy_streak_time = time;
	targ.set (&qfields::vr_dummy_streak_time, G->time);
	// targ.vr_dummy_streak_hits = targ.vr_dummy_streak_hits + 1;
	targ.set (&qfields::vr_dummy_streak_hits, E (targ)->vr_dummy_streak_hits + 1.0f);
	// targ.vr_dummy_streak_damage = targ.vr_dummy_streak_damage + damage;
	t4 = QCPP_ADDRESS (targ, fld::vr_dummy_streak_damage, 340962);
	QCPP_STOREP (t4, QI (E (targ)->vr_dummy_streak_damage + damage));
	// string streak = "";
	streak = qstr::empty.id ();
	// if(targ.vr_dummy_streak_hits > 1)
	if (E (targ)->vr_dummy_streak_hits > 1.0f)
	{
		// streak = sprintf(" [%d hits: %g]", targ.vr_dummy_streak_hits, rint(targ.vr_dummy_streak_damage * 10) / 10);
		t0 = qbi::rint (E (targ)->vr_dummy_streak_damage * 10.0f) / 10.0f;
		streak = bi::sprintf (qstr::d_hits_g, E (targ)->vr_dummy_streak_hits, t0).id ();
	}
	// VR_Dummy_Health(targ);
	qc::VR_Dummy_Health (targ);
	// float gruntLeft = targ.vr_dummy_hp;
	gruntLeft = E (targ)->vr_dummy_hp;
	// if(targ.health > 0 && targ.health < VR_DUMMY_HEALTH)
	t0 = E (targ)->health > 0.0f;
	if (QI (t0))
	{
		t4 = QI (E (targ)->health < G->VR_DUMMY_HEALTH_);
	}
	if (t0 && QF (t4))
	{
		// gruntLeft = min(gruntLeft, targ.health);
		gruntLeft = qbi::min_ (gruntLeft, E (targ)->health);
	}
	// float lethal = gruntLeft > 0 && gruntLeft - ceil(damage) <= 0;
	t0 = gruntLeft > 0.0f;
	if (QI (t0))
	{
		t4 = QI (gruntLeft - qbi::ceil (damage));
		t4 = QI (QF (t4) <= 0.0f);
	}
	lethal = t0 && QF (t4);
	// float killed = cvar_hget(cvarh_vr_dummy_gib) && lethal;
	t0 = qbi::cvar_hget (G->cvarh_vr_dummy_gib);
	t4 = QI (t0 != 0.0f);
	killed = t0 && lethal;
	// targ.vr_dummy_hp = max(0, gruntLeft - ceil(damage));
	t0 = gruntLeft - qbi::ceil (damage);
	targ.set (&qfields::vr_dummy_hp, qbi::max_ (0.0f, t0));
	// targ.vr_dummy_hit_time = time;
	targ.set (&qfields::vr_dummy_hit_time, G->time);
	// string decap = "";
	decap = qstr::empty.id ();
	// if(isVRMelee && hit_kind == QVR_HITKIND_MELEE && (attacker.flags & FL_CLIENT))
	t0 = isVRMelee && (G->hit_kind == G->TRUE_);
	if (QI (t0))
	{
		t4 = QI ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_));
	}
	if (t0 && QF (t4))
	{
		// entity oldSelf2 = self;
		// self = attacker;
		{
			const SelfScope selfScope (attacker);
			// float judged = VR_Decap_Judge(targ, hit_hand);
			judged = qc::VR_Decap_Judge (game::self (), targ, G->hit_hand);
			// self = oldSelf2;
		}
		// if(judged > 0 || (judged == 0 && vr_decap_judge_zone))
		t0 = judged > 0.0f;
		if (!QI (t0))
		{
			t4 = QI ((judged == 0.0f) && G->vr_decap_judge_zone);
		}
		if (t0 || QF (t4))
		{
			// decap = sprintf(" - %s (%s)", judged ? "would behead" : "would not behead", vr_decap_judge_why);
			if (judged != 0.0f)
			{
				ternary = qstr::would_behead.id ();
			}
			else
			{
				ternary = qstr::would_not_behead.id ();
			}
			decap = bi::sprintf (qstr::s_s_3, ternary, G->vr_decap_judge_why).id ();
		}
		// killed ? " - killed" : (lethal ? " - would kill" : ""));
	}
	if (killed != 0.0f)
	{
		ternary_77528 = qstr::killed.id ();
	}
	else
	{
		if (lethal != 0.0f)
		{
			ternary_77529 = qstr::would_kill.id ();
		}
		else
		{
			ternary_77529 = qstr::empty.id ();
		}
		ternary_77528 = ternary_77529;
	}
	hpText = bi::sprintf (qstr::health_g_g_s, E (targ)->vr_dummy_hp, E (targ)->vr_dummy_hpmax, ternary_77528).id ();
	// string line = sprintf("Dummy: %g damage - %s%s%s%s%s\n", shown, kind, part, streak, hpText, decap);
	line = bi::sprintf (qstr::dummy_g_damage_s_s_s, shown, kind, part, streak, hpText, decap).id ();
	// if(attacker.flags & FL_CLIENT)
	if ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// sprint(attacker, line);
		qc::sprint (attacker, Str (line));
		// else
		// dprint(line);
	}
	else
	{
		bi::dprint (Str (line));
		// at_x = at_x + crandom() * 3;
	}
	t0 = qc::crandom () * 3.0f;
	at.x = at.x + t0;
	// at_y = at_y + crandom() * 3;
	t0 = qc::crandom () * 3.0f;
	at.y = at.y + t0;
	// floattext(at, ftos(shown), vr_dummy_colour, 0.45 + min(0.5, damage / 160));
	bi::ftos (shown);
	F (OFS_PARM0) = 0.5f;
	F (OFS_PARM1) = damage / 160.0f;
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (341092, 2, 57); // min
	bi::floattext (at, Str (QI (t0)), G->vr_dummy_colour, 0.449999988f + F (OFS_RETURN));
	// if(killed)
	if (killed != 0.0f)
	{
		// VR_Dummy_Die(targ, gruntLeft);
		qc::VR_Dummy_Die (targ.ofs (), gruntLeft);
		// v_forward = oldForward;
		G->v_forward = oldForward;
		// v_right = oldRight;
		G->v_right = oldRight;
		// v_up = oldUp;
		G->v_up = oldUp;
		// return TRUE;
		return G->TRUE_;
	}
	// vector dir = hit_dir;
	dir = G->hit_dir;
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = targ.origin - (inflictor != world ? (inflictor.absmin + inflictor.absmax) * 0.5 : attacker.origin);
		v0 = E (targ)->origin;
		if (inflictor != G->world)
		{
			ternary_77534 = (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
		}
		else
		{
			ternary_77534 = E (attacker)->origin;
		}
		dir = v0 - ternary_77534;
	}
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// makevectors(VR_Dummy_Facing(targ));
	bi::makevectors (qc::VR_Dummy_Facing (targ));
	// float lean = min(15, 3 + damage * 0.25);
	lean = qbi::min_ (15.0f, 3.0f + (damage * 0.25f));
	// targ.vr_dummy_lean_x = targ.vr_dummy_lean_x - (dir * v_forward) * lean;
	t0 = E (targ)->vr_dummy_lean.x - (qdot (dir, G->v_forward) * lean);
	QSETF (targ, fld::vr_dummy_lean_x, 341139, t0);
	// targ.vr_dummy_lean_z = targ.vr_dummy_lean_z + (dir * v_right) * lean;
	t0 = E (targ)->vr_dummy_lean.z + (qdot (dir, G->v_right) * lean);
	QSETF (targ, fld::vr_dummy_lean_z, 341145, t0);
	// targ.vr_dummy_lean_x = min(20, max(-20, targ.vr_dummy_lean_x));
	F (OFS_RETURN) = qbi::max_ (-20.0f, E (targ)->vr_dummy_lean.x);
	F (OFS_RETURN) = qbi::min_ (20.0f, F (OFS_RETURN));
	QSETF (targ, fld::vr_dummy_lean_x, 341153, F (OFS_RETURN));
	// targ.vr_dummy_lean_z = min(20, max(-20, targ.vr_dummy_lean_z));
	F (OFS_RETURN) = qbi::max_ (-20.0f, E (targ)->vr_dummy_lean.z);
	F (OFS_RETURN) = qbi::min_ (20.0f, F (OFS_RETURN));
	QSETF (targ, fld::vr_dummy_lean_z, 341161, F (OFS_RETURN));
	// entity oldSelf = self;
	// self = targ;
	{
		const SelfScope selfScope2 (targ);
		// self.th_pain(attacker, damage);
		QCALLD (E (G->self)->th_pain, attacker, damage);
		// self = oldSelf;
	}
	// targ.health = VR_DUMMY_HEALTH;
	targ.set (&qfields::health, G->VR_DUMMY_HEALTH_);
	// hit_targ = world;
	G->hit_targ = G->world;
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return FALSE;
	return 0.0f;
}

// vr_dummy.qc:657
void VR_DamageNumber (Ent targ, Ent inflictor, Ent attacker, float xTake, float xSaved, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DamageNumber);
	float shown, t0, t3;
	int kind, part, what, state, ternary, ternary_77523, ternary_77524, line;
	glm::vec3 oldForward, oldRight, oldUp, at;
	// if(!cvar_hget(cvarh_vr_debug_damage_numbers) || VR_IsDummy(targ))
	t0 = !qbi::cvar_hget (G->cvarh_vr_debug_damage_numbers);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_IsDummy (targ);
	}
	if (t0 || F (OFS_RETURN))
	{
		// return;
		return;
	}
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// string kind = VR_Dummy_Kind(inflictor, attacker, isVRMelee);
	kind = qc::VR_Dummy_Kind (inflictor, attacker, isVRMelee).id ();
	// string part = VR_Dummy_Part(targ, isVRMelee);
	part = qc::VR_Dummy_Part (targ, isVRMelee).id ();
	// vector at = VR_Dummy_HitPoint(targ, inflictor, attacker);
	at = qc::VR_Dummy_HitPoint (targ, inflictor, attacker);
	// float shown = rint(xTake * 10) / 10;
	shown = qbi::rint (xTake * 10.0f) / 10.0f;
	// string what = targ.classname;
	what = E (targ)->classname.id ();
	// string state = "";
	state = qstr::empty.id ();
	// if(targ.flags & FL_CLIENT)
	if ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// what = targ == attacker ? "yourself" : "you";
		if (targ == attacker)
		{
			ternary = qstr::yourself.id ();
		}
		else
		{
			ternary = qstr::you.id ();
		}
		what = ternary;
	}
	// if(xSaved < 0)
	if (xSaved < 0.0f)
	{
		// if(targ.vr_corpse == 2 || targ.vr_corpse_dying)
		if ((E (targ)->vr_corpse == 2.0f) || E (targ)->vr_corpse_dying)
		{
			// what = sprintf("corpse of %s", targ.classname);
			what = bi::sprintf (qstr::corpse_of_s, E (targ)->classname.bits ()).id ();
			// else if(targ.vr_cratekind == 3)
		}
		else if (E (targ)->vr_cratekind == 3.0f)
		{
			// what = "crate piece";
			what = qstr::crate_piece.id ();
			// else if(targ.vr_gib)
		}
		else if (E (targ)->vr_gib != 0.0f)
		{
			// what = substring(targ.classname, 0, 8) == "monster_" ? "head" : "gib";
			t0 = QCPP_SEQ (bi::substring (E (targ)->classname, 0.0f, 8.0f).id (), qstr::monster);
			if (QI (t0))
			{
				ternary_77523 = qstr::head.id ();
			}
			else
			{
				ternary_77523 = qstr::gib.id ();
			}
			what = ternary_77523;
		}
		// else
		// state = sprintf(" (%g left%s)", rint((targ.health - xTake) * 10) / 10,
	}
	else
	{
		t0 = qbi::rint ((E (targ)->health - xTake) * 10.0f) / 10.0f;
		// xSaved > 0 ? sprintf(", armour took %g", xSaved) : "");
		if (xSaved > 0.0f)
		{
			t3 = bi::sprintf (qstr::armour_took_g, xSaved).bits ();
			ternary_77524 = QI (t3);
		}
		else
		{
			ternary_77524 = qstr::empty.id ();
		}
		state = bi::sprintf (qstr::g_left_s, t0, ternary_77524).id ();
		// string line = sprintf("Damage: %g to %s%s - %s%s\n", shown, what, state, kind, part);
	}
	line = bi::sprintf (qstr::damage_g_to_s_s_s, shown, what, state, kind, part).id ();
	// if(attacker.flags & FL_CLIENT)
	if ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// sprint(attacker, line);
		qc::sprint (attacker, Str (line));
	}
	// if((targ.flags & FL_CLIENT) && targ != attacker)
	t0 = (float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
	t3 = targ != attacker;
	if (t0 && t3)
	{
		// sprint(targ, line);
		qc::sprint (targ, Str (line));
	}
	// if(!(attacker.flags & FL_CLIENT) && !(targ.flags & FL_CLIENT))
	t0 = !(float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	if (QI (t0))
	{
		t3 = !(float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t3)
	{
		// dprint(line); // monsters' blows on each other, a trap's
		bi::dprint (Str (line));
	}
	// if(!(targ.flags & FL_CLIENT))
	if (!QI ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_)))
	{
		// at_x = at_x + crandom() * 3;
		t0 = qc::crandom () * 3.0f;
		at.x = at.x + t0;
		// at_y = at_y + crandom() * 3;
		t0 = qc::crandom () * 3.0f;
		at.y = at.y + t0;
		// floattext(at, ftos(shown), vr_dummy_colour, 0.45 + min(0.5, xTake / 160));
		bi::ftos (shown);
		F (OFS_PARM0) = 0.5f;
		F (OFS_PARM1) = xTake / 160.0f;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (341318, 2, 57); // min
		bi::floattext (at, Str (QI (t0)), G->vr_dummy_colour, 0.449999988f + F (OFS_RETURN));
	}
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// };
}

// vr_dummy.qc:761
Ent VR_Dummy_Victim (Ent d, float xReach)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Victim);
	float bestDist, dist, t0, t1;
	int best, p;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = xReach;
	bestDist = xReach;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// float dist = vlen(p.origin - d.origin);
		dist = qbi::vlen (E (p)->origin - E (d)->origin);
		// if(p.health > 0 && p.takedamage && !(p.flags & FL_NOTARGET) && dist <= bestDist)
		t1 = E (p)->takedamage;
		t0 = (E (p)->health > 0.0f) && t1;
		if (QI (t0))
		{
			t1 = !(float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		}
		t0 = t0 && t1;
		if (t0 && (dist <= bestDist))
		{
			// best = p;
			best = p;
			// bestDist = dist;
			bestDist = dist;
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_dummy.qc:780
float VR_Dummy_Reach ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Reach);
	// return min(150, max(16, cvar_hget(cvarh_vr_dummy_attack_reach)));
	F (OFS_PARM0) = G->cvarh_vr_dummy_attack_reach;
	QCPP_BUILTIN (341364, 1, 241); // cvar_hget
	F (OFS_PARM0) = 16.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341367, 2, 58); // max
	F (OFS_PARM0) = 150.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341370, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_dummy.qc:785
float VR_Dummy_Windup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Windup);
	// return min(2, max(0.1, cvar_hget(cvarh_vr_dummy_attack_windup)));
	F (OFS_PARM0) = G->cvarh_vr_dummy_attack_windup;
	QCPP_BUILTIN (341373, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.100000001f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341376, 2, 58); // max
	F (OFS_PARM0) = 2.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (341379, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_dummy.qc:791
float VR_Dummy_NextWindup (float xBlow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_NextWindup);
	float jitter, period, t0, t1;
	// float jitter = max(0, cvar_hget(cvarh_vr_dummy_attack_jitter));
	jitter = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dummy_attack_jitter));
	// float period = cvar_hget(cvarh_vr_dummy_attack_period) + crandom() * jitter;
	t0 = qbi::cvar_hget (G->cvarh_vr_dummy_attack_period);
	t1 = qc::crandom () * jitter;
	period = t0 + t1;
	// return xBlow + max(VR_DUMMY_FOLLOW + 0.1, period - VR_Dummy_Windup());
	t0 = period - qc::VR_Dummy_Windup ();
	t0 = xBlow + qbi::max_ (0.5f, t0);
	return t0;
}

// vr_dummy.qc:799
void VR_Dummy_WindUp (Ent self, int xVictim, float xReplay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_WindUp);
	float ternary;
	int ternary_77502;
	// self.vr_dummy_atk_phase = 1;
	self.set (&qfields::vr_dummy_atk_phase, 1.0f);
	// self.vr_dummy_atk_start = time;
	self.set (&qfields::vr_dummy_atk_start, G->time);
	// self.vr_dummy_atk_at = xReplay ? 0 : time + VR_Dummy_Windup();
	if (xReplay != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		F (OFS_RETURN) = qc::VR_Dummy_Windup ();
		ternary = G->time + F (OFS_RETURN);
	}
	self.set (&qfields::vr_dummy_atk_at, ternary);
	// self.vr_dummy_atk_victim = xVictim;
	self.set (&qfields::vr_dummy_atk_victim, Ent (xVictim));
	// self.effects = self.effects | EF_DIMLIGHT;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->FL_CLIENT_));
	// sound(self, CHAN_WEAPON, "vr/dummy_windup.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::vr_dummy_windup_wav, 1.0f, G->TRUE_);
	// VR_Motion_Event("strike", "windup", -1, 0, self.origin, self, "");
	qc::VR_Motion_Event (qstr::strike, qstr::windup, -1.0f, 0.0f, self->origin, self, qstr::empty);
	// dprint(sprintf("dummy: winds up%s (%.2f)\n", xReplay ? " (replay)" : sprintf(", the blow in %.2f s", VR_Dummy_Windup()), time));
	if (xReplay != 0.0f)
	{
		ternary_77502 = qstr::replay.id ();
	}
	else
	{
		F (OFS_RETURN) = qc::VR_Dummy_Windup ();
		ternary_77502 = bi::sprintf (qstr::the_blow_in_2f_s, F (OFS_RETURN)).id ();
	}
	bi::dprint (bi::sprintf (qstr::dummy_winds_up_s_2f_nl, ternary_77502, G->time));
	// };
}

// vr_dummy.qc:812
void VR_Dummy_Strike (Ent xVictim, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Strike);
	float parried;
	int how, ternary, t0, t1;
	// self.vr_dummy_atk_phase = 2;
	game::self ().set (&qfields::vr_dummy_atk_phase, 2.0f);
	// self.vr_dummy_atk_start = time;
	game::self ().set (&qfields::vr_dummy_atk_start, G->time);
	// self.vr_dummy_atk_at = time + VR_DUMMY_FOLLOW;
	game::self ().set (&qfields::vr_dummy_atk_at, G->time + G->VR_RAGDOLL_LETGO_SPARE_);
	// self.effects = self.effects - (self.effects & EF_DIMLIGHT);
	t1 = QI (E (G->self)->effects - (float)((int)E (G->self)->effects & (int)G->FL_CLIENT_));
	game::self ().set (&qfields::effects, QF (t1));
	// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (G->self, G->TRUE_, qstr::knight_sword1_wav, 1.0f, G->TRUE_);
	// if(xVictim == world)
	if (xVictim == G->world)
	{
		// VR_Motion_Event("strike", "miss", -1, 0, self.origin, self, "");
		qc::VR_Motion_Event (qstr::strike, qstr::miss, -1.0f, 0.0f, E (G->self)->origin, G->self, qstr::empty);
		// dprint(sprintf("dummy: misses: nobody within reach (%.2f)\n", time));
		bi::dprint (bi::sprintf (qstr::dummy_misses_nobody_within_reach_2f, G->time));
		// return;
		return;
	}
	// self.vr_dummy_striking = TRUE;
	game::self ().set (&qfields::vr_dummy_striking, G->TRUE_);
	// self.deathtype = "was beaten by the training dummy";
	game::self ().set (&qfields::deathtype, qstr::was_beaten_by_the_training_dummy);
	// T_Damage(xVictim, self, self, xDamage);
	qc::T_Damage (xVictim, G->self, G->self, xDamage);
	// self.vr_dummy_striking = FALSE;
	game::self ().set (&qfields::vr_dummy_striking, 0.0f);
	// self.deathtype = NULLSTR;
	game::self ().set (&qfields::deathtype, game::Str (I (616)));
	// float parried = vr_parried;
	parried = G->vr_parried;
	// string how = "";
	how = qstr::empty.id ();
	// if(parried == 1)
	if (parried == 1.0f)
	{
		// how = "parried";
		how = qstr::parried.id ();
		// else if(parried == 2)
	}
	else if (parried == 2.0f)
	{
		// how = "parried with the arms";
		how = qstr::parried_with_the_arms.id ();
	}
	// VR_Motion_Event("strike", "blow", -1, xDamage, self.origin, self, how);
	qc::VR_Motion_Event (qstr::strike, qstr::blow, -1.0f, xDamage, E (G->self)->origin, G->self, Str (how));
	// vlen(xVictim.origin - self.origin), how != "" ? sprintf(": %s", how) : "", time));
	t0 = QI (qbi::vlen (E (xVictim)->origin - E (G->self)->origin));
	if (QI (QCPP_SNE (how, qstr::empty)))
	{
		t1 = QI (bi::sprintf (qstr::s_2, how).bits ());
		ternary = t1;
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::dummy_strikes_s_for_g_0f, E (xVictim)->netname.bits (), xDamage, t0, ternary, G->time));
	// if(parried)
	if (parried != 0.0f)
	{
		// self.vr_dummy_lean_x = min(20, self.vr_dummy_lean_x + 14);
		F (OFS_RETURN) = qbi::min_ (20.0f, E (G->self)->vr_dummy_lean.x + 14.0f);
		QSETF (G->self, fld::vr_dummy_lean_x, 341543, F (OFS_RETURN));
	}
	// };
}

// vr_dummy.qc:853
void VR_Dummy_ReplayEvent ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_ReplayEvent);
	float what;
	int p;
	// float what = self.vr_dummy_replay_what;
	what = E (G->self)->vr_dummy_replay_what;
	// self.vr_dummy_replay_what = 0;
	game::self ().set (&qfields::vr_dummy_replay_what, 0.0f);
	// entity p = VR_Dummy_Victim(self, 100000);
	p = qc::VR_Dummy_Victim (G->self, 100000.0f).ofs ();
	// if(what == 1)
	if (what == 1.0f)
	{
		// VR_Dummy_WindUp(p, TRUE);
		qc::VR_Dummy_WindUp (game::self (), p, G->TRUE_);
		// };
		return;
	}
	// else if(what == 2 && p != world)
	if ((what == 2.0f) && (p != G->world.ofs ()))
	{
		// self.vr_dummy_atk_victim = p;
		game::self ().set (&qfields::vr_dummy_atk_victim, Ent (p));
		// VR_Dummy_Strike(p, self.vr_dummy_replay_damage);
		qc::VR_Dummy_Strike (Ent (p), E (G->self)->vr_dummy_replay_damage);
		// };
		return;
	}
	// VR_Dummy_Strike(world, 0);
	qc::VR_Dummy_Strike (G->world, 0.0f);
	// };
}

// vr_dummy.qc:875
void VR_Dummy_Replay (float xWhat, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Replay);
	float t0;
	// if(!VR_IsDummy(self))
	t0 = qc::VR_IsDummy (G->self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(self.vr_dummy_replay_what)
	if (E (G->self)->vr_dummy_replay_what != 0.0f)
	{
		// VR_Dummy_ReplayEvent(); // (two before a think: the first now)
		qc::VR_Dummy_ReplayEvent ();
	}
	// self.vr_dummy_replay_what = xWhat;
	game::self ().set (&qfields::vr_dummy_replay_what, xWhat);
	// self.vr_dummy_replay_damage = xDamage;
	game::self ().set (&qfields::vr_dummy_replay_damage, xDamage);
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// };
}

// vr_dummy.qc:891
void VR_Dummy_Attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Attack);
	float live, reach, turn, step, d, ternary, u, t0, t1;
	int near_, v, face;
	// if(self.vr_dummy_replay_what)
	if (E (G->self)->vr_dummy_replay_what != 0.0f)
	{
		// VR_Dummy_ReplayEvent();
		qc::VR_Dummy_ReplayEvent ();
	}
	// float live = cvar_hget(cvarh_vr_dummy_attacks) != 0;
	live = qbi::cvar_hget (G->cvarh_vr_dummy_attacks) != 0.0f;
	// if(!live)
	if (!QI (live))
	{
		// if(self.vr_dummy_atk_live)
		if (E (G->self)->vr_dummy_atk_live != 0.0f)
		{
			// self.vr_dummy_atk_live = FALSE;
			game::self ().set (&qfields::vr_dummy_atk_live, 0.0f);
			// if(self.vr_dummy_atk_phase == 1 && self.vr_dummy_atk_at)
			if ((E (G->self)->vr_dummy_atk_phase == 1.0f) && E (G->self)->vr_dummy_atk_at)
			{
				// self.vr_dummy_atk_phase = 0;
				game::self ().set (&qfields::vr_dummy_atk_phase, 0.0f);
				// self.effects = self.effects - (self.effects & EF_DIMLIGHT);
				t0 = E (G->self)->effects - (float)((int)E (G->self)->effects & (int)G->FL_CLIENT_);
				game::self ().set (&qfields::effects, t0);
			}
			// else if(!self.vr_dummy_atk_live)
		}
	}
	else if (!QI (E (G->self)->vr_dummy_atk_live))
	{
		// self.vr_dummy_atk_live = TRUE;
		game::self ().set (&qfields::vr_dummy_atk_live, G->TRUE_);
		// self.vr_dummy_atk_next = time + 1; // the first wind-up a second after it's turned on
		game::self ().set (&qfields::vr_dummy_atk_next, G->time + 1.0f);
	}
	// float reach = VR_Dummy_Reach();
	reach = qc::VR_Dummy_Reach ();
	// entity near = world;
	near_ = G->world.ofs ();
	// if(live)
	if (live != 0.0f)
	{
		// near = VR_Dummy_Victim(self, reach);
		near_ = qc::VR_Dummy_Victim (G->self, reach).ofs ();
	}
	// if(self.vr_dummy_atk_phase == 1 && self.vr_dummy_atk_at)
	t1 = E (G->self)->vr_dummy_atk_at;
	if ((E (G->self)->vr_dummy_atk_phase == 1.0f) && t1)
	{
		// if(time >= self.vr_dummy_atk_at)
		if (G->time >= E (G->self)->vr_dummy_atk_at)
		{
			// entity v = self.vr_dummy_atk_victim;
			v = E (G->self)->vr_dummy_atk_victim.ofs ();
			// if(v.health <= 0 || !v.takedamage || vlen(v.origin - self.origin) > reach)
			t0 = E (v)->health <= 0.0f;
			if (!QI (t0))
			{
				t1 = !E (v)->takedamage;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = qbi::vlen (E (v)->origin - E (G->self)->origin) > reach;
			}
			if (t0 || t1)
			{
				// v = world;
				v = G->world.ofs ();
			}
			// VR_Dummy_Strike(v, max(0, cvar_hget(cvarh_vr_dummy_attack_damage)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_attack_damage);
			F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
			qc::VR_Dummy_Strike (Ent (v), F (OFS_RETURN));
			// self.vr_dummy_atk_next = VR_Dummy_NextWindup(time);
			F (OFS_RETURN) = qc::VR_Dummy_NextWindup (G->time);
			game::self ().set (&qfields::vr_dummy_atk_next, F (OFS_RETURN));
			// else
			// self.nextthink = min(self.nextthink, self.vr_dummy_atk_at); // the blow on time
		}
		else
		{
			game::self ().set (&qfields::nextthink, qbi::min_ (E (G->self)->nextthink, E (G->self)->vr_dummy_atk_at));
			// else if(self.vr_dummy_atk_phase == 2)
		}
	}
	else if (E (G->self)->vr_dummy_atk_phase == 2.0f)
	{
		// if(time >= self.vr_dummy_atk_at)
		if (G->time >= E (G->self)->vr_dummy_atk_at)
		{
			// self.vr_dummy_atk_phase = 0;
			game::self ().set (&qfields::vr_dummy_atk_phase, 0.0f);
		}
		// else if(self.vr_dummy_atk_phase == 0 && live)
	}
	else if ((E (G->self)->vr_dummy_atk_phase == 0.0f) && live)
	{
		// if(near == world)
		if (near_ == G->world.ofs ())
		{
			// self.vr_dummy_atk_next = max(self.vr_dummy_atk_next, time + VR_DUMMY_SETTLE);
			game::self ().set (&qfields::vr_dummy_atk_next,
			                   qbi::max_ (E (G->self)->vr_dummy_atk_next, G->time + G->cVR_Forcegrab_AfterFoe));
			// else if(time >= self.vr_dummy_atk_next)
		}
		else if (G->time >= E (G->self)->vr_dummy_atk_next)
		{
			// VR_Dummy_WindUp(near, FALSE);
			qc::VR_Dummy_WindUp (game::self (), near_, G->cVR_OffHand);
		}
		// float turn = 0;
	}
	turn = 0.0f;
	// entity face = near;
	face = near_;
	// if(self.vr_dummy_atk_phase)
	if (E (G->self)->vr_dummy_atk_phase != 0.0f)
	{
		// face = self.vr_dummy_atk_victim;
		face = E (G->self)->vr_dummy_atk_victim.ofs ();
	}
	// if(face != world)
	if (face != G->world.ofs ())
	{
		// turn = anglemod(vectoyaw(face.origin - self.origin) - self.vr_dummy_angles_y + 180) - 180;
		bi::vectoyaw (E (face)->origin - E (G->self)->origin);
		turn = bi::anglemod ((F (OFS_RETURN) - E (G->self)->vr_dummy_angles.y) + 180.0f) - 180.0f;
	}
	// if(turn != self.vr_dummy_turn)
	if (turn != E (G->self)->vr_dummy_turn)
	{
		// float step = VR_DUMMY_TURN_SPEED * 0.05;
		step = 15.0f;
		// float d = anglemod(turn - self.vr_dummy_turn + 180) - 180;
		d = bi::anglemod ((turn - E (G->self)->vr_dummy_turn) + 180.0f) - 180.0f;
		// if(fabs(d) <= step)
		t0 = qbi::fabs (d) <= step;
		if (QI (t0))
		{
			// self.vr_dummy_turn = turn;
			game::self ().set (&qfields::vr_dummy_turn, turn);
			// else
			// self.vr_dummy_turn = self.vr_dummy_turn + (d > 0 ? step : -step);
		}
		else
		{
			t0 = E (G->self)->vr_dummy_turn;
			if (d > 0.0f)
			{
				ternary = step;
			}
			else
			{
				ternary = 0.0f - step;
			}
			game::self ().set (&qfields::vr_dummy_turn, t0 + ternary);
			// if(self.vr_dummy_atk_phase == 1)
		}
	}
	if (E (G->self)->vr_dummy_atk_phase == 1.0f)
	{
		// u = min(1, (time - self.vr_dummy_atk_start) / VR_Dummy_Windup());
		t0 = G->time - E (G->self)->vr_dummy_atk_start;
		t0 = t0 / qc::VR_Dummy_Windup ();
		u = qbi::min_ (1.0f, t0);
		// self.vr_dummy_pose_x = 12 * u;
		QSETF (G->self, fld::vr_dummy_pose_x, 341757, 12.0f * u);
		// };
		return;
	}
	// else if(self.vr_dummy_atk_phase == 2)
	if (E (G->self)->vr_dummy_atk_phase == 2.0f)
	{
		// u = min(1, (time - self.vr_dummy_atk_start) / VR_DUMMY_FOLLOW);
		u = qbi::min_ (1.0f, (G->time - E (G->self)->vr_dummy_atk_start) / G->VR_RAGDOLL_LETGO_SPARE_);
		// if(u < 0.25)
		if (u < 0.25f)
		{
			// self.vr_dummy_pose_x = -22 * (u / 0.25);
			QSETF (G->self, fld::vr_dummy_pose_x, 341774, -22.0f * (u / 0.25f));
			// else
			return;
		}
		// self.vr_dummy_pose_x = -22 * (1 - (u - 0.25) / 0.75);
		QSETF (G->self, fld::vr_dummy_pose_x, 341781, -22.0f * (1.0f - ((u - 0.25f) / 0.75f)));
		// };
		return;
	}
	// self.vr_dummy_pose_x = 0;
	QSETF (G->self, fld::vr_dummy_pose_x, 341784, 0.0f);
	// };
}

// vr_dummy.qc:1014
float VR_Dummy_AttackFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_AttackFrame);
	float wind, blow, u, t0, t1;
	// float wind = max(1, floor(vr_dt_atks * 4 / 9));
	wind = qbi::max_ (1.0f, qbi::floor ((G->vr_dt_atks * 4.0f) / 9.0f));
	// float blow = max(1, vr_dt_atks - wind);
	blow = qbi::max_ (1.0f, G->vr_dt_atks - wind);
	// if(self.vr_dummy_atk_phase == 1)
	if (self->vr_dummy_atk_phase == 1.0f)
	{
		// u = min(1, (time - self.vr_dummy_atk_start) / VR_Dummy_Windup());
		t0 = G->time - self->vr_dummy_atk_start;
		t0 = t0 / qc::VR_Dummy_Windup ();
		u = qbi::min_ (1.0f, t0);
		// return vr_dt_atk + min(wind - 1, floor(u * wind));
		t0 = wind - 1.0f;
		F (OFS_RETURN) = qbi::floor (u * wind);
		F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
		return G->vr_dt_atk + F (OFS_RETURN);
	}
	// u = min(1, (time - self.vr_dummy_atk_start) / VR_DUMMY_FOLLOW);
	u = qbi::min_ (1.0f, (G->time - self->vr_dummy_atk_start) / G->VR_RAGDOLL_LETGO_SPARE_);
	// return vr_dt_atk + min(vr_dt_atks - 1, wind + min(blow - 1, floor(u * blow)));
	t0 = G->vr_dt_atks - 1.0f;
	t1 = blow - 1.0f;
	t1 = wind + qbi::min_ (t1, qbi::floor (u * blow));
	return G->vr_dt_atk + qbi::min_ (t0, t1);
}

// vr_dummy.qc:1032
void vr_dummy_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_pain);
	float t0;
	int snd, ternary;
	// VR_Dummy_Type(self.vr_dummy_enemy);
	qc::VR_Dummy_Type (self->vr_dummy_enemy);
	// self.vr_dummy_painframe = vr_dt_pains > 0;
	self.set (&qfields::vr_dummy_painframe, G->vr_dt_pains > 0.0f);
	// if(self.pain_finished < time)
	if (self->pain_finished < G->time)
	{
		// string snd = (random() < 0.5 || vr_dt_snd2 == "") ? vr_dt_snd1 : vr_dt_snd2;
		t0 = qbi::random () < 0.5f;
		if (t0 || QCPP_SEQ (G->vr_dt_snd2, qstr::empty))
		{
			ternary = G->vr_dt_snd1.id ();
		}
		else
		{
			ternary = G->vr_dt_snd2.id ();
		}
		snd = ternary;
		// if(snd != "")
		if (QI (QCPP_SNE (snd, qstr::empty)))
		{
			// sound(self, CHAN_VOICE, snd, 1, ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, Str (snd), 1.0f, G->TRUE_);
		}
		// self.pain_finished = time + 0.6;
		self.set (&qfields::pain_finished, G->time + 0.600000024f);
	}
	// };
}

// vr_dummy.qc:1049
void vr_dummy_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_die);
	// self.health = VR_DUMMY_HEALTH;
	self.set (&qfields::health, G->VR_DUMMY_HEALTH_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// };
}

// vr_dummy.qc:1057
void vr_dummy_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_think);
	float wanted, f, t0;
	int t1;
	// self.nextthink = time + 0.05;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 341873);
	QCPP_STOREP (t1, QI (G->time + 0.0500000007f));
	// float wanted = VR_Dummy_Wanted();
	wanted = qc::VR_Dummy_Wanted ();
	// if(wanted != self.vr_dummy_enemy && !self.vr_dummy_atk_phase && VR_Dummy_Retype(self, wanted, FALSE))
	t0 = wanted != E (G->self)->vr_dummy_enemy;
	if (QI (t0))
	{
		t1 = QI (!E (G->self)->vr_dummy_atk_phase);
	}
	if ((t0 && QF (t1)) && qc::VR_Dummy_Retype (G->self, wanted, G->cVR_OffHand))
	{
		// return; // (self is gone)
		return;
	}
	// VR_Dummy_HealthThink(self);
	qc::VR_Dummy_HealthThink (G->self);
	// VR_Dummy_Type(self.vr_dummy_enemy); // (its frames)
	qc::VR_Dummy_Type (E (G->self)->vr_dummy_enemy);
	// if(self.vr_dummy_atk_phase || self.vr_dummy_atk_live || self.vr_dummy_turn || self.vr_dummy_replay_what ||
	t0 = E (G->self)->vr_dummy_atk_phase;
	t0 = t0 || E (G->self)->vr_dummy_atk_live;
	t0 = t0 || E (G->self)->vr_dummy_turn;
	t0 = t0 || E (G->self)->vr_dummy_replay_what;
	if (!QI (t0))
	{
		// cvar_hget(cvarh_vr_dummy_attacks))
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_attacks);
	}
	if (t0 || F (OFS_RETURN))
	{
		// VR_Dummy_Attack();
		qc::VR_Dummy_Attack ();
	}
	// if(self.vr_dummy_atk_phase)
	if (E (G->self)->vr_dummy_atk_phase != 0.0f)
	{
		// self.frame = VR_Dummy_AttackFrame();
		F (OFS_RETURN) = qc::VR_Dummy_AttackFrame (game::self ());
		game::self ().set (&qfields::frame, F (OFS_RETURN));
		// self.vr_dummy_painframe = 0; // (a hit's lean still shows)
		game::self ().set (&qfields::vr_dummy_painframe, 0.0f);
		// else if(self.vr_dummy_painframe)
	}
	else if (E (G->self)->vr_dummy_painframe != 0.0f)
	{
		// self.frame = vr_dt_pain + self.vr_dummy_painframe - 1;
		game::self ().set (&qfields::frame, (G->vr_dt_pain + E (G->self)->vr_dummy_painframe) - 1.0f);
		// self.vr_dummy_painframe = self.vr_dummy_painframe + 1;
		game::self ().set (&qfields::vr_dummy_painframe, E (G->self)->vr_dummy_painframe + 1.0f);
		// if(self.vr_dummy_painframe > vr_dt_pains)
		if (E (G->self)->vr_dummy_painframe > G->vr_dt_pains)
		{
			// self.vr_dummy_painframe = 0;
			game::self ().set (&qfields::vr_dummy_painframe, 0.0f);
		}
		// else
		// float f = floor(time * 10);
	}
	else
	{
		f = qbi::floor (G->time * 10.0f);
		// self.frame = vr_dt_stand + f - floor(f / vr_dt_stands) * vr_dt_stands;
		t0 = G->vr_dt_stand + f;
		t0 = t0 - (qbi::floor (f / G->vr_dt_stands) * G->vr_dt_stands);
		game::self ().set (&qfields::frame, t0);
		// self.vr_dummy_lean = self.vr_dummy_lean * 0.8;
	}
	QSETV3 (G->self, fld::vr_dummy_lean_x, 341948, E (G->self)->vr_dummy_lean * 0.800000012f);
	// if(vlen(self.vr_dummy_lean) < 0.3)
	t0 = qbi::vlen (E (G->self)->vr_dummy_lean) < 0.300000012f;
	if (QI (t0))
	{
		// self.vr_dummy_lean = '0 0 0';
		QSETV3 (G->self, fld::vr_dummy_lean_x, 341954, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.angles = VR_Dummy_Facing(self) + self.vr_dummy_lean + self.vr_dummy_pose;
	QSETV (OFS_RETURN, qc::VR_Dummy_Facing (G->self));
	QSETV3 (G->self, fld::angles, 341962, (QV (OFS_RETURN) + E (G->self)->vr_dummy_lean) + E (G->self)->vr_dummy_pose);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(self.origin != self.vr_dummy_home)
	if (qvne (E (G->self)->origin, E (G->self)->vr_dummy_home))
	{
		// setorigin(self, self.vr_dummy_home);
		bi::setorigin (G->self, E (G->self)->vr_dummy_home);
	}
	// };
}

// vr_dummy.qc:1122
void VR_Dummy_Setup (float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Setup);
	float t0;
	// if(!VR_Dummy_Make(xType))
	t0 = qc::VR_Dummy_Make (xType);
	if (!QI (t0))
	{
		// return; // (cannot be: VR_Dummy_Wanted's are available)
		return;
	}
	// self.vr_dummy_enemy = xType;
	game::self ().set (&qfields::vr_dummy_enemy, xType);
	// self.vr_dummy_kind = xType + 1;
	game::self ().set (&qfields::vr_dummy_kind, xType + 1.0f);
	// self.vr_dummy_th_die = self.th_die;
	game::self ().set (&qfields::vr_dummy_th_die, E (G->self)->th_die);
	// self.vr_dummy_th_pain = self.th_pain;
	game::self ().set (&qfields::vr_dummy_th_pain, E (G->self)->th_pain);
	// self.vr_dummy_movetype = self.movetype;
	game::self ().set (&qfields::vr_dummy_movetype, E (G->self)->movetype);
	// self.vr_dummy_own_health = self.health;
	game::self ().set (&qfields::vr_dummy_own_health, E (G->self)->health);
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.health = VR_DUMMY_HEALTH;
	game::self ().set (&qfields::health, G->VR_DUMMY_HEALTH_);
	// self.max_health = VR_DUMMY_HEALTH;
	game::self ().set (&qfields::max_health, G->VR_DUMMY_HEALTH_);
	// self.vr_dummy_hpmax = VR_Dummy_FullHealth(self);
	F (OFS_RETURN) = qc::VR_Dummy_FullHealth (G->self);
	game::self ().set (&qfields::vr_dummy_hpmax, F (OFS_RETURN));
	// self.vr_dummy_hp = self.vr_dummy_hpmax;
	game::self ().set (&qfields::vr_dummy_hp, E (G->self)->vr_dummy_hpmax);
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.flags = self.flags | FL_MONSTER; // a target like a monster (bashes, throw aim); not counted
	game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->FL_MONSTER_));
	// self.view_ofs = '0 0 25';
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// self.netname = "training dummy";
	game::self ().set (&qfields::netname, qstr::training_dummy);
	// self.th_pain = vr_dummy_pain;
	game::self ().set (&qfields::th_pain, G->vr_dummy_pain);
	// self.th_die = vr_dummy_die;
	game::self ().set (&qfields::th_die, G->vr_dummy_die);
	// self.frame = vr_dt_stand;
	game::self ().set (&qfields::frame, G->vr_dt_stand);
	// self.think = vr_dummy_think;
	game::self ().set (&qfields::think, G->vr_dummy_think);
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// vr_dummy.qc:1153
void VR_Dummy_Place (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Place);
	int t0;
	// self.vr_dummy_home = self.origin;
	self.set (&qfields::vr_dummy_home, self->origin);
	// self.vr_dummy_home_z = self.vr_dummy_floor - self.mins_z;
	t0 = QI (self->vr_dummy_floor - self->mins.z);
	QSETF (self, fld::vr_dummy_home_z, 342039, QF (t0));
	// self.angles = self.vr_dummy_angles;
	self.set (&qfields::angles, self->vr_dummy_angles);
	// setorigin(self, self.vr_dummy_home);
	bi::setorigin (self, self->vr_dummy_home);
	// };
}

// vr_dummy.qc:1162
void VR_Dummy_Keep (Ent n, Ent d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Keep);
	// n.vr_dummy_floor = d.vr_dummy_floor;
	n.set (&qfields::vr_dummy_floor, E (d)->vr_dummy_floor);
	// n.vr_dummy_home = d.vr_dummy_home;
	n.set (&qfields::vr_dummy_home, E (d)->vr_dummy_home);
	// n.vr_dummy_angles = d.vr_dummy_angles;
	n.set (&qfields::vr_dummy_angles, E (d)->vr_dummy_angles);
	// n.vr_dummy_enemy = d.vr_dummy_enemy;
	n.set (&qfields::vr_dummy_enemy, E (d)->vr_dummy_enemy);
	// n.vr_dummy_board = d.vr_dummy_board;
	n.set (&qfields::vr_dummy_board, E (d)->vr_dummy_board);
	// n.vr_dummy_board_hp = d.vr_dummy_board_hp;
	n.set (&qfields::vr_dummy_board_hp, E (d)->vr_dummy_board_hp);
	// n.vr_dummy_board_max = d.vr_dummy_board_max;
	n.set (&qfields::vr_dummy_board_max, E (d)->vr_dummy_board_max);
	// n.vr_dummy_board_yaw = d.vr_dummy_board_yaw;
	n.set (&qfields::vr_dummy_board_yaw, E (d)->vr_dummy_board_yaw);
	// n.vr_dummy_board_z = d.vr_dummy_board_z;
	n.set (&qfields::vr_dummy_board_z, E (d)->vr_dummy_board_z);
	// d.vr_dummy_board = 0;
	d.set (&qfields::vr_dummy_board, 0.0f);
	// setorigin(n, d.vr_dummy_home);
	bi::setorigin (n, E (d)->vr_dummy_home);
	// };
}

// vr_dummy.qc:1179
float VR_Dummy_Blocked (glm::vec3 xAt, glm::vec3 xMins, glm::vec3 xMaxs, Ent xSelf)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Blocked);
	float t1 = F (86250); // (read before written on a path: the VM's slot)
	float t0;
	// tracebox(xAt, xMins, xMaxs, xAt, FALSE, xSelf);
	bi::tracebox (xAt, xMins, xMaxs, xAt, G->cVR_OffHand, xSelf);
	// return trace_ent != world && (trace_ent.flags & (FL_CLIENT | FL_MONSTER)) && trace_ent.health > 0; // (not a body)
	t0 = G->trace_ent != G->world;
	if (QI (t0))
	{
		t1 = (float)((int)E (G->trace_ent)->flags & (int)40.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (G->trace_ent)->health > 0.0f;
	}
	return t0 && t1;
}

// vr_dummy.qc:1188
float VR_Dummy_Retype (Ent d, float xType, float xForce)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Retype);
	int n, oldSelf, t0;
	// entity n = spawn();
	n = bi::spawn ().ofs ();
	// VR_Dummy_Keep(n, d);
	qc::VR_Dummy_Keep (Ent (n), d);
	// n.vr_dummy_board_hp = -1; // (its name changes)
	Ent (n).set (&qfields::vr_dummy_board_hp, -1.0f);
	// d.solid = SOLID_NOT; // (out of the new one's way)
	d.set (&qfields::solid, 0.0f);
	// setorigin(d, d.origin);
	bi::setorigin (d, E (d)->origin);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = n;
	G->self = Ent (n);
	// VR_Dummy_Setup(xType);
	qc::VR_Dummy_Setup (xType);
	// VR_Dummy_Place();
	qc::VR_Dummy_Place (game::self ());
	// if(!xForce && VR_Dummy_Blocked(self.vr_dummy_home, self.mins, self.maxs, self))
	t0 = QI (!xForce);
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_Dummy_Blocked (E (G->self)->vr_dummy_home, E (G->self)->mins, E (G->self)->maxs, G->self);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// d.vr_dummy_board = self.vr_dummy_board;
		d.set (&qfields::vr_dummy_board, E (G->self)->vr_dummy_board);
		// d.solid = SOLID_SLIDEBOX;
		d.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setorigin(d, d.origin);
		bi::setorigin (d, E (d)->origin);
		// remove(self);
		bi::remove (G->self);
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// return FALSE;
		return 0.0f;
	}
	// remove(d);
	bi::remove (d);
	// dprint(sprintf("dummy: stands as %s (%s)\n", vr_dt_name, vr_dt_class));
	bi::dprint (bi::sprintf (qstr::dummy_stands_as_s_s_nl, G->vr_dt_name, G->vr_dt_class));
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// return TRUE;
	return G->TRUE_;
}

// vr_dummy.qc:1217
void VR_Dummy_RetypeAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_RetypeAll);
	float wanted, t0, t1;
	int e;
	// float wanted = VR_Dummy_Wanted();
	wanted = qc::VR_Dummy_Wanted ();
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_IsDummy(e) && e.vr_dummy_enemy != wanted && !e.vr_dummy_atk_phase)
		t0 = qc::VR_IsDummy (Ent (e));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->vr_dummy_enemy != wanted;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (e)->vr_dummy_atk_phase;
		}
		if (t0 && t1)
		{
			// VR_Dummy_Retype(e, wanted, TRUE);
			qc::VR_Dummy_Retype (Ent (e), wanted, G->TRUE_);
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// };
}

// vr_dummy.qc:1231
void VR_Dummy_Return ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Return);
	float t0;
	// if(VR_Dummy_Blocked(self.vr_dummy_home, self.mins, self.maxs, self))
	t0 = qc::VR_Dummy_Blocked (E (G->self)->vr_dummy_home, E (G->self)->mins, E (G->self)->maxs, G->self) != 0.0f;
	if (QI (t0))
	{
		// self.nextthink = time + 0.25;
		game::self ().set (&qfields::nextthink, G->time + 0.25f);
		// return;
		return;
	}
	// self.vr_dummy_board_hp = -1;
	game::self ().set (&qfields::vr_dummy_board_hp, -1.0f);
	// VR_Dummy_Setup(VR_Dummy_Wanted());
	qc::VR_Dummy_Setup (qc::VR_Dummy_Wanted ());
	// VR_Dummy_Place();
	qc::VR_Dummy_Place (game::self ());
	// spawn_tfog(self.origin);
	qc::spawn_tfog (E (G->self)->origin);
	// };
}

// vr_dummy.qc:1251
void VR_Dummy_Die (int d, float xHealth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Die);
	int n, t0;
	// entity n = spawn();
	n = bi::spawn ().ofs ();
	// n.classname = "vr_dummy_gibbed";
	Ent (n).set (&qfields::classname, qstr::vr_dummy_gibbed);
	// VR_Dummy_Keep(n, d); // (its board, showing it killed)
	qc::VR_Dummy_Keep (Ent (n), Ent (d));
	// setsize(n, d.mins, d.maxs); // (not solid: the room it needs to stand again)
	bi::setsize (Ent (n), E (d)->mins, E (d)->maxs);
	// VR_Dummy_ShowBoard(n, TRUE);
	qc::VR_Dummy_ShowBoard (Ent (n), G->TRUE_);
	// n.think = VR_Dummy_Return;
	Ent (n).set (&qfields::think, G->VR_Dummy_Return);
	// n.nextthink = time + max(0.1, cvar_hget(cvarh_vr_dummy_gib_respawn));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_gib_respawn);
	F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
	Ent (n).set (&qfields::nextthink, G->time + F (OFS_RETURN));
	// dprint(sprintf("dummy: killed as its enemy, %s (%g health before the blow); stands again in %.1f s\n", VR_Dummy_Name(d),
	I (OFS_RETURN) = qc::VR_Dummy_Name (Ent (d)).id ();
	// xHealth, n.nextthink - time));
	bi::dprint (bi::sprintf (qstr::dummy_killed_as_its_enemy_s, F (OFS_RETURN), xHealth, E (n)->nextthink - G->time));
	// d.vr_dummy_kind = 0;
	Ent (d).set (&qfields::vr_dummy_kind, 0.0f);
	// d.vr_dummy_dead = TRUE;
	Ent (d).set (&qfields::vr_dummy_dead, G->TRUE_);
	// d.health = xHealth;
	Ent (d).set (&qfields::health, xHealth);
	// d.max_health = d.vr_dummy_own_health;
	Ent (d).set (&qfields::max_health, E (d)->vr_dummy_own_health);
	// d.th_die = d.vr_dummy_th_die;
	Ent (d).set (&qfields::th_die, E (d)->vr_dummy_th_die);
	// d.th_pain = d.vr_dummy_th_pain;
	Ent (d).set (&qfields::th_pain, E (d)->vr_dummy_th_pain);
	// d.movetype = d.vr_dummy_movetype;
	Ent (d).set (&qfields::movetype, E (d)->vr_dummy_movetype);
	// d.angles = VR_Dummy_Facing(d);
	Ent (d).set (&qfields::angles, qc::VR_Dummy_Facing (Ent (d)));
	// d.velocity = '0 0 0';
	Ent (d).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// d.think = SUB_Null; // (its death code's frames take over: never vr_dummy_think again)
	Ent (d).set (&qfields::think, G->SUB_Null);
	// d.nextthink = 0;
	Ent (d).set (&qfields::nextthink, 0.0f);
	// d.vr_dummy_painframe = 0;
	Ent (d).set (&qfields::vr_dummy_painframe, 0.0f);
	// d.vr_dummy_lean = '0 0 0';
	QSETV3 (d, fld::vr_dummy_lean_x, 342259, glm::vec3 (0.0f, 0.0f, 0.0f));
	// d.vr_dummy_atk_phase = 0;
	Ent (d).set (&qfields::vr_dummy_atk_phase, 0.0f);
	// d.vr_dummy_atk_live = 0;
	Ent (d).set (&qfields::vr_dummy_atk_live, 0.0f);
	// d.vr_dummy_turn = 0;
	Ent (d).set (&qfields::vr_dummy_turn, 0.0f);
	// d.vr_dummy_replay_what = 0;
	Ent (d).set (&qfields::vr_dummy_replay_what, 0.0f);
	// d.effects = d.effects - (d.effects & EF_DIMLIGHT); // (a wind-up's glow)
	t0 = QI (E (d)->effects - (float)((int)E (d)->effects & (int)G->FL_CLIENT_));
	Ent (d).set (&qfields::effects, QF (t0));
	// };
}

// vr_dummy.qc:1286
float VR_Dummy_Killed (Ent d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Killed);
	float t0;
	// if(!cvar_hget(cvarh_vr_dummy_gib))
	t0 = qbi::cvar_hget (G->cvarh_vr_dummy_gib);
	if (!QI (t0))
	{
		// d.health = VR_DUMMY_HEALTH;
		d.set (&qfields::health, G->VR_DUMMY_HEALTH_);
		// return FALSE;
		return 0.0f;
	}
	// if(d.th_die != vr_dummy_die)
	if (E (d)->th_die != G->vr_dummy_die)
	{
		// d.vr_dummy_th_die = d.th_die;
		d.set (&qfields::vr_dummy_th_die, E (d)->th_die);
	}
	// VR_Dummy_Die(d, d.health);
	qc::VR_Dummy_Die (d.ofs (), E (d)->health);
	// return TRUE;
	return G->TRUE_;
}

// vr_dummy.qc:1302
void vr_dummy_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_start);
	float t0;
	// self.origin_z = self.origin_z + 1;
	QSETF (self, fld::origin_z, 342295, self->origin.z + 1.0f);
	// droptofloor();
	bi::droptofloor ();
	// self.vr_dummy_floor = self.origin_z + self.mins_z;
	t0 = self->origin.z + self->mins.z;
	self.set (&qfields::vr_dummy_floor, t0);
	// VR_Dummy_Place();
	qc::VR_Dummy_Place (self);
	// VR_Dummy_ShowBoard(self, FALSE);
	qc::VR_Dummy_ShowBoard (self, G->cVR_OffHand);
	// self.think = vr_dummy_think;
	self.set (&qfields::think, G->vr_dummy_think);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

/*QUAKED vr_dummy (1 0.5 0) (-12 -12 -24) (12 12 27)
Quake VR: a training dummy that cannot be hurt and reports every hit: the damage, the kind of blow and where it struck,
in the attacker's console and as numbers rising from it. It stands as the enemy chosen in the menu (vr_dummy_type: a
grunt by default), with its health over its head. Not counted as a monster.
*/
// vr_dummy.qc:1319
void vr_dummy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy);
	float t1;
	int t0;
	// monster_army_precache();
	qc::monster_army_precache ();
	// precache_sound("vr/dummy_windup.wav"); // its attacks (vr_dummy_attacks)
	bi::precache_sound (qstr::vr_dummy_windup_wav);
	// precache_sound("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// setmodel(self, "progs/soldier.mdl"); // (a grunt's: here for fgdgen.py, the editor's model)
	bi::setmodel (G->self, qstr::progs_soldier_mdl);
	// self.vr_dummy_angles = self.angles;
	game::self ().set (&qfields::vr_dummy_angles, E (G->self)->angles);
	// VR_Dummy_Setup(VR_Dummy_Wanted());
	qc::VR_Dummy_Setup (qc::VR_Dummy_Wanted ());
	// self.think = vr_dummy_start;
	game::self ().set (&qfields::think, G->vr_dummy_start);
	// self.nextthink = time + 0.1 + random() * 0.1;
	t0 = QI (G->time + 0.100000001f);
	t1 = qbi::random () * 0.100000001f;
	t0 = QI (QF (t0) + t1);
	game::self ().set (&qfields::nextthink, QF (t0));
	// };
}

// vr_dummy.qc:1340
void vr_dummy_attack_toggle_show (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_attack_toggle_show);
	float t1 = F (86250); // (read before written on a path: the VM's slot)
	float on, t0;
	int ternary, b;
	// float on = cvar_hget(cvarh_vr_dummy_attacks) != 0;
	on = qbi::cvar_hget (G->cvarh_vr_dummy_attacks) != 0.0f;
	// if(on != self.vr_dummy_label_shown)
	if (on != self->vr_dummy_label_shown)
	{
		// self.vr_dummy_label_shown = on;
		self.set (&qfields::vr_dummy_label_shown, on);
		// worldtext_hsettext(self.vr_dummy_label, on ? "dummy\nattacks\non" : "dummy\nattacks\noff");
		if (on != 0.0f)
		{
			ternary = qstr::dummy_nl_attacks_nl_on.id ();
		}
		else
		{
			ternary = qstr::dummy_nl_attacks_nl_off.id ();
		}
		bi::worldtext_hsettext (self->vr_dummy_label, Str (ternary));
	}
	// entity b = self.enemy;
	b = self->enemy.ofs ();
	// if(b != world && (b.state == STATE_BOTTOM || b.state == STATE_DOWN) && b.frame != on)
	t0 = b != G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (b)->state == G->TRUE_ || E (b)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if ((t0 && t1) && E (b)->frame != on)
	{
		// b.frame = on;
		Ent (b).set (&qfields::frame, on);
	}
	// };
}

// vr_dummy.qc:1356
void vr_dummy_attack_toggle_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_attack_toggle_think);
	float ternary;
	int t1 = I (86250); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// self.enemy = find(world, target, self.targetname);
		self.set (&qfields::enemy, bi::find (G->world, fld::target, self->targetname));
	}
	// vr_dummy_attack_toggle_show();
	qc::vr_dummy_attack_toggle_show (self);
	// self.nextthink = time + ((self.enemy != world && self.enemy.state != STATE_BOTTOM) ? 0.01 : 0.1);
	t0 = QI (self->enemy != G->world);
	if (t0)
	{
		t1 = QI (E (self->enemy)->state != G->TRUE_);
	}
	if (QF (t0) && QF (t1))
	{
		ternary = 0.00999999978f;
	}
	else
	{
		ternary = 0.100000001f;
	}
	self.set (&qfields::nextthink, G->time + ternary);
	// };
}

// vr_dummy.qc:1367
void vr_dummy_attack_toggle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_attack_toggle_use);
	float on, t0, t1, t2, t3;
	int ternary;
	// float on = cvar_hget(cvarh_vr_dummy_attacks) == 0;
	on = qbi::cvar_hget (G->cvarh_vr_dummy_attacks) == 0.0f;
	// cvar_set("vr_dummy_attacks", on ? "1" : "0");
	if (on != 0.0f)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::vr_dummy_attacks, Str (ternary));
	// vr_dummy_attack_toggle_show();
	qc::vr_dummy_attack_toggle_show (self);
	// if(!(activator.flags & FL_CLIENT))
	if (!QI ((float)((int)E (G->activator)->flags & (int)G->FL_CLIENT_)))
	{
		// return;
		return;
	}
	// if(!on)
	if (!QI (on))
	{
		// centerprint(activator, "Dummy attacks OFF");
		qc::centerprint (G->activator, qstr::dummy_attacks_off);
		// return;
		return;
	}
	// centerprint(activator, "Dummy attacks ON");
	qc::centerprint (G->activator, qstr::dummy_attacks_on);
	// cvar_hget(cvarh_vr_dummy_attack_damage), cvar_hget(cvarh_vr_dummy_attack_period),
	t0 = qbi::cvar_hget (G->cvarh_vr_dummy_attack_damage);
	// cvar_hget(cvarh_vr_dummy_attack_jitter), VR_Dummy_Reach(), VR_Dummy_Windup()));
	t1 = qbi::cvar_hget (G->cvarh_vr_dummy_attack_period);
	t2 = qbi::cvar_hget (G->cvarh_vr_dummy_attack_jitter);
	t3 = qc::VR_Dummy_Reach ();
	F (OFS_RETURN) = qc::VR_Dummy_Windup ();
	bi::sprintf (qstr::dummy_attacks_on_a_blow_of, t0, t1, t2, t3, F (OFS_RETURN));
	qc::sprint (G->activator, Str (QI (F (OFS_RETURN))));
	// };
}

/*QUAKED vr_dummy_attack_toggle (1 0.5 0) (-8 -8 -8) (8 8 8)
Quake VR: the switch of the training dummies' attacks (vr_dummy_attacks: parry practice). Used by the button whose
target it is, it turns them on or off, and it shows which on a label at its origin ("angle": the way the label
faces, as a func_worldtext_banner's; "worldtext_scale", 0.75 if not given). The button stays lit while they're on.
Not saved: off at every map load.
*/
// vr_dummy.qc:1393
void vr_dummy_attack_toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_dummy_attack_toggle);
	float ternary;
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.use = vr_dummy_attack_toggle_use;
	self.set (&qfields::use, G->vr_dummy_attack_toggle_use);
	// self.vr_dummy_label = worldtext_hmake();
	bi::worldtext_hmake ();
	self.set (&qfields::vr_dummy_label, F (OFS_RETURN));
	// self.vr_dummy_label_shown = -1;
	self.set (&qfields::vr_dummy_label_shown, -1.0f);
	// worldtext_hsetpos(self.vr_dummy_label, self.origin);
	bi::worldtext_hsetpos (self->vr_dummy_label, self->origin);
	// worldtext_hsetangles(self.vr_dummy_label, self.angles + '0 180 0');
	bi::worldtext_hsetangles (self->vr_dummy_label, self->angles + glm::vec3 (0.0f, 180.0f, 0.0f));
	// worldtext_hsethalign(self.vr_dummy_label, 1);
	bi::worldtext_hsethalign (self->vr_dummy_label, 1.0f);
	// worldtext_hsetscale(self.vr_dummy_label, self.worldtext_scale ? self.worldtext_scale : 0.75);
	if (self->worldtext_scale != 0.0f)
	{
		ternary = self->worldtext_scale;
	}
	else
	{
		ternary = 0.75f;
	}
	bi::worldtext_hsetscale (self->vr_dummy_label, ternary);
	// vr_dummy_attack_toggle_show();
	qc::vr_dummy_attack_toggle_show (self);
	// self.think = vr_dummy_attack_toggle_think;
	self.set (&qfields::think, G->vr_dummy_attack_toggle_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_dummy.qc:1415
Ent VR_Dummy_Nearest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Nearest);
	float bestDist, t0;
	int best, e;
	bool t1;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_IsDummy(e) && vlen(e.origin - p.origin) < bestDist)
		t0 = qc::VR_IsDummy (Ent (e));
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - p.origin);
			bestDist = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return best;
	return Ent (best);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Dummy_Facing ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Dummy_Facing (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Dummy_ProjectileName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_ProjectileName (Ent (I (OFS_PARM0))).id ();
}
void VR_Dummy_HandName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_HandName (F (OFS_PARM0)).id ();
}
void VR_Dummy_Speed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Speed (Ent (I (OFS_PARM0)));
}
void VR_Dummy_Kind ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_Kind (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2)).id ();
}
void VR_Dummy_RegionName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_RegionName (F (OFS_PARM0)).id ();
}
void VR_Dummy_Part ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_Part (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_Dummy_HitPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Dummy_HitPoint (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)));
	QSETV (OFS_RETURN, r);
}
void VR_Dummy_FullHealth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_FullHealth (Ent (I (OFS_PARM0)));
}
void VR_Dummy_Health ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Health (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Dummy_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_Name (Ent (I (OFS_PARM0))).id ();
}
void VR_IsDummy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_IsDummy (Ent (I (OFS_PARM0)));
}
void VR_Dummy_Wanted ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Wanted ();
}
void VR_Dummy_Bar ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_Bar (F (OFS_PARM0)).id ();
}
void VR_Dummy_ShowBoard ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_ShowBoard (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Dummy_HealthThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_HealthThink (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Dummy_Hit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_DamageNumber ()
{
	float* const qg = qcvm->globals;
	qc::VR_DamageNumber (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_Dummy_Victim ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_Victim (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_Dummy_Reach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Reach ();
}
void VR_Dummy_Windup ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Windup ();
}
void VR_Dummy_NextWindup ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_NextWindup (F (OFS_PARM0));
}
void VR_Dummy_WindUp ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_WindUp (game::self (), I (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Dummy_Strike ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Strike (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Dummy_ReplayEvent ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_ReplayEvent ();
	QCPP_DONEG ();
}
void VR_Dummy_Replay ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Replay (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Dummy_Attack ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Attack ();
	QCPP_DONEG ();
}
void VR_Dummy_AttackFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_AttackFrame (game::self ());
}
void vr_dummy_pain ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void vr_dummy_die ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_die (game::self ());
	QCPP_DONEG ();
}
void vr_dummy_think ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_think ();
	QCPP_DONEG ();
}
void VR_Dummy_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Setup (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Dummy_Place ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Place (game::self ());
	QCPP_DONEG ();
}
void VR_Dummy_Keep ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Keep (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Dummy_Blocked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Blocked (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), Ent (I (OFS_PARM3)));
}
void VR_Dummy_Retype ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Retype (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Dummy_RetypeAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_RetypeAll ();
	QCPP_DONEG ();
}
void VR_Dummy_Return ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Return ();
	QCPP_DONEG ();
}
void VR_Dummy_Die ()
{
	float* const qg = qcvm->globals;
	qc::VR_Dummy_Die (I (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Dummy_Killed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Killed (Ent (I (OFS_PARM0)));
}
void vr_dummy_start ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_start (game::self ());
	QCPP_DONEG ();
}
void vr_dummy ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy ();
	QCPP_DONEG ();
}
void vr_dummy_attack_toggle_show ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_attack_toggle_show (game::self ());
	QCPP_DONEG ();
}
void vr_dummy_attack_toggle_think ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_attack_toggle_think (game::self ());
	QCPP_DONEG ();
}
void vr_dummy_attack_toggle_use ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_attack_toggle_use (game::self ());
	QCPP_DONEG ();
}
void vr_dummy_attack_toggle ()
{
	float* const qg = qcvm->globals;
	qc::vr_dummy_attack_toggle (game::self ());
	QCPP_DONEG ();
}
void VR_Dummy_Nearest ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Dummy_Nearest (Ent (I (OFS_PARM0))).ofs ();
}
} // namespace qct
