// vr_nailpistol_test.cpp -- the game code of QuakeC's vr_nailpistol_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/honey.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_nailpistol_test.h"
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
constexpr int flags = 76;
constexpr int holsterweapon3 = 144;
constexpr int holsterweaponflags3 = 156;
constexpr int holsterweaponinst3 = 134;
constexpr int holsterweaponmodel3 = 150;
constexpr int holsterweapon5 = 146;
constexpr int holsterweaponflags5 = 158;
constexpr int holsterweaponinst5 = 136;
constexpr int holsterweaponmodel5 = 152;
constexpr int wi_clip = 138;
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int velocity = 16;
constexpr int ammo_nails = 55;
constexpr int velocity_y = 17;
constexpr int offhandpos = 242;
constexpr int vrbits0 = 343;
constexpr int vr_mag_pull = 1852;
constexpr int vr_mag_pull_apart0 = 1854;
constexpr int enemy = 75;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_NPT_ScreenRides = 21627;
constexpr int VR_NPT_Freeze = 21628;
constexpr int VR_NPT_End = 21629;
constexpr int VR_NPT_Next = 21630;
constexpr int VR_NPT_EmptyShow = 21631;
constexpr int VR_NPT_Trigger = 21632;
constexpr int VR_NPT_Target = 21633;
constexpr int VR_NPT_Grunt = 21634;
constexpr int VR_NPT_NailAt = 21635;
constexpr int VR_NPT_Spikes = 21636;
constexpr int VR_NPA_Pose = 21637;
constexpr int VR_NPA_End = 21638;
constexpr int VR_NPA_Frame = 21639;
constexpr int VR_NPH_Wid = 21640;
constexpr int VR_NPH_Count = 21641;
constexpr int VR_NPH_End = 21642;
constexpr int VR_NPH_Frame = 21643;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_pair_of_nail_pistols_held {75333}; // "a pair of nail pistols: held %g, %g nails right, %g left"
constexpr game::StrImm a_shot_from_the_new_magazine {75326}; // "a shot from the new magazine: %g shots, clip %g"
constexpr game::StrImm an_armed_grunt_s_nail_pistol {75331}; // "an armed grunt's nail pistol (%s): %g nails fired"
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm body_shots_the_grunt_died_to {75330}; // "body shots: the grunt died to %g (want 3-4), the last x%.2f"
constexpr game::StrImm both_hands {75302}; // "both hands"
constexpr game::StrImm case_g_flight_g_deg_off {75288}; // "case %g: flight %g deg off the shot line, impact %g deg (..."
constexpr game::StrImm case_g_timed_out_step_g {75287}; // "case %g timed out (step %g)"
constexpr game::StrImm delay_0_19_s_after_the {75341}; // "delay: 0.19 s after the seat, still locked back (frame %g..."
constexpr game::StrImm delay_emptied_locked_back_frame_g {75340}; // "delay: emptied, locked back (frame %g)"
constexpr game::StrImm delay_fires_once_closed_g_shots {75343}; // "delay: fires once closed (%g shots, want 1)"
constexpr game::StrImm delay_racked_once_at_frame_g {75342}; // "delay: racked once at frame %g (seated at 4; want 0.25 s ..."
constexpr game::StrImm ejected_an_empty_magazine_s_g {75317}; // "ejected: an empty magazine (%s, %g) out, none in"
constexpr game::StrImm empty_clip_g_its_slide_locked {75314}; // "empty: clip %g, its slide locked back (frame %g)"
constexpr game::StrImm from_the_pouch_a_magazine_of {75318}; // "from the pouch: a magazine of %g (want 12), nails %g -> %g"
constexpr game::StrImm hasted {75290}; // "hasted"
constexpr game::StrImm headshots_the_grunt_died_to_g {75329}; // "headshots: the grunt died to %g (want 2), the last x%.2f"
constexpr game::StrImm hits_on_the_target_g_want {75313}; // "hits on the target: %g (want 12)"
constexpr game::StrImm holstered_the_empty_one_drawn_locked {75334}; // "holstered: the empty one drawn locked back, the loaded on..."
constexpr game::StrImm locked_back_the_ammo_screen_moved {75316}; // "locked back: the ammo screen moved %.3f units with the sl..."
constexpr game::StrImm lying_about_the_empty_one_drawn {75335}; // "lying about: the empty one drawn locked back, the loaded ..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm np_target {75281}; // "np_target"
constexpr game::StrImm npaim {75299}; // "npaim"
constexpr game::StrImm npaim_no_player_nl {75298}; // "npaim: no player\n"
constexpr game::StrImm nphaste {75297}; // "nphaste"
constexpr game::StrImm nphaste_no_player_nl {75296}; // "nphaste: no player\n"
constexpr game::StrImm nptest {75304}; // "nptest"
constexpr game::StrImm nptest_a_nail_pistol_in_s {75301}; // "nptest: a nail pistol in %s\n"
constexpr game::StrImm nptest_a_nail_pistol_in_the {75303}; // "nptest: a nail pistol in the right hip and the right uppe..."
constexpr game::StrImm nptest_empty_nail_pistols_the_right {75280}; // "nptest: empty nail pistols: the right hip holster's and o..."
constexpr game::StrImm nptest_in_hand_s_clip_g {75307}; // "nptest: in hand: %s, clip %g, magazine in %g, immersive %..."
constexpr game::StrImm nptest_no_player_nl {75300}; // "nptest: no player\n"
constexpr game::StrImm nptest_s_health_g_nl {75328}; // "nptest: %s, health %g\n"
constexpr game::StrImm nptest_the_rack_in_reload_mode {75338}; // "nptest: the rack in reload mode %g\n"
constexpr game::StrImm offhandattack_nl {59965}; // "-offhandattack\n"
constexpr game::StrImm offhandattack_nl_2 {59977}; // "+offhandattack\n"
constexpr game::StrImm plain {75291}; // "plain"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_vr_mag_npistol_mdl {54699}; // "progs/vr_mag_npistol.mdl"
constexpr game::StrImm pulled_off_by_hand_the_magazine {75321}; // "pulled off by hand: the magazine stays in (in %g, clip %g..."
constexpr game::StrImm re_racked_by_the_new_magazine {75325}; // "re-racked by the new magazine: %g racks (want 1; %g befor..."
constexpr game::StrImm reload_mode_g_emptied_locked_back {75336}; // "reload mode %g: emptied, locked back (frame %g)"
constexpr game::StrImm reload_mode_g_loaded_again_re {75337}; // "reload mode %g: loaded again, re-racked (%g racks, want 1..."
constexpr game::StrImm s_full_auto_want_g_or {75294}; // "%s (full auto: want %g or more)"
constexpr game::StrImm s_plain_g_want_1_4 {75295}; // "%s, plain %g (want 1.4 times or more: %.2f)"
constexpr game::StrImm s_s_g_shots_in_1 {75289}; // "%s %s: %g shots in 1.5 s"
constexpr game::StrImm seated_again_clip_g {75323}; // "seated again: clip %g"
constexpr game::StrImm semi_automatic_the_trigger_held_0 {75308}; // "semi-automatic: the trigger held 0.55 s fired %g (want 1)"
constexpr game::StrImm semi_automatic_want_1 {75292}; // " (semi-automatic: want 1)"
constexpr game::StrImm slapped_in_clip_g_the_hand {75320}; // "slapped in: clip %g, the hand empty"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm step_g_timed_out {60943}; // "step %g timed out"
constexpr game::StrImm the_13th_pull_g_shots_g {75312}; // "the 13th pull: %g shots, %g dry clicks (want 12, 1)"
constexpr game::StrImm the_armed_grunt_s_slide_back {75332}; // "the armed grunt's slide back after its shot (its frame %g)"
constexpr game::StrImm the_cooldown_the_shortest_gap_3f {75311}; // "the cooldown: the shortest gap %.3f s (vr_nailpistol_cool..."
constexpr game::StrImm the_engine_s_well_on_the {75319}; // "the engine's well on the grip: %.1f units from the hand"
constexpr game::StrImm the_magazine_g_shots_want_12 {75310}; // "the magazine: %g shots (want 12), %g dry"
constexpr game::StrImm the_main_hand {58470}; // "the main hand"
constexpr game::StrImm the_slide_back_after_the_shot {75309}; // "the slide back after the shot (frame %g) and home after (..."
constexpr game::StrImm the_slide_home_after_it_the {75327}; // "the slide home after it: the ammo screen moved %.3f units..."
constexpr game::StrImm the_slide_home_loaded_frame_g {75324}; // "the slide home, loaded (frame %g)"
constexpr game::StrImm tune_vr_nailpistol_slide_delay_0 {75305}; // "tune vr_nailpistol_slide_delay 0\n"
constexpr game::StrImm tune_vr_nailpistol_slide_delay_0_2 {75339}; // "tune vr_nailpistol_slide_delay 0.25\n"
constexpr game::StrImm tune_vr_nailpistol_slide_delay_g {75278}; // "tune vr_nailpistol_slide_delay %g\n"
constexpr game::StrImm vr_mock_hand_main_0_03 {75282}; // "vr_mock_hand main 0.03 1.69 -0.20 70 0 0"
constexpr game::StrImm vr_mock_hand_main_0_15 {75283}; // "vr_mock_hand main 0.15 1.5 -0.35 80 10 0"
constexpr game::StrImm vr_mock_hand_main_0_15_2 {75284}; // "vr_mock_hand main 0.15 1.5 -0.35 70 0 45"
constexpr game::StrImm vr_mock_hand_main_0_15_3 {75285}; // "vr_mock_hand main 0.15 1.5 -0.35 60 -15 90"
constexpr game::StrImm vr_mock_hand_main_0_15_4 {75306}; // "vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"
constexpr game::StrImm vr_mock_hand_off_0_15 {75286}; // "vr_mock_hand off -0.15 1.5 -0.35 75 5 -30"
constexpr game::StrImm vr_nailpistol_mag_pull {52702}; // "vr_nailpistol_mag_pull"
constexpr game::StrImm vr_nailpistol_mag_pull_1_pulled {75322}; // "vr_nailpistol_mag_pull 1: pulled off by hand, it comes ou..."
constexpr game::StrImm vr_nailpistol_spread {52709}; // "vr_nailpistol_spread"
constexpr game::StrImm vr_np_probe {75279}; // "vr_np_probe"
constexpr game::StrImm vr_np_test {52726}; // "vr_np_test"
constexpr game::StrImm vr_reload_mode_npistol {52938}; // "vr_reload_mode_npistol"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm walking_empty_the_slide_off_its {75315}; // "walking empty: the slide off its locked-back frame in %g ..."
constexpr game::StrImm want_2_or_more {75293}; // " (want 2 or more)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_nailpistol_test.qc:48
float VR_NPT_ScreenRides ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_ScreenRides);
	float t0;
	// return cvar_hget(cvarh_vr_nailpistol_screen_ride) != 0;
	t0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_screen_ride) != 0.0f;
	return t0;
}

// vr_nailpistol_test.qc:55
void VR_NPT_Freeze (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Freeze);
	float t0, t1;
	int e;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(xOn)
		if (xOn != 0.0f)
		{
			// if((e.flags & FL_MONSTER) && e.health > 0 && e.nextthink > 0)
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (e)->nextthink > 0.0f;
			}
			if (t0 && t1)
			{
				// e.vr_npt_frozen = TRUE;
				Ent (e).set (&qfields::vr_npt_frozen, 1.0f);
				// e.nextthink = 0;
				Ent (e).set (&qfields::nextthink, 0.0f);
			}
			// else if(e.vr_npt_frozen)
		}
		else if (E (e)->vr_npt_frozen != 0.0f)
		{
			// e.vr_npt_frozen = FALSE;
			Ent (e).set (&qfields::vr_npt_frozen, 0.0f);
			// e.nextthink = time + 0.1;
			Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// };
}

// vr_nailpistol_test.qc:77
void VR_NPT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_End);
	float t0;
	// VR_NPT_Freeze(FALSE);
	qc::VR_NPT_Freeze (0.0f);
	// if(vr_np_target) { remove(vr_np_target); vr_np_target = world; }
	if (G->vr_np_target)
	{
		bi::remove (G->vr_np_target);
		G->vr_np_target = G->world;
	}
	// cvar_set("vr_reload_mode_npistol", ftos(vr_npt_mode));
	bi::cvar_set (qstr::vr_reload_mode_npistol, Str (QI (bi::ftos (G->vr_npt_mode).bits ())));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_npt_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_npt_grip).bits ())));
	// localcmd(sprintf("tune vr_nailpistol_slide_delay %g\n", vr_npt_delay));
	bi::localcmd (bi::sprintf (qstr::tune_vr_nailpistol_slide_delay_g, G->vr_npt_delay));
	// cvar_set("vr_np_probe", "0");
	bi::cvar_set (qstr::vr_np_probe, qstr::n0);
	// VR_NPT_Trigger(0);
	qc::VR_NPT_Trigger (0.0f);
	// if(!vr_npt_notarget) vr_npt_player.flags = vr_npt_player.flags - (vr_npt_player.flags & FL_NOTARGET);
	if (!QI (G->vr_npt_notarget))
	{
		t0 = E (G->vr_npt_player)->flags - (float)((int)E (G->vr_npt_player)->flags & (int)qk::FL_NOTARGET);
		G->vr_npt_player.set (&qfields::flags, t0);
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_npt_step = 0;
	G->vr_npt_step = 0.0f;
	// };
}

