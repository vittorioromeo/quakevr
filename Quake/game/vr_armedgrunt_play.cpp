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
#include "vr/vr_agpose_shared.h"

namespace
{
namespace g
{
constexpr int vr_ag_fall_ring = 37439;
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int vr_ag_fall_fast = 4129;
constexpr int vr_ag_fall_slow = 4130;
} // namespace fld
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


// vr_armedgrunt_play.qc:104
float VR_AG_HealthShare (Ent g_)
{
	const FnFrame frame (fnum::VR_AG_HealthShare);
	return E (g_)->health / (E (g_)->max_health > 0.0f ? E (g_)->max_health : 30.0f);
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
	if (E (g_)->vr_knockdown != 0.0f)
	{
		if (E (g_)->vr_kd_stagger != 0.0f)
		{
			ternary = qstr::staggering.id ();
			return Str (ternary);
		}
		ternary = qstr::knocked_down.id ();
		return Str (ternary);
	}
	if (G->time < E (g_)->vr_parry_stagger_until)
	{
		return qstr::stunned_by_a_parry;
	}
	if (VR_AG_BadlyHurt (g_))
	{
		return qstr::badly_hurt;
	}
	return qstr::empty;
}

// vr_armedgrunt_play.qc:128
Str VR_AG_TugEasy (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugEasy);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_agrunt_tug)))
	{
		return qstr::grabbed;
	}
	int why = qc::VR_AG_Shaky (g_).id ();
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		return Str (why);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	glm::vec3 to = E (pl)->origin - E (g_)->origin;
	to.z = 0.0f;
	if ((E (g_)->enemy != pl) && (qdot (G->v_forward, qbi::normalize (to)) < 0.0f) &&
	    qc::VR_AG_DisarmResist (g_) <= 1.0f) // (a tough one's grip holds though it does not see you: the tug)
	{
		return qstr::taken_unawares;
	}
	return qstr::empty;
}

// vr_armedgrunt_play.qc:151
void VR_AG_TugEnd (Ent g_, float won, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugEnd);
	int ternary_77504;
	int pl = E (g_)->vr_ag_tug_pl.ofs ();
	if (G->vr_dv_on != 0.0f)
	{
		glm::vec3 v0 = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 40.0f);
		int ternary = won != 0.0f ? qstr::won.id () : qstr::lost.id ();
		if (won != 0.0f)
		{
			ternary_77504 = why.id ();
		}
		else
		{
			int t90 = qc::VR_AG_TugLostRule (why).id ();
			ternary_77504 = bi::sprintf (qstr::s_s, QF (t90), why).id ();
		}
		I (OFS_RETURN) = qc::VR_AG_TugReadout (g_).id ();
		bi::sprintf (qstr::tug_s_s_nl_s, ternary, ternary_77504, F (OFS_RETURN));
		bi::debugdisarmnote (g_, 6.0f, v0, Str (QI (F (OFS_RETURN))));
	}
	float stumble = won != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_won_stumble))
	                            : qk::VR_AG_TUG_RECOVER;
	qc::ragdolltug (g_, Ent (pl), E (g_)->vr_ag_tug_hand, 2.0f, glm::vec3 (0.0f, 0.0f, 0.0f), stumble, F (OFS_PARM6));
	g_.set (&qfields::vr_ag_tug_pl, G->world);
	g_.set (&qfields::vr_ag_tug_two, 0.0f);
	g_.set (&qfields::vr_ag_tug_down, 0.0f);
	// (no blow on its weapon from your hands as the struggle ends: a headbutt's or a shove's push)
	Ent (pl).set (&qfields::vr_ag_knock_at, G->time + 0.5f);
	Ent (pl).set (&qfields::vr_ag_knock_off, G->time + 0.5f);
	G->vr_ag_tug_why = why;
	if (won != 0.0f)
	{
		g_.set (&qfields::vr_ag_tug_wins, E (g_)->vr_ag_tug_wins + 1.0f);
	}
	else
	{
		g_.set (&qfields::vr_ag_tug_losses, E (g_)->vr_ag_tug_losses + 1.0f);
		g_.set (&qfields::vr_ag_tug_cool, G->time + qk::VR_AG_TUG_COOL);
	}
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::tug_s_after_2f_s_s,
	                                     won != 0.0f ? qstr::won_2.id () : qstr::lost_2.id (),
	                                     G->time - E (g_)->vr_ag_tug_since,
	                                     why,
	                                     E (g_)->vr_ag_tug_prog)
	                            .bits ())));
	if ((float)((int)E (pl)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		const SelfScope selfScope {Ent (pl)};
		bi::haptic (E (g_)->vr_ag_tug_hand, 0.0f, won != 0.0f ? 0.150000006f : 0.25f, won != 0.0f ? 120.0f : 60.0f, 1.0f);
	}
}

// vr_armedgrunt_play.qc:195
float VR_AG_TugRagBegin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugRagBegin);
	if ((E (g_)->vr_knockdown || !bi::canragdoll (g_) || !bi::ragdollcanstagger (g_)) || QCPP_ENOT (E (g_)->vr_ag_prop))
	{
		return 0.0f;
	}
	int p = E (g_)->vr_ag_prop.ofs ();
	glm::vec3 way = E (g_)->origin - E (pl)->origin;
	way.z = 0.0f;
	if (qbi::vlen (way) < 1.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		way = G->v_forward * -1.0f;
	}
	way = qbi::normalize (way);
	float cap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hold_max));
	glm::vec3 wasVel = E (g_)->velocity;
	float wasFlags = E (g_)->flags;
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::flags, (float)((int)E (g_)->flags | (int)qk::FL_ONGROUND));
	if (!QI (qc::VR_Knockdown_Start (g_)))
	{
		g_.set (&qfields::velocity, wasVel);
		g_.set (&qfields::flags, wasFlags);
		return 0.0f;
	}
	if (!QI (bi::ragdollstagger (g_, way, 0.0f, 1.0f, 0.0f, cap > 0.0f ? cap + 2.0f : 600.0f, 1.0f)))
	{
		// (its ragdoll made, no stagger: down; the grab takes it: shaky)
		bi::ragdollshovetopple (g_, way, 0.300000012f, 0.0f, 0.0f);
		return 0.0f;
	}
	g_.set (&qfields::vr_kd_stagger, 1.0f);
	g_.set (&qfields::vr_kd_balance, 1.0f);
	g_.set (&qfields::vr_kd_dir, way);
	g_.set (&qfields::nextthink, G->time + 0.0500000007f);
	float strength = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strength);
	float grip = qbi::min_ (6000.0f, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 3.0f);
	// (its weapon hand's limb)
	if (!QI (qc::ragdolltug (g_, pl, h, 0.0f, qc::VR_AG_TugGripAt (g_, Ent (p)), strength, grip)))
	{
		// (up again at once; the grab takes it: staggering)
		qc::ragdolltug (g_, pl, h, 2.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 0.100000001f, F (OFS_PARM6));
		return 0.0f;
	}
	return 1.0f;
}

// vr_armedgrunt_play.qc:245
float VR_AG_TugDownBack (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugDownBack);
	float t0 = 0.5f * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_force));
	return (t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strength))) *
	       qbi::max_ (0.0f, E (g_)->vr_ag_tug_down);
}

// vr_armedgrunt_play.qc:256
float VR_AG_TugDownBegin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugDownBegin);
	if (QCPP_ENOT (E (g_)->vr_ag_prop) || !bi::isragdoll (g_) || (E (g_)->vr_ag_tug_down <= 0.0f))
	{
		return 0.0f;
	}
	float grip = qbi::min_ (6000.0f, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 3.0f);
	glm::vec3 v0 = qc::VR_AG_TugGripAt (g_, E (g_)->vr_ag_prop);
	return qc::ragdolltug (g_, pl, h, 6.0f, v0, qc::VR_AG_TugDownBack (g_), grip);
}

// vr_armedgrunt_play.qc:269
float VR_AG_TugShare (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugShare);
	float ease = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hurt_ease)));
	float t0 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, qc::VR_AG_HealthShare (g_)));
	return (1.0f - (ease * t0)) * qc::VR_AG_DisarmResist (g_);
}

// vr_armedgrunt_play.qc:283
void VR_AG_TugLimits (Ent g_, float ez)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugLimits);
	float ternary;
	float share = qc::VR_AG_TugShare (g_) * ez;
	G->vr_ag_tl_brk = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * share;
	G->vr_ag_tl_need = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse)) * share;
	G->vr_ag_tl_least = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_force)) * share;
	G->vr_ag_tl_hold = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_pull_time)) * ez;
	if (E (g_)->vr_ag_tug_down > 0.0f)
	{
		G->vr_ag_tl_need = G->vr_ag_tl_need * E (g_)->vr_ag_tug_down;
		G->vr_ag_tl_hold = G->vr_ag_tl_hold * E (g_)->vr_ag_tug_down;
	}
	float snap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_snap);
	if (snap > 0.0f)
	{
		ternary = G->vr_ag_tl_brk * snap;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_ag_tl_snap = ternary;
}

