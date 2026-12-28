// vr_poleembed_test.cpp -- the game code of QuakeC's vr_poleembed_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "gview/vr_poleembed_test.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int VR_PE_Finish = 4283;
constexpr int VR_PE_Begin = 4284;
constexpr int VR_PE_Next = 4285;
constexpr int VR_PE_PoleCheck = 4286;
constexpr int VR_PE_HoldStill = 4287;
constexpr int VR_PE_Grunt = 4288;
constexpr int VR_PE_PoleFrame = 4289;
constexpr int VR_PE_JitterFrame = 4290;
constexpr int VR_VS_To = 4291;
constexpr int VR_VS_Begin = 4292;
constexpr int VR_VS_Next = 4293;
constexpr int VR_VS_Frame = 4294;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm crystal_lance {59970}; // "Crystal Lance"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grableft_nl_vr_mock_button_off {59996}; // "-grableft\nvr_mock_button off grip 0\nvr_mock_hand_glide 0\n"
constexpr game::StrImm grableft_nl_vr_mock_button_off_2 {60002}; // "+grableft\nvr_mock_button off grip 1\n"
constexpr game::StrImm grableft_nl_vr_mock_button_off_3 {60004}; // "-grableft\nvr_mock_button off grip 0\n"
constexpr game::StrImm held_the_hand_put_g_cm {60006}; // "held (the hand put %g cm over the shaft)"
constexpr game::StrImm held_upright {59974}; // "held upright"
constexpr game::StrImm impulse_43_nl {59865}; // "impulse 43\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm offhandattack_nl {59965}; // "-offhandattack\n"
constexpr game::StrImm offhandattack_nl_2 {59977}; // "+offhandattack\n"
constexpr game::StrImm on {58909}; // "on"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm poleembed {59967}; // "poleembed"
constexpr game::StrImm poleembedjit {59968}; // "poleembedjit"
constexpr game::StrImm s_drawn_as_in_the_body {59992}; // "%s: drawn as in the body (jitter %.3f of %.3f)"
constexpr game::StrImm s_drawn_with_less_jitter_than {59990}; // "%s: drawn with less jitter than in the body (%.3f of %.3f..."
constexpr game::StrImm s_g_frames_jitter_in_the {59986}; // "%s: %g frames, jitter in the body %.3f, drawn %.3f, the m..."
constexpr game::StrImm s_held_in_the_main_hand {59972}; // "%s held in the main hand (a pole weapon; holds %g)"
constexpr game::StrImm s_impulse_43_flips_its_grip {59975}; // "%s: impulse 43 flips its grip"
constexpr game::StrImm s_no_lag_2f_cm {59993}; // "%s: no lag (%.2f cm)"
constexpr game::StrImm s_s_the_other_hand_round {59969}; // "%s, %s: the other hand round the drawn shaft (%.2f cm off..."
constexpr game::StrImm s_stuck_both_hands_on_it {59980}; // "%s: stuck, both hands on it (hands %g)"
constexpr game::StrImm s_the_drawn_blade_trails_its {59991}; // "%s: the drawn blade trails its wound by %.2f cm at most (..."
constexpr game::StrImm s_the_hand_moved_along_the {60008}; // "%s: the hand moved along the pole, the drawn hand stays w..."
constexpr game::StrImm s_the_hand_on_the_handle {59994}; // "%s: the hand on the handle as the blade is drawn (%.2f cm..."
constexpr game::StrImm s_the_held_blade_measured_in {59987}; // "%s: the held blade measured in the ragdoll (%g frames, he..."
constexpr game::StrImm s_the_off_hand_g_of {60005}; // "%s: the off hand %g of the way up, %g cm over the shaft, ..."
constexpr game::StrImm s_the_off_hand_stays_where {60013}; // "%s: the off hand stays where it held the shaft (%.2f cm a..."
constexpr game::StrImm s_the_off_hand_still_on {60012}; // "%s: the off hand still on it %.1f s on (hands %g)"
constexpr game::StrImm s_the_ragdoll_moves_it_jitter {59988}; // "%s: the ragdoll moves it (jitter %.3f in the body)"
constexpr game::StrImm s_the_stab_with_both_hands {60011}; // "%s: the stab with both hands sticks it in the grunt"
constexpr game::StrImm s_v_s_thrust_sticks_it {59979}; // "%s: V's thrust sticks it in the grunt"
constexpr game::StrImm s_v_s_thrust_sticks_the {59985}; // "%s: V's thrust sticks the sword in the grunt"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm smoothed {59982}; // "smoothed"
constexpr game::StrImm smoothing_off {59983}; // "smoothing off"
constexpr game::StrImm spear {59881}; // "spear"
constexpr game::StrImm spear_sliding {59999}; // "spear, sliding"
constexpr game::StrImm stuck_in_a_body {59981}; // "stuck in a body"
constexpr game::StrImm stuck_in_the_grunt {59876}; // "stuck in the grunt"
constexpr game::StrImm the_flipped_grip {59976}; // "the flipped grip"
constexpr game::StrImm the_parry_guard {59978}; // "the parry guard"
constexpr game::StrImm timed_out_case_g_state_g {59998}; // "timed out: case %g state %g/%g"
constexpr game::StrImm timed_out_case_s_state_g {59886}; // "timed out: case %s state %g"
constexpr game::StrImm tune_reset_vr_embed_ragdoll_smooth {59966}; // "tune_reset vr_embed_ragdoll_smooth_time\n"
constexpr game::StrImm tune_vr_embed_ragdoll_smooth_time {59984}; // "tune vr_embed_ragdoll_smooth_time 0\n"
constexpr game::StrImm vr_ad_test_207_nl {59971}; // "vr_ad_test 207\n"
constexpr game::StrImm vr_embed_probe {59351}; // "vr_embed_probe"
constexpr game::StrImm vr_embed_probe_reset_nl {59973}; // "vr_embed_probe reset\n"
constexpr game::StrImm vr_embed_probe_reset_nl_vr {60007}; // "vr_embed_probe reset\nvr_mock_hand_to off held %g %g\n"
constexpr game::StrImm vr_embed_ragdoll_smooth_time_on {59989}; // "vr_embed_ragdoll_smooth_time on by default (%g)"
constexpr game::StrImm vr_flat_punch_v_nl {59889}; // "vr_flat_punch v\n"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_melee_push {52651}; // "vr_melee_push"
constexpr game::StrImm vr_mock_fingers_main_0_1 {60003}; // "vr_mock_fingers main 0 1\n"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_mock_hand_to_off_by {60010}; // "vr_mock_hand_to off by %v\n"
constexpr game::StrImm vr_mock_hand_to_off_held {60001}; // "vr_mock_hand_to off held %g %g\n"
constexpr game::StrImm vr_pole_grip_fixed_0_the {60009}; // "vr_pole_grip_fixed 0: the drawn hand slides along the pol..."
constexpr game::StrImm vr_pole_grip_fixed_1_nl {59997}; // "vr_pole_grip_fixed 1\nvr_mock_hand_to_absolute 0\n"
constexpr game::StrImm vr_pole_grip_fixed_g_nl {60000}; // "vr_pole_grip_fixed %g\nvr_embed_probe reset\n"
constexpr game::StrImm vrspear {59995}; // "vrspear"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_poleembed_test.qc:34
void VR_PE_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Finish);
	bi::localcmd (qstr::offhandattack_nl);
	bi::cvar_set (qstr::vr_knockdown, Str (QI (bi::ftos (G->vr_pe_saved_kd).bits ())));
	bi::cvar_set (qstr::vr_hit_stagger, Str (QI (bi::ftos (G->vr_pe_saved_stag).bits ())));
	bi::cvar_set (qstr::vr_melee_push, Str (QI (bi::ftos (G->vr_pe_saved_push).bits ())));
	bi::localcmd (qstr::tune_reset_vr_embed_ragdoll_smooth);
	bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
}

