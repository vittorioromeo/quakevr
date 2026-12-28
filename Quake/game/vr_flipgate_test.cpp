// vr_flipgate_test.cpp -- the game code of QuakeC's vr_flipgate_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_flipgate_test.h"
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
constexpr int VR_FGT_Spot = 4369;
constexpr int VR_FGT_Begin = 4370;
constexpr int VR_FGT_Frame = 4371;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm flipgate {60270}; // "flipgate"
constexpr game::StrImm flipgate_case_3_the_dagger_has {60277}; // "flipgate: (case 3: the dagger has no blade hotspot: no ha..."
constexpr game::StrImm flipgate_s_after_the_flip_aiming {60288}; // "flipgate: (%s: after the flip, aiming two-handed %g, the ..."
constexpr game::StrImm flipgate_s_the_blade_1f_long {60281}; // "flipgate: (%s: the blade %.1f long, the off hand %.1f fro..."
constexpr game::StrImm grabmain_nl_graboff_nl {60269}; // "-grabmain\n-graboff\n"
constexpr game::StrImm graboff_nl {59096}; // "-graboff\n"
constexpr game::StrImm graboff_nl_vr_mock_hand_to {60279}; // "-graboff\nvr_mock_hand_to off %v\nvr_mock_hand_to main %v..."
constexpr game::StrImm may_flip {60285}; // "may flip"
constexpr game::StrImm may_not_flip {60284}; // "may not flip"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm one_hand {54525}; // "one hand"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm reversed {54835}; // "reversed"
constexpr game::StrImm s_flips_grip_s_flips_g {60287}; // "%s: flips (grip %s, flips %g, refused %g)"
constexpr game::StrImm s_held_two_handed_so_aiming {60282}; // "%s: held two-handed so (aiming %g, the off hand's grip %g)"
constexpr game::StrImm s_s {60272}; // "%s, %s"
constexpr game::StrImm s_the_flip_refused_grip_s {60286}; // "%s: the flip refused (grip %s, flips %g, refused %g)"
constexpr game::StrImm s_the_grip_s_now_weapondrawnpose {60283}; // "%s: the grip %s now (weapondrawnpose 46 z %g)"
constexpr game::StrImm s_the_hotspot_there_g {60280}; // "%s: the hotspot there (%g)"
constexpr game::StrImm the_dagger {60243}; // "the dagger"
constexpr game::StrImm the_knight_s_sword {60242}; // "the knight's sword"
constexpr game::StrImm the_off_hand_near_its_tip {60274}; // "the off hand near its tip (anywhere)"
constexpr game::StrImm the_off_hand_on_its_2h {60273}; // "the off hand on its 2H grip hotspot"
constexpr game::StrImm the_off_hand_on_its_blade {60275}; // "the off hand on its blade (half-sword)"
constexpr game::StrImm timed_out_case_g_state_g {59521}; // "timed out: case %g state %g"
constexpr game::StrImm tune_vr_revgrip_2h_gate_0 {60278}; // "tune vr_revgrip_2h_gate 0\n"
constexpr game::StrImm tune_vr_revgrip_2h_gate_1 {60271}; // "tune vr_revgrip_2h_gate 1\n"
constexpr game::StrImm upright {54836}; // "upright"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_mock_hand_to_off_v {59450}; // "vr_mock_hand_to off %v\n"
constexpr game::StrImm vr_mock_hand_to_off_v_2 {60230}; // "vr_mock_hand_to off %v\n+graboff\n"
constexpr game::StrImm vr_revgrip_2h_gate_0 {60276}; // ", vr_revgrip_2h_gate 0"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_flipgate_test.qc:22
float VR_FGT_Spot (Ent self, float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_Spot);
	float i;
	bool t0;
	// for(float i = 0; i < 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 4.0f))
			break;
		// if(weaponhotspotinfo(self, cVR_MainHand, i, 0) == xType)
		t0 = bi::weaponhotspotinfo (self, qk::cVR_MainHand, i, 0.0f) == xType;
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

// vr_flipgate_test.qc:34
void VR_FGT_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_Begin);
	// VR_Test_BeginFlags("flipgate", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::flipgate, qk::VR_TEST_LOUD);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0");
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// localcmd("tune vr_revgrip_2h_gate 1\n");
	bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	// vr_fg_spot = -1;
	G->vr_fg_spot = -1.0f;
	// vr_et_on = 45;
	G->vr_et_on = 45.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_flipgate_test.qc:48
