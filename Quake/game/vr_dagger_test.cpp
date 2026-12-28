// vr_dagger_test.cpp -- the game code of QuakeC's vr_dagger_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_dagger_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DG_Flags = 4260;
constexpr int VR_DG_Begin = 4261;
constexpr int VR_DG_Frame = 4262;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_dagger_s_swing_at_6 {59823}; // "a dagger's swing at 6 m/s hurts a grunt (%g damage)"
constexpr game::StrImm a_dagger_thrown_at_a_grunt {59832}; // "a dagger thrown at a grunt sticks in it (kind %g, how %g,..."
constexpr game::StrImm a_s_s_stab_at_6 {59827}; // "a %s's stab at 6 m/s is stuck by its point (depth %.1f un..."
constexpr game::StrImm a_second_gib_is_not_taken {59841}; // "a second gib is not taken (blade full: one at most)"
constexpr game::StrImm a_second_gib_is_taken_as {59842}; // "a second gib is taken, as before"
constexpr game::StrImm a_thrown_dagger_sticks_in_the {59831}; // "a thrown dagger sticks in the wall (kind %g, how %g, dept..."
constexpr game::StrImm dagger {59825}; // "dagger"
constexpr game::StrImm embeddagger {59822}; // "embeddagger"
constexpr game::StrImm flat_screen_its_swing_hurts_a {59835}; // "flat screen: its swing hurts a grunt ahead (%g damage)"
constexpr game::StrImm flat_screen_the_dagger_held_in {59834}; // "flat screen: the dagger held in the main hand (holds %g, ..."
constexpr game::StrImm grabmain_nl {59145}; // "+grabmain\n"
constexpr game::StrImm its_blow_dealt_g_damage {59828}; // "its blow dealt %g damage"
constexpr game::StrImm knight_s_sword {59826}; // "knight's sword"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_v_dagger_mdl {53585}; // "progs/v_dagger.mdl"
constexpr game::StrImm s_a_head_skewered {59837}; // "%s: a head skewered"
constexpr game::StrImm s_a_limb_skewered {59843}; // "%s: a limb skewered"
constexpr game::StrImm s_the_head_s_middle_1f {59839}; // "%s: the head's middle %.1f from the tip (wanted %.1f); %...."
constexpr game::StrImm s_the_limb_s_middle_1f {59844}; // "%s: the limb's middle %.1f from the tip (wanted %.1f); %...."
constexpr game::StrImm sword {59838}; // "sword"
constexpr game::StrImm the_dagger_is_still_in_the {59824}; // "the dagger is still in the hand (holds %g, kind %g)"
constexpr game::StrImm the_dagger_s_blade_a_held {59830}; // "the dagger's blade (a held stab's reach in) is a third of..."
constexpr game::StrImm the_dagger_still_in_the_hand {59836}; // "the dagger still in the hand (holds %g)"
constexpr game::StrImm the_stuck_blade_is_the_dagger {59829}; // "the stuck blade is the dagger (%s)"
constexpr game::StrImm the_throw_hurt_it_g_damage {59833}; // "the throw hurt it (%g damage)"
constexpr game::StrImm timed_out_case_g_state_g {59521}; // "timed out: case %g state %g"
constexpr game::StrImm vr_embed {51991}; // "vr_embed"
constexpr game::StrImm vr_embed_skewer_most {52079}; // "vr_embed_skewer_most"
constexpr game::StrImm vr_flat_punch_main_nl {59498}; // "vr_flat_punch main\n"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm well_short_of_the_hilt_0f {59840}; // "well short of the hilt: %.0f%% of the line from it"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dagger_test.qc:20
float VR_DG_Flags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DG_Flags);
	// float() VR_DG_Flags = { return VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); };
	return qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
}