// vr_armedgrunt_play.qc:303
Str VR_AG_TugReadout (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugReadout);
	float t0, t1;
	int ternary_77505, ternary_77510, ternary_77512;
	int pl = E (g_)->vr_ag_tug_pl.ofs ();
	float h = E (g_)->vr_ag_tug_hand;
	int hurt = (E (g_)->vr_ag_tug_down <= 0.0f) && E (g_)->vr_kd_stagger ? qstr::empty.id () : qc::VR_AG_Shaky (g_).id ();
	if (QCPP_SEQ (hurt, qstr::empty) && (E (g_)->vr_ag_tug_down <= 0.0f))
	{
		if (G->time < E (g_)->vr_parry_stagger_until)
		{
			ternary_77505 = qstr::stunned_by_a_parry.id ();
		}
		else
		{
			t0 = qc::VR_AG_HealthShare (g_);
			ternary_77505 = t0 <= qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hurt) ? qstr::badly_hurt.id () : qstr::empty.id ();
		}
		hurt = ternary_77505;
	}
	if (QCPP_SEQ (hurt, qstr::empty))
	{
		hurt = qstr::steady.id ();
	}
	float cap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hold_max);
	int ternary_77508 = E (g_)->vr_ag_tug_down > 0.0f ? qstr::it_downed.id () : qstr::empty.id ();
	int ternary_77509 = E (g_)->vr_ag_tug_two != 0.0f ? qstr::both_hands.id () : qstr::empty.id ();
	t0 = G->time - E (g_)->vr_ag_tug_since;
	if (cap > 0.0f)
	{
		t1 = bi::sprintf (qstr::it_wrenches_free_at_1f, cap).bits ();
		ternary_77510 = QI (t1);
	}
	else
	{
		ternary_77510 = qstr::empty.id ();
	}
	int s = bi::sprintf (qstr::tug_s_s_2f_s_s, ternary_77508, ternary_77509, t0, ternary_77510).id ();
	qc::VR_AG_TugLimits (g_,
	                     E (g_)->vr_ag_tug_two != 0.0f
	                         ? qbi::min_ (1.0f,
	                                      qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_two_hand_ease)))
	                         : 1.0f);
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
	s = bi::sprintf (qstr::s_nl_over_0f_n_kept, s, G->vr_ag_tl_least, E (g_)->vr_ag_tug_held, G->vr_ag_tl_hold).id ();
	s = bi::sprintf (qstr::s_nl_impulse_0f_0f_n,
	                 s,
	                 E (g_)->vr_ag_tug_imp,
	                 G->vr_ag_tl_need,
	                 qbi::min_ (1.0f, E (g_)->vr_ag_tug_prog) * 100.0f)
	        .id ();
	float d = pl ? qc::ragdolltug (g_, Ent (pl), h, 7.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) : -1.0f;
	float lg = pl ? qc::ragdolltug (g_, Ent (pl), h, 8.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) : -1.0f;
	float cm = 100.0f / qc::VRMetersToUnits ();
	s = bi::sprintf (qstr::s_nl_hand_1f_let_go, s, d >= 0.0f ? d * cm : -1.0f, lg >= 0.0f ? lg * cm : -1.0f).id ();
	t0 = qc::VR_AG_TugShare (g_);
	t1 = qc::VR_AG_HealthShare (g_) * 100.0f;
	return bi::sprintf (qstr::s_nl_its_grip_x_2f, s, t0, t1, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hurt) * 100.0f, hurt);
}

// vr_armedgrunt_play.qc:338
Str VR_AG_TugLostRule (Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugLostRule);
	if (QCPP_SEQ (why, qstr::let_go))
	{
		return qstr::you_opened_your_hand;
	}
	if (QCPP_SEQ (why, qstr::torn_away))
	{
		return qstr::your_hand_went_past_the_let;
	}
	if (QCPP_SEQ (why, qstr::wrenched_free))
	{
		return qstr::it_held_on_to_vr_agrunt;
	}
	return why;
}

// vr_armedgrunt_play.qc:355
Str VR_AG_TugBreak (Ent g_, float f, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugBreak);
	float ez = G->vr_ag_tug_ease > 0.0f ? G->vr_ag_tug_ease : 1.0f;
	// (both hands on: eased)
	qc::VR_AG_TugLimits (g_, ez);
	float brk = G->vr_ag_tl_brk;
	float need = G->vr_ag_tl_need;
	float least = G->vr_ag_tl_least;
	float hold = G->vr_ag_tl_hold;
	float snap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_snap);
	G->vr_ag_tug_force = f;
	g_.set (&qfields::vr_ag_tug_peak, qbi::max_ (E (g_)->vr_ag_tug_peak, f));
	if (f >= least)
	{
		g_.set (&qfields::vr_ag_tug_held, E (g_)->vr_ag_tug_held + dt);
		g_.set (&qfields::vr_ag_tug_imp, E (g_)->vr_ag_tug_imp + (f * dt));
		// (let up: it gets its grip back)
	}
	else
	{
		g_.set (&qfields::vr_ag_tug_held, qbi::max_ (0.0f, E (g_)->vr_ag_tug_held - (dt * 2.0f)));
		g_.set (&qfields::vr_ag_tug_imp, qbi::max_ (0.0f, E (g_)->vr_ag_tug_imp - ((need * 0.5f) * dt)));
	}
	g_.set (&qfields::vr_ag_tug_prog,
	        qbi::min_ (E (g_)->vr_ag_tug_imp / need, hold > 0.0f ? E (g_)->vr_ag_tug_held / hold : 1.0f));
	if ((snap > 0.0f) && (f >= (brk * snap)))
	{
		return bi::sprintf (qstr::torn_out_of_its_hand_by, f);
	}
	if (E (g_)->vr_ag_tug_held < hold)
	{
		return qstr::empty;
	}
	if (f >= brk)
	{
		return bi::sprintf (qstr::torn_out_of_its_hand_0f, f, E (g_)->vr_ag_tug_held);
	}
	if (E (g_)->vr_ag_tug_imp >= need)
	{
		return bi::sprintf (qstr::pulled_out_of_its_hand_0f, E (g_)->vr_ag_tug_imp, E (g_)->vr_ag_tug_held);
	}
	return qstr::empty;
}

// vr_armedgrunt_play.qc:400
glm::vec3 VR_AG_TugGripAt (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugGripAt);
	float ternary;
	if (E (p)->vr_ag_left != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	glm::vec3 hv = bi::weapondrawnpose (g_, ternary, 36.0f);
	if (hv.x >= 0.0f)
	{
		glm::vec3 at = bi::ragdollpoint (g_, hv.x, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::tug_grip_its_hand_bone_g, hv.x, at, E (p)->origin).bits ())));
		if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			return at;
		}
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
	if (h == qk::cVR_MainHand)
	{
		ternary = qk::cVR_OffHand;
		return ternary;
	}
	ternary = qk::cVR_MainHand;
	return ternary;
}

// vr_armedgrunt_play.qc:423
float VR_AG_TugWinHand (Ent g_, Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugWinHand);
	float h = E (g_)->vr_ag_tug_hand;
	if (!QI (E (g_)->vr_ag_tug_two))
	{
		return h;
	}
	float last = E (g_)->vr_ag_tug_since2 >= E (g_)->vr_ag_tug_since ? qc::VR_AG_OtherHand (h) : h;
	float first = qc::VR_AG_OtherHand (last);
	if (!qc::VR_Hand_Free (pl, last, qk::VR_HANDFREE_LOCKED) && qc::VR_Hand_Free (pl, first, qk::VR_HANDFREE_LOCKED))
	{
		return first;
	}
	return last;
}

// vr_armedgrunt_play.qc:443
float VR_AG_TugPull (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugPull);
	float ternary, ternary_77507, ternary_77508, ternary_77509, ternary_77510;
	float fj = qc::ragdolltug (g_, pl, h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	if (fj < 0.0f)
	{
		return -1.0f;
	}
	float st = qc::ragdolltug (g_, pl, h, 3.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	if (st > 0.0f)
	{
		ternary = st * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_stiffness));
	}
	else
	{
		ternary = 0.0f;
	}
	float fs = ternary;
	G->vr_ag_tug_fjoint = fj;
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
	float m = ternary_77508;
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
	qc::ragdolltug (g_, pl, hh, 4.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	g_.set (&qfields::vr_ag_tug_two, 0.0f);
	float t90 = qc::VR_AG_OtherHand (hh);
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::tug_hand_g_let_go_s, hh, why, t90).bits ())));
}

// vr_armedgrunt_play.qc:470
void VR_AG_TugPromote (Ent g_, Ent pl, Str why)
{
	const FnFrame frame (fnum::VR_AG_TugPromote);
	float h = E (g_)->vr_ag_tug_hand;
	float h2 = qc::VR_AG_OtherHand (h);
	qc::VR_AG_TugLetGoOne (g_, pl, h, why);
	g_.set (&qfields::vr_ag_tug_hand, h2);
	g_.set (&qfields::vr_ag_tug_since, E (g_)->vr_ag_tug_since2);
}

// vr_armedgrunt_play.qc:482
float VR_AG_TugJoin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugJoin);
	int p = E (g_)->vr_ag_prop.ofs ();
	if ((QCPP_ENOT (p) || E (g_)->vr_ag_tug_two) || h == E (g_)->vr_ag_tug_hand)
	{
		return 1.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_tug_second_grab) != 0.0f)
	{
		float h1 = qc::VR_Hand_Free (pl, h, qk::VR_HANDFREE_LOCKED) != 0.0f ? h : E (g_)->vr_ag_tug_hand;
		qc::VR_AG_TugEnd (g_, 1.0f, qstr::torn_free_by_your_other_hand);
		qc::VR_AG_Yank (g_, pl, h1);
		return 1.0f;
	}
	float grip = qbi::min_ (6000.0f, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 3.0f);
	// (a downed one's hold: ragdolltug 6, its arm's pull in N)
	float dn = E (g_)->vr_ag_tug_down > 0.0f;
	float ternary_77507 = dn != 0.0f ? 6.0f : 0.0f;
	glm::vec3 v0 = qc::VR_AG_TugGripAt (g_, Ent (p));
	float ternary_77508 = dn != 0.0f ? qc::VR_AG_TugDownBack (g_) : qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strength);
	if (!QI (qc::ragdolltug (g_, pl, h, ternary_77507, v0, ternary_77508, grip)))
	{
		// (no hold for it: swallowed, as before)
		return 1.0f;
	}
	g_.set (&qfields::vr_ag_tug_two, 1.0f);
	g_.set (&qfields::vr_ag_tug_since2, G->time);
	float t90 = qbi::vlen (
	    ((E (pl)->handpos * float (h != qk::cVR_OffHand)) + (E (pl)->offhandpos * float (h == qk::cVR_OffHand))) -
	    E (p)->origin);
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::tug_hand_g_joins_hand_g, h, E (g_)->vr_ag_tug_hand, t90).bits ())));
	{
		const SelfScope selfScope (pl);
		bi::haptic (h, 0.0f, 0.100000001f, 80.0f, 0.600000024f);
	}
	return 1.0f;
}

