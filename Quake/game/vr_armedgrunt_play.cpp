// vr_armedgrunt_play.cpp -- the game code of QuakeC's vr_armedgrunt_play.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_play.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr_armedkinds.h"
#include "console.h"
#include "../vr/tunables/vr_tunables_agrunt.hpp"
#include "../vr/vr_flatkick.hpp"
#include "../vr/vr_mgroups.hpp"

namespace
{
namespace g
{
constexpr int vr_ag_fall_ring_t = 37451;
constexpr int vr_ag_fall_ring = 37439;
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int vr_ag_fall_fast = 4129;
constexpr int vr_ag_fall_slow = 4130;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AG_HealthShare = 20178;
constexpr int VR_AG_Shaky = 20179;
constexpr int VR_AG_TugEasy = 20180;
constexpr int VR_AG_TugEnd = 20181;
constexpr int VR_AG_TugRagBegin = 20182;
constexpr int VR_AG_TugDownBack = 20183;
constexpr int VR_AG_TugDownBegin = 20184;
constexpr int VR_AG_TugShare = 20185;
constexpr int VR_AG_TugLimits = 20186;
constexpr int VR_AG_TugReadout = 20187;
constexpr int VR_AG_TugLostRule = 20188;
constexpr int VR_AG_TugBreak = 20189;
constexpr int VR_AG_TugGripAt = 20190;
constexpr int VR_AG_OtherHand = 20191;
constexpr int VR_AG_TugWinHand = 20192;
constexpr int VR_AG_TugPull = 20193;
constexpr int VR_AG_TugLetGoOne = 20194;
constexpr int VR_AG_TugPromote = 20195;
constexpr int VR_AG_TugJoin = 20196;
constexpr int VR_AG_TugRagFrame = 20197;
constexpr int VR_AG_RagProp = 20198;
constexpr int VR_AG_TugBegin = 20199;
constexpr int VR_AG_TugFrame = 20200;
constexpr int VR_AG_GrabBy = 20201;
constexpr int VR_AG_DisarmDamage = 20202;
constexpr int VR_AG_Striking = 20203;
constexpr int VR_AG_Parried = 20204;
constexpr int VR_AG_PlayPrecache = 20205;
constexpr int VR_AG_Thrower = 20206;
constexpr int VR_AG_DisarmTry = 20207;
constexpr int VR_AG_DisarmFeedback = 20208;
constexpr int VR_AG_SegDist = 20209;
constexpr int VR_AG_DrawnFrame = 20210;
constexpr int VR_AG_WeaponLine = 20211;
constexpr int VR_AG_SwingSpeed = 20212;
constexpr int VR_AG_SwingBefore = 20213;
constexpr int VR_AG_HandStrikes = 20214;
constexpr int VR_AG_StrikeSpeed = 20215;
constexpr int VR_AG_HandStrikeSpeed = 20216;
constexpr int VR_AG_StrikeKnock = 20217;
constexpr int VR_AG_TugStrike = 20218;
constexpr int VR_AG_TugDisarm = 20219;
constexpr int VR_AG_WeaponStruck = 20220;
constexpr int VR_AG_WeaponStruckQC = 20221;
constexpr int VR_AG_HeldByHand = 20222;
constexpr int VR_AG_HeldSwinging = 20223;
constexpr int VR_AG_FallTouch = 20224;
constexpr int VR_AG_FallImpact = 20225;
constexpr int VR_AG_FallViolent = 20226;
constexpr int VR_AG_FallLetGo = 20227;
constexpr int VR_AG_FallDrop = 20228;
constexpr int VR_AG_FallLanded = 20229;
constexpr int VR_AG_Reachable = 20230;
constexpr int VR_AG_Shunned = 20231;
constexpr int VR_AG_OwnBack = 20232;
constexpr int VR_AG_SeekStart = 20233;
constexpr int VR_AG_SeekCheck = 20234;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_of_1f_m_s {71851}; // "a blow of %.1f m/s on its weapon (%.1f in the world): und..."
constexpr game::StrImm a_blow_of_1f_m_s_2 {71853}; // "a blow of %.1f m/s on its weapon: not a strike (%s)"
constexpr game::StrImm a_blow_on_its_weapon_this {71850}; // "a blow on its weapon: this hand knocked one %.2f s ago (u..."
constexpr game::StrImm a_drop_a_ledge_or_a {71869}; // "a drop, a ledge or a liquid %.0f units on (%.0f to %.0f)"
constexpr game::StrImm a_jolt_1f_m_s_the {71852}; // "a jolt, %.1f m/s the frame before"
constexpr game::StrImm a_s_thrown_at_its_weapon {71856}; // "a %s thrown at its weapon, %.1f kg m/s"
constexpr game::StrImm a_s_thrown_at_its_weapon_2 {71857}; // "a %s thrown at its weapon, %.1f kg m/s: under %g"
constexpr game::StrImm a_step_at_its_end {71871}; // "a step at its end"
constexpr game::StrImm a_wall_0f_units_on_s {71870}; // "a wall %.0f units on (%s)"
constexpr game::StrImm an_open_hand {59322}; // "an open hand"
constexpr game::StrImm badly_hurt {71797}; // "badly hurt"
constexpr game::StrImm both_hands {71809}; // ", both hands"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm disarm_feedback_s {71849}; // "disarm feedback: %s"
constexpr game::StrImm downed {71834}; // ", downed"
constexpr game::StrImm dropped_its_weapon_as_it_fell {71865}; // "dropped its weapon as it fell (%s)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fall_speed_1f_m_s_fast {71860}; // "fall: speed %.1f m/s (fast %.2f s), v %v, into %v, lost %..."
constexpr game::StrImm fell {71866}; // "fell"
constexpr game::StrImm gave_up_on_s_s_1f {71874}; // "gave up on %s (%s, %.1f s)"
constexpr game::StrImm grabbed {71798}; // "grabbed"
constexpr game::StrImm grabbed_at_once_s {71835}; // "grabbed at once (%s)"
constexpr game::StrImm held {71861}; // ", held"
constexpr game::StrImm in_a_liquid {58515}; // "in a liquid"
constexpr game::StrImm it_downed {71808}; // ", it downed"
constexpr game::StrImm it_got_up {71831}; // "it got up"
constexpr game::StrImm it_held_on_to_vr_agrunt {71821}; // "it held on to vr_agrunt_tug_hold_max"
constexpr game::StrImm it_hit_something_at_1f_m {71864}; // "it hit something at %.1f m/s"
constexpr game::StrImm it_landed_at_1f_m_s {71867}; // "it landed at %.1f m/s"
constexpr game::StrImm it_went_down {71830}; // "it went down"
constexpr game::StrImm it_wrenches_free_at_1f {71810}; // " (it wrenches free at %.1f)"
constexpr game::StrImm its_blow_parried {71841}; // "its blow parried"
constexpr game::StrImm its_blow_parried_s {71839}; // "its blow parried (%s)"
constexpr game::StrImm its_fist {71840}; // "its fist"
constexpr game::StrImm its_hold_lost {71832}; // "its hold lost"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm let_go {53514}; // "let go"
constexpr game::StrImm lost {71802}; // "LOST"
constexpr game::StrImm lost_2 {71805}; // "lost"
constexpr game::StrImm metal_h {71845}; // "metal_h"
constexpr game::StrImm metal_m {71847}; // "metal_m"
constexpr game::StrImm no_nearer {71872}; // "no nearer"
constexpr game::StrImm no_tug_no_ragdoll_or_no {71836}; // "no tug (no ragdoll or no room)"
constexpr game::StrImm not_on_a_floor {71868}; // "not on a floor"
constexpr game::StrImm out_of_reach {58351}; // "out of reach"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pulled_out_of_its_hand_0f {71824}; // "pulled out of its hand (%.0f N s, pulled %.2f s)"
constexpr game::StrImm s_into_your_holding_hand {71855}; // "%s, into your holding hand"
constexpr game::StrImm s_nl_hand_1f_let_go {71815}; // "%s\nhand %.1f / let go %.1f cm"
constexpr game::StrImm s_nl_impulse_0f_0f_n {71814}; // "%s\nimpulse %.0f / %.0f N s; progress %.0f%%"
constexpr game::StrImm s_nl_its_grip_x_2f {71816}; // "%s\nits grip x%.2f: health %.0f%% (badly hurt at %.0f%%), %s"
constexpr game::StrImm s_nl_over_0f_n_kept {71813}; // "%s\nover %.0f N: kept %.2f / %.2f s"
constexpr game::StrImm s_nl_pull_0f_n_hold {71811}; // "%s\npull %.0f N (hold %.0f, stretch %.0f) / break %.0f N%s"
constexpr game::StrImm s_s {61208}; // "%s (%s)"
constexpr game::StrImm staggering {59348}; // "staggering"
constexpr game::StrImm steady {71806}; // "steady"
constexpr game::StrImm struck {71863}; // ", struck"
constexpr game::StrImm struck_free_by_your_other_fist {71854}; // "struck free by your other fist (%.1f m/s)"
constexpr game::StrImm stunned_by_a_parry {71796}; // "stunned by a parry"
constexpr game::StrImm swung {71862}; // " swung"
constexpr game::StrImm taken_unawares {71799}; // "taken unawares"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm too_long {71873}; // "too long"
constexpr game::StrImm torn_away {71818}; // "torn away"
constexpr game::StrImm torn_free_by_your_other_hand {71827}; // "torn free by your other hand's grab"
constexpr game::StrImm torn_out_of_its_hand_0f {71823}; // "torn out of its hand (%.0f N, pulled %.2f s)"
constexpr game::StrImm torn_out_of_its_hand_by {71822}; // "torn out of its hand by a yank (%.0f N)"
constexpr game::StrImm tug_begun_by_s_hand_g {71838}; // "tug begun by %s (hand %g): break %g N or %g N s"
constexpr game::StrImm tug_grip_its_hand_bone_g {71825}; // "tug grip: its hand bone %g at %v (its weapon at %v)"
constexpr game::StrImm tug_hand_g_joins_hand_g {71828}; // "tug: hand %g joins hand %g, %.1f units from its weapon"
constexpr game::StrImm tug_hand_g_let_go_s {71826}; // "tug: hand %g let go (%s), hand %g holds on"
constexpr game::StrImm tug_it_got_up_the_tug {71829}; // "tug: it got up: the tug goes on, it standing its ground"
constexpr game::StrImm tug_on_it_s_begun_by {71837}; // "tug on it %s begun by %s (hand %g): its pull back %.0f N,..."
constexpr game::StrImm tug_pull_0f_n_joint_0f {71833}; // "tug: pull %.0f N (joint %.0f, stretch %.0f), held %.2f s,..."
constexpr game::StrImm tug_s_after_2f_s_s {71803}; // "tug %s after %.2f s (%s; pulled %.2f s)"
constexpr game::StrImm tug_s_s_2f_s_s {71807}; // "TUG%s%s: %.2f s%s"
constexpr game::StrImm tug_s_s_nl_s {71800}; // "TUG %s: %s\n%s"
constexpr game::StrImm vr_phys_metal_h_g_wav {71842}; // "vr/phys/metal_h%g.wav"
constexpr game::StrImm vr_phys_metal_m_g_wav {71843}; // "vr/phys/metal_m%g.wav"
constexpr game::StrImm vr_phys_s_g_wav {71848}; // "vr/phys/%s%g.wav"
constexpr game::StrImm vr_phys_wood_h_g_wav {71844}; // "vr/phys/wood_h%g.wav"
constexpr game::StrImm won {71801}; // "WON"
constexpr game::StrImm won_2 {71804}; // "won"
constexpr game::StrImm wood_h {71846}; // "wood_h"
constexpr game::StrImm wrenched_free {71820}; // "wrenched free"
constexpr game::StrImm yank_0f {71812}; // ", yank %.0f"
constexpr game::StrImm you_opened_your_hand {71817}; // "you opened your hand"
constexpr game::StrImm your_hand_went_past_the_let {71819}; // "your hand went past the let-go distance from its hold"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_play.qc:79
void ArrayGet_vr_ag_fall_ring_t (float __indexg)
{
	QCPP_ENTERF (25010);
	// .float vr_ag_fall_ring_t[VR_AG_FALL_RING];  // ... and when (0: none yet)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_ag_fall_ring_t);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_ag_fall_ring_t + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_ag_fall_ring_t + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::vr_ag_fall_ring_t + 3);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 4.0f));
	QCPP_RETURNG (g::vr_ag_fall_ring_t + 3);
	return;
}

// vr_armedgrunt_play.qc:78
void ArrayGet_vr_ag_fall_ring (float __indexg)
{
	QCPP_ENTERF (25011);
	// .vector vr_ag_fall_ring[VR_AG_FALL_RING];   // ... its velocity at its last few moments moving fast and sustained
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_ag_fall_ring);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_ag_fall_ring + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_ag_fall_ring + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_ag_fall_ring + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_ag_fall_ring + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_ag_fall_ring + 5);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_ag_fall_ring + 6);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_ag_fall_ring + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_ag_fall_ring + 8);
				return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::vr_ag_fall_ring + 9);
			return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (g::vr_ag_fall_ring + 10);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_ag_fall_ring + 11);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 12.0f));
	QCPP_RETURNG (g::vr_ag_fall_ring + 11);
	return;
}


// vr_armedgrunt_play.qc:104
float VR_AG_HealthShare (Ent g_)
{
	const FnFrame frame (fnum::VR_AG_HealthShare);
	float ternary, t0;
	// return g.health / (g.max_health > 0 ? g.max_health : 30);
	t0 = E (g_)->health;
	if (E (g_)->max_health > 0.0f)
	{
		ternary = E (g_)->max_health;
	}
	else
	{
		ternary = 30.0f;
	}
	return t0 / ternary;
}

// ogretough (his words 2026-12-24: an armed ogre "should be harder, not impossible, to stagger, disarm, leg sweep etc. Now
// punching anywhere near its hand/arm disarms it"): how hard its weapon is to take, its monster group's Disarm Resistance
// (1 every kind's but the armed ogre's: today's numbers, no roll more). Every way of losing it asks this: a blow's or a
// throw's least speed or momentum and a tug's forces times it, a blow's least damage times its square (a blow's energy), the
// chances of a parry, of a strike into its raised parry and of a shot divided by it.
float VR_AG_DisarmResist (Ent g_)
{
	return qc::clamp (qvr::mgroups::value (g_.ed (), qvr::mgroups::Param::Disarm), 0.1f, 10.0f);
}

// Down to the share of its health at which a grab takes its weapon at once (a tough one's lower).
static bool VR_AG_BadlyHurt (Ent g_)
{
	QCPP_VM ();
	return qc::VR_AG_HealthShare (g_) <=
	       qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hurt) / qbi::max_ (1.0f, qc::VR_AG_DisarmResist (g_));
}

// vr_armedgrunt_play.qc:110
Str VR_AG_Shaky (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Shaky);
	int ternary;
	// if(g.vr_knockdown)
	if (E (g_)->vr_knockdown != 0.0f)
	{
		// return g.vr_kd_stagger ? "staggering" : "knocked down";
		if (E (g_)->vr_kd_stagger != 0.0f)
		{
			ternary = qstr::staggering.id ();
			return Str (ternary);
		}
		ternary = qstr::knocked_down.id ();
		return Str (ternary);
	}
	// if(time < g.vr_parry_stagger_until)
	if (G->time < E (g_)->vr_parry_stagger_until)
	{
		// return "stunned by a parry";
		return qstr::stunned_by_a_parry;
	}
	// if(VR_AG_HealthShare(g) <= cvar_hget(cvarh_vr_agrunt_tug_hurt))
	if (VR_AG_BadlyHurt (g_))
	{
		// return "badly hurt";
		return qstr::badly_hurt;
	}
	// return "";
	return qstr::empty;
}

// vr_armedgrunt_play.qc:128
Str VR_AG_TugEasy (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugEasy);
	float t2 = F (87048); // (read before written on a path: the VM's slot)
	float t0;
	int why;
	glm::vec3 to;
	// if(!cvar_hget(cvarh_vr_agrunt_tug))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug);
	if (!QI (t0))
	{
		// return "grabbed";
		return qstr::grabbed;
	}
	// string why = VR_AG_Shaky(g);
	why = qc::VR_AG_Shaky (g_).id ();
	// if(why != "")
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		// return why;
		return Str (why);
	}
	// makevectors('0 1 0' * g.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// vector to = pl.origin - g.origin;
	to = E (pl)->origin - E (g_)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// if(g.enemy != pl && v_forward * normalize(to) < 0)
	t0 = E (g_)->enemy != pl;
	if (QI (t0))
	{
		t2 = qdot (G->v_forward, qbi::normalize (to)) < 0.0f;
	}
	if (t0 && t2 && qc::VR_AG_DisarmResist (g_) <= 1.0f) // (a tough one's grip holds though it does not see you: the tug)
	{
		// return "taken unawares";
		return qstr::taken_unawares;
	}
	// return "";
	return qstr::empty;
}

// vr_armedgrunt_play.qc:151
void VR_AG_TugEnd (Ent g_, float won, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugEnd);
	float stumble, ternary_77506, ternary_77509, ternary_77510, t0;
	int pl, ternary, ternary_77504, ternary_77507;
	glm::vec3 v0;
	// entity pl = g.vr_ag_tug_pl;
	pl = E (g_)->vr_ag_tug_pl.ofs ();
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// debugdisarmnote(g, 6, g.origin + '0 0 40', sprintf("TUG %s: %s\n%s", won ? "WON" : "LOST",
		v0 = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 40.0f);
		if (won != 0.0f)
		{
			ternary = qstr::won.id ();
		}
		else
		{
			ternary = qstr::lost.id ();
			// won ? why : sprintf("%s (%s)", VR_AG_TugLostRule(why), why), VR_AG_TugReadout(g)));
		}
		if (won != 0.0f)
		{
			ternary_77504 = why.id ();
		}
		else
		{
			I (OFS_RETURN) = qc::VR_AG_TugLostRule (why).id ();
			ternary_77504 = bi::sprintf (qstr::s_s, F (OFS_RETURN), why).id ();
		}
		I (OFS_RETURN) = qc::VR_AG_TugReadout (g_).id ();
		bi::sprintf (qstr::tug_s_s_nl_s, ternary, ternary_77504, F (OFS_RETURN));
		bi::debugdisarmnote (g_, 6.0f, v0, Str (QI (F (OFS_RETURN))));
	}
	// float stumble = won ? max(0, cvar_hget(cvarh_vr_agrunt_tug_won_stumble)) : VR_AG_TUG_RECOVER;
	if (won != 0.0f)
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_won_stumble));
		ternary_77506 = t0;
	}
	else
	{
		ternary_77506 = G->VR_CARRY_GRIP_WINDOW_;
	}
	stumble = ternary_77506;
	// ragdolltug(g, pl, g.vr_ag_tug_hand, 2, '0 0 0', stumble);
	qc::ragdolltug (g_, Ent (pl), E (g_)->vr_ag_tug_hand, 2.0f, glm::vec3 (0.0f, 0.0f, 0.0f), stumble, F (OFS_PARM6));
	// g.vr_ag_tug_pl = world;
	g_.set (&qfields::vr_ag_tug_pl, G->world);
	// g.vr_ag_tug_two = 0;
	g_.set (&qfields::vr_ag_tug_two, 0.0f);
	// g.vr_ag_tug_down = 0;
	g_.set (&qfields::vr_ag_tug_down, 0.0f);
	// pl.vr_ag_knock_at = time + 0.5; // (no blow on its weapon from your hands as the struggle ends: a headbutt's or a shove's push)
	Ent (pl).set (&qfields::vr_ag_knock_at, G->time + 0.5f);
	// pl.vr_ag_knock_off = time + 0.5;
	Ent (pl).set (&qfields::vr_ag_knock_off, G->time + 0.5f);
	// vr_ag_tug_why = why;
	G->vr_ag_tug_why = why;
	// if(won)
	if (won != 0.0f)
	{
		// g.vr_ag_tug_wins = g.vr_ag_tug_wins + 1;
		g_.set (&qfields::vr_ag_tug_wins, E (g_)->vr_ag_tug_wins + 1.0f);
		// else
		// g.vr_ag_tug_losses = g.vr_ag_tug_losses + 1;
	}
	else
	{
		g_.set (&qfields::vr_ag_tug_losses, E (g_)->vr_ag_tug_losses + 1.0f);
		// g.vr_ag_tug_cool = time + VR_AG_TUG_COOL;
		g_.set (&qfields::vr_ag_tug_cool, G->time + qk::VR_AG_TUG_COOL);
		// VR_AG_Log(sprintf("tug %s after %.2f s (%s; pulled %.2f s)", won ? "won" : "lost", time - g.vr_ag_tug_since, why,
	}
	if (won != 0.0f)
	{
		ternary_77507 = qstr::won_2.id ();
	}
	else
	{
		ternary_77507 = qstr::lost_2.id ();
	}
	// g.vr_ag_tug_prog));
	qc::VR_AG_Log (Str (QI (
	    bi::sprintf (qstr::tug_s_after_2f_s_s, ternary_77507, G->time - E (g_)->vr_ag_tug_since, why, E (g_)->vr_ag_tug_prog)
	        .bits ())));
	// if(pl.flags & FL_CLIENT)
	if ((float)((int)E (pl)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// entity oldself = self;
		// self = pl;
		const SelfScope selfScope {Ent (pl)};
		// haptic(g.vr_ag_tug_hand, 0, won ? 0.15 : 0.25, won ? 120 : 60, 1);
		if (won != 0.0f)
		{
			ternary_77509 = 0.150000006f;
		}
		else
		{
			ternary_77509 = 0.25f;
		}
		if (won != 0.0f)
		{
			ternary_77510 = 120.0f;
		}
		else
		{
			ternary_77510 = 60.0f;
		}
		bi::haptic (E (g_)->vr_ag_tug_hand, 0.0f, ternary_77509, ternary_77510, 1.0f);
		// self = oldself;
	}
	// };
}

