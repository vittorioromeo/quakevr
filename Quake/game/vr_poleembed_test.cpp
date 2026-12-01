// vr_poleembed_test.cpp -- the game code of QuakeC's vr_poleembed_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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
	// localcmd("-offhandattack\n");
	bi::localcmd (qstr::offhandattack_nl);
	// cvar_set("vr_knockdown", ftos(vr_pe_saved_kd));
	bi::cvar_set (qstr::vr_knockdown, Str (QI (bi::ftos (G->vr_pe_saved_kd).bits ())));
	// cvar_set("vr_hit_stagger", ftos(vr_pe_saved_stag));
	bi::cvar_set (qstr::vr_hit_stagger, Str (QI (bi::ftos (G->vr_pe_saved_stag).bits ())));
	// cvar_set("vr_melee_push", ftos(vr_pe_saved_push));
	bi::cvar_set (qstr::vr_melee_push, Str (QI (bi::ftos (G->vr_pe_saved_push).bits ())));
	// localcmd("tune_reset vr_embed_ragdoll_smooth_time\n");
	bi::localcmd (qstr::tune_reset_vr_embed_ragdoll_smooth);
	// cvar_set("vr_embed_probe", "");
	bi::cvar_set (qstr::vr_embed_probe, qstr::empty);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
}

// vr_poleembed_test.qc:46
void VR_PE_Begin (float xTest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Begin);
	int ternary;
	// VR_Test_BeginFlags(xTest == 71 ? "poleembed" : "poleembedjit", VR_TEST_LOUD);
	if (xTest == 71.0f)
	{
		ternary = qstr::poleembed.id ();
	}
	else
	{
		ternary = qstr::poleembedjit.id ();
	}
	qc::VR_Test_BeginFlags (Str (ternary), G->TRUE_);
	// vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	// vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	// vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	// vr_pe_saved_smooth = cvar_hget(cvarh_vr_embed_ragdoll_smooth_time);
	G->vr_pe_saved_smooth = qbi::cvar_hget (G->cvarh_vr_embed_ragdoll_smooth_time);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0");
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// cvar_set("vr_melee_push", "0"); // (the blow's push would carry the body off the blade)
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_et_on = xTest;
	G->vr_et_on = xTest;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_poleembed_test.qc:62
void VR_PE_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Next);
	// localcmd("-offhandattack\n");
	bi::localcmd (qstr::offhandattack_nl);
	// VRSetHandEmpty(self, cVR_OffHand);
	qc::VRSetHandEmpty (self, G->cVR_OffHand);
	// VR_EH_NextCase();
	qc::VR_EH_NextCase (self);
	// };
}

// vr_poleembed_test.qc:70
void VR_PE_PoleCheck (Str xState)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_PoleCheck);
	float d, r, n, f, t0;
	// float d = cvar_hget(cvarh_vr_embed_probe_pdist);
	d = qbi::cvar_hget (G->cvarh_vr_embed_probe_pdist);
	// float r = cvar_hget(cvarh_vr_embed_probe_pturn);
	r = qbi::cvar_hget (G->cvarh_vr_embed_probe_pturn);
	// float n = cvar_hget(cvarh_vr_embed_probe_pon);
	n = qbi::cvar_hget (G->cvarh_vr_embed_probe_pon);
	// float f = cvar_hget(cvarh_vr_embed_probe_pmet);
	f = qbi::cvar_hget (G->cvarh_vr_embed_probe_pmet);
	// VR_Test_Check(n >= VR_PE_FRAMES && d >= 0 && d <= VR_PE_DIST && r >= 0 && r <= VR_PE_TURN && f >= VR_PE_FINGERS,
	t0 = (n >= G->MOVETYPE_BOUNCE_) && (d >= 0.0f);
	t0 = t0 && (d <= G->TRUE_);
	t0 = t0 && (r >= 0.0f);
	t0 = t0 && (r <= G->AID_LAVA_NAILS_);
	t0 = t0 && (f >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// vr_pe_name, xState, d, r, f, n));
	bi::sprintf (qstr::s_s_the_other_hand_round, G->vr_pe_name, xState, d, r, f, n);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(cvar_hget(cvarh_vr_embed_probe_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_embed_probe_shots) != 0.0f;
	if (QI (t0))
	{
		// localcmd("screenshot\n"); // (flatgrip3: vr_embed_probe_shots 1 for a picture of each state, the probe's last frame)
		bi::localcmd (qstr::screenshot_nl);
	}
	// };
}

// vr_poleembed_test.qc:86
void VR_PE_HoldStill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_HoldStill);
	float t1 = F (85358); // (read before written on a path: the VM's slot)
	float t0;
	// if(vr_et_m != world && (vr_et_m.flags & FL_MONSTER) && vr_et_m.health > 0 && vr_et_m.takedamage)
	t0 = G->vr_et_m != G->world;
	if (QI (t0))
	{
		t1 = (float)((int)E (G->vr_et_m)->flags & (int)G->FL_MONSTER_);
	}
	t0 = (t0 && t1) && E (G->vr_et_m)->health > 0.0f;
	if (t0 && E (G->vr_et_m)->takedamage)
	{
		// vr_et_m.nextthink = time + 0.5;
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// vr_poleembed_test.qc:97
void VR_PE_Grunt (float xAhead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_Grunt);
	int p;
	// entity p = self;
	p = G->self.ofs ();
	// makevectors('0 1 0' * p.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	// vr_et_m = VR_ET_Grunt(xAhead);
	G->vr_et_m = qc::VR_ET_Grunt (xAhead);
	// setorigin(vr_et_m, p.origin + v_forward * xAhead - '0 0 1');
	bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * xAhead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
	// };
}