// vr_armedgrunt_play.qc:518
float VR_AG_TugRagFrame (Ent g_, Ent p, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugRagFrame);
	float t0;
	int ternary;
	float f = qc::VR_AG_TugPull (g_, pl, h);
	if (((f < 0.0f) && (E (g_)->vr_ag_tug_down > 0.0f)) && !bi::isragdoll (g_) && E (g_)->vr_ag_prop.bits ())
	{
		if (E (g_)->vr_knockdown != 0.0f)
		{
			// (getting up: its weapon in its hand as posed)
			return 0.0f;
		}
		g_.set (&qfields::vr_ag_tug_down, 0.0f);
		g_.set (&qfields::vr_ag_tug_two, 0.0f);
		if (qc::VR_AG_TugRagBegin (g_, pl, h) != 0.0f)
		{
			qc::VR_AG_Log (qstr::tug_it_got_up_the_tug);
			return 1.0f;
		}
		if (E (g_)->vr_knockdown != 0.0f)
		{
			float hk = qc::VR_AG_TugWinHand (g_, pl);
			qc::VR_AG_TugEnd (g_, 1.0f, qstr::it_went_down);
			qc::VR_AG_Yank (g_, pl, hk);
			return 1.0f;
		}
		qc::VR_AG_TugEnd (g_, 0.0f, qstr::it_got_up);
		return 0.0f;
	}
	if (f < 0.0f)
	{
		if (E (g_)->vr_ag_tug_two != 0.0f)
		{
			// (the other hand holds on: the tug goes on with it)
			qc::VR_AG_TugPromote (g_, pl, qstr::its_hold_lost);
			return 1.0f;
		}
		// (the hold lost: the limb left far behind your hand)
		qc::VR_AG_TugEnd (g_, 0.0f, qstr::torn_away);
		return 0.0f;
	}
	float fj = G->vr_ag_tug_fjoint;
	float fs = G->vr_ag_tug_fstretch;
	G->vr_ag_tug_ease = 1.0f;
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		float f2 = qc::VR_AG_TugPull (g_, pl, qc::VR_AG_OtherHand (h));
		if (f2 < 0.0f)
		{
			qc::VR_AG_TugLetGoOne (g_, pl, qc::VR_AG_OtherHand (h), qstr::its_hold_lost);
		}
		else
		{
			f = f + (f2 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_two_hand_mult)));
			G->vr_ag_tug_ease = qbi::min_ (1.0f,
			                               qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_two_hand_ease)));
		}
		G->vr_ag_tug_fjoint = fj;
		G->vr_ag_tug_fstretch = fs;
	}
	// (a downed one's tug: down already)
	if ((E (g_)->vr_knockdown == 1.0f) && !E (g_)->vr_kd_stagger && !E (g_)->vr_ag_tug_down)
	{
		float hd = qc::VR_AG_TugWinHand (g_, pl);
		// (no room to stand: down, it lets go)
		qc::VR_AG_TugEnd (g_, 1.0f, qstr::it_went_down);
		qc::VR_AG_Yank (g_, pl, hd);
		return 1.0f;
	}
	qc::VR_AG_RagProp (g_, p);
	float ts = qc::VR_AGK_TugStretch (g_);
	qc::ragdolltug (g_, pl, h, 9.0f, glm::vec3 (0.0f, 0.0f, 0.0f), ts, F (OFS_PARM6));
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		float t90 = qc::VR_AG_OtherHand (h);
		qc::ragdolltug (g_, pl, t90, 9.0f, glm::vec3 (0.0f, 0.0f, 0.0f), ts, F (OFS_PARM6));
	}
	float dt = qbi::min_ (0.100000001f, G->time - E (g_)->vr_ag_tug_last);
	g_.set (&qfields::vr_ag_tug_last, G->time);
	if (G->vr_ag_tug_test_force > 0.0f)
	{
		f = G->vr_ag_tug_test_force;
	}
	int won = qc::VR_AG_TugBreak (g_, f, dt).id ();
	float ease = G->vr_ag_tug_ease;
	G->vr_ag_tug_ease = 1.0f;
	if (QI (QCPP_SNE (won, qstr::empty)))
	{
		float hw = qc::VR_AG_TugWinHand (g_, pl);
		if (E (g_)->vr_ag_tug_two != 0.0f)
		{
			t0 = bi::strcat (Str (won), qstr::both_hands).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = won;
		}
		qc::VR_AG_TugEnd (g_, 1.0f, Str (ternary));
		qc::VR_AG_Yank (g_, pl, hw);
		return 1.0f;
	}
	t0 = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force));
	float brk = (t0 * qc::VR_AG_TugShare (g_)) * ease;
	qc::ragdolltug (g_, pl, h, 10.0f, glm::vec3 (0.0f, 0.0f, 0.0f), qbi::min_ (2.0f, f / brk), F (OFS_PARM6));
	float cap = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_hold_max);
	if ((cap > 0.0f) && ((G->time - E (g_)->vr_ag_tug_since) >= cap))
	{
		qc::VR_AG_TugEnd (g_, 0.0f, qstr::wrenched_free);
		return 1.0f;
	}
	if (G->time >= E (g_)->vr_ag_tug_buzz)
	{
		g_.set (&qfields::vr_ag_tug_buzz, G->time + 0.100000001f);
		// (its arm's pull back felt too)
		float gain = qbi::min_ (1.0f, qbi::max_ (qbi::max_ (f, G->vr_ag_tug_fjoint) / brk, E (g_)->vr_ag_tug_prog));
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f)
		{
			int ternary_77518 = E (g_)->vr_ag_tug_down > 0.0f ? qstr::downed.id () : qstr::empty.id ();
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
		const SelfScope selfScope (pl);
		bi::haptic (h, 0.0f, 0.100000001f, 40.0f + (140.0f * gain), 0.25f + (0.75f * gain));
		if (qbi::random () < (0.300000012f + (0.5f * gain)))
		{
			bi::handimpact (h,
			                0.5f + (2.0f * gain),
			                qbi::normalize ((E (g_)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) -
			                                ((E (pl)->handpos * float (h != qk::cVR_OffHand)) +
			                                 (E (pl)->offhandpos * float (h == qk::cVR_OffHand)))));
		}
	}
	return 1.0f;
}

// vr_armedgrunt_play.qc:642
void VR_AG_RagProp (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RagProp);
	if (!p)
	{
		return;
	}
	float t0 = bi::isragdoll (g_);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AG_DrawnFrame (p);
	}
	if (t0 && F (OFS_RETURN))
	{
		glm::vec3 hv = bi::weapondrawnpose (g_, E (p)->vr_ag_left != 0.0f ? 1.0f : 0.0f, 36.0f);
		float hb = hv.x;
		p.set (&qfields::vr_ag_rb,
		       hb >= 0.0f ? hb + 1.0f
		                  : (E (p)->vr_ag_rb != 0.0f ? E (p)->vr_ag_rb : bi::ragdollbone (g_, E (p)->origin) + 1.0f));
		glm::vec3 da = qc::VR_AxeStick_Angles (G->vr_ag_df_fw, G->vr_ag_df_up);
		p.set (&qfields::v_angle, da);
		p.set (&qfields::angles, da);
		QSETF (p, fld::angles, 666897, 0.0f - da.x);
		bi::setorigin (p, G->vr_ag_df_o);
		// (taken again from here if it is ever not drawn)
		p.set (&qfields::vr_ag_rbo, glm::vec3 (0.0f, 0.0f, 0.0f));
		p.set (&qfields::vr_ag_rbf, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	if (!E (p)->vr_ag_rb || qveq (E (p)->vr_ag_rbf, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		float b = E (p)->vr_ag_rb != 0.0f ? E (p)->vr_ag_rb - 1.0f : bi::ragdollbone (g_, E (p)->origin);
		if (b < 0.0f)
		{
			// (not a ragdoll: it stays)
			return;
		}
		glm::vec3 fw0 = qvne (E (p)->vr_ag_pfw, glm::vec3 (0.0f, 0.0f, 0.0f))
		                    ? E (p)->vr_ag_pfw
		                    : glm::vec3 (1.0f, 0.0f, 0.0f);
		glm::vec3 up0 = qvne (E (p)->vr_ag_pup, glm::vec3 (0.0f, 0.0f, 0.0f))
		                    ? E (p)->vr_ag_pup
		                    : glm::vec3 (0.0f, 0.0f, 1.0f);
		p.set (&qfields::vr_ag_rb, b + 1.0f);
		p.set (&qfields::vr_ag_rbo, bi::ragdollpoint (g_, b, E (p)->origin, 0.0f));
		p.set (&qfields::vr_ag_rbf, bi::ragdollpoint (g_, b, E (p)->origin + (fw0 * 16.0f), 0.0f));
		p.set (&qfields::vr_ag_rbu, bi::ragdollpoint (g_, b, E (p)->origin + (up0 * 16.0f), 0.0f));
	}
	float bone = E (p)->vr_ag_rb - 1.0f;
	glm::vec3 o = bi::ragdollpoint (g_, bone, E (p)->vr_ag_rbo, 1.0f);
	glm::vec3 fw = qbi::normalize (bi::ragdollpoint (g_, bone, E (p)->vr_ag_rbf, 1.0f) - o);
	glm::vec3 up = qbi::normalize (bi::ragdollpoint (g_, bone, E (p)->vr_ag_rbu, 1.0f) - o);
	up = qbi::normalize (up - (fw * qdot (up, fw)));
	if (qveq (fw, glm::vec3 (0.0f, 0.0f, 0.0f)) || qveq (up, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	glm::vec3 a = qc::VR_AxeStick_Angles (fw, up);
	p.set (&qfields::v_angle, a);
	p.set (&qfields::angles, a);
	QSETF (p, fld::angles, 667015, 0.0f - a.x);
	bi::setorigin (p, o);
}

// vr_armedgrunt_play.qc:697
float VR_AG_TugBegin (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugBegin);
	float ternary;
	int t0;
	if (E (g_)->vr_ag_tug_pl)
	{
		if (E (g_)->vr_ag_tug_pl == pl)
		{
			// (your other hand: it joins)
			return qc::VR_AG_TugJoin (g_, pl, h);
		}
		// (one at a time)
		return 1.0f;
	}
	int why = qc::VR_AG_TugEasy (g_, pl).id ();
	float eased = 0.0f;
	bool t1 = QCPP_SEQ (why, qstr::knocked_down);
	if ((QCPP_SEQ (why, qstr::staggering) || t1) && (qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale) > 0.0f))
	{
		eased = qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale));
		why = qstr::empty.id ();
	}
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		G->vr_ag_tug_why = game::Str (why);
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::grabbed_at_once_s, why).bits ())));
		return 0.0f;
	}
	if (G->time < E (g_)->vr_ag_tug_cool)
	{
		// (it just shook you off)
		return 1.0f;
	}
	g_.set (&qfields::vr_ag_tug_two, 0.0f);
	g_.set (&qfields::vr_ag_tug_down, eased);
	{
		const SelfScope selfScope (g_);
		if (E (G->self)->enemy != pl)
		{
			game::self ().set (&qfields::enemy, pl);
			qc::FoundTarget (game::self ());
		}
		game::self ().set (&qfields::vr_ag_act, 0.0f);
	}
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
		g_.set (&qfields::vr_ag_tug_down, 0.0f);
		G->vr_ag_tug_why = game::Str (
		    E (g_)->vr_knockdown != 0.0f ? qstr::knocked_down.id () : qstr::no_tug_no_ragdoll_or_no.id ());
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::grabbed_at_once_s, G->vr_ag_tug_why).bits ())));
		return 0.0f;
	}
	g_.set (&qfields::vr_ag_tug_pl, pl);
	g_.set (&qfields::vr_ag_tug_hand, h);
	g_.set (&qfields::vr_ag_tug_since, G->time);
	g_.set (&qfields::vr_ag_tug_last, G->time);
	g_.set (&qfields::vr_ag_tug_prog, 0.0f);
	g_.set (&qfields::vr_ag_tug_imp, 0.0f);
	g_.set (&qfields::vr_ag_tug_held, 0.0f);
	g_.set (&qfields::vr_ag_tug_peak, 0.0f);
	g_.set (&qfields::vr_ag_tug_buzz, G->time);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// (its monster's own pain: vr_armedmon.qc)
	qc::sound (g_, qk::CHAN_VOICE, G->vr_am_pain2, 1.0f, qk::ATTN_NORM);
	if (eased != 0.0f)
	{
		t0 = QI (qc::VR_AG_Shaky (g_).bits ());
		float t90 = qc::VR_AG_TugDownBack (g_);
		qc::VR_AG_Log (
		    Str (QI (bi::sprintf (qstr::tug_on_it_s_begun_by, t0, E (pl)->netname.bits (), h, t90, eased).bits ())));
		return 1.0f;
	}
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force));
	float t91 = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::tug_begun_by_s_hand_g, E (pl)->netname.bits (), h, t0, t91).bits ())));
	return 1.0f;
}

