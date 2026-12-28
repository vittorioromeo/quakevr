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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0;
	// float() VR_FG_Grip = { return VRGetEntWeaponFlags(self, cVR_MainHand); };
	t0 = self->weaponflags;
	return t0 + (self->weaponflags2 * 0.0f);
}

// vr_flipgrip_test.qc:38
float VR_FG_Spot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Spot);
	float i;
	bool t0;
	// for(float i = 0; i < 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 4.0f))
			break;
		// if(weaponhotspotinfo(self, cVR_MainHand, i, 0) >= 1)
		t0 = bi::weaponhotspotinfo (self, qk::cVR_MainHand, i, 0.0f) >= 1.0f;
		if (t0)
		{
			// return i;
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_flipgrip_test.qc:51
Ent VR_FG_Lying (Ent self, glm::vec3 xAt, glm::vec3 xLine)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Lying);
	int d;
	// entity d = VR_RG_DaggerAt(xAt, xLine, '0 0 0');
	d = qc::VR_RG_DaggerAt (self, xAt, xLine, glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
	// if(d != world)
	if (d != G->world.ofs ())
	{
		// d.vr_rigid = 0;
		Ent (d).set (&qfields::vr_rigid, 0.0f);
		// d.vr_spin = '0 0 0';
		Ent (d).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		// d.movetype = MOVETYPE_NONE;
		Ent (d).set (&qfields::movetype, 0.0f);
		// d.velocity = '0 0 0';
		Ent (d).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// return d;
	return Ent (d);
}

// vr_flipgrip_test.qc:65
float VR_FG_OffOnSpot (Ent self, float s, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_OffOnSpot);
	float t4 = F (85632); // (read before written on a path: the VM's slot)
	float t0;
	// if(vr_et_s == s)
	if (G->vr_et_s == s)
	{
		// localcmd(sprintf("vr_mock_hand_to off %v\n", weaponhotspot(self, cVR_MainHand, vr_fg_spot)));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v, bi::weaponhotspot (self, qk::cVR_MainHand, G->vr_fg_spot)));
		// VR_ET_To(s + 1);
		qc::VR_ET_To (s + 1.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 1 && t > 0.2)
	if ((G->vr_et_s == (s + 1.0f)) && (t > 0.200000003f))
	{
		// localcmd(sprintf("vr_mock_hand_to off %v\n+graboff\n", weaponhotspot(self, cVR_MainHand, vr_fg_spot)));
		bi::localcmd (
		    bi::sprintf (qstr::vr_mock_hand_to_off_v_2, bi::weaponhotspot (self, qk::cVR_MainHand, G->vr_fg_spot)));
		// VR_ET_To(s + 2);
		qc::VR_ET_To (s + 2.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 2 && (VRGet2HAiming(self) || t > 1))
	t0 = G->vr_et_s == (s + 2.0f);
	if (QI (t0))
	{
		t4 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		t4 = t4 || (t > 1.0f);
	}
	if (t0 && t4)
	{
		// return TRUE;
		return 1.0f;
	}
	// return FALSE;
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
	float sn, t0, t4;
	glm::vec3 have, axis, v3, v4, v7;
	// if(vr_et_s == s)
	if (G->vr_et_s == s)
	{
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// VR_ET_To(s + 1);
		qc::VR_ET_To (s + 1.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 1 && !VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) && t > 0.15)
	t0 = G->vr_et_s == (s + 1.0f);
	if (QI (t0))
	{
		t3 = !(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t4 = !t3;
		t10 = t4 + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
		t1 = !t10;
	}
	t0 = t0 && t1;
	if (t0 && (t > 0.150000006f))
	{
		// localcmd(sprintf("vr_mock_hand_to main %v\n", xAway)); // (away first: closed where it is, it would take what it is on)
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v, xAway));
		// VR_ET_To(s + 7);
		qc::VR_ET_To (s + 7.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 7 && t > 0.2)
	if ((G->vr_et_s == (s + 7.0f)) && (t > 0.200000003f))
	{
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// VR_ET_To(s + 2);
		qc::VR_ET_To (s + 2.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 2 && VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) && t > 0.15)
	t0 = G->vr_et_s == (s + 2.0f);
	if (QI (t0))
	{
		t3 = !(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t4 = !t3;
		t10 = t4 + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	}
	if ((t0 && t10) && (t > 0.150000006f))
	{
		// VR_EH_Give(WID_SWORD, xFlags);
		qc::VR_EH_Give (self, 13.0f, xFlags);
		// vr_fg_aim = xBlade;
		G->vr_fg_aim = xBlade;
		// vr_fg_nudges = 0;
		G->vr_fg_nudges = 0.0f;
		// localcmd(sprintf("vr_mock_hand_aim main %v\n", VRGetHandPos(cVR_MainHand) + vr_fg_aim * 8000));
		v4 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_aim_main_v, v4 + (G->vr_fg_aim * 8000.0f)));
		// VR_ET_To(s + 3);
		qc::VR_ET_To (s + 3.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 3 && t > 0.15)
	t1 = t > 0.150000006f;
	if ((G->vr_et_s == (s + 3.0f)) && t1)
	{
		// vector have = VR_RG_Line();
		have = qc::VR_RG_Line (self);
		// if(have * xBlade < 0.995 && vr_fg_nudges < 24)
		if ((qdot (have, xBlade) < 0.995000005f) && (G->vr_fg_nudges < 24.0f))
		{
			// vector axis = VR_Cross(have, xBlade);
			axis = qc::VR_Cross (have, xBlade);
			// float sn = vlen(axis);
			sn = qbi::vlen (axis);
			// if(vr_fg_nudges < 8 || sn < 0.0001)
			if ((G->vr_fg_nudges < 8.0f) || (sn < 9.99999975e-05f))
			{
				// vr_fg_aim = normalize(vr_fg_aim + xBlade - have);
				G->vr_fg_aim = qbi::normalize ((G->vr_fg_aim + xBlade) - have);
				// else
				// vr_fg_aim = normalize(VR_AxeStick_Turn(vr_fg_aim, axis * (1 / sn), atan2(sn, have * xBlade) * (180 / 3.14159265)));
			}
			else
			{
				v3 = axis * (1.0f / sn);
				t0 = bi::atan2 (sn, qdot (have, xBlade)) * 57.2957764f;
				G->vr_fg_aim = qbi::normalize (qc::VR_AxeStick_Turn (G->vr_fg_aim, v3, t0));
				// localcmd(sprintf("vr_mock_hand_aim main %v\n", VRGetHandPos(cVR_MainHand) + vr_fg_aim * 8000));
			}
			v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_aim_main_v, v7 + (G->vr_fg_aim * 8000.0f)));
			// vr_fg_nudges = vr_fg_nudges + 1;
			G->vr_fg_nudges = G->vr_fg_nudges + 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// return FALSE;
			return 0.0f;
		}
		// VR_Test_Print(sprintf("flipgrip: the hand turned for the grip (its blade's line cos %.3f, %g nudges)\n", have * xBlade, vr_fg_nudges));
		qc::VR_Test_Print (game::Str (
		    QI (bi::sprintf (qstr::flipgrip_the_hand_turned_for_the, qdot (have, xBlade), G->vr_fg_nudges).bits ())));
		// VRSetHandEmpty(self, cVR_MainHand);
		qc::VRSetHandEmpty (self, qk::cVR_MainHand);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// VR_ET_To(s + 4);
		qc::VR_ET_To (s + 4.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 4 && !VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand) && t > 0.15)
	t0 = G->vr_et_s == (s + 4.0f);
	if (QI (t0))
	{
		t3 = !(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t4 = !t3;
		t1 = !(t4 + ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f));
	}
	t0 = t0 && t1;
	if (t0 && (t > 0.150000006f))
	{
		// localcmd(sprintf("vr_mock_hand_to main %v\n", xAt));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v, xAt));
		// VR_ET_To(s + 5);
		qc::VR_ET_To (s + 5.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 5 && t > 0.3)
	if ((G->vr_et_s == (s + 5.0f)) && (t > 0.300000012f))
	{
		// localcmd(sprintf("vr_mock_hand_to main %v\n+grabmain\n", xAt));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v_2, xAt));
		// VR_ET_To(s + 6);
		qc::VR_ET_To (s + 6.0f);
		// return FALSE;
		return 0.0f;
	}
	// else if(vr_et_s == s + 6 && ((VRGetEntWeapon(self, cVR_MainHand) == WID_SWORD &&
	t0 = G->vr_et_s == (s + 6.0f);
	if (QI (t0))
	{
		t1 = self->weapon;
		t4 = t1 + (self->weapon2 * 0.0f);
		t3 = t4 == 13.0f;
		if (QI (t3))
		{
			// !(VR_FG_Grip() & QVR_WPNFLAG_FOREGRIP_CARRIED)) || VR_EH_Blade() != world || t > 1))
			F (OFS_RETURN) = qc::VR_FG_Grip (self);
			t4 = !(float)((int)F (OFS_RETURN) & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
		}
		t3 = t3 && t4;
		if (!QI (t3))
		{
			I (OFS_RETURN) = qc::VR_EH_Blade (self).ofs ();
			t4 = I (OFS_RETURN) != G->world.ofs ();
		}
		t3 = t3 || t4;
		t3 = t3 || (t > 1.0f);
	}
	if (t0 && t3)
	{
		// return TRUE;
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_flipgrip_test.qc:166
void VR_FG_HelpCheck (Ent self, float xRevd, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_HelpCheck);
	float bend, rel, t0;
	int p;
	glm::vec3 f, u, rf, ru, v3;
	// entity p = self;
	p = self.ofs ();
	// vector f = weapondrawnpose(p, cVR_OffHand, 51);
	f = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 51.0f);
	// vector u = weapondrawnpose(p, cVR_OffHand, 52);
	u = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 52.0f);
	// makevectors(VRGetHandRot(cVR_MainHand));
	bi::makevectors ((self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vector rf = [f * v_forward, f * v_right, f * v_up];
	v3.x = qdot (f, G->v_forward);
	v3.y = qdot (f, G->v_right);
	v3.z = qdot (f, G->v_up);
	rf = v3;
	// vector ru = [u * v_forward, u * v_right, u * v_up];
	v3.x = qdot (u, G->v_forward);
	v3.y = qdot (u, G->v_right);
	v3.z = qdot (u, G->v_up);
	ru = v3;
	// makevectors(VRGetHandRot(cVR_OffHand));
	bi::makevectors ((self->handrot * 0.0f) + (self->offhandrot * 1.0f));
	// float bend = VR_RG_TurnBetween(f, u, v_forward, v_up);
	bend = qc::VR_RG_TurnBetween (f, u, G->v_forward, G->v_up);
	// if(!xRevd)
	if (!QI (xRevd))
	{
		// vr_fg_rf0 = rf;
		G->vr_fg_rf0 = rf;
		// vr_fg_ru0 = ru;
		G->vr_fg_ru0 = ru;
		// vr_fg_bend0 = bend;
		G->vr_fg_bend0 = bend;
		// VR_Test_Print(sprintf("flipgrip: upright, %s's off hand drawn %.1f degrees from its controller\n", xWhat, bend));
		qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::flipgrip_upright_s_s_off_hand, xWhat, bend).bits ())));
		// return;
		return;
	}
	// float rel = VR_RG_TurnBetween(rf, ru, vr_fg_rf0, vr_fg_ru0);
	rel = qc::VR_RG_TurnBetween (rf, ru, G->vr_fg_rf0, G->vr_fg_ru0);
	// VR_Test_Check(rel < 25, sprintf("reversed, %s held two-handed: the off hand on its grip turned as upright against the main hand "
	t0 = rel < 25.0f;
	// "(%.1f degrees off; half round with the blade it was about 180)", xWhat, rel));
	bi::sprintf (qstr::reversed_s_held_two_handed_the, xWhat, rel);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// makevectors(p.v_viewangle);
	bi::makevectors (E (p)->v_viewangle);
	// VR_Test_Check(f * v_forward > 0.3, sprintf("... its knuckles away from you (its forward . yours %.2f)", f * v_forward));
	t0 = qdot (f, G->v_forward) > 0.300000012f;
	bi::sprintf (qstr::its_knuckles_away_from_you_its, qdot (f, G->v_forward));
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(bend < vr_fg_bend0 + 30, sprintf("... its wrist no more bent than upright (%.1f degrees from its controller; %.1f "
	t0 = bend < (G->vr_fg_bend0 + 30.0f);
	// "upright)", bend, vr_fg_bend0));
	bi::sprintf (qstr::its_wrist_no_more_bent_than, bend, G->vr_fg_bend0);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// };
}

// vr_flipgrip_test.qc:194
void VR_FG_SpotCheck (Ent self, game::Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_SpotCheck);
	float t0;
	glm::vec3 hs, ln, v3;
	// vector hs = weaponhotspot(self, cVR_MainHand, vr_fg_spot) - VRGetHandPos(cVR_MainHand);
	v3 = bi::weaponhotspot (self, qk::cVR_MainHand, G->vr_fg_spot);
	hs = v3 - ((self->handpos * 1.0f) + (self->offhandpos * 0.0f));
	// vector ln = VR_RG_Line();
	ln = qc::VR_RG_Line (self);
	// VR_Test_Check(hs * ln < 0, sprintf("reversed, %s: its grip hotspot on the pommel's side of the main hand (%.1f along the blade; "
	t0 = qdot (hs, ln) < 0.0f;
	// "the half turn put it on the blade's)", xWhat, hs * ln));
	bi::sprintf (qstr::reversed_s_its_grip_hotspot_on, xWhat, qdot (hs, ln));
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// if(ln_z < -0.7)
	if (ln.z < -0.699999988f)
	{
		// VR_Test_Check(hs_z > 0, sprintf("... the blade pointing down (line z %.2f): above the main hand (%.1f up)", ln_z, hs_z));
		t0 = hs.z > 0.0f;
		bi::sprintf (qstr::the_blade_pointing_down_line_z, ln.z, hs.z);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// };
		return;
	}
	// VR_Test_Print(sprintf("flipgrip: (the blade not pointing down, line z %.2f: above not checked)\n", ln_z));
	qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::flipgrip_the_blade_not_pointing_down, ln.z).bits ())));
	// };
}

