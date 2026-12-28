// vr_flatthrust_test.cpp -- the game code of QuakeC's vr_flatthrust_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_flatthrust_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FT_DropCase = 4267;
constexpr int VR_FT_Next = 4268;
constexpr int VR_FT_Case = 4269;
constexpr int VR_FT_Shots = 4270;
constexpr int VR_FT_Last = 4271;
constexpr int VR_FT_Begin = 4272;
constexpr int VR_FT_Frame = 4273;
constexpr int VR_FM5_Begin = 4274;
constexpr int VR_FM5_Case = 4275;
constexpr int VR_FM5_Frame = 4276;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm close_spear_thrust {59914}; // "close spear thrust"
constexpr game::StrImm close_sword_swing {59912}; // "close sword swing"
constexpr game::StrImm close_sword_thrust {59913}; // "close sword thrust"
constexpr game::StrImm dagger {59825}; // "dagger"
constexpr game::StrImm dagger_flipped {59882}; // "dagger flipped"
constexpr game::StrImm flat_screen_play_only_flatscreenmode {59885}; // "flat-screen play only (-flatscreenmode)"
constexpr game::StrImm flatmelee5 {59898}; // "flatmelee5"
constexpr game::StrImm flatthrust {59884}; // "flatthrust"
constexpr game::StrImm flatthrust_case_s_nl {59888}; // "flatthrust: case %s\n"
constexpr game::StrImm flatthrust_the_axe_s_v_did {59890}; // "flatthrust: the axe's V did %g damage\n"
constexpr game::StrImm held_the_lance {59880}; // "held (the Lance)"
constexpr game::StrImm held_the_lance_h {59879}; // "held (the Lance), H"
constexpr game::StrImm held_the_lance_off_hand_attached {59887}; // "held (the Lance): off hand attached 2H immediately on equ..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1h_equip_dagger {59904}; // "1h equip dagger"
constexpr game::StrImm n2h_equip_axe {59900}; // "2h equip axe"
constexpr game::StrImm n2h_equip_mjolnir {59901}; // "2h equip mjolnir"
constexpr game::StrImm n2h_equip_spear {59903}; // "2h equip spear"
constexpr game::StrImm n2h_equip_superaxe {59902}; // "2h equip superaxe"
constexpr game::StrImm n2h_equip_sword {59899}; // "2h equip sword"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm rev_swing_dagger {59908}; // "rev swing dagger"
constexpr game::StrImm rev_swing_sword {59909}; // "rev swing sword"
constexpr game::StrImm rev_throw_dagger {59905}; // "rev throw dagger"
constexpr game::StrImm rev_throw_spear {59907}; // "rev throw spear"
constexpr game::StrImm rev_throw_sword {59906}; // "rev throw sword"
constexpr game::StrImm rev_thrust_spear {59911}; // "rev thrust spear"
constexpr game::StrImm rev_thrust_sword {59910}; // "rev thrust sword"
constexpr game::StrImm s_attaches_off_hand_2h_immediately {59916}; // "%s: attaches off hand 2H immediately without swinging (2H..."
constexpr game::StrImm s_attack_connects_and_deals_damage {59920}; // "%s: attack connects and deals damage (%g dmg, kind %g, f ..."
constexpr game::StrImm s_fire_pulls_it_out_g {59897}; // "%s: fire pulls it out (%g presses), back in the hand"
constexpr game::StrImm s_flipped_thrust_embeds_by_point {59921}; // "%s: flipped thrust embeds by point (depth %.1f)"
constexpr game::StrImm s_it_stays_in_the_grunt {59896}; // "%s: it stays in the grunt (depth %.1f units)"
constexpr game::StrImm s_registers_as_blade_tip_not {59922}; // "%s: registers as blade/tip, not hilt (kind %g)"
constexpr game::StrImm s_registers_as_tip_head_stab {59924}; // "%s: registers as tip/head stab, not hilt/shaft (kind %g, ..."
constexpr game::StrImm s_registers_as_tip_stab_not {59923}; // "%s: registers as tip stab, not hilt (kind %g)"
constexpr game::StrImm s_spawned_matching_held_inverted_angle {
    59919}; // "%s: spawned matching held inverted angle (cos %.3f, %.1f ..."