// vr_armedgrunt_play.qc:772
float VR_AG_TugFrame (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugFrame);
	float t9 = F (87262); // (read before written on a path: the VM's slot)
	int pl = E (g_)->vr_ag_tug_pl.ofs ();
	if (!pl)
	{
		return 0.0f;
	}
	if (E (g_)->vr_ag_tug_two != 0.0f)
	{
		float h2 = qc::VR_AG_OtherHand (E (g_)->vr_ag_tug_hand);
		if (!qc::VRIsHandEmpty (Ent (pl), h2) ||
		    (((E (pl)->mainhand_lastreleasetime * (h2 != 0.0f)) + (E (pl)->offhand_lastreleasetime * (h2 == 0.0f))) >
		     E (g_)->vr_ag_tug_since2))
		{
			qc::VR_AG_TugLetGoOne (g_, Ent (pl), h2, qstr::let_go);
		}
	}
	float h = E (g_)->vr_ag_tug_hand;
	float t0 = E (pl)->health <= 0.0f || !qc::VRIsHandEmpty (Ent (pl), h);
	if (!QI (t0))
	{
		float t11 = (E (pl)->mainhand_lastreleasetime * (h != qk::cVR_OffHand)) +
		            (E (pl)->offhand_lastreleasetime * (h == qk::cVR_OffHand));
		t9 = t11 > E (g_)->vr_ag_tug_since;
	}
	if (t0 || t9)
	{
		if ((E (pl)->health > 0.0f) && E (g_)->vr_ag_tug_two)
		{
			qc::VR_AG_TugPromote (g_, Ent (pl), qstr::let_go);
			h = E (g_)->vr_ag_tug_hand;
		}
		else
		{
			qc::VR_AG_TugEnd (g_, 0.0f, qstr::let_go);
			return 0.0f;
		}
	}
	if (qc::VR_AG_TugStrike (g_, p) != 0.0f)
	{
		return 1.0f;
	}
	if (VR_AG_BadlyHurt (g_))
	{
		float hh = qc::VR_AG_TugWinHand (g_, Ent (pl));
		qc::VR_AG_TugEnd (g_, 1.0f, qstr::badly_hurt);
		qc::VR_AG_Yank (g_, Ent (pl), hh);
		return 1.0f;
	}
	return qc::VR_AG_TugRagFrame (g_, p, Ent (pl), h);
}

// vr_armedgrunt_play.qc:821
void VR_AG_GrabBy (Ent g_, Ent pl, float h)
{
	const FnFrame frame (fnum::VR_AG_GrabBy);
	if (qc::VR_AG_TugBegin (g_, pl, h) != 0.0f)
	{
		return;
	}
	qc::VR_AG_Yank (g_, pl, h);
}

// vr_armedgrunt_play.qc:831
float VR_AG_DisarmDamage (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DisarmDamage);
	float ternary;
	float need = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_damage);
	const float resist = qc::VR_AG_DisarmResist (g_);
	need = need * (resist * resist);
	if (QCPP_SNE (qc::VR_AG_Shaky (g_), qstr::empty))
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
	return (E (e)->vr_ag_act != 0.0f) || (E (e)->vr_ag_swing_at > 0.0f && (G->time - E (e)->vr_ag_swing_at) < 0.600000024f);
}

// vr_armedgrunt_play.qc:845
void VR_AG_Parried (Ent attacker, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Parried);
	if (E (attacker)->vr_ag != 0.0f)
	{
		G->vr_ag_parried_n = G->vr_ag_parried_n + 1.0f;
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::its_blow_parried_s,
		                 E (attacker)->vr_ag_prop ? E (E (attacker)->vr_ag_prop)->netname.id () : qstr::its_fist.id ())
		        .bits ())));
	}
	float t0 = !E (attacker)->vr_ag || QCPP_ENOT (E (attacker)->vr_ag_prop) || (E (attacker)->health <= 0.0f);
	int t1 = QI (E (attacker)->vr_eshove_striking);
	if (t0 || QF (t1) || !qc::VR_AG_Striking (attacker))
	{
		// (its weapon's swing only: not its shove)
		return;
	}
	t1 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_parry_disarm));
	t0 = QF (t1) * (G->vr_parry_welltimed != 0.0f ? 1.5f : 1.0f);
	float chance = (t0 * qc::VR_Parry_TimingShare ()) / qc::VR_AG_DisarmResist (attacker);
	if (qc::VR_AG_DisarmResist (attacker) > 1.0f)
	{
		// (ogrepress, his words 2026-12-24: an armed ogre lost it after "just one or two parries". A tough one's grip is
		// worn loose: the first parry a small share of that chance, each one more as much again (the wrong way: its share only). 4 to 5 good ones.)
		attacker.set (&qfields::vr_ag_parries, E (attacker)->vr_ag_parries + qc::VR_Parry_TimingShare ());
		chance = chance * qvr::vr_agrunt_parry_wear.value * E (attacker)->vr_ag_parries;
	}
	if (qbi::random () < chance)
	{
		attacker.set (&qfields::vr_ag_parries, 0.0f);
		t0 = E (attacker)->vr_ag_act_hand == 1.0f;
		if (!QI (t0))
		{
			t1 = QI ((E (attacker)->vr_ag_act_hand == 2.0f) && (qbi::random () < 0.5f));
		}
		float left = t0 || QF (t1);
		t0 = E (attacker)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (attacker)->vr_ag_tug_pl));
		}
		if (t0 && QF (t1) && (left != E (E (attacker)->vr_ag_prop)->vr_ag_left))
		{
			qc::VR_AG_Swap (attacker);
		}
		qc::VR_AG_DisarmBy (attacker, targ, E (attacker)->origin - E (targ)->origin, 120.0f, qstr::its_blow_parried);
	}
}

// vr_armedgrunt_play.qc:874
void VR_AG_PlayPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PlayPrecache);
	// (its headbutt)
	bi::precache_sound (qstr::zombie_z_hit_wav);
	float i = 1.0f;
	while (frame.turn () && (i <= 4.0f))
	{
		bi::precache_sound (bi::sprintf (qstr::vr_phys_metal_h_g_wav, i));
		bi::precache_sound (bi::sprintf (qstr::vr_phys_metal_m_g_wav, i));
		bi::precache_sound (bi::sprintf (qstr::vr_phys_wood_h_g_wav, i));
		i = i + 1.0f;
	}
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
	G->vr_ag_last_try_by = by;
	// (lying: the blow's knock on its body is no fall's impact, VR_AG_FallImpact)
	g_.set (&qfields::vr_ag_struck_at, G->time);
	if (QCPP_ENOT (by) || (by == g_) || (E (g_)->health <= 0.0f))
	{
		return;
	}
	G->vr_ag_tries = G->vr_ag_tries + 1.0f;
	qc::VR_Provoke (g_, by);
	float stagger = qbi::min_ (3.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_stagger)));
	if ((outcome == qk::VR_AG_TRY_DISARMED) && (stagger > 0.0f))
	{
		G->vr_parry_noragdoll = 1.0f;
		qc::VR_Parry_InterruptFor (g_, by, stagger);
		G->vr_parry_noragdoll = 0.0f;
	}
}