// vr_poleembed_test.qc:105
void VR_PE_PoleFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_PoleFrame);
	float t, h, ternary_77504, ternary_77505, t0, t8, t9;
	int p, w, ternary;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// if(vr_et_case > 1)
	if (G->vr_et_case > 1.0f)
	{
		// VR_PE_Finish();
		qc::VR_PE_Finish ();
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %s state %g", vr_pe_name, vr_et_s));
		bi::sprintf (qstr::timed_out_case_s_state_g, G->vr_pe_name, G->vr_et_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_PE_Next();
		qc::VR_PE_Next (game::self ());
		// return;
		return;
	}
	// VR_PE_HoldStill();
	qc::VR_PE_HoldStill ();
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// vr_pe_name = vr_et_case == 0 ? "spear" : "Crystal Lance";
		if (G->vr_et_case == 0.0f)
		{
			ternary = qstr::spear.id ();
		}
		else
		{
			ternary = qstr::crystal_lance.id ();
		}
		G->vr_pe_name = game::Str (ternary);
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_EH_Give(WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_SPEAR));
			F (OFS_RETURN) = qc::VR_ADMelee_Flags (G->IID_HORN_OF_CONJURING_);
			qc::VR_EH_Give (game::self (), 13.0f, F (OFS_RETURN));
			// else
			// VRSetHandEmpty(p, h);
		}
		else
		{
			qc::VRSetHandEmpty (Ent (p), h);
			// localcmd("vr_ad_test 207\n"); // (the Lance in the main hand, as Dwell's own draw sets it up)
			bi::localcmd (qstr::vr_ad_test_207_nl);
			// vr_et_m = world;
		}
		G->vr_et_m = G->world;
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.8)
	if ((G->vr_et_s == 1.0f) && (t > 0.800000012f))
	{
		// VR_Test_Check(VR_PoleHeld(h), sprintf("%s held in the main hand (a pole weapon; holds %g)", vr_pe_name, VRGetEntWeapon(p, h)));
		t0 = qc::VR_PoleHeld (game::self (), h);
		bi::sprintf (qstr::s_held_in_the_main_hand,
		             G->vr_pe_name,
		             (E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand)));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 2.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("held upright");
		qc::VR_PE_PoleCheck (qstr::held_upright);
		// localcmd("impulse 43\n"); // (no other ammo: its grip flips)
		bi::localcmd (qstr::impulse_43_nl);
		// VR_ET_To(3);
		qc::VR_ET_To (3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && t > 0.4)
	if ((G->vr_et_s == 3.0f) && (t > 0.400000006f))
	{
		// VR_Test_Check(VRGetEntWeaponFlags(p, h) & QVR_WPNFLAG_REVGRIP, sprintf("%s: impulse 43 flips its grip", vr_pe_name));
		t8 = (float)((int)((E (p)->weaponflags * (h != G->cVR_OffHand)) + (E (p)->weaponflags2 * (h == G->cVR_OffHand))) &
		             (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		bi::sprintf (qstr::s_impulse_43_flips_its_grip, G->vr_pe_name);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_ET_To(4);
		qc::VR_ET_To (4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 4.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("the flipped grip");
		qc::VR_PE_PoleCheck (qstr::the_flipped_grip);
		// localcmd("impulse 43\n");
		bi::localcmd (qstr::impulse_43_nl);
		// VR_ET_To(5);
		qc::VR_ET_To (5.0f);
		// };
		return;
	}
	// else if(vr_et_s == 5 && t > 0.4)
	if ((G->vr_et_s == 5.0f) && (t > 0.400000006f))
	{
		// localcmd("+offhandattack\n"); // (the right mouse button held: the parry guard)
		bi::localcmd (qstr::offhandattack_nl_2);
		// VR_ET_To(6);
		qc::VR_ET_To (6.0f);
		// };
		return;
	}
	// else if(vr_et_s == 6 && t > 0.5)
	if ((G->vr_et_s == 6.0f) && (t > 0.5f))
	{
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_ET_To(7);
		qc::VR_ET_To (7.0f);
		// };
		return;
	}
	// else if(vr_et_s == 7 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 7.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("the parry guard");
		qc::VR_PE_PoleCheck (qstr::the_parry_guard);
		// localcmd("-offhandattack\n");
		bi::localcmd (qstr::offhandattack_nl);
		// VR_PE_Grunt(vr_et_case == 0 ? VR_PE_SPEAR_AHEAD : 42);
		if (G->vr_et_case == 0.0f)
		{
			ternary_77504 = G->FL_MONSTER_;
		}
		else
		{
			ternary_77504 = 42.0f;
		}
		qc::VR_PE_Grunt (ternary_77504);
		// VR_ET_To(8);
		qc::VR_ET_To (8.0f);
		// };
		return;
	}
	// else if(vr_et_s == 8 && t > 0.6)
	t9 = t > 0.600000024f;
	if ((G->vr_et_s == 8.0f) && t9)
	{
		// localcmd("vr_flat_punch v\n");
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		// VR_ET_To(9);
		qc::VR_ET_To (9.0f);
		// };
		return;
	}
	// else if(vr_et_s == 9 && (w != world || t > 0.9))
	t8 = G->vr_et_s == 9.0f;
	if (QI (t8))
	{
		t9 = (w != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t8 && t9)
	{
		// VR_Test_Check(w != world, sprintf("%s: V's thrust sticks it in the grunt", vr_pe_name));
		t8 = w != G->world.ofs ();
		bi::sprintf (qstr::s_v_s_thrust_sticks_it, G->vr_pe_name);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_PE_Next();
			qc::VR_PE_Next (game::self ());
			// return;
			return;
		}
		// VR_ET_To(10);
		qc::VR_ET_To (10.0f);
		// };
		return;
	}
	// else if(vr_et_s == 10 && t > 0.3)
	t9 = t > 0.300000012f;
	if ((G->vr_et_s == 10.0f) && t9)
	{
		// VR_Test_Check(w != world && w.vr_hold_hands == 3, sprintf("%s: stuck, both hands on it (hands %g)", vr_pe_name, w != world ? w.vr_hold_hands : 0));
		t8 = w != G->world.ofs () && E (w)->vr_hold_hands == 3.0f;
		if (w != G->world.ofs ())
		{
			ternary_77505 = E (w)->vr_hold_hands;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		bi::sprintf (qstr::s_stuck_both_hands_on_it, G->vr_pe_name, ternary_77505);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11 && t > VR_PE_MEASURE)
	if ((G->vr_et_s == 11.0f) && (t > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck("stuck in a body");
		qc::VR_PE_PoleCheck (qstr::stuck_in_a_body);
		// VR_PE_Next();
		qc::VR_PE_Next (game::self ());
	}
	// };
}

// vr_poleembed_test.qc:210
void VR_PE_JitterFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PE_JitterFrame);
	float t, raw, drawn, lag, n, hoff, most, ternary_77510, t0, t1;
	int p, w, ternary, ternary_77503;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// if(vr_et_case > 1)
	if (G->vr_et_case > 1.0f)
	{
		// VR_PE_Finish();
		qc::VR_PE_Finish ();
		// return;
		return;
	}
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %s state %g", vr_pe_name, vr_et_s));
		bi::sprintf (qstr::timed_out_case_s_state_g, G->vr_pe_name, G->vr_et_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_PE_Next();
		qc::VR_PE_Next (game::self ());
		// return;
		return;
	}
	// if(vr_et_s < 3)
	if (G->vr_et_s < 3.0f)
	{
		// VR_PE_HoldStill();
		qc::VR_PE_HoldStill ();
	}
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// vr_pe_name = vr_et_case == 0 ? "smoothed" : "smoothing off";
		if (G->vr_et_case == 0.0f)
		{
			ternary = qstr::smoothed.id ();
		}
		else
		{
			ternary = qstr::smoothing_off.id ();
		}
		G->vr_pe_name = game::Str (ternary);
		// localcmd(vr_et_case == 0 ? "tune_reset vr_embed_ragdoll_smooth_time\n" : "tune vr_embed_ragdoll_smooth_time 0\n");
		if (G->vr_et_case == 0.0f)
		{
			ternary_77503 = qstr::tune_reset_vr_embed_ragdoll_smooth.id ();
		}
		else
		{
			ternary_77503 = qstr::tune_vr_embed_ragdoll_smooth_time.id ();
		}
		bi::localcmd (Str (ternary_77503));
		// cvar_set("vr_embed_probe", "on"); // (the hand's place on the sword held, kept before it goes in: embedGripProbe)
		bi::cvar_set (qstr::vr_embed_probe, qstr::on);
		// VR_EH_Give(WID_SWORD, 0);
		qc::VR_EH_Give (game::self (), 13.0f, 0.0f);
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt (42.0f);
		// VR_ET_To(1);
		qc::VR_ET_To (1.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.4 && vr_et_m.takedamage)
	t0 = (G->vr_et_s == 1.0f) && (t > 0.400000006f);
	t1 = E (G->vr_et_m)->takedamage;
	if (t0 && t1)
	{
		// localcmd("vr_flat_punch v\n");
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && (w != world || t > 0.9))
	t0 = G->vr_et_s == 2.0f;
	if (QI (t0))
	{
		t1 = (w != G->world.ofs ()) || (t > 0.899999976f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(w != world, sprintf("%s: V's thrust sticks the sword in the grunt", vr_pe_name));
		t0 = w != G->world.ofs ();
		bi::sprintf (qstr::s_v_s_thrust_sticks_the, G->vr_pe_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_PE_Next();
			qc::VR_PE_Next (game::self ());
			// return;
			return;
		}
		// vr_et_m.health = 1;
		G->vr_et_m.set (&qfields::health, 1.0f);
		// T_Damage(vr_et_m, p, p, 2); // (a ragdoll with the sword in, the hand on it)
		qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_ET_To(3);
		qc::VR_ET_To (3.0f);
		// };
		return;
	}
	// else if(vr_et_s == 3 && (t > VR_PE_FALL || w == world))
	t0 = G->vr_et_s == 3.0f;
	if (QI (t0))
	{
		t1 = (t > G->TRUE_) || (w == G->world.ofs ());
	}
	if (t0 && t1)
	{
		// float raw = cvar_hget(cvarh_vr_embed_probe_jraw);
		raw = qbi::cvar_hget (G->cvarh_vr_embed_probe_jraw);
		// float drawn = cvar_hget(cvarh_vr_embed_probe_jdrawn);
		drawn = qbi::cvar_hget (G->cvarh_vr_embed_probe_jdrawn);
		// float lag = cvar_hget(cvarh_vr_embed_probe_jlag);
		lag = qbi::cvar_hget (G->cvarh_vr_embed_probe_jlag);
		// float n = cvar_hget(cvarh_vr_embed_probe_jon);
		n = qbi::cvar_hget (G->cvarh_vr_embed_probe_jon);
		// float hoff = cvar_hget(cvarh_vr_embed_probe_hoff);
		hoff = qbi::cvar_hget (G->cvarh_vr_embed_probe_hoff);
		// float most = cvar_hget(cvarh_vr_embed_ragdoll_smooth_max_pos);
		most = qbi::cvar_hget (G->cvarh_vr_embed_ragdoll_smooth_max_pos);
		// vr_test_tag, n, raw, drawn, lag, hoff));
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::s_g_frames_jitter_in_the, G->vr_test_tag, n, raw, drawn, lag, hoff).bits ())));
		// VR_Test_Check(n >= 20, sprintf("%s: the held blade measured in the ragdoll (%g frames, held %g)", vr_pe_name, n, w != world));
		t0 = n >= 20.0f;
		bi::sprintf (qstr::s_the_held_blade_measured_in, G->vr_pe_name, n, float (w != G->world.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(raw > 0, sprintf("%s: the ragdoll moves it (jitter %.3f in the body)", vr_pe_name, raw));
		t0 = raw > 0.0f;
		bi::sprintf (qstr::s_the_ragdoll_moves_it_jitter, G->vr_pe_name, raw);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_et_case == 0)
		if (G->vr_et_case == 0.0f)
		{
			// VR_Test_Check(vr_pe_saved_smooth > 0, sprintf("vr_embed_ragdoll_smooth_time on by default (%g)", vr_pe_saved_smooth));
			t0 = G->vr_pe_saved_smooth > 0.0f;
			bi::sprintf (qstr::vr_embed_ragdoll_smooth_time_on, G->vr_pe_saved_smooth);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(drawn <= raw * VR_PE_CALM, sprintf("%s: drawn with less jitter than in the body (%.3f of %.3f: %.0f%%, at most %.0f%%)", vr_pe_name,
			t0 = drawn <= (raw * G->VR_SKEWER_HILT_);
			// drawn, raw, raw > 0 ? drawn / raw * 100 : 0, VR_PE_CALM * 100));
			t1 = raw > 0.0f;
			if (QI (t1))
			{
				t1 = drawn / raw;
				ternary_77510 = t1 * 100.0f;
			}
			else
			{
				ternary_77510 = 0.0f;
			}
			bi::sprintf (qstr::s_drawn_with_less_jitter_than, G->vr_pe_name, drawn, raw, ternary_77510, 85.0f);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(lag >= 0 && lag <= most + 0.1, sprintf("%s: the drawn blade trails its wound by %.2f cm at most (vr_embed_ragdoll_smooth_max_pos %g)", vr_pe_name,
			t0 = lag >= 0.0f && lag <= (most + 0.100000001f);
			bi::sprintf (qstr::s_the_drawn_blade_trails_its, G->vr_pe_name, lag, most);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(fabs(drawn - raw) <= raw * 0.02 + 0.001, sprintf("%s: drawn as in the body (jitter %.3f of %.3f)", vr_pe_name, drawn, raw));
		}
		else
		{
			t0 = qbi::fabs (drawn - raw) <= ((raw * 0.0199999996f) + 0.00100000005f);
			bi::sprintf (qstr::s_drawn_as_in_the_body, G->vr_pe_name, drawn, raw);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(lag >= 0 && lag < 0.05, sprintf("%s: no lag (%.2f cm)", vr_pe_name, lag));
			t0 = (lag >= 0.0f) && (lag < 0.0500000007f);
			bi::sprintf (qstr::s_no_lag_2f_cm, G->vr_pe_name, lag);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(hoff >= 0 && hoff <= VR_PE_HANDLE, sprintf("%s: the hand on the handle as the blade is drawn (%.2f cm off it)", vr_pe_name, hoff));
		}
		t0 = (hoff >= 0.0f) && (hoff <= G->cVR_Forcegrab_AfterFoe);
		bi::sprintf (qstr::s_the_hand_on_the_handle, G->vr_pe_name, hoff);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_PE_Next();
		qc::VR_PE_Next (game::self ());
	}
	// };
}

// vr_poleembed_test.qc:313
void VR_VS_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_To);
	// vr_vs_s = xS;
	G->vr_vs_s = xS;
	// vr_vs_t0 = time;
	G->vr_vs_t0 = G->time;
	// };
}

// vr_poleembed_test.qc:319
void VR_VS_Begin (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Begin);
	float ternary, ternary_77501;
	// VR_Test_BeginFlags("vrspear", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::vrspear, G->TRUE_);
	// vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	// vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	// vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0");
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// cvar_set("vr_melee_push", "0");
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	// localcmd("vr_mock_hand_to_absolute 1\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_et_on = 75;
	G->vr_et_on = 75.0f;
	// vr_et_case = xAsk == 76 ? 2 : 0; // (76: the fixed spear alone, a run of its own: a third case's off hand in one run never took the pole)
	if (xAsk == 76.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_et_case = ternary;
	// vr_vs_last = xAsk == 76 ? 2 : 1;
	if (xAsk == 76.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		ternary_77501 = 1.0f;
	}
	G->vr_vs_last = ternary_77501;
	// VR_VS_To(0);
	qc::VR_VS_To (0.0f);
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_poleembed_test.qc:337
void VR_VS_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Next);
	// localcmd("-grableft\nvr_mock_button off grip 0\nvr_mock_hand_glide 0\n");
	bi::localcmd (qstr::grableft_nl_vr_mock_button_off);
	// VRSetHandEmpty(self, cVR_OffHand);
	qc::VRSetHandEmpty (self, G->cVR_OffHand);
	// VR_VS_To(0);
	qc::VR_VS_To (0.0f);
	// VR_EH_NextCase();
	qc::VR_EH_NextCase (self);
	// };
}

