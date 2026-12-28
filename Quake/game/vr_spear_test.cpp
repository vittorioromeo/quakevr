// vr_spear_test.cpp -- the game code of QuakeC's vr_spear_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_spear_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
constexpr int velocity = 16;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int wi_dwvar = 717;
constexpr int frame = 30;
constexpr int think = 44;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SP_Flags = 4263;
constexpr int VR_SP_InHand = 4264;
constexpr int VR_SP_Begin = 4265;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_spear_s_swing_at_6 {59852}; // "a spear's swing at 6 m/s hurts a grunt (%g damage)"
constexpr game::StrImm a_spear_s_thrust_at_6 {59847}; // "a spear's thrust at 6 m/s is stuck by its point (depth %...."
constexpr game::StrImm a_spear_thrown_at_a_grunt {59855}; // "a spear thrown at a grunt stays in it by its point (kind ..."
constexpr game::StrImm a_thrown_spear_sticks_in_the {59854}; // "a thrown spear sticks in the wall by its point (kind %g, ..."
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm did_not_stay_in_it {59877}; // "did not stay in it"
constexpr game::StrImm drawn_back_it_comes_out_into {59851}; // "drawn back, it comes out into the hand (stuck: %g; holds ..."
constexpr game::StrImm embedspear {59845}; // "embedspear"
constexpr game::StrImm embedspear_throw_g_frame_g_s {59875}; // "embedspear: throw %g (frame %g): %s (kind %g, how %g, dep..."
constexpr game::StrImm flat_screen_b_again_upright {59867}; // "flat screen: B again: upright"
constexpr game::StrImm flat_screen_b_flips_its_grip {59866}; // "flat screen: B flips its grip, still the spear"
constexpr game::StrImm flat_screen_its_thrust_hurts_a {59861}; // "flat screen: its thrust hurts a grunt ahead (%g damage; i..."
constexpr game::StrImm flat_screen_out_g_presses_back {59864}; // "flat screen: out (%g presses), back in the hand"
constexpr game::StrImm flat_screen_the_spear_held_in {59859}; // "flat screen: the spear held in the main hand"
constexpr game::StrImm flipped_again_upright {59858}; // "flipped again: upright"
constexpr game::StrImm g_of_g_straight_throws_at {59878}; // "%g of %g straight throws at a grunt (run and stand poses)..."
constexpr game::StrImm grabmain_nl {59145}; // "+grabmain\n"
constexpr game::StrImm impulse_43_nl {59865}; // "impulse 43\n"
constexpr game::StrImm its_blade_is_its_head_alone {59850}; // "its blade is its head alone: %.1f units (4 .. 10), %.1f in"
constexpr game::StrImm its_shaft_hurts_a_grunt_g {59872}; // "its shaft hurts a grunt (%g damage)"
constexpr game::StrImm its_thrust_dealt_g_damage {59848}; // "its thrust dealt %g damage"
constexpr game::StrImm its_wound_a_blunt_blow_s {59874}; // "its wound a blunt blow's (wound kind %g: + 0.5 blunt)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm no_ammo_no_other_ammo_none {59856}; // "no ammo: no other ammo, none to show (other ammo %g, ammo..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_v_spear_mdl {53586}; // "progs/v_spear.mdl"
constexpr game::StrImm s_in_the_hand_a_pole {59870}; // "%s in the hand (a pole weapon: %g)"
constexpr game::StrImm s_s_swing_landed_with_its {59871}; // "%s's swing landed with its shaft, a blunt blow (kind %g, ..."
constexpr game::StrImm spear_flat_thrust_stuck_pulling_nl {59863}; // "spear: flat thrust stuck, pulling\n"
constexpr game::StrImm stuck_in_the_grunt {59876}; // "stuck in the grunt"
constexpr game::StrImm the_flip_grip_reversed_still_the {59857}; // "the flip grip: reversed, still the spear"
constexpr game::StrImm the_lance {59868}; // "the Lance"
constexpr game::StrImm the_shaft {54413}; // "the shaft"
constexpr game::StrImm the_shaft_s_blow_leaves_nothing {59873}; // "the shaft's blow leaves nothing stuck in it (no embed)"
constexpr game::StrImm the_spear {59869}; // "the spear"
constexpr game::StrImm the_spear_in_the_hand_is {59846}; // "the spear in the hand is a pole weapon (VR_PoleHeld: the ..."
constexpr game::StrImm the_spear_stuck_in_it_or {59862}; // "the spear stuck in it or still in the hand (holds %g)"
constexpr game::StrImm the_stuck_blade_is_the_spear {59849}; // "the stuck blade is the spear (%s)"
constexpr game::StrImm the_throw_hurt_it_g_damage {59833}; // "the throw hurt it (%g damage)"
constexpr game::StrImm timed_out_case_g_state_g {59521}; // "timed out: case %g state %g"
constexpr game::StrImm vr_flatplay_status_nl_vr_flat {59860}; // "vr_flatplay_status\nvr_flat_punch main\n"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm with_its_head_a_cut_not {59853}; // "with its head: a cut, not the shaft's blunt blow (kind %g..."
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_spear_test.qc:29
float VR_SP_Flags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SP_Flags);
	// float() VR_SP_Flags = { return VR_ADMelee_Flags(VR_SWORDKIND_SPEAR); };
	return qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
}