// vr_nailpistol_test.qc:90
void VR_NPT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Next);
	// void() VR_NPT_Next = { vr_npt_step++; vr_npt_frames = 0; };
	G->vr_npt_step = G->vr_npt_step + 1.0f;
	G->vr_npt_frames = 0.0f;
}

// vr_nailpistol_test.qc:97
void VR_NPT_EmptyShow (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_EmptyShow);
	float k, ternary, ternary_77503, ternary_77505, ternary_77506, ternary_77507;
	int inst, g_, t0;
	glm::vec3 v0;
	// VR_WeaponUtil_EntAddWeapon(p, WID_NAILPISTOL);
	qc::VR_WeaponUtil_EntAddWeapon (p, 29.0f);
	// p.holsterweapon3 = WID_NAILPISTOL;
	p.set (&qfields::holsterweapon3, 29.0f);
	// p.holsterweaponflags3 = 0;
	p.set (&qfields::holsterweaponflags3, 0.0f);
	// p.holsterweaponinst3 = WeaponInst_Carried(WID_NAILPISTOL, 0, 0);
	p.set (&qfields::holsterweaponinst3, qc::WeaponInst_Carried (29.0f, 0.0f, 0.0f));
	// p.holsterweaponmodel3 = WeaponIdToModel(WID_NAILPISTOL, 0);
	p.set (&qfields::holsterweaponmodel3, qc::WeaponIdToModel (29.0f, 0.0f));
	// p.holsterweapon5 = WID_NAILPISTOL;
	p.set (&qfields::holsterweapon5, 29.0f);
	// p.holsterweaponflags5 = 0;
	p.set (&qfields::holsterweaponflags5, 0.0f);
	// p.holsterweaponinst5 = WeaponInst_Carried(WID_NAILPISTOL, VR_NailPistol_MagSize(), 0);
	F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
	I (OFS_RETURN) = qc::WeaponInst_Carried (29.0f, F (OFS_RETURN), 0.0f).ofs ();
	p.set (&qfields::holsterweaponinst5, Ent (I (OFS_RETURN)));
	// p.holsterweaponmodel5 = WeaponIdToModel(WID_NAILPISTOL, 0);
	p.set (&qfields::holsterweaponmodel5, qc::WeaponIdToModel (29.0f, 0.0f));
	// makevectors([0, p.v_angle_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// for(float k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// entity inst = WeaponInst_New(k ? VR_NailPistol_MagSize() : 0);
		if (k != 0.0f)
		{
			t0 = QI (qc::VR_NailPistol_MagSize ());
			ternary = QF (t0);
		}
		else
		{
			ternary = 0.0f;
		}
		inst = qc::WeaponInst_New (ternary).ofs ();
		// inst.wi_clip = k ? VR_NailPistol_MagSize() : 0;
		if (k != 0.0f)
		{
			t0 = QI (qc::VR_NailPistol_MagSize ());
			ternary_77503 = QF (t0);
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		Ent (inst).set (&qfields::wi_clip, ternary_77503);
		// entity g = CreateThrownWeapon(p, WID_NAILPISTOL, 0, inst, p.origin + v_forward * 40 + v_right * (k ? 8 : -8),
		v0 = E (p)->origin + (G->v_forward * 40.0f);
		if (k != 0.0f)
		{
			ternary_77505 = 8.0f;
		}
		else
		{
			ternary_77505 = -8.0f;
		}
		v0 = v0 + (G->v_right * ternary_77505);
		// [0, p.v_angle_y + 90, 0], '0 0 0', '0 0 0', FALSE, FALSE, 0);
		F (54559) = 0.0f;
		F (54562) = 0.0f;
		F (54605) = 0.0f;
		g_ = QCALLI (qc::CreateThrownWeapon,
		             p,
		             29.0f,
		             0.0f,
		             inst,
		             v0,
		             glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->v_angle.y + 90.0f),
		             glm::vec3 (0.0f, 0.0f, 0.0f),
		             glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(k) { vr_npt_prop_loaded = g; } else { vr_npt_prop_empty = g; }
		if (k != 0.0f)
		{
			G->vr_npt_prop_loaded = Ent (g_);
		}
		else
		{
			G->vr_npt_prop_empty = Ent (g_);
			// }
		}
		k = k + 1.0f;
	}
	// "upper holster and beside it\n", vr_npt_prop_empty ? vr_npt_prop_empty.weaponinst.wi_clip : -1,
	if (G->vr_npt_prop_empty)
	{
		ternary_77506 = E (E (G->vr_npt_prop_empty)->weaponinst)->wi_clip;
	}
	else
	{
		ternary_77506 = -1.0f;
		// vr_npt_prop_loaded ? vr_npt_prop_loaded.weaponinst.wi_clip : -1));
	}
	if (G->vr_npt_prop_loaded)
	{
		ternary_77507 = E (E (G->vr_npt_prop_loaded)->weaponinst)->wi_clip;
	}
	else
	{
		ternary_77507 = -1.0f;
	}
	bi::dprint (bi::sprintf (qstr::nptest_empty_nail_pistols_the_right, ternary_77506, ternary_77507));
	// };
}

// vr_nailpistol_test.qc:124
void VR_NPT_Trigger (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Trigger);
	float ternary;
	int ternary_77501;
	// xOn = xOn ? 1 : 0;
	if (xOn != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	xOn = ternary;
	// if(xOn != vr_npt_trigger)
	if (xOn != G->vr_npt_trigger)
	{
		// localcmd(xOn ? "+attack\n" : "-attack\n");
		if (xOn != 0.0f)
		{
			ternary_77501 = qstr::attack_nl.id ();
		}
		else
		{
			ternary_77501 = qstr::attack_nl_2.id ();
		}
		bi::localcmd (Str (ternary_77501));
		// vr_npt_trigger = xOn;
		G->vr_npt_trigger = xOn;
	}
	// };
}

// vr_nailpistol_test.qc:135
void VR_NPT_Target (float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Target);
	int t;
	glm::vec3 at, v4;
	// entity os = self;
	// self = vr_npt_player;
	{
		const SelfScope selfScope (G->vr_npt_player);
		// makevectors(VRGetWeaponFireRot(cVR_MainHand));
		bi::makevectors (qc::VRGetWeaponFireRot (game::self (), qk::cVR_MainHand));
		// vector at = VRGetMuzzlePos(cVR_MainHand) + v_forward * xDist;
		v4 = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		at = v4 + (G->v_forward * xDist);
		// self = os;
	}
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "np_target";
	Ent (t).set (&qfields::classname, qstr::np_target);
	// t.solid = SOLID_BBOX;
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	// t.movetype = MOVETYPE_NONE;
	Ent (t).set (&qfields::movetype, 0.0f);
	// t.takedamage = DAMAGE_YES;
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_YES);
	// t.health = 100000;
	Ent (t).set (&qfields::health, 100000.0f);
	// setsize(t, '-24 -24 -24', '24 24 24');
	bi::setsize (Ent (t), glm::vec3 (-24.0f, -24.0f, -24.0f), glm::vec3 (24.0f, 24.0f, 24.0f));
	// setorigin(t, at);
	bi::setorigin (Ent (t), at);
	// vr_np_target = t;
	G->vr_np_target = Ent (t);
	// vr_np_hits = 0;
	G->vr_np_hits = 0.0f;
	// };
}

// vr_nailpistol_test.qc:155
Ent VR_NPT_Grunt (float xDist, float xWeapon, float xWeapon2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Grunt);
	float ternary;
	int p, os, g_;
	glm::vec3 at;
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// traceline(p.origin, p.origin + v_forward * xDist, FALSE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * xDist), 0.0f, Ent (p));
	// vector at = trace_endpos - v_forward * (trace_fraction < 1 ? 24 : 0);
	if (G->trace_fraction < 1.0f)
	{
		ternary = 24.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	at = G->trace_endpos - (G->v_forward * ternary);
	// entity os = self;
	os = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 770313, F (OFS_RETURN));
	// self.weapon = xWeapon;
	game::self ().set (&qfields::weapon, xWeapon);
	// self.weapon2 = xWeapon2;
	game::self ().set (&qfields::weapon2, xWeapon2);
	// droptofloor(); // (a ledge in a real map: it lands first, not after the nails)
	bi::droptofloor ();
	// VR_AM_Spawn(0);
	qc::VR_AM_Spawn (0.0f);
	// self.movetype = MOVETYPE_NONE; // (it stands where the nails are aimed)
	game::self ().set (&qfields::movetype, 0.0f);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = os;
	G->self = Ent (os);
	// return g;
	return Ent (g_);
}

// vr_nailpistol_test.qc:177
void VR_NPT_NailAt (Ent g_, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_NailAt);
	int n;
	glm::vec3 to, from, dir, v0;
	// entity os = self;
	// self = vr_npt_player;
	const SelfScope selfScope (G->vr_npt_player);
	// vector to = g.origin + '0 0 1' * xUp;
	to = E (g_)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp);
	// vector from = to + normalize(vr_npt_player.origin - g.origin) * 24;
	v0 = qbi::normalize (E (G->vr_npt_player)->origin - E (g_)->origin) * 24.0f;
	from = to + v0;
	// from_z = to_z;
	from.z = to.z;
	// vector dir = normalize(to - from);
	dir = qbi::normalize (to - from);
	// entity n = launch_spike(from, dir);
	n = qc::launch_spike (from, dir).ofs ();
	// n.touch = VR_NailPistol_SpikeTouch;
	Ent (n).set (&qfields::touch, G->VR_NailPistol_SpikeTouch);
	// n.velocity = dir * cvar_hget(cvarh_vr_nailpistol_speed);
	v0 = dir * qbi::cvar_hget (G->cvarh_vr_nailpistol_speed);
	Ent (n).set (&qfields::velocity, v0);
	// self = os;
	// };
}

// vr_nailpistol_test.qc:191
float VR_NPT_Spikes (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Spikes);
	float c;
	int t1 = I (87732); // (read before written on a path: the VM's slot)
	int e, t0;
	// float c = 0;
	c = 0.0f;
	// entity e = find(world, classname, "spike");
	e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.owner == g && e.touch == VR_NailPistol_SpikeTouch) { c++; }
		t0 = QI (E (e)->owner == g_);
		if (t0)
		{
			t1 = QI (E (e)->touch == G->VR_NailPistol_SpikeTouch);
		}
		if (QF (t0) && QF (t1))
		{
			c = c + 1.0f;
		}
		// e = find(e, classname, "spike");
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	// }
	// return c;
	return c;
}

// vr_nailpistol_test.qc:217
Str VR_NPA_Pose (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPA_Pose);
	// if(c <= 2) return "vr_mock_hand main 0.03 1.69 -0.20 70 0 0";
	if (c <= 2.0f)
	{
		return qstr::vr_mock_hand_main_0_03;
	}
	// if(c == 3) return "vr_mock_hand main 0.15 1.5 -0.35 80 10 0";
	if (c == 3.0f)
	{
		return qstr::vr_mock_hand_main_0_15;
	}
	// if(c == 4) return "vr_mock_hand main 0.15 1.5 -0.35 70 0 45";
	if (c == 4.0f)
	{
		return qstr::vr_mock_hand_main_0_15_2;
	}
	// if(c == 5) return "vr_mock_hand main 0.15 1.5 -0.35 60 -15 90";
	if (c == 5.0f)
	{
		return qstr::vr_mock_hand_main_0_15_3;
	}
	// return "vr_mock_hand off -0.15 1.5 -0.35 75 5 -30";
	return qstr::vr_mock_hand_off_0_15;
}

// vr_nailpistol_test.qc:226
void VR_NPA_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPA_End);
	// VR_NPT_Trigger(0);
	qc::VR_NPT_Trigger (0.0f);
	// localcmd("-offhandattack\n");
	bi::localcmd (qstr::offhandattack_nl);
	// if(vr_np_target) { remove(vr_np_target); vr_np_target = world; }
	if (G->vr_np_target)
	{
		bi::remove (G->vr_np_target);
		G->vr_np_target = G->world;
	}
	// cvar_set("vr_nailpistol_spread", ftos(vr_npa_spread));
	bi::cvar_set (qstr::vr_nailpistol_spread, Str (QI (bi::ftos (G->vr_npa_spread).bits ())));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_npa_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_npa_grip).bits ())));
	// VR_NPT_Freeze(FALSE);
	qc::VR_NPT_Freeze (0.0f);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_npa_on = FALSE;
	G->vr_npa_on = 0.0f;
	// };
}

