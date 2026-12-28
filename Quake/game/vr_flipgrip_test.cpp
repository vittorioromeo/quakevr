// vr_flipgrip_test.cpp -- the game code of QuakeC's vr_flipgrip_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_flipgrip_test.h"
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
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FG_Grip = 4360;
constexpr int VR_FG_Spot = 4361;
constexpr int VR_FG_Lying = 4362;
constexpr int VR_FG_OffOnSpot = 4363;
constexpr int VR_FG_MainTakes = 4364;
constexpr int VR_FG_HelpCheck = 4365;
constexpr int VR_FG_SpotCheck = 4366;
constexpr int VR_FG_Begin = 4367;
constexpr int VR_FG_Frame = 4368;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_dagger_to_lie_on_the {60261}; // "a dagger to lie on the table"
constexpr game::StrImm an_upright_sword_s_downward_stab {60262}; // "an upright sword's downward stab is stuck in the grunt"
constexpr game::StrImm drawn_on_the_handle_1f_degrees {60268}; // "... drawn on the handle %.1f degrees from the real hand (..."
constexpr game::StrImm drawn_with_its_blade_where_it {60255}; // "... drawn with its blade where it was (cos %.2f)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flipgrip {60241}; // "flipgrip"
constexpr game::StrImm flipgrip_skip_case_6_the_hand {60265}; // "flipgrip: SKIP case 6: the hand held off the stuck handle..."
constexpr game::StrImm flipgrip_the_blade_not_pointing_down {60240}; // "flipgrip: (the blade not pointing down, line z %.2f: abov..."
constexpr game::StrImm flipgrip_the_closing_missed_the_stuck {60264}; // "flipgrip: the closing missed the stuck handle (the hand %..."
constexpr game::StrImm flipgrip_the_dagger_lying_at_v {60258}; // "flipgrip: the dagger lying at %v, its reversed hand point..."
constexpr game::StrImm flipgrip_the_hand_turned_for_the {60232}; // "flipgrip: the hand turned for the grip (its blade's line ..."
constexpr game::StrImm flipgrip_upright_s_s_off_hand {60234}; // "flipgrip: upright, %s's off hand drawn %.1f degrees from ..."
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59145}; // "+grabmain\n"
constexpr game::StrImm grabmain_nl_graboff_nl {60269}; // "-grabmain\n-graboff\n"
constexpr game::StrImm graboff_nl {59096}; // "-graboff\n"
constexpr game::StrImm graboff_nl_vr_mock_hand_to {60244}; // "-graboff\nvr_mock_hand_to main %v\nvr_mock_hand_aim main ..."
constexpr game::StrImm handed_off_the_off_hand_carries {60251}; // "handed off: the off hand carries the dagger by its hotspot"
constexpr game::StrImm held_s {60260}; // "... held %s"
constexpr game::StrImm its_blade_the_way_it_was {60252}; // "... its blade the way it was held (cos %.2f)"
constexpr game::StrImm its_blade_the_way_it_was_2 {60257}; // "... its blade the way it was held (cos %.3f)"
constexpr game::StrImm its_knuckles_away_from_you_its {60236}; // "... its knuckles away from you (its forward . yours %.2f)"
constexpr game::StrImm its_wrist_no_more_bent_than {60237}; // "... its wrist no more bent than upright (%.1f degrees fro..."
constexpr game::StrImm let_go_of_still_stuck_in {60263}; // "let go of: still stuck in the grunt"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm off_a_table_the_hand_s {60259}; // "off a table, the hand %s at its handle takes it by its ha..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm reset {59352}; // "reset"
constexpr game::StrImm reversed {54835}; // "reversed"
constexpr game::StrImm reversed_2 {60267}; // "... reversed"
constexpr game::StrImm reversed_its_blade_to_the_little {60254}; // "... reversed (its blade to the little finger's side)"
constexpr game::StrImm reversed_let_go_of_lying_about {60256}; // "reversed, let go of: lying about"
constexpr game::StrImm reversed_s_held_two_handed_the {60235}; // "reversed, %s held two-handed: the off hand on its grip tu..."
constexpr game::StrImm reversed_s_its_grip_hotspot_on {60238}; // "reversed, %s: its grip hotspot on the pommel's side of th..."
constexpr game::StrImm reversed_the_grip_hotspot_still_there {60246}; // "reversed: the grip hotspot still there (%g; was %g)"
constexpr game::StrImm s_the_off_hand_closed_on {60248}; // "%s: the off hand closed on its hotspot holds it two-handed"
constexpr game::StrImm still_held_blade_down_line_cos {60249}; // "... still held blade down (line cos %.2f against upright,..."
constexpr game::StrImm the_blade_pointing_down_line_z {60239}; // "... the blade pointing down (line z %.2f): above the main..."
constexpr game::StrImm the_dagger {60243}; // "the dagger"
constexpr game::StrImm the_hand_turned_for_the_other {60266}; // "the hand turned for the other grip closes on the stuck sw..."
constexpr game::StrImm the_hold_turned_the_blade_as {60250}; // "... the hold turned the blade as upright (cos %.2f to the..."
constexpr game::StrImm the_knight_s_sword {60242}; // "the knight's sword"
constexpr game::StrImm the_main_hand_turned_for_the {60253}; // "the main hand turned for the other grip takes the carried..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_case_g_state_g {59521}; // "timed out: case %g state %g"
constexpr game::StrImm turned_with_the_blade_at_v {60247}; // "... turned with the blade: at %v from the hand (%v upright)"
constexpr game::StrImm upright {54836}; // "upright"
constexpr game::StrImm upright_s_s_grip_hotspot_g {60245}; // "upright: %s's grip hotspot (%g) at %v from the hand"
constexpr game::StrImm vr_embed_probe {59351}; // "vr_embed_probe"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_mock_hand_aim_main_v {59146}; // "vr_mock_hand_aim main %v\n"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_mock_hand_to_main_v {58884}; // "vr_mock_hand_to main %v\n"
constexpr game::StrImm vr_mock_hand_to_main_v_2 {60233}; // "vr_mock_hand_to main %v\n+grabmain\n"
constexpr game::StrImm vr_mock_hand_to_off_v {59450}; // "vr_mock_hand_to off %v\n"
constexpr game::StrImm vr_mock_hand_to_off_v_2 {60230}; // "vr_mock_hand_to off %v\n+graboff\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flipgrip_test.qc:34
float VR_FG_Grip (Ent self)
{
	const FnFrame frame (fnum::VR_FG_Grip);
	// float() VR_FG_Grip = { return VRGetEntWeaponFlags(self, cVR_MainHand); };
	return self->weaponflags + (self->weaponflags2 * 0.0f);
}

