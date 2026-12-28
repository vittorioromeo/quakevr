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
	float i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		if (bi::weaponhotspotinfo (self, qk::cVR_MainHand, i, 0.0f) == xType)
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_flipgate_test.qc:34
void VR_FGT_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_Begin);
	qc::VR_Test_BeginFlags (qstr::flipgate, qk::VR_TEST_LOUD);
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	G->vr_fg_spot = -1.0f;
	G->vr_et_on = 45.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_flipgate_test.qc:48
void VR_FGT_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_Frame);
	float t3, t7;
	int p = self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	float off = qk::cVR_OffHand;
	float c = G->vr_et_case;
	if (c > 8.0f)
	{
		bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		qc::VR_Test_Verdict ();
		G->vr_et_on = 0.0f;
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_g_state_g, c, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::graboff_nl);
		bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
		qc::VR_EH_NextCase (self);
		return;
	}
	float sword = (c >= 4.0f) && (c <= 7.0f);
	// 0 one hand, 1 the 2H hotspot, 2 anywhere, 3 the blade
	float k = c == 8.0f ? 2.0f : c - (sword != 0.0f ? 4.0f : 0.0f);
	float refuse = ((k == 2.0f) || (k == 3.0f)) && (c != 8.0f);
	// k == 0 ? "one hand" : (k == 1 ? "the off hand on its 2H grip hotspot" : (k == 2 ? "the off hand near its tip (anywhere)" : "the off hand on its blade (half-swor
	int ternary_77510 = sword != 0.0f ? qstr::the_knight_s_sword.id () : qstr::the_dagger.id ();
	int ternary_77511 = k == 0.0f ? qstr::one_hand.id ()
	                              : (k == 1.0f ? qstr::the_off_hand_on_its_2h.id ()
	                                           : (k == 2.0f ? qstr::the_off_hand_near_its_tip.id ()
	                                                        : qstr::the_off_hand_on_its_blade.id ()));
	int what = bi::sprintf (qstr::s_s, ternary_77510, ternary_77511).id ();
	if (c == 8.0f)
	{
		what = bi::strcat (Str (what), qstr::vr_revgrip_2h_gate_0).id ();
	}
	if (c == 3.0f)
	{
		qc::VR_Test_Print (qstr::flipgate_case_3_the_dagger_has);
		qc::VR_EH_NextCase (self);
		return;
	}
	glm::vec3 eye = qc::VRGetHeadPos (Ent (p));
	bi::makevectors (E (p)->v_viewangle);
	// (the main hand's place, before you, a little low)
	glm::vec3 before = ((eye + (G->v_forward * 20.0f)) + (G->v_right * 4.0f)) - (G->v_up * 10.0f);
	float held = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
	if ((k == 2.0f) && (!sword))
	{
		held = bi::weaponanygrip (Ent (p), off) == 2.0f;
	}
	if (G->vr_et_s == 0.0f)
	{
		bi::localcmd (Str (c == 8.0f ? qstr::tune_vr_revgrip_2h_gate_0.id () : qstr::tune_vr_revgrip_2h_gate_1.id ()));
		glm::vec3 v0 = (before - (G->v_right * 30.0f)) - (G->v_up * 10.0f);
		bi::localcmd (bi::sprintf (qstr::graboff_nl_vr_mock_hand_to, v0, before, before + (G->v_forward * 400.0f)));
		qc::VR_ET_To (1.0f);
		return;
	}
	if (((G->vr_et_s == 1.0f) &&
	     ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
	    (t > 0.200000003f))
	{
		qc::VR_EH_Give (self, WID_SWORD, sword != 0.0f ? 0.0f : qc::VR_RG_Dagger ());
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && (t > 0.400000006f))
	{
		glm::vec3 to = glm::vec3 (0.0f, 0.0f, 0.0f);
		if ((k == 1.0f) || (k == 3.0f))
		{
			float spot = qc::VR_FGT_Spot (self, k == 1.0f ? 1.0f : 2.0f);
			t3 = spot >= 0.0f;
			bi::sprintf (qstr::s_the_hotspot_there_g, what, spot);
			qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
			if (spot < 0.0f)
			{
				qc::VR_EH_NextCase (self);
				return;
			}
			to = bi::weaponhotspot (Ent (p), h, spot);
		}
		else if (k == 2.0f)
		{
			int b = qc::VR_Blow (self, h).ofs ();
			to = E (b)->mh_grip + ((E (b)->mh_far - E (b)->mh_grip) * (sword != 0.0f ? 0.200000003f : 0.600000024f));
			t3 = qbi::vlen (E (b)->mh_far - E (b)->mh_grip);
			float t90 = qbi::vlen (
			    to - ((self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand))));
			qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::flipgate_s_the_blade_1f_long, what, t3, t90).bits ())));
		}
		if (k == 0.0f)
		{
			qc::VR_ET_To (30.0f);
			return;
		}
		G->vr_fgt_to = to;
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v, to));
		qc::VR_ET_To (10.0f);
		return;
	}
	if ((G->vr_et_s == 10.0f) && (t > 0.200000003f))
	{
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v_2, G->vr_fgt_to));
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((G->vr_et_s == 11.0f) && (held || (t > 1.0f)))
	{
		t7 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		bi::weaponanygrip (Ent (p), off);
		bi::sprintf (qstr::s_held_two_handed_so_aiming, what, t7, F (OFS_RETURN));
		qc::VR_Test_Check (held, Str (QI (F (OFS_RETURN))));
		qc::VR_ET_To (30.0f);
		return;
	}
	if ((G->vr_et_s == 30.0f) && (t > 0.200000003f))
	{
		glm::vec3 may = bi::weapondrawnpose (Ent (p), h, 46.0f);
		t7 = may.z == (refuse != 0.0f ? -1.0f : 1.0f);
		bi::sprintf (qstr::s_the_grip_s_now_weapondrawnpose,
		             what,
		             refuse != 0.0f ? qstr::may_not_flip.id () : qstr::may_flip.id (),
		             may.z);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		G->vr_fgt_flips = G->vr_revgrip_flips;
		G->vr_fgt_refused = G->vr_revgrip_refused;
		G->vr_fgt_rev = qc::VR_RG_Reversed (self);
		// (the eject button's flip: VR_RevGrip_HandFrame; the flat holster menu's FLIP GRIP)
		qc::VR_RevGrip_Flip (self, h);
		F (OFS_RETURN) = qc::VR_RG_Reversed (self);
		float flipped = F (OFS_RETURN) != G->vr_fgt_rev;
		if (refuse != 0.0f)
		{
			t7 = ((!flipped) && (G->vr_revgrip_flips == G->vr_fgt_flips)) &&
			     G->vr_revgrip_refused == (G->vr_fgt_refused + 1.0f);
			int ternary_77536 = qc::VR_RG_Reversed (self) != 0.0f ? qstr::reversed.id () : qstr::upright.id ();
			bi::sprintf (qstr::s_the_flip_refused_grip_s,
			             what,
			             ternary_77536,
			             G->vr_revgrip_flips - G->vr_fgt_flips,
			             G->vr_revgrip_refused - G->vr_fgt_refused);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t7 = (flipped && (G->vr_revgrip_flips == (G->vr_fgt_flips + 1.0f))) &&
			     (G->vr_revgrip_refused == G->vr_fgt_refused);
			int ternary_77537 = qc::VR_RG_Reversed (self) != 0.0f ? qstr::reversed.id () : qstr::upright.id ();
			bi::sprintf (qstr::s_flips_grip_s_flips_g,
			             what,
			             ternary_77537,
			             G->vr_revgrip_flips - G->vr_fgt_flips,
			             G->vr_revgrip_refused - G->vr_fgt_refused);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_ET_To (31.0f);
		return;
	}
	if ((G->vr_et_s == 31.0f) && (t > 0.300000012f))
	{
		float t10 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		bi::weaponanygrip (Ent (p), off);
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::flipgate_s_after_the_flip_aiming, what, t10, F (OFS_RETURN)).bits ())));
		bi::localcmd (qstr::graboff_nl);
		bi::localcmd (qstr::tune_vr_revgrip_2h_gate_1);
		qc::VR_EH_NextCase (self);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