// vr_nailpistol_test.qc:238
void VR_NPA_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPA_Frame);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float ternary_77506, ternary_77508, ternary_77509, flight, d, hit, t0;
	int p, what;
	glm::vec3 r, ternary;
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// vr_npa_frames++;
	G->vr_npa_frames = G->vr_npa_frames + 1.0f;
	// if(vr_npa_frames > 400)
	if (G->vr_npa_frames > 400.0f)
	{
		// VR_Test_Check(FALSE, sprintf("case %g timed out (step %g)", vr_npa_case, vr_npa_sub));
		bi::sprintf (qstr::case_g_timed_out_step_g, G->vr_npa_case, G->vr_npa_sub);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_NPA_End();
		qc::VR_NPA_End ();
		// return;
		return;
	}
	// if(vr_npa_sub == 0)
	if (G->vr_npa_sub == 0.0f)
	{
		// vr_npa_offhand = vr_npa_case == 6;
		G->vr_npa_offhand = G->vr_npa_case == 6.0f;
		// localcmd(strcat(VR_NPA_Pose(vr_npa_case), "\n"));
		bi::localcmd (bi::strcat (Str (QI (qc::VR_NPA_Pose (G->vr_npa_case).bits ())), qstr::nl));
		// if(vr_np_target) { remove(vr_np_target); vr_np_target = world; }
		if (G->vr_np_target)
		{
			bi::remove (G->vr_np_target);
			G->vr_np_target = G->world;
		}
		// vr_npa_still = 0;
		G->vr_npa_still = 0.0f;
		// vr_npa_rot = '0 0 0';
		G->vr_npa_rot = glm::vec3 (0.0f, 0.0f, 0.0f);
		// vr_npa_sub = 1;
		G->vr_npa_sub = 1.0f;
		// vr_npa_frames = 0;
		G->vr_npa_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_npa_sub == 1)
	if (G->vr_npa_sub == 1.0f)
	{
		// vector r = vr_npa_offhand ? p.offshotrot : p.shotrot;
		if (G->vr_npa_offhand != 0.0f)
		{
			ternary = E (p)->offshotrot;
		}
		else
		{
			ternary = E (p)->shotrot;
		}
		r = ternary;
		// vr_npa_still = (r == vr_npa_rot && (p.flags & FL_ONGROUND)) ? vr_npa_still + 1 : 0;
		t0 = qveq (r, G->vr_npa_rot);
		if (QI (t0))
		{
			t1 = (float)((int)E (p)->flags & (int)qk::FL_ONGROUND);
		}
		if (t0 && t1)
		{
			ternary_77506 = G->vr_npa_still + 1.0f;
		}
		else
		{
			ternary_77506 = 0.0f;
		}
		G->vr_npa_still = ternary_77506;
		// vr_npa_rot = r;
		G->vr_npa_rot = r;
		// if(vr_npa_still < 3) return;
		if (G->vr_npa_still < 3.0f)
		{
			return;
		}
		// if(vr_npa_case <= 2)
		if (G->vr_npa_case <= 2.0f)
		{
			// entity os = self;
			// self = p;
			const SelfScope selfScope {Ent (p)};
			// VR_NPT_Target(vr_npa_case == 0 ? 128 : (vr_npa_case == 1 ? 384 : 768));
			if (G->vr_npa_case == 0.0f)
			{
				ternary_77508 = 128.0f;
			}
			else
			{
				if (G->vr_npa_case == 1.0f)
				{
					ternary_77509 = 384.0f;
				}
				else
				{
					ternary_77509 = 768.0f;
				}
				ternary_77508 = ternary_77509;
			}
			qc::VR_NPT_Target (ternary_77508);
			// self = os;
		}
		// vr_npa_sub = 2;
		G->vr_npa_sub = 2.0f;
		// vr_npa_frames = 0;
		G->vr_npa_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_npa_sub == 2)
	if (G->vr_npa_sub == 2.0f)
	{
		// if(vr_npa_offhand) localcmd("+offhandattack\n"); else VR_NPT_Trigger(1);
		if (G->vr_npa_offhand != 0.0f)
		{
			bi::localcmd (qstr::offhandattack_nl_2);
		}
		else
		{
			qc::VR_NPT_Trigger (1.0f);
			// vr_npa_seen = vr_np_shots;
		}
		G->vr_npa_seen = G->vr_np_shots;
		// vr_npa_sub = 3;
		G->vr_npa_sub = 3.0f;
		// return;
		return;
	}
	// if(vr_npa_sub == 3)
	if (G->vr_npa_sub == 3.0f)
	{
		// if(vr_np_shots <= vr_npa_seen) return;
		if (G->vr_np_shots <= G->vr_npa_seen)
		{
			return;
		}
		// if(vr_npa_offhand) localcmd("-offhandattack\n"); else VR_NPT_Trigger(0);
		if (G->vr_npa_offhand != 0.0f)
		{
			bi::localcmd (qstr::offhandattack_nl);
		}
		else
		{
			qc::VR_NPT_Trigger (0.0f);
			// vr_npa_sub = 4;
		}
		G->vr_npa_sub = 4.0f;
		// return;
		return;
	}
	// if(vr_npa_sub == 4)
	if (G->vr_npa_sub == 4.0f)
	{
		// if(!vr_np_lasthitat) return;
		if (!QI (G->vr_np_lasthitat))
		{
			return;
		}
		// float flight = VR_DegreesBetween(vr_np_lasthitvel, vr_np_lastfwd);
		flight = qc::VR_DegreesBetween (G->vr_np_lasthitvel, G->vr_np_lastfwd);
		// float d = vlen(vr_np_lasthit - vr_np_lastfrom);
		d = qbi::vlen (G->vr_np_lasthit - G->vr_np_lastfrom);
		// float hit = VR_DegreesBetween(vr_np_lasthit - vr_np_lastfrom, vr_np_lastfwd);
		hit = qc::VR_DegreesBetween (G->vr_np_lasthit - G->vr_np_lastfrom, G->vr_np_lastfwd);
		// vr_npa_case, flight, hit, d * sin(hit * 0.0174533), d, vlen(vr_np_lasthitvel));
		t0 = d * qbi::sin (hit * 0.0174532998f);
		F (OFS_RETURN) = qbi::vlen (G->vr_np_lasthitvel);
		what = bi::sprintf (qstr::case_g_flight_g_deg_off, G->vr_npa_case, flight, hit, t0, d, F (OFS_RETURN)).id ();
		// VR_Test_Check(flight <= 0.2 && hit <= 0.2, what);
		qc::VR_Test_Check (float (float (flight <= 0.200000003f) && float (hit <= 0.200000003f)), Str (what));
		// vr_npa_case++;
		G->vr_npa_case = G->vr_npa_case + 1.0f;
		// vr_npa_sub = 0;
		G->vr_npa_sub = 0.0f;
		// vr_npa_frames = 0;
		G->vr_npa_frames = 0.0f;
		// if(vr_npa_case >= VR_NPA_CASES) VR_NPA_End();
		if (G->vr_npa_case >= qk::VR_NPA_CASES)
		{
			qc::VR_NPA_End ();
		}
		// };
	}
}

// vr_nailpistol_test.qc:319
float VR_NPH_Wid (float g_)
{
	const FnFrame frame (fnum::VR_NPH_Wid);
	// if(g == 0) return WID_NAILGUN;
	if (g_ == 0.0f)
	{
		return 6.0f;
	}
	// if(g == 1) return WID_LIGHTNING;
	if (g_ == 1.0f)
	{
		return 11.0f;
	}
	// if(g == 2) return WID_SHOTGUN;
	if (g_ == 2.0f)
	{
		return 4.0f;
	}
	// if(g == 3) return WID_NAILPISTOL;
	if (g_ == 3.0f)
	{
		return 29.0f;
	}
	// if(g == 4) return WID_REVOLVER;
	if (g_ == 4.0f)
	{
		return 31.0f;
	}
	// return WID_FLAREGUN;
	return 30.0f;
}

// vr_nailpistol_test.qc:330
float VR_NPH_Count (Ent p, float g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPH_Count);
	float t0;
	// if(g == 4) return vr_rv_shots;
	if (g_ == 4.0f)
	{
		return G->vr_rv_shots;
	}
	// if(g == 3) return vr_np_shots;
	if (g_ == 3.0f)
	{
		return G->vr_np_shots;
	}
	// return -(p.ammo_nails + p.ammo_cells + p.ammo_shells + VRGetEntWeaponClip(p, cVR_MainHand));
	t0 = E (p)->ammo_nails + E (p)->ammo_cells;
	t0 = t0 + E (p)->ammo_shells;
	t0 = t0 + qc::VRGetEntWeaponClip (p, qk::cVR_MainHand);
	return 0.0f - t0;
}

// vr_nailpistol_test.qc:337
void VR_NPH_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPH_End);
	// VR_NPT_Trigger(0);
	qc::VR_NPT_Trigger (0.0f);
	// vr_npt_player.dw_haste_finished = 0;
	G->vr_npt_player.set (&qfields::dw_haste_finished, 0.0f);
	// cvar_set("vr_weapon_grip_mode", ftos(vr_nph_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_nph_grip).bits ())));
	// VR_NPT_Freeze(FALSE);
	qc::VR_NPT_Freeze (0.0f);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_nph_on = FALSE;
	G->vr_nph_on = 0.0f;
	// };
}