// vr_armedgrunt_play.qc:920
void VR_AG_DisarmFeedback (Ent g_, float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DisarmFeedback);
	if ((wid < 0.0f) || (wid == WID_FIST))
	{
		return;
	}
	int kind = qc::VR_AG_Class (wid) != VR_AG_CLASS_MELEE
	               ? qstr::metal_h.id ()
	               : (wid == WID_MJOLNIR ? qstr::wood_h.id () : qstr::metal_m.id ());
	G->vr_ag_feedback = game::Str (
	    bi::sprintf (qstr::vr_phys_s_g_wav, kind, 1.0f + qbi::min_ (3.0f, qbi::floor (qbi::random () * 4.0f))).id ());
	qc::sound (g_, qk::CHAN_AUTO, G->vr_ag_feedback, 1.0f, qk::ATTN_NORM);
	G->vr_ag_feedbacks = G->vr_ag_feedbacks + 1.0f;
	if (G->time >= E (g_)->vr_ag_snd_at)
	{
		g_.set (&qfields::vr_ag_snd_at, G->time + 0.600000024f);
		qc::sound (g_, qk::CHAN_VOICE, qc::VR_AM_Pain (g_), 1.0f, qk::ATTN_NORM);
	}
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::disarm_feedback_s, G->vr_ag_feedback).bits ())));
}

// vr_armedgrunt_play.qc:942
float VR_AG_SegDist (glm::vec3 a0, glm::vec3 a1, glm::vec3 b0, glm::vec3 b1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SegDist);
	glm::vec3 d1 = a1 - a0;
	glm::vec3 d2 = b1 - b0;
	glm::vec3 r = a0 - b0;
	float a = qdot (d1, d1);
	float e = qdot (d2, d2);
	float f = qdot (d2, r);
	float s = 0.0f;
	float t = 0.0f;
	G->vr_ag_seg_s = 0.0f;
	G->vr_ag_seg_t = 0.0f;
	if ((a <= 0.00100000005f) && (e <= 0.00100000005f))
	{
		return qbi::vlen (r);
	}
	if (a <= 0.00100000005f)
	{
		t = qbi::min_ (1.0f, qbi::max_ (0.0f, f / e));
	}
	else
	{
		float c = qdot (d1, r);
		if (e <= 0.00100000005f)
		{
			s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
		}
		else
		{
			float b = qdot (d1, d2);
			float den = (a * e) - (b * b);
			s = den != 0.0f ? qbi::min_ (1.0f, qbi::max_ (0.0f, ((b * f) - (c * e)) / den)) : 0.0f;
			t = ((b * s) + f) / e;
			if (t < 0.0f)
			{
				t = 0.0f;
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (0.0f - c) / a));
			}
			else if (t > 1.0f)
			{
				t = 1.0f;
				s = qbi::min_ (1.0f, qbi::max_ (0.0f, (b - c) / a));
			}
		}
	}
	G->vr_ag_seg_s = s;
	G->vr_ag_seg_t = t;
	return qbi::vlen ((a0 + (d1 * s)) - (b0 + (d2 * t)));
}

// vr_armedgrunt_play.qc:1000
float VR_AG_DrawnFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DrawnFrame);
	// (its origin, forward and up into vr_ag_df_o, _fw, _up)
	if (bi::agdrawnframe (p) != 0.0f)
	{
		return 1.0f;
	}
	bi::makevectors (E (p)->v_angle);
	G->vr_ag_df_o = E (p)->origin;
	G->vr_ag_df_fw = G->v_forward;
	G->vr_ag_df_up = G->v_up;
	return 0.0f;
}

// vr_armedgrunt_play.qc:1030
void VR_AG_WeaponLine (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponLine);
	glm::vec3 v0;
	if (E (p)->vr_ag_wl_frame == (G->framecount + 1.0f))
	{
		G->vr_ag_wa = E (p)->vr_ag_wl_a;
		G->vr_ag_wb = E (p)->vr_ag_wl_b;
		G->vr_ag_wr = E (p)->vr_ag_wl_r;
		G->vr_ag_df_o = E (p)->vr_ag_wl_o;
		G->vr_ag_df_fw = E (p)->vr_ag_wl_fw;
		G->vr_ag_df_up = E (p)->vr_ag_wl_up;
		G->vr_ag_wx_back = E (p)->vr_ag_wl_xb;
		G->vr_ag_wx_front = E (p)->vr_ag_wl_xf;
		return;
	}
	float drawn = qc::VR_AG_DrawnFrame (p);
	glm::vec3 f = G->vr_ag_df_fw;
	glm::vec3 u = G->vr_ag_df_up;
	// (forward x up: its right)
	float t0 = (f.y * u.z) - (f.z * u.y);
	float t15 = (f.z * u.x) - (f.x * u.z);
	v0.x = t0;
	v0.y = t15;
	v0.z = (f.x * u.y) - (f.y * u.x);
	glm::vec3 rt = v0;
	// (its ends into vr_ag_wx_back, _front)
	glm::vec3 size = bi::agweaponextent (p);
	if (size.y > 1.0f)
	{
		glm::vec3 lo = G->vr_ag_wx_back;
		glm::vec3 hi = G->vr_ag_wx_front;
		G->vr_ag_wa = ((G->vr_ag_df_o + (G->vr_ag_df_fw * lo.x)) - (rt * lo.y)) + (G->vr_ag_df_up * lo.z);
		G->vr_ag_wb = ((G->vr_ag_df_o + (G->vr_ag_df_fw * hi.x)) - (rt * hi.y)) + (G->vr_ag_df_up * hi.z);
		G->vr_ag_wr = qbi::max_ (0.5f, size.x);
		if (drawn != 0.0f)
		{
			p.set (&qfields::vr_ag_wl_frame, G->framecount + 1.0f);
			p.set (&qfields::vr_ag_wl_a, G->vr_ag_wa);
			p.set (&qfields::vr_ag_wl_b, G->vr_ag_wb);
			p.set (&qfields::vr_ag_wl_r, G->vr_ag_wr);
			p.set (&qfields::vr_ag_wl_o, G->vr_ag_df_o);
			p.set (&qfields::vr_ag_wl_fw, G->vr_ag_df_fw);
			p.set (&qfields::vr_ag_wl_up, G->vr_ag_df_up);
			p.set (&qfields::vr_ag_wl_xb, lo);
			p.set (&qfields::vr_ag_wl_xf, hi);
		}
		return;
	}
	bi::makevectors (E (p)->v_angle);
	glm::vec3 m = qc::weaponmuzzle (p);
	if (qbi::vlen (m - E (p)->origin) < 8.0f || qbi::vlen (m - E (p)->origin) > 80.0f)
	{
		m = E (p)->origin + (G->v_forward * 24.0f);
	}
	G->vr_ag_wa = E (p)->origin - (qbi::normalize (m - E (p)->origin) * 8.0f);
	G->vr_ag_wb = m;
	// (vr_armedgrunt_shot.qc VR_AGS_W_RADIUS)
	G->vr_ag_wr = 3.0f;
}

// vr_armedgrunt_play.qc:1083
float VR_AG_SwingSpeed (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SwingSpeed);
	int b;
	{
		const SelfScope selfScope (pl);
		b = qc::VR_Blow (game::self (), h).ofs ();
	}
	// (its clock: the player's, a frame or so ahead)
	if (E (b)->mh_thing == qk::VR_MTHING_NONE || qbi::fabs (G->time - E (b)->mh_time) > 0.200000003f)
	{
		return 0.0f;
	}
	return E (b)->mh_fast;
}

// vr_armedgrunt_play.qc:1097
float VR_AG_SwingBefore (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SwingBefore);
	int b;
	{
		const SelfScope selfScope (pl);
		b = qc::VR_Blow (game::self (), h).ofs ();
	}
	if (E (b)->mh_thing == qk::VR_MTHING_NONE || qbi::fabs (G->time - E (b)->mh_time) > 0.200000003f)
	{
		return 0.0f;
	}
	return qbi::max_ (qbi::vlen (E (b)->mh_vfar_last), qbi::vlen (E (b)->mh_vgrip_last));
}

// vr_armedgrunt_play.qc:1113
float VR_AG_HandStrikes (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HandStrikes);
	return !qc::VRIsHandEmpty (pl, h) ||
	       ((!(!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
	           ((!(!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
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
	if (h == qk::VR_HAND_FIELD)
	{
		ternary = E (pl)->vr_ag_knock_at;
	}
	else
	{
		ternary = E (pl)->vr_ag_knock_off;
	}
	last = ternary;
	if ((G->time - last) < 0.300000012f)
	{
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_blow_on_its_weapon_this, G->time - last).bits ())));
		return 0.0f;
	}
	// (the blow's way: against you, units per second)
	hv = qc::VRGetEntHandVelU (pl, h);
	sp = qc::VR_AG_SwingSpeed (pl, h);
	t1 = G->frametime > 0.0f;
	t0 = (E (p)->vr_ag_was_n >= 1.0f) && t1;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (p)->origin - E (p)->vr_ag_was_o1) < 32.0f;
	}
	if (t0 && t1)
	{
		wv = (E (p)->origin - E (p)->vr_ag_was_o1) * (1.0f / G->frametime);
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
		sp = qbi::min_ (sp, rel);
	}