// vr_dagger_test.qc:23
void VR_DG_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DG_Begin);
	float ternary;
	bool t0;
	// VR_Test_BeginFlags("embeddagger", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::embeddagger, qk::VR_TEST_LOUD);
	// cvar_set("vr_knockdown", "0"); // (as test 7: a blow's chance of one takes the body from the hand)
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0"); // (as test 11: a blow's own chance of a stagger moves the body off the stab)
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	// vr_et_on = 40;
	G->vr_et_on = 40.0f;
	// vr_et_case = VR_FlatPlay(VR_Player()) ? 5 : 0; // (flat-screen play: its swing alone)
	t0 = qc::VR_FlatPlay (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ()))) != 0.0f;
	if (t0)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_et_case = ternary;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_dagger_test.qc:35
void VR_DG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DG_Frame);
	float t9 = F (77538); // (read before written on a path: the VM's slot)
	float t25 = F (77554); // (read before written on a path: the VM's slot)
	float t45 = F (85306); // (read before written on a path: the VM's slot)
	float t, h, ternary, kind, stuck, depth, ternary_77509, blade, ternary_77511, k, dag, want, ternary_77515,
	    ternary_77516, len, back, len2, back2, shift, ternary_77527, t0, t1, t4, t13, t20, t28, t33;
	int p, w, name, ternary_77506, g_, ternary_77520, ternary_77521, g__77522, ternary_77525, ternary_77528;
	glm::vec3 v0;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = qk::cVR_MainHand;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// if(t > VR_ET_GIVEUP)
	if (t > qk::VR_ET_GIVEUP)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		// VR_EH_NextCase();
		qc::VR_EH_NextCase (game::self ());
		// return;
		return;
	}
	// if(vr_et_case <= 2 && vr_et_m != world && vr_et_m.health > 0)
	t1 = G->vr_et_m != G->world;
	t0 = (G->vr_et_case <= 2.0f) && t1;
	if (QI (t0))
	{
		t1 = E (G->vr_et_m)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// vr_et_m.nextthink = time + 0.5; // (the body stands where it is, its blow's anger put off: as test 7's)
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// vr_eh_flags = (vr_et_case == 2 || vr_et_case == 7) ? 0 : VR_DG_Flags(); // (VR_EH_Blow's give; VR_EH_NextCase clears it)
	if ((G->vr_et_case == 2.0f) || (G->vr_et_case == 7.0f))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VR_DG_Flags ();
	}
	G->vr_eh_flags = ternary;
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// if(VR_EH_Blow(WID_SWORD, 6, 0, TRUE, t))
		t0 = qc::VR_EH_Blow (13.0f, 6.0f, 0.0f, 1.0f, t) != 0.0f;
		if (QI (t0))
		{
			// float kind = VR_ADMelee_Kind(VRGetEntWeaponFlags(p, h));
			kind = qc::VR_ADMelee_Kind (
			    (E (p)->weaponflags * (h != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (h == qk::cVR_OffHand)));
			// VR_Test_Check(vr_et_m.health < vr_et_m.max_health, sprintf("a dagger's swing at 6 m/s hurts a grunt (%g damage)",
			t4 = E (G->vr_et_m)->health < E (G->vr_et_m)->max_health;
			// vr_et_m.max_health - vr_et_m.health));
			bi::sprintf (qstr::a_dagger_s_swing_at_6, E (G->vr_et_m)->max_health - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(w != world || (VRGetEntWeapon(p, h) == WID_SWORD && kind == VR_SWORDKIND_DAGGER),
			t4 = w != G->world.ofs ();
			if (!QI (t4))
			{
				t9 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 13.0f;
				t9 = t9 && (kind == qk::VR_SWORDKIND_DAGGER);
			}
			t4 = t4 || t9;
			// sprintf("the dagger is still in the hand (holds %g, kind %g)", VRGetEntWeapon(p, h), kind));
			bi::sprintf (qstr::the_dagger_is_still_in_the,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)),
			             kind);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 1 || vr_et_case == 2)
	t13 = G->vr_et_case == 2.0f;
	if ((G->vr_et_case == 1.0f) || t13)
	{
		// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
		t4 = qc::VR_EH_Blow (13.0f, 6.0f, 0.0f, 0.0f, t) != 0.0f;
		if (QI (t4))
		{
			// string name = vr_et_case == 1 ? "dagger" : "knight's sword";
			if (G->vr_et_case == 1.0f)
			{
				ternary_77506 = qstr::dagger.id ();
			}
			else
			{
				ternary_77506 = qstr::knight_s_sword.id ();
			}
			name = ternary_77506;
			// float stuck = w != world && VR_AxeStick_InMonster(w) && w.vr_stick_embed == AXESTICK_POINT;
			stuck = (w != G->world.ofs () && qc::VR_AxeStick_InMonster (Ent (w))) &&
			        E (w)->vr_stick_embed == qk::AXESTICK_POINT;
			// float depth = w != world ? w.vr_stick_depth : 0;
			if (w != G->world.ofs ())
			{
				ternary_77509 = E (w)->vr_stick_depth;
			}
			else
			{
				ternary_77509 = 0.0f;
			}
			depth = ternary_77509;
			// float blade = w != world ? w.vr_stick_bladelen : 0;
			if (w != G->world.ofs ())
			{
				ternary_77511 = E (w)->vr_stick_bladelen;
			}
			else
			{
				ternary_77511 = 0.0f;
			}
			blade = ternary_77511;
			// VR_Test_Check(stuck, sprintf("a %s's stab at 6 m/s is stuck by its point (depth %.1f units)", name, depth));
			bi::sprintf (qstr::a_s_s_stab_at_6, name, depth);
			qc::VR_Test_Check (stuck, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_et_m.health < vr_et_m.max_health, sprintf("its blow dealt %g damage", vr_et_m.max_health - vr_et_m.health));
			t4 = E (G->vr_et_m)->health < E (G->vr_et_m)->max_health;
			t13 = E (G->vr_et_m)->max_health - E (G->vr_et_m)->health;
			bi::sprintf (qstr::its_blow_dealt_g_damage, t13);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			// if(vr_et_case == 1)
			if (G->vr_et_case == 1.0f)
			{
				// VR_Test_Check(w == world || w.model == "progs/v_dagger.mdl", sprintf("the stuck blade is the dagger (%s)", w.model));
				t4 = w == G->world.ofs () || QCPP_SEQ (E (w)->model, qstr::progs_v_dagger_mdl);
				bi::sprintf (qstr::the_stuck_blade_is_the_dagger, E (w)->model.bits ());
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
				// vr_dg_blade = blade;
				G->vr_dg_blade = blade;
				// else if(stuck)
			}
			else if (stuck != 0.0f)
			{
				// VR_Test_Check(vr_dg_blade > blade * 0.25 && vr_dg_blade < blade * 0.45, sprintf("the dagger's blade (a held stab's "
				// (under half since bladeone 2da0836853: a stab's blade counts from the weapon's own bl_from, and his dagger blade
				// shape f05a5ab42d starts it at 0.05 of the hand-to-tip line, by the hand, the sword's past its guard (0.27):
				// 9.2 units of 20.3, 0.45; before, 6.9 of 21.0)
				t4 = G->vr_dg_blade > (blade * 0.25f) && G->vr_dg_blade < (blade * 0.5f);
				// "reach in) is a third of the sword's: %.1f units of %.1f", vr_dg_blade, blade));
				bi::sprintf (qstr::the_dagger_s_blade_a_held, G->vr_dg_blade, blade);
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			}
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 3)
	if (G->vr_et_case == 3.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall (game::self (), 220.0f);
			// makevectors('0 1 0' * p.v_viewangle_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
			// vr_et_flags = VR_DG_Flags();
			G->vr_et_flags = qc::VR_DG_Flags ();
			// vr_et_w = VR_ET_ThrowSword(WID_SWORD, vr_et_at - v_forward * 90, v_forward, v_forward, FALSE);
			G->vr_et_w = qc::VR_ET_ThrowSword (game::self (),
			                                   13.0f,
			                                   G->vr_et_at - (G->v_forward * 90.0f),
			                                   G->v_forward,
			                                   G->v_forward,
			                                   0.0f);
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t4 = qc::VR_ET_Resolved (G->vr_et_w) != 0.0f;
		if (QI (t4))
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_LEVEL && vr_et_w.model == "progs/v_dagger.mdl",
			t4 = E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_LEVEL &&
			     QCPP_SEQ (E (G->vr_et_w)->model, qstr::progs_v_dagger_mdl);
			// vr_et_w.vr_stick_embed, vr_et_w.vr_stick_depth, vr_et_w.model));
			bi::sprintf (qstr::a_thrown_dagger_sticks_in_the,
			             E (G->vr_et_w)->vr_stick_kind,
			             E (G->vr_et_w)->vr_stick_embed,
			             E (G->vr_et_w)->vr_stick_depth,
			             E (G->vr_et_w)->model.bits ());
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			// if(vr_et_w.vr_stick_embed == AXESTICK_POINT)
			if (E (G->vr_et_w)->vr_stick_embed == qk::AXESTICK_POINT)
			{
				// VR_ET_CheckTip(vr_et_w);
				qc::VR_ET_CheckTip (G->vr_et_w);
			}
			// VR_ET_NextCase();
			qc::VR_ET_NextCase ();
		}
		// return;
		return;
	}
	// if(vr_et_case == 4)
	if (G->vr_et_case == 4.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_et_m = VR_ET_Grunt(110);
			G->vr_et_m = qc::VR_ET_Grunt (110.0f);
			// vr_dg_hp = vr_et_m.health;
			G->vr_dg_hp = E (G->vr_et_m)->health;
			// vr_et_flags = VR_DG_Flags();
			G->vr_et_flags = qc::VR_DG_Flags ();
			// vr_et_w = VR_ET_SwordAt(VR_ET_Chest(vr_et_m), 80, TRUE);
			QSETV (OFS_PARM0, qc::VR_ET_Chest (G->vr_et_m));
			F (OFS_PARM1) = 80.0f;
			F (OFS_PARM2) = 1.0f;
			QCPP_CALL (305284, 3, qct::VR_ET_SwordAt);
			G->vr_et_w = Ent (I (OFS_RETURN));
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t4 = qc::VR_ET_Resolved (G->vr_et_w) != 0.0f;
		if (QI (t4))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w), sprintf("a dagger thrown at a grunt sticks in it (kind %g, how %g, depth %.1f)",
			F (OFS_RETURN) = qc::VR_AxeStick_InMonster (G->vr_et_w);
			// vr_et_w.vr_stick_kind, vr_et_w.vr_stick_embed, vr_et_w.vr_stick_depth));
			t4 = F (OFS_RETURN);
			bi::sprintf (qstr::a_dagger_thrown_at_a_grunt,
			             E (G->vr_et_w)->vr_stick_kind,
			             E (G->vr_et_w)->vr_stick_embed,
			             E (G->vr_et_w)->vr_stick_depth);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_et_m.health < vr_dg_hp, sprintf("the throw hurt it (%g damage)", vr_dg_hp - vr_et_m.health));
			t4 = E (G->vr_et_m)->health < G->vr_dg_hp;
			bi::sprintf (qstr::the_throw_hurt_it_g_damage, G->vr_dg_hp - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase ();
		}
		// return;
		return;
	}
	// if(vr_et_case == 5 && VR_FlatPlay(p))
	if (G->vr_et_case == 5.0f && qc::VR_FlatPlay (Ent (p)))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_EH_Give(WID_SWORD, VR_DG_Flags());
			F (OFS_RETURN) = qc::VR_DG_Flags ();
			qc::VR_EH_Give (game::self (), 13.0f, F (OFS_RETURN));
			// vr_et_m = VR_ET_Grunt(34);
			G->vr_et_m = qc::VR_ET_Grunt (34.0f);
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && t > 0.3)
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			// float k = VR_ADMelee_Kind(VRGetEntWeaponFlags(p, h));
			k = qc::VR_ADMelee_Kind (
			    (E (p)->weaponflags * (h != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (h == qk::cVR_OffHand)));
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD && k == VR_SWORDKIND_DAGGER, sprintf("flat screen: the dagger held in "
			t20 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 13.0f;
			t20 = t20 && (k == qk::VR_SWORDKIND_DAGGER);
			// "the main hand (holds %g, kind %g)", VRGetEntWeapon(p, h), k));
			bi::sprintf (qstr::flat_screen_the_dagger_held_in,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)),
			             k);
			qc::VR_Test_Check (t20, game::Str (QI (F (OFS_RETURN))));
			// vr_dg_hp = vr_et_m.health;
			G->vr_dg_hp = E (G->vr_et_m)->health;
			// localcmd("vr_flat_punch main\n");
			bi::localcmd (qstr::vr_flat_punch_main_nl);
			// VR_ET_To(2);
			qc::VR_ET_To (2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && (vr_et_m.health < vr_dg_hp || t > 2.5))
		t20 = G->vr_et_s == 2.0f;
		if (QI (t20))
		{
			t25 = (E (G->vr_et_m)->health < G->vr_dg_hp) || (t > 2.5f);
		}
		if (t20 && t25)
		{
			// VR_Test_Check(vr_et_m.health < vr_dg_hp, sprintf("flat screen: its swing hurts a grunt ahead (%g damage)",
			t20 = E (G->vr_et_m)->health < G->vr_dg_hp;
			// vr_dg_hp - vr_et_m.health));
			bi::sprintf (qstr::flat_screen_its_swing_hurts_a, G->vr_dg_hp - E (G->vr_et_m)->health);
			qc::VR_Test_Check (t20, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD, sprintf("the dagger still in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t28 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 13.0f;
			bi::sprintf (qstr::the_dagger_still_in_the_hand,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase ();
		}
		// return;
		return;
	}
	// if((vr_et_case == 6 || vr_et_case == 7) && !VR_FlatPlay(p))
	t33 = G->vr_et_case == 7.0f;
	t28 = (G->vr_et_case == 6.0f) || t33;
	if (QI (t28))
	{
		t33 = !qc::VR_FlatPlay (Ent (p));
	}
	if (t28 && t33)
	{
		// float dag = vr_et_case == 6;
		dag = G->vr_et_case == 6.0f;
		// float want = cvar_hget(cvarh_vr_embed_skewer_depth) * (dag ? 0.5 : 1);
		t33 = qbi::cvar_hget (G->cvarh_vr_embed_skewer_depth);
		if (dag != 0.0f)
		{
			ternary_77515 = 0.5f;
		}
		else
		{
			ternary_77515 = 1.0f;
		}
		want = t33 * ternary_77515;
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// cvar_set("vr_embed", "1");
			bi::cvar_set (qstr::vr_embed, qstr::n1);
			// cvar_set("vr_embed_skewer_most", "3");
			bi::tune_set (qstr::vr_embed_skewer_most, qstr::n3);
			// localcmd("+grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VR_ET_To(10);
			qc::VR_ET_To (10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && VR_HandGrabUtil_IsHandGrabbing(p, h))
		t28 = G->vr_et_s == 10.0f;
		if (QI (t28))
		{
			t33 = E (p)->vrbits0;
			t45 = ((!(!(float)((int)t33 & 8))) * (h != qk::cVR_OffHand)) +
			      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
		}
		if (t28 && t45)
		{
			// VR_EH_Give(WID_SWORD, dag ? VR_DG_Flags() : 0);
			if (dag != 0.0f)
			{
				t28 = qc::VR_DG_Flags ();
				ternary_77516 = t28;
			}
			else
			{
				ternary_77516 = 0.0f;
			}
			qc::VR_EH_Give (game::self (), 13.0f, ternary_77516);
			// VR_Blow(h).mh_far = '0 0 0';
			I (OFS_RETURN) = qc::VR_Blow (game::self (), h).ofs ();
			Ent (I (OFS_RETURN)).set (&qfields::mh_far, glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_Blow(h).mh_far != '0 0 0')
		t28 = G->vr_et_s == 1.0f;
		if (QI (t28))
		{
			v0 = E (qc::VR_Blow (game::self (), h))->mh_far;
			t33 = qvne (v0, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (t28 && t33)
		{
			// makevectors(p.v_angle);
			bi::makevectors (E (p)->v_angle);
			// vr_ets_g[0] = VR_ETS_Head(p, VR_ETS_OnLine(0));
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_ets_g[0] = qc::VR_ETS_Head (Ent (p), QV (OFS_RETURN)).ofs ();
			// vr_ets_g[1] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_ets_g[1] = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN)).ofs ();
			// vr_ets_g[1].vr_prop_mass = 12.4; // (a soldier's leg)
			Ent (G->vr_ets_g[1]).set (&qfields::vr_prop_mass, 12.3999996f);
			// vr_ets_g[2] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_ets_g[2] = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN)).ofs ();
			// VR_ET_To(2);
			qc::VR_ET_To (2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && vr_ets_g[0].takedamage && vr_ets_g[1].takedamage && vr_ets_g[2].takedamage)
		t28 = (G->vr_et_s == 2.0f) && E (G->vr_ets_g[0])->takedamage;
		t28 = t28 && E (G->vr_ets_g[1])->takedamage;
		if (t28 && E (G->vr_ets_g[2])->takedamage)
		{
			// entity g = vr_ets_g[0];
			g_ = G->vr_ets_g[0];
			// VR_ETS_PutOn(g, 0);
			qc::VR_ETS_PutOn (Ent (g_), 0.0f);
			// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
			qc::VR_ETS_Blow (Ent (p), Ent (g_), qk::VR_MKIND_STAB, 6.0f);
			// float len = VR_Skewer_Line(g);
			len = qc::VR_Skewer_Line (Ent (g_));
			// float back = VR_Skewer_Back(g, len);
			back = qc::VR_Skewer_Back (Ent (g_), len);
			// VR_Test_Check(g.vr_skewer_p == p, sprintf("%s: a head skewered", dag ? "dagger" : "sword"));
			t28 = E (g_)->vr_skewer_p.ofs () == p;
			if (dag != 0.0f)
			{
				ternary_77520 = qstr::dagger.id ();
			}
			else
			{
				ternary_77520 = qstr::sword.id ();
			}
			bi::sprintf (qstr::s_a_head_skewered, ternary_77520);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(fabs(back - want) < 0.5, sprintf("%s: the head's middle %.1f from the tip (wanted %.1f); %.1f from the hilt end of the blade's line (%.1f long)",
			t28 = qbi::fabs (back - want) < 0.5f;
			// dag ? "dagger" : "sword", back, want, len - back, len));
			if (dag != 0.0f)
			{
				ternary_77521 = qstr::dagger.id ();
			}
			else
			{
				ternary_77521 = qstr::sword.id ();
			}
			bi::sprintf (qstr::s_the_head_s_middle_1f, ternary_77521, back, want, len - back, len);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(len - back > len * 0.5, sprintf("well short of the hilt: %.0f%% of the line from it", 100 * (len - back) / len));
			t28 = (len - back) > (len * 0.5f);
			bi::sprintf (qstr::well_short_of_the_hilt_0f, (100.0f * (len - back)) / len);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			// g = vr_ets_g[1];
			g_ = G->vr_ets_g[1];
			// VR_ETS_PutOn(g, 0);
			qc::VR_ETS_PutOn (Ent (g_), 0.0f);
			// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
			qc::VR_ETS_Blow (Ent (p), Ent (g_), qk::VR_MKIND_STAB, 6.0f);
			// if(dag)
			if (dag != 0.0f)
			{
				// VR_Test_Check(g.vr_skewer_p == world, "a second gib is not taken (blade full: one at most)");
				qc::VR_Test_Check (float (E (g_)->vr_skewer_p == G->world), qstr::a_second_gib_is_not_taken);
				// else
				// VR_Test_Check(g.vr_skewer_p == p, "a second gib is taken, as before");
			}
			else
			{
				qc::VR_Test_Check (float (E (g_)->vr_skewer_p.ofs () == p), qstr::a_second_gib_is_taken_as);
				// VR_ET_To(3);
			}
			qc::VR_ET_To (3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3)
		if (G->vr_et_s == 3.0f)
		{
			// if(vr_ets_g[0].vr_skewer_p == p)
			if (E (G->vr_ets_g[0])->vr_skewer_p.ofs () == p)
			{
				// remove(vr_ets_g[0]);
				bi::remove (Ent (G->vr_ets_g[0]));
			}
			// entity g = vr_ets_g[2];
			g__77522 = G->vr_ets_g[2];
			// if(dag && vr_ets_g[1].vr_skewer_p == p)
			t28 = dag != 0.0f;
			if (QI (t28))
			{
				t28 = E (G->vr_ets_g[1])->vr_skewer_p.ofs () == p;
			}
			if (dag && t28)
			{
				// remove(vr_ets_g[1]);
				bi::remove (Ent (G->vr_ets_g[1]));
			}
			// if(!dag)
			if (!QI (dag))
			{
				// g = vr_ets_g[1]; // (the sword: the limb that is on it)
				g__77522 = G->vr_ets_g[1];
			}
			// if(g.vr_skewer_p != p)
			if (E (g__77522)->vr_skewer_p.ofs () != p)
			{
				// VR_ETS_PutOn(g, 0);
				qc::VR_ETS_PutOn (Ent (g__77522), 0.0f);
				// g.vr_prop_mass = 12.4;
				Ent (g__77522).set (&qfields::vr_prop_mass, 12.3999996f);
				// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
				qc::VR_ETS_Blow (Ent (p), Ent (g__77522), qk::VR_MKIND_STAB, 6.0f);
			}
			// float len2 = VR_Skewer_Line(g);
			len2 = qc::VR_Skewer_Line (Ent (g__77522));
			// float back2 = VR_Skewer_Back(g, len2);
			back2 = qc::VR_Skewer_Back (Ent (g__77522), len2);
			// VR_Test_Check(g.vr_skewer_p == p, sprintf("%s: a limb skewered", dag ? "dagger" : "sword"));
			t28 = E (g__77522)->vr_skewer_p.ofs () == p;
			if (dag != 0.0f)
			{
				ternary_77525 = qstr::dagger.id ();
			}
			else
			{
				ternary_77525 = qstr::sword.id ();
			}
			bi::sprintf (qstr::s_a_limb_skewered, ternary_77525);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			// float shift = dag ? 0 : cvar_hget(cvarh_vr_embed_skewer_gap) * g.vr_skewer_slot;
			if (dag != 0.0f)
			{
				ternary_77527 = 0.0f;
			}
			else
			{
				ternary_77527 = qbi::cvar_hget (G->cvarh_vr_embed_skewer_gap) * E (g__77522)->vr_skewer_slot;
			}
			shift = ternary_77527;
			// VR_Test_Check(fabs(back2 - (want + shift)) < 0.5, sprintf("%s: the limb's middle %.1f from the tip (wanted %.1f); %.1f from the hilt end (%.1f long)",
			t28 = qbi::fabs (back2 - (want + shift)) < 0.5f;
			// dag ? "dagger" : "sword", back2, want + shift, len2 - back2, len2));
			if (dag != 0.0f)
			{
				ternary_77528 = qstr::dagger.id ();
			}
			else
			{
				ternary_77528 = qstr::sword.id ();
			}
			bi::sprintf (qstr::s_the_limb_s_middle_1f, ternary_77528, back2, want + shift, len2 - back2, len2);
			qc::VR_Test_Check (t28, game::Str (QI (F (OFS_RETURN))));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 5 && !VR_FlatPlay(p))
	if (G->vr_et_case == 5.0f && !qc::VR_FlatPlay (Ent (p)))
	{
		// VR_ET_NextCase();
		qc::VR_ET_NextCase ();
		// return;
		return;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DG_Flags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_DG_Flags ();
}
void VR_DG_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_DG_Begin ();
	QCPP_DONEG ();
}
void VR_DG_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DG_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