constexpr game::StrImm s_stays_1h_with_empty_off {59915}; // "%s: stays 1H with empty off hand (2H=%g)"
constexpr game::StrImm s_stuck_in_it_by_its {59892}; // "%s: stuck in it by its point (depth %.1f units)"
constexpr game::StrImm s_tap_b_lets_go_of {59895}; // "%s: tap B lets go of the stuck Lance, the hand empty"
constexpr game::StrImm s_thrown_weapon_spawned {59917}; // "%s: thrown weapon spawned"
constexpr game::StrImm s_v_s_thrust_hurts_a {59891}; // "%s: V's thrust hurts a grunt %g ahead (%g damage)"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm spear {59881}; // "spear"
constexpr game::StrImm sword {59838}; // "sword"
constexpr game::StrImm timed_out_case_s_state_g {59886}; // "timed out: case %s state %g"
constexpr game::StrImm vr_flat_punch_main_nl {59498}; // "vr_flat_punch main\n"
constexpr game::StrImm vr_flat_punch_v_nl {59889}; // "vr_flat_punch v\n"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_mock_key_b_down_nl {59893}; // "vr_mock_key b down\n"
constexpr game::StrImm vr_mock_key_b_up_nl {59894}; // "vr_mock_key b up\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flatthrust_test.qc:26
float VR_FT_DropCase ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_DropCase);
	// float() VR_FT_DropCase = { return vr_et_on == 59 && vr_et_case == 1; };
	return (G->vr_et_on == 59.0f) && (G->vr_et_case == 1.0f);
}

// vr_flatthrust_test.qc:30
void VR_FT_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Next);
	if ((G->vr_et_on == 59.0f) && (G->vr_et_case == 0.0f))
	{
		qc::VR_ET_NextCase ();
		return;
	}
	qc::VR_EH_NextCase (self);
}

// vr_flatthrust_test.qc:40
void VR_FT_Case ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Case);
	float c = G->vr_et_case;
	G->vr_ft_wid = WID_SWORD;
	G->vr_ft_flags = 0.0f;
	G->vr_ft_ahead = 40.0f;
	if (G->vr_et_on == 59.0f)
	{
		G->vr_ft_wid = 0.0f;
		G->vr_ft_ahead = 42.0f;
		G->vr_ft_name = game::Str (c == 1.0f ? qstr::held_the_lance_h.id () : qstr::held_the_lance.id ());
		return;
	}
	if (c == 0.0f)
	{
		G->vr_ft_name = qstr::sword;
		return;
	}
	if (c == 1.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_ahead = 32.0f;
		G->vr_ft_name = qstr::dagger;
		return;
	}
	if (c == 2.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_ahead = 42.0f;
		G->vr_ft_name = qstr::spear;
		return;
	}
	if (c == 3.0f)
	{
		float t90 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_flags = (float)((int)t90 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_ahead = 30.0f;
		G->vr_ft_name = qstr::dagger_flipped;
		return;
	}
	G->vr_ft_wid = WID_AXE;
	G->vr_ft_name = qstr::axe;
}

// vr_flatthrust_test.qc:61
float VR_FT_Shots ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Shots);
	// float() VR_FT_Shots = { return (cvar_hget(cvarh_scratch1) == 1) && (vr_et_on == 58) && (vr_et_case != 2) && (vr_et_case != 4); };
	return (qbi::cvar_hget (G->cvarh_scratch1) == 1.0f) && (G->vr_et_on == 58.0f) && (G->vr_et_case != 2.0f) &&
	       (G->vr_et_case != 4.0f);
}

// vr_flatthrust_test.qc:63
float VR_FT_Last ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Last);
	float ternary;
	// float() VR_FT_Last = { return vr_et_on == 59 ? 1 : 4; };
	if (G->vr_et_on == 59.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 4.0f;
	return ternary;
}