// vr_poleembed_test.qc:345
void VR_VS_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_VS_Frame);
	float t4 = F (85369); // (read before written on a path: the VM's slot)
	float t, u, off, fixed, ternary_77507, ternary_77509, ternary_77510, ternary_77511, ternary_77512, slid,
	    ternary_77514, at, ternary_77516, t0, t1, t3;
	int p, w, ternary, ternary_77506, ternary_77508;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float u = time - vr_vs_t0;
	u = G->time - G->vr_vs_t0;
	// float off = cVR_OffHand;
	off = 0.0f;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// float fixed = vr_et_case != 1; // (the sliding case second: the third case's off hand never took the pole, whichever it was)
	fixed = G->vr_et_case != 1.0f;
	// if(vr_et_case > vr_vs_last)
	if (G->vr_et_case > G->vr_vs_last)
	{
		// localcmd("vr_pole_grip_fixed 1\nvr_mock_hand_to_absolute 0\n");
		bi::localcmd (qstr::vr_pole_grip_fixed_1_nl);
		// VR_PE_Finish();
		qc::VR_PE_Finish ();
		// return;
		return;
	}
	// if((vr_vs_s == 0 && t > VR_ET_GIVEUP) || (vr_vs_s > 0 && u > VR_ET_GIVEUP))
	t1 = t > G->MOVETYPE_BOUNCE_;
	t0 = (G->vr_vs_s == 0.0f) && t1;
	if (!QI (t0))
	{
		t1 = (G->vr_vs_s > 0.0f) && (u > G->MOVETYPE_BOUNCE_);
	}
	if (t0 || t1)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g/%g", vr_et_case, vr_et_s, vr_vs_s));
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s, G->vr_vs_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_VS_Next();
		qc::VR_VS_Next (game::self ());
		// return;
		return;
	}
	// VR_PE_HoldStill();
	qc::VR_PE_HoldStill ();
	// if(vr_vs_s == 0)
	if (G->vr_vs_s == 0.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// vr_pe_name = vr_et_case == 0 ? "Crystal Lance" : (fixed ? "spear" : "spear, sliding");
			if (G->vr_et_case == 0.0f)
			{
				ternary = qstr::crystal_lance.id ();
			}
			else
			{
				if (fixed != 0.0f)
				{
					ternary_77506 = qstr::spear.id ();
				}
				else
				{
					ternary_77506 = qstr::spear_sliding.id ();
				}
				ternary = ternary_77506;
			}
			G->vr_pe_name = game::Str (ternary);
			// localcmd(sprintf("vr_pole_grip_fixed %g\nvr_embed_probe reset\n", fixed));
			bi::localcmd (bi::sprintf (qstr::vr_pole_grip_fixed_g_nl, fixed));
			// VRSetHandEmpty(p, off);
			qc::VRSetHandEmpty (Ent (p), off);
			// vr_eh_flags = vr_et_case == 0 ? 0 : VR_ADMelee_Flags(VR_SWORDKIND_SPEAR);
			if (G->vr_et_case == 0.0f)
			{
				ternary_77507 = 0.0f;
			}
			else
			{
				ternary_77507 = qc::VR_ADMelee_Flags (G->IID_HORN_OF_CONJURING_);
			}
			G->vr_eh_flags = ternary_77507;
			// vr_eh_givecmd = vr_et_case == 0 ? "vr_ad_test 207\n" : "";
			if (G->vr_et_case == 0.0f)
			{
				ternary_77508 = qstr::vr_ad_test_207_nl.id ();
			}
			else
			{
				ternary_77508 = qstr::empty.id ();
			}
			G->vr_eh_givecmd = game::Str (ternary_77508);
			// vr_vs_spot = vr_et_case == 0 ? 0.6 : 0.55;
			if (G->vr_et_case == 0.0f)
			{
				ternary_77509 = 0.600000024f;
			}
			else
			{
				ternary_77509 = 0.550000012f;
			}
			G->vr_vs_spot = ternary_77509;
			// vr_vs_cm = vr_et_case == 0 ? 1 : 2; // (the hand's point that far over the shaft: its fist touches it, as grabbing anywhere needs)
			if (G->vr_et_case == 0.0f)
			{
				ternary_77510 = 1.0f;
			}
			else
			{
				ternary_77510 = 2.0f;
			}
			G->vr_vs_cm = ternary_77510;
		}
		// if(vr_et_s == 3)
		if (G->vr_et_s == 3.0f)
		{
			// VR_VS_To(1); // (aimed, the hand back at the stab's start: the off hand's turn)
			qc::VR_VS_To (1.0f);
			// return;
			return;
		}
		// VR_EH_Blow(vr_et_case == 0 ? WID_LIGHTNING : WID_SWORD, 6, 0, FALSE, t);
		if (G->vr_et_case == 0.0f)
		{
			ternary_77511 = 11.0f;
		}
		else
		{
			ternary_77511 = 13.0f;
		}
		qc::VR_EH_Blow (ternary_77511, 6.0f, 0.0f, G->cVR_OffHand, t);
		// return;
		return;
	}
	// if(vr_vs_s == 1 && u > 0.3)
	t1 = u > 0.300000012f;
	if ((G->vr_vs_s == 1.0f) && t1)
	{
		// if(!VR_PoleHeld(cVR_MainHand) || vr_vs_cm == (vr_et_case == 0 ? 1 : 2))
		t0 = !qc::VR_PoleHeld (game::self (), G->TRUE_);
		if (!QI (t0))
		{
			if (G->vr_et_case == 0.0f)
			{
				ternary_77512 = 1.0f;
			}
			else
			{
				ternary_77512 = 2.0f;
			}
			t1 = G->vr_vs_cm == ternary_77512;
		}
		if (t0 || t1)
		{
			// VR_Test_Check(VR_PoleHeld(cVR_MainHand), sprintf("%s held in the main hand (a pole weapon; holds %g)", vr_pe_name, VRGetEntWeapon(p, cVR_MainHand)));
			t0 = qc::VR_PoleHeld (game::self (), G->TRUE_);
			t1 = E (p)->weapon;
			bi::sprintf (qstr::s_held_in_the_main_hand, G->vr_pe_name, t1 + (E (p)->weapon2 * 0.0f));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// localcmd(sprintf("vr_mock_hand_to off held %g %g\n", vr_vs_spot, vr_vs_cm));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_held, G->vr_vs_spot, G->vr_vs_cm));
		// VR_VS_To(2);
		qc::VR_VS_To (2.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 2 && u > 0.1)
	if ((G->vr_vs_s == 2.0f) && (u > 0.100000001f))
	{
		// localcmd(sprintf("vr_mock_hand_to off held %g %g\n", vr_vs_spot, vr_vs_cm)); // (again: from where it got to)
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_held, G->vr_vs_spot, G->vr_vs_cm));
		// VR_VS_To(3);
		qc::VR_VS_To (3.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 3 && u > 0.1)
	t3 = u > 0.100000001f;
	if ((G->vr_vs_s == 3.0f) && t3)
	{
		// localcmd("+grableft\nvr_mock_button off grip 1\n");
		bi::localcmd (qstr::grableft_nl_vr_mock_button_off_2);
		// if(vr_et_case > 0)
		if (G->vr_et_case > 0.0f)
		{
			// localcmd("vr_mock_fingers main 0 1\n"); // (the main hand's grip closed: it holds, it doesn't slide)
			bi::localcmd (qstr::vr_mock_fingers_main_0_1);
		}
		// VR_VS_To(4);
		qc::VR_VS_To (4.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 4 && weaponanygrip(p, off) == 0 && u > 0.6 && vr_vs_cm > -2)
	t0 = G->vr_vs_s == 4.0f && bi::weaponanygrip (Ent (p), off) == 0.0f;
	t0 = t0 && (u > 0.600000024f);
	t3 = G->vr_vs_cm > -2.0f;
	if (t0 && t3)
	{
		// vr_vs_cm = vr_vs_cm - 1;
		G->vr_vs_cm = G->vr_vs_cm - 1.0f;
		// localcmd("-grableft\nvr_mock_button off grip 0\n");
		bi::localcmd (qstr::grableft_nl_vr_mock_button_off_3);
		// VR_VS_To(1);
		qc::VR_VS_To (1.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 4 && ((weaponanygrip(p, off) != 0 && u > 0.3) || u > 1.5))
	t0 = G->vr_vs_s == 4.0f;
	if (QI (t0))
	{
		t3 = bi::weaponanygrip (Ent (p), off) != 0.0f;
		t3 = t3 && (u > 0.300000012f);
		t4 = u > 1.5f;
		t3 = t3 || t4;
	}
	if (t0 && t3)
	{
		// VR_Test_Check(weaponanygrip(p, off) != 0, sprintf("%s: the off hand %g of the way up, %g cm over the shaft, takes the pole", vr_pe_name, vr_vs_spot, vr_vs_cm));
		t0 = bi::weaponanygrip (Ent (p), off) != 0.0f;
		bi::sprintf (qstr::s_the_off_hand_g_of, G->vr_pe_name, G->vr_vs_spot, G->vr_vs_cm);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(weaponanygrip(p, off) == 0)
		t0 = bi::weaponanygrip (Ent (p), off) == 0.0f;
		if (QI (t0))
		{
			// VR_VS_Next();
			qc::VR_VS_Next (game::self ());
			// return;
			return;
		}
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_VS_To(5);
		qc::VR_VS_To (5.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 5 && u > VR_PE_MEASURE)
	if ((G->vr_vs_s == 5.0f) && (u > G->cVR_Forcegrab_AfterFoe))
	{
		// VR_PE_PoleCheck(sprintf("held (the hand put %g cm over the shaft)", vr_vs_cm));
		qc::VR_PE_PoleCheck (Str (QI (bi::sprintf (qstr::held_the_hand_put_g_cm, G->vr_vs_cm).bits ())));
		// localcmd(sprintf("vr_embed_probe reset\nvr_mock_hand_to off held %g %g\n", vr_vs_spot + VR_VS_SLIDE, vr_vs_cm));
		bi::localcmd (bi::sprintf (qstr::vr_embed_probe_reset_nl_vr, G->vr_vs_spot + G->VR_PARRY_ROCK_, G->vr_vs_cm));
		// VR_VS_To(6);
		qc::VR_VS_To (6.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 6 && u > 0.4)
	t3 = u > 0.400000006f;
	if ((G->vr_vs_s == 6.0f) && t3)
	{
		// float slid = cvar_hget(cvarh_vr_embed_probe_pslide);
		slid = qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide);
		// if(fixed)
		if (fixed != 0.0f)
		{
			// VR_Test_Check(slid >= 0 && slid <= VR_VS_STILL && weaponanygrip(p, off) != 0,
			t3 = slid <= G->TRUE_;
			t0 = ((slid >= 0.0f) && t3) && bi::weaponanygrip (Ent (p), off) != 0.0f;
			// sprintf("%s: the hand moved along the pole, the drawn hand stays where it took hold (%.2f cm along it; holds %g)", vr_pe_name, slid, weaponanygrip(p, off)));
			bi::weaponanygrip (Ent (p), off);
			bi::sprintf (qstr::s_the_hand_moved_along_the, G->vr_pe_name, slid, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(slid >= VR_VS_SLID && weaponanygrip(p, off) != 0,
		}
		else
		{
			t0 = slid >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_ && bi::weaponanygrip (Ent (p), off) != 0.0f;
			// sprintf("vr_pole_grip_fixed 0: the drawn hand slides along the pole with it (%.2f cm; holds %g)", slid, weaponanygrip(p, off)));
			bi::sprintf (qstr::vr_pole_grip_fixed_0_the, slid, bi::weaponanygrip (Ent (p), off));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd(sprintf("vr_mock_hand_to off held %g %g\n", vr_vs_spot, vr_vs_cm)); // (back where it took hold)
		}
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_held, G->vr_vs_spot, G->vr_vs_cm));
		// VR_VS_To(7);
		qc::VR_VS_To (7.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 7 && u > 0.4)
	if ((G->vr_vs_s == 7.0f) && (u > 0.400000006f))
	{
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_VS_To(8);
		qc::VR_VS_To (8.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 8 && u > 0.2)
	t3 = u > 0.200000003f;
	if ((G->vr_vs_s == 8.0f) && t3)
	{
		// vr_vs_along = cvar_hget(cvarh_vr_embed_probe_palong);
		G->vr_vs_along = qbi::cvar_hget (G->cvarh_vr_embed_probe_palong);
		// VR_EH_Blow(vr_et_case == 0 ? WID_LIGHTNING : WID_SWORD, 6, 0, FALSE, t); // (its state 3: the main hand's stab glide)
		if (G->vr_et_case == 0.0f)
		{
			ternary_77514 = 11.0f;
		}
		else
		{
			ternary_77514 = 13.0f;
		}
		qc::VR_EH_Blow (ternary_77514, 6.0f, 0.0f, G->cVR_OffHand, t);
		// localcmd(sprintf("vr_mock_hand_to off by %v\n", vr_eh_end - vr_eh_start)); // (the off hand with it, as glided)
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_by, G->vr_eh_end - G->vr_eh_start));
		// VR_VS_To(9);
		qc::VR_VS_To (9.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 9 && (w != world || u > vr_eh_for + 0.4))
	t0 = G->vr_vs_s == 9.0f;
	if (QI (t0))
	{
		t3 = w != G->world.ofs () || u > (G->vr_eh_for + 0.400000006f);
	}
	if (t0 && t3)
	{
		// VR_Test_Check(w != world, sprintf("%s: the stab with both hands sticks it in the grunt", vr_pe_name));
		t0 = w != G->world.ofs ();
		bi::sprintf (qstr::s_the_stab_with_both_hands, G->vr_pe_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_VS_Next();
			qc::VR_VS_Next (game::self ());
			// return;
			return;
		}
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_VS_To(10);
		qc::VR_VS_To (10.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 10 && u > 0.1)
	if ((G->vr_vs_s == 10.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(w.vr_hold_hands == 3, sprintf("%s: stuck, both hands on it (hands %g)", vr_pe_name, w.vr_hold_hands));
		t0 = E (w)->vr_hold_hands == 3.0f;
		bi::sprintf (qstr::s_stuck_both_hands_on_it, G->vr_pe_name, E (w)->vr_hold_hands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_embed_probe reset\n");
		bi::localcmd (qstr::vr_embed_probe_reset_nl);
		// VR_VS_To(11);
		qc::VR_VS_To (11.0f);
		// };
		return;
	}
	// else if(vr_vs_s == 11 && u > VR_PE_MEASURE)
	t3 = u > G->cVR_Forcegrab_AfterFoe;
	if ((G->vr_vs_s == 11.0f) && t3)
	{
		// float at = cvar_hget(cvarh_vr_embed_probe_palong);
		at = qbi::cvar_hget (G->cvarh_vr_embed_probe_palong);
		// VR_Test_Check(w != world && w.vr_hold_hands == 3, sprintf("%s: the off hand still on it %.1f s on (hands %g)", vr_pe_name, VR_PE_MEASURE + 0.1, w != world ? w.v
		t0 = w != G->world.ofs () && E (w)->vr_hold_hands == 3.0f;
		t3 = w != G->world.ofs ();
		if (QI (t3))
		{
			ternary_77516 = E (w)->vr_hold_hands;
		}
		else
		{
			ternary_77516 = 0.0f;
		}
		bi::sprintf (qstr::s_the_off_hand_still_on, G->vr_pe_name, 0.600000024f, ternary_77516);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_PE_PoleCheck("stuck in the grunt");
		qc::VR_PE_PoleCheck (qstr::stuck_in_the_grunt);
		// VR_Test_Check(fabs(at - vr_vs_along) <= VR_VS_KEEP && cvar_hget(cvarh_vr_embed_probe_pslide) <= VR_VS_STILL,
		t0 = qbi::fabs (at - G->vr_vs_along) <= G->VR_ATT_DAGGER_ &&
		     qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide) <= G->TRUE_;
		// cvar_hget(cvarh_vr_embed_probe_pslide)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide);
		bi::sprintf (qstr::s_the_off_hand_stays_where, G->vr_pe_name, at, G->vr_vs_along, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_VS_Next();
		qc::VR_VS_Next (game::self ());
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PE_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_Finish ();
	QCPP_DONEG ();
}
void VR_PE_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_Begin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PE_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_Next (game::self ());
	QCPP_DONEG ();
}
void VR_PE_PoleCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_PoleCheck (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PE_HoldStill ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_HoldStill ();
	QCPP_DONEG ();
}
void VR_PE_Grunt ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_Grunt (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PE_PoleFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_PoleFrame ();
	QCPP_DONEG ();
}
void VR_PE_JitterFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PE_JitterFrame ();
	QCPP_DONEG ();
}
void VR_VS_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_VS_To (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_VS_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_VS_Begin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_VS_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_VS_Next (game::self ());
	QCPP_DONEG ();
}
void VR_VS_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_VS_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