// vr_poleembed_test.qc:46
void VR_PE_Begin (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Begin);
	int ternary;
	if (xTest == 71.0f)
	{
		ternary = qstr::poleembed.id ();
	}
	else
	{
		ternary = qstr::poleembedjit.id ();
	}
	qc::VR_Test_BeginFlags (Str (ternary), qk::VR_TEST_LOUD);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	G->vr_pe_saved_smooth = qbi::cvar_hget (G->cvarh_vr_embed_ragdoll_smooth_time);
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// (the blow's push would carry the body off the blade)
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	G->vr_et_on = xTest;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_poleembed_test.qc:62
void VR_PE_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Next);
	bi::localcmd (qstr::offhandattack_nl);
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	qc::VR_EH_NextCase (self);
}

// vr_poleembed_test.qc:70
void VR_PE_PoleCheck (Str xState)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_PoleCheck);
	float d = qbi::cvar_hget (G->cvarh_vr_embed_probe_pdist);
	float r = qbi::cvar_hget (G->cvarh_vr_embed_probe_pturn);
	float n = qbi::cvar_hget (G->cvarh_vr_embed_probe_pon);
	float f = qbi::cvar_hget (G->cvarh_vr_embed_probe_pmet);
	float t0 = (n >= qk::VR_PE_FRAMES) && (d >= 0.0f) && (d <= qk::VR_PE_DIST) && (r >= 0.0f) &&
	           (r <= qk::VR_PE_TURN) && (f >= qk::VR_PE_FINGERS);
	bi::sprintf (qstr::s_s_the_other_hand_round, G->vr_pe_name, xState, d, r, f, n);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if (qbi::cvar_hget (G->cvarh_vr_embed_probe_shots) != 0.0f)
	{
		// (flatgrip3: vr_embed_probe_shots 1 for a picture of each state, the probe's last frame)
		bi::localcmd (qstr::screenshot_nl);
	}
}