// vr_armedgrunt_play.qc:195
float VR_AG_TugRagBegin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugRagBegin);
	float cap, wasFlags, ternary, strength, grip, t0, t2;
	int p;
	glm::vec3 way, wasVel;
	// if(g.vr_knockdown || !canragdoll(g) || !ragdollcanstagger(g) || !g.vr_ag_prop)
	t0 = E (g_)->vr_knockdown;
	t2 = t0 != 0.0f;
	if (!QI (t2))
	{
		t2 = !bi::canragdoll (g_);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !bi::ragdollcanstagger (g_);
	}
	if ((t0 || t2) || QCPP_ENOT (E (g_)->vr_ag_prop))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// vector way = g.origin - pl.origin;
	way = E (g_)->origin - E (pl)->origin;
	// way_z = 0;
	way.z = 0.0f;
	// if(vlen(way) < 1)
	t0 = qbi::vlen (way) < 1.0f;
	if (QI (t0))
	{
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// way = v_forward * -1;
		way = G->v_forward * -1.0f;
	}
	// way = normalize(way);
	way = qbi::normalize (way);
	// float cap = max(0, cvar_hget(cvarh_vr_agrunt_tug_hold_max));
	cap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hold_max));
	// vector wasVel = g.velocity;
	wasVel = E (g_)->velocity;
	// float wasFlags = g.flags;
	wasFlags = E (g_)->flags;
	// g.velocity = '0 0 0';
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.flags = g.flags | FL_ONGROUND;
	g_.set (&qfields::flags, (float)((int)E (g_)->flags | (int)qk::FL_ONGROUND));
	// if(!VR_Knockdown_Start(g))
	t0 = qc::VR_Knockdown_Start (g_);
	if (!QI (t0))
	{
		// g.velocity = wasVel;
		g_.set (&qfields::velocity, wasVel);
		// g.flags = wasFlags;
		g_.set (&qfields::flags, wasFlags);
		// return FALSE;
		return 0.0f;
	}
	// if(!ragdollstagger(g, way, 0, 1, 0, cap > 0 ? cap + 2 : 600, TRUE))
	if (cap > 0.0f)
	{
		ternary = cap + 2.0f;
	}
	else
	{
		ternary = 600.0f;
	}
	t0 = bi::ragdollstagger (g_, way, 0.0f, 1.0f, 0.0f, ternary, G->TRUE_);
	if (!QI (t0))
	{
		// ragdollshovetopple(g, way, 0.3, FALSE, 0); // (its ragdoll made, no stagger: down; the grab takes it: shaky)
		bi::ragdollshovetopple (g_, way, 0.300000012f, G->cVR_OffHand, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// g.vr_kd_stagger = 1;
	g_.set (&qfields::vr_kd_stagger, 1.0f);
	// g.vr_kd_balance = 1;
	g_.set (&qfields::vr_kd_balance, 1.0f);
	// g.vr_kd_dir = way;
	g_.set (&qfields::vr_kd_dir, way);
	// g.nextthink = time + 0.05;
	g_.set (&qfields::nextthink, G->time + 0.0500000007f);
	// float strength = cvar_hget(cvarh_vr_agrunt_tug_strength);
	strength = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strength);
	// float grip = min(6000, max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * 3);
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 3.0f;
	grip = qbi::min_ (6000.0f, t0);
	// if(!ragdolltug(g, pl, h, 0, VR_AG_TugGripAt(g, p), strength, grip)) // (its weapon hand's limb)
	t0 = qc::ragdolltug (g_, pl, h, 0.0f, qc::VR_AG_TugGripAt (g_, Ent (p)), strength, grip);
	if (!QI (t0))
	{
		// ragdolltug(g, pl, h, 2, '0 0 0', 0.1); // (up again at once; the grab takes it: staggering)
		qc::ragdolltug (g_, pl, h, 2.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 0.100000001f, F (OFS_PARM6));
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_play.qc:245
float VR_AG_TugDownBack (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugDownBack);
	float t0;
	// return 0.5 * max(0, cvar_hget(cvarh_vr_agrunt_tug_pull_force)) * max(0, cvar_hget(cvarh_vr_agrunt_tug_strength)) *
	t0 = 0.5f * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_force));
	t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strength));
	// max(0, g.vr_ag_tug_down);
	t0 = t0 * qbi::max_ (0.0f, E (g_)->vr_ag_tug_down);
	return t0;
}

// vr_armedgrunt_play.qc:256
float VR_AG_TugDownBegin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugDownBegin);
	float t1 = F (87048); // (read before written on a path: the VM's slot)
	float grip;
	int t0;
	glm::vec3 v0;
	// if(!g.vr_ag_prop || !isragdoll(g) || g.vr_ag_tug_down <= 0)
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	if (!t0)
	{
		t1 = !bi::isragdoll (g_);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = E (g_)->vr_ag_tug_down <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float grip = min(6000, max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * 3);
	t0 = QI (qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 3.0f);
	grip = qbi::min_ (6000.0f, QF (t0));
	// return ragdolltug(g, pl, h, 6, VR_AG_TugGripAt(g, g.vr_ag_prop), VR_AG_TugDownBack(g), grip);
	v0 = qc::VR_AG_TugGripAt (g_, E (g_)->vr_ag_prop);
	return qc::ragdolltug (g_, pl, h, 6.0f, v0, qc::VR_AG_TugDownBack (g_), grip);
}

// vr_armedgrunt_play.qc:269
float VR_AG_TugShare (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugShare);
	float ease, t0;
	// float ease = min(1, max(0, cvar_hget(cvarh_vr_agrunt_tug_hurt_ease)));
	ease = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hurt_ease)));
	// return 1 - ease * (1 - min(1, max(0, VR_AG_HealthShare(g))));
	t0 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, qc::VR_AG_HealthShare (g_)));
	return (1.0f - (ease * t0)) * qc::VR_AG_DisarmResist (g_);
}

// vr_armedgrunt_play.qc:283
void VR_AG_TugLimits (Ent g_, float ez)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugLimits);
	float share, snap, ternary;
	// float share = VR_AG_TugShare(g) * ez;
	share = qc::VR_AG_TugShare (g_) * ez;
	// vr_ag_tl_brk = max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * share;
	G->vr_ag_tl_brk = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * share;
	// vr_ag_tl_need = max(0.01, cvar_hget(cvarh_vr_agrunt_tug_break_impulse)) * share;
	G->vr_ag_tl_need = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse)) * share;
	// vr_ag_tl_least = max(0, cvar_hget(cvarh_vr_agrunt_tug_pull_force)) * share;
	G->vr_ag_tl_least = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_force)) * share;
	// vr_ag_tl_hold = max(0, cvar_hget(cvarh_vr_agrunt_tug_pull_time)) * ez;
	G->vr_ag_tl_hold = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_time)) * ez;
	// if(g.vr_ag_tug_down > 0)
	if (E (g_)->vr_ag_tug_down > 0.0f)
	{
		// vr_ag_tl_need = vr_ag_tl_need * g.vr_ag_tug_down;
		G->vr_ag_tl_need = G->vr_ag_tl_need * E (g_)->vr_ag_tug_down;
		// vr_ag_tl_hold = vr_ag_tl_hold * g.vr_ag_tug_down;
		G->vr_ag_tl_hold = G->vr_ag_tl_hold * E (g_)->vr_ag_tug_down;
	}
	// float snap = cvar_hget(cvarh_vr_agrunt_tug_snap);
	snap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_snap);
	// vr_ag_tl_snap = snap > 0 ? vr_ag_tl_brk * snap : 0;
	if (snap > 0.0f)
	{
		ternary = G->vr_ag_tl_brk * snap;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_ag_tl_snap = ternary;
	// };
}

// vr_armedgrunt_play.qc:303
Str VR_AG_TugReadout (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugReadout);
	float h, cap, ternary_77511, d, ternary_77514, lg, ternary_77516, cm, ternary_77518, ternary_77519, t0, t1, t2;
	int pl, s, hurt, ternary, ternary_77505, ternary_77506, ternary_77508, ternary_77509, ternary_77510, ternary_77512;
	// entity pl = g.vr_ag_tug_pl;
	pl = E (g_)->vr_ag_tug_pl.ofs ();
	// float h = g.vr_ag_tug_hand;
	h = E (g_)->vr_ag_tug_hand;
	// string hurt = (g.vr_ag_tug_down <= 0 && g.vr_kd_stagger) ? "" : VR_AG_Shaky(g);
	t1 = E (g_)->vr_kd_stagger;
	if ((E (g_)->vr_ag_tug_down <= 0.0f) && t1)
	{
		ternary = qstr::empty.id ();
	}
	else
	{
		ternary = qc::VR_AG_Shaky (g_).id ();
	}
	hurt = ternary;
	// if(hurt == "" && g.vr_ag_tug_down <= 0)
	t0 = QCPP_SEQ (hurt, qstr::empty);
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_tug_down <= 0.0f;
	}
	if (t0 && t1)
	{
		// hurt = time < g.vr_parry_stagger_until ? "stunned by a parry"
		if (G->time < E (g_)->vr_parry_stagger_until)
		{
			ternary_77505 = qstr::stunned_by_a_parry.id ();
			// : VR_AG_HealthShare(g) <= cvar_hget(cvarh_vr_agrunt_tug_hurt) ? "badly hurt" : "";
		}
		else
		{
			t0 = qc::VR_AG_HealthShare (g_);
			t0 = t0 <= qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hurt);
			if (QI (t0))
			{
				ternary_77506 = qstr::badly_hurt.id ();
			}
			else
			{
				ternary_77506 = qstr::empty.id ();
			}
			ternary_77505 = ternary_77506;
		}
		hurt = ternary_77505;
	}
	// if(hurt == "")
	if (QCPP_SEQ (hurt, qstr::empty))
	{
		// hurt = "steady";
		hurt = qstr::steady.id ();
	}
	// float cap = cvar_hget(cvarh_vr_agrunt_tug_hold_max);
	cap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hold_max);
	// s = sprintf("TUG%s%s: %.2f s%s", g.vr_ag_tug_down > 0 ? ", it downed" : "",
	if (E (g_)->vr_ag_tug_down > 0.0f)
	{
		ternary_77508 = qstr::it_downed.id ();
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
		// g.vr_ag_tug_two ? ", both hands" : "", time - g.vr_ag_tug_since,
	}
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		ternary_77509 = qstr::both_hands.id ();
	}
	else
	{
		ternary_77509 = qstr::empty.id ();
	}
	t0 = G->time - E (g_)->vr_ag_tug_since;
	// cap > 0 ? sprintf(" (it wrenches free at %.1f)", cap) : "");
	if (cap > 0.0f)
	{
		t1 = bi::sprintf (qstr::it_wrenches_free_at_1f, cap).bits ();
		ternary_77510 = QI (t1);
	}
	else
	{
		ternary_77510 = qstr::empty.id ();
	}
	s = bi::sprintf (qstr::tug_s_s_2f_s_s, ternary_77508, ternary_77509, t0, ternary_77510).id ();
	// VR_AG_TugLimits(g, g.vr_ag_tug_two ? min(1, max(0.05, cvar_hget(cvarh_vr_agrunt_tug_two_hand_ease))) : 1);
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		t0 = qbi::min_ (1.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_two_hand_ease)));
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 1.0f;
	}
	qc::VR_AG_TugLimits (g_, ternary_77511);
	// vr_ag_tug_fstretch, vr_ag_tl_brk, vr_ag_tl_snap > 0 ? sprintf(", yank %.0f", vr_ag_tl_snap) : "");
	if (G->vr_ag_tl_snap > 0.0f)
	{
		t0 = bi::sprintf (qstr::yank_0f, G->vr_ag_tl_snap).bits ();
		ternary_77512 = QI (t0);
	}
	else
	{
		ternary_77512 = qstr::empty.id ();
	}
	s = bi::sprintf (qstr::s_nl_pull_0f_n_hold, s, G->vr_ag_tug_force, G->vr_ag_tug_fjoint, G->vr_ag_tug_fstretch, G->vr_ag_tl_brk, ternary_77512)
	        .id ();
	// s = sprintf("%s\nover %.0f N: kept %.2f / %.2f s", s, vr_ag_tl_least, g.vr_ag_tug_held, vr_ag_tl_hold);
	s = bi::sprintf (qstr::s_nl_over_0f_n_kept, s, G->vr_ag_tl_least, E (g_)->vr_ag_tug_held, G->vr_ag_tl_hold).id ();
	// min(1, g.vr_ag_tug_prog) * 100);
	t0 = qbi::min_ (1.0f, E (g_)->vr_ag_tug_prog) * 100.0f;
	s = bi::sprintf (qstr::s_nl_impulse_0f_0f_n, s, E (g_)->vr_ag_tug_imp, G->vr_ag_tl_need, t0).id ();
	// float d = pl ? ragdolltug(g, pl, h, 7) : -1;
	if (pl)
	{
		t0 = qc::ragdolltug (g_, Ent (pl), h, 7.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		ternary_77514 = t0;
	}
	else
	{
		ternary_77514 = -1.0f;
	}
	d = ternary_77514;
	// float lg = pl ? ragdolltug(g, pl, h, 8) : -1;
	if (pl)
	{
		t0 = qc::ragdolltug (g_, Ent (pl), h, 8.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		ternary_77516 = t0;
	}
	else
	{
		ternary_77516 = -1.0f;
	}
	lg = ternary_77516;
	// float cm = 100 / VRMetersToUnits();
	cm = 100.0f / qc::VRMetersToUnits ();
	// s = sprintf("%s\nhand %.1f / let go %.1f cm", s, d >= 0 ? d * cm : -1, lg >= 0 ? lg * cm : -1);
	if (d >= 0.0f)
	{
		ternary_77518 = d * cm;
	}
	else
	{
		ternary_77518 = -1.0f;
	}
	if (lg >= 0.0f)
	{
		ternary_77519 = lg * cm;
	}
	else
	{
		ternary_77519 = -1.0f;
	}
	s = bi::sprintf (qstr::s_nl_hand_1f_let_go, s, ternary_77518, ternary_77519).id ();
	// return sprintf("%s\nits grip x%.2f: health %.0f%% (badly hurt at %.0f%%), %s", s, VR_AG_TugShare(g),
	// VR_AG_HealthShare(g) * 100, cvar_hget(cvarh_vr_agrunt_tug_hurt) * 100, hurt);
	t0 = qc::VR_AG_TugShare (g_);
	t1 = qc::VR_AG_HealthShare (g_) * 100.0f;
	t2 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hurt) * 100.0f;
	return bi::sprintf (qstr::s_nl_its_grip_x_2f, s, t0, t1, t2, hurt);
}

// vr_armedgrunt_play.qc:338
Str VR_AG_TugLostRule (Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugLostRule);
	// if(why == "let go")
	if (QCPP_SEQ (why, qstr::let_go))
	{
		// return "you opened your hand";
		return qstr::you_opened_your_hand;
	}
	// if(why == "torn away")
	if (QCPP_SEQ (why, qstr::torn_away))
	{
		// return "your hand went past the let-go distance from its hold";
		return qstr::your_hand_went_past_the_let;
	}
	// if(why == "wrenched free")
	if (QCPP_SEQ (why, qstr::wrenched_free))
	{
		// return "it held on to vr_agrunt_tug_hold_max";
		return qstr::it_held_on_to_vr_agrunt;
	}
	// return why;
	return why;
}

// vr_armedgrunt_play.qc:355
Str VR_AG_TugBreak (Ent g_, float f, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugBreak);
	float ez, ternary, brk, need, least, hold, snap, ternary_77509, t0;
	int t1;
	// float ez = vr_ag_tug_ease > 0 ? vr_ag_tug_ease : 1;
	if (G->vr_ag_tug_ease > 0.0f)
	{
		ternary = G->vr_ag_tug_ease;
	}
	else
	{
		ternary = 1.0f;
	}
	ez = ternary;
	// VR_AG_TugLimits(g, ez); // (both hands on: eased)
	qc::VR_AG_TugLimits (g_, ez);
	// float brk = vr_ag_tl_brk;
	brk = G->vr_ag_tl_brk;
	// float need = vr_ag_tl_need;
	need = G->vr_ag_tl_need;
	// float least = vr_ag_tl_least;
	least = G->vr_ag_tl_least;
	// float hold = vr_ag_tl_hold;
	hold = G->vr_ag_tl_hold;
	// float snap = cvar_hget(cvarh_vr_agrunt_tug_snap);
	snap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_snap);
	// vr_ag_tug_force = f;
	G->vr_ag_tug_force = f;
	// g.vr_ag_tug_peak = max(g.vr_ag_tug_peak, f);
	g_.set (&qfields::vr_ag_tug_peak, qbi::max_ (E (g_)->vr_ag_tug_peak, f));
	// if(f >= least)
	if (f >= least)
	{
		// g.vr_ag_tug_held = g.vr_ag_tug_held + dt;
		g_.set (&qfields::vr_ag_tug_held, E (g_)->vr_ag_tug_held + dt);
		// g.vr_ag_tug_imp = g.vr_ag_tug_imp + f * dt;
		t0 = E (g_)->vr_ag_tug_imp + (f * dt);
		g_.set (&qfields::vr_ag_tug_imp, t0);
		// else
		// g.vr_ag_tug_held = max(0, g.vr_ag_tug_held - dt * 2); // (let up: it gets its grip back)
	}
	else
	{
		g_.set (&qfields::vr_ag_tug_held, qbi::max_ (0.0f, E (g_)->vr_ag_tug_held - (dt * 2.0f)));
		// g.vr_ag_tug_imp = max(0, g.vr_ag_tug_imp - need * 0.5 * dt);
		g_.set (&qfields::vr_ag_tug_imp, qbi::max_ (0.0f, E (g_)->vr_ag_tug_imp - ((need * 0.5f) * dt)));
		// g.vr_ag_tug_prog = min(g.vr_ag_tug_imp / need, hold > 0 ? g.vr_ag_tug_held / hold : 1);
	}
	t0 = E (g_)->vr_ag_tug_imp / need;
	t1 = QI (hold > 0.0f);
	if (t1)
	{
		t1 = QI (E (g_)->vr_ag_tug_held);
		ternary_77509 = QF (t1) / hold;
	}
	else
	{
		ternary_77509 = 1.0f;
	}
	g_.set (&qfields::vr_ag_tug_prog, qbi::min_ (t0, ternary_77509));
	// if(snap > 0 && f >= brk * snap)
	t0 = snap > 0.0f;
	if (QI (t0))
	{
		t1 = QI (f >= (brk * snap));
	}
	if (t0 && QF (t1))
	{
		// return sprintf("torn out of its hand by a yank (%.0f N)", f);
		return bi::sprintf (qstr::torn_out_of_its_hand_by, f);
	}
	// if(g.vr_ag_tug_held < hold)
	if (E (g_)->vr_ag_tug_held < hold)
	{
		// return "";
		return qstr::empty;
	}
	// if(f >= brk)
	if (f >= brk)
	{
		// return sprintf("torn out of its hand (%.0f N, pulled %.2f s)", f, g.vr_ag_tug_held);
		return bi::sprintf (qstr::torn_out_of_its_hand_0f, f, E (g_)->vr_ag_tug_held);
	}
	// if(g.vr_ag_tug_imp >= need)
	if (E (g_)->vr_ag_tug_imp >= need)
	{
		// return sprintf("pulled out of its hand (%.0f N s, pulled %.2f s)", g.vr_ag_tug_imp, g.vr_ag_tug_held);
		return bi::sprintf (qstr::pulled_out_of_its_hand_0f, E (g_)->vr_ag_tug_imp, E (g_)->vr_ag_tug_held);
	}
	// return "";
	return qstr::empty;
}