// vr_flatthrust_test.qc:66
void VR_FT_Begin (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Begin);
	qc::VR_Test_BeginFlags (qstr::flatthrust, qk::VR_TEST_LOUD);
	// (a blow's chance of one takes the body from the blade)
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// (a blow's own chance of a stagger moves the body off the stab)
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	G->vr_et_on = xOn;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_flatthrust_test.qc:77
void VR_FT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FT_Frame);
	float t7;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (!QI (qc::VR_FlatPlay (Ent (p))))
	{
		qc::VR_Test_Check (0.0f, qstr::flat_screen_play_only_flatscreenmode);
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_s_state_g, G->vr_ft_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_FT_Next (game::self ());
		return;
	}
	F (OFS_RETURN) = qc::VR_FT_Last ();
	if (G->vr_et_case > F (OFS_RETURN))
	{
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (G->vr_et_m != G->world && E (G->vr_et_m)->health > 0.0f)
	{
		// (the body stands where it is, its blow's anger put off)
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (the windup's end: 0.16 s, a frame on)
	float t0 = G->vr_et_s == 2.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_FT_Shots ();
	}
	if ((t0 && F (OFS_RETURN)) && (G->vr_ft_shot == 0.0f) && (t >= 0.180000007f))
	{
		G->vr_ft_shot = 1.0f;
		bi::localcmd (qstr::screenshot_nl);
	}
	// (the strike's end, 0.31 s)
	t0 = G->vr_et_s == 2.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_FT_Shots ();
	}
	if (((t0 && F (OFS_RETURN)) && (G->vr_ft_shot == 1.0f)) && ((t >= 0.300000012f) || (w != G->world.ofs ())))
	{
		G->vr_ft_shot = 2.0f;
		bi::localcmd (qstr::screenshot_nl);
	}
	if (G->vr_et_s == 0.0f)
	{
		qc::VR_FT_Case ();
		// (back from the hall's obstacle ahead of where you began)
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (G->vr_ft_wid != 0.0f)
		{
			qc::VR_EH_Give (game::self (), G->vr_ft_wid, G->vr_ft_flags);
		}
		G->vr_et_m = qc::VR_ET_Grunt (G->vr_ft_ahead);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * G->vr_ft_ahead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
		G->vr_ft_n = 0.0f;
		G->vr_ft_stuck = 0.0f;
		qc::VR_ET_To (1.0f);
		return;
	}
	// (drawn, a flip turned over)
	if (((G->vr_et_s == 1.0f) && (t > 0.300000012f)) &&
	    ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) != WID_FIST)
	{
		if ((G->vr_et_on == 59.0f) && (G->vr_et_case == 0.0f))
		{
			qc::VR_Test_Check (float (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING))),
			                   qstr::held_the_lance_off_hand_attached);
		}
		G->vr_ft_hp = E (G->vr_et_m)->health;
		if (qc::VR_FT_Shots () && (G->vr_et_case == 0.0f))
		{
			// (the sword at rest)
			bi::localcmd (qstr::screenshot_nl);
		}
		G->vr_ft_shot = 0.0f;
		bi::dprint (bi::sprintf (qstr::flatthrust_case_s_nl, G->vr_ft_name));
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		qc::VR_ET_To (2.0f);
		return;
	}
	// (stuck, or the thrust's 0.64 s over)
	if ((G->vr_et_s == 2.0f) && ((w != G->world.ofs ()) || (t > 0.899999976f)))
	{
		float dmg = G->vr_ft_hp - E (G->vr_et_m)->health;
		if (G->vr_ft_wid == WID_AXE)
		{
			bi::dprint (bi::sprintf (qstr::flatthrust_the_axe_s_v_did, dmg));
			qc::VR_FT_Next (game::self ());
			return;
		}
		t7 = dmg > 0.0f;
		bi::sprintf (qstr::s_v_s_thrust_hurts_a, G->vr_ft_name, G->vr_ft_ahead, dmg);
		qc::VR_Test_Check (t7, game::Str (QI (F (OFS_RETURN))));
		G->vr_ft_stuck = (w != G->world.ofs ()) && (E (w)->vr_stick_embed == qk::AXESTICK_POINT);
		bi::sprintf (qstr::s_stuck_in_it_by_its, G->vr_ft_name, w != G->world.ofs () ? E (w)->vr_stick_depth : 0.0f);
		qc::VR_Test_Check (G->vr_ft_stuck, game::Str (QI (F (OFS_RETURN))));
		qc::VR_ET_To (3.0f);
		return;
	}
	t7 = G->vr_et_s == 3.0f;
	if (QI (t7))
	{
		F (OFS_RETURN) = qc::VR_FT_DropCase ();
	}
	if ((t7 && F (OFS_RETURN)) && (w != G->world.ofs ()) && (t > 0.75f))
	{
		G->vr_ft_held = Ent (w);
		// (tap B: unified flat throw/drop key lets go of stuck blade)
		bi::localcmd (qstr::vr_mock_key_b_down_nl);
		qc::VR_ET_To (6.0f);
		return;
	}
	if ((G->vr_et_s == 6.0f) && (t > 0.0399999991f))
	{
		bi::localcmd (qstr::vr_mock_key_b_up_nl);
		qc::VR_ET_To (5.0f);
		return;
	}
	// (tap B taken, and a second for anything carrying it out)
	if ((G->vr_et_s == 5.0f) && (t > 1.0f))
	{
		float still = G->vr_ft_held != G->world && qc::VR_AxeStick_IsStuck (G->vr_ft_held);
		t7 = w == G->world.ofs () &&
		     ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f;
		bi::sprintf (qstr::s_tap_b_lets_go_of, G->vr_ft_name);
		qc::VR_Test_Check (t7, game::Str (QI (F (OFS_RETURN))));
		bi::sprintf (qstr::s_it_stays_in_the_grunt, G->vr_ft_name, still != 0.0f ? E (G->vr_ft_held)->vr_stick_depth : 0.0f);
		qc::VR_Test_Check (still, game::Str (QI (F (OFS_RETURN))));
		G->vr_ft_held = G->world;
		qc::VR_FT_Next (game::self ());
		return;
	}
	// (the last pull's 0.65 s over)
	if ((G->vr_et_s == 3.0f) && (w != G->world.ofs ()) && (t > 0.75f) && (G->vr_ft_n < 8.0f))
	{
		// (a fresh press of the fire button pulls a stuck blade: VR_Embed_FlatPull)
		bi::localcmd (qstr::attack_nl);
		G->vr_ft_n = G->vr_ft_n + 1.0f;
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > 0.100000001f))
	{
		// (let go: the next press is a fresh one)
		bi::localcmd (qstr::attack_nl_2);
		qc::VR_ET_To (3.0f);
		return;
	}
	if (G->vr_et_s == 3.0f && ((w == G->world.ofs ()) || (G->vr_ft_n >= 8.0f)) && (t > 0.75f))
	{
		if (G->vr_ft_stuck != 0.0f)
		{
			t7 = w == G->world.ofs () &&
			     ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) != WID_FIST;
			bi::sprintf (qstr::s_fire_pulls_it_out_g, G->vr_ft_name, G->vr_ft_n);
			qc::VR_Test_Check (t7, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_FT_Next (game::self ());
	}
}