// vr_poleembed_test.qc:86
void VR_PE_HoldStill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_HoldStill);
	if (((G->vr_et_m != G->world) && (float)((int)E (G->vr_et_m)->flags & (int)qk::FL_MONSTER)) &&
	    E (G->vr_et_m)->health > 0.0f && E (G->vr_et_m)->takedamage)
	{
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// vr_poleembed_test.qc:97
void VR_PE_Grunt (float xAhead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Grunt);
	int p = G->self.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	G->vr_et_m = qc::VR_ET_Grunt (xAhead);
	bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * xAhead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
}

// vr_poleembed_test.qc:105
void VR_PE_PoleFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_PoleFrame);
	float t8;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (G->vr_et_case > 1.0f)
	{
		qc::VR_PE_Finish ();
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_s_state_g, G->vr_pe_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_PE_Next (game::self ());
		return;
	}
	qc::VR_PE_HoldStill ();
	if (G->vr_et_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		G->vr_pe_name = game::Str (G->vr_et_case == 0.0f ? qstr::spear.id () : qstr::crystal_lance.id ());
		if (G->vr_et_case == 0.0f)
		{
			float t90 = qc::VR_ADMelee_Flags (WID_SWORD);
			qc::VR_EH_Give (game::self (), qk::VR_SWORDKIND_SPEAR, t90);
		}
		else
		{
			qc::VRSetHandEmpty (Ent (p), h);
			// (the Lance in the main hand, as Dwell's own draw sets it up)
			bi::localcmd (qstr::vr_ad_test_207_nl);
		}
		G->vr_et_m = G->world;
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.800000012f))
	{
		float t0 = qc::VR_PoleHeld (game::self (), h);
		bi::sprintf (qstr::s_held_in_the_main_hand,
		             G->vr_pe_name,
		             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (qstr::held_upright);
		// (no other ammo: its grip flips)
		bi::localcmd (qstr::impulse_43_nl);
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_s == 3.0f) && (t > 0.400000006f))
	{
		t8 = (float)((int)((E (p)->weaponflags * (h != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (h == qk::cVR_OffHand))) &
		             (int)qk::QVR_WPNFLAG_REVGRIP);
		bi::sprintf (qstr::s_impulse_43_flips_its_grip, G->vr_pe_name);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (qstr::the_flipped_grip);
		bi::localcmd (qstr::impulse_43_nl);
		qc::VR_ET_To (5.0f);
		return;
	}
	if ((G->vr_et_s == 5.0f) && (t > 0.400000006f))
	{
		// (the right mouse button held: the parry guard)
		bi::localcmd (qstr::offhandattack_nl_2);
		qc::VR_ET_To (6.0f);
		return;
	}
	if ((G->vr_et_s == 6.0f) && (t > 0.5f))
	{
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_ET_To (7.0f);
		return;
	}
	if ((G->vr_et_s == 7.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (qstr::the_parry_guard);
		bi::localcmd (qstr::offhandattack_nl);
		qc::VR_PE_Grunt (G->vr_et_case == 0.0f ? qk::VR_PE_SPEAR_AHEAD : 42.0f);
		qc::VR_ET_To (8.0f);
		return;
	}
	if ((G->vr_et_s == 8.0f) && (t > 0.600000024f))
	{
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		qc::VR_ET_To (9.0f);
		return;
	}
	if ((G->vr_et_s == 9.0f) && ((w != G->world.ofs ()) || (t > 0.899999976f)))
	{
		t8 = w != G->world.ofs ();
		bi::sprintf (qstr::s_v_s_thrust_sticks_it, G->vr_pe_name);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_PE_Next (game::self ());
			return;
		}
		qc::VR_ET_To (10.0f);
		return;
	}
	if ((G->vr_et_s == 10.0f) && (t > 0.300000012f))
	{
		t8 = w != G->world.ofs () && E (w)->vr_hold_hands == 3.0f;
		bi::sprintf (qstr::s_stuck_both_hands_on_it, G->vr_pe_name, w != G->world.ofs () ? E (w)->vr_hold_hands : 0.0f);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((G->vr_et_s == 11.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (qstr::stuck_in_a_body);
		qc::VR_PE_Next (game::self ());
	}
}

// vr_poleembed_test.qc:210
void VR_PE_JitterFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_JitterFrame);
	float t0;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (G->vr_et_case > 1.0f)
	{
		qc::VR_PE_Finish ();
		return;
	}
	if (t > qk::VR_ET_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_case_s_state_g, G->vr_pe_name, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_PE_Next (game::self ());
		return;
	}
	if (G->vr_et_s < 3.0f)
	{
		qc::VR_PE_HoldStill ();
	}
	if (G->vr_et_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		G->vr_pe_name = game::Str (G->vr_et_case == 0.0f ? qstr::smoothed.id () : qstr::smoothing_off.id ());
		bi::localcmd (Str (G->vr_et_case == 0.0f ? qstr::tune_reset_vr_embed_ragdoll_smooth.id ()
		                                         : qstr::tune_vr_embed_ragdoll_smooth_time.id ()));
		// (the hand's place on the sword held, kept before it goes in: embedGripProbe)
		bi::cvar_set (qstr::vr_embed_probe, qstr::on);
		qc::VR_EH_Give (game::self (), WID_SWORD, 0.0f);
		qc::VR_PE_Grunt (42.0f);
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.400000006f) && E (G->vr_et_m)->takedamage)
	{
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && ((w != G->world.ofs ()) || (t > 0.899999976f)))
	{
		t0 = w != G->world.ofs ();
		bi::sprintf (qstr::s_v_s_thrust_sticks_the, G->vr_pe_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_PE_Next (game::self ());
			return;
		}
		G->vr_et_m.set (&qfields::health, 1.0f);
		// (a ragdoll with the sword in, the hand on it)
		qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_s == 3.0f) && ((t > qk::VR_PE_FALL) || (w == G->world.ofs ())))
	{
		float raw = qbi::cvar_hget (G->cvarh_vr_embed_probe_jraw);
		float drawn = qbi::cvar_hget (G->cvarh_vr_embed_probe_jdrawn);
		float lag = qbi::cvar_hget (G->cvarh_vr_embed_probe_jlag);
		float n = qbi::cvar_hget (G->cvarh_vr_embed_probe_jon);
		float hoff = qbi::cvar_hget (G->cvarh_vr_embed_probe_hoff);
		float most = qbi::cvar_hget (G->cvarh_vr_embed_ragdoll_smooth_max_pos);
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::s_g_frames_jitter_in_the, G->vr_test_tag, n, raw, drawn, lag, hoff).bits ())));
		t0 = n >= 20.0f;
		bi::sprintf (qstr::s_the_held_blade_measured_in, G->vr_pe_name, n, float (w != G->world.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = raw > 0.0f;
		bi::sprintf (qstr::s_the_ragdoll_moves_it_jitter, G->vr_pe_name, raw);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_et_case == 0.0f)
		{
			t0 = G->vr_pe_saved_smooth > 0.0f;
			bi::sprintf (qstr::vr_embed_ragdoll_smooth_time_on, G->vr_pe_saved_smooth);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = drawn <= (raw * qk::VR_PE_CALM);
			// drawn, raw, raw > 0 ? drawn / raw * 100 : 0, VR_PE_CALM * 100));
			bi::sprintf (qstr::s_drawn_with_less_jitter_than,
			             G->vr_pe_name,
			             drawn,
			             raw,
			             raw > 0.0f ? (drawn / raw) * 100.0f : 0.0f,
			             85.0f);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(lag >= 0 && lag <= most + 0.1, sprintf("%s: the drawn blade trails its wound by %.2f cm at most (vr_embed_ragdoll_smooth_max_pos %g)", vr_pe_name,
			t0 = lag >= 0.0f && lag <= (most + 0.100000001f);
			bi::sprintf (qstr::s_the_drawn_blade_trails_its, G->vr_pe_name, lag, most);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = qbi::fabs (drawn - raw) <= ((raw * 0.0199999996f) + 0.00100000005f);
			bi::sprintf (qstr::s_drawn_as_in_the_body, G->vr_pe_name, drawn, raw);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = (lag >= 0.0f) && (lag < 0.0500000007f);
			bi::sprintf (qstr::s_no_lag_2f_cm, G->vr_pe_name, lag);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		t0 = (hoff >= 0.0f) && (hoff <= qk::VR_PE_HANDLE);
		bi::sprintf (qstr::s_the_hand_on_the_handle, G->vr_pe_name, hoff);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PE_Next (game::self ());
	}
}

// vr_poleembed_test.qc:313
void VR_VS_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_To);
	G->vr_vs_s = xS;
	G->vr_vs_t0 = G->time;
}