// vr_spear_test.qc:32
float VR_SP_InHand (Ent p, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SP_InHand);
	return (((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) &&
	       (qc::VR_ADMelee_Kind ((E (p)->weaponflags * (h != qk::cVR_OffHand)) +
	                             (E (p)->weaponflags2 * (h == qk::cVR_OffHand))) == qk::VR_SWORDKIND_SPEAR);
}

// vr_spear_test.qc:37
void VR_SP_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SP_Begin);
	float ternary;
	qc::VR_Test_BeginFlags (qstr::embedspear, qk::VR_TEST_LOUD);
	// (as test 40: a blow's chance of one takes the body from the hand)
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// (a blow's own chance of a stagger moves the body off the stab)
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	G->vr_et_on = 53.0f;
	// (flat-screen play: its own case alone)
	if (qc::VR_FlatPlay (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ()))) != 0.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_et_case = ternary;
	qc::VR_ET_To (0.0f);
}

// vr_spear_test.qc:49
void VR_SP_Frame ()
{
	QCPP_ENTERF (4266);
	float t0, t1, t28;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_EH_NextCase (game::self ());
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_et_case != 2.0f) && (G->vr_et_case != 4.0f) && (G->vr_et_m != G->world) && (E (G->vr_et_m)->health > 0.0f))
	{
		// (the body stands where it is, its blow's anger put off: as test 40's)
		QSETF (G->vr_et_m, fld::nextthink, 305796, G->time + 0.5f);
		QSETV3 (G->vr_et_m, fld::velocity, 305798, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (VR_EH_Blow's give; VR_EH_NextCase clears it)
	G->vr_eh_flags = qc::VR_SP_Flags ();
	if (G->vr_et_case == 0.0f)
	{
		if (G->vr_et_s <= 4.0f)
		{
			if ((G->vr_et_s == 1.0f) && (t <= 0.100000001f))
			{
				G->vr_sp_hp = 0.0f;
			}
			if ((G->vr_et_s == 2.0f) && (G->vr_sp_hp == 0.0f))
			{
				G->vr_sp_hp = E (G->vr_et_m)->health;
				qc::VR_Test_Check (qc::VR_PoleHeld (game::self (), h), qstr::the_spear_in_the_hand_is);
			}
			if (qc::VR_EH_Blow (WID_SWORD, 6.0f, 0.0f, 0.0f, t) != 0.0f)
			{
				float stuck = (w != G->world.ofs () && qc::VR_AxeStick_InMonster (Ent (w))) &&
				              E (w)->vr_stick_embed == qk::AXESTICK_POINT;
				bi::sprintf (qstr::a_spear_s_thrust_at_6, w != G->world.ofs () ? E (w)->vr_stick_depth : 0.0f);
				qc::VR_Test_Check (stuck, game::Str (QI (F (OFS_RETURN))));
				t0 = E (G->vr_et_m)->health < G->vr_sp_hp;
				bi::sprintf (qstr::its_thrust_dealt_g_damage, G->vr_sp_hp - E (G->vr_et_m)->health);
				qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
				t0 = (w == G->world.ofs ()) || QCPP_SEQ (E (w)->model, qstr::progs_v_spear_mdl);
				bi::sprintf (qstr::the_stuck_blade_is_the_spear, E (w)->model.bits ());
				qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
				if (stuck != 0.0f)
				{
					t0 = (E (w)->vr_stick_bladelen > 4.0f) && (E (w)->vr_stick_bladelen < 10.0f) &&
					     (E (w)->vr_stick_depth <= E (w)->vr_stick_bladelen);
					bi::sprintf (qstr::its_blade_is_its_head_alone, E (w)->vr_stick_bladelen, E (w)->vr_stick_depth);
					qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
					// (drawn straight back along the thrust)
					qc::VR_EH_HandTo (G->vr_eh_start - (G->vr_eh_fw * 12.0f), 0.5f);
					qc::VR_ET_To (5.0f);
					QCPP_LEAVE ();
					return;
				}
				qc::VR_EH_NextCase (game::self ());
			}
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 5.0f) && ((w == G->world.ofs ()) || (t > 3.0f)))
		{
			t0 = w == G->world.ofs () && qc::VR_SP_InHand (Ent (p), h);
			t1 = w != G->world.ofs ();
			float t8 = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
			F (OFS_RETURN) = qc::VR_ADMelee_Kind (
			    (E (p)->weaponflags * (h != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (h == qk::cVR_OffHand)));
			bi::sprintf (qstr::drawn_back_it_comes_out_into, t1, t8, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_EH_NextCase (game::self ());
		}
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_et_case == 1.0f)
	{
		if ((G->vr_et_s == 2.0f) && (G->vr_sp_hp == 0.0f))
		{
			G->vr_sp_hp = E (G->vr_et_m)->health;
		}
		if (G->vr_et_s == 0.0f)
		{
			G->vr_sp_hp = 0.0f;
		}
		if (qc::VR_EH_Blow (WID_SWORD, 6.0f, 0.0f, 1.0f, t) != 0.0f)
		{
			t0 = E (G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (qstr::a_spear_s_swing_at_6, G->vr_sp_hp - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = E (qc::VR_Blow (game::self (), h))->mh_kind;
			t0 = t0 == qk::VR_MKIND_SLASH;
			int t90 = qc::VR_Blow (game::self (), h).ofs ();
			t1 = QF (t90);
			I (OFS_RETURN) = qc::VR_Blow (game::self (), h).ofs ();
			bi::sprintf (qstr::with_its_head_a_cut_not, E (QI (t1))->mh_kind, E (I (OFS_RETURN))->mh_part.bits ());
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_EH_NextCase (game::self ());
		}
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_et_case == 2.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			G->vr_et_at = qc::VR_ET_FaceWall (game::self (), 220.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			G->vr_et_flags = qc::VR_SP_Flags ();
			G->vr_et_w = qc::VR_ET_ThrowSword (game::self (),
			                                   WID_SWORD,
			                                   G->vr_et_at - (G->v_forward * 90.0f),
			                                   G->v_forward,
			                                   G->v_forward,
			                                   0.0f);
			G->vr_et_flags = 0.0f;
			qc::VR_ET_To (1.0f);
			QCPP_LEAVE ();
			return;
		}
		if (qc::VR_ET_Resolved (G->vr_et_w) != 0.0f)
		{
			t0 = (E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_LEVEL) &&
			     (E (G->vr_et_w)->vr_stick_embed == qk::AXESTICK_POINT) &&
			     QCPP_SEQ (E (G->vr_et_w)->model, qstr::progs_v_spear_mdl);
			bi::sprintf (qstr::a_thrown_spear_sticks_in_the,
			             E (G->vr_et_w)->vr_stick_kind,
			             E (G->vr_et_w)->vr_stick_embed,
			             E (G->vr_et_w)->vr_stick_depth,
			             E (G->vr_et_w)->model.bits ());
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_ET_NextCase ();
		}
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_et_case == 3.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			// (case 2 left you facing the wall from 220 units: the grunt was against it, the throw began in it)
			bi::setorigin (Ent (p), G->vr_eh_home);
			G->vr_et_m = qc::VR_ET_Grunt (110.0f);
			// (a thrown spear's blow, a sword's, kills a grunt outright: gibbed, no body to stay in)
			QSETF (G->vr_et_m, fld::max_health, 306047, 400.0f);
			QSETF (G->vr_et_m, fld::health, 306049, 400.0f);
			G->vr_sp_hp = E (G->vr_et_m)->health;
			G->vr_et_flags = qc::VR_SP_Flags ();
			QSETV (OFS_PARM0, qc::VR_ET_Chest (G->vr_et_m));
			F (OFS_PARM1) = 80.0f;
			F (OFS_PARM2) = 1.0f;
			QCPP_CALL (306059, 3, game::entrySelf<qc::VR_ET_SwordAt>);
			G->vr_et_w = game::Ent (I (OFS_RETURN));
			G->vr_et_flags = 0.0f;
			qc::VR_ET_To (1.0f);
			QCPP_LEAVE ();
			return;
		}
		if (qc::VR_ET_Resolved (G->vr_et_w) != 0.0f)
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_embed == AXESTICK_POINT, sprintf("a spear thrown at a grunt stays in it by its point (kind %g,
			t0 = qc::VR_AxeStick_InMonster (G->vr_et_w) && (E (G->vr_et_w)->vr_stick_embed == qk::AXESTICK_POINT);
			bi::sprintf (qstr::a_spear_thrown_at_a_grunt,
			             E (G->vr_et_w)->vr_stick_kind,
			             E (G->vr_et_w)->vr_stick_embed,
			             E (G->vr_et_w)->vr_stick_depth);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = E (G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (qstr::the_throw_hurt_it_g_damage, G->vr_sp_hp - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_ET_NextCase ();
		}
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_et_case == 4.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			// (the mock hand's grip closed, as VR_EH_Blow's: else the hand lets it fall)
			bi::localcmd (qstr::grabmain_nl);
			qc::VR_ET_To (1.0f);
			QCPP_LEAVE ();
			return;
		}
		if (((G->vr_et_s == 1.0f) &&
		     ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		         ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
		    (t > 0.100000001f))
		{
			float t91 = qc::VR_SP_Flags ();
			qc::VR_EH_Give (game::self (), WID_SWORD, t91);
			qc::VR_ET_To (6.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 6.0f) && (t > 0.200000003f))
		{
			t0 = (!qc::VR_HasOtherAmmo (game::self (), h) &&
			      (qc::WeaponIdToAmmoId (WID_SWORD, qc::VR_SP_Flags ()) == qk::AID_NONE)) &&
			     qc::VR_SP_InHand (Ent (p), h);
			t1 = qc::VR_HasOtherAmmo (game::self (), h);
			float t94 = qc::VR_SP_Flags ();
			F (OFS_RETURN) = qc::WeaponIdToAmmoId (WID_SWORD, t94);
			bi::sprintf (qstr::no_ammo_no_other_ammo_none, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			qc::VR_RevGrip_Flip (game::self (), h);
			qc::VR_ET_To (2.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 2.0f) && (t > 0.200000003f))
		{
			float t12 = (float)((int)((E (p)->weaponflags * (h != qk::cVR_OffHand)) +
			                          (E (p)->weaponflags2 * (h == qk::cVR_OffHand))) &
			                    (int)qk::QVR_WPNFLAG_REVGRIP);
			if (t12 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_SP_InHand (Ent (p), h);
			}
			qc::VR_Test_Check (float (t12 && F (OFS_RETURN)), qstr::the_flip_grip_reversed_still_the);
			qc::VR_RevGrip_Flip (game::self (), h);
			qc::VR_ET_To (3.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
		{
			qc::VR_Test_Check (float (!(float)((int)((E (p)->weaponflags * (h != qk::cVR_OffHand)) +
			                                         (E (p)->weaponflags2 * (h == qk::cVR_OffHand))) &
			                                   (int)qk::QVR_WPNFLAG_REVGRIP)),
			                   qstr::flipped_again_upright);
			qc::VR_EH_NextCase (game::self ());
		}
		QCPP_LEAVE ();
		return;
	}
	float t16 = G->vr_et_case == 5.0f;
	if (QI (t16))
	{
		F (OFS_RETURN) = qc::VR_FlatPlay (Ent (p));
	}
	if (t16 && F (OFS_RETURN))
	{
		if (G->vr_et_s == 0.0f)
		{
			// (back from the hall's obstacle 60 ahead of where you began)
			bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
			QSETV3 (p, fld::velocity, 306227, glm::vec3 (0.0f, 0.0f, 0.0f));
			float t95 = qc::VR_SP_Flags ();
			qc::VR_EH_Give (game::self (), WID_SWORD, t95);
			G->vr_et_m = qc::VR_ET_Grunt (52.0f);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			// (its body's front just past the spear at rest: its tip 32 ahead, the thrust 14 on)
			bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * 42.0f)) - glm::vec3 (0.0f, 0.0f, 1.0f));
			G->vr_sp_n = 0.0f;
			qc::VR_ET_To (1.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			qc::VR_Test_Check (qc::VR_SP_InHand (Ent (p), h), qstr::flat_screen_the_spear_held_in);
			G->vr_sp_hp = E (G->vr_et_m)->health;
			// (its "spear:" line: flat play's spear pose, a pole weapon's) // (the fire button's punch: a pole weapon
			bi::localcmd (qstr::vr_flatplay_status_nl_vr_flat);
			qc::VR_ET_To (2.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 2.0f) && (t > 0.899999976f))
		{
			// VR_Test_Check(vr_et_m.health < vr_sp_hp, sprintf("flat screen: its thrust hurts a grunt ahead (%g damage; it at %v, you at %v)", vr_sp_hp - vr_et_m.health, vr_e
			t16 = E (G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (qstr::flat_screen_its_thrust_hurts_a,
			             G->vr_sp_hp - E (G->vr_et_m)->health,
			             E (G->vr_et_m)->origin,
			             E (p)->origin);
			qc::VR_Test_Check (t16, game::Str (QI (F (OFS_RETURN))));
			t16 = w != G->world.ofs () || qc::VR_SP_InHand (Ent (p), h);
			bi::sprintf (qstr::the_spear_stuck_in_it_or,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t16, game::Str (QI (F (OFS_RETURN))));
			if (w != G->world.ofs ())
			{
				bi::dprint (qstr::spear_flat_thrust_stuck_pulling_nl);
			}
			qc::VR_ET_To (3.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 3.0f) && (w != G->world.ofs ()) && (t > 0.75f) && (G->vr_sp_n < 8.0f))
		{
			// (a fresh press of the fire button pulls a stuck blade: VR_Embed_FlatPull)
			bi::localcmd (qstr::attack_nl);
			G->vr_sp_n = G->vr_sp_n + 1.0f;
			qc::VR_ET_To (7.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 7.0f) && (t > 0.100000001f))
		{
			// (let go: the next press is a fresh one)
			bi::localcmd (qstr::attack_nl_2);
			qc::VR_ET_To (3.0f);
			QCPP_LEAVE ();
			return;
		}
		if (G->vr_et_s == 3.0f && ((w == G->world.ofs ()) || (G->vr_sp_n >= 8.0f)) && (t > 0.75f))
		{
			t16 = w == G->world.ofs () && qc::VR_SP_InHand (Ent (p), h);
			bi::sprintf (qstr::flat_screen_out_g_presses_back, G->vr_sp_n);
			qc::VR_Test_Check (t16, game::Str (QI (F (OFS_RETURN))));
			// (B: no other ammo, so the grip flips)
			bi::localcmd (qstr::impulse_43_nl);
			qc::VR_ET_To (4.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 4.0f) && (t > 0.300000012f))
		{
			float t24 = (float)((int)((E (p)->weaponflags * (h != qk::cVR_OffHand)) +
			                          (E (p)->weaponflags2 * (h == qk::cVR_OffHand))) &
			                    (int)qk::QVR_WPNFLAG_REVGRIP);
			if (t24 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_SP_InHand (Ent (p), h);
			}
			qc::VR_Test_Check (float (t24 && F (OFS_RETURN)), qstr::flat_screen_b_flips_its_grip);
			bi::localcmd (qstr::impulse_43_nl);
			qc::VR_ET_To (5.0f);
			QCPP_LEAVE ();
			return;
		}
		if ((G->vr_et_s == 5.0f) && (t > 0.300000012f))
		{
			qc::VR_Test_Check (float (!(float)((int)((E (p)->weaponflags * (h != qk::cVR_OffHand)) +
			                                         (E (p)->weaponflags2 * (h == qk::cVR_OffHand))) &
			                                   (int)qk::QVR_WPNFLAG_REVGRIP)),
			                   qstr::flat_screen_b_again_upright);
			qc::VR_ET_NextCase ();
		}
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_et_case == 5.0f) && !qc::VR_FlatPlay (Ent (p)))
	{
		qc::VR_ET_NextCase ();
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_et_case == 6.0f) || (G->vr_et_case == 7.0f))
	{
		if (qc::VR_FlatPlay (Ent (p)) != 0.0f)
		{
			qc::VR_ET_NextCase ();
			QCPP_LEAVE ();
			return;
		}
		float lance = G->vr_et_case == 7.0f;
		int what = lance != 0.0f ? qstr::the_lance.id () : qstr::the_spear.id ();
		// (the body meets the line 0.3 of the way out: its head, from 0.55 or 0.73, passes it by)
		G->vr_eh_along = 0.300000012f;
		if (lance != 0.0f)
		{
			G->vr_eh_flags = 0.0f;
			int inst = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
			if (((G->vr_et_s == 2.0f) && (inst != G->world.ofs ()) &&
			     (((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_LIGHTNING)) &&
			    !qc::DW_LanceHeld (game::self (), h))
			{
				// (the lightning gun's record as the Lance: vr_ad_test 207's)
				QSETF (inst, fld::wi_dwvar, 306454, qc::DW_VariantFor (WID_LIGHTNING));
			}
		}
		if (G->vr_et_s == 0.0f)
		{
			G->vr_sp_hp = 0.0f;
			G->vr_wound_lastkind = 0.0f;
		}
		if ((G->vr_et_s == 2.0f) && (G->vr_sp_hp == 0.0f))
		{
			G->vr_sp_hp = E (G->vr_et_m)->health;
		}
		G->vr_eh_ahead = 34.0f;
		if (qc::VR_EH_Blow (lance != 0.0f ? WID_LIGHTNING : WID_SWORD, 6.0f, 0.0f, 1.0f, t) != 0.0f)
		{
			int b = qc::VR_Blow (game::self (), h).ofs ();
			float ternary_77511 = lance != 0.0f ? qc::DW_LanceHeld (game::self (), h) : qc::VR_SP_InHand (Ent (p), h);
			F (OFS_RETURN) = qc::VR_PoleHeld (game::self (), h);
			bi::sprintf (qstr::s_in_the_hand_a_pole, what, F (OFS_RETURN));
			qc::VR_Test_Check (ternary_77511, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(b.mh_kind == VR_MKIND_POMMEL && b.mh_part == "the shaft", sprintf("%s's swing landed with its shaft, a blunt blow (kind %g, %s, %.2f of the line)"
			t28 = (E (b)->mh_kind == qk::VR_MKIND_POMMEL) && QCPP_SEQ (E (b)->mh_part, qstr::the_shaft);
			bi::sprintf (qstr::s_s_swing_landed_with_its, what, E (b)->mh_kind, E (b)->mh_part.bits (), E (b)->mh_c_f);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			t28 = E (G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (qstr::its_shaft_hurts_a_grunt_g, G->vr_sp_hp - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (w == G->world.ofs ()), qstr::the_shaft_s_blow_leaves_nothing);
			t28 = (G->vr_wound_lastkind - qbi::floor (G->vr_wound_lastkind)) == 0.5f;
			bi::sprintf (qstr::its_wound_a_blunt_blow_s, G->vr_wound_lastkind);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			G->vr_eh_ahead = 0.0f;
			qc::VR_EH_NextCase (game::self ());
		}
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_et_case == 8.0f)
	{
		if (qc::VR_FlatPlay (Ent (p)) != 0.0f)
		{
			qc::VR_ET_NextCase ();
			QCPP_LEAVE ();
			return;
		}
		if (G->vr_et_s == 0.0f)
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			G->vr_et_m = qc::VR_ET_Grunt (110.0f);
			// (as case 3: a body to stay in)
			QSETF (G->vr_et_m, fld::max_health, 306559, 400.0f);
			QSETF (G->vr_et_m, fld::health, 306561, 400.0f);
			// (run1 .. run8, stand1, stand5)
			QSETF (G->vr_et_m, fld::frame, 306569, G->vr_sp_k < 8.0f ? qk::VR_SP_RUN1 + G->vr_sp_k : (G->vr_sp_k - 8.0f) * 4.0f);
			// (no AI step of its own: its spawn's start would set its frame, at a random time)
			QSETI (G->vr_et_m, fld::think, 306571, game::Fn (fnum::SUB_Null));
			QSETF (G->vr_et_m, fld::nextthink, 306574, G->time + 1.0f);
			QSETF (G->vr_et_m,
			       fld::angles_y,
			       306584,
			       E (G->vr_et_m)->angles.y + (((G->vr_sp_k - (3.0f * qbi::floor (G->vr_sp_k / 3.0f))) - 1.0f) * 35.0f));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			QSETV (OFS_RETURN, qc::VR_ET_Chest (G->vr_et_m));
			glm::vec3 aim = QV (OFS_RETURN) +
			                ((G->v_right * ((G->vr_sp_k - (5.0f * qbi::floor (G->vr_sp_k / 5.0f))) - 2.0f)) * 2.5f);
			G->vr_et_flags = qc::VR_SP_Flags ();
			G->vr_et_w = qc::VR_ET_SwordAt (game::self (), aim, 80.0f, 1.0f);
			G->vr_et_flags = 0.0f;
			qc::VR_ET_To (1.0f);
			QCPP_LEAVE ();
			return;
		}
		t28 = G->vr_et_s == 1.0f;
		if (QI (t28))
		{
			F (OFS_RETURN) = qc::VR_ET_Resolved (G->vr_et_w);
		}
		if (t28 && F (OFS_RETURN))
		{
			float inIt = qc::VR_AxeStick_InMonster (G->vr_et_w) && (E (G->vr_et_w)->vr_stick_embed == qk::AXESTICK_POINT);
			G->vr_sp_stuck = G->vr_sp_stuck + inIt;
			t28 = G->vr_sp_k + 1.0f;
			int ternary_77517 = inIt != 0.0f ? qstr::stuck_in_the_grunt.id () : qstr::did_not_stay_in_it.id ();
			bi::dprint (bi::sprintf (qstr::embedspear_throw_g_frame_g_s,
			                         t28,
			                         E (G->vr_et_m)->frame,
			                         ternary_77517,
			                         E (G->vr_et_w)->vr_stick_kind,
			                         E (G->vr_et_w)->vr_stick_embed,
			                         E (G->vr_et_w)->vr_stick_depth));
			G->vr_sp_k = G->vr_sp_k + 1.0f;
			qc::VR_ET_Clean ();
			if (G->vr_sp_k < qk::VR_SP_THROWS)
			{
				qc::VR_ET_To (0.0f);
				QCPP_LEAVE ();
				return;
			}
			t28 = G->vr_sp_stuck == qk::VR_SP_THROWS;
			bi::sprintf (qstr::g_of_g_straight_throws_at, G->vr_sp_stuck, qk::VR_SP_THROWS);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			G->vr_sp_stuck = 0.0f;
			G->vr_sp_k = 0.0f;
			qc::VR_ET_NextCase ();
		}
		QCPP_LEAVE ();
		return;
	}
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