// vr_armedgrunt_play.qc:400
glm::vec3 VR_AG_TugGripAt (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugGripAt);
	float ternary;
	glm::vec3 hv, at;
	// vector hv = weapondrawnpose(g, p.vr_ag_left ? 1 : 0, 36);
	if (E (p)->vr_ag_left != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	hv = bi::weapondrawnpose (g_, ternary, 36.0f);
	// if(hv_x >= 0)
	if (hv.x >= 0.0f)
	{
		// vector at = ragdollpoint(g, hv_x, '0 0 0', 2);
		at = bi::ragdollpoint (g_, hv.x, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		// VR_AG_Log(sprintf("tug grip: its hand bone %g at %v (its weapon at %v)", hv_x, at, p.origin));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::tug_grip_its_hand_bone_g, hv.x, at, E (p)->origin).bits ())));
		// if(at != '0 0 0')
		if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// return at;
			return at;
		}
		// return p.origin;
	}
	return E (p)->origin;
}

// vr_armedgrunt_play.qc:417
float VR_AG_OtherHand (float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_OtherHand);
	float ternary;
	// float(float h) VR_AG_OtherHand = { return h == cVR_MainHand ? cVR_OffHand : cVR_MainHand; };
	if (h == G->TRUE_)
	{
		ternary = G->cVR_OffHand;
		return ternary;
	}
	ternary = G->TRUE_;
	return ternary;
}

// vr_armedgrunt_play.qc:423
float VR_AG_TugWinHand (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugWinHand);
	float h, last, ternary, first, t0;
	// float h = g.vr_ag_tug_hand;
	h = E (g_)->vr_ag_tug_hand;
	// if(!g.vr_ag_tug_two)
	if (!QI (E (g_)->vr_ag_tug_two))
	{
		// return h;
		return h;
	}
	// float last = g.vr_ag_tug_since2 >= g.vr_ag_tug_since ? VR_AG_OtherHand(h) : h;
	if (E (g_)->vr_ag_tug_since2 >= E (g_)->vr_ag_tug_since)
	{
		t0 = qc::VR_AG_OtherHand (h);
		ternary = t0;
	}
	else
	{
		ternary = h;
	}
	last = ternary;
	// float first = VR_AG_OtherHand(last);
	first = qc::VR_AG_OtherHand (last);
	// if(!VR_Hand_Free(pl, last, VR_HANDFREE_LOCKED) && VR_Hand_Free(pl, first, VR_HANDFREE_LOCKED))
	if (!qc::VR_Hand_Free (pl, last, qk::VR_HANDFREE_LOCKED) && qc::VR_Hand_Free (pl, first, qk::VR_HANDFREE_LOCKED))
	{
		// return first;
		return first;
	}
	// return last;
	return last;
}

// vr_armedgrunt_play.qc:443
float VR_AG_TugPull (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugPull);
	float fj, st, fs, ternary, m, ternary_77507, ternary_77508, ternary_77509, ternary_77510;
	// float fj = ragdolltug(g, pl, h, 1);
	fj = qc::ragdolltug (g_, pl, h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	// if(fj < 0)
	if (fj < 0.0f)
	{
		// return -1;
		return -1.0f;
	}
	// float st = ragdolltug(g, pl, h, 3);
	st = qc::ragdolltug (g_, pl, h, 3.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	// float fs = st > 0 ? st * max(0, cvar_hget(cvarh_vr_agrunt_tug_stiffness)) : 0;
	if (st > 0.0f)
	{
		ternary = st * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_stiffness));
	}
	else
	{
		ternary = 0.0f;
	}
	fs = ternary;
	// vr_ag_tug_fjoint = fj;
	G->vr_ag_tug_fjoint = fj;
	// vr_ag_tug_fstretch = fs;
	G->vr_ag_tug_fstretch = fs;
	// A downed one's: the stretch until your hand has drawn its arm 5 cm out, or has gone 5 cm out from where it took hold
	// (its body dragged along by its weapon: no stretch, yet your pull, its drag in the hold's force); then the larger.
	// (The hold's force alone, the hand still, carries its own fall: a falling sword grunt tore it out of a still hand.)
	// float m = g.vr_ag_tug_down > 0 ? (st > 0.05 || ragdolltug(g, pl, h, 18) > 0.05 ? 2 : 1) : cvar_hget(cvarh_vr_agrunt_tug_measure);
	if (E (g_)->vr_ag_tug_down > 0.0f)
	{
		if (st > 0.0500000007f ||
		    qc::ragdolltug (g_, pl, h, 18.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) > 0.0500000007f)
		{
			ternary_77507 = 2.0f;
		}
		else
		{
			ternary_77507 = 1.0f;
		}
		ternary_77508 = ternary_77507;
	}
	else
	{
		ternary_77508 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_measure);
	}
	m = ternary_77508;
	// return m == 0 ? fj : (m == 1 ? fs : max(fj, fs));
	if (m == 0.0f)
	{
		ternary_77509 = fj;
		return ternary_77509;
	}
	if (m == 1.0f)
	{
		ternary_77510 = fs;
	}
	else
	{
		ternary_77510 = qbi::max_ (fj, fs);
	}
	ternary_77509 = ternary_77510;
	return ternary_77509;
}

// vr_armedgrunt_play.qc:462
void VR_AG_TugLetGoOne (Ent g_, Ent pl, float hh, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugLetGoOne);
	// ragdolltug(g, pl, hh, 4);
	qc::ragdolltug (g_, pl, hh, 4.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	// g.vr_ag_tug_two = 0;
	g_.set (&qfields::vr_ag_tug_two, 0.0f);
	// VR_AG_Log(sprintf("tug: hand %g let go (%s), hand %g holds on", hh, why, VR_AG_OtherHand(hh)));
	F (OFS_RETURN) = qc::VR_AG_OtherHand (hh);
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::tug_hand_g_let_go_s, hh, why, F (OFS_RETURN)).bits ())));
	// };
}

// vr_armedgrunt_play.qc:470
void VR_AG_TugPromote (Ent g_, Ent pl, Str why)
{
	const FnFrame frame (fnum::VR_AG_TugPromote);
	float h, h2;
	// float h = g.vr_ag_tug_hand;
	h = E (g_)->vr_ag_tug_hand;
	// float h2 = VR_AG_OtherHand(h);
	h2 = qc::VR_AG_OtherHand (h);
	// VR_AG_TugLetGoOne(g, pl, h, why);
	qc::VR_AG_TugLetGoOne (g_, pl, h, why);
	// g.vr_ag_tug_hand = h2;
	g_.set (&qfields::vr_ag_tug_hand, h2);
	// g.vr_ag_tug_since = g.vr_ag_tug_since2;
	g_.set (&qfields::vr_ag_tug_since, E (g_)->vr_ag_tug_since2);
	// };
}

// vr_armedgrunt_play.qc:482
float VR_AG_TugJoin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugJoin);
	float h1, ternary, grip, dn, ternary_77507, ternary_77508, t0, t1;
	int p;
	glm::vec3 v0, v4;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// if(!p || g.vr_ag_tug_two || h == g.vr_ag_tug_hand)
	t1 = E (g_)->vr_ag_tug_two;
	if ((QCPP_ENOT (p) || t1) || h == E (g_)->vr_ag_tug_hand)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(cvar_hget(cvarh_vr_agrunt_tug_second_grab))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_second_grab) != 0.0f;
	if (QI (t0))
	{
		// float h1 = VR_Hand_Free(pl, h, VR_HANDFREE_LOCKED) ? h : g.vr_ag_tug_hand;
		t0 = qc::VR_Hand_Free (pl, h, qk::VR_HANDFREE_LOCKED) != 0.0f;
		if (QI (t0))
		{
			ternary = h;
		}
		else
		{
			ternary = E (g_)->vr_ag_tug_hand;
		}
		h1 = ternary;
		// VR_AG_TugEnd(g, TRUE, "torn free by your other hand's grab");
		qc::VR_AG_TugEnd (g_, G->TRUE_, qstr::torn_free_by_your_other_hand);
		// VR_AG_Yank(g, pl, h1);
		qc::VR_AG_Yank (g_, pl, h1);
		// return TRUE;
		return G->TRUE_;
	}
	// float grip = min(6000, max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * 3);
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 3.0f;
	grip = qbi::min_ (6000.0f, t0);
	// float dn = g.vr_ag_tug_down > 0; // (a downed one's hold: ragdolltug 6, its arm's pull in N)
	dn = E (g_)->vr_ag_tug_down > 0.0f;
	// if(!ragdolltug(g, pl, h, dn ? 6 : 0, VR_AG_TugGripAt(g, p),
	if (dn != 0.0f)
	{
		ternary_77507 = 6.0f;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	// dn ? VR_AG_TugDownBack(g) : cvar_hget(cvarh_vr_agrunt_tug_strength), grip))
	v0 = qc::VR_AG_TugGripAt (g_, Ent (p));
	if (dn != 0.0f)
	{
		t0 = qc::VR_AG_TugDownBack (g_);
		ternary_77508 = t0;
	}
	else
	{
		ternary_77508 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strength);
	}
	t0 = qc::ragdolltug (g_, pl, h, ternary_77507, v0, ternary_77508, grip);
	if (!QI (t0))
	{
		// return TRUE; // (no hold for it: swallowed, as before)
		return G->TRUE_;
	}
	// g.vr_ag_tug_two = 1;
	g_.set (&qfields::vr_ag_tug_two, 1.0f);
	// g.vr_ag_tug_since2 = time;
	g_.set (&qfields::vr_ag_tug_since2, G->time);
	// vlen(VRGetEntHandPos(pl, h) - p.origin)));
	v4 = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
	F (OFS_RETURN) = qbi::vlen (v4 - E (p)->origin);
	qc::VR_AG_Log (
	    Str (QI (bi::sprintf (qstr::tug_hand_g_joins_hand_g, h, E (g_)->vr_ag_tug_hand, F (OFS_RETURN)).bits ())));
	// entity oldself = self;
	// self = pl;
	{
		const SelfScope selfScope (pl);
		// haptic(h, 0, 0.1, 80, 0.6);
		bi::haptic (h, 0.0f, 0.100000001f, 80.0f, 0.600000024f);
		// self = oldself;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_play.qc:518
float VR_AG_TugRagFrame (Ent g_, Ent p, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugRagFrame);
	float t1 = F (77521); // (read before written on a path: the VM's slot)
	float f, hk, fj, fs, f2, hd, ts, dt, ease, hw, brk, cap, gain, t0;
	int won, ternary, ternary_77518;
	// float f = VR_AG_TugPull(g, pl, h);
	f = qc::VR_AG_TugPull (g_, pl, h);
	// if(f < 0 && g.vr_ag_tug_down > 0 && !isragdoll(g) && g.vr_ag_prop)
	t0 = f < 0.0f;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_tug_down > 0.0f;
	}
	t0 = (t0 && t1) && !bi::isragdoll (g_);
	t1 = E (g_)->vr_ag_prop.bits ();
	if (t0 && t1)
	{
		// if(g.vr_knockdown)
		if (E (g_)->vr_knockdown != 0.0f)
		{
			// return FALSE; // (getting up: its weapon in its hand as posed)
			return 0.0f;
		}
		// g.vr_ag_tug_down = 0;
		g_.set (&qfields::vr_ag_tug_down, 0.0f);
		// g.vr_ag_tug_two = 0;
		g_.set (&qfields::vr_ag_tug_two, 0.0f);
		// if(VR_AG_TugRagBegin(g, pl, h))
		t0 = qc::VR_AG_TugRagBegin (g_, pl, h) != 0.0f;
		if (QI (t0))
		{
			// VR_AG_Log("tug: it got up: the tug goes on, it standing its ground");
			qc::VR_AG_Log (qstr::tug_it_got_up_the_tug);
			// return TRUE;
			return G->TRUE_;
		}
		// if(g.vr_knockdown)
		if (E (g_)->vr_knockdown != 0.0f)
		{
			// float hk = VR_AG_TugWinHand(g, pl);
			hk = qc::VR_AG_TugWinHand (g_, pl);
			// VR_AG_TugEnd(g, TRUE, "it went down");
			qc::VR_AG_TugEnd (g_, G->TRUE_, qstr::it_went_down);
			// VR_AG_Yank(g, pl, hk);
			qc::VR_AG_Yank (g_, pl, hk);
			// return TRUE;
			return G->TRUE_;
		}
		// VR_AG_TugEnd(g, FALSE, "it got up");
		qc::VR_AG_TugEnd (g_, G->cVR_OffHand, qstr::it_got_up);
		// return FALSE;
		return 0.0f;
	}
	// if(f < 0)
	if (f < 0.0f)
	{
		// if(g.vr_ag_tug_two)
		if (E (g_)->vr_ag_tug_two != 0.0f)
		{
			// VR_AG_TugPromote(g, pl, "its hold lost"); // (the other hand holds on: the tug goes on with it)
			qc::VR_AG_TugPromote (g_, pl, qstr::its_hold_lost);
			// return TRUE;
			return G->TRUE_;
		}
		// VR_AG_TugEnd(g, FALSE, "torn away"); // (the hold lost: the limb left far behind your hand)
		qc::VR_AG_TugEnd (g_, G->cVR_OffHand, qstr::torn_away);
		// return FALSE;
		return 0.0f;
	}
	// float fj = vr_ag_tug_fjoint;
	fj = G->vr_ag_tug_fjoint;
	// float fs = vr_ag_tug_fstretch;
	fs = G->vr_ag_tug_fstretch;
	// vr_ag_tug_ease = 1;
	G->vr_ag_tug_ease = 1.0f;
	// if(g.vr_ag_tug_two)
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		// float f2 = VR_AG_TugPull(g, pl, VR_AG_OtherHand(h));
		f2 = qc::VR_AG_TugPull (g_, pl, qc::VR_AG_OtherHand (h));
		// if(f2 < 0)
		if (f2 < 0.0f)
		{
			// VR_AG_TugLetGoOne(g, pl, VR_AG_OtherHand(h), "its hold lost");
			qc::VR_AG_TugLetGoOne (g_, pl, qc::VR_AG_OtherHand (h), qstr::its_hold_lost);
			// else
			// f = f + f2 * max(0, cvar_hget(cvarh_vr_agrunt_tug_two_hand_mult));
		}
		else
		{
			t0 = f2 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_two_hand_mult));
			f = f + t0;
			// vr_ag_tug_ease = min(1, max(0.05, cvar_hget(cvarh_vr_agrunt_tug_two_hand_ease)));
			G->vr_ag_tug_ease = qbi::min_ (1.0f,
			                               qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_two_hand_ease)));
			// vr_ag_tug_fjoint = fj;
		}
		G->vr_ag_tug_fjoint = fj;
		// vr_ag_tug_fstretch = fs;
		G->vr_ag_tug_fstretch = fs;
	}
	// if(g.vr_knockdown == 1 && !g.vr_kd_stagger && !g.vr_ag_tug_down) // (a downed one's tug: down already)
	t0 = E (g_)->vr_knockdown == 1.0f;
	if (QI (t0))
	{
		t1 = !E (g_)->vr_kd_stagger;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (g_)->vr_ag_tug_down;
	}
	if (t0 && t1)
	{
		// float hd = VR_AG_TugWinHand(g, pl);
		hd = qc::VR_AG_TugWinHand (g_, pl);
		// VR_AG_TugEnd(g, TRUE, "it went down"); // (no room to stand: down, it lets go)
		qc::VR_AG_TugEnd (g_, G->TRUE_, qstr::it_went_down);
		// VR_AG_Yank(g, pl, hd);
		qc::VR_AG_Yank (g_, pl, hd);
		// return TRUE;
		return G->TRUE_;
	}
	// VR_AG_RagProp(g, p);
	qc::VR_AG_RagProp (g_, p);
	// float ts = VR_AGK_TugStretch(g);
	ts = qc::VR_AGK_TugStretch (g_);
	// ragdolltug(g, pl, h, 9, '0 0 0', ts);
	qc::ragdolltug (g_, pl, h, 9.0f, glm::vec3 (0.0f, 0.0f, 0.0f), ts, F (OFS_PARM6));
	// if(g.vr_ag_tug_two)
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		// ragdolltug(g, pl, VR_AG_OtherHand(h), 9, '0 0 0', ts);
		F (OFS_RETURN) = qc::VR_AG_OtherHand (h);
		qc::ragdolltug (g_, pl, F (OFS_RETURN), 9.0f, glm::vec3 (0.0f, 0.0f, 0.0f), ts, F (OFS_PARM6));
	}
	// float dt = min(0.1, time - g.vr_ag_tug_last);
	dt = qbi::min_ (0.100000001f, G->time - E (g_)->vr_ag_tug_last);
	// g.vr_ag_tug_last = time;
	g_.set (&qfields::vr_ag_tug_last, G->time);
	// if(vr_ag_tug_test_force > 0)
	if (G->vr_ag_tug_test_force > 0.0f)
	{
		// f = vr_ag_tug_test_force;
		f = G->vr_ag_tug_test_force;
	}
	// string won = VR_AG_TugBreak(g, f, dt);
	won = qc::VR_AG_TugBreak (g_, f, dt).id ();
	// float ease = vr_ag_tug_ease;
	ease = G->vr_ag_tug_ease;
	// vr_ag_tug_ease = 1;
	G->vr_ag_tug_ease = 1.0f;
	// if(won != "")
	if (QI (QCPP_SNE (won, qstr::empty)))
	{
		// float hw = VR_AG_TugWinHand(g, pl);
		hw = qc::VR_AG_TugWinHand (g_, pl);
		// VR_AG_TugEnd(g, TRUE, g.vr_ag_tug_two ? strcat(won, ", both hands") : won);
		if (E (g_)->vr_ag_tug_two != 0.0f)
		{
			t0 = bi::strcat (Str (won), qstr::both_hands).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = won;
		}
		qc::VR_AG_TugEnd (g_, G->TRUE_, Str (ternary));
		// VR_AG_Yank(g, pl, hw);
		qc::VR_AG_Yank (g_, pl, hw);
		// return TRUE;
		return G->TRUE_;
	}
	// float brk = max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * VR_AG_TugShare(g) * ease;
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force));
	t0 = t0 * qc::VR_AG_TugShare (g_);
	brk = t0 * ease;
	// ragdolltug(g, pl, h, 10, '0 0 0', min(2, f / brk));
	qc::ragdolltug (g_, pl, h, 10.0f, glm::vec3 (0.0f, 0.0f, 0.0f), qbi::min_ (2.0f, f / brk), F (OFS_PARM6));
	// float cap = cvar_hget(cvarh_vr_agrunt_tug_hold_max);
	cap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hold_max);
	// if(cap > 0 && time - g.vr_ag_tug_since >= cap)
	t0 = cap > 0.0f;
	if (QI (t0))
	{
		t1 = (G->time - E (g_)->vr_ag_tug_since) >= cap;
	}
	if (t0 && t1)
	{
		// VR_AG_TugEnd(g, FALSE, "wrenched free");
		qc::VR_AG_TugEnd (g_, G->cVR_OffHand, qstr::wrenched_free);
		// return TRUE;
		return G->TRUE_;
	}
	// if(time >= g.vr_ag_tug_buzz)
	if (G->time >= E (g_)->vr_ag_tug_buzz)
	{
		// g.vr_ag_tug_buzz = time + 0.1;
		g_.set (&qfields::vr_ag_tug_buzz, G->time + 0.100000001f);
		// float gain = min(1, max(max(f, vr_ag_tug_fjoint) / brk, g.vr_ag_tug_prog)); // (its arm's pull back felt too)
		t0 = qbi::max_ (f, G->vr_ag_tug_fjoint) / brk;
		gain = qbi::min_ (1.0f, qbi::max_ (t0, E (g_)->vr_ag_tug_prog));
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 2)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f;
		if (QI (t0))
		{
			// vr_ag_tug_fstretch, g.vr_ag_tug_held, g.vr_ag_tug_imp, g.vr_ag_tug_down > 0 ? ", downed" : ""));
			if (E (g_)->vr_ag_tug_down > 0.0f)
			{
				ternary_77518 = qstr::downed.id ();
			}
			else
			{
				ternary_77518 = qstr::empty.id ();
			}
			qc::VR_AG_Log (Str (QI (
			    bi::sprintf (qstr::tug_pull_0f_n_joint_0f,
			                 f,
			                 G->vr_ag_tug_fjoint,
			                 G->vr_ag_tug_fstretch,
			                 E (g_)->vr_ag_tug_held,
			                 E (g_)->vr_ag_tug_imp,
			                 ternary_77518)
			        .bits ())));
		}
		// entity oldself = self;
		// self = pl;
		const SelfScope selfScope (pl);
		// haptic(h, 0, 0.1, 40 + 140 * gain, 0.25 + 0.75 * gain);
		bi::haptic (h, 0.0f, 0.100000001f, 40.0f + (140.0f * gain), 0.25f + (0.75f * gain));
		// if(random() < 0.3 + 0.5 * gain)
		if (qbi::random () < (0.300000012f + (0.5f * gain)))
		{
			// handimpact(h, 0.5 + 2 * gain, normalize(g.origin + '0 0 16' - VRGetEntHandPos(pl, h)));
			t0 = 0.5f + (2.0f * gain);
			bi::handimpact (h,
			                t0,
			                qbi::normalize ((E (g_)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) -
			                                ((E (pl)->handpos * float (h != G->cVR_OffHand)) +
			                                 (E (pl)->offhandpos * float (h == G->cVR_OffHand)))));
		}
		// self = oldself;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_play.qc:642