// vr_nailpistol_test.qc:347
void VR_NPH_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPH_Frame);
	float g_, hasted, w, ternary, n, want, ternary_77508, t0, t1;
	int p, what, ternary_77506;
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// float g = floor(vr_nph_case / 2);
	g_ = qbi::floor (G->vr_nph_case / 2.0f);
	// float hasted = vr_nph_case & 1;
	hasted = (float)((int)G->vr_nph_case & (int)1.0f);
	// vr_nph_frames++;
	G->vr_nph_frames = G->vr_nph_frames + 1.0f;
	// if(vr_nph_frames == 1)
	if (G->vr_nph_frames == 1.0f)
	{
		// float w = VR_NPH_Wid(g);
		w = qc::VR_NPH_Wid (g_);
		// VR_WeaponUtil_EntAddWeapon(p, w);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), w);
		// VRGiveEntWeapon(p, cVR_MainHand, w, 0, WeaponIdToBaseClipSize(w));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (w);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, w, 0.0f, F (OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		// p.ammo_nails = 150;
		Ent (p).set (&qfields::ammo_nails, 150.0f);
		// p.ammo_cells = 100;
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		// p.ammo_shells = 50;
		Ent (p).set (&qfields::ammo_shells, 50.0f);
		// p.dw_haste_finished = hasted ? time + 30 : 0;
		if (hasted != 0.0f)
		{
			ternary = G->time + 30.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		Ent (p).set (&qfields::dw_haste_finished, ternary);
		// return;
		return;
	}
	// if(vr_nph_frames == 3)
	if (G->vr_nph_frames == 3.0f)
	{
		// vr_nph_n0 = VR_NPH_Count(p, g);
		G->vr_nph_n0 = qc::VR_NPH_Count (Ent (p), g_);
		// VR_NPT_Trigger(1);
		qc::VR_NPT_Trigger (1.0f);
		// return;
		return;
	}
	// if(vr_nph_frames == 3 + VR_NPH_HOLD)
	if (G->vr_nph_frames == 111.0f)
	{
		// VR_NPT_Trigger(0);
		qc::VR_NPT_Trigger (0.0f);
		// return;
		return;
	}
	// if(vr_nph_frames < 3 + VR_NPH_HOLD + 30)
	if (G->vr_nph_frames < 141.0f)
	{
		// return;
		return;
	}
	// float n = VR_NPH_Count(p, g) - vr_nph_n0;
	F (OFS_RETURN) = qc::VR_NPH_Count (Ent (p), g_);
	n = F (OFS_RETURN) - G->vr_nph_n0;
	// string what = sprintf("%s %s: %g shots in 1.5 s", WeaponIdToModel(VR_NPH_Wid(g), 0), hasted ? "hasted" : "plain", n);
	I (OFS_RETURN) = qc::WeaponIdToModel (qc::VR_NPH_Wid (g_), 0.0f).id ();
	t1 = F (OFS_RETURN);
	if (hasted != 0.0f)
	{
		ternary_77506 = qstr::hasted.id ();
	}
	else
	{
		ternary_77506 = qstr::plain.id ();
	}
	what = bi::sprintf (qstr::s_s_g_shots_in_1, t1, ternary_77506, n).id ();
	// if(!hasted)
	if (!QI (hasted))
	{
		// vr_nph_plain = n;
		G->vr_nph_plain = n;
		// if(g >= 3) VR_Test_Check(n == 1, strcat(what, " (semi-automatic: want 1)"));
		if (g_ >= 3.0f)
		{
			t0 = n == 1.0f;
			qc::VR_Test_Check (t0, Str (QI (bi::strcat (Str (what), qstr::semi_automatic_want_1).bits ())));
			// else       VR_Test_Check(n >= 2, strcat(what, " (want 2 or more)"));
		}
		else
		{
			t0 = n >= 2.0f;
			qc::VR_Test_Check (t0, Str (QI (bi::strcat (Str (what), qstr::want_2_or_more).bits ())));
			// else if(g >= 3)
		}
	}
	else if (g_ >= 3.0f)
	{
		// float want = g == 5 ? 2 : 4; // (the flare gun holds two)
		if (g_ == 5.0f)
		{
			ternary_77508 = 2.0f;
		}
		else
		{
			ternary_77508 = 4.0f;
		}
		want = ternary_77508;
		// VR_Test_Check(n >= want, sprintf("%s (full auto: want %g or more)", what, want));
		t0 = n >= want;
		bi::sprintf (qstr::s_full_auto_want_g_or, what, want);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// else
		// VR_Test_Check(n >= vr_nph_plain * 1.4, sprintf("%s, plain %g (want 1.4 times or more: %.2f)", what, vr_nph_plain, n / max(1, vr_nph_plain)));
	}
	else
	{
		t0 = n >= (G->vr_nph_plain * 1.39999998f);
		t1 = n / qbi::max_ (1.0f, G->vr_nph_plain);
		bi::sprintf (qstr::s_plain_g_want_1_4, what, G->vr_nph_plain, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_nph_case++;
	}
	G->vr_nph_case = G->vr_nph_case + 1.0f;
	// vr_nph_frames = 0;
	G->vr_nph_frames = 0.0f;
	// if(vr_nph_case >= VR_NPH_GUNS * 2) VR_NPH_End();
	if (G->vr_nph_case >= 12.0f)
	{
		qc::VR_NPH_End ();
	}
	// };
}

// vr_nailpistol_test.qc:405
void VR_NailPistol_TestFrame ()
{
	QCPP_ENTERF (21644);
	float t7 = F (77549); // (read before written on a path: the VM's slot)
	float t9 = F (77551); // (read before written on a path: the VM's slot)
	float t11 = F (77553); // (read before written on a path: the VM's slot)
	float t15 = F (77557); // (read before written on a path: the VM's slot)
	float t18 = F (77560); // (read before written on a path: the VM's slot)
	float t22 = F (77567); // (read before written on a path: the VM's slot)
	float t23 = F (77568); // (read before written on a path: the VM's slot)
	float t28 = F (77573); // (read before written on a path: the VM's slot)
	float t36 = F (77581); // (read before written on a path: the VM's slot)
	float t40 = F (77585); // (read before written on a path: the VM's slot)
	float req, s, ternary_77509, want4, ternary_77511, before, d, vb5, pullWas, pulled, k5, alive, ternary_77526, n0, n1,
	    n2, ternary_77532, m_77533, ph, f, t0, t2, t3, t4, t5, t12, t16, t19, t20, t24, t26, t29, t31, t32, t34, t38, t39;
	int t1 = I (77537); // (read before written on a path: the VM's slot)
	int ternary, p4, p, os, m, r, os5_77518, ternary_77521, sp, nx, g_, a, ternary_77531, t17;
	// if(VR_NPL_Tick())
	t0 = qc::VR_NPL_Tick () != 0.0f;
	if (QI (t0))
	{
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_nph_on)
	if (G->vr_nph_on != 0.0f)
	{
		// entity osh = self;
		// self = vr_npt_player;
		{
			const SelfScope selfScope (G->vr_npt_player);
			// VR_NPH_Frame();
			qc::VR_NPH_Frame (game::self ());
			// self = osh;
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_npa_on && cvar_hget(cvarh_vr_np_test) != 5)
	t0 = G->vr_npa_on != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_np_test) != 5.0f;
	}
	if (G->vr_npa_on && t0)
	{
		// entity osa = self;
		// self = vr_npt_player;
		{
			const SelfScope selfScope2 (G->vr_npt_player);
			// VR_NPA_Frame();
			qc::VR_NPA_Frame ();
			// self = osa;
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float req = cvar_hget(cvarh_vr_np_test);
	req = qbi::cvar_hget (G->cvarh_vr_np_test);
	// if(req == 8)
	if (req == 8.0f)
	{
		// cvar_set("vr_np_test", "0");
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		// VR_NPL_Begin();
		qc::VR_NPL_Begin ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(req == 7)
	if (req == 7.0f)
	{
		// cvar_set("vr_np_test", "0");
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		// vr_npt_player = VR_Player();
		G->vr_npt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_npt_player) { dprint("nphaste: no player\n"); return; }
		if (!G->vr_npt_player)
		{
			bi::dprint (qstr::nphaste_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		// VR_Test_Begin("nphaste");
		qc::VR_Test_Begin (qstr::nphaste);
		// vr_nph_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_nph_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// vr_npt_player.flags = vr_npt_player.flags | FL_NOTARGET;
		QSETF (G->vr_npt_player, fld::flags, 770791, (float)((int)E (G->vr_npt_player)->flags | (int)qk::FL_NOTARGET));
		// VR_NPT_Freeze(TRUE);
		qc::VR_NPT_Freeze (1.0f);
		// vr_nph_case = 0;
		G->vr_nph_case = 0.0f;
		// vr_nph_frames = 0;
		G->vr_nph_frames = 0.0f;
		// vr_nph_on = TRUE;
		G->vr_nph_on = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(req == 5)
	if (req == 5.0f)
	{
		// cvar_set("vr_np_test", "0");
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		// vr_npt_player = VR_Player();
		G->vr_npt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_npt_player) { dprint("npaim: no player\n"); return; }
		if (!G->vr_npt_player)
		{
			bi::dprint (qstr::npaim_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		// entity os5 = self;
		// self = vr_npt_player;
		{
			const SelfScope selfScope3 (G->vr_npt_player);
			// VR_WeaponUtil_EntAddWeapon(self, WID_NAILPISTOL);
			qc::VR_WeaponUtil_EntAddWeapon (G->self, 29.0f);
			// VRGiveEntWeapon(self, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
			F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
			qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, 29.0f, 0.0f, F (OFS_RETURN));
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
			F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 29.0f, 0.0f, F (OFS_RETURN));
			// W_SetCurrentAmmoFor(cVR_OffHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
			// self.ammo_nails = max(self.ammo_nails, 48);
			F (OFS_RETURN) = qbi::max_ (E (G->self)->ammo_nails, 48.0f);
			QSETF (G->self, fld::ammo_nails, 770839, F (OFS_RETURN));
			// self.flags = self.flags | FL_NOTARGET;
			QSETF (G->self, fld::flags, 770843, (float)((int)E (G->self)->flags | (int)qk::FL_NOTARGET));
			// self = os5;
		}
		// VR_Test_Begin("npaim");
		qc::VR_Test_Begin (qstr::npaim);
		// vr_npa_spread = cvar_hget(cvarh_vr_nailpistol_spread);
		G->vr_npa_spread = qbi::cvar_hget (G->cvarh_vr_nailpistol_spread);
		// vr_npa_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_npa_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		// cvar_set("vr_nailpistol_spread", "0");
		bi::cvar_set (qstr::vr_nailpistol_spread, qstr::n0);
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// VR_NPT_Freeze(TRUE);
		qc::VR_NPT_Freeze (1.0f);
		// vr_npa_case = 0;
		G->vr_npa_case = 0.0f;
		// vr_npa_on = TRUE;
		G->vr_npa_on = 1.0f;
		// vr_npa_sub = 0;
		G->vr_npa_sub = 0.0f;
		// vr_npa_frames = 0;
		G->vr_npa_frames = 0.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(req)
	if (req != 0.0f)
	{
		// cvar_set("vr_np_test", "0");
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		// vr_npt_player = VR_Player();
		G->vr_npt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_npt_player) { dprint("nptest: no player\n"); return; }
		if (!G->vr_npt_player)
		{
			bi::dprint (qstr::nptest_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		// if(req == 2 || req == 3)
		if ((req == 2.0f) || (req == 3.0f))
		{
			// entity os2 = self;
			// self = vr_npt_player;
			{
				const SelfScope selfScope4 (G->vr_npt_player);
				// VR_WeaponUtil_EntAddWeapon(self, WID_NAILPISTOL);
				qc::VR_WeaponUtil_EntAddWeapon (G->self, 29.0f);
				// VRGiveEntWeapon(self, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
				F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
				qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, 29.0f, 0.0f, F (OFS_RETURN));
				// W_SetCurrentAmmoFor(cVR_MainHand);
				qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
				// if(req == 3)
				if (req == 3.0f)
				{
					// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
					F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
					qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 29.0f, 0.0f, F (OFS_RETURN));
					// W_SetCurrentAmmoFor(cVR_OffHand);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
				}
				// self.ammo_nails = max(self.ammo_nails, 48);
				F (OFS_RETURN) = qbi::max_ (E (G->self)->ammo_nails, 48.0f);
				QSETF (G->self, fld::ammo_nails, 770913, F (OFS_RETURN));
				// dprint(sprintf("nptest: a nail pistol in %s\n", req == 3 ? "both hands" : "the main hand"));
				if (req == 3.0f)
				{
					ternary = qstr::both_hands.id ();
				}
				else
				{
					ternary = qstr::the_main_hand.id ();
				}
				bi::dprint (bi::sprintf (qstr::nptest_a_nail_pistol_in_s, ternary));
				// self = os2;
			}
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(req == 4)
		if (req == 4.0f)
		{
			// entity p4 = vr_npt_player;
			p4 = G->vr_npt_player.ofs ();
			// VR_WeaponUtil_EntAddWeapon(p4, WID_NAILPISTOL);
			qc::VR_WeaponUtil_EntAddWeapon (Ent (p4), 29.0f);
			// p4.holsterweapon3 = WID_NAILPISTOL;
			QSETF (p4, fld::holsterweapon3, 770933, 29.0f);
			// p4.holsterweaponflags3 = 0;
			QSETF (p4, fld::holsterweaponflags3, 770935, 0.0f);
			// p4.holsterweaponinst3 = WeaponInst_Carried(WID_NAILPISTOL, VR_NailPistol_MagSize(), 0);
			F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
			I (OFS_RETURN) = qc::WeaponInst_Carried (29.0f, F (OFS_RETURN), 0.0f).ofs ();
			QSETI (p4, fld::holsterweaponinst3, 770942, I (OFS_RETURN));
			// p4.holsterweaponmodel3 = WeaponIdToModel(WID_NAILPISTOL, 0);
			I (OFS_RETURN) = qc::WeaponIdToModel (29.0f, 0.0f).id ();
			QSETI (p4, fld::holsterweaponmodel3, 770947, I (OFS_RETURN));
			// p4.holsterweapon5 = WID_NAILPISTOL;
			QSETF (p4, fld::holsterweapon5, 770949, 29.0f);
			// p4.holsterweaponflags5 = 0;
			QSETF (p4, fld::holsterweaponflags5, 770951, 0.0f);
			// p4.holsterweaponinst5 = WeaponInst_Carried(WID_NAILPISTOL, VR_NailPistol_MagSize(), 0);
			F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
			I (OFS_RETURN) = qc::WeaponInst_Carried (29.0f, F (OFS_RETURN), 0.0f).ofs ();
			QSETI (p4, fld::holsterweaponinst5, 770958, I (OFS_RETURN));
			// p4.holsterweaponmodel5 = WeaponIdToModel(WID_NAILPISTOL, 0);
			I (OFS_RETURN) = qc::WeaponIdToModel (29.0f, 0.0f).id ();
			QSETI (p4, fld::holsterweaponmodel5, 770963, I (OFS_RETURN));
			// dprint("nptest: a nail pistol in the right hip and the right upper holster\n");
			bi::dprint (qstr::nptest_a_nail_pistol_in_the);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(req == 6)
		if (req == 6.0f)
		{
			// VR_NPT_EmptyShow(vr_npt_player);
			qc::VR_NPT_EmptyShow (G->vr_npt_player);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_Test_Begin("nptest");
		qc::VR_Test_Begin (qstr::nptest);
		// vr_npt_mode = cvar_hget(cvarh_vr_reload_mode_npistol);
		G->vr_npt_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
		// vr_npt_delay = cvar_hget(cvarh_vr_nailpistol_slide_delay);
		G->vr_npt_delay = qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_delay);
		// localcmd("tune vr_nailpistol_slide_delay 0\n"); // (steps 1-12: the rack at once, as before the delay; step 13: 0.25)
		bi::localcmd (qstr::tune_vr_nailpistol_slide_delay_0);
		// vr_npt_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_npt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// vr_npt_notarget = (vr_npt_player.flags & FL_NOTARGET) != 0;
		G->vr_npt_notarget = (float)((int)E (G->vr_npt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		// vr_npt_player.flags = vr_npt_player.flags | FL_NOTARGET;
		t1 = QCPP_ADDRESS (G->vr_npt_player, fld::flags, 770994);
		QCPP_STOREP (t1, QI ((float)((int)E (G->vr_npt_player)->flags | (int)qk::FL_NOTARGET)));
		// VR_NPT_Freeze(TRUE);
		qc::VR_NPT_Freeze (1.0f);
		// vr_npt_step = 1;
		G->vr_npt_step = 1.0f;
		// vr_npt_frames = 0;
		G->vr_npt_frames = 0.0f;
	}
	// if(!vr_npt_step) return;
	if (!QI (G->vr_npt_step))
	{
		QCPP_LEAVE ();
		return;
	}
	// entity p = vr_npt_player;
	p = G->vr_npt_player.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// vr_npt_frames++;
	G->vr_npt_frames = G->vr_npt_frames + 1.0f;
	// if(vr_np_shots > vr_npt_seen)
	if (G->vr_np_shots > G->vr_npt_seen)
	{
		// if(vr_npt_seen > 0) { vr_npt_mingap = min(vr_npt_mingap, time - vr_npt_last); }
		if (G->vr_npt_seen > 0.0f)
		{
			G->vr_npt_mingap = qbi::min_ (G->vr_npt_mingap, G->time - G->vr_npt_last);
		}
		// vr_npt_seen = vr_np_shots;
		G->vr_npt_seen = G->vr_np_shots;
		// vr_npt_last = time;
		G->vr_npt_last = G->time;
	}
	// if(vr_npt_frames > 72 * 20) // (a safety net only: a stuck step)
	if (G->vr_npt_frames > 1440.0f)
	{
		// VR_Test_Check(FALSE, sprintf("step %g timed out", vr_npt_step));
		bi::sprintf (qstr::step_g_timed_out, G->vr_npt_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// self = os;
		G->self = Ent (os);
		// VR_NPT_End();
		qc::VR_NPT_End ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float s = vr_npt_step;
	s = G->vr_npt_step;
	// if(s == 1 && time < vr_npt_player.vr_readytime)
	t0 = s == 1.0f;
	if (QI (t0))
	{
		t1 = QI (G->time < E (G->vr_npt_player)->vr_readytime);
	}
	if (t0 && QF (t1))
	{
		// vr_npt_frames = 0; // (the player not ready yet after spawning: its guns don't fire)
		G->vr_npt_frames = 0.0f;
		// else if(s == 1 && vr_npt_frames == 1)
	}
	else if ((s == 1.0f) && (G->vr_npt_frames == 1.0f))
	{
		// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); // (the main hand out ahead, aiming level: autopump_test.sh's)
		bi::localcmd (qstr::vr_mock_hand_main_0_15_4);
		// else if(s == 1 && vr_npt_frames < 12)
	}
	else if ((s == 1.0f) && (G->vr_npt_frames < 12.0f))
	{
		// else if(s == 1)
	}
	else if (s == 1.0f)
	{
		// cvar_set("vr_reload_mode_npistol", "3");
		bi::cvar_set (qstr::vr_reload_mode_npistol, qstr::n3);
		// cvar_set("vr_np_probe", "1"); // (the engine writes what it draws: vr_np_seen_*)
		bi::cvar_set (qstr::vr_np_probe, qstr::n1);
		// p.flags = p.flags | FL_GODMODE;
		QSETF (p, fld::flags, 771059, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		// p.ammo_nails = 100;
		QSETF (p, fld::ammo_nails, 771061, 100.0f);
		// VR_WeaponUtil_EntAddWeapon(p, WID_NAILPISTOL);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), 29.0f);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
		F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 29.0f, 0.0f, F (OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		// VRSetAttackFinished(cVR_MainHand, 0);
		qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
		// VR_NPT_Trigger(0);
		qc::VR_NPT_Trigger (0.0f);
		// vr_np_shots = vr_np_dry = vr_np_racks = 0;
		G->vr_np_racks = 0.0f;
		G->vr_np_dry = 0.0f;
		G->vr_np_shots = 0.0f;
		// vr_npt_seen = 0;
		G->vr_npt_seen = 0.0f;
		// vr_npt_mingap = 1000;
		G->vr_npt_mingap = 1000.0f;
		// vr_npt_slide1 = -1;
		G->vr_npt_slide1 = -1.0f;
		// VR_NPT_Target(80);
		qc::VR_NPT_Target (80.0f);
		// WeaponIdToWeaponName(VRGetWeapon(cVR_MainHand)), VRGetWeaponClip(cVR_MainHand), VR_Reload_MagIn(p, cVR_MainHand),
		t0 = E (G->self)->weapon;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (t0 + (E (G->self)->weapon2 * 0.0f)).id ();
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		t3 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand);
		// VR_Reload_ImmersiveFor(WID_NAILPISTOL), p.ammo_nails));
		t4 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_Reload_ImmersiveFor (29.0f);
		bi::dprint (bi::sprintf (qstr::nptest_in_hand_s_clip_g, t2, t3, t4, F (OFS_RETURN), E (p)->ammo_nails));
		// VR_NPT_Next();
		qc::VR_NPT_Next ();
		// else if(s == 2)
	}
	else if (s == 2.0f)
	{
		// VR_NPT_Trigger(vr_npt_frames <= 40);
		qc::VR_NPT_Trigger (float (G->vr_npt_frames <= 40.0f));
		// if(vr_np_shots == 1 && vr_npt_slide1 < 0 && time > vr_npt_last)
		t2 = (G->vr_np_shots == 1.0f) && (G->vr_npt_slide1 < 0.0f);
		if (t2 && (G->time > G->vr_npt_last))
		{
			// vr_npt_slide1 = VRGetWeaponFrame(cVR_MainHand);
			t2 = E (G->self)->weaponframe;
			G->vr_npt_slide1 = t2 + (E (G->self)->weaponframe2 * 0.0f);
		}
		// if(vr_npt_frames == 50)
		if (G->vr_npt_frames == 50.0f)
		{
			// VR_Test_Check(vr_np_shots == 1, sprintf("semi-automatic: the trigger held 0.55 s fired %g (want 1)", vr_np_shots));
			t4 = G->vr_np_shots == 1.0f;
			bi::sprintf (qstr::semi_automatic_the_trigger_held_0, G->vr_np_shots);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_npt_slide1 == 1 && VRGetWeaponFrame(cVR_MainHand) == 0,
			t4 = G->vr_npt_slide1 == 1.0f;
			if (QI (t4))
			{
				t5 = E (G->self)->weaponframe;
				t7 = (t5 + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f;
			}
			t4 = t4 && t7;
			// VRGetWeaponFrame(cVR_MainHand)));
			t7 = E (G->self)->weaponframe;
			bi::sprintf (qstr::the_slide_back_after_the_shot, G->vr_npt_slide1, t7 + (E (G->self)->weaponframe2 * 0.0f));
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_NPT_Next();
			qc::VR_NPT_Next ();
		}
		// else if(s == 3)
	}
	else if (s == 3.0f)
	{
		// VR_NPT_Trigger((((vr_npt_frames & 1) != 0) && (vr_np_shots < VR_NailPistol_MagSize())));
		t4 = (float)((int)G->vr_npt_frames & (int)1.0f) != 0.0f;
		if (QI (t4))
		{
			F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
			t9 = G->vr_np_shots < F (OFS_RETURN);
		}
		qc::VR_NPT_Trigger (float (t4 && t9));
		// if(vr_np_shots >= VR_NailPistol_MagSize() && !p.button0 && !vr_npt_trigger)
		F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
		t4 = G->vr_np_shots >= F (OFS_RETURN);
		if (QI (t4))
		{
			t9 = !E (p)->button0;
		}
		t4 = t4 && t9;
		if (t4 && (!G->vr_npt_trigger))
		{
			// VR_Test_Check(vr_np_shots == 12 && vr_np_dry == 0, sprintf("the magazine: %g shots (want 12), %g dry", vr_np_shots,
			t4 = (G->vr_np_shots == 12.0f) && (G->vr_np_dry == 0.0f);
			// vr_np_dry));
			bi::sprintf (qstr::the_magazine_g_shots_want_12, G->vr_np_shots, G->vr_np_dry);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_npt_mingap >= cvar_hget(cvarh_vr_nailpistol_cooldown) - 0.001,
			t4 = qbi::cvar_hget (G->cvarh_vr_nailpistol_cooldown) - 0.00100000005f;
			t4 = G->vr_npt_mingap >= t4;
			// vr_npt_mingap, cvar_hget(cvarh_vr_nailpistol_cooldown), 2 * frametime));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nailpistol_cooldown);
			bi::sprintf (qstr::the_cooldown_the_shortest_gap_3f, G->vr_npt_mingap, F (OFS_RETURN), 2.0f * G->frametime);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_NPT_Next();
			qc::VR_NPT_Next ();
		}
		// else if(s == 4)
	}
	else if (s == 4.0f)
	{
		// VR_NPT_Trigger(((vr_npt_frames >= 12) && (vr_npt_frames <= 14)));
		qc::VR_NPT_Trigger (float (float (G->vr_npt_frames >= 12.0f) && float (G->vr_npt_frames <= 14.0f)));
		// if(vr_npt_frames == 30)
		if (G->vr_npt_frames == 30.0f)
		{
			// VR_Test_Check(vr_np_shots == 12 && vr_np_dry == 1, sprintf("the 13th pull: %g shots, %g dry clicks (want 12, 1)",
			t4 = (G->vr_np_shots == 12.0f) && (G->vr_np_dry == 1.0f);
			// vr_np_shots, vr_np_dry));
			bi::sprintf (qstr::the_13th_pull_g_shots_g, G->vr_np_shots, G->vr_np_dry);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_np_hits == 12, sprintf("hits on the target: %g (want 12)", vr_np_hits));
			t4 = G->vr_np_hits == 12.0f;
			bi::sprintf (qstr::hits_on_the_target_g_want, G->vr_np_hits);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VRGetWeaponClip(cVR_MainHand) == 0 && VRGetWeaponFrame(cVR_MainHand) == 1,
			t4 = qc::VRGetWeaponClip (game::self (), 1.0f) == 0.0f;
			if (QI (t4))
			{
				t9 = E (G->self)->weaponframe;
				t11 = (t9 + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f;
			}
			t4 = t4 && t11;
			// sprintf("empty: clip %g, its slide locked back (frame %g)", VRGetWeaponClip(cVR_MainHand),
			// VRGetWeaponFrame(cVR_MainHand)));
			t11 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			t12 = E (G->self)->weaponframe;
			t15 = t12 + (E (G->self)->weaponframe2 * 0.0f);
			bi::sprintf (qstr::empty_clip_g_its_slide_locked, t11, t15);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// vr_npt_racks0 = vr_np_racks;
			G->vr_npt_racks0 = G->vr_np_racks;
			// vr_npt_walkjit = vr_npt_walkrun = 0;
			G->vr_npt_walkrun = 0.0f;
			G->vr_npt_walkjit = 0.0f;
		}
		// if(vr_npt_frames > 30 && vr_npt_frames <= 130)
		t11 = G->vr_npt_frames <= 130.0f;
		if ((G->vr_npt_frames > 30.0f) && t11)
		{
			// p.velocity_x = (vr_npt_frames & 1) ? 60 : -60;
			if ((float)((int)G->vr_npt_frames & (int)1.0f) != 0.0f)
			{
				ternary_77509 = 60.0f;
			}
			else
			{
				ternary_77509 = -60.0f;
			}
			QSETF (p, fld::velocity, 771271, ternary_77509);
			// p.velocity_y = 0;
			QSETF (p, fld::velocity_y, 771273, 0.0f);
			// if(p.frame >= 6 && p.frame <= 11) vr_npt_walkrun++; // ($rockrun1..6: the run animation)
			t4 = E (p)->frame >= 6.0f;
			if (QI (t4))
			{
				t11 = E (p)->frame <= 11.0f;
			}
			if (t4 && t11)
			{
				G->vr_npt_walkrun = G->vr_npt_walkrun + 1.0f;
			}
			// if(vr_npt_frames > 31 && VRGetWeaponFrame(cVR_MainHand) != 1) vr_npt_walkjit++;
			t4 = G->vr_npt_frames > 31.0f;
			if (QI (t4))
			{
				t11 = E (G->self)->weaponframe;
				t15 = (t11 + (E (G->self)->weaponframe2 * 0.0f)) != 1.0f;
			}
			if (t4 && t15)
			{
				G->vr_npt_walkjit = G->vr_npt_walkjit + 1.0f;
			}
			// if(vr_npt_frames == 131)
		}
		if (G->vr_npt_frames == 131.0f)
		{
			// p.velocity = '0 0 0';
			QSETV3 (p, fld::velocity, 771296, glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_Test_Check(vr_npt_walkrun > 50 && vr_npt_walkjit == 0, sprintf(
			t4 = (G->vr_npt_walkrun > 50.0f) && (G->vr_npt_walkjit == 0.0f);
			// vr_npt_walkjit, vr_npt_walkrun));
			bi::sprintf (qstr::walking_empty_the_slide_off_its, G->vr_npt_walkjit, G->vr_npt_walkrun);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// float want4 = VR_NPT_ScreenRides() ? cvar_hget(cvarh_vr_nailpistol_slide_travel) : 0;
			t4 = qc::VR_NPT_ScreenRides () != 0.0f;
			if (QI (t4))
			{
				t4 = qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_travel);
				ternary_77511 = t4;
			}
			else
			{
				ternary_77511 = 0.0f;
			}
			want4 = ternary_77511;
			// VR_Test_Check(fabs(cvar_hget(cvarh_vr_np_seen_screen) - want4) < 0.02, sprintf(
			t4 = qbi::fabs (qbi::cvar_hget (G->cvarh_vr_np_seen_screen) - want4) < 0.0199999996f;
			// "locked back: the ammo screen moved %.3f units with the slide (want %.3f)", cvar_hget(cvarh_vr_np_seen_screen), want4));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_screen);
			bi::sprintf (qstr::locked_back_the_ammo_screen_moved, F (OFS_RETURN), want4);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_NPT_Next();
			qc::VR_NPT_Next ();
		}
		// else if(s == 5)
	}
	else if (s == 5.0f)
	{
		// entity m = VR_Reload_Eject(p, cVR_MainHand, '0 0 0', -1, "nptest");
		m = qc::VR_Reload_Eject (Ent (p), qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, qstr::nptest).ofs ();
		// VR_Test_Check(m != world && m.vr_ammo_count == 0 && m.model == "progs/vr_mag_npistol.mdl" && !VR_Reload_MagIn(p,
		t4 = m != G->world.ofs ();
		if (QI (t4))
		{
			t15 = E (m)->vr_ammo_count == 0.0f;
		}
		t4 = t4 && t15;
		if (QI (t4))
		{
			t15 = QCPP_SEQ (E (m)->model, qstr::progs_vr_mag_npistol_mdl);
		}
		t4 = t4 && t15;
		if (QI (t4))
		{
			// cVR_MainHand), sprintf("ejected: an empty magazine (%s, %g) out, none in", m.model, m.vr_ammo_count));
			t15 = !qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand);
		}
		t4 = t4 && t15;
		bi::sprintf (qstr::ejected_an_empty_magazine_s_g, E (m)->model.bits (), E (m)->vr_ammo_count);
		qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
		// if(m) { remove(m); }
		if (m)
		{
			bi::remove (Ent (m));
		}
		// if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
		t16 = E (p)->weapon2;
		if (((E (p)->weapon * 0.0f) + t16) != 0.0f)
		{
			qc::VRGiveEntWeapon (Ent (p), 0.0f, 0.0f, 0.0f, 0.0f);
		}
		// float before = p.ammo_nails;
		before = E (p)->ammo_nails;
		// p.offhandpos = p.ammopouchpos - p.ammopouchy * 0.5;
		QSETV3 (p, fld::offhandpos, 771386, E (p)->ammopouchpos - (E (p)->ammopouchy * 0.5f));
		// VR_Reload_Take(cVR_OffHand);
		qc::VR_Reload_Take (qk::cVR_OffHand);
		// entity r = VR_Carry_Held(p, cVR_OffHand);
		r = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
		// VR_Test_Check(r != world && r.vr_ammo_wid == WID_NAILPISTOL && r.vr_ammo_count == 12 && p.ammo_nails == before - 12,
		t17 = QI (r != G->world.ofs ());
		if (t17)
		{
			t18 = E (r)->vr_ammo_wid == 29.0f;
		}
		t17 = QI (QF (t17) && t18);
		if (t17)
		{
			t18 = E (r)->vr_ammo_count == 12.0f;
		}
		t17 = QI (QF (t17) && t18);
		if (t17)
		{
			t18 = E (p)->ammo_nails == (before - 12.0f);
		}
		t17 = QI (QF (t17) && t18);
		// sprintf("from the pouch: a magazine of %g (want 12), nails %g -> %g", r.vr_ammo_count, before, p.ammo_nails));
		bi::sprintf (qstr::from_the_pouch_a_magazine_of, E (r)->vr_ammo_count, before, E (p)->ammo_nails);
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		// float d = vlen(p.loadportpos - VRGetEntHandPos(p, cVR_MainHand));
		d = qbi::vlen (E (p)->loadportpos - ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f)));
		// VR_Test_Check(p.loadportpos != '0 0 0' && d < 16, sprintf("the engine's well on the grip: %.1f units from the hand", d));
		t17 = QI (qvne (E (p)->loadportpos, glm::vec3 (0.0f, 0.0f, 0.0f)) && (d < 16.0f));
		bi::sprintf (qstr::the_engine_s_well_on_the, d);
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		// if(r) { VR_Reload_MagAtWell(cVR_OffHand, r); }
		if (r)
		{
			qc::VR_Reload_MagAtWell (qk::cVR_OffHand, Ent (r));
		}
		// VR_Test_Check(VR_Reload_MagIn(p, cVR_MainHand) && VRGetWeaponClip(cVR_MainHand) == 12 &&
		t17 = QI (qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand));
		t18 = QF (t17) != 0.0f;
		if (QI (t18))
		{
			t18 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 12.0f;
		}
		t17 = QI (QF (t17) && t18);
		if (t17)
		{
			// VR_Carry_Held(p, cVR_OffHand) == world, sprintf("slapped in: clip %g, the hand empty", VRGetWeaponClip(cVR_MainHand)));
			I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
			t18 = I (OFS_RETURN) == G->world.ofs ();
		}
		t17 = QI (QF (t17) && t18);
		F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		bi::sprintf (qstr::slapped_in_clip_g_the_hand, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		// float vb5 = p.vrbits0;
		vb5 = E (p)->vrbits0;
		// float pullWas = cvar_hget(cvarh_vr_nailpistol_mag_pull);
		pullWas = bi::hostpref (G->cvarh_vr_nailpistol_mag_pull);
		// entity os5 = self;
		os5_77518 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// float pulled = 0;
		pulled = 0.0f;
		// for(k5 = 0; k5 < 2; k5++)
		k5 = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(k5 < 2.0f))
				break;
			// cvar_set("vr_nailpistol_mag_pull", k5 ? "1" : "0");
			if (k5 != 0.0f)
			{
				ternary_77521 = qstr::n1.id ();
			}
			else
			{
				ternary_77521 = qstr::n0.id ();
			}
			bi::cvar_set (qstr::vr_nailpistol_mag_pull, Str (ternary_77521));
			// p.vrbits0 = (vb5 | QVR_VRBITS0_OFFHAND_GRABBING);
			QSETF (p, fld::vrbits0, 771482, (float)((int)vb5 | (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
			// p.vr_mag_pull = (p.vr_mag_pull | 1);
			t18 = QF (QCPP_ADDRESS (p, fld::vr_mag_pull, 771486));
			QCPP_STOREP (QI (t18), QI ((float)((int)E (p)->vr_mag_pull | (int)1.0f)));
			// p.vr_mag_pull_apart0 = -1000;
			QSETF (p, fld::vr_mag_pull_apart0, 771488, -1000.0f);
			// VR_Reload_MagFrame(cVR_OffHand);
			qc::VR_Reload_MagFrame (qk::cVR_OffHand);
			// if(!k5)
			if (!QI (k5))
			{
				// VR_Test_Check(VR_Reload_MagIn(p, cVR_MainHand) && (VRGetWeaponClip(cVR_MainHand) == 12),
				t17 = QI (qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand));
				t18 = QF (t17) != 0.0f;
				if (QI (t18))
				{
					t18 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 12.0f;
				}
				t17 = QI (QF (t17) && t18);
				// VR_Reload_MagIn(p, cVR_MainHand), VRGetWeaponClip(cVR_MainHand)));
				F (OFS_RETURN) = qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand);
				t18 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				bi::sprintf (qstr::pulled_off_by_hand_the_magazine, t18, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
				// else
				// pulled = ((!VR_Reload_MagIn(p, cVR_MainHand)) && (VR_Carry_Held(p, cVR_OffHand) != world));
			}
			else
			{
				t17 = QI (!qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand));
				if (t17)
				{
					I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					t18 = I (OFS_RETURN) != G->world.ofs ();
				}
				pulled = QF (t17) && t18;
				// VR_Test_Check(pulled, "vr_nailpistol_mag_pull 1: pulled off by hand, it comes out into the hand");
				qc::VR_Test_Check (pulled, qstr::vr_nailpistol_mag_pull_1_pulled);
				// }
			}
			k5 = k5 + 1.0f;
		}
		// p.vrbits0 = vb5;
		QSETF (p, fld::vrbits0, 771532, vb5);
		// p.vr_mag_pull = 0;
		QSETF (p, fld::vr_mag_pull, 771534, 0.0f);
		// self = os5;
		G->self = Ent (os5_77518);
		// cvar_set("vr_nailpistol_mag_pull", ftos(pullWas));
		bi::cvar_set (qstr::vr_nailpistol_mag_pull, Str (QI (bi::ftos (pullWas).bits ())));
		// if(pulled) { VR_Reload_MagAtWell(cVR_OffHand, VR_Carry_Held(p, cVR_OffHand)); }
		if (pulled != 0.0f)
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
			qc::VR_Reload_MagAtWell (qk::cVR_OffHand, Ent (QI (F (OFS_RETURN))));
		}
		// VR_Test_Check(VR_Reload_MagIn(p, cVR_MainHand) && (VRGetWeaponClip(cVR_MainHand) == 12),
		t17 = QI (qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand));
		t18 = QF (t17) != 0.0f;
		if (QI (t18))
		{
			t18 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 12.0f;
		}
		t17 = QI (QF (t17) && t18);
		// sprintf("seated again: clip %g", VRGetWeaponClip(cVR_MainHand)));
		F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		bi::sprintf (qstr::seated_again_clip_g, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		// VR_NPT_Next();
		qc::VR_NPT_Next ();
		// else if(s == 6)
	}
	else if (s == 6.0f)
	{
		// VR_NPT_Trigger(vr_npt_frames == 3);
		qc::VR_NPT_Trigger (float (G->vr_npt_frames == 3.0f));
		// if(vr_npt_frames == 2)
		if (G->vr_npt_frames == 2.0f)
		{
			// VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 0, sprintf("the slide home, loaded (frame %g)",
			t17 = QI (E (G->self)->weaponframe);
			t19 = (QF (t17) + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f;
			// VRGetWeaponFrame(cVR_MainHand)));
			t20 = E (G->self)->weaponframe;
			bi::sprintf (qstr::the_slide_home_loaded_frame_g, t20 + (E (G->self)->weaponframe2 * 0.0f));
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_np_racks == 1 && vr_npt_racks0 == 0, sprintf("re-racked by the new magazine: %g racks (want 1; "
			t22 = G->vr_npt_racks0 == 0.0f;
			t19 = (G->vr_np_racks == 1.0f) && t22;
			// "%g before it, want 0)", vr_np_racks, vr_npt_racks0));
			bi::sprintf (qstr::re_racked_by_the_new_magazine, G->vr_np_racks, G->vr_npt_racks0);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
		}
		// if(vr_npt_frames == 20)
		if (G->vr_npt_frames == 20.0f)
		{
			// VR_Test_Check(vr_np_shots == 13 && VRGetWeaponClip(cVR_MainHand) == 11,
			t19 = G->vr_np_shots == 13.0f;
			if (QI (t19))
			{
				t22 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 11.0f;
			}
			t19 = t19 && t22;
			// sprintf("a shot from the new magazine: %g shots, clip %g", vr_np_shots, VRGetWeaponClip(cVR_MainHand)));
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::a_shot_from_the_new_magazine, G->vr_np_shots, F (OFS_RETURN));
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(fabs(cvar_hget(cvarh_vr_np_seen_screen)) < 0.02, sprintf(
			t19 = qbi::fabs (qbi::cvar_hget (G->cvarh_vr_np_seen_screen)) < 0.0199999996f;
			// "the slide home after it: the ammo screen moved %.3f units (want 0)", cvar_hget(cvarh_vr_np_seen_screen)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_screen);
			bi::sprintf (qstr::the_slide_home_after_it_the, F (OFS_RETURN));
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			// remove(vr_np_target);
			bi::remove (G->vr_np_target);
			// vr_np_target = world;
			G->vr_np_target = G->world;
			// entity sp = find(world, classname, "spike");
			sp = bi::find (G->world, fld::classname, qstr::spike).ofs ();
			// while(sp)
			for (;;)
			{
				QCPP_LOOP ();
				if (!sp)
					break;
				// entity nx = find(sp, classname, "spike");
				nx = bi::find (Ent (sp), fld::classname, qstr::spike).ofs ();
				// if(sp.owner == p) remove(sp);
				if (E (sp)->owner.ofs () == p)
				{
					bi::remove (Ent (sp));
				}
				// sp = nx;
				sp = nx;
			}
			// }
			// vr_npt_g = VR_NPT_Grunt(256, -1, 0);
			G->vr_npt_g = qc::VR_NPT_Grunt (256.0f, -1.0f, 0.0f);
			// vr_npt_n = 0;
			G->vr_npt_n = 0.0f;
			// VR_NPT_Next();
			qc::VR_NPT_Next ();
		}
		// else if(s == 7 || s == 8)
	}
	else
	{
		t22 = s == 8.0f;
		if ((s == 7.0f) || t22)
		{
			// entity g = vr_npt_g;
			g_ = G->vr_npt_g.ofs ();
			// float alive = (g.health > 0 && g.deadflag == DEAD_NO);
			t19 = E (g_)->health > 0.0f;
			if (QI (t19))
			{
				t22 = E (g_)->deadflag == qk::DEAD_NO;
			}
			alive = t19 && t22;
			// if(vr_npt_frames == 1)
			if (G->vr_npt_frames == 1.0f)
			{
				// dprint(sprintf("nptest: %s, health %g\n", g.classname, g.health));
				bi::dprint (bi::sprintf (qstr::nptest_s_health_g_nl, E (g_)->classname.bits (), E (g_)->health));
			}
			// if(alive && vr_npt_n < 8 && (vr_npt_frames % 6) == 2)
			t19 = alive && (G->vr_npt_n < 8.0f);
			if (QI (t19))
			{
				t22 = qc::mod (G->vr_npt_frames, 6.0f) == 2.0f;
			}
			if (t19 && t22)
			{
				// vr_np_hits = 0;
				G->vr_np_hits = 0.0f;
				// VR_NPT_NailAt(g, s == 7 ? 24 : 6);
				if (s == 7.0f)
				{
					ternary_77526 = 24.0f;
				}
				else
				{
					ternary_77526 = 6.0f;
				}
				qc::VR_NPT_NailAt (Ent (g_), ternary_77526);
				// vr_npt_n++;
				G->vr_npt_n = G->vr_npt_n + 1.0f;
			}
			// if(!alive || (vr_npt_n >= 8 && (vr_npt_frames % 6) == 5))
			t19 = !alive;
			if (!QI (t19))
			{
				t22 = G->vr_npt_n >= 8.0f;
				if (QI (t22))
				{
					t23 = qc::mod (G->vr_npt_frames, 6.0f) == 5.0f;
				}
				t22 = t22 && t23;
			}
			if (t19 || t22)
			{
				// if(s == 7)
				if (s == 7.0f)
				{
					// VR_Test_Check(!alive && vr_npt_n == 2 && vr_np_lastfactor > 1.4,
					t19 = (!alive) && (G->vr_npt_n == 2.0f);
					t19 = t19 && (G->vr_np_lastfactor > 1.39999998f);
					// sprintf("headshots: the grunt died to %g (want 2), the last x%.2f", vr_npt_n, vr_np_lastfactor));
					bi::sprintf (qstr::headshots_the_grunt_died_to_g, G->vr_npt_n, G->vr_np_lastfactor);
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					// vr_npt_g = VR_NPT_Grunt(360, -1, 0);
					G->vr_npt_g = qc::VR_NPT_Grunt (360.0f, -1.0f, 0.0f);
					// else
					// VR_Test_Check(!alive && (vr_npt_n == 3 || vr_npt_n == 4) && fabs(vr_np_lastfactor - 1) < 0.01,
				}
				else
				{
					t19 = !alive;
					if (QI (t19))
					{
						t22 = (G->vr_npt_n == 3.0f) || (G->vr_npt_n == 4.0f);
					}
					t19 = t19 && t22;
					if (QI (t19))
					{
						t22 = qbi::fabs (G->vr_np_lastfactor - 1.0f) < 0.00999999978f;
					}
					t19 = t19 && t22;
					// sprintf("body shots: the grunt died to %g (want 3-4), the last x%.2f", vr_npt_n, vr_np_lastfactor));
					bi::sprintf (qstr::body_shots_the_grunt_died_to, G->vr_npt_n, G->vr_np_lastfactor);
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					// vr_npt_g = VR_NPT_Grunt(400, WID_NAILPISTOL, 0);
					G->vr_npt_g = qc::VR_NPT_Grunt (400.0f, 29.0f, 0.0f);
					// vr_npt_n = 0;
				}
				G->vr_npt_n = 0.0f;
				// VR_NPT_Next();
				qc::VR_NPT_Next ();
			}
			// else if(s == 9 || s == 10)
		}
		else
		{
			t22 = s == 10.0f;
			if ((s == 9.0f) || t22)
			{
				// entity a = vr_npt_g;
				a = G->vr_npt_g.ofs ();
				// if(vr_npt_frames == 2)
				if (G->vr_npt_frames == 2.0f)
				{
					// self = a;
					G->self = Ent (a);
					// a.enemy = p;
					QSETI (a, fld::enemy, 771766, p);
					// float n0 = VR_NPT_Spikes(a);
					n0 = qc::VR_NPT_Spikes (Ent (a));
					// if(a.vr_ag_prop) { a.vr_ag_prop.weaponinst.wi_clip = 12; VR_AG_ShootProp(a.vr_ag_prop); }
					if (E (a)->vr_ag_prop)
					{
						t22 = QF (QCPP_ADDRESS (E (E (a)->vr_ag_prop)->weaponinst, fld::wi_clip, 771775));
						QCPP_STOREP (QI (t22), I (676));
						qc::VR_AG_ShootProp (E (a)->vr_ag_prop);
					}
					// float n1 = VR_NPT_Spikes(a);
					n1 = qc::VR_NPT_Spikes (Ent (a));
					// if(a.vr_ag_prop2) { a.vr_ag_prop2.weaponinst.wi_clip = 12; VR_AG_ShootProp(a.vr_ag_prop2); }
					if (E (a)->vr_ag_prop2)
					{
						t22 = QF (QCPP_ADDRESS (E (E (a)->vr_ag_prop2)->weaponinst, fld::wi_clip, 771786));
						QCPP_STOREP (QI (t22), I (676));
						qc::VR_AG_ShootProp (E (a)->vr_ag_prop2);
					}
					// float n2 = VR_NPT_Spikes(a);
					n2 = qc::VR_NPT_Spikes (Ent (a));
					// self = p;
					G->self = Ent (p);
					// if(s == 9)
					if (s == 9.0f)
					{
						// VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.weapon == WID_NAILPISTOL && n1 - n0 == 1,
						t19 = E (a)->vr_ag_prop.bits ();
						if (QI (t19))
						{
							t22 = E (E (a)->vr_ag_prop)->weapon == 29.0f;
						}
						t19 = (t19 && t22) && (n1 - n0) == 1.0f;
						// sprintf("an armed grunt's nail pistol (%s): %g nails fired", a.vr_ag_prop ? a.vr_ag_prop.netname : "none",
						if (E (a)->vr_ag_prop)
						{
							ternary_77531 = E (E (a)->vr_ag_prop)->netname.id ();
						}
						else
						{
							ternary_77531 = qstr::none.id ();
							// n1 - n0));
						}
						t22 = n1 - n0;
						bi::sprintf (qstr::an_armed_grunt_s_nail_pistol, ternary_77531, t22);
						qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
						// VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.frame == 1 && a.vr_ag_prop.vr_np_slide > time,
						t19 = E (a)->vr_ag_prop.bits ();
						if (QI (t19))
						{
							t22 = E (E (a)->vr_ag_prop)->frame == 1.0f;
						}
						t19 = t19 && t22;
						if (QI (t19))
						{
							t22 = E (E (a)->vr_ag_prop)->vr_np_slide > G->time;
						}
						t19 = t19 && t22;
						// sprintf("the armed grunt's slide back after its shot (its frame %g)", a.vr_ag_prop ? a.vr_ag_prop.frame : -1));
						if (E (a)->vr_ag_prop)
						{
							ternary_77532 = E (E (a)->vr_ag_prop)->frame;
						}
						else
						{
							ternary_77532 = -1.0f;
						}
						bi::sprintf (qstr::the_armed_grunt_s_slide_back, ternary_77532);
						qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
						// VR_AGT_Remove(a);
						qc::VR_AGT_Remove (Ent (a));
						// vr_npt_g = VR_NPT_Grunt(400, WID_NAILPISTOL, WID_NAILPISTOL);
						G->vr_npt_g = qc::VR_NPT_Grunt (400.0f, 29.0f, 29.0f);
						// VR_NPT_Next();
						qc::VR_NPT_Next ();
						// else
						// VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop2 && a.vr_ag_prop2.weapon == WID_NAILPISTOL && n1 - n0 == 1 &&
					}
					else
					{
						t22 = E (a)->vr_ag_prop2.bits ();
						t19 = E (a)->vr_ag_prop.bits () && t22;
						if (QI (t19))
						{
							t22 = E (E (a)->vr_ag_prop2)->weapon == 29.0f;
						}
						t19 = t19 && t22;
						if (QI (t19))
						{
							t22 = (n1 - n0) == 1.0f;
						}
						t19 = t19 && t22;
						if (QI (t19))
						{
							// n2 - n1 == 1, sprintf("a pair of nail pistols: held %g, %g nails right, %g left", a.vr_ag_prop2 != world,
							t22 = (n2 - n1) == 1.0f;
						}
						t19 = t19 && t22;
						// n1 - n0, n2 - n1));
						bi::sprintf (qstr::a_pair_of_nail_pistols_held, float (E (a)->vr_ag_prop2 != G->world), n1 - n0, n2 - n1);
						qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
						// VR_AGT_RemovePair(a);
						qc::VR_AGT_RemovePair (Ent (a));
						// VR_NPT_Next();
						qc::VR_NPT_Next ();
						// else if(s == 11)
					}
				}
			}
			else if (s == 11.0f)
			{
				// if(vr_npt_frames == 1)
				if (G->vr_npt_frames == 1.0f)
				{
					// vr_npt_h3 = p.holsterweapon3; vr_npt_h3f = p.holsterweaponflags3; vr_npt_h3i = p.holsterweaponinst3;
					G->vr_npt_h3 = E (p)->holsterweapon3;
					G->vr_npt_h3f = E (p)->holsterweaponflags3;
					G->vr_npt_h3i = E (p)->holsterweaponinst3;
					// vr_npt_h3m = p.holsterweaponmodel3;
					G->vr_npt_h3m = E (p)->holsterweaponmodel3;
					// vr_npt_h5 = p.holsterweapon5; vr_npt_h5f = p.holsterweaponflags5; vr_npt_h5i = p.holsterweaponinst5;
					G->vr_npt_h5 = E (p)->holsterweapon5;
					G->vr_npt_h5f = E (p)->holsterweaponflags5;
					G->vr_npt_h5i = E (p)->holsterweaponinst5;
					// vr_npt_h5m = p.holsterweaponmodel5;
					G->vr_npt_h5m = E (p)->holsterweaponmodel5;
					// VR_NPT_EmptyShow(p);
					qc::VR_NPT_EmptyShow (Ent (p));
				}
				// if(vr_npt_frames == 8)
				if (G->vr_npt_frames == 8.0f)
				{
					// VR_Test_Check(cvar_hget(cvarh_vr_np_seen_holster) == 101, sprintf("holstered: the empty one drawn locked back, the "
					t19 = qbi::cvar_hget (G->cvarh_vr_np_seen_holster) == 101.0f;
					// "loaded one closed (seen %g: locked + 100 x closed, want 101)", cvar_hget(cvarh_vr_np_seen_holster)));
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_holster);
					bi::sprintf (qstr::holstered_the_empty_one_drawn_locked, F (OFS_RETURN));
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					// VR_Test_Check(vr_npt_prop_empty && vr_npt_prop_loaded && cvar_hget(cvarh_vr_np_seen_prop) == 101, sprintf("lying "
					t19 = (G->vr_npt_prop_empty.bits () && G->vr_npt_prop_loaded.bits ()) &&
					      qbi::cvar_hget (G->cvarh_vr_np_seen_prop) == 101.0f;
					// "about: the empty one drawn locked back, the loaded one closed (seen %g, want 101)", cvar_hget(cvarh_vr_np_seen_prop)));
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_prop);
					bi::sprintf (qstr::lying_about_the_empty_one_drawn, F (OFS_RETURN));
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					// if(vr_npt_prop_empty) { remove(vr_npt_prop_empty); vr_npt_prop_empty = world; }
					if (G->vr_npt_prop_empty)
					{
						bi::remove (G->vr_npt_prop_empty);
						G->vr_npt_prop_empty = G->world;
					}
					// if(vr_npt_prop_loaded) { remove(vr_npt_prop_loaded); vr_npt_prop_loaded = world; }
					if (G->vr_npt_prop_loaded)
					{
						bi::remove (G->vr_npt_prop_loaded);
						G->vr_npt_prop_loaded = G->world;
					}
					// p.holsterweapon3 = vr_npt_h3; p.holsterweaponflags3 = vr_npt_h3f; p.holsterweaponinst3 = vr_npt_h3i;
					QSETF (p, fld::holsterweapon3, 771933, G->vr_npt_h3);
					QSETF (p, fld::holsterweaponflags3, 771935, G->vr_npt_h3f);
					QSETI (p, fld::holsterweaponinst3, 771937, G->vr_npt_h3i);
					// p.holsterweaponmodel3 = vr_npt_h3m;
					QSETI (p, fld::holsterweaponmodel3, 771939, G->vr_npt_h3m);
					// p.holsterweapon5 = vr_npt_h5; p.holsterweaponflags5 = vr_npt_h5f; p.holsterweaponinst5 = vr_npt_h5i;
					QSETF (p, fld::holsterweapon5, 771941, G->vr_npt_h5);
					QSETF (p, fld::holsterweaponflags5, 771943, G->vr_npt_h5f);
					QSETI (p, fld::holsterweaponinst5, 771945, G->vr_npt_h5i);
					// p.holsterweaponmodel5 = vr_npt_h5m;
					QSETI (p, fld::holsterweaponmodel5, 771947, G->vr_npt_h5m);
					// VRGiveEntWeapon(p, cVR_MainHand, WID_NAILPISTOL, 0, VR_NailPistol_MagSize());
					F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
					qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 29.0f, 0.0f, F (OFS_RETURN));
					// W_SetCurrentAmmoFor(cVR_MainHand);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
					// VR_NPT_Next();
					qc::VR_NPT_Next ();
				}
				// else if(s == 12)
			}
			else if (s == 12.0f)
			{
				// float m = floor((vr_npt_frames - 1) / 8);
				m_77533 = qbi::floor ((G->vr_npt_frames - 1.0f) / 8.0f);
				// float ph = (vr_npt_frames - 1) - m * 8;
				ph = (G->vr_npt_frames - 1.0f) - (m_77533 * 8.0f);
				// if(m >= 4)
				if (m_77533 >= 4.0f)
				{
					// cvar_set("vr_reload_mode_npistol", "3");
					bi::cvar_set (qstr::vr_reload_mode_npistol, qstr::n3);
					// p.ammo_nails = 100;
					QSETF (p, fld::ammo_nails, 771974, 100.0f);
					// VR_NPT_Next();
					qc::VR_NPT_Next ();
					// self = os;
					G->self = Ent (os);
					// return;
					QCPP_LEAVE ();
					return;
				}
				// if(ph == 0)
				switch (qcpp_case (ph))
				{
					case 0:
						// cvar_set("vr_reload_mode_npistol", ftos(m));
						bi::cvar_set (qstr::vr_reload_mode_npistol, Str (QI (bi::ftos (m_77533).bits ())));
						// if(m == 0) { p.ammo_nails = 0; } else { p.ammo_nails = 100; VRSetEntWeaponClip(p, cVR_MainHand, 0); }
						if (m_77533 == 0.0f)
						{
							QSETF (p, fld::ammo_nails, 771988, 0.0f);
						}
						else
						{
							QSETF (p, fld::ammo_nails, 771991, 100.0f);
							qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 0.0f);
							// W_SetCurrentAmmoFor(cVR_MainHand);
						}
						qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
						// else if(ph == 3)
						break;
					case 3:
						// VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("reload mode %g: emptied, locked back (frame %g)", m,
						t19 = E (G->self)->weaponframe;
						t23 = (t19 + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f;
						// VRGetWeaponFrame(cVR_MainHand)));
						t24 = E (G->self)->weaponframe;
						bi::sprintf (qstr::reload_mode_g_emptied_locked_back,
						             m_77533,
						             t24 + (E (G->self)->weaponframe2 * 0.0f));
						qc::VR_Test_Check (t23, Str (QI (F (OFS_RETURN))));
						// vr_npt_racks0 = vr_np_racks;
						G->vr_npt_racks0 = G->vr_np_racks;
						// if(m == 0) { p.ammo_nails = 50; } else { VRSetEntWeaponClip(p, cVR_MainHand, VR_NailPistol_MagSize()); }
						if (m_77533 == 0.0f)
						{
							QSETF (p, fld::ammo_nails, 772023, 50.0f);
						}
						else
						{
							F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
							qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, F (OFS_RETURN));
							// W_SetCurrentAmmoFor(cVR_MainHand);
						}
						qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
						// else if(ph == 6)
						break;
					case 6:
						// VR_Test_Check(vr_np_racks == vr_npt_racks0 + 1 && VRGetWeaponFrame(cVR_MainHand) == 0, sprintf(
						t23 = G->vr_np_racks == (G->vr_npt_racks0 + 1.0f);
						if (QI (t23))
						{
							t26 = E (G->self)->weaponframe;
							t28 = (t26 + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f;
						}
						t23 = t23 && t28;
						// "reload mode %g: loaded again, re-racked (%g racks, want 1; frame %g)", m, vr_np_racks - vr_npt_racks0,
						// VRGetWeaponFrame(cVR_MainHand)));
						t29 = E (G->self)->weaponframe;
						bi::sprintf (qstr::reload_mode_g_loaded_again_re,
						             m_77533,
						             G->vr_np_racks - G->vr_npt_racks0,
						             t29 + (E (G->self)->weaponframe2 * 0.0f));
						qc::VR_Test_Check (t23, Str (QI (F (OFS_RETURN))));
						// dprint(sprintf("nptest: the rack in reload mode %g\n", m));
						bi::dprint (bi::sprintf (qstr::nptest_the_rack_in_reload_mode, m_77533));
						break;
				}
				// else if(s == 13)
			}
			else if (s == 13.0f)
			{
				// float f = vr_npt_frames;
				f = G->vr_npt_frames;
				// if(f == 1)
				if (f == 1.0f)
				{
					// localcmd("tune vr_nailpistol_slide_delay 0.25\n");
					bi::localcmd (qstr::tune_vr_nailpistol_slide_delay_0_2);
					// VRSetEntWeaponClip(p, cVR_MainHand, 0);
					qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 0.0f);
					// W_SetCurrentAmmoFor(cVR_MainHand);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
					// vr_npt_rackf = 0;
					G->vr_npt_rackf = 0.0f;
					// else if(f == 4)
				}
				else if (f == 4.0f)
				{
					// VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("delay: emptied, locked back (frame %g)",
					t23 = E (G->self)->weaponframe;
					t31 = (t23 + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f;
					// VRGetWeaponFrame(cVR_MainHand)));
					t32 = E (G->self)->weaponframe;
					bi::sprintf (qstr::delay_emptied_locked_back_frame_g, t32 + (E (G->self)->weaponframe2 * 0.0f));
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
					// vr_npt_racks0 = vr_np_racks;
					G->vr_npt_racks0 = G->vr_np_racks;
					// vr_npt_shots0 = vr_np_shots;
					G->vr_npt_shots0 = G->vr_np_shots;
					// vr_npt_dry0 = vr_np_dry;
					G->vr_npt_dry0 = G->vr_np_dry;
					// VRSetEntWeaponClip(p, cVR_MainHand, VR_NailPistol_MagSize());
					F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
					qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, F (OFS_RETURN));
					// W_SetCurrentAmmoFor(cVR_MainHand);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
					// else if(f > 4 && vr_npt_rackf == 0 && vr_np_racks > vr_npt_racks0)
				}
				else
				{
					t31 = (f > 4.0f) && (G->vr_npt_rackf == 0.0f);
					if (t31 && (G->vr_np_racks > G->vr_npt_racks0))
					{
						// vr_npt_rackf = f;
						G->vr_npt_rackf = f;
					}
					// if(f == 7) { VR_NPT_Trigger(1); }
				}
				if (f == 7.0f)
				{
					qc::VR_NPT_Trigger (1.0f);
				}
				// if(f == 9) { VR_NPT_Trigger(0); }
				if (f == 9.0f)
				{
					qc::VR_NPT_Trigger (0.0f);
				}
				// if(f == 14)
				if (f == 14.0f)
				{
					// VR_Test_Check(vr_np_racks == vr_npt_racks0 && vr_np_shots == vr_npt_shots0 && vr_np_dry == vr_npt_dry0 &&
					t31 = (G->vr_np_racks == G->vr_npt_racks0) && (G->vr_np_shots == G->vr_npt_shots0);
					t31 = t31 && (G->vr_np_dry == G->vr_npt_dry0);
					if (QI (t31))
					{
						// VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("delay: 0.19 s after the seat, still locked back (frame %g), "
						t34 = E (G->self)->weaponframe;
						t36 = (t34 + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f;
					}
					t31 = t31 && t36;
					// "%g racks, a pull fired %g shots, %g dry clicks (want 0, 0, 0)", VRGetWeaponFrame(cVR_MainHand),
					t36 = E (G->self)->weaponframe;
					t39 = t36 + (E (G->self)->weaponframe2 * 0.0f);
					// vr_np_racks - vr_npt_racks0, vr_np_shots - vr_npt_shots0, vr_np_dry - vr_npt_dry0));
					t40 = G->vr_np_shots - G->vr_npt_shots0;
					bi::sprintf (qstr::delay_0_19_s_after_the,
					             t39,
					             G->vr_np_racks - G->vr_npt_racks0,
					             t40,
					             G->vr_np_dry - G->vr_npt_dry0);
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
				}
				// if(f == 30)
				if (f == 30.0f)
				{
					// VR_Test_Check(vr_np_racks == vr_npt_racks0 + 1 && VRGetWeaponFrame(cVR_MainHand) == 0 && vr_npt_rackf >= 21 &&
					t31 = G->vr_np_racks == (G->vr_npt_racks0 + 1.0f);
					if (QI (t31))
					{
						t38 = E (G->self)->weaponframe;
						t40 = (t38 + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f;
					}
					t31 = t31 && t40;
					t31 = t31 && (G->vr_npt_rackf >= 21.0f);
					// vr_npt_rackf <= 24, sprintf("delay: racked once at frame %g (seated at 4; want 0.25 s = 18 frames later, "
					t31 = t31 && (G->vr_npt_rackf <= 24.0f);
					// "21-24), slide frame %g", vr_npt_rackf, VRGetWeaponFrame(cVR_MainHand)));
					t40 = E (G->self)->weaponframe;
					bi::sprintf (qstr::delay_racked_once_at_frame_g,
					             G->vr_npt_rackf,
					             t40 + (E (G->self)->weaponframe2 * 0.0f));
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
				}
				// if(f == 32) { VR_NPT_Trigger(1); }
				if (f == 32.0f)
				{
					qc::VR_NPT_Trigger (1.0f);
				}
				// if(f == 40)
				if (f == 40.0f)
				{
					// VR_Test_Check(vr_np_shots == vr_npt_shots0 + 1, sprintf("delay: fires once closed (%g shots, want 1)",
					t31 = G->vr_np_shots == (G->vr_npt_shots0 + 1.0f);
					// vr_np_shots - vr_npt_shots0));
					bi::sprintf (qstr::delay_fires_once_closed_g_shots, G->vr_np_shots - G->vr_npt_shots0);
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
					// self = os;
					G->self = Ent (os);
					// VR_NPT_End();
					qc::VR_NPT_End ();
					// return;
					QCPP_LEAVE ();
					return;
				}
				// self = os;
			}
		}
	}
	G->self = Ent (os);
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_NPT_ScreenRides ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NPT_ScreenRides ();
}
void VR_NPT_Freeze ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPT_Freeze (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NPT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPT_End ();
	QCPP_DONEG ();
}
void VR_NPT_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPT_Next ();
	QCPP_DONEG ();
}
void VR_NPT_EmptyShow ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPT_EmptyShow (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_NPT_Trigger ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPT_Trigger (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NPT_Target ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPT_Target (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NPT_Grunt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_NPT_Grunt (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_NPT_NailAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPT_NailAt (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_NPT_Spikes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NPT_Spikes (Ent (I (OFS_PARM0)));
}
void VR_NPA_Pose ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_NPA_Pose (F (OFS_PARM0)).id ();
}
void VR_NPA_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPA_End ();
	QCPP_DONEG ();
}
void VR_NPA_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPA_Frame ();
	QCPP_DONEG ();
}
void VR_NPH_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NPH_Wid (F (OFS_PARM0));
}
void VR_NPH_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NPH_Count (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_NPH_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPH_End ();
	QCPP_DONEG ();
}
void VR_NPH_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NPH_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_NailPistol_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_NailPistol_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