// vr_flipgrip_test.qc:38
float VR_FG_Spot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Spot);
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		if (bi::weaponhotspotinfo (self, qk::cVR_MainHand, i, 0.0f) >= 1.0f)
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_flipgrip_test.qc:51
Ent VR_FG_Lying (Ent self, glm::vec3 xAt, glm::vec3 xLine)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Lying);
	int d = qc::VR_RG_DaggerAt (self, xAt, xLine, glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
	if (d != G->world.ofs ())
	{
		Ent (d).set (&qfields::vr_rigid, 0.0f);
		Ent (d).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (d).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (d).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	return Ent (d);
}

// vr_flipgrip_test.qc:65
float VR_FG_OffOnSpot (Ent self, float s, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_OffOnSpot);
	if (G->vr_et_s == s)
	{
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v, bi::weaponhotspot (self, qk::cVR_MainHand, G->vr_fg_spot)));
		qc::VR_ET_To (s + 1.0f);
		return 0.0f;
	}
	if ((G->vr_et_s == (s + 1.0f)) && (t > 0.200000003f))
	{
		bi::localcmd (
		    bi::sprintf (qstr::vr_mock_hand_to_off_v_2, bi::weaponhotspot (self, qk::cVR_MainHand, G->vr_fg_spot)));
		qc::VR_ET_To (s + 2.0f);
		return 0.0f;
	}
	if ((G->vr_et_s == (s + 2.0f)) && (!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) || (t > 1.0f)))
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_flipgrip_test.qc:88
float VR_FG_MainTakes (Ent self, float s, float t, glm::vec3 xAway, glm::vec3 xAt, glm::vec3 xBlade, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_MainTakes);
	float t1 = F (77528); // (read before written on a path: the VM's slot)
	float t3 = F (77530); // (read before written on a path: the VM's slot)
	float t10 = F (85641); // (read before written on a path: the VM's slot)
	if (G->vr_et_s == s)
	{
		bi::localcmd (qstr::grabmain_nl);
		qc::VR_ET_To (s + 1.0f);
		return 0.0f;
	}
	// else if(vr_et_s == s + 1 && !VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) && t > 0.15)
	float t0 = G->vr_et_s == (s + 1.0f);
	if (QI (t0))
	{
		t3 = !(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t10 = float (!t3) + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
		t1 = !t10;
	}
	if (t0 && t1 && (t > 0.150000006f))
	{
		// (away first: closed where it is, it would take what it is on)
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v, xAway));
		qc::VR_ET_To (s + 7.0f);
		return 0.0f;
	}
	if ((G->vr_et_s == (s + 7.0f)) && (t > 0.200000003f))
	{
		bi::localcmd (qstr::grabmain_nl_2);
		qc::VR_ET_To (s + 2.0f);
		return 0.0f;
	}
	// else if(vr_et_s == s + 2 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) && t > 0.15)
	t0 = G->vr_et_s == (s + 2.0f);
	if (QI (t0))
	{
		t3 = !(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t10 = float (!t3) + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	}
	if ((t0 && t10) && (t > 0.150000006f))
	{
		qc::VR_EH_Give (self, WID_SWORD, xFlags);
		G->vr_fg_aim = xBlade;
		G->vr_fg_nudges = 0.0f;
		// localcmd(sprintf("vr_mock_hand_aim main %v\n", VRGetHandPos(cVR_MainHand) + vr_fg_aim * 8000));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_aim_main_v,
		                           ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) + (G->vr_fg_aim * 8000.0f)));
		qc::VR_ET_To (s + 3.0f);
		return 0.0f;
	}
	t1 = t > 0.150000006f;
	if ((G->vr_et_s == (s + 3.0f)) && t1)
	{
		glm::vec3 have = qc::VR_RG_Line (self);
		if ((qdot (have, xBlade) < 0.995000005f) && (G->vr_fg_nudges < 24.0f))
		{
			glm::vec3 axis = qc::VR_Cross (have, xBlade);
			float sn = qbi::vlen (axis);
			if ((G->vr_fg_nudges < 8.0f) || (sn < 9.99999975e-05f))
			{
				G->vr_fg_aim = qbi::normalize ((G->vr_fg_aim + xBlade) - have);
			}
			else
			{
				glm::vec3 v3 = axis * (1.0f / sn);
				t0 = bi::atan2 (sn, qdot (have, xBlade)) * 57.2957764f;
				G->vr_fg_aim = qbi::normalize (qc::VR_AxeStick_Turn (G->vr_fg_aim, v3, t0));
				// localcmd(sprintf("vr_mock_hand_aim main %v\n", VRGetHandPos(cVR_MainHand) + vr_fg_aim * 8000));
			}
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_aim_main_v,
			                           ((self->handpos * 1.0f) + (self->offhandpos * 0.0f)) + (G->vr_fg_aim * 8000.0f)));
			G->vr_fg_nudges = G->vr_fg_nudges + 1.0f;
			G->vr_et_t0 = G->time;
			return 0.0f;
		}
		qc::VR_Test_Print (game::Str (
		    QI (bi::sprintf (qstr::flipgrip_the_hand_turned_for_the, qdot (have, xBlade), G->vr_fg_nudges).bits ())));
		qc::VRSetHandEmpty (self, qk::cVR_MainHand);
		qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		bi::localcmd (qstr::grabmain_nl);
		qc::VR_ET_To (s + 4.0f);
		return 0.0f;
	}
	// else if(vr_et_s == s + 4 && !VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) && t > 0.15)
	t0 = G->vr_et_s == (s + 4.0f);
	if (QI (t0))
	{
		t3 = !(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t1 = !(float (!t3) + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f));
	}
	if (t0 && t1 && (t > 0.150000006f))
	{
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v, xAt));
		qc::VR_ET_To (s + 5.0f);
		return 0.0f;
	}
	if ((G->vr_et_s == (s + 5.0f)) && (t > 0.300000012f))
	{
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v_2, xAt));
		qc::VR_ET_To (s + 6.0f);
		return 0.0f;
	}
	// else if(vr_et_s == s + 6 && ((VRGetEntWeapon(self, cVR_MainHand) == WID_SWORD &&
	t0 = G->vr_et_s == (s + 6.0f);
	if (QI (t0))
	{
		float t4 = self->weapon + (self->weapon2 * 0.0f);
		t3 = t4 == WID_SWORD;
		if (QI (t3))
		{
			float t90 = qc::VR_FG_Grip (self);
			t4 = !(float)((int)t90 & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
		}
		t3 = t3 && t4;
		if (!QI (t3))
		{
			int t91 = qc::VR_EH_Blade (self).ofs ();
			t4 = t91 != G->world.ofs ();
		}
		t3 = t3 || t4 || (t > 1.0f);
	}
	if (t0 && t3)
	{
		return 1.0f;
	}
	return 0.0f;
}