// vr_poleembed_test.qc:319
void VR_VS_Begin (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Begin);
	float ternary, ternary_77501;
	qc::VR_Test_BeginFlags (qstr::vrspear, qk::VR_TEST_LOUD);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	G->vr_et_on = 75.0f;
	// (76: the fixed spear alone, a run of its own: a third case's off hand in one run never took the pole)
	if (xAsk == 76.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_et_case = ternary;
	if (xAsk == 76.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		ternary_77501 = 1.0f;
	}
	G->vr_vs_last = ternary_77501;
	qc::VR_VS_To (0.0f);
	qc::VR_ET_To (0.0f);
}

// vr_poleembed_test.qc:337
void VR_VS_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Next);
	bi::localcmd (qstr::grableft_nl_vr_mock_button_off);
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	qc::VR_VS_To (0.0f);
	qc::VR_EH_NextCase (self);
}

// vr_poleembed_test.qc:345
void VR_VS_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Frame);
	float t0;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float u = G->time - G->vr_vs_t0;
	float off = qk::cVR_OffHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	// (the sliding case second: the third case's off hand never took the pole, whichever it was)
	float fixed = G->vr_et_case != 1.0f;
	if (G->vr_et_case > G->vr_vs_last)
	{
		bi::localcmd (qstr::vr_pole_grip_fixed_1_nl);
		qc::VR_PE_Finish ();
		return;
	}
	if (((G->vr_vs_s == 0.0f) && (t > qk::VR_ET_GIVEUP)) || ((G->vr_vs_s > 0.0f) && (u > qk::VR_ET_GIVEUP)))
	{
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s, G->vr_vs_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_VS_Next (game::self ());
		return;
	}
	qc::VR_PE_HoldStill ();
	if (G->vr_vs_s == 0.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			G->vr_pe_name = game::Str (
			    G->vr_et_case == 0.0f ? qstr::crystal_lance.id ()
			                          : (fixed != 0.0f ? qstr::spear.id () : qstr::spear_sliding.id ()));
			bi::localcmd (bi::sprintf (qstr::vr_pole_grip_fixed_g_nl, fixed));
			qc::VRSetHandEmpty (Ent (p), off);
			G->vr_eh_flags = G->vr_et_case == 0.0f ? 0.0f : qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
			G->vr_eh_givecmd = game::Str (G->vr_et_case == 0.0f ? qstr::vr_ad_test_207_nl.id () : qstr::empty.id ());
			G->vr_vs_spot = G->vr_et_case == 0.0f ? 0.600000024f : 0.550000012f;
			// (the hand's point that far over the shaft: its fist touches it, as grabbing anywhere needs)
			G->vr_vs_cm = G->vr_et_case == 0.0f ? 1.0f : 2.0f;
		}
		if (G->vr_et_s == 3.0f)
		{
			// (aimed, the hand back at the stab's start: the off hand's turn)
			qc::VR_VS_To (1.0f);
			return;
		}
		qc::VR_EH_Blow (G->vr_et_case == 0.0f ? WID_LIGHTNING : WID_SWORD, 6.0f, 0.0f, 0.0f, t);
		return;
	}
	if ((G->vr_vs_s == 1.0f) && (u > 0.300000012f))
	{
		if (!qc::VR_PoleHeld (game::self (), qk::cVR_MainHand) || (G->vr_vs_cm == (G->vr_et_case == 0.0f ? 1.0f : 2.0f)))
		{
			t0 = qc::VR_PoleHeld (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::s_held_in_the_main_hand, G->vr_pe_name, E (p)->weapon + (E (p)->weapon2 * 0.0f));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_held, G->vr_vs_spot, G->vr_vs_cm));
		qc::VR_VS_To (2.0f);
		return;
	}
	if ((G->vr_vs_s == 2.0f) && (u > 0.100000001f))
	{
		// (again: from where it got to)
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_held, G->vr_vs_spot, G->vr_vs_cm));
		qc::VR_VS_To (3.0f);
		return;
	}
	if ((G->vr_vs_s == 3.0f) && (u > 0.100000001f))
	{
		bi::localcmd (qstr::grableft_nl_vr_mock_button_off_2);
		if (G->vr_et_case > 0.0f)
		{
			// (the main hand's grip closed: it holds, it doesn't slide)
			bi::localcmd (qstr::vr_mock_fingers_main_0_1);
		}
		qc::VR_VS_To (4.0f);
		return;
	}
	if (G->vr_vs_s == 4.0f && bi::weaponanygrip (Ent (p), off) == 0.0f && (u > 0.600000024f) && (G->vr_vs_cm > -2.0f))
	{
		G->vr_vs_cm = G->vr_vs_cm - 1.0f;
		bi::localcmd (qstr::grableft_nl_vr_mock_button_off_3);
		qc::VR_VS_To (1.0f);
		return;
	}
	if ((G->vr_vs_s == 4.0f) && (((bi::weaponanygrip (Ent (p), off) != 0.0f) && (u > 0.300000012f)) || (u > 1.5f)))
	{
		t0 = bi::weaponanygrip (Ent (p), off) != 0.0f;
		bi::sprintf (qstr::s_the_off_hand_g_of, G->vr_pe_name, G->vr_vs_spot, G->vr_vs_cm);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (bi::weaponanygrip (Ent (p), off) == 0.0f)
		{
			qc::VR_VS_Next (game::self ());
			return;
		}
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_VS_To (5.0f);
		return;
	}
	if ((G->vr_vs_s == 5.0f) && (u > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (Str (QI (bi::sprintf (qstr::held_the_hand_put_g_cm, G->vr_vs_cm).bits ())));
		bi::localcmd (bi::sprintf (qstr::vr_embed_probe_reset_nl_vr, G->vr_vs_spot + qk::VR_VS_SLIDE, G->vr_vs_cm));
		qc::VR_VS_To (6.0f);
		return;
	}
	if ((G->vr_vs_s == 6.0f) && (u > 0.400000006f))
	{
		float slid = qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide);
		if (fixed != 0.0f)
		{
			float t3 = slid <= qk::VR_VS_STILL;
			t0 = ((slid >= 0.0f) && t3) && bi::weaponanygrip (Ent (p), off) != 0.0f;
			bi::weaponanygrip (Ent (p), off);
			bi::sprintf (qstr::s_the_hand_moved_along_the, G->vr_pe_name, slid, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = slid >= qk::VR_VS_SLID && bi::weaponanygrip (Ent (p), off) != 0.0f;
			bi::sprintf (qstr::vr_pole_grip_fixed_0_the, slid, bi::weaponanygrip (Ent (p), off));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// (back where it took hold)
		}
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_held, G->vr_vs_spot, G->vr_vs_cm));
		qc::VR_VS_To (7.0f);
		return;
	}
	if ((G->vr_vs_s == 7.0f) && (u > 0.400000006f))
	{
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_VS_To (8.0f);
		return;
	}
	if ((G->vr_vs_s == 8.0f) && (u > 0.200000003f))
	{
		G->vr_vs_along = qbi::cvar_hget (G->cvarh_vr_embed_probe_palong);
		// (its state 3: the main hand's stab glide)
		qc::VR_EH_Blow (G->vr_et_case == 0.0f ? WID_LIGHTNING : WID_SWORD, 6.0f, 0.0f, 0.0f, t);
		// (the off hand with it, as glided)
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_by, G->vr_eh_end - G->vr_eh_start));
		qc::VR_VS_To (9.0f);
		return;
	}
	if ((G->vr_vs_s == 9.0f) && (w != G->world.ofs () || u > (G->vr_eh_for + 0.400000006f)))
	{
		t0 = w != G->world.ofs ();
		bi::sprintf (qstr::s_the_stab_with_both_hands, G->vr_pe_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_VS_Next (game::self ());
			return;
		}
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_VS_To (10.0f);
		return;
	}
	if ((G->vr_vs_s == 10.0f) && (u > 0.100000001f))
	{
		t0 = E (w)->vr_hold_hands == 3.0f;
		bi::sprintf (qstr::s_stuck_both_hands_on_it, G->vr_pe_name, E (w)->vr_hold_hands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		qc::VR_VS_To (11.0f);
		return;
	}
	if ((G->vr_vs_s == 11.0f) && (u > qk::VR_PE_MEASURE))
	{
		float at = qbi::cvar_hget (G->cvarh_vr_embed_probe_palong);
		// VR_Test_Check(w != world && w.vr_hold_hands == 3, sprintf("%s: the off hand still on it %.1f s on (hands %g)", vr_pe_name, VR_PE_MEASURE + 0.1, w != world ? w.v
		t0 = w != G->world.ofs () && E (w)->vr_hold_hands == 3.0f;
		bi::sprintf (qstr::s_the_off_hand_still_on,
		             G->vr_pe_name,
		             0.600000024f,
		             w != G->world.ofs () ? E (w)->vr_hold_hands : 0.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PE_PoleCheck (qstr::stuck_in_the_grunt);
		t0 = qbi::fabs (at - G->vr_vs_along) <= qk::VR_VS_KEEP &&
		     qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide) <= qk::VR_VS_STILL;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide);
		bi::sprintf (qstr::s_the_off_hand_stays_where, G->vr_pe_name, at, G->vr_vs_along, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_VS_Next (game::self ());
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