void VR_AG_RagProp (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RagProp);
	float ternary, hb, ternary_77506, ternary_77507, b, ternary_77512, bone, t0, t4;
	glm::vec3 hv, da, fw0, ternary_77516, up0, ternary_77522, o, fw, up, a;
	// if(!p)
	if (!p)
	{
		// return;
		return;
	}
	// if(isragdoll(g) && VR_AG_DrawnFrame(p))
	t0 = bi::isragdoll (g_);
	t4 = t0 != 0.0f;
	if (QI (t4))
	{
		F (OFS_RETURN) = qc::VR_AG_DrawnFrame (p);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vector hv = weapondrawnpose(g, p.vr_ag_left ? 1 : 0, 36);
		if (E (p)->vr_ag_left != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		hv = bi::weapondrawnpose (g_, ternary, 36.0f);
		// float hb = hv_x;
		hb = hv.x;
		// p.vr_ag_rb = hb >= 0 ? hb + 1 : (p.vr_ag_rb ? p.vr_ag_rb : ragdollbone(g, p.origin) + 1);
		if (hb >= 0.0f)
		{
			ternary_77506 = hb + 1.0f;
		}
		else
		{
			if (E (p)->vr_ag_rb != 0.0f)
			{
				ternary_77507 = E (p)->vr_ag_rb;
			}
			else
			{
				ternary_77507 = bi::ragdollbone (g_, E (p)->origin) + 1.0f;
			}
			ternary_77506 = ternary_77507;
		}
		p.set (&qfields::vr_ag_rb, ternary_77506);
		// vector da = VR_AxeStick_Angles(vr_ag_df_fw, vr_ag_df_up);
		da = qc::VR_AxeStick_Angles (G->vr_ag_df_fw, G->vr_ag_df_up);
		// p.v_angle = da;
		p.set (&qfields::v_angle, da);
		// p.angles = da;
		p.set (&qfields::angles, da);
		// p.angles_x = -da_x;
		QSETF (p, fld::angles, 666897, 0.0f - da.x);
		// setorigin(p, vr_ag_df_o);
		bi::setorigin (p, G->vr_ag_df_o);
		// p.vr_ag_rbo = '0 0 0'; // (taken again from here if it is ever not drawn)
		p.set (&qfields::vr_ag_rbo, glm::vec3 (0.0f, 0.0f, 0.0f));
		// p.vr_ag_rbf = '0 0 0';
		p.set (&qfields::vr_ag_rbf, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// if(!p.vr_ag_rb || p.vr_ag_rbf == '0 0 0')
	if (!E (p)->vr_ag_rb || qveq (E (p)->vr_ag_rbf, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// float b = p.vr_ag_rb ? p.vr_ag_rb - 1 : ragdollbone(g, p.origin);
		if (E (p)->vr_ag_rb != 0.0f)
		{
			ternary_77512 = E (p)->vr_ag_rb - 1.0f;
		}
		else
		{
			ternary_77512 = bi::ragdollbone (g_, E (p)->origin);
		}
		b = ternary_77512;
		// if(b < 0)
		if (b < 0.0f)
		{
			// return; // (not a ragdoll: it stays)
			return;
		}
		// vector fw0 = p.vr_ag_pfw != '0 0 0' ? p.vr_ag_pfw : '1 0 0';
		if (qvne (E (p)->vr_ag_pfw, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary_77516 = E (p)->vr_ag_pfw;
		}
		else
		{
			ternary_77516 = glm::vec3 (1.0f, 0.0f, 0.0f);
		}
		fw0 = ternary_77516;
		// vector up0 = p.vr_ag_pup != '0 0 0' ? p.vr_ag_pup : '0 0 1';
		if (qvne (E (p)->vr_ag_pup, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary_77522 = E (p)->vr_ag_pup;
		}
		else
		{
			ternary_77522 = glm::vec3 (0.0f, 0.0f, 1.0f);
		}
		up0 = ternary_77522;
		// p.vr_ag_rb = b + 1;
		p.set (&qfields::vr_ag_rb, b + 1.0f);
		// p.vr_ag_rbo = ragdollpoint(g, b, p.origin, 0);
		p.set (&qfields::vr_ag_rbo, bi::ragdollpoint (g_, b, E (p)->origin, 0.0f));
		// p.vr_ag_rbf = ragdollpoint(g, b, p.origin + fw0 * 16, 0);
		p.set (&qfields::vr_ag_rbf, bi::ragdollpoint (g_, b, E (p)->origin + (fw0 * 16.0f), 0.0f));
		// p.vr_ag_rbu = ragdollpoint(g, b, p.origin + up0 * 16, 0);
		p.set (&qfields::vr_ag_rbu, bi::ragdollpoint (g_, b, E (p)->origin + (up0 * 16.0f), 0.0f));
	}
	// float bone = p.vr_ag_rb - 1;
	bone = E (p)->vr_ag_rb - 1.0f;
	// vector o = ragdollpoint(g, bone, p.vr_ag_rbo, 1);
	o = bi::ragdollpoint (g_, bone, E (p)->vr_ag_rbo, 1.0f);
	// vector fw = normalize(ragdollpoint(g, bone, p.vr_ag_rbf, 1) - o);
	fw = qbi::normalize (bi::ragdollpoint (g_, bone, E (p)->vr_ag_rbf, 1.0f) - o);
	// vector up = normalize(ragdollpoint(g, bone, p.vr_ag_rbu, 1) - o);
	up = qbi::normalize (bi::ragdollpoint (g_, bone, E (p)->vr_ag_rbu, 1.0f) - o);
	// up = normalize(up - fw * (up * fw));
	up = qbi::normalize (up - (fw * qdot (up, fw)));
	// if(fw == '0 0 0' || up == '0 0 0')
	if (qveq (fw, glm::vec3 (0.0f, 0.0f, 0.0f)) || qveq (up, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// vector a = VR_AxeStick_Angles(fw, up);
	a = qc::VR_AxeStick_Angles (fw, up);
	// p.v_angle = a;
	p.set (&qfields::v_angle, a);
	// p.angles = a;
	p.set (&qfields::angles, a);
	// p.angles_x = -a_x;
	QSETF (p, fld::angles, 667015, 0.0f - a.x);
	// setorigin(p, o);
	bi::setorigin (p, o);
	// };
}

// vr_armedgrunt_play.qc:697
float VR_AG_TugBegin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugBegin);
	float eased, ternary;
	int why, ternary_77506, t0;
	bool t1;
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// if(g.vr_ag_tug_pl == pl)
		if (E (g_)->vr_ag_tug_pl == pl)
		{
			// return VR_AG_TugJoin(g, pl, h); // (your other hand: it joins)
			return qc::VR_AG_TugJoin (g_, pl, h);
		}
		// return TRUE; // (one at a time)
		return G->TRUE_;
	}
	// string why = VR_AG_TugEasy(g, pl);
	why = qc::VR_AG_TugEasy (g_, pl).id ();
	// float eased = 0;
	eased = 0.0f;
	// if((why == "staggering" || why == "knocked down") && cvar_hget(cvarh_vr_agrunt_tug_downed_scale) > 0)
	t1 = QCPP_SEQ (why, qstr::knocked_down);
	t0 = QI (QCPP_SEQ (why, qstr::staggering) || t1);
	if (t0)
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale) > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// eased = min(1, cvar_hget(cvarh_vr_agrunt_tug_downed_scale));
		eased = qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale));
		// why = "";
		why = qstr::empty.id ();
	}
	// if(why != "")
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		// vr_ag_tug_why = why;
		G->vr_ag_tug_why = game::Str (why);
		// VR_AG_Log(sprintf("grabbed at once (%s)", why));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::grabbed_at_once_s, why).bits ())));
		// return FALSE;
		return 0.0f;
	}
	// if(time < g.vr_ag_tug_cool)
	if (G->time < E (g_)->vr_ag_tug_cool)
	{
		// return TRUE; // (it just shook you off)
		return G->TRUE_;
	}
	// g.vr_ag_tug_two = 0;
	g_.set (&qfields::vr_ag_tug_two, 0.0f);
	// g.vr_ag_tug_down = eased;
	g_.set (&qfields::vr_ag_tug_down, eased);
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope (g_);
		// if(self.enemy != pl)
		if (E (G->self)->enemy != pl)
		{
			// self.enemy = pl;
			game::self ().set (&qfields::enemy, pl);
			// FoundTarget();
			qc::FoundTarget (game::self ());
		}
		// self.vr_ag_act = 0;
		game::self ().set (&qfields::vr_ag_act, 0.0f);
		// self = oldself;
	}
	// if(!(eased ? VR_AG_TugDownBegin(g, pl, h) : VR_AG_TugRagBegin(g, pl, h)))
	if (eased != 0.0f)
	{
		t0 = QI (qc::VR_AG_TugDownBegin (g_, pl, h));
		ternary = QF (t0);
	}
	else
	{
		ternary = qc::VR_AG_TugRagBegin (g_, pl, h);
	}
	if (!QI (ternary))
	{
		// g.vr_ag_tug_down = 0;
		g_.set (&qfields::vr_ag_tug_down, 0.0f);
		// vr_ag_tug_why = g.vr_knockdown ? "knocked down" : "no tug (no ragdoll or no room)";
		if (E (g_)->vr_knockdown != 0.0f)
		{
			ternary_77506 = qstr::knocked_down.id ();
		}
		else
		{
			ternary_77506 = qstr::no_tug_no_ragdoll_or_no.id ();
		}
		G->vr_ag_tug_why = game::Str (ternary_77506);
		// VR_AG_Log(sprintf("grabbed at once (%s)", vr_ag_tug_why));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::grabbed_at_once_s, G->vr_ag_tug_why).bits ())));
		// return FALSE;
		return 0.0f;
	}
	// g.vr_ag_tug_pl = pl;
	g_.set (&qfields::vr_ag_tug_pl, pl);
	// g.vr_ag_tug_hand = h;
	g_.set (&qfields::vr_ag_tug_hand, h);
	// g.vr_ag_tug_since = time;
	g_.set (&qfields::vr_ag_tug_since, G->time);
	// g.vr_ag_tug_last = time;
	g_.set (&qfields::vr_ag_tug_last, G->time);
	// g.vr_ag_tug_prog = 0;
	g_.set (&qfields::vr_ag_tug_prog, 0.0f);
	// g.vr_ag_tug_imp = 0;
	g_.set (&qfields::vr_ag_tug_imp, 0.0f);
	// g.vr_ag_tug_held = 0;
	g_.set (&qfields::vr_ag_tug_held, 0.0f);
	// g.vr_ag_tug_peak = 0;
	g_.set (&qfields::vr_ag_tug_peak, 0.0f);
	// g.vr_ag_tug_buzz = time;
	g_.set (&qfields::vr_ag_tug_buzz, G->time);
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// sound(g, CHAN_VOICE, vr_am_pain2, 1, ATTN_NORM); // (its monster's own pain: vr_armedmon.qc)
	qc::sound (g_, G->VR_ATT_DAGGER_, G->vr_am_pain2, 1.0f, G->TRUE_);
	// if(eased)
	if (eased != 0.0f)
	{
		// VR_AG_Log(sprintf("tug on it %s begun by %s (hand %g): its pull back %.0f N, times eased %g", VR_AG_Shaky(g),
		// pl.netname, h, VR_AG_TugDownBack(g), eased));
		t0 = QI (qc::VR_AG_Shaky (g_).bits ());
		F (OFS_RETURN) = qc::VR_AG_TugDownBack (g_);
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::tug_on_it_s_begun_by, t0, E (pl)->netname.bits (), h, F (OFS_RETURN), eased).bits ())));
		// return TRUE;
		return G->TRUE_;
	}
	// cvar_hget(cvarh_vr_agrunt_tug_break_force), cvar_hget(cvarh_vr_agrunt_tug_break_impulse)));
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
	qc::VR_AG_Log (
	    Str (QI (bi::sprintf (qstr::tug_begun_by_s_hand_g, E (pl)->netname.bits (), h, t0, F (OFS_RETURN)).bits ())));
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_play.qc:772
float VR_AG_TugFrame (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugFrame);
	float t5 = F (77510); // (read before written on a path: the VM's slot)
	float t9 = F (87262); // (read before written on a path: the VM's slot)
	float h2, h, hh, t0, t7, t11;
	int pl;
	// entity pl = g.vr_ag_tug_pl;
	pl = E (g_)->vr_ag_tug_pl.ofs ();
	// if(!pl)
	if (!pl)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(g.vr_ag_tug_two)
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		// float h2 = VR_AG_OtherHand(g.vr_ag_tug_hand);
		h2 = qc::VR_AG_OtherHand (E (g_)->vr_ag_tug_hand);
		// if(!VRIsHandEmpty(pl, h2) || VR_HandGrabUtil_Impl_GetLastReleaseTime(pl, h2) > g.vr_ag_tug_since2)
		t0 = !qc::VRIsHandEmpty (Ent (pl), h2);
		if (!QI (t0))
		{
			t7 = (E (pl)->mainhand_lastreleasetime * (h2 != G->cVR_OffHand)) +
			     (E (pl)->offhand_lastreleasetime * (h2 == G->cVR_OffHand));
			t5 = t7 > E (g_)->vr_ag_tug_since2;
		}
		if (t0 || t5)
		{
			// VR_AG_TugLetGoOne(g, pl, h2, "let go");
			qc::VR_AG_TugLetGoOne (g_, Ent (pl), h2, qstr::let_go);
		}
		// float h = g.vr_ag_tug_hand;
	}
	h = E (g_)->vr_ag_tug_hand;
	// if(pl.health <= 0 || !VRIsHandEmpty(pl, h) || VR_HandGrabUtil_Impl_GetLastReleaseTime(pl, h) > g.vr_ag_tug_since)
	t0 = E (pl)->health <= 0.0f || !qc::VRIsHandEmpty (Ent (pl), h);
	if (!QI (t0))
	{
		t11 = (E (pl)->mainhand_lastreleasetime * (h != G->cVR_OffHand)) +
		      (E (pl)->offhand_lastreleasetime * (h == G->cVR_OffHand));
		t9 = t11 > E (g_)->vr_ag_tug_since;
	}
	if (t0 || t9)
	{
		// if(pl.health > 0 && g.vr_ag_tug_two)
		if ((E (pl)->health > 0.0f) && E (g_)->vr_ag_tug_two)
		{
			// VR_AG_TugPromote(g, pl, "let go");
			qc::VR_AG_TugPromote (g_, Ent (pl), qstr::let_go);
			// h = g.vr_ag_tug_hand;
			h = E (g_)->vr_ag_tug_hand;
			// else
			// VR_AG_TugEnd(g, FALSE, "let go");
		}
		else
		{
			qc::VR_AG_TugEnd (g_, G->cVR_OffHand, qstr::let_go);
			// return FALSE;
			return 0.0f;
			// if(VR_AG_TugStrike(g, p))
		}
	}
	t0 = qc::VR_AG_TugStrike (g_, p) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(VR_AG_HealthShare(g) <= cvar_hget(cvarh_vr_agrunt_tug_hurt))
	if (VR_AG_BadlyHurt (g_))
	{
		// float hh = VR_AG_TugWinHand(g, pl);
		hh = qc::VR_AG_TugWinHand (g_, Ent (pl));
		// VR_AG_TugEnd(g, TRUE, "badly hurt");
		qc::VR_AG_TugEnd (g_, G->TRUE_, qstr::badly_hurt);
		// VR_AG_Yank(g, pl, hh);
		qc::VR_AG_Yank (g_, Ent (pl), hh);
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_AG_TugRagFrame(g, p, pl, h);
	return qc::VR_AG_TugRagFrame (g_, p, Ent (pl), h);
}

// vr_armedgrunt_play.qc:821
void VR_AG_GrabBy (Ent g_, Ent pl, float h)
{
	const FnFrame frame (fnum::VR_AG_GrabBy);
	bool t0;
	// if(VR_AG_TugBegin(g, pl, h))
	t0 = qc::VR_AG_TugBegin (g_, pl, h) != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// VR_AG_Yank(g, pl, h);
	qc::VR_AG_Yank (g_, pl, h);
	// };
}