need:
	const float resist = qc::VR_AG_DisarmResist (g_);
	need = (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_swing) * scale) * resist;
	deliberate = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_deliberate);
	// A direct limb grab can keep its stagger until the body loses its footing.
	// Use the downed disarm threshold while held, including during that transition.
	if (E (g_)->vr_knockdown == 1.0f && (!E (g_)->vr_kd_stagger || qc::VR_Knockdown_Held (g_)))
	{
		if (deliberate != 0.0f)
		{
			t0 = qbi::max_ (qk::VR_AG_DOWN_SWING, qbi::cvar_hget (G->cvarh_vr_agrunt_down_swing));
			ternary_77517 = t0;
		}
		else
		{
			ternary_77517 = qk::VR_AG_DOWN_SWING;
		}
		need = qbi::min_ (need, ternary_77517 * resist);
	}
	if (sp < need)
	{
		t0 = sp > (need * 0.5f);
		if (!QI (t0))
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f;
		}
		if (t0 || t1)
		{
			t0 = qbi::vlen (hv);
			t0 = t0 / qc::VRMetersToUnits ();
			qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_blow_of_1f_m_s, sp, t0, need).bits ())));
		}
		return 0.0f;
	}
	if (deliberate != 0.0f && !foot.on) // (kickmelee: a kick is always one: no open hand, no jolt)
	{
		no = qstr::empty.id ();
		t0 = qc::VR_AG_HandStrikes (pl, h);
		if (!QI (t0))
		{
			no = qstr::an_open_hand.id ();
		}
		else
		{
			if (qc::VR_AG_SwingBefore (pl, h) < (need * 0.5f))
			{
				F (OFS_RETURN) = qc::VR_AG_SwingBefore (pl, h);
				no = bi::sprintf (qstr::a_jolt_1f_m_s_the, F (OFS_RETURN)).id ();
			}
		}
		if (QI (QCPP_SNE (no, qstr::empty)))
		{
			qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_blow_of_1f_m_s_2, sp, no).bits ())));
			return 0.0f;
		}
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
	if (qc::VR_AG_StrikeMeets (g_, p, pl, h) < 0.0f)
	{
		return 0.0f;
	}
	qc::VR_AG_WeaponLine (p);
	return qc::VR_AG_StrikeSpeed (g_, p, pl, h, scale);
}

// vr_armedgrunt_play.qc:1200
void VR_AG_StrikeKnock (Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StrikeKnock);
	if (h == qk::cVR_MainHand)
	{
		pl.set (&qfields::vr_ag_knock_at, G->time);
	}
	else
	{
		pl.set (&qfields::vr_ag_knock_off, G->time);
	}
	const SelfScope selfScope (pl);
	qc::VR_Haptic_KnockOut (h);
}

// vr_armedgrunt_play.qc:1211
float VR_AG_TugStrike (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugStrike);
	int pl = E (g_)->vr_ag_tug_pl.ofs ();
	if (!qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strike) || (E (g_)->vr_ag_prop != p) || E (g_)->vr_ag_tug_two ||
	    !(float)((int)E (pl)->flags & (int)qk::FL_CLIENT))
	{
		return 0.0f;
	}
	float h = E (g_)->vr_ag_tug_hand;
	float oh = qc::VR_AG_OtherHand (h);
	qc::VR_AG_WeaponLine (p);
	F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strike_swing));
	float sp = qc::VR_AG_HandStrikeSpeed (g_, p, Ent (pl), oh, F (OFS_RETURN));
	if (sp <= 0.0f)
	{
		return 0.0f;
	}
	qc::VR_AG_StrikeKnock (Ent (pl), oh);
	bi::sprintf (qstr::struck_free_by_your_other_fist, sp);
	qc::VR_AG_TugEnd (g_, 1.0f, Str (QI (F (OFS_RETURN))));
	// (its sound: VR_AG_DisarmFeedback)
	qc::VR_AG_Yank (g_, Ent (pl), h);
	return 1.0f;
}

// vr_armedgrunt_play.qc:1234
float VR_AG_TugDisarm (Ent g_, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TugDisarm);
	int pl = E (g_)->vr_ag_tug_pl.ofs ();
	if (QCPP_ENOT (pl) || !qbi::cvar_hget (G->cvarh_vr_agrunt_tug_strike))
	{
		return 0.0f;
	}
	// (both holding: the last placed)
	float h = qc::VR_AG_TugWinHand (g_, Ent (pl));
	bi::sprintf (qstr::s_into_your_holding_hand, why);
	qc::VR_AG_TugEnd (g_, 1.0f, Str (QI (F (OFS_RETURN))));
	qc::VR_AG_Yank (g_, Ent (pl), h);
	return 1.0f;
}

// vr_armedgrunt_play.qc:1250
float VR_AG_WeaponStruck (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponStruck);
	float r = bi::agstruck (g_, p);
	if (r >= 0.0f)
	{
		return r;
	}
	return qc::VR_AG_WeaponStruckQC (g_, p);
}

// vr_armedgrunt_play.qc:1261
float VR_AG_WeaponStruckQC (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponStruckQC);
	G->vr_ags_quiet = G->world;
	// (shot out of its hand: vr_armedgrunt_shot.qc)
	if (qc::VR_AGS_Frame (g_, p) != 0.0f)
	{
		return 1.0f;
	}
	if (E (g_)->vr_ag_tug_pl)
	{
		// (the other fist's strike: vr_agrunt_tug_strike)
		return qc::VR_AG_TugStrike (g_, p);
	}
	// (a deliberate strike on its weapon or hand, else the parry: vr_armedgrunt_parry.qc)
	if (qc::VR_AG_StrikeFrame (g_, p) != 0.0f)
	{
		return 1.0f;
	}
	if (!qbi::cvar_hget (G->cvarh_vr_agrunt_disarm) || QCPP_ENOT (E (g_)->vr_ag_prop))
	{
		return 0.0f;
	}
	float share = qbi::cvar_hget (G->cvarh_vr_qc_scan_share);
	float quiet = (G->vr_ags_quiet == p) && qveq (G->vr_ags_quiet_at, E (p)->origin);
	// if(quiet && share)
	if (quiet && (share != 0.0f))
	{
		return 0.0f;
	}
	// float none = findradiusmoving(p.origin, 48 + VR_AG_LINE_REACH, 99) == world;
	float none = !RadiusList::moving (E (p)->origin, 240.0f, 99.0f).next ();
	if (none != 0.0f)
	{
		return 0.0f;
	}
	qc::VR_AG_WeaponLine (p);
	glm::vec3 mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
	RadiusList inRange = RadiusList::moving (mid, 48.0f, 99.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		// !(e.flags & (FL_CLIENT | FL_MONSTER)) && time - e.vr_ag_knock_at > 0.5 && vlen(e.velocity) >= 100 &&
		if ((QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) || E (e)->vr_gib ||
		     (float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE)) &&
		    (e != p.ofs ()) && !(float)((int)E (e)->flags & (int)40.0f) && ((G->time - E (e)->vr_ag_knock_at) > 0.5f) &&
		    (qbi::vlen (E (e)->velocity) >= 100.0f) && (qdot (E (e)->velocity, mid - E (e)->origin) > 0.0f))
		{
			float reach = 5.0f + qbi::min_ (12.0f, qbi::max_ (4.0f, qbi::max_ (E (e)->maxs.x, E (e)->maxs.z)));
			if (qc::VR_AG_SegDist (E (e)->origin - (E (e)->velocity * G->frametime), E (e)->origin, G->vr_ag_wa, G->vr_ag_wb) <=
			    reach)
			{
				float t0 = qc::VR_Thrown_Mass (Ent (e));
				t0 = t0 * qbi::vlen (E (e)->velocity);
				float mom = t0 / qc::VRMetersToUnits ();
				Ent (e).set (&qfields::vr_ag_knock_at, G->time);
				if (mom >= (qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw) * qc::VR_AG_DisarmResist (g_)))
				{
					I (OFS_RETURN) = qc::VR_AG_Thrower (Ent (e)).ofs ();
					t0 = F (OFS_RETURN);
					bi::sprintf (qstr::a_s_thrown_at_its_weapon, E (e)->classname.bits (), mom);
					qc::VR_AG_DisarmBy (g_, Ent (QI (t0)), E (e)->velocity, 120.0f, Str (QI (F (OFS_RETURN))));
					return 1.0f;
				}
				float t90 = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_throw);
				qc::VR_AG_Log (Str (
				    QI (bi::sprintf (qstr::a_s_thrown_at_its_weapon_2, E (e)->classname.bits (), mom, t90).bits ())));
				qc::VR_AG_DisarmTry (g_, qc::VR_AG_Thrower (Ent (e)), qk::VR_AG_TRY_HELD);
			}
		}
		e = inRange.next ();
	}
	return 0.0f;
}

// vr_armedgrunt_play.qc:1333
float VR_AG_HeldByHand (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HeldByHand);
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && pl)
	{
		if (qc::VR_Carry_Held (Ent (pl), qk::cVR_OffHand) == g_ || qc::VR_Carry_Held (Ent (pl), qk::cVR_MainHand) == g_)
		{
			return 1.0f;
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	return 0.0f;
}

// vr_armedgrunt_play.qc:1350
float VR_AG_HeldSwinging (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HeldSwinging);
	float ternary;
	float fast = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_ragimpact_drag_speed));
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (pl != G->world.ofs ()))
	{
		float h = 0.0f;
		while (frame.turn () && (h < 2.0f))
		{
			if (h != 0.0f)
			{
				ternary = qk::cVR_MainHand;
			}
			else
			{
				ternary = qk::cVR_OffHand;
			}
			float hand = ternary;
			if (qc::VR_Carry_Held (Ent (pl), hand) == g_)
			{
				G->vr_ag_hold_at = (E (pl)->handpos * float (hand != qk::cVR_OffHand)) +
				                   (E (pl)->offhandpos * float (hand == qk::cVR_OffHand));
				if (qbi::vlen ((E (pl)->handvel * float (hand != qk::cVR_OffHand)) +
				               (E (pl)->offhandvel * float (hand == qk::cVR_OffHand))) >= fast)
				{
					return 1.0f;
				}
			}
			h = h + 1.0f;
		}
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	return 0.0f;
}

// vr_armedgrunt_play.qc:1374
void VR_AG_FallTouch (Ent m, float xSpeed, glm::vec3 xInto)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallTouch);
	if ((G->time - E (m)->vr_ag_fall_into_at) >=
	    qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_window)))
	{
		m.set (&qfields::vr_ag_fall_into_was, E (m)->vr_ag_fall_into);
		m.set (&qfields::vr_ag_fall_into, glm::vec3 (0.0f, 0.0f, 0.0f));
		m.set (&qfields::vr_ag_fall_into_at, G->time);
	}
	m.set (&qfields::vr_ag_fall_into, E (m)->vr_ag_fall_into + (xInto * xSpeed));
}

