// vr_embed_prop_test.cpp -- the game code of QuakeC's vr_embed_prop_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_embed.h"
#include "decls/vr.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_embed_prop_test.h"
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
constexpr int VR_EQ_Begin = 4248;
constexpr int VR_EQ_Across = 4249;
constexpr int VR_EQ_Crate = 4250;
constexpr int VR_EQ_Gib = 4251;
constexpr int VR_EQ_Step = 4252;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_gib_on_the_blade_in {59787}; // "a gib on the blade in the main hand"
constexpr game::StrImm a_held_handle_pulls_the_crate {59779}; // "a held handle pulls the crate (%.1f units of the hand's 2..."
constexpr game::StrImm a_sword_s_stab_into_a {59774}; // "a sword's stab into a crate stays in, held (kind %g)"
constexpr game::StrImm dragged_aside_still_held {59778}; // "dragged aside: still held"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm graboff_nl {59093}; // "+graboff\n"
constexpr game::StrImm graboff_nl_2 {59096}; // "-graboff\n"
constexpr game::StrImm held_still_the_handle_is_in {59776}; // "held still, the handle is in the real hand (%.1f units of..."
constexpr game::StrImm it_takes_hold_only_with_the {59793}; // "it takes hold only with the hand at the gib as drawn (%.1..."
constexpr game::StrImm its_hold_2f_units_from_the {59791}; // "its hold %.2f units from the hand, %.2f from the gib's mi..."
constexpr game::StrImm let_go_of_it_stays_in {59749}; // "let go of: it stays in the crate (kind %g)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54936}; // "-1"
constexpr game::StrImm n16_units_off_it_no_hold {59792}; // "16 units off it, no hold (%g tries before it took)"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm propblade {59773}; // "propblade"
constexpr game::StrImm pulled_along_the_blade_past_its {59798}; // "pulled along the blade past its tip, the hand has it (on ..."
constexpr game::StrImm pulled_off_the_blade_the_hand {59801}; // "pulled off the blade, the hand stays on the gib's surface..."
constexpr game::StrImm pulling_the_crate_drags_the_blade {59785}; // "pulling the crate drags the blade: pushed %.1f units, whe..."
constexpr game::StrImm reset {59352}; // "reset"
constexpr game::StrImm s_as_it_took_hold_the {59796}; // "%s: as it took hold the drawn hand snapped %.1f cm onto t..."
constexpr game::StrImm s_held_still_the_handle_1f {59775}; // "%s: held, still: the handle %.1f units from the real hand..."
constexpr game::StrImm s_off_the_blade_in_the {59800}; // "%s: off the blade, in the hand: the hand %.2f cm from its..."
constexpr game::StrImm s_the_hand_moved_20_units {59777}; // "%s: the hand moved 20 units aside in 1 s: the crate came ..."
constexpr game::StrImm s_the_other_hand_took_hold {59790}; // "%s: the other hand took hold of the gib %.1f units off th..."
constexpr game::StrImm s_the_wrist_turned_20_degrees {59782}; // "%s: the wrist turned 20 degrees: the blade (the crate wit..."
constexpr game::StrImm the_drawn_hand_snaps_onto_the {59797}; // "the drawn hand snaps onto the gib's surface (%.1f cm, und..."
constexpr game::StrImm the_gib_came_off_the_blade {59788}; // "the gib came off the blade before any grip"
constexpr game::StrImm the_hand_s_hold_is_on {59794}; // "the hand's hold is on the gib's drawn surface, where the ..."
constexpr game::StrImm the_handle_stays_in_the_hand {59780}; // "the handle stays in the hand (%.1f units off across the b..."
constexpr game::StrImm the_handle_still_in_the_hand {59784}; // "the handle still in the hand (%.1f units off across the b..."
constexpr game::StrImm the_other_hand_didn_t_get {59789}; // "the other hand didn't get to its place (%.1f units from i..."
constexpr game::StrImm the_other_hand_never_took_hold {59795}; // "the other hand never took hold of the gib, down to the bl..."
constexpr game::StrImm the_wrist_turned_on_a_blade {59783}; // "the wrist turned on a blade in a crate: still held, the c..."
constexpr game::StrImm vr_embed_probe {59351}; // "vr_embed_probe"
constexpr game::StrImm vr_embed_probe_gibsnap {52043}; // "vr_embed_probe_gibsnap"
constexpr game::StrImm vr_embed_skewer_most {52079}; // "vr_embed_skewer_most"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_mock_hand_aim_main_off {59189}; // "vr_mock_hand_aim main off\n"
constexpr game::StrImm vr_mock_hand_to_absolute_0 {59786}; // "vr_mock_hand_to_absolute 0\n+grabmain\n"
constexpr game::StrImm vr_mock_hand_to_absolute_0_2 {59219}; // "vr_mock_hand_to_absolute 0\n"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_mock_hand_turn_main_0 {59781}; // "vr_mock_hand_turn main 0 1 0\n"
constexpr game::StrImm vr_mock_hand_glide_0_nl {59381}; // "vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n"
} // namespace qstr