// vr_armedgrunt_play.qc:831
float VR_AG_DisarmDamage (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DisarmDamage);
	float need, ternary, t0;
	// float need = cvar_hget(cvarh_vr_agrunt_disarm_damage);
	need = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_damage);
	const float resist = qc::VR_AG_DisarmResist (g_);
	need = need * (resist * resist);
	// return VR_AG_Shaky(g) != "" ? need * 0.5 : need;
	t0 = QCPP_SNE (qc::VR_AG_Shaky (g_), qstr::empty);
	if (QI (t0))
	{
		ternary = need * 0.5f;
		return ternary;
	}
	ternary = need;
	return ternary;
}

// vr_armedgrunt_play.qc:839
float VR_AG_Striking (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Striking);
	float t1 = F (87262); // (read before written on a path: the VM's slot)
	float t0;
	// return e.vr_ag_act != 0 || (e.vr_ag_swing_at > 0 && time - e.vr_ag_swing_at < 0.6);
	t0 = E (e)->vr_ag_act != 0.0f;
	if (!QI (t0))
	{
		t1 = E (e)->vr_ag_swing_at > 0.0f && (G->time - E (e)->vr_ag_swing_at) < 0.600000024f;
	}
	return t0 || t1;
}

// vr_armedgrunt_play.qc:845
void VR_AG_Parried (Ent attacker, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Parried);
	float t2 = F (87263); // (read before written on a path: the VM's slot)
	float chance, ternary_77503, left, t0;
	int t1 = I (87262); // (read before written on a path: the VM's slot)
	int ternary;
	// if(attacker.vr_ag)
	if (E (attacker)->vr_ag != 0.0f)
	{
		// vr_ag_parried_n = vr_ag_parried_n + 1;
		G->vr_ag_parried_n = G->vr_ag_parried_n + 1.0f;
		// VR_AG_Log(sprintf("its blow parried (%s)", attacker.vr_ag_prop ? attacker.vr_ag_prop.netname : "its fist"));
		if (E (attacker)->vr_ag_prop)
		{
			ternary = E (E (attacker)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary = qstr::its_fist.id ();
		}
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::its_blow_parried_s, ternary).bits ())));
	}
	// if(!attacker.vr_ag || !attacker.vr_ag_prop || attacker.health <= 0 || attacker.vr_eshove_striking ||
	t0 = !E (attacker)->vr_ag;
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (attacker)->vr_ag_prop));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (attacker)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	t1 = QI (E (attacker)->vr_eshove_striking);
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// !VR_AG_Striking(attacker))
		t1 = QI (!qc::VR_AG_Striking (attacker));
	}
	if (t0 || QF (t1))
	{
		// return; // (its weapon's swing only: not its shove)
		return;
	}
	// float chance = cvar_hget(cvarh_vr_agrunt_parry_disarm) * (vr_parry_welltimed ? 1.5 : 1) * VR_Parry_TimingShare();
	t1 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_parry_disarm));
	if (G->vr_parry_welltimed != 0.0f)
	{
		ternary_77503 = 1.5f;
	}
	else
	{
		ternary_77503 = 1.0f;
	}
	t0 = QF (t1) * ternary_77503;
	chance = (t0 * qc::VR_Parry_TimingShare ()) / qc::VR_AG_DisarmResist (attacker);
	if (qc::VR_AG_DisarmResist (attacker) > 1.0f)
	{
		// (ogrepress, his words 2026-12-24: an armed ogre lost it after "just one or two parries". A tough one's grip is
		// worn loose: the first parry a small share of that chance, each one more as much again (the wrong way: its share only). 4 to 5 good ones.)
		attacker.set (&qfields::vr_ag_parries, E (attacker)->vr_ag_parries + qc::VR_Parry_TimingShare ());
		chance = chance * qvr::vr_agrunt_parry_wear.value * E (attacker)->vr_ag_parries;
	}
	// if(random() < chance)
	t0 = qbi::random () < chance;
	if (QI (t0))
	{
		attacker.set (&qfields::vr_ag_parries, 0.0f);
		// float left = attacker.vr_ag_act_hand == 1 || (attacker.vr_ag_act_hand == 2 && random() < 0.5);
		t0 = E (attacker)->vr_ag_act_hand == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (E (attacker)->vr_ag_act_hand == 2.0f);
			if (t1)
			{
				t2 = qbi::random () < 0.5f;
			}
			t1 = QI (QF (t1) && t2);
		}
		left = t0 || QF (t1);
		// if(attacker.vr_ag_prop2 && !attacker.vr_ag_tug_pl && left != attacker.vr_ag_prop.vr_ag_left)
		t0 = E (attacker)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (attacker)->vr_ag_tug_pl));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (left != E (E (attacker)->vr_ag_prop)->vr_ag_left);
		}
		if (t0 && QF (t1))
		{
			// VR_AG_Swap(attacker);
			qc::VR_AG_Swap (attacker);
		}
		// VR_AG_DisarmBy(attacker, targ, attacker.origin - targ.origin, 120, "its blow parried");
		qc::VR_AG_DisarmBy (attacker, targ, E (attacker)->origin - E (targ)->origin, 120.0f, qstr::its_blow_parried);
	}
	// };
}

// vr_armedgrunt_play.qc:874
void VR_AG_PlayPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PlayPrecache);
	float i;
	// precache_sound("zombie/z_hit.wav"); // (its headbutt)
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// for(i = 1; i <= 4; i++)
	i = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= 4.0f))
			break;
		// precache_sound(sprintf("vr/phys/metal_h%g.wav", i));
		bi::precache_sound (bi::sprintf (qstr::vr_phys_metal_h_g_wav, i));
		// precache_sound(sprintf("vr/phys/metal_m%g.wav", i));
		bi::precache_sound (bi::sprintf (qstr::vr_phys_metal_m_g_wav, i));
		// precache_sound(sprintf("vr/phys/wood_h%g.wav", i));
		bi::precache_sound (bi::sprintf (qstr::vr_phys_wood_h_g_wav, i));
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_armedgrunt_play.qc:890
Ent VR_AG_Thrower (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Thrower);
	int ternary;
	// entity(entity e) VR_AG_Thrower = { return (e.owner.flags & (FL_CLIENT | FL_MONSTER)) ? e.owner : world; };
	if ((float)((int)E (E (e)->owner)->flags & (int)40.0f) != 0.0f)
	{
		ternary = E (e)->owner.ofs ();
		return Ent (ternary);
	}
	ternary = G->world.ofs ();
	return Ent (ternary);
}

// vr_armedgrunt_play.qc:900
void VR_AG_DisarmTry (Ent g_, Ent by, float outcome)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DisarmTry);
	float stagger, t1;
	int t0;
	// vr_ag_last_try_by = by;
	G->vr_ag_last_try_by = by;
	// g.vr_ag_struck_at = time; // (lying: the blow's knock on its body is no fall's impact, VR_AG_FallImpact)
	g_.set (&qfields::vr_ag_struck_at, G->time);
	// if(!by || by == g || g.health <= 0)
	t1 = by == g_;
	t0 = QI (QCPP_ENOT (by) || t1);
	if (!t0)
	{
		t1 = E (g_)->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// vr_ag_tries = vr_ag_tries + 1;
	G->vr_ag_tries = G->vr_ag_tries + 1.0f;
	// VR_Provoke(g, by);
	qc::VR_Provoke (g_, by);
	// float stagger = min(3, max(0, cvar_hget(cvarh_vr_agrunt_disarm_stagger)));
	stagger = qbi::min_ (3.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_stagger)));
	// if(outcome == VR_AG_TRY_DISARMED && stagger > 0)
	if ((outcome == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (stagger > 0.0f))
	{
		// vr_parry_noragdoll = TRUE;
		G->vr_parry_noragdoll = G->TRUE_;
		// VR_Parry_InterruptFor(g, by, stagger);
		qc::VR_Parry_InterruptFor (g_, by, stagger);
		// vr_parry_noragdoll = FALSE;
		G->vr_parry_noragdoll = G->cVR_OffHand;
	}
	// };
}

// vr_armedgrunt_play.qc:920
void VR_AG_DisarmFeedback (Ent g_, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DisarmFeedback);
	float t0;
	int kind, ternary, ternary_77503;
	// if(wid < 0 || wid == WID_FIST)
	if ((wid < 0.0f) || (wid == 0.0f))
	{
		// return;
		return;
	}
	// string kind = VR_AG_Class(wid) != VR_AG_CLASS_MELEE ? "metal_h" : (wid == WID_MJOLNIR ? "wood_h" : "metal_m");
	t0 = qc::VR_AG_Class (wid) != 1.0f;
	if (QI (t0))
	{
		ternary = qstr::metal_h.id ();
	}
	else
	{
		if (wid == 3.0f)
		{
			ternary_77503 = qstr::wood_h.id ();
		}
		else
		{
			ternary_77503 = qstr::metal_m.id ();
		}
		ternary = ternary_77503;
	}
	kind = ternary;
	// vr_ag_feedback = sprintf("vr/phys/%s%g.wav", kind, 1 + min(3, floor(random() * 4)));
	t0 = 1.0f + qbi::min_ (3.0f, qbi::floor (qbi::random () * 4.0f));
	G->vr_ag_feedback = game::Str (bi::sprintf (qstr::vr_phys_s_g_wav, kind, t0).id ());
	// sound(g, CHAN_AUTO, vr_ag_feedback, 1, ATTN_NORM);
	qc::sound (g_, G->cVR_OffHand, G->vr_ag_feedback, 1.0f, G->TRUE_);
	// vr_ag_feedbacks = vr_ag_feedbacks + 1;
	G->vr_ag_feedbacks = G->vr_ag_feedbacks + 1.0f;
	// if(time >= g.vr_ag_snd_at)
	if (G->time >= E (g_)->vr_ag_snd_at)
	{
		// g.vr_ag_snd_at = time + 0.6;
		g_.set (&qfields::vr_ag_snd_at, G->time + 0.600000024f);
		// sound(g, CHAN_VOICE, VR_AM_Pain(g), 1, ATTN_NORM);
		I (OFS_RETURN) = qc::VR_AM_Pain (g_).id ();
		qc::sound (g_, G->VR_ATT_DAGGER_, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	}
	// VR_AG_Log(sprintf("disarm feedback: %s", vr_ag_feedback));
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::disarm_feedback_s, G->vr_ag_feedback).bits ())));
	// };
}

// vr_armedgrunt_play.qc:942
float VR_AG_SegDist (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SegDist);
	float a, e, f, s, t, c, b, den, ternary, t0;
	glm::vec3 d1, d2, r;
	// vector d1 = a1 - a0;
	d1 = a1 - a0;
	// vector d2 = b1 - b0;
	d2 = b1 - b0;
	// vector r = a0 - b0;
	r = a0 - b0;
	// float a = d1 * d1;
	a = qdot (d1, d1);
	// float e = d2 * d2;
	e = qdot (d2, d2);
	// float f = d2 * r;
	f = qdot (d2, r);
	// float s = 0;
	s = 0.0f;
	// float t = 0;
	t = 0.0f;
	// vr_ag_seg_s = 0;
	G->vr_ag_seg_s = 0.0f;
	// vr_ag_seg_t = 0;
	G->vr_ag_seg_t = 0.0f;
	// if(a <= 0.001 && e <= 0.001)
	if ((a <= 0.00100000005f) && (e <= 0.00100000005f))
	{
		// return vlen(r);
		return qbi::vlen (r);
	}
	// if(a <= 0.001)
	if (a <= 0.00100000005f)
	{
		// t = min(1, max(0, f / e));
		t = qbi::min_ (1.0f, qbi::max_ (0.0f, f / e));
		// else
		// float c = d1 * r;
	}
	else
	{
		c = qdot (d1, r);
		// if(e <= 0.001)
		if (e <= 0.00100000005f)
		{
			// s = min(1, max(0, -c / a));
			s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
			// else
			// float b = d1 * d2;
		}
		else
		{
			b = qdot (d1, d2);
			// float den = a * e - b * b;
			den = (a * e) - (b * b);
			// s = den != 0 ? min(1, max(0, (b * f - c * e) / den)) : 0;
			if (den != 0.0f)
			{
				t0 = qbi::min_ (1.0f, qbi::max_ (0.0f, ((b * f) - (c * e)) / den));
				ternary = t0;
			}
			else
			{
				ternary = 0.0f;
			}
			s = ternary;
			// t = (b * s + f) / e;
			t = ((b * s) + f) / e;
			// if(t < 0)
			if (t < 0.0f)
			{
				// t = 0;
				t = 0.0f;
				// s = min(1, max(0, -c / a));
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
				// else if(t > 1)
			}
			else if (t > 1.0f)
			{
				// t = 1;
				t = 1.0f;
				// s = min(1, max(0, (b - c) / a));
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (b - c) / a));
			}
			// vr_ag_seg_s = s;
		}
	}
	G->vr_ag_seg_s = s;
	// vr_ag_seg_t = t;
	G->vr_ag_seg_t = t;
	// return vlen(a0 + d1 * s - (b0 + d2 * t));
	return qbi::vlen ((a0 + (d1 * s)) - (b0 + (d2 * t)));
}

// vr_armedgrunt_play.qc:1000
float VR_AG_DrawnFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DrawnFrame);
	bool t0;
	// if(agdrawnframe(p)) // (its origin, forward and up into vr_ag_df_o, _fw, _up)
	t0 = bi::agdrawnframe (p) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// makevectors(p.v_angle);
	bi::makevectors (E (p)->v_angle);
	// vr_ag_df_o = p.origin;
	G->vr_ag_df_o = E (p)->origin;
	// vr_ag_df_fw = v_forward;
	G->vr_ag_df_fw = G->v_forward;
	// vr_ag_df_up = v_up;
	G->vr_ag_df_up = G->v_up;
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_play.qc:1030
void VR_AG_WeaponLine (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponLine);
	float drawn, t0, t15;
	glm::vec3 f, u, rt, size, lo, hi, m, v0, v1;
	// if(p.vr_ag_wl_frame == framecount + 1)
	if (E (p)->vr_ag_wl_frame == (G->framecount + 1.0f))
	{
		// vr_ag_wa = p.vr_ag_wl_a;
		G->vr_ag_wa = E (p)->vr_ag_wl_a;
		// vr_ag_wb = p.vr_ag_wl_b;
		G->vr_ag_wb = E (p)->vr_ag_wl_b;
		// vr_ag_wr = p.vr_ag_wl_r;
		G->vr_ag_wr = E (p)->vr_ag_wl_r;
		// vr_ag_df_o = p.vr_ag_wl_o;
		G->vr_ag_df_o = E (p)->vr_ag_wl_o;
		// vr_ag_df_fw = p.vr_ag_wl_fw;
		G->vr_ag_df_fw = E (p)->vr_ag_wl_fw;
		// vr_ag_df_up = p.vr_ag_wl_up;
		G->vr_ag_df_up = E (p)->vr_ag_wl_up;
		// vr_ag_wx_back = p.vr_ag_wl_xb;
		G->vr_ag_wx_back = E (p)->vr_ag_wl_xb;
		// vr_ag_wx_front = p.vr_ag_wl_xf;
		G->vr_ag_wx_front = E (p)->vr_ag_wl_xf;
		// return;
		return;
	}
	// float drawn = VR_AG_DrawnFrame(p);
	drawn = qc::VR_AG_DrawnFrame (p);
	// vector f = vr_ag_df_fw;
	f = G->vr_ag_df_fw;
	// vector u = vr_ag_df_up;
	u = G->vr_ag_df_up;
	// vector rt = [f_y * u_z - f_z * u_y, f_z * u_x - f_x * u_z, f_x * u_y - f_y * u_x]; // (forward x up: its right)
	t0 = (f.y * u.z) - (f.z * u.y);
	t15 = (f.z * u.x) - (f.x * u.z);
	v0.x = t0;
	v0.y = t15;
	v0.z = (f.x * u.y) - (f.y * u.x);
	rt = v0;
	// vector size = agweaponextent(p); // (its ends into vr_ag_wx_back, _front)
	size = bi::agweaponextent (p);
	// if(size_y > 1)
	if (size.y > 1.0f)
	{
		// vector lo = vr_ag_wx_back;
		lo = G->vr_ag_wx_back;
		// vector hi = vr_ag_wx_front;
		hi = G->vr_ag_wx_front;
		// vr_ag_wa = vr_ag_df_o + vr_ag_df_fw * lo_x - rt * lo_y + vr_ag_df_up * lo_z;
		v0 = (G->vr_ag_df_o + (G->vr_ag_df_fw * lo.x)) - (rt * lo.y);
		G->vr_ag_wa = v0 + (G->vr_ag_df_up * lo.z);
		// vr_ag_wb = vr_ag_df_o + vr_ag_df_fw * hi_x - rt * hi_y + vr_ag_df_up * hi_z;
		v0 = (G->vr_ag_df_o + (G->vr_ag_df_fw * hi.x)) - (rt * hi.y);
		G->vr_ag_wb = v0 + (G->vr_ag_df_up * hi.z);
		// vr_ag_wr = max(0.5, size_x);
		G->vr_ag_wr = qbi::max_ (0.5f, size.x);
		// if(drawn)
		if (drawn != 0.0f)
		{
			// p.vr_ag_wl_frame = framecount + 1;
			p.set (&qfields::vr_ag_wl_frame, G->framecount + 1.0f);
			// p.vr_ag_wl_a = vr_ag_wa;
			p.set (&qfields::vr_ag_wl_a, G->vr_ag_wa);
			// p.vr_ag_wl_b = vr_ag_wb;
			p.set (&qfields::vr_ag_wl_b, G->vr_ag_wb);
			// p.vr_ag_wl_r = vr_ag_wr;
			p.set (&qfields::vr_ag_wl_r, G->vr_ag_wr);
			// p.vr_ag_wl_o = vr_ag_df_o;
			p.set (&qfields::vr_ag_wl_o, G->vr_ag_df_o);
			// p.vr_ag_wl_fw = vr_ag_df_fw;
			p.set (&qfields::vr_ag_wl_fw, G->vr_ag_df_fw);
			// p.vr_ag_wl_up = vr_ag_df_up;
			p.set (&qfields::vr_ag_wl_up, G->vr_ag_df_up);
			// p.vr_ag_wl_xb = lo;
			p.set (&qfields::vr_ag_wl_xb, lo);
			// p.vr_ag_wl_xf = hi;
			p.set (&qfields::vr_ag_wl_xf, hi);
		}
		// return;
		return;
	}
	// makevectors(p.v_angle);
	bi::makevectors (E (p)->v_angle);
	// vector m = weaponmuzzle(p);
	m = qc::weaponmuzzle (p);
	// if(vlen(m - p.origin) < 8 || vlen(m - p.origin) > 80)
	if (qbi::vlen (m - E (p)->origin) < 8.0f || qbi::vlen (m - E (p)->origin) > 80.0f)
	{
		// m = p.origin + v_forward * 24;
		m = E (p)->origin + (G->v_forward * 24.0f);
	}
	// vr_ag_wa = p.origin - normalize(m - p.origin) * 8;
	v0 = E (p)->origin;
	v1 = qbi::normalize (m - E (p)->origin) * 8.0f;
	G->vr_ag_wa = v0 - v1;
	// vr_ag_wb = m;
	G->vr_ag_wb = m;
	// vr_ag_wr = 3; // (vr_armedgrunt_shot.qc VR_AGS_W_RADIUS)
	G->vr_ag_wr = 3.0f;
	// };
}

// vr_armedgrunt_play.qc:1083
float VR_AG_SwingSpeed (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SwingSpeed);
	int b;
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope (pl);
		// entity b = VR_Blow(h);
		b = qc::VR_Blow (game::self (), h).ofs ();
		// self = was;
	}
	// if(b.mh_thing == VR_MTHING_NONE || fabs(time - b.mh_time) > 0.2) // (its clock: the player's, a frame or so ahead)
	if (E (b)->mh_thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || qbi::fabs (G->time - E (b)->mh_time) > 0.200000003f)
	{
		// return 0;
		return 0.0f;
	}
	// return b.mh_fast;
	return E (b)->mh_fast;
}