// vr_armedgrunt_play.qc:1402
Str VR_AG_FallImpact (Ent g_, float most)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallImpact);
	float t1;
	float t0;
	glm::vec3 ternary_77524, v0;
	float u = qc::VRMetersToUnits ();
	float held = qc::VR_AG_HeldByHand (g_);
	if (G->frametime > 0.0f)
	{
		glm::vec3 v = (E (g_)->origin - E (g_)->vr_ag_fall_last) * (1.0f / G->frametime);
		float speed = qbi::vlen (v);
		g_.set (&qfields::vr_ag_fall_v, v);
		g_.set (&qfields::vr_ag_fall_down, qbi::max_ (E (g_)->vr_ag_fall_down, 0.0f - v.z));
		glm::vec3 flat = v;
		flat.z = qbi::max_ (0.0f, flat.z);
		float t92 = qbi::max_ (E (g_)->vr_ag_fall_fling, qbi::vlen (flat));
		g_.set (&qfields::vr_ag_fall_fling, t92);
		float window = qbi::max_ (0.00100000005f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_window));
		float struck = (G->time - E (g_)->vr_ag_struck_at) < qk::VR_AG_FALL_STRUCK;
		glm::vec3 into = (G->time - E (g_)->vr_ag_fall_into_at) < (window * 2.0f)
		                     ? E (g_)->vr_ag_fall_into
		                     : glm::vec3 (0.0f, 0.0f, 0.0f);
		if ((G->time - E (g_)->vr_ag_fall_into_at) < window)
		{
			into = into + E (g_)->vr_ag_fall_into_was;
		}
		if (held != 0.0f)
		{
			t92 = qc::VR_AG_HeldSwinging (g_);
		}
		if (held && t92)
		{
			g_.set (&qfields::vr_ag_fall_swung, G->time);
		}
		float share = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_held));
		float swung = held && (E (g_)->vr_ag_fall_swung > 0.0f) &&
		              ((G->time - E (g_)->vr_ag_fall_swung) <= qk::VR_AG_FALL_DRAG);
		float lost = 0.0f;
		if (!QI (struck))
		{
			if (qvne (into, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				v0 = qbi::normalize (into);
				ternary_77524 = v0;
			}
			else
			{
				ternary_77524 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			glm::vec3 out = ternary_77524;
			// for(float k = 0; k < VR_AG_FALL_RING; k++)
			float k = 0.0f;
			while (frame.turn () && (k < 4.0f))
			{
				float at = QCPP_LOADF (g_, game::at (G->vr_ag_fall_ring_t, k));
				if ((at > 0.0f) && (at < G->time) && ((G->time - at) <= (window + (G->frametime * 0.5f))))
				{
					t0 = k * 3.0f;
					v0.x = F (g::vr_ag_fall_ring + game::arrayIndex (t0, 12));
					v0.y = F (g::vr_ag_fall_ring + game::arrayIndex (t0 + 1.0f, 12));
					v0.z = F (g::vr_ag_fall_ring + game::arrayIndex (t0 + 2.0f, 12));
					glm::vec3 was = QCPP_LOADV3 (g_, QI (v0.x));
					glm::vec3 change = v - was;
					float big = qbi::vlen (change);
					float along = qdot (change, out);
					float worth = held != 0.0f ? along : big;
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
						lost = worth;
					}
					t0 = swung && (most > 0.0f);
					if (QI (t0))
					{
						t1 = qbi::vlen (was) / share;
						t1 = t1 > lost;
					}
					if (t0 && t1 && (qbi::vlen (was) >= (most * share)))
					{
						glm::vec3 way = qbi::normalize (was);
						v0 = way * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_reach));
						bi::traceline (G->vr_ag_hold_at, G->vr_ag_hold_at + v0, 1.0f, g_);
						if (G->trace_startsolid || (G->trace_startsolid != 0.0f) ||
						    ((G->trace_fraction < 1.0f) && (qdot (way, G->trace_plane_normal) <= -0.5f)))
						{
							// (counts as a stop this hard: `most` once it goes fast enough)
							lost = qbi::vlen (was) / share;
						}
					}
				}
				k = k + 1.0f;
			}
			if (lost > E (g_)->vr_ag_fall_hit)
			{
				g_.set (&qfields::vr_ag_fall_hit, lost);
				g_.set (&qfields::vr_ag_fall_hit_at, G->time);
			}
		}
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_speed);
		if (speed >= ((qbi::max_ (0.0f, F (OFS_RETURN)) * u) * (held != 0.0f ? share : 1.0f)))
		{
			QSETF (g_, fld::vr_ag_fall_fast, 668528, E (g_)->vr_ag_fall_fast + G->frametime);
			g_.set (&qfields::vr_ag_fall_slow, 0.0f);
			if (E (g_)->vr_ag_fall_fast >= qbi::cvar_hget (G->cvarh_vr_agrunt_fall_impact_time))
			{
				// if(time - g.vr_ag_fall_ring_t[g.vr_ag_fall_ring_n] >= window / (VR_AG_FALL_RING - 1) - 0.0001)
				t0 = QCPP_LOADF (g_, game::at (G->vr_ag_fall_ring_t, E (g_)->vr_ag_fall_ring_n));
				if ((G->time - t0) >= ((window / 3.0f) - 9.99999975e-05f))
				{
					// g.vr_ag_fall_ring_n = g.vr_ag_fall_ring_n + 1 >= VR_AG_FALL_RING ? 0 : g.vr_ag_fall_ring_n + 1;
					g_.set (&qfields::vr_ag_fall_ring_n,
					        (E (g_)->vr_ag_fall_ring_n + 1.0f) >= 4.0f ? 0.0f : E (g_)->vr_ag_fall_ring_n + 1.0f);
					t0 = E (g_)->vr_ag_fall_ring_n * 3.0f;
					v0.x = F (g::vr_ag_fall_ring + game::arrayIndex (t0, 12));
					v0.y = F (g::vr_ag_fall_ring + game::arrayIndex (t0 + 1.0f, 12));
					v0.z = F (g::vr_ag_fall_ring + game::arrayIndex (t0 + 2.0f, 12));
					QSETV3 (g_, QI (v0.x), 668566, v);
					I (OFS_RETURN) = game::at (G->vr_ag_fall_ring_t, E (g_)->vr_ag_fall_ring_n);
					QSETF (g_, I (OFS_RETURN), 668570, G->time);
				}
			}
		}
		else
		{
			QSETF (g_, fld::vr_ag_fall_slow, 668575, E (g_)->vr_ag_fall_slow + G->frametime);
			if (E (g_)->vr_ag_fall_slow > window)
			{
				g_.set (&qfields::vr_ag_fall_fast, 0.0f);
			}
		}
		if (qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f)
		{
			t0 = speed / u;
			v0 = v * (1.0f / u);
			t1 = lost / u;
			float t2 = E (g_)->vr_ag_fall_hit / u;
			float t6 = bi::strcat (Str (held != 0.0f ? qstr::held.id () : qstr::empty.id ()),
			                       Str (swung != 0.0f ? qstr::swung.id () : qstr::empty.id ()))
			               .bits ();
			bi::strcat (Str (QI (t6)), Str (struck != 0.0f ? qstr::struck.id () : qstr::empty.id ()));
			qc::VR_AG_Log (Str (QI (
			    bi::sprintf (qstr::fall_speed_1f_m_s_fast, t0, E (g_)->vr_ag_fall_fast, v0, into, t1, t2, F (OFS_RETURN))
			        .bits ())));
		}
	}
	g_.set (&qfields::vr_ag_fall_held, held);
	g_.set (&qfields::vr_ag_fall_last, E (g_)->origin);
	if (most > 0.0f && E (g_)->vr_ag_fall_hit >= most)
	{
		return bi::sprintf (qstr::it_hit_something_at_1f_m, E (g_)->vr_ag_fall_hit / u);
	}
	return qstr::empty;
}

// vr_armedgrunt_play.qc:1513
Str VR_AG_FallViolent (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallViolent);
	if (E (g_)->vr_ag_fall_at != E (g_)->vr_kd_since)
	{
		g_.set (&qfields::vr_ag_fall_at, E (g_)->vr_kd_since);
		g_.set (&qfields::vr_ag_fall_last, E (g_)->origin);
		g_.set (&qfields::vr_ag_fall_down, 0.0f);
		g_.set (&qfields::vr_ag_fall_fling, 0.0f);
		g_.set (&qfields::vr_ag_fall_v, glm::vec3 (0.0f, 0.0f, 0.0f));
		g_.set (&qfields::vr_ag_fall_hit, 0.0f);
		g_.set (&qfields::vr_ag_fall_hit_at, 0.0f);
		g_.set (&qfields::vr_ag_fall_held, 0.0f);
		g_.set (&qfields::vr_ag_fall_fast, 0.0f);
		g_.set (&qfields::vr_ag_fall_slow, 0.0f);
		g_.set (&qfields::vr_ag_fall_swung, 0.0f);
		// for(float k = 0; k < VR_AG_FALL_RING; k++)
		float k = 0.0f;
		while (frame.turn () && (k < 4.0f))
		{
			int t90 = game::at (G->vr_ag_fall_ring_t, k);
			QSETF (g_, t90, 668676, 0.0f);
			k = k + 1.0f;
		}
		return qstr::empty;
	}
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact));
	return qc::VR_AG_FallImpact (g_, (t0 * qc::VR_AG_DisarmResist (g_)) * qc::VRMetersToUnits ());
}