// vr_flipgrip_test.qc:166
void VR_FG_HelpCheck (Ent self, float xRevd, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_HelpCheck);
	glm::vec3 v3;
	int p = self.ofs ();
	glm::vec3 f = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 51.0f);
	glm::vec3 u = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 52.0f);
	// makevectors(VRGetHandRot(cVR_MainHand));
	bi::makevectors ((self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	v3.x = qdot (f, G->v_forward);
	v3.y = qdot (f, G->v_right);
	v3.z = qdot (f, G->v_up);
	glm::vec3 rf = v3;
	v3.x = qdot (u, G->v_forward);
	v3.y = qdot (u, G->v_right);
	v3.z = qdot (u, G->v_up);
	glm::vec3 ru = v3;
	// makevectors(VRGetHandRot(cVR_OffHand));
	bi::makevectors ((self->handrot * 0.0f) + (self->offhandrot * 1.0f));
	float bend = qc::VR_RG_TurnBetween (f, u, G->v_forward, G->v_up);
	if (!QI (xRevd))
	{
		G->vr_fg_rf0 = rf;
		G->vr_fg_ru0 = ru;
		G->vr_fg_bend0 = bend;
		qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::flipgrip_upright_s_s_off_hand, xWhat, bend).bits ())));
		return;
	}
	float rel = qc::VR_RG_TurnBetween (rf, ru, G->vr_fg_rf0, G->vr_fg_ru0);
	float t0 = rel < 25.0f;
	bi::sprintf (qstr::reversed_s_held_two_handed_the, xWhat, rel);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	bi::makevectors (E (p)->v_viewangle);
	t0 = qdot (f, G->v_forward) > 0.300000012f;
	bi::sprintf (qstr::its_knuckles_away_from_you_its, qdot (f, G->v_forward));
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = bend < (G->vr_fg_bend0 + 30.0f);
	bi::sprintf (qstr::its_wrist_no_more_bent_than, bend, G->vr_fg_bend0);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
}