// vr_armedgrunt_play.qc:1097
float VR_AG_SwingBefore (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SwingBefore);
	float t0;
	int b;
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope (pl);
		// entity b = VR_Blow(h);
		b = qc::VR_Blow (game::self (), h).ofs ();
		// self = was;
	}
	// if(b.mh_thing == VR_MTHING_NONE || fabs(time - b.mh_time) > 0.2)
	if (E (b)->mh_thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || qbi::fabs (G->time - E (b)->mh_time) > 0.200000003f)
	{
		// return 0;
		return 0.0f;
	}
	// return max(vlen(b.mh_vfar_last), vlen(b.mh_vgrip_last));
	t0 = qbi::vlen (E (b)->mh_vfar_last);
	return qbi::max_ (t0, qbi::vlen (E (b)->mh_vgrip_last));
}

// vr_armedgrunt_play.qc:1113
float VR_AG_HandStrikes (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HandStrikes);
	float t13 = F (87274); // (read before written on a path: the VM's slot)
	float t0;
	// return !VRIsHandEmpty(pl, h) || VR_HandGrabUtil_IsHandGrabbing(pl, h);
	t0 = !qc::VRIsHandEmpty (pl, h);
	if (!QI (t0))
	{
		t13 = ((!(!(float)((int)E (pl)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) +
		      ((!(!(float)((int)E (pl)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
	}
	return t0 || t13;
}

// vr_armedgrunt_play.qc:1120
float VR_AG_StrikeSpeed (Ent g_, Ent p, Ent pl, float h, float scale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeSpeed);
	float last, ternary, sp, rel, ternary_77514, need, deliberate, ternary_77517, t0, t1;
	int no;
	glm::vec3 hv, wv;
	// kickmelee: the kick's foot (hand -1, FootBlow): its own speed against the same need; no hand's wait or deliberate test.
	const qvr::flatkick::FootBlow& foot = qvr::flatkick::gameFoot ();
	if (foot.on)
	{
		sp = foot.speed;
		hv = foot.vel;
		goto need;
	}
	// float last = VR_HAND_FIELD(pl, h, vr_ag_knock_at, vr_ag_knock_off);
	if (h == qk::VR_HAND_FIELD)
	{
		ternary = E (pl)->vr_ag_knock_at;
	}
	else
	{
		ternary = E (pl)->vr_ag_knock_off;
	}
	last = ternary;
	// if(time - last < 0.3)
	if ((G->time - last) < 0.300000012f)
	{
		// VR_AG_Log(sprintf("a blow on its weapon: this hand knocked one %.2f s ago (under 0.3)", time - last));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_blow_on_its_weapon_this, G->time - last).bits ())));
		// return FALSE;
		return 0.0f;
	}
	// vector hv = VRGetEntHandVelU(pl, h); // (the blow's way: against you, units per second)
	hv = qc::VRGetEntHandVelU (pl, h);
	// float sp = VR_AG_SwingSpeed(pl, h);
	sp = qc::VR_AG_SwingSpeed (pl, h);
	// if(p.vr_ag_was_n >= 1 && frametime > 0 && vlen(p.origin - p.vr_ag_was_o1) < 32)
	t1 = G->frametime > 0.0f;
	t0 = (E (p)->vr_ag_was_n >= 1.0f) && t1;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (p)->origin - E (p)->vr_ag_was_o1) < 32.0f;
	}
	if (t0 && t1)
	{
		// vector wv = (p.origin - p.vr_ag_was_o1) * (1 / frametime);
		wv = (E (p)->origin - E (p)->vr_ag_was_o1) * (1.0f / G->frametime);
		// float rel = vlen(hv + pl.velocity - wv) * (vr_hand_time_scale > 0 ? vr_hand_time_scale : 1) / VRMetersToUnits();
		t1 = qbi::vlen ((hv + E (pl)->velocity) - wv);
		if (G->vr_hand_time_scale > 0.0f)
		{
			ternary_77514 = G->vr_hand_time_scale;
		}
		else
		{
			ternary_77514 = 1.0f;
		}
		t0 = t1 * ternary_77514;
		rel = t0 / qc::VRMetersToUnits ();
		// sp = min(sp, rel);
		sp = qbi::min_ (sp, rel);
	}
need:
	// float need = cvar_hget(cvarh_vr_agrunt_disarm_swing) * scale;
	const float resist = qc::VR_AG_DisarmResist (g_);
	need = (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing) * scale) * resist;
	// float deliberate = cvar_hget(cvarh_vr_agrunt_disarm_deliberate);
	deliberate = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_deliberate);
	// A direct limb grab can keep its stagger until the body loses its footing.
	// Use the downed disarm threshold while held, including during that transition.
	if (E (g_)->vr_knockdown == 1.0f && (!E (g_)->vr_kd_stagger || qc::VR_Knockdown_Held (g_)))
	{
		// need = min(need, deliberate ? max(VR_AG_DOWN_SWING, cvar_hget(cvarh_vr_agrunt_down_swing)) : VR_AG_DOWN_SWING);
		if (deliberate != 0.0f)
		{
			t0 = qbi::max_ (G->VR_MELEE_RELOAD_DOWN_, qbi::cvar_hget (G->cvarh_vr_agrunt_down_swing));
			ternary_77517 = t0;
		}
		else
		{
			ternary_77517 = G->VR_MELEE_RELOAD_DOWN_;
		}
		need = qbi::min_ (need, ternary_77517 * resist);
	}
	// if(sp < need)
	if (sp < need)
	{
		// if(sp > need * 0.5 || cvar_hget(cvarh_vr_agrunt_debug) >= 2)
		t0 = sp > (need * 0.5f);
		if (!QI (t0))
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f;
		}
		if (t0 || t1)
		{
			// vlen(hv) / VRMetersToUnits(), need));
			t0 = qbi::vlen (hv);
			t0 = t0 / qc::VRMetersToUnits ();
			qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_blow_of_1f_m_s, sp, t0, need).bits ())));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(deliberate)
	if (deliberate != 0.0f && !foot.on) // (kickmelee: a kick is always one: no open hand, no jolt)
	{
		// string no = "";
		no = qstr::empty.id ();
		// if(!VR_AG_HandStrikes(pl, h))
		t0 = qc::VR_AG_HandStrikes (pl, h);
		if (!QI (t0))
		{
			// no = "an open hand";
			no = qstr::an_open_hand.id ();
			// else if(VR_AG_SwingBefore(pl, h) < need * 0.5)
		}
		else
		{
			if (qc::VR_AG_SwingBefore (pl, h) < (need * 0.5f))
			{
				// no = sprintf("a jolt, %.1f m/s the frame before", VR_AG_SwingBefore(pl, h));
				F (OFS_RETURN) = qc::VR_AG_SwingBefore (pl, h);
				no = bi::sprintf (qstr::a_jolt_1f_m_s_the, F (OFS_RETURN)).id ();
			}
			// if(no != "")
		}
		if (QI (QCPP_SNE (no, qstr::empty)))
		{
			// VR_AG_Log(sprintf("a blow of %.1f m/s on its weapon: not a strike (%s)", sp, no));
			qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_blow_of_1f_m_s_2, sp, no).bits ())));
			// return FALSE;
			return 0.0f;
		}
		// return max(0.01, sp);
	}
	// (ogretough: a tough one's grip may hold against a hard enough strike too, the less the harder: one roll a swing, the
	// hand knocked back as by a strike that takes it.)
	if (resist > 1.0f)
	{
		// (A kick at its body meets a long weapon held before it, a hammer's haft, on the way: a small share of a strike's.
		// hammerpunch: so does a fist at its hand or arm, where one misses a saw or stops on its blade: a somewhat smaller one.)
		const bool hafted = qc::VR_AGP_Heavy (p) != 0.0f && E (p)->weapon != armed::chainsaw;
		const float aimed = foot.on  ? qbi::max_ (0.0f, qvr::vr_agrunt_disarm_kick_tough.value)
		                    : hafted ? qbi::max_ (0.0f, qvr::vr_agrunt_disarm_haft_tough.value)
		                             : 1.0f;
		const float chance = qbi::min_ (1.0f, aimed * (sp / need) / resist);
		if (qbi::random () >= chance)
		{
			if (!foot.on)
			{
				qc::VR_AG_StrikeKnock (pl, h);
			}
			if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) != 0.0f)
			{
				Con_DPrintf ("agrunt: a blow of %.1f m/s on its weapon: its grip held (chance %.2f)\n", sp, chance);
			}
			return 0.0f;
		}
	}
	return qbi::max_ (0.00999999978f, sp);
}

// vr_armedgrunt_play.qc:1188
float VR_AG_HandStrikeSpeed (Ent g_, Ent p, Ent pl, float h, float scale)
{
	const FnFrame frame (fnum::VR_AG_HandStrikeSpeed);
	bool t0;
	// if(VR_AG_StrikeMeets(g, p, pl, h) < 0)
	t0 = qc::VR_AG_StrikeMeets (g_, p, pl, h) < 0.0f;
	if (t0)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// return VR_AG_StrikeSpeed(g, p, pl, h, scale);
	return qc::VR_AG_StrikeSpeed (g_, p, pl, h, scale);
}

// vr_armedgrunt_play.qc:1200
void VR_AG_StrikeKnock (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeKnock);
	// if(h == cVR_MainHand) { pl.vr_ag_knock_at = time; } else { pl.vr_ag_knock_off = time; }
	if (h == G->TRUE_)
	{
		pl.set (&qfields::vr_ag_knock_at, G->time);
	}
	else
	{
		pl.set (&qfields::vr_ag_knock_off, G->time);
		// entity was = self;
	}
	// self = pl;
	const SelfScope selfScope (pl);
	// VR_Haptic_KnockOut(h);
	qc::VR_Haptic_KnockOut (h);
	// self = was;
	// };
}

// vr_armedgrunt_play.qc:1211
float VR_AG_TugStrike (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugStrike);
	float h, oh, sp;
	int t1 = I (87262); // (read before written on a path: the VM's slot)
	int pl;
	bool t0;
	// entity pl = g.vr_ag_tug_pl;
	pl = E (g_)->vr_ag_tug_pl.ofs ();
	// if(!cvar_hget(cvarh_vr_agrunt_tug_strike) || g.vr_ag_prop != p || g.vr_ag_tug_two || !(pl.flags & FL_CLIENT))
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strike);
	if (!t0)
	{
		t1 = QI (E (g_)->vr_ag_prop != p);
	}
	t0 = t0 || QF (t1);
	t1 = QI (E (g_)->vr_ag_tug_two);
	t0 = t0 || QF (t1);
	if (!t0)
	{
		t1 = QI (!(float)((int)E (pl)->flags & (int)G->FL_CLIENT_));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// float h = g.vr_ag_tug_hand;
	h = E (g_)->vr_ag_tug_hand;
	// float oh = VR_AG_OtherHand(h);
	oh = qc::VR_AG_OtherHand (h);
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// float sp = VR_AG_HandStrikeSpeed(g, p, pl, oh, max(0, cvar_hget(cvarh_vr_agrunt_tug_strike_swing)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strike_swing);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	sp = qc::VR_AG_HandStrikeSpeed (g_, p, Ent (pl), oh, F (OFS_RETURN));
	// if(sp <= 0)
	if (sp <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_AG_StrikeKnock(pl, oh);
	qc::VR_AG_StrikeKnock (Ent (pl), oh);
	// VR_AG_TugEnd(g, TRUE, sprintf("struck free by your other fist (%.1f m/s)", sp));
	bi::sprintf (qstr::struck_free_by_your_other_fist, sp);
	qc::VR_AG_TugEnd (g_, G->TRUE_, Str (QI (F (OFS_RETURN))));
	// VR_AG_Yank(g, pl, h); // (its sound: VR_AG_DisarmFeedback)
	qc::VR_AG_Yank (g_, Ent (pl), h);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_play.qc:1234
float VR_AG_TugDisarm (Ent g_, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugDisarm);
	float h;
	int pl;
	// entity pl = g.vr_ag_tug_pl;
	pl = E (g_)->vr_ag_tug_pl.ofs ();
	// if(!pl || !cvar_hget(cvarh_vr_agrunt_tug_strike))
	if (QCPP_ENOT (pl) || !qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strike))
	{
		// return FALSE;
		return 0.0f;
	}
	// float h = VR_AG_TugWinHand(g, pl); // (both holding: the last placed)
	h = qc::VR_AG_TugWinHand (g_, Ent (pl));
	// VR_AG_TugEnd(g, TRUE, sprintf("%s, into your holding hand", why));
	bi::sprintf (qstr::s_into_your_holding_hand, why);
	qc::VR_AG_TugEnd (g_, G->TRUE_, Str (QI (F (OFS_RETURN))));
	// VR_AG_Yank(g, pl, h);
	qc::VR_AG_Yank (g_, Ent (pl), h);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_play.qc:1250
float VR_AG_WeaponStruck (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponStruck);
	float r;
	// float r = agstruck(g, p);
	r = bi::agstruck (g_, p);
	// if(r >= 0)
	if (r >= 0.0f)
	{
		// return r;
		return r;
	}
	// return VR_AG_WeaponStruckQC(g, p);
	return qc::VR_AG_WeaponStruckQC (g_, p);
}

// vr_armedgrunt_play.qc:1261
float VR_AG_WeaponStruckQC (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponStruckQC);
	float share, quiet, none, reach, mom, t0;
	int t1 = I (87262); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 mid;
	// vr_ags_quiet = world;
	G->vr_ags_quiet = G->world;
	// if(VR_AGS_Frame(g, p)) // (shot out of its hand: vr_armedgrunt_shot.qc)
	t0 = qc::VR_AGS_Frame (g_, p) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// return VR_AG_TugStrike(g, p); // (the other fist's strike: vr_agrunt_tug_strike)
		return qc::VR_AG_TugStrike (g_, p);
	}
	// if(VR_AG_StrikeFrame(g, p)) // (a deliberate strike on its weapon or hand, else the parry: vr_armedgrunt_parry.qc)
	t0 = qc::VR_AG_StrikeFrame (g_, p) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!cvar_hget(cvarh_vr_agrunt_disarm) || !g.vr_ag_prop)
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// float share = cvar_hget(cvarh_vr_qc_scan_share);
	share = qbi::cvar_hget (G->cvarh_vr_qc_scan_share);
	// float quiet = vr_ags_quiet == p && vr_ags_quiet_at == p.origin;
	t0 = G->vr_ags_quiet == p;
	if (QI (t0))
	{
		t1 = QI (qveq (G->vr_ags_quiet_at, E (p)->origin));
	}
	quiet = t0 && QF (t1);
	// if(quiet && share)
	if (quiet && (share != 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// float none = findradiusmoving(p.origin, 48 + VR_AG_LINE_REACH, 99) == world;
	none = !RadiusList::moving (E (p)->origin, 240.0f, 99.0f).next ();
	// if(none)
	if (none != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
	mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
	// entity e = findradiusmoving(mid, 48, 99);
	RadiusList inRange = RadiusList::moving (mid, 48.0f, 99.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.classname == "thrown_weapon" || e.vr_gib || (e.flags & FL_FORCEGRABBABLE)) && e != p &&
		t1 = QI (E (e)->vr_gib);
		t0 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) || QF (t1);
		if (!QI (t0))
		{
			t1 = QI ((float)((int)E (e)->flags & (int)G->FL_FORCEGRABBABLE_));
		}
		t0 = t0 || QF (t1);
		t1 = QI (e != p.ofs ());
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// !(e.flags & (FL_CLIENT | FL_MONSTER)) && time - e.vr_ag_knock_at > 0.5 && vlen(e.velocity) >= 100 &&
			t1 = QI (!(float)((int)E (e)->flags & (int)40.0f));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI ((G->time - E (e)->vr_ag_knock_at) > 0.5f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (E (e)->velocity) >= 100.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// e.velocity * (mid - e.origin) > 0)
			t1 = QI (qdot (E (e)->velocity, mid - E (e)->origin) > 0.0f);
		}
		if (t0 && QF (t1))
		{
			// float reach = 5 + min(12, max(4, max(e.maxs_x, e.maxs_z)));
			reach = 5.0f + qbi::min_ (12.0f, qbi::max_ (4.0f, qbi::max_ (E (e)->maxs.x, E (e)->maxs.z)));
			// if(VR_AG_SegDist(e.origin - e.velocity * frametime, e.origin, vr_ag_wa, vr_ag_wb) <= reach)
			t0 = qc::VR_AG_SegDist (E (e)->origin - (E (e)->velocity * G->frametime), E (e)->origin, G->vr_ag_wa, G->vr_ag_wb) <=
			     reach;
			if (QI (t0))
			{
				// float mom = VR_Thrown_Mass(e) * vlen(e.velocity) / VRMetersToUnits();
				t0 = qc::VR_Thrown_Mass (Ent (e));
				t0 = t0 * qbi::vlen (E (e)->velocity);
				mom = t0 / qc::VRMetersToUnits ();
				// e.vr_ag_knock_at = time;
				Ent (e).set (&qfields::vr_ag_knock_at, G->time);
				// if(mom >= cvar_hget(cvarh_vr_agrunt_disarm_throw))
				t0 = mom >= (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw) * qc::VR_AG_DisarmResist (g_));
				if (QI (t0))
				{
					// VR_AG_DisarmBy(g, VR_AG_Thrower(e), e.velocity, 120, sprintf("a %s thrown at its weapon, %.1f kg m/s",
					I (OFS_RETURN) = qc::VR_AG_Thrower (Ent (e)).ofs ();
					// e.classname, mom));
					t0 = F (OFS_RETURN);
					bi::sprintf (qstr::a_s_thrown_at_its_weapon, E (e)->classname.bits (), mom);
					qc::VR_AG_DisarmBy (g_, Ent (QI (t0)), E (e)->velocity, 120.0f, Str (QI (F (OFS_RETURN))));
					// return TRUE;
					return G->TRUE_;
				}
				// cvar_hget(cvarh_vr_agrunt_disarm_throw)));
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw);
				qc::VR_AG_Log (Str (QI (
				    bi::sprintf (qstr::a_s_thrown_at_its_weapon_2, E (e)->classname.bits (), mom, F (OFS_RETURN)).bits ())));
				// VR_AG_DisarmTry(g, VR_AG_Thrower(e), VR_AG_TRY_HELD);
				I (OFS_RETURN) = qc::VR_AG_Thrower (Ent (e)).ofs ();
				qc::VR_AG_DisarmTry (g_, Ent (QI (F (OFS_RETURN))), G->VR_ATT_DAGGER_);
			}
			// e = e.chain;
		}
		e = inRange.next ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_play.qc:1333