// vr_armedgrunt_play.qc:1538
void VR_AG_FallLetGo (Ent g_, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallLetGo);
	int p = E (g_)->vr_ag_prop.ofs ();
	glm::vec3 at = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 4.0f);
	if (qbi::vlen (E (p)->origin - E (g_)->origin) < 48.0f)
	{
		at = E (p)->origin;
	}
	bi::setorigin (Ent (p), at);
	bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::random ()) * 360.0f);
	glm::vec3 vel = (G->v_forward * (20.0f + (qbi::random () * 30.0f))) + glm::vec3 (0.0f, 0.0f, 60.0f);
	float wid = E (g_)->vr_ag_wid;
	int w = qc::VR_AG_DropHeld (g_, vel).ofs ();
	g_.set (&qfields::vr_ag_own, Ent (w));
	g_.set (&qfields::vr_ag_disarms, E (g_)->vr_ag_disarms + 1.0f);
	qc::VR_AG_DisarmFeedback (g_, wid);
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::dropped_its_weapon_as_it_fell, why).bits ())));
	// (its other hand's too)
	if (E (g_)->vr_ag_prop)
	{
		bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::random ()) * 360.0f);
		bi::setorigin (E (g_)->vr_ag_prop,
		               qbi::vlen (E (E (g_)->vr_ag_prop)->origin - E (g_)->origin) < 48.0f
		                   ? E (E (g_)->vr_ag_prop)->origin
		                   : E (g_)->origin + glm::vec3 (0.0f, 0.0f, 4.0f));
		qc::VR_AG_DropHeld (g_, (G->v_forward * (20.0f + (qbi::random () * 30.0f))) + glm::vec3 (0.0f, 0.0f, 60.0f));
	}
}

// vr_armedgrunt_play.qc:1563
float VR_AG_FallDrop (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallDrop);
	float ternary;
	if (!qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop) || (E (g_)->vr_knockdown != 1.0f))
	{
		return 0.0f;
	}
	int why = qstr::fell.id ();
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep) != 0.0f)
	{
		if (E (g_)->vr_ag_tug_pl)
		{
			return 0.0f;
		}
		why = qc::VR_AG_FallViolent (g_).id ();
		// (a stagger never drops it: measured on, it may go over)
		if (QCPP_SEQ (why, qstr::empty) || E (g_)->vr_kd_stagger)
		{
			if (E (g_)->vr_kd_stagger != 0.0f)
			{
				ternary = E (g_)->vr_ag_fall_kept;
			}
			else
			{
				ternary = 1.0f;
			}
			g_.set (&qfields::vr_ag_fall_kept, ternary);
			return 0.0f;
		}
		g_.set (&qfields::vr_ag_fall_kept, 0.0f);
	}
	else
	{
		if (E (g_)->vr_kd_stagger || ((G->time - E (g_)->vr_kd_since) < qk::VR_AG_FALL_LETGO))
		{
			return 0.0f;
		}
	}
	qc::VR_AG_FallLetGo (g_, Str (why));
	return 1.0f;
}

// vr_armedgrunt_play.qc:1598
void VR_AG_FallLanded (Ent m, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FallLanded);
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact));
	float most = t0 * qc::VRMetersToUnits ();
	if (!E (m)->vr_ag || QCPP_ENOT (E (m)->vr_ag_prop) || (E (m)->health <= 0.0f) ||
	    !qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop) || !qbi::cvar_hget (G->cvarh_vr_agrunt_disarm) ||
	    E (m)->vr_ag_tug_pl.bits () || (most <= 0.0f) || (xSpeed < most))
	{
		return;
	}
	bi::sprintf (qstr::it_landed_at_1f_m_s, xSpeed / qc::VRMetersToUnits ());
	qc::VR_AG_FallLetGo (m, Str (QI (F (OFS_RETURN))));
}

// vr_armedgrunt_play.qc:1613
float VR_AG_Reachable (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Reachable);
	if (bi::pointcontents (E (w)->origin + glm::vec3 (0.0f, 0.0f, 4.0f)) != qk::CONTENT_EMPTY)
	{
		G->vr_ag_reach_why = qstr::in_a_liquid;
		// (floating, sunk)
		return 0.0f;
	}
	bi::traceline (E (w)->origin + glm::vec3 (0.0f, 0.0f, 4.0f), E (w)->origin - glm::vec3 (0.0f, 0.0f, 40.0f), 1.0f, w);
	if ((G->trace_fraction == 1.0f) || G->trace_startsolid ||
	    (bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f)) != qk::CONTENT_EMPTY))
	{
		G->vr_ag_reach_why = qstr::not_on_a_floor;
		return 0.0f;
	}
	glm::vec3 end = G->trace_endpos;
	glm::vec3 from = E (g_)->origin;
	float t6 = E (g_)->mins.z;
	from.z = E (g_)->origin.z + t6;
	glm::vec3 flat = end - from;
	flat.z = 0.0f;
	float n = qbi::ceil (qbi::vlen (flat) / qk::VR_AG_PROBE);
	glm::vec3 prev = from;
	float i = 1.0f;
	while (frame.turn () && (i <= n))
	{
		glm::vec3 s = from + (flat * (i / n));
		s.z = prev.z;
		// traceline(s + '0 0 1' * (VR_AG_STEP + 12), s - '0 0 1' * (VR_AG_STEP + 22), TRUE, g);
		bi::traceline (s + glm::vec3 (0.0f, 0.0f, 30.0f), s - glm::vec3 (0.0f, 0.0f, 40.0f), 1.0f, g_);
		float t0 = (G->trace_fraction == 1.0f) || G->trace_startsolid;
		if (!QI (t0))
		{
			t6 = qbi::fabs (G->trace_endpos.z - prev.z) > qk::VR_AG_STEP;
		}
		t0 = t0 || t6;
		if (!QI (t0))
		{
			t6 = bi::pointcontents (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f)) != qk::CONTENT_EMPTY;
		}
		if (t0 || t6)
		{
			G->vr_ag_reach_why = game::Str (
			    bi::sprintf (qstr::a_drop_a_ledge_or_a, qbi::vlen (s - from), prev.z, G->trace_endpos.z).id ());
			return 0.0f;
		}
		glm::vec3 here = G->trace_endpos;
		bi::traceline (prev + glm::vec3 (0.0f, 0.0f, 24.0f), here + glm::vec3 (0.0f, 0.0f, 24.0f), 1.0f, g_);
		if (G->trace_fraction < 1.0f)
		{
			G->vr_ag_reach_why = game::Str (
			    bi::sprintf (qstr::a_wall_0f_units_on_s, qbi::vlen (here - from), E (G->trace_ent)->classname.bits ()).id ());
			return 0.0f;
		}
		prev = here;
		i = i + 1.0f;
	}
	G->vr_ag_reach_why = qstr::a_step_at_its_end;
	return qbi::fabs (prev.z - end.z) <= qk::VR_AG_STEP;
}

// vr_armedgrunt_play.qc:1660
float VR_AG_Shunned (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Shunned);
	// float(entity g, entity w) VR_AG_Shunned = { return g.vr_ag_shun == w && time < g.vr_ag_shun_until; };
	return (E (g_)->vr_ag_shun == w) && (G->time < E (g_)->vr_ag_shun_until);
}

// vr_armedgrunt_play.qc:1664
Ent VR_AG_OwnBack (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_OwnBack);
	int t1 = I (87264); // (read before written on a path: the VM's slot)
	int w = E (g_)->vr_ag_own.ofs ();
	float t0 = QCPP_ENOT (w);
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
		t1 = QI (!qc::VR_AM_Takes (g_, E (w)->weapon));
	}
	if (t0 || QF (t1) || (qbi::vlen (E (w)->origin - E (g_)->origin) > qk::VR_AG_OWN_RANGE) ||
	    !qc::VR_AG_Reachable (g_, Ent (w)))
	{
		g_.set (&qfields::vr_ag_own, G->world);
		return G->world;
	}
	return Ent (w);
}

// vr_armedgrunt_play.qc:1677
void VR_AG_SeekStart (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SeekStart);
	glm::vec3 d = E (E (g_)->vr_ag_seek)->origin - E (g_)->origin;
	d.z = 0.0f;
	g_.set (&qfields::vr_ag_seek_since, G->time);
	g_.set (&qfields::vr_ag_seek_best, qbi::vlen (d));
	g_.set (&qfields::vr_ag_seek_prog, G->time);
	g_.set (&qfields::vr_ag_seek_check, G->time + 0.5f);
}

// vr_armedgrunt_play.qc:1688
float VR_AG_SeekCheck (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SeekCheck);
	int w = E (g_)->vr_ag_seek.ofs ();
	glm::vec3 d = E (w)->origin - E (g_)->origin;
	d.z = 0.0f;
	if (qbi::vlen (d) < (E (g_)->vr_ag_seek_best - 8.0f))
	{
		g_.set (&qfields::vr_ag_seek_best, qbi::vlen (d));
		g_.set (&qfields::vr_ag_seek_prog, G->time);
	}
	int why = qstr::empty.id ();
	if ((G->time - E (g_)->vr_ag_seek_prog) > qk::VR_AG_STUCK)
	{
		why = qstr::no_nearer.id ();
	}
	else
	{
		if ((G->time - E (g_)->vr_ag_seek_since) > qbi::cvar_hget (G->cvarh_vr_agrunt_seek_timeout))
		{
			why = qstr::too_long.id ();
		}
		else if (G->time >= E (g_)->vr_ag_seek_check)
		{
			g_.set (&qfields::vr_ag_seek_check, G->time + 0.5f);
			if (!QI (qc::VR_AG_Reachable (g_, Ent (w))))
			{
				why = qstr::out_of_reach.id ();
			}
		}
	}
	if (QCPP_SEQ (why, qstr::empty))
	{
		return 1.0f;
	}
	g_.set (&qfields::vr_ag_shun, Ent (w));
	g_.set (&qfields::vr_ag_shun_until, G->time + qbi::cvar_hget (G->cvarh_vr_agrunt_seek_shun));
	if (E (g_)->vr_ag_own.ofs () == w)
	{
		g_.set (&qfields::vr_ag_own, G->world);
	}
	qc::VR_AG_Log (Str (QI (
	    bi::sprintf (qstr::gave_up_on_s_s_1f, E (w)->netname.bits (), why, G->time - E (g_)->vr_ag_seek_since).bits ())));
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