void VR_FGT_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_Frame);
	float t17 = F (85782); // (read before written on a path: the VM's slot)
	float t, h, off, c, sword, k, ternary, ternary_77507, refuse, held, ternary_77522, spot, ternary_77527,
	    ternary_77529, ternary_77533, flipped, t0, t3, t5, t7, t8, t10;
	int p, what, ternary_77510, ternary_77511, ternary_77512, ternary_77513, ternary_77521, b, ternary_77534,
	    ternary_77536, ternary_77537;
	glm::vec3 eye, before, to, may, v0, v1;
	// entity p = self;
	p = self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = qk::cVR_MainHand;
	// float off = cVR_OffHand;
	off = 0.0f;
	// float c = vr_et_case;
	c = G->vr_et_case;
	// if(c > 8)
	if (c > 8.0f)
	{
		// localcmd("tune vr_revgrip_2h_gate 1\n");
		bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
		// localcmd("-grabmain\n-graboff\n");
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > qk::VR_ET_GIVEUP)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", c, vr_et_s));
		bi::sprintf (qstr::timed_out_case_g_state_g, c, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// localcmd("-graboff\n");
		bi::localcmd (qstr::graboff_nl);
		// localcmd("tune vr_revgrip_2h_gate 1\n");
		bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
		// VR_EH_NextCase();
		qc::VR_EH_NextCase (self);
		// return;
		return;
	}
	// float sword = c >= 4 && c <= 7;
	sword = (c >= 4.0f) && (c <= 7.0f);
	// float k = c == 8 ? 2 : c - (sword ? 4 : 0); // 0 one hand, 1 the 2H hotspot, 2 anywhere, 3 the blade
	if (c == 8.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		if (sword != 0.0f)
		{
			ternary_77507 = 4.0f;
		}
		else
		{
			ternary_77507 = 0.0f;
		}
		ternary = c - ternary_77507;
	}
	k = ternary;
	// float refuse = (k == 2 || k == 3) && c != 8;
	t0 = (k == 2.0f) || (k == 3.0f);
	refuse = t0 && (c != 8.0f);
	// string what = sprintf("%s, %s", sword ? "the knight's sword" : "the dagger",
	if (sword != 0.0f)
	{
		ternary_77510 = qstr::the_knight_s_sword.id ();
	}
	else
	{
		ternary_77510 = qstr::the_dagger.id ();
		// k == 0 ? "one hand" : (k == 1 ? "the off hand on its 2H grip hotspot" : (k == 2 ? "the off hand near its tip (anywhere)" : "the off hand on its blade (half-swor
	}
	if (k == 0.0f)
	{
		ternary_77511 = qstr::one_hand.id ();
	}
	else
	{
		if (k == 1.0f)
		{
			ternary_77512 = qstr::the_off_hand_on_its_2h.id ();
		}
		else
		{
			if (k == 2.0f)
			{
				ternary_77513 = qstr::the_off_hand_near_its_tip.id ();
			}
			else
			{
				ternary_77513 = qstr::the_off_hand_on_its_blade.id ();
			}
			ternary_77512 = ternary_77513;
		}
		ternary_77511 = ternary_77512;
	}
	what = bi::sprintf (qstr::s_s, ternary_77510, ternary_77511).id ();
	// if(c == 8)
	if (c == 8.0f)
	{
		// what = strcat(what, ", vr_revgrip_2h_gate 0");
		what = bi::strcat (Str (what), qstr::vr_revgrip_2h_gate_0).id ();
	}
	// if(c == 3)
	if (c == 3.0f)
	{
		// VR_Test_Print("flipgate: (case 3: the dagger has no blade hotspot: no half-sword grip to test)\n");
		qc::VR_Test_Print (qstr::flipgate_case_3_the_dagger_has);
		// VR_EH_NextCase();
		qc::VR_EH_NextCase (self);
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
	// float held = VRGet2HAiming(p);
	held = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
	// if(k == 2 && !sword)
	if ((k == 2.0f) && (!sword))
	{
		// held = weaponanygrip(p, off) == 2;
		held = bi::weaponanygrip (Ent (p), off) == 2.0f;
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// localcmd((c == 8) ? "tune vr_revgrip_2h_gate 0\n" : "tune vr_revgrip_2h_gate 1\n");
		if (c == 8.0f)
		{
			ternary_77521 = qstr::tune_vr_revgrip_2h_gate_0.id ();
		}
		else
		{
			ternary_77521 = qstr::tune_vr_revgrip_2h_gate_1.id ();
		}
		bi::localcmd (Str (ternary_77521));
		// before - v_right * 30 - v_up * 10, before, before + v_forward * 400));
		v0 = (before - (G->v_right * 30.0f)) - (G->v_up * 10.0f);
		bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, v0, before, before + (G->v_forward * 400.0f)));
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.2)
	t3 = G->vr_et_s == 1.0f;
	if (QI (t3))
	{
		t17 = ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand));
	}
	if ((t3 && t17) && (t > 0.200000003f))
	{
		// VR_EH_Give(WID_SWORD, sword ? 0 : VR_RG_Dagger());
		if (sword != 0.0f)
		{
			ternary_77522 = 0.0f;
		}
		else
		{
			ternary_77522 = qc::VR_RG_Dagger ();
		}
		qc::VR_EH_Give (self, 13.0f, ternary_77522);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && t > 0.4)
	if ((G->vr_et_s == 2.0f) && (t > 0.400000006f))
	{
		// vector to = '0 0 0';
		to = glm::vec3 (0.0f, 0.0f, 0.0f);
		// if(k == 1 || k == 3)
		if ((k == 1.0f) || (k == 3.0f))
		{
			// float spot = VR_FGT_Spot(k == 1 ? 1 : 2);
			if (k == 1.0f)
			{
				ternary_77527 = 1.0f;
			}
			else
			{
				ternary_77527 = 2.0f;
			}
			spot = qc::VR_FGT_Spot (self, ternary_77527);
			// VR_Test_Check(spot >= 0, sprintf("%s: the hotspot there (%g)", what, spot));
			t3 = spot >= 0.0f;
			bi::sprintf (qstr::s_the_hotspot_there_g, what, spot);
			qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
			// if(spot < 0)
			if (spot < 0.0f)
			{
				// VR_EH_NextCase();
				qc::VR_EH_NextCase (self);
				// return;
				return;
			}
			// to = weaponhotspot(p, h, spot);
			to = bi::weaponhotspot (Ent (p), h, spot);
			// else if(k == 2)
		}
		else if (k == 2.0f)
		{
			// entity b = VR_Blow(h);
			b = qc::VR_Blow (self, h).ofs ();
			// to = b.mh_grip + (b.mh_far - b.mh_grip) * (sword ? 0.2 : 0.6);
			v0 = E (b)->mh_grip;
			v1 = E (b)->mh_far - E (b)->mh_grip;
			if (sword != 0.0f)
			{
				ternary_77529 = 0.200000003f;
			}
			else
			{
				ternary_77529 = 0.600000024f;
			}
			to = v0 + (v1 * ternary_77529);
			// VR_Test_Print(sprintf("flipgate: (%s: the blade %.1f long, the off hand %.1f from the hand)\n", what, vlen(b.mh_far - b.mh_grip),
			// vlen(to - VRGetHandPos(h))));
			t3 = qbi::vlen (E (b)->mh_far - E (b)->mh_grip);
			F (OFS_RETURN) = qbi::vlen (
			    to - ((self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand))));
			qc::VR_Test_Print (
			    Str (QI (bi::sprintf (qstr::flipgate_s_the_blade_1f_long, what, t3, F (OFS_RETURN)).bits ())));
		}
		// if(k == 0)
		if (k == 0.0f)
		{
			// VR_ET_To(30);
			qc::VR_ET_To (30.0f);
			// else
			return;
		}
		// vr_fgt_to = to;
		G->vr_fgt_to = to;
		// localcmd(sprintf("vr_mock_hand_to off %v\n", to));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v, to));
		// VR_ET_To(10);
		qc::VR_ET_To (10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && t > 0.2)
	t5 = t > 0.200000003f;
	if ((G->vr_et_s == 10.0f) && t5)
	{
		// localcmd(sprintf("vr_mock_hand_to off %v\n+graboff\n", vr_fgt_to));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v_2, G->vr_fgt_to));
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11 && (held || t > 1))
	t3 = G->vr_et_s == 11.0f;
	if (QI (t3))
	{
		t5 = held || (t > 1.0f);
	}
	if (t3 && t5)
	{
		// what, VRGet2HAiming(p), weaponanygrip(p, off)));
		t7 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		bi::weaponanygrip (Ent (p), off);
		bi::sprintf (qstr::s_held_two_handed_so_aiming, what, t7, F (OFS_RETURN));
		qc::VR_Test_Check (held, Str (QI (F (OFS_RETURN))));
		// VR_ET_To(30);
		qc::VR_ET_To (30.0f);
		// };
		return;
	}
	// else if(vr_et_s == 30 && t > 0.2)
	if ((G->vr_et_s == 30.0f) && (t > 0.200000003f))
	{
		// vector may = weapondrawnpose(p, h, 46);
		may = bi::weapondrawnpose (Ent (p), h, 46.0f);
		// VR_Test_Check(may_z == (refuse ? -1 : 1), sprintf("%s: the grip %s now (weapondrawnpose 46 z %g)", what, refuse ? "may not flip" : "may flip", may_z));
		if (refuse != 0.0f)
		{
			ternary_77533 = -1.0f;
		}
		else
		{
			ternary_77533 = 1.0f;
		}
		t7 = may.z == ternary_77533;
		if (refuse != 0.0f)
		{
			ternary_77534 = qstr::may_not_flip.id ();
		}
		else
		{
			ternary_77534 = qstr::may_flip.id ();
		}
		bi::sprintf (qstr::s_the_grip_s_now_weapondrawnpose, what, ternary_77534, may.z);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// vr_fgt_flips = vr_revgrip_flips;
		G->vr_fgt_flips = G->vr_revgrip_flips;
		// vr_fgt_refused = vr_revgrip_refused;
		G->vr_fgt_refused = G->vr_revgrip_refused;
		// vr_fgt_rev = VR_RG_Reversed();
		G->vr_fgt_rev = qc::VR_RG_Reversed (self);
		// VR_RevGrip_Flip(h); // (the eject button's flip: VR_RevGrip_HandFrame; the flat holster menu's FLIP GRIP)
		qc::VR_RevGrip_Flip (self, h);
		// float flipped = VR_RG_Reversed() != vr_fgt_rev;
		F (OFS_RETURN) = qc::VR_RG_Reversed (self);
		flipped = F (OFS_RETURN) != G->vr_fgt_rev;
		// if(refuse)
		if (refuse != 0.0f)
		{
			// VR_Test_Check(!flipped && vr_revgrip_flips == vr_fgt_flips && vr_revgrip_refused == vr_fgt_refused + 1,
			t8 = G->vr_revgrip_flips == G->vr_fgt_flips;
			t7 = ((!flipped) && t8) && G->vr_revgrip_refused == (G->vr_fgt_refused + 1.0f);
			// sprintf("%s: the flip refused (grip %s, flips %g, refused %g)", what, VR_RG_Reversed() ? "reversed" : "upright",
			t8 = qc::VR_RG_Reversed (self) != 0.0f;
			if (QI (t8))
			{
				ternary_77536 = qstr::reversed.id ();
			}
			else
			{
				ternary_77536 = qstr::upright.id ();
				// vr_revgrip_flips - vr_fgt_flips, vr_revgrip_refused - vr_fgt_refused));
			}
			bi::sprintf (qstr::s_the_flip_refused_grip_s,
			             what,
			             ternary_77536,
			             G->vr_revgrip_flips - G->vr_fgt_flips,
			             G->vr_revgrip_refused - G->vr_fgt_refused);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(flipped && vr_revgrip_flips == vr_fgt_flips + 1 && vr_revgrip_refused == vr_fgt_refused,
		}
		else
		{
			t7 = flipped != 0.0f;
			if (QI (t7))
			{
				t7 = G->vr_revgrip_flips == (G->vr_fgt_flips + 1.0f);
			}
			t7 = (flipped && t7) && (G->vr_revgrip_refused == G->vr_fgt_refused);
			// sprintf("%s: flips (grip %s, flips %g, refused %g)", what, VR_RG_Reversed() ? "reversed" : "upright",
			t8 = qc::VR_RG_Reversed (self) != 0.0f;
			if (QI (t8))
			{
				ternary_77537 = qstr::reversed.id ();
			}
			else
			{
				ternary_77537 = qstr::upright.id ();
				// vr_revgrip_flips - vr_fgt_flips, vr_revgrip_refused - vr_fgt_refused));
			}
			bi::sprintf (qstr::s_flips_grip_s_flips_g,
			             what,
			             ternary_77537,
			             G->vr_revgrip_flips - G->vr_fgt_flips,
			             G->vr_revgrip_refused - G->vr_fgt_refused);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			// VR_ET_To(31);
		}
		qc::VR_ET_To (31.0f);
		// };
		return;
	}
	// else if(vr_et_s == 31 && t > 0.3)
	if ((G->vr_et_s == 31.0f) && (t > 0.300000012f))
	{
		// VR_Test_Print(sprintf("flipgate: (%s: after the flip, aiming two-handed %g, the off hand's grip %g)\n", what, VRGet2HAiming(p),
		t10 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		// weaponanygrip(p, off)));
		bi::weaponanygrip (Ent (p), off);
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::flipgate_s_after_the_flip_aiming, what, t10, F (OFS_RETURN)).bits ())));
		// localcmd("-graboff\n");
		bi::localcmd (qstr::graboff_nl);
		// localcmd("tune vr_revgrip_2h_gate 1\n");
		bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
		// VR_EH_NextCase();
		qc::VR_EH_NextCase (self);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FGT_Spot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FGT_Spot (game::self (), F (OFS_PARM0));
}
void VR_FGT_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_FGT_Begin ();
	QCPP_DONEG ();
}
void VR_FGT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FGT_Frame (game::self ());
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