float VR_AG_HeldByHand (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HeldByHand);
	int pl;
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(pl)
	for (;;)
	{
		frame.loop ();
		if (!pl)
			break;
		// if(VR_Carry_Held(pl, cVR_OffHand) == g || VR_Carry_Held(pl, cVR_MainHand) == g)
		if (qc::VR_Carry_Held (Ent (pl), G->cVR_OffHand) == g_ || qc::VR_Carry_Held (Ent (pl), G->TRUE_) == g_)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_play.qc:1350
float VR_AG_HeldSwinging (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HeldSwinging);
	float fast, h, hand, ternary, t0, t2;
	int pl;
	// float fast = max(0, cvar_hget(cvarh_vr_ragimpact_drag_speed));
	fast = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_drag_speed));
	// for(entity pl = VR_Player(); pl != world; pl = VR_NextPlayer(pl))
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(pl != G->world.ofs ()))
			break;
		// for(float h = 0; h < 2; h++)
		h = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(h < 2.0f))
				break;
			// float hand = h ? cVR_MainHand : cVR_OffHand;
			if (h != 0.0f)
			{
				ternary = G->TRUE_;
			}
			else
			{
				ternary = G->cVR_OffHand;
			}
			hand = ternary;
			// if(VR_Carry_Held(pl, hand) == g)
			t0 = qc::VR_Carry_Held (Ent (pl), hand) == g_;
			if (QI (t0))
			{
				// vr_ag_hold_at = VRGetEntHandPos(pl, hand);
				G->vr_ag_hold_at = (E (pl)->handpos * float (hand != G->cVR_OffHand)) +
				                   (E (pl)->offhandpos * float (hand == G->cVR_OffHand));
				// if(vlen(VRGetEntHandVel(pl, hand)) >= fast)
				t2 = qbi::vlen ((E (pl)->handvel * float (hand != G->cVR_OffHand)) +
				                (E (pl)->offhandvel * float (hand == G->cVR_OffHand))) >= fast;
				if (QI (t2))
				{
					// return TRUE;
					return G->TRUE_;
				}
				// }
			}
			h = h + 1.0f;
		}
		// }
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_play.qc:1374
void VR_AG_FallTouch (Ent m, float xSpeed, glm::vec3 xInto)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallTouch);
	float t0;
	// if(time - m.vr_ag_fall_into_at >= max(0.001, cvar_hget(cvarh_vr_agrunt_fall_impact_window)))
	t0 = G->time - E (m)->vr_ag_fall_into_at;
	t0 = t0 >= qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_window));
	if (QI (t0))
	{
		// m.vr_ag_fall_into_was = m.vr_ag_fall_into;
		m.set (&qfields::vr_ag_fall_into_was, E (m)->vr_ag_fall_into);
		// m.vr_ag_fall_into = '0 0 0';
		m.set (&qfields::vr_ag_fall_into, glm::vec3 (0.0f, 0.0f, 0.0f));
		// m.vr_ag_fall_into_at = time;
		m.set (&qfields::vr_ag_fall_into_at, G->time);
	}
	// m.vr_ag_fall_into = m.vr_ag_fall_into + xInto * xSpeed;
	m.set (&qfields::vr_ag_fall_into, E (m)->vr_ag_fall_into + (xInto * xSpeed));
	// };
}

// vr_armedgrunt_play.qc:1402
Str VR_AG_FallImpact (Ent g_, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallImpact);
	float t1 = F (77548); // (read before written on a path: the VM's slot)
	float u, held, speed, window, struck, share, swung, lost, k, at, big, along, worth, ternary_77538, ternary_77542,
	    ternary_77543, t0, t2, t6;
	int ternary_77544, ternary_77545, ternary_77546;
	glm::vec3 v, flat, into, ternary, out, ternary_77524, was, change, way, v0;
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits ();
	// float held = VR_AG_HeldByHand(g);
	held = qc::VR_AG_HeldByHand (g_);
	// if(frametime > 0)
	if (G->frametime > 0.0f)
	{
		// vector v = (g.origin - g.vr_ag_fall_last) * (1 / frametime);
		v = (E (g_)->origin - E (g_)->vr_ag_fall_last) * (1.0f / G->frametime);
		// float speed = vlen(v);
		speed = qbi::vlen (v);
		// g.vr_ag_fall_v = v;
		g_.set (&qfields::vr_ag_fall_v, v);
		// g.vr_ag_fall_down = max(g.vr_ag_fall_down, -v_z);
		F (OFS_RETURN) = qbi::max_ (E (g_)->vr_ag_fall_down, 0.0f - v.z);
		g_.set (&qfields::vr_ag_fall_down, F (OFS_RETURN));
		// vector flat = v;
		flat = v;
		// flat_z = max(0, flat_z);
		flat.z = qbi::max_ (0.0f, flat.z);
		// g.vr_ag_fall_fling = max(g.vr_ag_fall_fling, vlen(flat));
		F (OFS_RETURN) = qbi::vlen (flat);
		F (OFS_RETURN) = qbi::max_ (E (g_)->vr_ag_fall_fling, F (OFS_RETURN));
		g_.set (&qfields::vr_ag_fall_fling, F (OFS_RETURN));
		// float window = max(0.001, cvar_hget(cvarh_vr_agrunt_fall_impact_window));
		window = qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_window));
		// float struck = time - g.vr_ag_struck_at < VR_AG_FALL_STRUCK;
		struck = (G->time - E (g_)->vr_ag_struck_at) < qk::VR_AG_FALL_STRUCK;
		// vector into = (time - g.vr_ag_fall_into_at < window * 2) ? g.vr_ag_fall_into : '0 0 0';
		t1 = window * 2.0f;
		if ((G->time - E (g_)->vr_ag_fall_into_at) < t1)
		{
			ternary = E (g_)->vr_ag_fall_into;
		}
		else
		{
			ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		into = ternary;
		// if(time - g.vr_ag_fall_into_at < window)
		if ((G->time - E (g_)->vr_ag_fall_into_at) < window)
		{
			// into = into + g.vr_ag_fall_into_was;
			into = into + E (g_)->vr_ag_fall_into_was;
		}
		// if(held && VR_AG_HeldSwinging(g))
		if (held != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AG_HeldSwinging (g_);
		}
		if (held && F (OFS_RETURN))
		{
			// g.vr_ag_fall_swung = time;
			g_.set (&qfields::vr_ag_fall_swung, G->time);
		}
		// float share = max(0.01, cvar_hget(cvarh_vr_agrunt_fall_impact_held));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_held);
		share = qbi::max_ (0.00999999978f, F (OFS_RETURN));
		// float swung = (held && g.vr_ag_fall_swung > 0 && time - g.vr_ag_fall_swung <= VR_AG_FALL_DRAG);
		t0 = held != 0.0f;
		if (QI (t0))
		{
			t0 = E (g_)->vr_ag_fall_swung > 0.0f;
		}
		t0 = held && t0;
		if (QI (t0))
		{
			t1 = (G->time - E (g_)->vr_ag_fall_swung) <= G->VR_RAGDOLL_LETGO_SPARE_;
		}
		swung = t0 && t1;
		// float lost = 0;
		lost = 0.0f;
		// if(!struck)
		if (!QI (struck))
		{
			// vector out = (into != '0 0 0') ? normalize(into) : '0 0 0';
			if (qvne (into, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				v0 = qbi::normalize (into);
				ternary_77524 = v0;
			}
			else
			{
				ternary_77524 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			out = ternary_77524;
			// for(float k = 0; k < VR_AG_FALL_RING; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 4.0f))
					break;
				// float at = g.vr_ag_fall_ring_t[k];
				at = QCPP_LOADF (g_, (qc::ArrayGet_vr_ag_fall_ring_t (k), I (OFS_RETURN)));
				// if(at > 0 && at < time && time - at <= window + frametime * 0.5)
				t1 = at < G->time;
				t0 = (at > 0.0f) && t1;
				if (QI (t0))
				{
					t1 = (G->time - at) <= (window + (G->frametime * 0.5f));
				}
				if (t0 && t1)
				{
					// vector was = g.vr_ag_fall_ring[k];
					t0 = k * 3.0f;
					v0.x = (qc::ArrayGet_vr_ag_fall_ring (t0), F (OFS_RETURN));
					v0.y = (qc::ArrayGet_vr_ag_fall_ring (t0 + 1.0f), F (OFS_RETURN));
					v0.z = (qc::ArrayGet_vr_ag_fall_ring (t0 + 2.0f), F (OFS_RETURN));
					was = QCPP_LOADV3 (g_, QI (v0.x));
					// vector change = v - was;
					change = v - was;
					// float big = vlen(change);
					big = qbi::vlen (change);
					// float along = change * out;
					along = qdot (change, out);
					// float worth = held ? along : big;
					if (held != 0.0f)
					{
						ternary_77538 = along;
					}
					else
					{
						ternary_77538 = big;
					}
					worth = ternary_77538;
					// if(worth > lost && into != '0 0 0' && was * out < 0 && along >= 0.5 * big)
					t1 = qvne (into, glm::vec3 (0.0f, 0.0f, 0.0f));
					t0 = (worth > lost) && t1;
					if (QI (t0))
					{
						t1 = qdot (was, out) < 0.0f;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = along >= (0.5f * big);
					}
					if (t0 && t1)
					{
						// lost = worth;
						lost = worth;
					}
					// if(swung && most > 0 && vlen(was) / share > lost && vlen(was) >= most * share)
					t0 = swung && (most > 0.0f);
					if (QI (t0))
					{
						t1 = qbi::vlen (was) / share;
						t1 = t1 > lost;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = qbi::vlen (was) >= (most * share);
					}
					if (t0 && t1)
					{
						// vector way = normalize(was);
						way = qbi::normalize (was);
						// traceline(vr_ag_hold_at, vr_ag_hold_at + way * max(0, cvar_hget(cvarh_vr_agrunt_fall_impact_reach)), TRUE, g);
						v0 = way * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_reach));
						bi::traceline (G->vr_ag_hold_at, G->vr_ag_hold_at + v0, G->TRUE_, g_);
						// if(trace_startsolid || (trace_fraction < 1 && way * trace_plane_normal <= -0.5))
						t0 = G->trace_startsolid != 0.0f;
						if (!QI (t0))
						{
							t0 = G->trace_fraction < 1.0f;
							if (QI (t0))
							{
								t1 = qdot (way, G->trace_plane_normal) <= -0.5f;
							}
							t0 = t0 && t1;
						}
						if (G->trace_startsolid || t0)
						{
							// lost = vlen(was) / share; // (counts as a stop this hard: `most` once it goes fast enough)
							lost = qbi::vlen (was) / share;
						}
						// }
					}
				}
				k = k + 1.0f;
			}
			// if(lost > g.vr_ag_fall_hit)
			if (lost > E (g_)->vr_ag_fall_hit)
			{
				// g.vr_ag_fall_hit = lost;
				g_.set (&qfields::vr_ag_fall_hit, lost);
				// g.vr_ag_fall_hit_at = time;
				g_.set (&qfields::vr_ag_fall_hit_at, G->time);
			}
			// if(speed >= max(0, cvar_hget(cvarh_vr_agrunt_fall_impact_speed)) * u * (held ? share : 1))
		}
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_speed);
		t0 = qbi::max_ (0.0f, F (OFS_RETURN)) * u;
		if (held != 0.0f)
		{
			ternary_77542 = share;
		}
		else
		{
			ternary_77542 = 1.0f;
		}
		if (speed >= (t0 * ternary_77542))
		{
			// g.vr_ag_fall_fast = g.vr_ag_fall_fast + frametime;
			t1 = QF (QCPP_ADDRESS (g_, fld::vr_ag_fall_fast, 668528));
			QCPP_STOREP (QI (t1), QI (E (g_)->vr_ag_fall_fast + G->frametime));
			// g.vr_ag_fall_slow = 0;
			g_.set (&qfields::vr_ag_fall_slow, 0.0f);
			// if(g.vr_ag_fall_fast >= cvar_hget(cvarh_vr_agrunt_fall_impact_time))
			t0 = E (g_)->vr_ag_fall_fast;
			t0 = t0 >= qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_time);
			if (QI (t0))
			{
				// if(time - g.vr_ag_fall_ring_t[g.vr_ag_fall_ring_n] >= window / (VR_AG_FALL_RING - 1) - 0.0001)
				t0 = QCPP_LOADF (g_, (qc::ArrayGet_vr_ag_fall_ring_t (E (g_)->vr_ag_fall_ring_n), I (OFS_RETURN)));
				t1 = (window / 3.0f) - 9.99999975e-05f;
				if ((G->time - t0) >= t1)
				{
					// g.vr_ag_fall_ring_n = g.vr_ag_fall_ring_n + 1 >= VR_AG_FALL_RING ? 0 : g.vr_ag_fall_ring_n + 1;
					if ((E (g_)->vr_ag_fall_ring_n + 1.0f) >= 4.0f)
					{
						ternary_77543 = 0.0f;
					}
					else
					{
						ternary_77543 = E (g_)->vr_ag_fall_ring_n + 1.0f;
					}
					g_.set (&qfields::vr_ag_fall_ring_n, ternary_77543);
					// g.vr_ag_fall_ring[g.vr_ag_fall_ring_n] = v;
					t0 = E (g_)->vr_ag_fall_ring_n * 3.0f;
					v0.x = (qc::ArrayGet_vr_ag_fall_ring (t0), F (OFS_RETURN));
					v0.y = (qc::ArrayGet_vr_ag_fall_ring (t0 + 1.0f), F (OFS_RETURN));
					v0.z = (qc::ArrayGet_vr_ag_fall_ring (t0 + 2.0f), F (OFS_RETURN));
					QSETV3 (g_, QI (v0.x), 668566, v);
					// g.vr_ag_fall_ring_t[g.vr_ag_fall_ring_n] = time;
					qc::ArrayGet_vr_ag_fall_ring_t (E (g_)->vr_ag_fall_ring_n);
					QSETF (g_, I (OFS_RETURN), 668570, G->time);
				}
				// else
				// g.vr_ag_fall_slow = g.vr_ag_fall_slow + frametime;
			}
		}
		else
		{
			t1 = QF (QCPP_ADDRESS (g_, fld::vr_ag_fall_slow, 668575));
			QCPP_STOREP (QI (t1), QI (E (g_)->vr_ag_fall_slow + G->frametime));
			// if(g.vr_ag_fall_slow > window)
			if (E (g_)->vr_ag_fall_slow > window)
			{
				// g.vr_ag_fall_fast = 0;
				g_.set (&qfields::vr_ag_fall_fast, 0.0f);
			}
			// if(cvar_hget(cvarh_vr_agrunt_debug) >= 2)
		}
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f;
		if (QI (t0))
		{
			// VR_AG_Log(sprintf("fall: speed %.1f m/s (fast %.2f s), v %v, into %v, lost %.1f, hardest %.1f%s", speed / u,
			t0 = speed / u;
			// g.vr_ag_fall_fast, v * (1 / u), into, lost / u, g.vr_ag_fall_hit / u,
			v0 = v * (1.0f / u);
			t1 = lost / u;
			t2 = E (g_)->vr_ag_fall_hit / u;
			// strcat(strcat(held ? ", held" : "", swung ? " swung" : ""), struck ? ", struck" : "")));
			if (held != 0.0f)
			{
				ternary_77544 = qstr::held.id ();
			}
			else
			{
				ternary_77544 = qstr::empty.id ();
			}
			if (swung != 0.0f)
			{
				ternary_77545 = qstr::swung.id ();
			}
			else
			{
				ternary_77545 = qstr::empty.id ();
			}
			t6 = bi::strcat (Str (ternary_77544), Str (ternary_77545)).bits ();
			if (struck != 0.0f)
			{
				ternary_77546 = qstr::struck.id ();
			}
			else
			{
				ternary_77546 = qstr::empty.id ();
			}
			bi::strcat (Str (QI (t6)), Str (ternary_77546));
			qc::VR_AG_Log (Str (QI (
			    bi::sprintf (qstr::fall_speed_1f_m_s_fast, t0, E (g_)->vr_ag_fall_fast, v0, into, t1, t2, F (OFS_RETURN))
			        .bits ())));
		}
		// g.vr_ag_fall_held = held;
	}
	g_.set (&qfields::vr_ag_fall_held, held);
	// g.vr_ag_fall_last = g.origin;
	g_.set (&qfields::vr_ag_fall_last, E (g_)->origin);
	// if(most > 0 && g.vr_ag_fall_hit >= most)
	if (most > 0.0f && E (g_)->vr_ag_fall_hit >= most)
	{
		// return sprintf("it hit something at %.1f m/s", g.vr_ag_fall_hit / u);
		return bi::sprintf (qstr::it_hit_something_at_1f_m, E (g_)->vr_ag_fall_hit / u);
	}
	// return "";
	return qstr::empty;
}

// vr_armedgrunt_play.qc:1513
Str VR_AG_FallViolent (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallViolent);
	float k, t0;
	// if(g.vr_ag_fall_at != g.vr_kd_since)
	if (E (g_)->vr_ag_fall_at != E (g_)->vr_kd_since)
	{
		// g.vr_ag_fall_at = g.vr_kd_since;
		g_.set (&qfields::vr_ag_fall_at, E (g_)->vr_kd_since);
		// g.vr_ag_fall_last = g.origin;
		g_.set (&qfields::vr_ag_fall_last, E (g_)->origin);
		// g.vr_ag_fall_down = 0;
		g_.set (&qfields::vr_ag_fall_down, 0.0f);
		// g.vr_ag_fall_fling = 0;
		g_.set (&qfields::vr_ag_fall_fling, 0.0f);
		// g.vr_ag_fall_v = '0 0 0';
		g_.set (&qfields::vr_ag_fall_v, glm::vec3 (0.0f, 0.0f, 0.0f));
		// g.vr_ag_fall_hit = 0;
		g_.set (&qfields::vr_ag_fall_hit, 0.0f);
		// g.vr_ag_fall_hit_at = 0;
		g_.set (&qfields::vr_ag_fall_hit_at, 0.0f);
		// g.vr_ag_fall_held = 0;
		g_.set (&qfields::vr_ag_fall_held, 0.0f);
		// g.vr_ag_fall_fast = 0;
		g_.set (&qfields::vr_ag_fall_fast, 0.0f);
		// g.vr_ag_fall_slow = 0;
		g_.set (&qfields::vr_ag_fall_slow, 0.0f);
		// g.vr_ag_fall_swung = 0;
		g_.set (&qfields::vr_ag_fall_swung, 0.0f);
		// for(float k = 0; k < VR_AG_FALL_RING; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 4.0f))
				break;
			// g.vr_ag_fall_ring_t[k] = 0;
			qc::ArrayGet_vr_ag_fall_ring_t (k);
			QSETF (g_, I (OFS_RETURN), 668676, 0.0f);
			// }
			k = k + 1.0f;
		}
		// return "";
		return qstr::empty;
	}
	// return VR_AG_FallImpact(g, max(0, cvar_hget(cvarh_vr_agrunt_fall_keep_impact)) * VRMetersToUnits());
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact));
	t0 = (t0 * qc::VR_AG_DisarmResist (g_)) * qc::VRMetersToUnits ();
	return qc::VR_AG_FallImpact (g_, t0);
}

// vr_armedgrunt_play.qc:1538
void VR_AG_FallLetGo (Ent g_, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallLetGo);
	float wid, t0;
	int p, w;
	glm::vec3 at, vel, ternary, v0;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// vector at = g.origin + '0 0 4';
	at = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
	// if(vlen(p.origin - g.origin) < 48)
	t0 = qbi::vlen (E (p)->origin - E (g_)->origin) < 48.0f;
	if (QI (t0))
	{
		// at = p.origin;
		at = E (p)->origin;
	}
	// setorigin(p, at);
	bi::setorigin (Ent (p), at);
	// makevectors('0 1 0' * random() * 360);
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::random ();
	bi::makevectors (v0 * 360.0f);
	// vector vel = v_forward * (20 + random() * 30) + '0 0 60';
	t0 = qbi::random () * 30.0f;
	vel = (G->v_forward * (20.0f + t0)) + glm::vec3 (0.0f, 0.0f, 60.0f);
	// float wid = g.vr_ag_wid;
	wid = E (g_)->vr_ag_wid;
	// entity w = VR_AG_DropHeld(g, vel);
	w = qc::VR_AG_DropHeld (g_, vel).ofs ();
	// g.vr_ag_own = w;
	g_.set (&qfields::vr_ag_own, Ent (w));
	// g.vr_ag_disarms = g.vr_ag_disarms + 1;
	g_.set (&qfields::vr_ag_disarms, E (g_)->vr_ag_disarms + 1.0f);
	// VR_AG_DisarmFeedback(g, wid);
	qc::VR_AG_DisarmFeedback (g_, wid);
	// VR_AG_Log(sprintf("dropped its weapon as it fell (%s)", why));
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::dropped_its_weapon_as_it_fell, why).bits ())));
	// if(g.vr_ag_prop) // (its other hand's too)
	if (E (g_)->vr_ag_prop)
	{
		// makevectors('0 1 0' * random() * 360);
		v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::random ();
		bi::makevectors (v0 * 360.0f);
		// setorigin(g.vr_ag_prop, vlen(g.vr_ag_prop.origin - g.origin) < 48 ? g.vr_ag_prop.origin : g.origin + '0 0 4');
		t0 = qbi::vlen (E (E (g_)->vr_ag_prop)->origin - E (g_)->origin) < 48.0f;
		if (QI (t0))
		{
			ternary = E (E (g_)->vr_ag_prop)->origin;
		}
		else
		{
			ternary = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
		}
		bi::setorigin (E (g_)->vr_ag_prop, ternary);
		// VR_AG_DropHeld(g, v_forward * (20 + random() * 30) + '0 0 60');
		t0 = qbi::random () * 30.0f;
		qc::VR_AG_DropHeld (g_, (G->v_forward * (20.0f + t0)) + glm::vec3 (0.0f, 0.0f, 60.0f));
	}
	// };
}