// vr_flipgrip_test.qc:211
void VR_FG_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Begin);
	// VR_Test_BeginFlags("flipgrip", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::flipgrip, qk::VR_TEST_LOUD);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0");
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// cvar_set("vr_embed_probe", "");
	bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	// vr_fg_spot = -1;
	G->vr_fg_spot = -1.0f;
	// vr_et_on = 44;
	G->vr_et_on = 44.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_flipgrip_test.qc:225
void VR_FG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FG_Frame);
	float t5 = F (77568); // (read before written on a path: the VM's slot)
	float t8 = F (77571); // (read before written on a path: the VM's slot)
	float t13 = F (77588); // (read before written on a path: the VM's slot)
	float t14 = F (77589); // (read before written on a path: the VM's slot)
	float t17 = F (77601); // (read before written on a path: the VM's slot)
	float t26 = F (77610); // (read before written on a path: the VM's slot)
	float t30 = F (77614); // (read before written on a path: the VM's slot)
	float t, h, sword, revd, ternary_77512, ternary_77513, spot, along, took, carried, keeps, rev, along2, keeps_77534,
	    revd_77535, f, off, hctl, t0, t1, t4, t7, t9, t10, t18, t21, t22, t27, t28, t29, t36;
	int p, what, ternary, how, ternary_77520, d, e, how_77551, ternary_77552, w;
	glm::vec3 eye, before, hs, hp, tp, line, ternary_77539, at, ternary_77545, ternary_77548, ternary_77555,
	    ternary_77558, v0, v4, v6, v7, v10, v13, v16, v18;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = qk::cVR_MainHand;
	// if(t > VR_ET_GIVEUP)
	if (t > qk::VR_ET_GIVEUP)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		// localcmd("-graboff\n");
		bi::localcmd (qstr::graboff_nl);
		// VR_EH_NextCase();
		qc::VR_EH_NextCase (game::self ());
		// return;
		return;
	}
	// vector eye = VRGetHeadPos(p);
	eye = qc::VRGetHeadPos (Ent (p));
	// makevectors(p.v_viewangle);
	bi::makevectors (E (p)->v_viewangle);
	// vector before = eye + v_forward * 20 + v_right * 4 - v_up * 10; // (the main hand's place, before you, a little low)
	v0 = (eye + (G->v_forward * 20.0f)) + (G->v_right * 4.0f);
	before = v0 - (G->v_up * 10.0f);
	// float sword = vr_et_case == 7 || vr_et_case == 8;
	sword = (G->vr_et_case == 7.0f) || (G->vr_et_case == 8.0f);
	// if(vr_et_case <= 1 || sword)
	if ((G->vr_et_case <= 1.0f) || sword)
	{
		// float revd = vr_et_case == 1 || vr_et_case == 8;
		revd = (G->vr_et_case == 1.0f) || (G->vr_et_case == 8.0f);
		// string what = sword ? "the knight's sword" : "the dagger";
		if (sword != 0.0f)
		{
			ternary = qstr::the_knight_s_sword.id ();
		}
		else
		{
			ternary = qstr::the_dagger.id ();
		}
		what = ternary;
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// localcmd(sprintf("-graboff\nvr_mock_hand_to main %v\nvr_mock_hand_aim main %v\n+grabmain\n", before, before + v_forward * 400));
			bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, before, before + (G->v_forward * 400.0f)));
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.2)
		t0 = G->vr_et_s == 1.0f;
		if (QI (t0))
		{
			t5 = h != qk::cVR_OffHand;
			t13 = ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * t5) +
			      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
		}
		if ((t0 && t13) && (t > 0.200000003f))
		{
			// VR_EH_Give(WID_SWORD, (sword ? 0 : VR_RG_Dagger()) | (revd ? QVR_WPNFLAG_REVGRIP : 0));
			if (sword != 0.0f)
			{
				ternary_77512 = 0.0f;
			}
			else
			{
				ternary_77512 = qc::VR_RG_Dagger ();
			}
			if (revd != 0.0f)
			{
				ternary_77513 = qk::QVR_WPNFLAG_REVGRIP;
			}
			else
			{
				ternary_77513 = 0.0f;
			}
			qc::VR_EH_Give (game::self (), 13.0f, (float)((int)ternary_77512 | (int)ternary_77513));
			// VR_ET_To(2);
			qc::VR_ET_To (2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.4)
		if ((G->vr_et_s == 2.0f) && (t > 0.400000006f))
		{
			// float spot = VR_FG_Spot();
			spot = qc::VR_FG_Spot (game::self ());
			// vector hs = weaponhotspot(p, h, spot) - VRGetHandPos(h);
			v0 = bi::weaponhotspot (Ent (p), h, spot);
			hs = v0 - ((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			           (E (G->self)->offhandpos * float (h == qk::cVR_OffHand)));
			// if(!revd)
			if (!QI (revd))
			{
				// vr_fg_spot = spot;
				G->vr_fg_spot = spot;
				// vr_fg_hs0 = hs;
				G->vr_fg_hs0 = hs;
				// vr_fg_line = VR_RG_Line();
				G->vr_fg_line = qc::VR_RG_Line (game::self ());
				// VR_Test_Check(spot >= 0, sprintf("upright: %s's grip hotspot (%g) at %v from the hand", what, spot, hs));
				t1 = spot >= 0.0f;
				bi::sprintf (qstr::upright_s_s_grip_hotspot_g, what, spot, hs);
				qc::VR_Test_Check (t1, game::Str (QI (F (OFS_RETURN))));
				// else
				// VR_Test_Check(spot == vr_fg_spot && spot >= 0, sprintf("reversed: the grip hotspot still there (%g; was %g)", spot, vr_fg_spot));
			}
			else
			{
				t1 = (spot == G->vr_fg_spot) && (spot >= 0.0f);
				bi::sprintf (qstr::reversed_the_grip_hotspot_still_there, spot, G->vr_fg_spot);
				qc::VR_Test_Check (t1, game::Str (QI (F (OFS_RETURN))));
				// VR_Test_Check(vlen(hs - vr_fg_hs0) > 2, sprintf("... turned with the blade: at %v from the hand (%v upright)", hs, vr_fg_hs0));
				t1 = qbi::vlen (hs - G->vr_fg_hs0) > 2.0f;
				bi::sprintf (qstr::turned_with_the_blade_at_v, hs, G->vr_fg_hs0);
				qc::VR_Test_Check (t1, game::Str (QI (F (OFS_RETURN))));
				// VR_FG_SpotCheck(what);
				qc::VR_FG_SpotCheck (game::self (), game::Str (what));
				// vr_fg_l1 = VR_RG_Line();
			}
			G->vr_fg_l1 = qc::VR_RG_Line (game::self ());
			// if(spot < 0)
			if (spot < 0.0f)
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase (game::self ());
				// return;
				return;
			}
			// VR_ET_To(10);
			qc::VR_ET_To (10.0f);
			// return;
			return;
		}
		// else if(vr_et_s >= 10 && vr_et_s < 20 && VR_FG_OffOnSpot(10, t))
		t1 = (G->vr_et_s >= 10.0f) && (G->vr_et_s < 20.0f);
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_FG_OffOnSpot (game::self (), 10.0f, t);
		}
		if (t1 && F (OFS_RETURN))
		{
			// float along = VR_RG_Line() * vr_fg_line;
			QSETV (OFS_RETURN, qc::VR_RG_Line (game::self ()));
			along = qdot (QV (OFS_RETURN), G->vr_fg_line);
			// string how = revd ? "reversed" : "upright";
			if (revd != 0.0f)
			{
				ternary_77520 = qstr::reversed.id ();
			}
			else
			{
				ternary_77520 = qstr::upright.id ();
			}
			how = ternary_77520;
			// VR_Test_Check(VRGet2HAiming(p), sprintf("%s: the off hand closed on its hotspot holds it two-handed", how));
			t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
			bi::sprintf (qstr::s_the_off_hand_closed_on, how);
			qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
			// float took = VR_RG_Line() * vr_fg_l1;
			QSETV (OFS_RETURN, qc::VR_RG_Line (game::self ()));
			took = qdot (QV (OFS_RETURN), G->vr_fg_l1);
			// if(revd)
			if (revd != 0.0f)
			{
				// VR_Test_Check(along < -0.7 && VR_RG_Flip() > 0.99, sprintf("... still held blade down (line cos %.2f against upright, flip %.2f)",
				t4 = along < -0.699999988f;
				if (QI (t4))
				{
					t5 = qc::VR_RG_Flip (game::self ()) > 0.99000001f;
				}
				t4 = t4 && t5;
				// along, VR_RG_Flip()));
				F (OFS_RETURN) = qc::VR_RG_Flip (game::self ());
				bi::sprintf (qstr::still_held_blade_down_line_cos, along, F (OFS_RETURN));
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
				// VR_Test_Check(fabs(took - vr_fg_took0) < 0.15, sprintf("... the hold turned the blade as upright (cos %.2f to the one hand's "
				t4 = qbi::fabs (took - G->vr_fg_took0) < 0.150000006f;
				// "line; %.2f upright)", took, vr_fg_took0));
				bi::sprintf (qstr::the_hold_turned_the_blade_as, took, G->vr_fg_took0);
				qc::VR_Test_Check (t4, game::Str (QI (F (OFS_RETURN))));
				// else
				// vr_fg_took0 = took;
			}
			else
			{
				G->vr_fg_took0 = took;
				// VR_ET_To(20);
			}
			qc::VR_ET_To (20.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 20 && t > 0.3)
		if ((G->vr_et_s == 20.0f) && (t > 0.300000012f))
		{
			// VR_FG_HelpCheck(revd, what);
			qc::VR_FG_HelpCheck (game::self (), revd, game::Str (what));
			// localcmd("-graboff\n");
			bi::localcmd (qstr::graboff_nl);
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 2)
	if (G->vr_et_case == 2.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// localcmd(sprintf("-graboff\nvr_mock_hand_to main %v\nvr_mock_hand_aim main %v\n+grabmain\n", before, before + v_forward * 400));
			bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, before, before + (G->v_forward * 400.0f)));
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.2)
		t4 = G->vr_et_s == 1.0f;
		if (QI (t4))
		{
			t8 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
			t14 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
			t17 = (t8 * (h != qk::cVR_OffHand)) + (t14 * (h == qk::cVR_OffHand));
		}
		if ((t4 && t17) && (t > 0.200000003f))
		{
			// VR_EH_Give(WID_SWORD, VR_RG_Dagger());
			F (OFS_RETURN) = qc::VR_RG_Dagger ();
			qc::VR_EH_Give (game::self (), 13.0f, F (OFS_RETURN));
			// VR_ET_To(10);
			qc::VR_ET_To (10.0f);
			// return;
			return;
		}
		// else if(vr_et_s >= 10 && vr_et_s < 20 && VR_FG_OffOnSpot(10, t))
		if (((G->vr_et_s >= 10.0f) && (G->vr_et_s < 20.0f)) && qc::VR_FG_OffOnSpot (game::self (), 10.0f, t))
		{
			// vr_fg_line = VR_RG_Line();
			G->vr_fg_line = qc::VR_RG_Line (game::self ());
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VR_ET_To(20);
			qc::VR_ET_To (20.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 20 && ((VRGetEntWeaponFlags(p, cVR_OffHand) & QVR_WPNFLAG_FOREGRIP_CARRIED) || t > 1) && t > 0.3)
		t4 = G->vr_et_s == 20.0f;
		if (QI (t4))
		{
			t7 = E (p)->weaponflags2;
			t8 = (float)((int)((E (p)->weaponflags * 0.0f) + t7) & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
			t8 = t8 || (t > 1.0f);
		}
		t4 = t4 && t8;
		if (t4 && (t > 0.300000012f))
		{
			// float carried = VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && (VRGetEntWeaponFlags(p, cVR_OffHand) & QVR_WPNFLAG_FOREGRIP_CARRIED);
			t9 = E (p)->weapon2;
			t10 = ((E (p)->weapon * 0.0f) + t9) == 13.0f;
			if (QI (t10))
			{
				t13 = E (p)->weaponflags2;
				t14 = (float)((int)((E (p)->weaponflags * 0.0f) + t13) & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
			}
			carried = t10 && t14;
			// vector hp = weapondrawnpose(p, cVR_OffHand, 0);
			hp = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 0.0f);
			// vector tp = weapondrawnpose(p, cVR_OffHand, 3);
			tp = bi::weapondrawnpose (Ent (p), qk::cVR_OffHand, 3.0f);
			// vr_fg_hp = hp; // (its handle and line noted: the take below)
			G->vr_fg_hp = hp;
			// vr_fg_bl = normalize(tp - hp);
			G->vr_fg_bl = qbi::normalize (tp - hp);
			// float keeps = vr_fg_bl * vr_fg_line;
			keeps = qdot (G->vr_fg_bl, G->vr_fg_line);
			// VR_Test_Check(carried, "handed off: the off hand carries the dagger by its hotspot");
			qc::VR_Test_Check (carried, qstr::handed_off_the_off_hand_carries);
			// VR_Test_Check(keeps > 0.9, sprintf("... its blade the way it was held (cos %.2f)", keeps));
			t10 = keeps > 0.899999976f;
			bi::sprintf (qstr::its_blade_the_way_it_was, keeps);
			qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
			// if(!carried)
			if (!QI (carried))
			{
				// localcmd("-graboff\n");
				bi::localcmd (qstr::graboff_nl);
				// VR_EH_NextCase();
				qc::VR_EH_NextCase (game::self ());
				// return;
				return;
			}
			// VR_ET_To(30);
			qc::VR_ET_To (30.0f);
			// return;
			return;
		}
		// else if(vr_et_s >= 30 && VR_FG_MainTakes(30, t, before + v_right * 30, vr_fg_hp, vr_fg_bl * -1, VR_RG_Dagger()))
		t10 = G->vr_et_s >= 30.0f;
		if (QI (t10))
		{
			v0 = before + (G->v_right * 30.0f);
			v4 = G->vr_fg_bl * -1.0f;
			F (OFS_RETURN) = qc::VR_RG_Dagger ();
			F (OFS_RETURN) = qc::VR_FG_MainTakes (game::self (), 30.0f, t, v0, G->vr_fg_hp, v4, F (OFS_RETURN));
		}
		if (t10 && F (OFS_RETURN))
		{
			// float rev = (VR_FG_Grip() & QVR_WPNFLAG_REVGRIP) != 0;
			F (OFS_RETURN) = qc::VR_FG_Grip (game::self ());
			rev = (float)((int)F (OFS_RETURN) & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f;
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD && !(VR_FG_Grip() & QVR_WPNFLAG_FOREGRIP_CARRIED),
			t18 = E (p)->weapon2 * (h == qk::cVR_OffHand);
			t17 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + t18) == 13.0f;
			if (QI (t17))
			{
				F (OFS_RETURN) = qc::VR_FG_Grip (game::self ());
				t18 = !(float)((int)F (OFS_RETURN) & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
			}
			// "the main hand turned for the other grip takes the carried dagger back by its handle");
			qc::VR_Test_Check (float (t17 && t18), qstr::the_main_hand_turned_for_the);
			// VR_Test_Check(rev, "... reversed (its blade to the little finger's side)");
			qc::VR_Test_Check (rev, qstr::reversed_its_blade_to_the_little);
			// VR_ET_To(40);
			qc::VR_ET_To (40.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 40 && t > 0.4)
		if ((G->vr_et_s == 40.0f) && (t > 0.400000006f))
		{
			// float along2 = VR_RG_Line() * vr_fg_bl;
			QSETV (OFS_RETURN, qc::VR_RG_Line (game::self ()));
			along2 = qdot (QV (OFS_RETURN), G->vr_fg_bl);
			// VR_Test_Check(along2 > 0.8, sprintf("... drawn with its blade where it was (cos %.2f)", along2));
			t17 = along2 > 0.800000012f;
			bi::sprintf (qstr::drawn_with_its_blade_where_it, along2);
			qc::VR_Test_Check (t17, game::Str (QI (F (OFS_RETURN))));
			// localcmd("-graboff\n");
			bi::localcmd (qstr::graboff_nl);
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
			// localcmd(sprintf("-graboff\nvr_mock_hand_to main %v\nvr_mock_hand_aim main %v\n+grabmain\n", before, before + v_forward * 400));
			bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, before, before + (G->v_forward * 400.0f)));
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.2)
		t17 = G->vr_et_s == 1.0f;
		if (QI (t17))
		{
			t30 = ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
			      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
		}
		if ((t17 && t30) && (t > 0.200000003f))
		{
			// VR_EH_Give(WID_SWORD, VR_RG_Dagger() | QVR_WPNFLAG_REVGRIP);
			F (OFS_RETURN) = qc::VR_RG_Dagger ();
			qc::VR_EH_Give (game::self (), 13.0f, (float)((int)F (OFS_RETURN) | (int)qk::QVR_WPNFLAG_REVGRIP));
			// VR_ET_To(2);
			qc::VR_ET_To (2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.4)
		t18 = t > 0.400000006f;
		if ((G->vr_et_s == 2.0f) && t18)
		{
			// vr_fg_line = VR_RG_Line();
			G->vr_fg_line = qc::VR_RG_Line (game::self ());
			// DropWeaponInHand(p, h, WID_SWORD, VR_FG_Grip());
			F (OFS_RETURN) = qc::VR_FG_Grip (game::self ());
			qc::DropWeaponInHand (game::self (), Ent (p), h, 13.0f, F (OFS_RETURN));
			// self = p;
			G->self = Ent (p);
			// entity d = world;
			d = G->world.ofs ();
			// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
			e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// if(e.vr_wpn_from == p && e.vr_drop_born == time)
				t17 = E (e)->vr_wpn_from.ofs () == p;
				if (QI (t17))
				{
					t18 = E (e)->vr_drop_born == G->time;
				}
				if (t17 && t18)
				{
					// d = e;
					d = e;
				}
				// }
				e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
			}
			// VR_Test_Check(d != world, "reversed, let go of: lying about");
			qc::VR_Test_Check (float (d != G->world.ofs ()), qstr::reversed_let_go_of_lying_about);
			// if(d != world)
			if (d != G->world.ofs ())
			{
				// float keeps = normalize(weaponmuzzle(d) - d.origin) * vr_fg_line;
				QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (d)));
				QSETV (OFS_RETURN, qbi::normalize (QV (OFS_RETURN) - E (d)->origin));
				keeps_77534 = qdot (QV (OFS_RETURN), G->vr_fg_line);
				// VR_Test_Check(keeps > 0.95, sprintf("... its blade the way it was held (cos %.3f)", keeps));
				t17 = keeps_77534 > 0.949999988f;
				bi::sprintf (qstr::its_blade_the_way_it_was_2, keeps_77534);
				qc::VR_Test_Check (t17, game::Str (QI (F (OFS_RETURN))));
			}
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 4 || vr_et_case == 5)
	t18 = G->vr_et_case == 5.0f;
	if ((G->vr_et_case == 4.0f) || t18)
	{
		// float revd = vr_et_case == 4;
		revd_77535 = G->vr_et_case == 4.0f;
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VRSetHandEmpty(p, h);
			qc::VRSetHandEmpty (Ent (p), h);
			// W_SetCurrentAmmoFor(h);
			qc::W_SetCurrentAmmoFor (game::self (), h);
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && !VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.15)
		t17 = G->vr_et_s == 1.0f;
		if (QI (t17))
		{
			t18 = !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
			        ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand)));
		}
		t17 = t17 && t18;
		if (t17 && (t > 0.150000006f))
		{
			// vector line = normalize(v_forward + v_right * 0.5); // (lying level, across you)
			line = qbi::normalize (G->v_forward + (G->v_right * 0.5f));
			// line_z = 0;
			line.z = 0.0f;
			// vr_fg_d = VR_FG_Lying(eye + v_forward * 26 + v_right * 6 - v_up * 6, normalize(line)); // (at arm's length: off the holsters' places)
			v0 = (eye + (G->v_forward * 26.0f)) + (G->v_right * 6.0f);
			v0 = v0 - (G->v_up * 6.0f);
			QSETV (OFS_RETURN, qbi::normalize (line));
			G->vr_fg_d = qc::VR_FG_Lying (game::self (), v0, QV (OFS_RETURN));
			// vr_fg_line = vr_fg_d != world ? normalize(weaponmuzzle(vr_fg_d) - vr_fg_d.origin) : '1 0 0';
			if (G->vr_fg_d != G->world)
			{
				QSETV (OFS_RETURN, qc::weaponmuzzle (G->vr_fg_d));
				v0 = qbi::normalize (QV (OFS_RETURN) - E (G->vr_fg_d)->origin);
				ternary_77539 = v0;
			}
			else
			{
				ternary_77539 = glm::vec3 (1.0f, 0.0f, 0.0f);
			}
			G->vr_fg_line = ternary_77539;
			// VR_ET_To(10);
			qc::VR_ET_To (10.0f);
			// return;
			return;
		}
		// else if(vr_et_s >= 10 && vr_fg_d != world)
		if ((G->vr_et_s >= 10.0f) && (G->vr_fg_d != G->world))
		{
			// vector at = revd ? weapondrawnpose(vr_fg_d, h, 48) : vr_fg_d.origin;
			if (revd_77535 != 0.0f)
			{
				v0 = bi::weapondrawnpose (G->vr_fg_d, h, 48.0f);
				ternary_77545 = v0;
			}
			else
			{
				ternary_77545 = E (G->vr_fg_d)->origin;
			}
			at = ternary_77545;
			// if(vr_et_s == 10)
			if (G->vr_et_s == 10.0f)
			{
				// vlen(weapondrawnpose(vr_fg_d, h, 48) - vr_fg_d.origin)));
				bi::weapondrawnpose (G->vr_fg_d, h, 48.0f);
				F (OFS_RETURN) = qbi::vlen (QV (OFS_RETURN) - E (G->vr_fg_d)->origin);
				qc::VR_Test_Print (game::Str (QI (
				    bi::sprintf (qstr::flipgrip_the_dagger_lying_at_v, E (G->vr_fg_d)->origin, F (OFS_RETURN)).bits ())));
			}
			// if(VR_FG_MainTakes(10, t, before + v_right * 30, at, revd ? vr_fg_line * -1 : vr_fg_line, VR_RG_Dagger()))
			v0 = before + (G->v_right * 30.0f);
			if (revd_77535 != 0.0f)
			{
				ternary_77548 = G->vr_fg_line * -1.0f;
			}
			else
			{
				ternary_77548 = G->vr_fg_line;
			}
			F (OFS_RETURN) = qc::VR_RG_Dagger ();
			t17 = qc::VR_FG_MainTakes (game::self (), 10.0f, t, v0, at, ternary_77548, F (OFS_RETURN)) != 0.0f;
			if (!QI (t17))
			{
				return;
			}
			// string how = revd ? "reversed" : "upright";
			if (revd_77535 != 0.0f)
			{
				ternary_77552 = qstr::reversed.id ();
			}
			else
			{
				ternary_77552 = qstr::upright.id ();
			}
			how_77551 = ternary_77552;
			// float f = VR_FG_Grip();
			f = qc::VR_FG_Grip (game::self ());
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD && !(f & QVR_WPNFLAG_FOREGRIP_CARRIED),
			t22 = E (p)->weapon2 * (h == qk::cVR_OffHand);
			t21 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + t22) == 13.0f;
			if (QI (t21))
			{
				t22 = !(float)((int)f & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED);
			}
			t21 = t21 && t22;
			// VRGetEntWeapon(p, h), (f & QVR_WPNFLAG_FOREGRIP_CARRIED) != 0));
			t28 = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
			bi::sprintf (qstr::off_a_table_the_hand_s,
			             how_77551,
			             t28,
			             float ((float)((int)f & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED) != 0.0f));
			qc::VR_Test_Check (t21, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(((f & QVR_WPNFLAG_REVGRIP) != 0) == revd, sprintf("... held %s", how));
			t21 = ((float)((int)f & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f) == revd_77535;
			bi::sprintf (qstr::held_s, how_77551);
			qc::VR_Test_Check (t21, game::Str (QI (F (OFS_RETURN))));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
			// return;
			return;
		}
		// else if(vr_et_s >= 10)
		if (G->vr_et_s >= 10.0f)
		{
			// VR_Test_Check(FALSE, "a dagger to lie on the table");
			qc::VR_Test_Check (0.0f, qstr::a_dagger_to_lie_on_the);
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 6)
	if (G->vr_et_case == 6.0f)
	{
		// if(vr_et_m != world && vr_et_m.health > 0)
		t21 = G->vr_et_m != G->world;
		if (QI (t21))
		{
			t26 = E (G->vr_et_m)->health > 0.0f;
		}
		if (t21 && t26)
		{
			// vr_et_m.nextthink = time + 0.5; // (the body stands where it is, all through: as test 42's)
			t26 = QF (QCPP_ADDRESS (G->vr_et_m, fld::nextthink, 317273));
			QCPP_STOREP (QI (t26), QI (G->time + 0.5f));
			// vr_et_m.velocity = '0 0 0';
			G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// vr_et_m.avelocity = '0 0 0';
			G->vr_et_m.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// vr_eh_flags = 0;
			G->vr_eh_flags = 0.0f;
			// vr_eh_down = 1.2;
			G->vr_eh_down = 1.20000005f;
			// if(VR_EH_Blow(WID_SWORD, 9, 0, FALSE, t)) // (9 m/s: deep enough to stay in once let go of)
			t21 = qc::VR_EH_Blow (13.0f, 9.0f, 0.0f, 0.0f, t) != 0.0f;
			if (!QI (t21))
			{
				return;
			}
			// vr_eh_down = 0;
			G->vr_eh_down = 0.0f;
			// entity w = VR_EH_Blade();
			w = qc::VR_EH_Blade (game::self ()).ofs ();
			// VR_Test_Check(w != world && !(w.weaponflags & QVR_WPNFLAG_REVGRIP), "an upright sword's downward stab is stuck in the grunt");
			t21 = w != G->world.ofs ();
			if (QI (t21))
			{
				t26 = !(float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_REVGRIP);
			}
			qc::VR_Test_Check (float (t21 && t26), qstr::an_upright_sword_s_downward_stab);
			// if(w == world)
			if (w == G->world.ofs ())
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase (game::self ());
				// return;
				return;
			}
			// vr_fg_d = w;
			G->vr_fg_d = Ent (w);
			// vr_et_m.think = SUB_Null;
			G->vr_et_m.set (&qfields::think, G->SUB_Null);
			// vr_et_m.takedamage = DAMAGE_NO;
			G->vr_et_m.set (&qfields::takedamage, 0.0f);
			// VR_ET_To(10);
			qc::VR_ET_To (10.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 10)
		if (G->vr_et_s == 10.0f)
		{
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && VR_EH_Blade() == world && t > 0.3)
		t21 = G->vr_et_s == 11.0f;
		if (QI (t21))
		{
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			t26 = I (OFS_RETURN) == G->world.ofs ();
		}
		t21 = t21 && t26;
		if (t21 && (t > 0.300000012f))
		{
			// VR_Test_Check(VR_AxeStick_IsStuck(vr_fg_d) && VR_AxeStick_InMonster(vr_fg_d), "let go of: still stuck in the grunt");
			t21 = qc::VR_AxeStick_IsStuck (G->vr_fg_d);
			if (t21 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_AxeStick_InMonster (G->vr_fg_d);
			}
			qc::VR_Test_Check (float (t21 && F (OFS_RETURN)), qstr::let_go_of_still_stuck_in);
			// vr_fg_line = normalize(weaponmuzzle(vr_fg_d) - vr_fg_d.origin); // (as it lies now)
			QSETV (OFS_RETURN, qc::weaponmuzzle (G->vr_fg_d));
			G->vr_fg_line = qbi::normalize (QV (OFS_RETURN) - E (G->vr_fg_d)->origin);
			// cvar_set("vr_embed_probe", "reset");
			bi::cvar_set (qstr::vr_embed_probe, qstr::reset);
			// vr_fg_tries = 0;
			G->vr_fg_tries = 0.0f;
			// VR_ET_To(20);
			qc::VR_ET_To (20.0f);
			// return;
			return;
		}
		// else if(vr_et_s >= 20 && vr_et_s < 40 && VR_FG_MainTakes(20, t, VRGetHandPos(h) - v_right * 30 - v_forward * 15,
		t21 = (G->vr_et_s >= 20.0f) && (G->vr_et_s < 40.0f);
		if (QI (t21))
		{
			v7 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			     (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			v6 = v7 - (G->v_right * 30.0f);
			v6 = v6 - (G->v_forward * 15.0f);
			// vr_fg_tries == 0 ? weapondrawnpose(vr_fg_d, h, 48) : (vr_fg_tries == 1 ? vr_fg_d.origin : (vr_fg_d.origin + weapondrawnpose(vr_fg_d, h, 48)) * 0.5),
			if (G->vr_fg_tries == 0.0f)
			{
				v7 = bi::weapondrawnpose (G->vr_fg_d, h, 48.0f);
				ternary_77555 = v7;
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
					v7 = v7 + bi::weapondrawnpose (G->vr_fg_d, h, 48.0f);
					ternary_77558 = v7 * 0.5f;
				}
				ternary_77555 = ternary_77558;
				// vr_fg_line * -1, VR_RG_Dagger()))
			}
			v7 = G->vr_fg_line * -1.0f;
			F (OFS_RETURN) = qc::VR_RG_Dagger ();
			F (OFS_RETURN) = qc::VR_FG_MainTakes (game::self (), 20.0f, t, v6, ternary_77555, v7, F (OFS_RETURN));
		}
		if (t21 && F (OFS_RETURN))
		{
			// if(VR_EH_Blade() != vr_fg_d && vr_fg_tries < 2 && VR_AxeStick_IsStuck(vr_fg_d))
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			t21 = (I (OFS_RETURN) != G->vr_fg_d.ofs ()) && (G->vr_fg_tries < 2.0f);
			if (QI (t21))
			{
				F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (G->vr_fg_d);
			}
			if (t21 && F (OFS_RETURN))
			{
				// vr_fg_tries = vr_fg_tries + 1;
				G->vr_fg_tries = G->vr_fg_tries + 1.0f;
				// "its reversed point): try %g\n", vlen(VRGetHandPos(h) - vr_fg_d.origin), vlen(VRGetHandPos(h) - weapondrawnpose(vr_fg_d, h, 48)),
				v10 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
				      (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
				t27 = qbi::vlen (v10 - E (G->vr_fg_d)->origin);
				v13 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
				      (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
				F (OFS_RETURN) = qbi::vlen (v13 - bi::weapondrawnpose (G->vr_fg_d, h, 48.0f));
				// vr_fg_tries + 1));
				qc::VR_Test_Print (game::Str (QI (
				    bi::sprintf (qstr::flipgrip_the_closing_missed_the_stuck, t27, F (OFS_RETURN), G->vr_fg_tries + 1.0f)
				        .bits ())));
				// VR_ET_To(20);
				qc::VR_ET_To (20.0f);
				// return;
				return;
			}
			// float off = min(vlen(VRGetHandPos(h) - vr_fg_d.origin), vlen(VRGetHandPos(h) - weapondrawnpose(vr_fg_d, h, 48)));
			v16 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			      (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			t29 = qbi::vlen (v16 - E (G->vr_fg_d)->origin);
			v18 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			      (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			F (OFS_RETURN) = qbi::vlen (v18 - bi::weapondrawnpose (G->vr_fg_d, h, 48.0f));
			off = qbi::min_ (t29, F (OFS_RETURN));
			// if(VR_EH_Blade() != vr_fg_d && VR_AxeStick_IsStuck(vr_fg_d) && off > 5)
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			t29 = I (OFS_RETURN) != G->vr_fg_d.ofs ();
			if (QI (t29))
			{
				F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (G->vr_fg_d);
			}
			if ((t29 && F (OFS_RETURN)) && (off > 5.0f))
			{
				// "sword still stuck\n", off));
				qc::VR_Test_Print (game::Str (QI (bi::sprintf (qstr::flipgrip_skip_case_6_the_hand, off).bits ())));
				// cvar_set("vr_embed_probe", "");
				bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
				// VR_EH_NextCase();
				qc::VR_EH_NextCase (game::self ());
				// return;
				return;
			}
			// VR_Test_Check(VR_EH_Blade() == vr_fg_d, sprintf("the hand turned for the other grip closes on the stuck sword's handle: held in the body (stuck %g, the hand hol
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			t29 = I (OFS_RETURN) == G->vr_fg_d.ofs ();
			t36 = qc::VR_AxeStick_IsStuck (G->vr_fg_d);
			bi::sprintf (qstr::the_hand_turned_for_the_other,
			             t36,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t29, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check((vr_fg_d.weaponflags & QVR_WPNFLAG_REVGRIP) != 0, "... reversed");
			qc::VR_Test_Check (float ((float)((int)E (G->vr_fg_d)->weaponflags & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f),
			                   qstr::reversed_2);
			// VR_ET_To(40);
			qc::VR_ET_To (40.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 40 && t > 0.6)
		if ((G->vr_et_s == 40.0f) && (t > 0.600000024f))
		{
			// float hctl = cvar_hget(cvarh_vr_embed_probe_hctl);
			hctl = qbi::cvar_hget (G->cvarh_vr_embed_probe_hctl);
			// VR_Test_Check(hctl >= 0 && hctl < 95, sprintf("... drawn on the handle %.1f degrees from the real hand (under 95: never twisted past a quarter turn)", hctl));
			t29 = (hctl >= 0.0f) && (hctl < 95.0f);
			bi::sprintf (qstr::drawn_on_the_handle_1f_degrees, hctl);
			qc::VR_Test_Check (t29, game::Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_embed_probe", "");
			bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
			// VR_EH_NextCase();
			qc::VR_EH_NextCase (game::self ());
		}
		// return;
		return;
	}
	// localcmd("-grabmain\n-graboff\n");
	bi::localcmd (qstr::grabmain_nl_graboff_nl);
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
void VR_FG_Grip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FG_Grip (game::self ());
}
void VR_FG_Spot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FG_Spot (game::self ());
}
void VR_FG_Lying ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FG_Lying (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_FG_OffOnSpot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FG_OffOnSpot (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_FG_MainTakes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FG_MainTakes (game::self (),
	                                      F (OFS_PARM0),
	                                      F (OFS_PARM1),
	                                      QV (OFS_PARM2),
	                                      QV (OFS_PARM3),
	                                      QV (OFS_PARM4),
	                                      F (OFS_PARM5));
}
void VR_FG_HelpCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_FG_HelpCheck (game::self (), F (OFS_PARM0), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FG_SpotCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_FG_SpotCheck (game::self (), game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FG_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_FG_Begin ();
	QCPP_DONEG ();
}
void VR_FG_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FG_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