// The gib's pull off the blade (states 30-31): the other hand's path, along the blade's line as it was when the pull
// began. Not along its line each frame: the hand on the gib turns the sword in the main hand as it pulls (5 units at the
// tip), and a hand chasing the line it moves swung wider each frame until it tore the gib off (10-12 m/s, 15-18 cm),
// burst on the blade (14/1 "29.31 cm off" in every tree back to flipgrip2, 540efb37f3; ROUND26 propblade).
struct PropbladePull
{
	glm::vec3 from {0.f}; // the hand where the pull began
	glm::vec3 way {0.f}; // the blade's way then (to its tip)
	float back = 0.f; // vr_ets_hb then
};
PropbladePull propbladePull;
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embed_prop_test.qc:25
void VR_EQ_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EQ_Begin);
	// VR_Test_BeginFlags("propblade", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::propblade, qk::VR_TEST_LOUD);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// vr_ep_props = cvar_hget(cvarh_vr_embed_props);
	F (OFS_PARM0) = G->cvarh_vr_embed_props;
	QCPP_BUILTIN (303660, 1, 241); // cvar_hget
	G->vr_ep_props = F (OFS_RETURN);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_et_on = 34;
	G->vr_et_on = 34.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_embed_prop_test.qc:38
float VR_EQ_Across (Ent self, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EQ_Across);
	glm::vec3 gap;
	// vector gap = w.origin - VRGetHandPos(cVR_MainHand);
	gap = E (w)->origin - ((self->handpos * 1.0f) + (self->offhandpos * 0.0f));
	// vr_eq_along = gap * w.vr_stick_dir;
	G->vr_eq_along = qdot (gap, E (w)->vr_stick_dir);
	// return vlen(gap - w.vr_stick_dir * vr_eq_along);
	return qbi::vlen (gap - (E (w)->vr_stick_dir * G->vr_eq_along));
}