// vr_flipgrip_test.qc:194
void VR_FG_SpotCheck (Ent self, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_SpotCheck);
	glm::vec3 v3 = bi::weaponhotspot (self, qk::cVR_MainHand, G->vr_fg_spot);
	glm::vec3 hs = v3 - ((self->handpos * 1.0f) + (self->offhandpos * 0.0f));
	glm::vec3 ln = qc::VR_RG_Line (self);
	float t0 = qdot (hs, ln) < 0.0f;
	bi::sprintf (qstr::reversed_s_its_grip_hotspot_on, xWhat, qdot (hs, ln));
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	if (ln.z < -0.699999988f)
	{
		t0 = hs.z > 0.0f;
		bi::sprintf (qstr::the_blade_pointing_down_line_z, ln.z, hs.z);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		return;
	}
	qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::flipgrip_the_blade_not_pointing_down, ln.z).bits ())));
}

// vr_flipgrip_test.qc:211
void VR_FG_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Begin);
	qc::VR_Test_BeginFlags (qstr::flipgrip, qk::VR_TEST_LOUD);
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	G->vr_fg_spot = -1.0f;
	G->vr_et_on = 44.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_flipgrip_test.qc:225
void VR_FG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Frame);
	float t93;
	float t17 = F (77601); // (read before written on a path: the VM's slot)
	float t26 = F (77610); // (read before written on a path: the VM's slot)
	float t1, t4, t10, t18, t21, t29;
	glm::vec3 ternary_77539, ternary_77555, ternary_77558, v0, v7;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::graboff_nl);
		qc::VR_EH_NextCase (game::self ());
		return;
	}
	glm::vec3 eye = qc::VRGetHeadPos (Ent (p));
	bi::makevectors (E (p)->v_viewangle);
	// (the main hand's place, before you, a little low)
	glm::vec3 before = ((eye + (G->v_forward * 20.0f)) + (G->v_right * 4.0f)) - (G->v_up * 10.0f);
	float sword = (G->vr_et_case == 7.0f) || (G->vr_et_case == 8.0f);
	if ((G->vr_et_case <= 1.0f) || sword)
	{
		float revd = (G->vr_et_case == 1.0f) || (G->vr_et_case == 8.0f);
		int what = sword != 0.0f ? qstr::the_knight_s_sword.id () : qstr::the_dagger.id ();
		if (G->vr_et_s == 0.0f)
		{
			bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, before, before + (G->v_forward * 400.0f)));
			qc::VR_ET_To (1.0f);
			return;
		}
		if (((G->vr_et_s == 1.0f) &&
		     ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * float (h != qk::cVR_OffHand)) +
		         ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
		    (t > 0.200000003f))
		{
			float ternary_77512 = sword != 0.0f ? 0.0f : qc::VR_RG_Dagger ();
			qc::VR_EH_Give (game::self (),
			                WID_SWORD,
			                (float)((int)ternary_77512 | (int)(revd != 0.0f ? qk::QVR_WPNFLAG_REVGRIP : 0.0f)));
			qc::VR_ET_To (2.0f);
			return;
		}
		if ((G->vr_et_s == 2.0f) && (t > 0.400000006f))
		{
			float spot = qc::VR_FG_Spot (game::self ());
			v0 = bi::weaponhotspot (Ent (p), h, spot);
			glm::vec3 hs = v0 - ((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                     (E (G->self)->offhandpos * float (h == qk::cVR_OffHand)));
			if (!QI (revd))
			{
				G->vr_fg_spot = spot;
				G->vr_fg_hs0 = hs;
				G->vr_fg_line = qc::VR_RG_Line (game::self ());
				t1 = spot >= 0.0f;
				bi::sprintf (qstr::upright_s_s_grip_hotspot_g, what, spot, hs);
				qc::VR_Test_Check (t1, game::Str (QI (F (OFS_RETURN))));
			}
			else
			{
				t1 = (spot == G->vr_fg_spot) && (spot >= 0.0f);
				bi::sprintf (qstr::reversed_the_grip_hotspot_still_there, spot, G->vr_fg_spot);
				qc::VR_Test_Check (t1, game::Str (QI (F (OFS_RETURN))));
				t1 = qbi::vlen (hs - G->vr_fg_hs0) > 2.0f;
				bi::sprintf (qstr::turned_with_the_blade_at_v, hs, G->vr_fg_hs0);
				qc::VR_Test_Check (t1, game::Str (QI (F (OFS_RETURN))));
				qc::VR_FG_SpotCheck (game::self (), game::Str (what));
			}
			G->vr_fg_l1 = qc::VR_RG_Line (game::self ());
			if (spot < 0.0f)
			{
				qc::VR_EH_NextCase (game::self ());
				return;
			}
			qc::VR_ET_To (10.0f);
			return;
		}
		if ((G->vr_et_s >= 10.0f) && (G->vr_et_s < 20.0f) && qc::VR_FG_OffOnSpot (game::self (), 10.0f, t))
		{
			QSETV (OFS_RETURN, qc::VR_RG_Line (game::self ()));
			float along = qdot (QV (OFS_RETURN), G->vr_fg_line);
			int how = revd != 0.0f ? qstr::reversed.id () : qstr::upright.id ();
			t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
			bi::sprintf (qstr::s_the_off_hand_closed_on, how);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			QSETV (OFS_RETURN, qc::VR_RG_Line (game::self ()));
			float took = qdot (QV (OFS_RETURN), G->vr_fg_l1);
			if (revd != 0.0f)
			{
				t4 = (along < -0.699999988f) && (qc::VR_RG_Flip (game::self ()) > 0.99000001f);
				F (OFS_RETURN) = qc::VR_RG_Flip (game::self ());
				bi::sprintf (qstr::still_held_blade_down_line_cos, along, F (OFS_RETURN));
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
				t4 = qbi::fabs (took - G->vr_fg_took0) < 0.150000006f;
				bi::sprintf (qstr::the_hold_turned_the_blade_as, took, G->vr_fg_took0);
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			}
			else
			{
				G->vr_fg_took0 = took;
			}
			qc::VR_ET_To (20.0f);
			return;
		}
		if ((G->vr_et_s == 20.0f) && (t > 0.300000012f))
		{
			qc::VR_FG_HelpCheck (game::self (), revd, game::Str (what));
			bi::localcmd (qstr::graboff_nl);
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 2.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, before, before + (G->v_forward * 400.0f)));
			qc::VR_ET_To (1.0f);
			return;
		}
		t4 = G->vr_et_s == 1.0f;
		if (QI (t4))
		{
			float t8 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
			t17 = (t8 * (h != qk::cVR_OffHand)) +
			      (float (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
			       (h == qk::cVR_OffHand));
		}
		if ((t4 && t17) && (t > 0.200000003f))
		{
			float t91 = qc::VR_RG_Dagger ();
			qc::VR_EH_Give (game::self (), WID_SWORD, t91);
			qc::VR_ET_To (10.0f);
			return;
		}
		if (((G->vr_et_s >= 10.0f) && (G->vr_et_s < 20.0f)) && qc::VR_FG_OffOnSpot (game::self (), 10.0f, t))
		{
			G->vr_fg_line = qc::VR_RG_Line (game::self ());
			bi::localcmd (qstr::grabmain_nl);
			qc::VR_ET_To (20.0f);
			return;
		}
		// else if(vr_et_s == 20 && ((VRGetEntWeaponFlags(p, cVR_OffHand) & QVR_WPNFLAG_FOREGRIP_CARRIED) || t > 1) && t > 0.3)
		if ((G->vr_et_s == 20.0f) &&
		    ((float)((int)((E (p)->weaponflags * 0.0f) + E (p)->weaponflags2) & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED) ||
		     (t > 1.0f)) &&
		    (t > 0.300000012f))
		{
			// float carried = VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && (VRGetEntWeaponFlags(p, cVR_OffHand) & QVR_WPNFLAG_FOREGRIP_CARRIED);
			float carried = (((E (p)->weapon * 0.0f) + E (p)->weapon2) == WID_SWORD) &&
			                (float)((int)((E (p)->weaponflags * 0.0f) + E (p)->weaponflags2) &
			                        (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
			glm::vec3 hp = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 0.0f);
			glm::vec3 tp = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 3.0f);
			// (its handle and line noted: the take below)
			G->vr_fg_hp = hp;
			G->vr_fg_bl = qbi::normalize (tp - hp);
			float keeps = qdot (G->vr_fg_bl, G->vr_fg_line);
			qc::VR_Test_Check (carried, qstr::handed_off_the_off_hand_carries);
			t10 = keeps > 0.899999976f;
			bi::sprintf (qstr::its_blade_the_way_it_was, keeps);
			qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
			if (!QI (carried))
			{
				bi::localcmd (qstr::graboff_nl);
				qc::VR_EH_NextCase (game::self ());
				return;
			}
			qc::VR_ET_To (30.0f);
			return;
		}
		t10 = G->vr_et_s >= 30.0f;
		if (QI (t10))
		{
			v0 = before + (G->v_right * 30.0f);
			glm::vec3 v4 = G->vr_fg_bl * -1.0f;
			float t92 = qc::VR_RG_Dagger ();
			t93 = qc::VR_FG_MainTakes (game::self (), 30.0f, t, v0, G->vr_fg_hp, v4, t92);
		}
		if (t10 && t93)
		{
			float t94 = qc::VR_FG_Grip (game::self ());
			float rev = (float)((int)t94 & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f;
			t18 = E (p)->weapon2 * (h == qk::cVR_OffHand);
			t17 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + t18) == WID_SWORD;
			if (QI (t17))
			{
				float t95 = qc::VR_FG_Grip (game::self ());
				t18 = !(float)((int)t95 & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
			}
			qc::VR_Test_Check (float (t17 && t18), qstr::the_main_hand_turned_for_the);
			qc::VR_Test_Check (rev, qstr::reversed_its_blade_to_the_little);
			qc::VR_ET_To (40.0f);
			return;
		}
		if ((G->vr_et_s == 40.0f) && (t > 0.400000006f))
		{
			QSETV (OFS_RETURN, qc::VR_RG_Line (game::self ()));
			float along2 = qdot (QV (OFS_RETURN), G->vr_fg_bl);
			t17 = along2 > 0.800000012f;
			bi::sprintf (qstr::drawn_with_its_blade_where_it, along2);
			qc::VR_Test_Check (t17, game::Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::graboff_nl);
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 3.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, before, before + (G->v_forward * 400.0f)));
			qc::VR_ET_To (1.0f);
			return;
		}
		if (((G->vr_et_s == 1.0f) &&
		     ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		         ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
		    (t > 0.200000003f))
		{
			float t96 = qc::VR_RG_Dagger ();
			qc::VR_EH_Give (game::self (), WID_SWORD, (float)((int)t96 | (int)qk::QVR_WPNFLAG_REVGRIP));
			qc::VR_ET_To (2.0f);
			return;
		}
		t18 = t > 0.400000006f;
		if ((G->vr_et_s == 2.0f) && t18)
		{
			G->vr_fg_line = qc::VR_RG_Line (game::self ());
			float t97 = qc::VR_FG_Grip (game::self ());
			qc::DropWeaponInHand (game::self (), Ent (p), h, WID_SWORD, t97);
			G->self = Ent (p);
			int d = G->world.ofs ();
			int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			while (frame.turn () && e)
			{
				t17 = E (e)->vr_wpn_from.ofs () == p;
				if (QI (t17))
				{
					t18 = E (e)->vr_drop_born == G->time;
				}
				if (t17 && t18)
				{
					d = e;
				}
				e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
			}
			qc::VR_Test_Check (float (d != G->world.ofs ()), qstr::reversed_let_go_of_lying_about);
			if (d != G->world.ofs ())
			{
				QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (d)));
				QSETV (OFS_RETURN, qbi::normalize (QV (OFS_RETURN) - E (d)->origin));
				float keeps_77534 = qdot (QV (OFS_RETURN), G->vr_fg_line);
				t17 = keeps_77534 > 0.949999988f;
				bi::sprintf (qstr::its_blade_the_way_it_was_2, keeps_77534);
				qc::VR_Test_Check (t17, game::Str (QI (F (OFS_RETURN))));
			}
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if ((G->vr_et_case == 4.0f) || (G->vr_et_case == 5.0f))
	{
		float revd_77535 = G->vr_et_case == 4.0f;
		if (G->vr_et_s == 0.0f)
		{
			bi::localcmd (qstr::grabmain_nl);
			qc::VRSetHandEmpty (Ent (p), h);
			qc::W_SetCurrentAmmoFor (game::self (), h);
			qc::VR_ET_To (1.0f);
			return;
		}
		if ((G->vr_et_s == 1.0f) &&
		    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
		    (t > 0.150000006f))
		{
			// (lying level, across you)
			glm::vec3 line = qbi::normalize (G->v_forward + (G->v_right * 0.5f));
			line.z = 0.0f;
			// (at arm's length: off the holsters' places)
			v0 = (eye + (G->v_forward * 26.0f)) + (G->v_right * 6.0f);
			v0 = v0 - (G->v_up * 6.0f);
			QSETV (OFS_RETURN, qbi::normalize (line));
			G->vr_fg_d = qc::VR_FG_Lying (game::self (), v0, QV (OFS_RETURN));
			if (G->vr_fg_d != G->world)
			{
				QSETV (OFS_RETURN, qc::weaponmuzzle (G->vr_fg_d));
				ternary_77539 = qbi::normalize (QV (OFS_RETURN) - E (G->vr_fg_d)->origin);
			}
			else
			{
				ternary_77539 = glm::vec3 (1.0f, 0.0f, 0.0f);
			}
			G->vr_fg_line = ternary_77539;
			qc::VR_ET_To (10.0f);
			return;
		}
		if ((G->vr_et_s >= 10.0f) && (G->vr_fg_d != G->world))
		{
			glm::vec3 at = revd_77535 != 0.0f ? bi::weapondrawnpose (G->vr_fg_d, h, 48.0f) : E (G->vr_fg_d)->origin;
			if (G->vr_et_s == 10.0f)
			{
				bi::weapondrawnpose (G->vr_fg_d, h, 48.0f);
				float t98 = qbi::vlen (QV (OFS_RETURN) - E (G->vr_fg_d)->origin);
				qc::VR_Test_Print (game::Str (
				    QI (bi::sprintf (qstr::flipgrip_the_dagger_lying_at_v, E (G->vr_fg_d)->origin, t98).bits ())));
			}
			v0 = before + (G->v_right * 30.0f);
			glm::vec3 ternary_77548 = revd_77535 != 0.0f ? G->vr_fg_line * -1.0f : G->vr_fg_line;
			F (OFS_RETURN) = qc::VR_RG_Dagger ();
			if (!(qc::VR_FG_MainTakes (game::self (), 10.0f, t, v0, at, ternary_77548, F (OFS_RETURN)) != 0.0f))
			{
				return;
			}
			int how_77551 = revd_77535 != 0.0f ? qstr::reversed.id () : qstr::upright.id ();
			float f = qc::VR_FG_Grip (game::self ());
			t21 = (((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) &&
			      !(float)((int)f & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
			float t28 = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
			bi::sprintf (qstr::off_a_table_the_hand_s,
			             how_77551,
			             t28,
			             float ((float)((int)f & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED) != 0.0f));
			qc::VR_Test_Check (t21, game::Str (QI (F (OFS_RETURN))));
			t21 = ((float)((int)f & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f) == revd_77535;
			bi::sprintf (qstr::held_s, how_77551);
			qc::VR_Test_Check (t21, game::Str (QI (F (OFS_RETURN))));
			qc::VR_EH_NextCase (game::self ());
			return;
		}
		if (G->vr_et_s >= 10.0f)
		{
			qc::VR_Test_Check (0.0f, qstr::a_dagger_to_lie_on_the);
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	if (G->vr_et_case == 6.0f)
	{
		t21 = G->vr_et_m != G->world;
		if (QI (t21))
		{
			t26 = E (G->vr_et_m)->health > 0.0f;
		}
		if (t21 && t26)
		{
			// (the body stands where it is, all through: as test 42's)
			t26 = QF (QCPP_ADDRESS (G->vr_et_m, fld::nextthink, 317273));
			QCPP_STOREP (QI (t26), QI (G->time + 0.5f));
			G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			G->vr_et_m.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (G->vr_et_s < 10.0f)
		{
			G->vr_eh_flags = 0.0f;
			G->vr_eh_down = 1.20000005f;
			// (9 m/s: deep enough to stay in once let go of)
			if (!(qc::VR_EH_Blow (WID_SWORD, 9.0f, 0.0f, 0.0f, t) != 0.0f))
			{
				return;
			}
			G->vr_eh_down = 0.0f;
			int w = qc::VR_EH_Blade (game::self ()).ofs ();
			qc::VR_Test_Check (float ((w != G->world.ofs ()) &&
			                          !(float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_REVGRIP)),
			                   qstr::an_upright_sword_s_downward_stab);
			if (w == G->world.ofs ())
			{
				qc::VR_EH_NextCase (game::self ());
				return;
			}
			G->vr_fg_d = Ent (w);
			G->vr_et_m.set (&qfields::think, game::Fn (fnum::SUB_Null));
			G->vr_et_m.set (&qfields::takedamage, qk::DAMAGE_NO);
			qc::VR_ET_To (10.0f);
			return;
		}
		if (G->vr_et_s == 10.0f)
		{
			bi::localcmd (qstr::grabmain_nl);
			qc::VR_ET_To (11.0f);
			return;
		}
		t21 = G->vr_et_s == 11.0f;
		if (QI (t21))
		{
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			t26 = I (OFS_RETURN) == G->world.ofs ();
		}
		if (t21 && t26 && (t > 0.300000012f))
		{
			t21 = qc::VR_AxeStick_IsStuck (G->vr_fg_d);
			if (t21 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_AxeStick_InMonster (G->vr_fg_d);
			}
			qc::VR_Test_Check (float (t21 && F (OFS_RETURN)), qstr::let_go_of_still_stuck_in);
			// (as it lies now)
			QSETV (OFS_RETURN, qc::weaponmuzzle (G->vr_fg_d));
			G->vr_fg_line = qbi::normalize (QV (OFS_RETURN) - E (G->vr_fg_d)->origin);
			bi::cvar_set (qstr::vr_embed_probe, qstr::reset);
			G->vr_fg_tries = 0.0f;
			qc::VR_ET_To (20.0f);
			return;
		}
		t21 = (G->vr_et_s >= 20.0f) && (G->vr_et_s < 40.0f);
		if (QI (t21))
		{
			glm::vec3 v6 = ((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
			               (G->v_right * 30.0f);
			v6 = v6 - (G->v_forward * 15.0f);
			if (G->vr_fg_tries == 0.0f)
			{
				ternary_77555 = bi::weapondrawnpose (G->vr_fg_d, h, 48.0f);
			}
			else
			{
				if (G->vr_fg_tries == 1.0f)
				{
					ternary_77558 = E (G->vr_fg_d)->origin;
				}
				else
				{
					v7 = E (G->vr_fg_d)->origin;
					ternary_77558 = (v7 + bi::weapondrawnpose (G->vr_fg_d, h, 48.0f)) * 0.5f;
				}
				ternary_77555 = ternary_77558;
			}
			v7 = G->vr_fg_line * -1.0f;
			float t99 = qc::VR_RG_Dagger ();
			F (OFS_RETURN) = qc::VR_FG_MainTakes (game::self (), 20.0f, t, v6, ternary_77555, v7, t99);
		}
		if (t21 && F (OFS_RETURN))
		{
			int t100 = qc::VR_EH_Blade (game::self ()).ofs ();
			if ((t100 != G->vr_fg_d.ofs ()) && (G->vr_fg_tries < 2.0f) && qc::VR_AxeStick_IsStuck (G->vr_fg_d))
			{
				G->vr_fg_tries = G->vr_fg_tries + 1.0f;
				glm::vec3 v10 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
				                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
				float t27 = qbi::vlen (v10 - E (G->vr_fg_d)->origin);
				glm::vec3 v13 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
				                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
				float t102 = qbi::vlen (v13 - bi::weapondrawnpose (G->vr_fg_d, h, 48.0f));
				qc::VR_Test_Print (game::Str (QI (
				    bi::sprintf (qstr::flipgrip_the_closing_missed_the_stuck, t27, t102, G->vr_fg_tries + 1.0f).bits ())));
				qc::VR_ET_To (20.0f);
				return;
			}
			glm::vec3 v16 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			t29 = qbi::vlen (v16 - E (G->vr_fg_d)->origin);
			glm::vec3 v18 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			float off = qbi::min_ (t29, qbi::vlen (v18 - bi::weapondrawnpose (G->vr_fg_d, h, 48.0f)));
			int t104 = qc::VR_EH_Blade (game::self ()).ofs ();
			if (((t104 != G->vr_fg_d.ofs ()) && qc::VR_AxeStick_IsStuck (G->vr_fg_d)) && (off > 5.0f))
			{
				qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::flipgrip_skip_case_6_the_hand, off).bits ())));
				bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
				qc::VR_EH_NextCase (game::self ());
				return;
			}
			// VR_Test_Check(VR_EH_Blade() == vr_fg_d, sprintf("the hand turned for the other grip closes on the stuck sword's handle: held in the body (stuck %g, the hand hol
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			t29 = I (OFS_RETURN) == G->vr_fg_d.ofs ();
			float t36 = qc::VR_AxeStick_IsStuck (G->vr_fg_d);
			bi::sprintf (qstr::the_hand_turned_for_the_other,
			             t36,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t29, game::Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float ((float)((int)E (G->vr_fg_d)->weaponflags & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f),
			                   qstr::reversed_2);
			qc::VR_ET_To (40.0f);
			return;
		}
		if ((G->vr_et_s == 40.0f) && (t > 0.600000024f))
		{
			float hctl = qbi::cvar_hget (G->cvarh_vr_embed_probe_hctl);
			t29 = (hctl >= 0.0f) && (hctl < 95.0f);
			bi::sprintf (qstr::drawn_on_the_handle_1f_degrees, hctl);
			qc::VR_Test_Check (t29, game::Str (QI (F (OFS_RETURN))));
			bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
			qc::VR_EH_NextCase (game::self ());
		}
		return;
	}
	bi::localcmd (qstr::grabmain_nl_graboff_nl);
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