// vr_armedgrunt_play.qc:1563
float VR_AG_FallDrop (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallDrop);
	float t1 = F (87264); // (read before written on a path: the VM's slot)
	float ternary, t0;
	int why;
	// if(!cvar_hget(cvarh_vr_agrunt_fall_drop) || g.vr_knockdown != 1)
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop);
	if (!QI (t0))
	{
		t1 = E (g_)->vr_knockdown != 1.0f;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// string why = "fell";
	why = qstr::fell.id ();
	// if(cvar_hget(cvarh_vr_agrunt_fall_keep))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep) != 0.0f;
	if (QI (t0))
	{
		// if(g.vr_ag_tug_pl)
		if (E (g_)->vr_ag_tug_pl)
		{
			// return FALSE;
			return 0.0f;
		}
		// why = VR_AG_FallViolent(g);
		why = qc::VR_AG_FallViolent (g_).id ();
		// if(why == "" || g.vr_kd_stagger) // (a stagger never drops it: measured on, it may go over)
		if (QCPP_SEQ (why, qstr::empty) || E (g_)->vr_kd_stagger)
		{
			// g.vr_ag_fall_kept = g.vr_kd_stagger ? g.vr_ag_fall_kept : 1;
			if (E (g_)->vr_kd_stagger != 0.0f)
			{
				ternary = E (g_)->vr_ag_fall_kept;
			}
			else
			{
				ternary = 1.0f;
			}
			g_.set (&qfields::vr_ag_fall_kept, ternary);
			// return FALSE;
			return 0.0f;
		}
		// g.vr_ag_fall_kept = 0;
		g_.set (&qfields::vr_ag_fall_kept, 0.0f);
		// else if(g.vr_kd_stagger || time - g.vr_kd_since < VR_AG_FALL_LETGO)
	}
	else
	{
		t0 = E (g_)->vr_kd_stagger;
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = (G->time - E (g_)->vr_kd_since) < G->VR_RAGDOLL_LETGO_SPARE_;
		}
		if (t0 || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// VR_AG_FallLetGo(g, why);
	}
	qc::VR_AG_FallLetGo (g_, Str (why));
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_play.qc:1598
void VR_AG_FallLanded (Ent m, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallLanded);
	float most, t0;
	int t1 = I (87264); // (read before written on a path: the VM's slot)
	// float most = max(0, cvar_hget(cvarh_vr_agrunt_fall_keep_impact)) * VRMetersToUnits();
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact));
	most = t0 * qc::VRMetersToUnits ();
	// if(!m.vr_ag || !m.vr_ag_prop || m.health <= 0 || !cvar_hget(cvarh_vr_agrunt_fall_drop) || !cvar_hget(cvarh_vr_agrunt_disarm) ||
	t0 = !E (m)->vr_ag;
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (m)->vr_ag_prop));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (m)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qbi::cvar_hget (G->cvarh_vr_agrunt_disarm));
	}
	t0 = t0 || QF (t1);
	// m.vr_ag_tug_pl || most <= 0 || xSpeed < most)
	t0 = t0 || E (m)->vr_ag_tug_pl.bits ();
	t0 = t0 || (most <= 0.0f);
	if (t0 || (xSpeed < most))
	{
		// return;
		return;
	}
	// VR_AG_FallLetGo(m, sprintf("it landed at %.1f m/s", xSpeed / VRMetersToUnits()));
	t0 = xSpeed / qc::VRMetersToUnits ();
	bi::sprintf (qstr::it_landed_at_1f_m_s, t0);
	qc::VR_AG_FallLetGo (m, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_armedgrunt_play.qc:1613
float VR_AG_Reachable (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Reachable);
	float t6 = F (87264); // (read before written on a path: the VM's slot)
	float n, i, t0;
	glm::vec3 end, from, flat, prev, s, here;
	// if(pointcontents(w.origin + '0 0 4') != CONTENT_EMPTY)
	if (bi::pointcontents (E (w)->origin + glm::vec3 (0.0f, 0.0f, 4.0f)) != G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// vr_ag_reach_why = "in a liquid";
		G->vr_ag_reach_why = qstr::in_a_liquid;
		// return FALSE; // (floating, sunk)
		return 0.0f;
	}
	// traceline(w.origin + '0 0 4', w.origin - '0 0 40', TRUE, w);
	bi::traceline (E (w)->origin + glm::vec3 (0.0f, 0.0f, 4.0f), E (w)->origin - glm::vec3 (0.0f, 0.0f, 40.0f), G->TRUE_, w);
	// if(trace_fraction == 1 || trace_startsolid || pointcontents(trace_endpos + '0 0 2') != CONTENT_EMPTY)
	t0 = (G->trace_fraction == 1.0f) || G->trace_startsolid;
	if (!QI (t0))
	{
		t6 = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f)) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	if (t0 || t6)
	{
		// vr_ag_reach_why = "not on a floor";
		G->vr_ag_reach_why = qstr::not_on_a_floor;
		// return FALSE;
		return 0.0f;
	}
	// vector end = trace_endpos;
	end = G->trace_endpos;
	// vector from = g.origin;
	from = E (g_)->origin;
	// from_z = g.origin_z + g.mins_z;
	t6 = E (g_)->mins.z;
	from.z = E (g_)->origin.z + t6;
	// vector flat = end - from;
	flat = end - from;
	// flat_z = 0;
	flat.z = 0.0f;
	// float n = ceil(vlen(flat) / VR_AG_PROBE);
	n = qbi::ceil (qbi::vlen (flat) / qk::VR_AG_PROBE);
	// vector prev = from;
	prev = from;
	// for(i = 1; i <= n; i++)
	i = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= n))
			break;
		// vector s = from + flat * (i / n);
		s = from + (flat * (i / n));
		// s_z = prev_z;
		s.z = prev.z;
		// traceline(s + '0 0 1' * (VR_AG_STEP + 12), s - '0 0 1' * (VR_AG_STEP + 22), TRUE, g);
		bi::traceline (s + glm::vec3 (0.0f, 0.0f, 30.0f), s - glm::vec3 (0.0f, 0.0f, 40.0f), G->TRUE_, g_);
		// if(trace_fraction == 1 || trace_startsolid || fabs(trace_endpos_z - prev_z) > VR_AG_STEP ||
		t0 = (G->trace_fraction == 1.0f) || G->trace_startsolid;
		if (!QI (t0))
		{
			t6 = qbi::fabs (G->trace_endpos.z - prev.z) > G->QVR_PARTICLE_PRESET_BATTERYSMOKE_;
		}
		t0 = t0 || t6;
		if (!QI (t0))
		{
			// pointcontents(trace_endpos + '0 0 2') != CONTENT_EMPTY)
			t6 = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f)) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		if (t0 || t6)
		{
			// vr_ag_reach_why = sprintf("a drop, a ledge or a liquid %.0f units on (%.0f to %.0f)", vlen(s - from), prev_z,
			F (OFS_RETURN) = qbi::vlen (s - from);
			// trace_endpos_z);
			G->vr_ag_reach_why = game::Str (
			    bi::sprintf (qstr::a_drop_a_ledge_or_a, F (OFS_RETURN), prev.z, G->trace_endpos.z).id ());
			// return FALSE;
			return 0.0f;
		}
		// vector here = trace_endpos;
		here = G->trace_endpos;
		// traceline(prev + '0 0 24', here + '0 0 24', TRUE, g);
		bi::traceline (prev + glm::vec3 (0.0f, 0.0f, 24.0f), here + glm::vec3 (0.0f, 0.0f, 24.0f), G->TRUE_, g_);
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// vr_ag_reach_why = sprintf("a wall %.0f units on (%s)", vlen(here - from), trace_ent.classname);
			F (OFS_RETURN) = qbi::vlen (here - from);
			G->vr_ag_reach_why = game::Str (
			    bi::sprintf (qstr::a_wall_0f_units_on_s, F (OFS_RETURN), E (G->trace_ent)->classname.bits ()).id ());
			// return FALSE;
			return 0.0f;
		}
		// prev = here;
		prev = here;
		// }
		i = i + 1.0f;
	}
	// vr_ag_reach_why = "a step at its end";
	G->vr_ag_reach_why = qstr::a_step_at_its_end;
	// return fabs(prev_z - end_z) <= VR_AG_STEP;
	return qbi::fabs (prev.z - end.z) <= G->QVR_PARTICLE_PRESET_BATTERYSMOKE_;
}

// vr_armedgrunt_play.qc:1660
float VR_AG_Shunned (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Shunned);
	float t1 = F (87264); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity g, entity w) VR_AG_Shunned = { return g.vr_ag_shun == w && time < g.vr_ag_shun_until; };
	t0 = QI (E (g_)->vr_ag_shun == w);
	if (t0)
	{
		t1 = G->time < E (g_)->vr_ag_shun_until;
	}
	return QF (t0) && t1;
}

// vr_armedgrunt_play.qc:1664
Ent VR_AG_OwnBack (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_OwnBack);
	float t0;
	int t1 = I (87264); // (read before written on a path: the VM's slot)
	int w;
	// entity w = g.vr_ag_own;
	w = E (g_)->vr_ag_own.ofs ();
	// if(!w || w.classname != "thrown_weapon" || VR_EnemyWeapons_Spared(w) || VR_AxeStick_Kept(w) || VR_AG_Shunned(g, w) ||
	t0 = QCPP_ENOT (w);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (w)->classname, qstr::thrown_weapon));
	}
	t0 = (((t0 || QF (t1)) || qc::VR_EnemyWeapons_Spared (Ent (w))) || qc::VR_AxeStick_Kept (Ent (w))) ||
	     qc::VR_AG_Shunned (g_, Ent (w));
	if (!QI (t0) && qc::VR_AG_Spurned (g_, Ent (w)) && E (E (w)->weaponinst)->wi_clip < qc::VR_AG_ShotRounds (Ent (w)))
	{
		t0 = 1.0f; // (ammosync: its own gun, thrown away empty with nothing to load it with: never taken again)
	}
	if (!QI (t0))
	{
		// !VR_AM_Takes(g, w.weapon) || vlen(w.origin - g.origin) > VR_AG_OWN_RANGE || !VR_AG_Reachable(g, w))
		t1 = QI (!qc::VR_AM_Takes (g_, E (w)->weapon));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (qbi::vlen (E (w)->origin - E (g_)->origin) > G->ad_SPEED_ROCSTEERDIS);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_AG_Reachable (g_, Ent (w)));
	}
	if (t0 || QF (t1))
	{
		// g.vr_ag_own = world;
		g_.set (&qfields::vr_ag_own, G->world);
		// return world;
		return G->world;
	}
	// return w;
	return Ent (w);
}

// vr_armedgrunt_play.qc:1677
void VR_AG_SeekStart (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SeekStart);
	glm::vec3 d;
	// vector d = g.vr_ag_seek.origin - g.origin;
	d = E (E (g_)->vr_ag_seek)->origin - E (g_)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// g.vr_ag_seek_since = time;
	g_.set (&qfields::vr_ag_seek_since, G->time);
	// g.vr_ag_seek_best = vlen(d);
	g_.set (&qfields::vr_ag_seek_best, qbi::vlen (d));
	// g.vr_ag_seek_prog = time;
	g_.set (&qfields::vr_ag_seek_prog, G->time);
	// g.vr_ag_seek_check = time + 0.5;
	g_.set (&qfields::vr_ag_seek_check, G->time + 0.5f);
	// };
}

// vr_armedgrunt_play.qc:1688
float VR_AG_SeekCheck (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SeekCheck);
	float t0;
	int w, why;
	glm::vec3 d;
	// entity w = g.vr_ag_seek;
	w = E (g_)->vr_ag_seek.ofs ();
	// vector d = w.origin - g.origin;
	d = E (w)->origin - E (g_)->origin;
	// d_z = 0;
	d.z = 0.0f;
	// if(vlen(d) < g.vr_ag_seek_best - 8)
	if (qbi::vlen (d) < (E (g_)->vr_ag_seek_best - 8.0f))
	{
		// g.vr_ag_seek_best = vlen(d);
		g_.set (&qfields::vr_ag_seek_best, qbi::vlen (d));
		// g.vr_ag_seek_prog = time;
		g_.set (&qfields::vr_ag_seek_prog, G->time);
	}
	// string why = "";
	why = qstr::empty.id ();
	// if(time - g.vr_ag_seek_prog > VR_AG_STUCK)
	if ((G->time - E (g_)->vr_ag_seek_prog) > qk::VR_AG_STUCK)
	{
		// why = "no nearer";
		why = qstr::no_nearer.id ();
		// else if(time - g.vr_ag_seek_since > cvar_hget(cvarh_vr_agrunt_seek_timeout))
	}
	else
	{
		t0 = G->time - E (g_)->vr_ag_seek_since;
		t0 = t0 > qbi::cvar_hget (G->cvarh_vr_agrunt_seek_timeout);
		if (QI (t0))
		{
			// why = "too long";
			why = qstr::too_long.id ();
			// else if(time >= g.vr_ag_seek_check)
		}
		else if (G->time >= E (g_)->vr_ag_seek_check)
		{
			// g.vr_ag_seek_check = time + 0.5;
			g_.set (&qfields::vr_ag_seek_check, G->time + 0.5f);
			// if(!VR_AG_Reachable(g, w))
			t0 = qc::VR_AG_Reachable (g_, Ent (w));
			if (!QI (t0))
			{
				// why = "out of reach";
				why = qstr::out_of_reach.id ();
			}
			// if(why == "")
		}
	}
	if (QCPP_SEQ (why, qstr::empty))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// g.vr_ag_shun = w;
	g_.set (&qfields::vr_ag_shun, Ent (w));
	// g.vr_ag_shun_until = time + cvar_hget(cvarh_vr_agrunt_seek_shun);
	g_.set (&qfields::vr_ag_shun_until, G->time + qbi::cvar_hget (G->cvarh_vr_agrunt_seek_shun));
	// if(g.vr_ag_own == w)
	if (E (g_)->vr_ag_own.ofs () == w)
	{
		// g.vr_ag_own = world;
		g_.set (&qfields::vr_ag_own, G->world);
	}
	// VR_AG_Log(sprintf("gave up on %s (%s, %.1f s)", w.netname, why, time - g.vr_ag_seek_since));
	qc::VR_AG_Log (Str (QI (
	    bi::sprintf (qstr::gave_up_on_s_s_1f, E (w)->netname.bits (), why, G->time - E (g_)->vr_ag_seek_since).bits ())));
	// return FALSE;
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_ag_fall_ring_t ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ag_fall_ring_t (F (OFS_PARM0));
}
void ArrayGet_vr_ag_fall_ring ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ag_fall_ring (F (OFS_PARM0));
}
void VR_AG_HealthShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_HealthShare (Ent (I (OFS_PARM0)));
}
void VR_AG_Shaky ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_Shaky (Ent (I (OFS_PARM0))).id ();
}
void VR_AG_TugEasy ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_TugEasy (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1))).id ();
}
void VR_AG_TugEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_TugEnd (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AG_TugRagBegin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugRagBegin (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_TugDownBack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugDownBack (Ent (I (OFS_PARM0)));
}
void VR_AG_TugDownBegin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugDownBegin (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_TugShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugShare (Ent (I (OFS_PARM0)));
}
void VR_AG_TugLimits ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_TugLimits (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_TugReadout ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_TugReadout (Ent (I (OFS_PARM0))).id ();
}
void VR_AG_TugLostRule ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_TugLostRule (Str (I (OFS_PARM0))).id ();
}
void VR_AG_TugBreak ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_TugBreak (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2)).id ();
}
void VR_AG_TugGripAt ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_TugGripAt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QSETV (OFS_RETURN, r);
}
void VR_AG_OtherHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_OtherHand (F (OFS_PARM0));
}
void VR_AG_TugWinHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugWinHand (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_TugPull ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugPull (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_TugLetGoOne ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_TugLetGoOne (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_AG_TugPromote ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_TugPromote (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AG_TugJoin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugJoin (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_TugRagFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugRagFrame (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_AG_RagProp ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_RagProp (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AG_TugBegin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugBegin (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_TugFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugFrame (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_GrabBy ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_GrabBy (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AG_DisarmDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_DisarmDamage (Ent (I (OFS_PARM0)));
}
void VR_AG_Striking ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Striking (Ent (I (OFS_PARM0)));
}
void VR_AG_Parried ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Parried (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AG_PlayPrecache ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PlayPrecache ();
	QCPP_DONEG ();
}
void VR_AG_Thrower ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_Thrower (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AG_DisarmTry ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_DisarmTry (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AG_DisarmFeedback ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_DisarmFeedback (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_SegDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SegDist (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_AG_DrawnFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_DrawnFrame (Ent (I (OFS_PARM0)));
}
void VR_AG_WeaponLine ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_WeaponLine (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_SwingSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SwingSpeed (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AG_SwingBefore ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SwingBefore (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AG_HandStrikes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_HandStrikes (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AG_StrikeSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_StrikeSpeed (Ent (I (OFS_PARM0)),
	                                        Ent (I (OFS_PARM1)),
	                                        Ent (I (OFS_PARM2)),
	                                        F (OFS_PARM3),
	                                        F (OFS_PARM4));
}
void VR_AG_HandStrikeSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_HandStrikeSpeed (Ent (I (OFS_PARM0)),
	                                            Ent (I (OFS_PARM1)),
	                                            Ent (I (OFS_PARM2)),
	                                            F (OFS_PARM3),
	                                            F (OFS_PARM4));
}
void VR_AG_StrikeKnock ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_StrikeKnock (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_TugStrike ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugStrike (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_TugDisarm ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_TugDisarm (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
}
void VR_AG_WeaponStruck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_WeaponStruck (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_WeaponStruckQC ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_WeaponStruckQC (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_HeldByHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_HeldByHand (Ent (I (OFS_PARM0)));
}
void VR_AG_HeldSwinging ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_HeldSwinging (Ent (I (OFS_PARM0)));
}
void VR_AG_FallTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_FallTouch (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AG_FallImpact ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_FallImpact (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_AG_FallViolent ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_FallViolent (Ent (I (OFS_PARM0))).id ();
}
void VR_AG_FallLetGo ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_FallLetGo (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AG_FallDrop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_FallDrop (Ent (I (OFS_PARM0)));
}
void VR_AG_FallLanded ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_FallLanded (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_Reachable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Reachable (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_Shunned ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Shunned (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_OwnBack ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_OwnBack (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AG_SeekStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_SeekStart (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_SeekCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SeekCheck (Ent (I (OFS_PARM0)));
}
} // namespace qct