// vr_embed_prop_test.qc:45
void VR_EQ_Crate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EQ_Crate);
	float t2 = F (85062); // (read before written on a path: the VM's slot)
	float t, still, settled, turnAlong, turnedBy, across, pushed, drift, t0;
	int p, c, w;
	glm::vec3 went, v3;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_s < 10)
	if (G->vr_et_s < 10.0f)
	{
		// if(vr_et_s == 0 && vr_ee_target == world)
		if ((G->vr_et_s == 0.0f) && (G->vr_ee_target == G->world))
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// localcmd("vr_mock_hand_to_absolute 1\n"); // (as test 30 puts the hand)
			bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
			// vr_ee_target = VR_EP_Crate(1, 50);
			G->vr_ee_target = qc::VR_EP_Crate (1.0f, 50.0f);
		}
		// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
		t0 = qc::VR_EH_Blow (13.0f, 6.0f, 0.0f, 0.0f, t) != 0.0f;
		if (QI (t0))
		{
			// VR_ET_To(10);
			qc::VR_ET_To (10.0f);
		}
		// return;
		return;
	}
	// entity c = vr_et_m;
	c = G->vr_et_m.ofs ();
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// if(vr_et_s == 10)
	if (G->vr_et_s == 10.0f)
	{
		// VR_Test_Check(w != world && w.vr_stick_kind == AXESTICK_PROP && w.vr_stick_ent == c, sprintf("a sword's stab into a crate stays in, held (kind %g)", w.vr_stick_
		t0 = w != G->world.ofs ();
		if (QI (t0))
		{
			t2 = E (w)->vr_stick_kind == qk::AXESTICK_PROP;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (w)->vr_stick_ent.ofs () == c;
		}
		t0 = t0 && t2;
		bi::sprintf (qstr::a_sword_s_stab_into_a, E (w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_EP_Next();
			qc::VR_EP_Next (game::self ());
			// return;
			return;
		}
		// vr_et_w = w;
		G->vr_et_w = Ent (w);
		// localcmd("vr_mock_hand_aim main off\n");
		bi::localcmd (qstr::vr_mock_hand_aim_main_off);
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11 && t > 0.5)
	if ((G->vr_et_s == 11.0f) && (t > 0.5f))
	{
		// float still = VR_EQ_Across(vr_et_w);
		still = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		// VR_Test_Print(sprintf("%s: held, still: the handle %.1f units from the real hand across the blade (%.1f along it: the stab's own, its slack), by its handle %g\n
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_held_still_the_handle_1f, G->vr_test_tag, still, G->vr_eq_along, E (G->vr_et_w)->vr_hold_byhandle)
		        .bits ())));
		// VR_Test_Check(w == vr_et_w && still <= 1.5, sprintf("held still, the handle is in the real hand (%.1f units off across the blade, 1.5 allowed; held %g)", still,
		t0 = (w == G->vr_et_w.ofs ()) && (still <= 1.5f);
		bi::sprintf (qstr::held_still_the_handle_is_in, still, float (w == G->vr_et_w.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_ep_at = c.origin;
		G->vr_ep_at = E (c)->origin;
		// vr_ep_from = VRGetHandPos(cVR_MainHand);
		G->vr_ep_from = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		// vr_eq_gap = 0;
		G->vr_eq_gap = 0.0f;
		// VR_EH_HandTo(vr_ep_from + VR_AxeStick_Turn(vr_eh_fw, '0 0 1', 90) * 20, 1);
		v3 = qc::VR_AxeStick_Turn (G->vr_eh_fw, glm::vec3 (0.0f, 0.0f, 1.0f), 90.0f) * 20.0f;
		qc::VR_EH_HandTo (G->vr_ep_from + v3, 1.0f);
		// VR_ET_To(12);
		qc::VR_ET_To (12.0f);
		// };
		return;
	}
	// else if(vr_et_s == 12)
	if (G->vr_et_s == 12.0f)
	{
		// vr_eq_gap = max(vr_eq_gap, VR_EQ_Across(vr_et_w));
		F (OFS_RETURN) = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		G->vr_eq_gap = qbi::max_ (G->vr_eq_gap, F (OFS_RETURN));
		// if(t > 1.6 || w != vr_et_w)
		if (!((t > 1.60000002f) || (w != G->vr_et_w.ofs ())))
		{
			return;
		}
		// vector went = c.origin - vr_ep_at;
		went = E (c)->origin - G->vr_ep_at;
		// went_z = 0;
		went.z = 0.0f;
		// float settled = VR_EQ_Across(vr_et_w);
		settled = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		// vr_test_tag, vlen(went), vr_eq_gap, settled, vr_et_w.vr_hold_proppull));
		F (OFS_RETURN) = qbi::vlen (went);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_the_hand_moved_20_units,
		                 G->vr_test_tag,
		                 F (OFS_RETURN),
		                 G->vr_eq_gap,
		                 settled,
		                 E (G->vr_et_w)->vr_hold_proppull)
		        .bits ())));
		// VR_Test_Check(w == vr_et_w, "dragged aside: still held");
		qc::VR_Test_Check (float (w == G->vr_et_w.ofs ()), qstr::dragged_aside_still_held);
		// VR_Test_Check(vlen(went) >= 8, sprintf("a held handle pulls the crate (%.1f units of the hand's 20, at least 8)", vlen(went)));
		t0 = qbi::vlen (went) >= 8.0f;
		F (OFS_RETURN) = qbi::vlen (went);
		bi::sprintf (qstr::a_held_handle_pulls_the_crate, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(settled <= 3, sprintf("the handle stays in the hand (%.1f units off across the blade settled, 3 allowed; %.1f at most on the way)", settled, vr_eq
		t0 = settled <= 3.0f;
		bi::sprintf (qstr::the_handle_stays_in_the_hand, settled, G->vr_eq_gap);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w != vr_et_w)
		if (w != G->vr_et_w.ofs ())
		{
			// VR_ET_To(13);
			qc::VR_ET_To (13.0f);
			// return;
			return;
		}
		// vr_eq_dir0 = vr_et_w.vr_stick_dir;
		G->vr_eq_dir0 = E (G->vr_et_w)->vr_stick_dir;
		// vr_eq_turned = 0;
		G->vr_eq_turned = 0.0f;
		// VR_ET_To(15);
		qc::VR_ET_To (15.0f);
		// };
		return;
	}
	// else if(vr_et_s == 15)
	if (G->vr_et_s == 15.0f)
	{
		// if(vr_eq_turned < 20)
		if (G->vr_eq_turned < 20.0f)
		{
			// vr_eq_turned = vr_eq_turned + 1;
			G->vr_eq_turned = G->vr_eq_turned + 1.0f;
			// localcmd("vr_mock_hand_turn main 0 1 0\n");
			bi::localcmd (qstr::vr_mock_hand_turn_main_0);
			// else if(t > 1 || w != vr_et_w)
			return;
		}
		if (!((t > 1.0f) || (w != G->vr_et_w.ofs ())))
		{
			return;
		}
		// float turnAlong = vr_et_w.vr_stick_dir * vr_eq_dir0;
		turnAlong = qdot (E (G->vr_et_w)->vr_stick_dir, G->vr_eq_dir0);
		// float turnedBy = atan2(vlen(vr_et_w.vr_stick_dir - vr_eq_dir0 * turnAlong), turnAlong) * 57.29578;
		turnedBy = bi::atan2 (qbi::vlen (E (G->vr_et_w)->vr_stick_dir - (G->vr_eq_dir0 * turnAlong)), turnAlong) *
		           57.2957802f;
		// float across = VR_EQ_Across(vr_et_w);
		across = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		// VR_Test_Print(sprintf("%s: the wrist turned 20 degrees: the blade (the crate with it) turned %.1f degrees, the handle %.1f units from the real hand across the b
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::s_the_wrist_turned_20_degrees, G->vr_test_tag, turnedBy, across, E (G->vr_et_w)->vr_hold_proppull)
		        .bits ())));
		// VR_Test_Check(w == vr_et_w && turnedBy <= 20, sprintf("the wrist turned on a blade in a crate: still held, the crate turns no further than the wrist (%.1f of it
		t0 = (w == G->vr_et_w.ofs ()) && (turnedBy <= 20.0f);
		bi::sprintf (qstr::the_wrist_turned_on_a_blade, turnedBy, float (w == G->vr_et_w.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(across <= 3, sprintf("the handle still in the hand (%.1f units off across the blade, 3 allowed)", across));
		t0 = across <= 3.0f;
		bi::sprintf (qstr::the_handle_still_in_the_hand, across);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// VR_ET_To(13);
		qc::VR_ET_To (13.0f);
		// };
		return;
	}
	// else if(vr_et_s == 13 && t > 0.4)
	t2 = t > 0.400000006f;
	if ((G->vr_et_s == 13.0f) && t2)
	{
		// VR_Test_Check(VR_EH_Blade() == world && vr_et_w.vr_stick_kind == AXESTICK_PROP && vr_et_w.vr_stick_ent == c, sprintf("let go of: it stays in the crate (kind %g)
		I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
		t0 = I (OFS_RETURN) == G->world.ofs ();
		if (QI (t0))
		{
			t2 = E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_PROP;
		}
		t0 = (t0 && t2) && E (G->vr_et_w)->vr_stick_ent.ofs () == c;
		bi::sprintf (qstr::let_go_of_it_stays_in, E (G->vr_et_w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_eq_d0 = vlen(vr_et_w.vr_stick_at - c.origin);
		G->vr_eq_d0 = qbi::vlen (E (G->vr_et_w)->vr_stick_at - E (c)->origin);
		// vr_ep_at = c.origin;
		G->vr_ep_at = E (c)->origin;
		// physicspush(c, (c.absmin + c.absmax) * 0.5, vr_eh_fw * 250);
		v3 = (E (c)->absmin + E (c)->absmax) * 0.5f;
		bi::physicspush (Ent (c), v3, G->vr_eh_fw * 250.0f);
		// VR_ET_To(14);
		qc::VR_ET_To (14.0f);
		// };
		return;
	}
	// else if(vr_et_s == 14 && t > 0.6)
	t2 = t > 0.600000024f;
	if ((G->vr_et_s == 14.0f) && t2)
	{
		// float pushed = vlen(c.origin - vr_ep_at);
		pushed = qbi::vlen (E (c)->origin - G->vr_ep_at);
		// float drift = fabs(vlen(vr_et_w.vr_stick_at - c.origin) - vr_eq_d0);
		drift = qbi::fabs (qbi::vlen (E (G->vr_et_w)->vr_stick_at - E (c)->origin) - G->vr_eq_d0);
		// VR_Test_Check(pushed > 4 && vr_et_w.vr_stick_kind == AXESTICK_PROP && drift < 1,
		t0 = pushed > 4.0f;
		if (QI (t0))
		{
			t2 = E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_PROP;
		}
		t0 = t0 && t2;
		t0 = t0 && (drift < 1.0f);
		// sprintf("pulling the crate drags the blade: pushed %.1f units, where the blade went in stays on it (%.2f units off its place on the crate, 1 allowed)", pushed,
		bi::sprintf (qstr::pulling_the_crate_drags_the_blade, pushed, drift);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_EP_Next();
		qc::VR_EP_Next (game::self ());
	}
	// };
}

// vr_embed_prop_test.qc:152
void VR_EQ_Gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EQ_Gib);
	float t1 = F (77530); // (read before written on a path: the VM's slot)
	float t2 = F (77531); // (read before written on a path: the VM's slot)
	float t3 = F (77532); // (read before written on a path: the VM's slot)
	float t9 = F (77538); // (read before written on a path: the VM's slot)
	float t10 = F (77539); // (read before written on a path: the VM's slot)
	float t, h, from, r, again, snap, drawnOff, turned, gap, off, t0, t4, t7, t8, t11, t13, t14;
	int p, g_;
	glm::vec3 hp, hold, now, f1, u1, ternary, v0, v28, v40;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity g = vr_ets_g[0];
	g_ = G->vr_ets_g[0];
	// float h = cVR_OffHand;
	h = 0.0f;
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// cvar_set("vr_embed_skewer_most", "3");
		bi::tune_set (qstr::vr_embed_skewer_most, qstr::n3);
		// cvar_set("vr_embed_probe", "reset");
		bi::cvar_set (qstr::vr_embed_probe, qstr::reset);
		// cvar_set("vr_embed_probe_gibsnap", "-1");
		bi::cvar_set (qstr::vr_embed_probe_gibsnap, qstr::n1);
		// localcmd("vr_mock_hand_to_absolute 0\n+grabmain\n"); // (as test 21 places the other hand)
		bi::localcmd (qstr::vr_mock_hand_to_absolute_0);
		// VR_ET_To(10);
		qc::VR_ET_To (10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand))
	t0 = G->vr_et_s == 10.0f;
	if (QI (t0))
	{
		t1 = E (p)->vrbits0;
		t2 = (float)((int)t1 & 8);
		t3 = !t2;
		t4 = !t3;
		t9 = (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f;
		t10 = t4 + t9;
	}
	if (t0 && t10)
	{
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give (game::self (), 13.0f, 0.0f);
		// VR_Blow(cVR_MainHand).mh_far = '0 0 0';
		I (OFS_RETURN) = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
		Ent (I (OFS_RETURN)).set (&qfields::mh_far, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_ET_To(1); // (its line, from the next frame's melee)
		qc::VR_ET_To (1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && VR_Blow(cVR_MainHand).mh_far != '0 0 0')
	t0 = G->vr_et_s == 1.0f;
	if (QI (t0))
	{
		v0 = E (qc::VR_Blow (game::self (), qk::cVR_MainHand))->mh_far;
		t1 = qvne (v0, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (t0 && t1)
	{
		// makevectors(p.v_angle);
		bi::makevectors (E (p)->v_angle);
		// vr_ets_g[0] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
		QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
		G->vr_ets_g[0] = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN)).ofs ();
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && g.takedamage)
	if ((G->vr_et_s == 2.0f) && E (g_)->takedamage)
	{
		// VR_ETS_PutOn(g, 0);
		qc::VR_ETS_PutOn (Ent (g_), 0.0f);
		// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
		qc::VR_ETS_Blow (Ent (p), Ent (g_), qk::VR_MKIND_STAB, 6.0f);
		// VR_Test_Check(g.vr_gib && g.vr_skewer_p == p, "a gib on the blade in the main hand");
		t0 = E (g_)->vr_gib;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (g_)->vr_skewer_p.ofs () == p;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::a_gib_on_the_blade_in);
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty (Ent (p), h);
		// vr_eq_off = 16;
		G->vr_eq_off = 16.0f;
		// vr_eq_tries = 0;
		G->vr_eq_tries = 0.0f;
		// VR_ET_To(20);
		qc::VR_ET_To (20.0f);
		// };
		return;
	}
	// else if(vr_et_s == 20 && t > 0.3)
	if ((G->vr_et_s == 20.0f) && (t > 0.300000012f))
	{
		// if(g.vr_skewer_p != p)
		if (E (g_)->vr_skewer_p.ofs () != p)
		{
			// VR_Test_Check(FALSE, "the gib came off the blade before any grip");
			qc::VR_Test_Check (0.0f, qstr::the_gib_came_off_the_blade);
			// VR_ET_To(40);
			qc::VR_ET_To (40.0f);
			// return;
			return;
		}
		// vr_et_at = VR_ETS_OffHandOn(g, VR_Skewer_Back(g, VR_Skewer_Line(g)), -vr_eq_off); // (on the other hand's own side of the blade)
		F (OFS_RETURN) = qc::VR_Skewer_Line (Ent (g_));
		F (OFS_RETURN) = qc::VR_Skewer_Back (Ent (g_), F (OFS_RETURN));
		G->vr_et_at = qc::VR_ETS_OffHandOn (Ent (g_), F (OFS_RETURN), 0.0f - G->vr_eq_off);
		// VR_ET_To(21);
		qc::VR_ET_To (21.0f);
		// };
		return;
	}
	// else if(vr_et_s == 21 && vlen(VRGetEntHandVel(p, h)) < 0.5 && (vlen(VRGetHandPos(h) - vr_et_at) < 1 || t > 0.5)) // (settled: its jump there is no yank)
	t0 = G->vr_et_s == 21.0f;
	if (QI (t0))
	{
		t2 = qbi::vlen ((E (p)->handvel * float (h != qk::cVR_OffHand)) +
		                (E (p)->offhandvel * float (h == qk::cVR_OffHand))) < 0.5f;
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		t3 = qbi::vlen (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                 (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
		                G->vr_et_at) < 1.0f;
		t3 = t3 || (t > 0.5f);
	}
	if (t0 && t3)
	{
		// if(vlen(VRGetHandPos(h) - vr_et_at) >= 1)
		t3 = qbi::vlen (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                 (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
		                G->vr_et_at) >= 1.0f;
		if (QI (t3))
		{
			// VR_Test_Check(FALSE, sprintf("the other hand didn't get to its place (%.1f units from it, %.1f off the line; the hand %v, its place %v, you %v)", vlen(VRGetHand
			t4 = qbi::vlen (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                 (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
			                G->vr_et_at);
			bi::sprintf (qstr::the_other_hand_didn_t_get,
			             t4,
			             G->vr_eq_off,
			             (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                 (E (G->self)->offhandpos * float (h == qk::cVR_OffHand)),
			             G->vr_et_at,
			             E (p)->origin);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			// VR_ET_To(40);
			qc::VR_ET_To (40.0f);
			// return;
			return;
		}
		// localcmd("+graboff\n");
		bi::localcmd (qstr::graboff_nl);
		// vr_eq_tries = vr_eq_tries + 1;
		G->vr_eq_tries = G->vr_eq_tries + 1.0f;
		// VR_ET_To(22);
		qc::VR_ET_To (22.0f);
		// };
		return;
	}
	// else if(vr_et_s == 22 && t > 0.08)
	if ((G->vr_et_s == 22.0f) && (t > 0.0799999982f))
	{
		// if(g.vr_skewer_grip == h + 1)
		if (E (g_)->vr_skewer_grip == (h + 1.0f))
		{
			// vector hp = VRGetHandPos(h);
			hp = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			     (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			// float from = vlen(hp - g.vr_skewer_c);
			from = qbi::vlen (hp - E (g_)->vr_skewer_c);
			// float r = VR_Skewer_Radius(g);
			r = qc::VR_Skewer_Radius (Ent (g_));
			// vector hold = g.vr_skewer_c + g.vr_skewer_gripd;
			hold = E (g_)->vr_skewer_c + E (g_)->vr_skewer_gripd;
			// makevectors(VRGetEntHandRot(p, h));
			bi::makevectors (
			    (E (p)->handrot * float (h != qk::cVR_OffHand)) + (E (p)->offhandrot * float (h == qk::cVR_OffHand)));
			// float again = vlen(carryfit(g, hold, v_right));
			again = qbi::vlen (bi::carryfit (Ent (g_), hold, G->v_right, G->v_forward, G->v_up));
			// VR_Test_Print(strcat(sprintf("%s: the other hand took hold of the gib %.1f units off the blade's line, %.1f units from its middle (its box's width %.1f), try %g
			bi::sprintf (qstr::s_the_other_hand_took_hold, G->vr_test_tag, G->vr_eq_off, from, r, G->vr_eq_tries);
			// sprintf("its hold %.2f units from the hand, %.2f from the gib's middle (the ball's %.1f)\n", vlen(hold - hp), vlen(g.vr_skewer_gripd), r + VR_SKEWER_PALM)));
			t7 = F (OFS_RETURN);
			t8 = qbi::vlen (hold - hp);
			F (OFS_RETURN) = qbi::vlen (E (g_)->vr_skewer_gripd);
			bi::sprintf (qstr::its_hold_2f_units_from_the, t8, F (OFS_RETURN), r + qk::VR_SKEWER_PALM);
			qc::VR_Test_Print (Str (QI (bi::strcat (Str (QI (t7)), Str (QI (F (OFS_RETURN)))).bits ())));
			// VR_Test_Check(vr_eq_tries > 1, sprintf("16 units off it, no hold (%g tries before it took)", vr_eq_tries - 1));
			t7 = G->vr_eq_tries > 1.0f;
			bi::sprintf (qstr::n16_units_off_it_no_hold, G->vr_eq_tries - 1.0f);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(from <= r + VR_SKEWER_PALM, sprintf("it takes hold only with the hand at the gib as drawn (%.1f units from its middle, its box's width %.1f)", fro
			t7 = from <= (r + qk::VR_SKEWER_PALM);
			bi::sprintf (qstr::it_takes_hold_only_with_the, from, r);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vlen(hold - hp) <= 2 && again < 0.2, sprintf("the hand's hold is on the gib's drawn surface, where the hand is (%.2f units from the hand; the fit
			t7 = qbi::vlen (hold - hp) <= 2.0f;
			t7 = t7 && (again < 0.200000003f);
			F (OFS_RETURN) = qbi::vlen (hold - hp);
			bi::sprintf (qstr::the_hand_s_hold_is_on, F (OFS_RETURN), again);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			// VR_ET_To(30);
			qc::VR_ET_To (30.0f);
			// else
			return;
		}
		// localcmd("-graboff\n");
		bi::localcmd (qstr::graboff_nl_2);
		// VR_ET_To(23);
		qc::VR_ET_To (23.0f);
		// };
		return;
	}
	// else if(vr_et_s == 23 && t > 0.08 && !VR_HandGrabUtil_IsHandGrabbing(p, h))
	t8 = t > 0.0799999982f;
	t7 = (G->vr_et_s == 23.0f) && t8;
	if (QI (t7))
	{
		t9 = (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
		t8 = !(((!(!t9)) * (h != qk::cVR_OffHand)) +
		       ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand)));
	}
	if (t7 && t8)
	{
		// vr_eq_off = vr_eq_off - 1;
		G->vr_eq_off = G->vr_eq_off - 1.0f;
		// if(vr_eq_off < 0)
		if (G->vr_eq_off < 0.0f)
		{
			// VR_Test_Check(FALSE, "the other hand never took hold of the gib, down to the blade's line");
			qc::VR_Test_Check (0.0f, qstr::the_other_hand_never_took_hold);
			// VR_ET_To(40);
			qc::VR_ET_To (40.0f);
			// else
			return;
		}
		// VR_ET_To(20);
		qc::VR_ET_To (20.0f);
		// vr_et_t0 = time - 1; // (no wait: the next try)
		G->vr_et_t0 = G->time - 1.0f;
		// };
		return;
	}
	// else if(vr_et_s == 30 && t > 0.4) // (the drawn hand gone onto it: the engine's skewerDrawnHand)
	if ((G->vr_et_s == 30.0f) && (t > 0.400000006f))
	{
		// float snap = cvar_hget(cvarh_vr_embed_probe_gibsnap);
		snap = qbi::cvar_hget (G->cvarh_vr_embed_probe_gibsnap);
		// float drawnOff = cvar_hget(cvarh_vr_embed_probe_gib);
		drawnOff = qbi::cvar_hget (G->cvarh_vr_embed_probe_gib);
		// VR_Test_Print(sprintf("%s: as it took hold the drawn hand snapped %.1f cm onto the gib's surface; drawn there since, %.2f cm off at most\n", vr_test_tag, snap,
		qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::s_as_it_took_hold_the, G->vr_test_tag, snap, drawnOff).bits ())));
		// VR_Test_Check(snap >= 0 && snap < 6 && drawnOff >= 0 && drawnOff < 0.25, sprintf("the drawn hand snaps onto the gib's surface (%.1f cm, under 6; 9.3 onto the ba
		t7 = (snap >= 0.0f) && (snap < 6.0f);
		t7 = t7 && (drawnOff >= 0.0f);
		t7 = t7 && (drawnOff < 0.25f);
		bi::sprintf (qstr::the_drawn_hand_snaps_onto_the, snap, drawnOff);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// vr_eq_hold = g.vr_skewer_gripl;
		G->vr_eq_hold = E (g_)->vr_skewer_gripl;
		// vr_eq_turn = g.vr_skewer_gript;
		G->vr_eq_turn = E (g_)->vr_skewer_gript;
		// VR_Skewer_Line(g);
		qc::VR_Skewer_Line (Ent (g_));
		// vr_ets_hb = -((VRGetHandPos(h) - vr_skewer_tip) * vr_skewer_way); // (from where the hand is: no jump, which reads as a tug)
		G->vr_ets_hb = 0.0f - qdot (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                             (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
		                                G->vr_skewer_tip,
		                            G->vr_skewer_way);
		// vr_ets_ho = -vr_eq_off;
		G->vr_ets_ho = 0.0f - G->vr_eq_off;
		propbladePull.from = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                     (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
		propbladePull.way = G->vr_skewer_way;
		propbladePull.back = G->vr_ets_hb;
		// VR_ET_To(31);
		qc::VR_ET_To (31.0f);
		// };
		return;
	}
	// else if(vr_et_s == 31)
	if (G->vr_et_s == 31.0f)
	{
		// if(g.carry_player == p)
		if (E (g_)->carry_player.ofs () == p)
		{
			// VR_ET_To(32);
			qc::VR_ET_To (32.0f);
			// else if(t > 4 || g.vr_skewer_p != p)
			return;
		}
		t8 = t > 4.0f;
		if (!QI (t8))
		{
			t9 = E (g_)->vr_skewer_p.ofs () != p;
		}
		if (t8 || t9)
		{
			// VR_Test_Check(FALSE, sprintf("pulled along the blade past its tip, the hand has it (on the blade %g, gripped %g, carried %g)", g.vr_skewer_p == p, g.vr_skewer_g
			bi::sprintf (qstr::pulled_along_the_blade_past_its,
			             float (E (g_)->vr_skewer_p.ofs () == p),
			             E (g_)->vr_skewer_grip,
			             float (E (g_)->carry_player.ofs () == p));
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			// localcmd("-graboff\n");
			bi::localcmd (qstr::graboff_nl_2);
			// VR_ET_To(40);
			qc::VR_ET_To (40.0f);
			// else
			return;
		}
		// (was VR_ETS_OffHandStep(g, -(VR_Skewer_Radius(g) + 12), vr_ets_ho); now on the blade's line as the pull began, propbladePull: VR_ETS_OffHandStep's half a unit a frame along it)
		t8 = qc::VR_Skewer_Radius (Ent (g_)) + 12.0f;
		G->vr_ets_hb = G->vr_ets_hb + qbi::max_ (-0.5f, qbi::min_ (0.5f, (0.0f - t8) - G->vr_ets_hb));
		G->vr_et_at = propbladePull.from - propbladePull.way * (G->vr_ets_hb - propbladePull.back);
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl, G->vr_et_at));
		// };
		return;
	}
	// else if(vr_et_s == 32 && t > 0.03) // (a frame or two in the hand: before a gib that has lain about this long fades)
	if ((G->vr_et_s == 32.0f) && (t > 0.0299999993f))
	{
		// vector now = skewerhold(g, VRGetHandPos(h), VRGetEntHandRot(p, h), 0);
		v28 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		      (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
		now = bi::skewerhold (Ent (g_),
		                      v28,
		                      (E (p)->handrot * float (h != qk::cVR_OffHand)) +
		                          (E (p)->offhandrot * float (h == qk::cVR_OffHand)),
		                      0.0f);
		// makevectors(skewerhold(g, '0 0 0', VRGetEntHandRot(p, h), 1));
		bi::makevectors (bi::skewerhold (Ent (g_),
		                                 glm::vec3 (0.0f, 0.0f, 0.0f),
		                                 (E (p)->handrot * float (h != qk::cVR_OffHand)) +
		                                     (E (p)->offhandrot * float (h == qk::cVR_OffHand)),
		                                 1.0f));
		// vector f1 = v_forward;
		f1 = G->v_forward;
		// vector u1 = v_up;
		u1 = G->v_up;
		// makevectors(vr_eq_turn);
		bi::makevectors (G->vr_eq_turn);
		// float turned = max(vlen(f1 - v_forward), vlen(u1 - v_up)) * 57.3; // (the chord: degrees, near enough when small)
		t11 = qbi::vlen (f1 - G->v_forward);
		turned = qbi::max_ (t11, qbi::vlen (u1 - G->v_up)) * 57.2999992f;
		// makevectors(VRGetEntHandRot(p, h));
		bi::makevectors (
		    (E (p)->handrot * float (h != qk::cVR_OffHand)) + (E (p)->offhandrot * float (h == qk::cVR_OffHand)));
		// float gap = vlen(carryfit(g, VRGetHandPos(h), h == cVR_MainHand ? v_right * -1 : v_right));
		v40 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		      (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
		if (h == qk::cVR_MainHand)
		{
			ternary = G->v_right * -1.0f;
		}
		else
		{
			ternary = G->v_right;
		}
		gap = qbi::vlen (bi::carryfit (Ent (g_), v40, ternary, G->v_forward, G->v_up));
		// float off = vlen(now - vr_eq_hold) * (100 / VRMetersToUnits());
		t13 = qbi::vlen (now - G->vr_eq_hold);
		t14 = 100.0f / qc::VRMetersToUnits ();
		off = t13 * t14;
		// vr_test_tag, off, gap, turned));
		qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::s_off_the_blade_in_the, G->vr_test_tag, off, gap, turned).bits ())));
		// VR_Test_Check(off < 0.5 && gap < 0.3 && turned < 2, sprintf("pulled off the blade, the hand stays on the gib's surface where it held it (%.2f cm off, under 0.5;
		t13 = (off < 0.5f) && (gap < 0.300000012f);
		t13 = t13 && (turned < 2.0f);
		// off, gap, turned));
		bi::sprintf (qstr::pulled_off_the_blade_the_hand, off, gap, turned);
		qc::VR_Test_Check (t13, Str (QI (F (OFS_RETURN))));
		// localcmd("-graboff\n");
		bi::localcmd (qstr::graboff_nl_2);
		// VR_ET_To(40);
		qc::VR_ET_To (40.0f);
		// };
		return;
	}
	// else if(vr_et_s == 40 && t > 0.1)
	if ((G->vr_et_s == 40.0f) && (t > 0.100000001f))
	{
		// cvar_set("vr_embed_probe", "");
		bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
		// if(vr_ets_g[0] != world)
		if (G->vr_ets_g[0] != G->world.ofs ())
		{
			// if(vr_ets_g[0].vr_skewer_p != world)
			if (E (G->vr_ets_g[0])->vr_skewer_p != G->world)
			{
				// VR_Skewer_Off(vr_ets_g[0]);
				qc::VR_Skewer_Off (Ent (G->vr_ets_g[0]));
			}
			// remove(vr_ets_g[0]);
			bi::remove (Ent (G->vr_ets_g[0]));
			// vr_ets_g[0] = world;
			G->vr_ets_g[0] = G->world.ofs ();
		}
		// VR_EP_Next();
		qc::VR_EP_Next (game::self ());
	}
	// };
}

// vr_embed_prop_test.qc:318
void VR_EQ_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EQ_Step);
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// VR_EQ_Gib();
		qc::VR_EQ_Gib ();
		// };
		return;
	}
	// else if(vr_et_case == 1)
	if (G->vr_et_case == 1.0f)
	{
		// VR_EQ_Crate();
		qc::VR_EQ_Crate ();
		// };
		return;
	}
	// localcmd("vr_mock_hand_to_absolute 0\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_0_2);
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
void VR_EQ_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_EQ_Begin ();
	QCPP_DONEG ();
}
void VR_EQ_Across ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EQ_Across (game::self (), Ent (I (OFS_PARM0)));
}
void VR_EQ_Crate ()
{
	float* const qg = qcvm->globals;
	qc::VR_EQ_Crate ();
	QCPP_DONEG ();
}
void VR_EQ_Gib ()
{
	float* const qg = qcvm->globals;
	qc::VR_EQ_Gib ();
	QCPP_DONEG ();
}
void VR_EQ_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_EQ_Step ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