// vr_flatthrust_test.qc:216
void VR_FM5_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FM5_Begin);
	qc::VR_Test_BeginFlags (qstr::flatmelee5, qk::VR_TEST_LOUD);
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	G->vr_et_on = 60.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_flatthrust_test.qc:227
void VR_FM5_Case ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FM5_Case);
	float c = G->vr_et_case;
	G->vr_ft_wid = WID_SWORD;
	G->vr_ft_flags = 0.0f;
	G->vr_ft_ahead = 36.0f;
	if (c == 0.0f)
	{
		G->vr_ft_name = qstr::n2h_equip_sword;
		return;
	}
	if (c == 1.0f)
	{
		G->vr_ft_wid = WID_AXE;
		G->vr_ft_name = qstr::n2h_equip_axe;
		return;
	}
	if (c == 2.0f)
	{
		G->vr_ft_wid = WID_MJOLNIR;
		G->vr_ft_name = qstr::n2h_equip_mjolnir;
		return;
	}
	// if(c == 3) { vr_ft_wid = WID_SUPERAXE; vr_ft_name = "2h equip superaxe"; return; }
	if (c == 3.0f)
	{
		G->vr_ft_wid = 18.0f;
		G->vr_ft_name = qstr::n2h_equip_superaxe;
		return;
	}
	if (c == 4.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_name = qstr::n2h_equip_spear;
		return;
	}
	if (c == 5.0f)
	{
		G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_name = qstr::n1h_equip_dagger;
		return;
	}
	if (c == 6.0f)
	{
		float t90 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_flags = (float)((int)t90 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_name = qstr::rev_throw_dagger;
		return;
	}
	if (c == 7.0f)
	{
		G->vr_ft_flags = qk::QVR_WPNFLAG_REVGRIP;
		G->vr_ft_name = qstr::rev_throw_sword;
		return;
	}
	if (c == 8.0f)
	{
		float t91 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_flags = (float)((int)t91 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_name = qstr::rev_throw_spear;
		return;
	}
	if (c == 9.0f)
	{
		float t92 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_ft_flags = (float)((int)t92 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_ahead = 30.0f;
		G->vr_ft_name = qstr::rev_swing_dagger;
		return;
	}
	if (c == 10.0f)
	{
		G->vr_ft_flags = qk::QVR_WPNFLAG_REVGRIP;
		G->vr_ft_ahead = 36.0f;
		G->vr_ft_name = qstr::rev_swing_sword;
		return;
	}
	if (c == 11.0f)
	{
		G->vr_ft_flags = qk::QVR_WPNFLAG_REVGRIP;
		G->vr_ft_ahead = 36.0f;
		G->vr_ft_name = qstr::rev_thrust_sword;
		return;
	}
	if (c == 12.0f)
	{
		float t93 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->vr_ft_flags = (float)((int)t93 | (int)qk::QVR_WPNFLAG_REVGRIP);
		G->vr_ft_ahead = 40.0f;
		G->vr_ft_name = qstr::rev_thrust_spear;
		return;
	}
	if (c == 13.0f)
	{
		G->vr_ft_ahead = 24.0f;
		G->vr_ft_name = qstr::close_sword_swing;
		return;
	}
	if (c == 14.0f)
	{
		G->vr_ft_ahead = 24.0f;
		G->vr_ft_name = qstr::close_sword_thrust;
		return;
	}
	G->vr_ft_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
	G->vr_ft_ahead = 24.0f;
	G->vr_ft_name = qstr::close_spear_thrust;
}

// vr_flatthrust_test.qc:253
void VR_FM5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FM5_Frame);
	float t3;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (!QI (qc::VR_FlatPlay (Ent (p))))
	{
		qc::VR_Test_Check (0.0f, qstr::flat_screen_play_only_flatscreenmode);
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_s_state_g, G->vr_ft_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if (G->vr_et_case > 15.0f)
	{
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (G->vr_et_m != G->world && E (G->vr_et_m)->health > 0.0f)
	{
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (((G->vr_et_case >= 9.0f) && (G->vr_et_s == 2.0f) && (G->vr_et_m != G->world) && !G->vr_fm5_hit) &&
	    E (G->vr_et_m)->health < G->vr_ft_hp)
	{
		int bh = qc::VR_Blow (game::self (), h).ofs ();
		G->vr_fm5_kind = E (bh)->mh_kind;
		G->vr_fm5_cf = E (bh)->mh_c_f;
		G->vr_fm5_hit = 1.0f;
	}
	if (G->vr_et_s == 0.0f)
	{
		// closeswing: not while the last case's blow still runs (case 12's thrust ends the case as it sticks): the sword
		// given then finished that thrust in case 13's grunt, stuck in him, and the swing's press pulled it out instead.
		if (qc::VR_HandMotionAction (Ent (p), h) != 0.0f)
			return;
		qc::VR_FM5_Case ();
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
		qc::VR_EH_Give (game::self (), G->vr_ft_wid, G->vr_ft_flags);
		G->vr_fm5_hit = 0.0f;
		G->vr_fm5_kind = -1.0f;
		G->vr_fm5_cf = 0.0f;
		if (G->vr_et_case >= 9.0f)
		{
			G->vr_et_m = qc::VR_ET_Grunt (G->vr_ft_ahead);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * G->vr_ft_ahead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_case <= 5.0f) && (G->vr_et_s == 1.0f) && (t > 0.699999988f))
	{
		float is2h = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		if (G->vr_et_case == 5.0f)
		{
			t3 = !is2h;
			bi::sprintf (qstr::s_stays_1h_with_empty_off, G->vr_ft_name, is2h);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		else
		{
			bi::sprintf (qstr::s_attaches_off_hand_2h_immediately, G->vr_ft_name, is2h);
			qc::VR_Test_Check (is2h, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if ((G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f) && (G->vr_et_s == 1.0f) && (t > 0.449999988f))
	{
		G->vr_fm5_thrown0 = G->vr_flatthrow_count;
		bi::localcmd (qstr::vr_mock_key_b_down_nl);
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f) && (G->vr_et_s == 2.0f) && (t > 0.300000012f))
	{
		qc::VR_Melee_Line (Ent (p), h, qk::VR_MTHING_SWORD);
		G->vr_fm5_line = qbi::normalize (G->vr_mline_far - G->vr_mline_grip);
		bi::localcmd (qstr::vr_mock_key_b_up_nl);
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_case >= 6.0f) && (G->vr_et_case <= 8.0f) && (G->vr_et_s == 3.0f) &&
	    ((G->vr_flatthrow_count > G->vr_fm5_thrown0) || (t > 0.5f)))
	{
		int d = G->vr_flatthrow_last.ofs ();
		t3 = (d != G->world.ofs ()) && (G->vr_flatthrow_count > G->vr_fm5_thrown0);
		bi::sprintf (qstr::s_thrown_weapon_spawned, G->vr_ft_name);
		qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		if (d != G->world.ofs ())
		{
			QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (d)));
			glm::vec3 tline = qbi::normalize (QV (OFS_RETURN) - E (d)->origin);
			float c = qdot (tline, G->vr_fm5_line);
			float deg = bi::atan2 (qbi::sqrt (qbi::max_ (0.0f, 1.0f - (c * c))), c) * 57.2957802f;
			t3 = c > 0.959999979f;
			bi::sprintf (qstr::s_spawned_matching_held_inverted_angle, G->vr_ft_name, c, deg);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
			bi::remove (Ent (d));
			G->vr_flatthrow_last = G->world;
		}
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	if ((G->vr_et_case >= 9.0f) && (G->vr_et_s == 1.0f) && (t > 0.5f))
	{
		G->vr_ft_hp = E (G->vr_et_m)->health;
		if ((G->vr_et_case == 9.0f) || (G->vr_et_case == 10.0f) || (G->vr_et_case == 13.0f))
		{
			bi::localcmd (qstr::vr_flat_punch_main_nl);
		}
		else
		{
			bi::localcmd (qstr::vr_flat_punch_v_nl);
		}
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_case >= 9.0f) && (G->vr_et_s == 2.0f) &&
	    (((G->vr_fm5_hit && (G->vr_et_case != 11.0f)) && (G->vr_et_case != 12.0f)) || (w != G->world.ofs ()) ||
	     (t > 0.899999976f)))
	{
		float dmg = G->vr_ft_hp - E (G->vr_et_m)->health;
		t3 = dmg > 0.0f;
		bi::sprintf (qstr::s_attack_connects_and_deals_damage, G->vr_ft_name, dmg, G->vr_fm5_kind, G->vr_fm5_cf);
		qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		if ((G->vr_et_case == 11.0f) || (G->vr_et_case == 12.0f))
		{
			float stuck = (w != G->world.ofs ()) && (E (w)->vr_stick_embed == qk::AXESTICK_POINT);
			bi::sprintf (qstr::s_flipped_thrust_embeds_by_point,
			             G->vr_ft_name,
			             w != G->world.ofs () ? E (w)->vr_stick_depth : 0.0f);
			qc::VR_Test_Check (stuck, game::Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 13.0f)
		{
			t3 = (G->vr_fm5_kind != qk::VR_MKIND_POMMEL) && (G->vr_fm5_kind >= 0.0f);
			bi::sprintf (qstr::s_registers_as_blade_tip_not, G->vr_ft_name, G->vr_fm5_kind);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 14.0f)
		{
			t3 = G->vr_fm5_kind == qk::VR_MKIND_STAB;
			bi::sprintf (qstr::s_registers_as_tip_stab_not, G->vr_ft_name, G->vr_fm5_kind);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_et_case == 15.0f)
		{
			// VR_Test_Check(vr_fm5_kind == VR_MKIND_STAB && vr_fm5_cf >= 0.7, sprintf("%s: registers as tip/head stab, not hilt/shaft (kind %g, f %.2f)", vr_ft_name, vr_fm5_k
			t3 = (G->vr_fm5_kind == qk::VR_MKIND_STAB) && (G->vr_fm5_cf >= 0.699999988f);
			bi::sprintf (qstr::s_registers_as_tip_head_stab, G->vr_ft_name, G->vr_fm5_kind, G->vr_fm5_cf);
			qc::VR_Test_Check (t3, game::Str (QI (F (OFS_RETURN))));
		}
		qc::VR_EH_NextCase (game::self ());
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
