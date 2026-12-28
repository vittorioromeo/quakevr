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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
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
constexpr int VR_NailPistol_SpikeTouch = 3582;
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
	return float (qbi::cvar_hget (G->cvarh_vr_nailpistol_screen_ride) != 0.0f);
}

// vr_nailpistol_test.qc:55
void VR_NPT_Freeze (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Freeze);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (xOn != 0.0f)
		{
			float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			if (t0 && (t0 != 0.0f) && (E (e)->health > 0.0f) && (E (e)->nextthink > 0.0f))
			{
				Ent (e).set (&qfields::vr_npt_frozen, 1.0f);
				Ent (e).set (&qfields::nextthink, 0.0f);
			}
		}
		else if (E (e)->vr_npt_frozen != 0.0f)
		{
			Ent (e).set (&qfields::vr_npt_frozen, 0.0f);
			Ent (e).set (&qfields::nextthink, G->time + 0.100000001f);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_nailpistol_test.qc:77
void VR_NPT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_End);
	qc::VR_NPT_Freeze (0.0f);
	if (G->vr_np_target)
	{
		bi::remove (G->vr_np_target);
		G->vr_np_target = G->world;
	}
	bi::cvar_set (qstr::vr_reload_mode_npistol, Str (QI (bi::ftos (G->vr_npt_mode).bits ())));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_npt_grip).bits ())));
	bi::localcmd (bi::sprintf (qstr::tune_vr_nailpistol_slide_delay_g, G->vr_npt_delay));
	bi::cvar_set (qstr::vr_np_probe, qstr::n0);
	qc::VR_NPT_Trigger (0.0f);
	if (!QI (G->vr_npt_notarget))
	{
		G->vr_npt_player.set (&qfields::flags,
		                      E (G->vr_npt_player)->flags - (float)((int)E (G->vr_npt_player)->flags & (int)qk::FL_NOTARGET));
	}
	qc::VR_Test_Verdict ();
	G->vr_npt_step = 0.0f;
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
	float ternary, ternary_77503;
	int t0;
	qc::VR_WeaponUtil_EntAddWeapon (p, WID_NAILPISTOL);
	p.set (&qfields::holsterweapon3, WID_NAILPISTOL);
	p.set (&qfields::holsterweaponflags3, 0.0f);
	p.set (&qfields::holsterweaponinst3, qc::WeaponInst_Carried (WID_NAILPISTOL, 0.0f, 0.0f));
	p.set (&qfields::holsterweaponmodel3, qc::WeaponIdToModel (WID_NAILPISTOL, 0.0f));
	p.set (&qfields::holsterweapon5, WID_NAILPISTOL);
	p.set (&qfields::holsterweaponflags5, 0.0f);
	p.set (&qfields::holsterweaponinst5, qc::WeaponInst_Carried (WID_NAILPISTOL, qc::VR_NailPistol_MagSize (), 0.0f));
	p.set (&qfields::holsterweaponmodel5, qc::WeaponIdToModel (WID_NAILPISTOL, 0.0f));
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		if (k != 0.0f)
		{
			t0 = QI (qc::VR_NailPistol_MagSize ());
			ternary = QF (t0);
		}
		else
		{
			ternary = 0.0f;
		}
		int inst = qc::WeaponInst_New (ternary).ofs ();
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
		glm::vec3 v0 = E (p)->origin + (G->v_forward * 40.0f);
		v0 = v0 + (G->v_right * (k != 0.0f ? 8.0f : -8.0f));
		F (54559) = 0.0f;
		F (54562) = 0.0f;
		F (54605) = 0.0f;
		int g_ = QCALLI (qc::CreateThrownWeapon,
		                 p,
		                 29.0f,
		                 0.0f,
		                 inst,
		                 v0,
		                 glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->v_angle.y + 90.0f),
		                 glm::vec3 (0.0f, 0.0f, 0.0f),
		                 glm::vec3 (0.0f, 0.0f, 0.0f));
		if (k != 0.0f)
		{
			G->vr_npt_prop_loaded = Ent (g_);
		}
		else
		{
			G->vr_npt_prop_empty = Ent (g_);
		}
		k = k + 1.0f;
	}
	float ternary_77506 = G->vr_npt_prop_empty ? E (E (G->vr_npt_prop_empty)->weaponinst)->wi_clip : -1.0f;
	bi::dprint (bi::sprintf (qstr::nptest_empty_nail_pistols_the_right,
	                         ternary_77506,
	                         G->vr_npt_prop_loaded ? E (E (G->vr_npt_prop_loaded)->weaponinst)->wi_clip : -1.0f));
}

// vr_nailpistol_test.qc:124
void VR_NPT_Trigger (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Trigger);
	float ternary;
	int ternary_77501;
	if (xOn != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	xOn = ternary;
	if (xOn != G->vr_npt_trigger)
	{
		if (xOn != 0.0f)
		{
			ternary_77501 = qstr::attack_nl.id ();
		}
		else
		{
			ternary_77501 = qstr::attack_nl_2.id ();
		}
		bi::localcmd (Str (ternary_77501));
		G->vr_npt_trigger = xOn;
	}
}

// vr_nailpistol_test.qc:135
void VR_NPT_Target (float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Target);
	glm::vec3 at;
	{
		const SelfScope selfScope (G->vr_npt_player);
		bi::makevectors (qc::VRGetWeaponFireRot (game::self (), qk::cVR_MainHand));
		// vector at = VRGetMuzzlePos(cVR_MainHand) + v_forward * xDist;
		glm::vec3 v4 = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		at = v4 + (G->v_forward * xDist);
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::np_target);
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_YES);
	Ent (t).set (&qfields::health, 100000.0f);
	bi::setsize (Ent (t), glm::vec3 (-24.0f, -24.0f, -24.0f), glm::vec3 (24.0f, 24.0f, 24.0f));
	bi::setorigin (Ent (t), at);
	G->vr_np_target = Ent (t);
	G->vr_np_hits = 0.0f;
}

// vr_nailpistol_test.qc:155
Ent VR_NPT_Grunt (float xDist, float xWeapon, float xWeapon2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Grunt);
	float ternary;
	int p = G->vr_npt_player.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * xDist), 0.0f, Ent (p));
	if (G->trace_fraction < 1.0f)
	{
		ternary = 24.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	glm::vec3 at = G->trace_endpos - (G->v_forward * ternary);
	int os = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 770313, F (OFS_RETURN));
	game::self ().set (&qfields::weapon, xWeapon);
	game::self ().set (&qfields::weapon2, xWeapon2);
	// (a ledge in a real map: it lands first, not after the nails)
	bi::droptofloor ();
	qc::VR_AM_Spawn (0.0f);
	// (it stands where the nails are aimed)
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	int g_ = G->self.ofs ();
	G->self = Ent (os);
	return Ent (g_);
}

// vr_nailpistol_test.qc:177
void VR_NPT_NailAt (Ent g_, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_NailAt);
	const SelfScope selfScope (G->vr_npt_player);
	glm::vec3 to = E (g_)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp);
	glm::vec3 v0 = qbi::normalize (E (G->vr_npt_player)->origin - E (g_)->origin) * 24.0f;
	glm::vec3 from = to + v0;
	from.z = to.z;
	glm::vec3 dir = qbi::normalize (to - from);
	int n = qc::launch_spike (from, dir).ofs ();
	Ent (n).set (&qfields::touch, game::Fn (fnum::VR_NailPistol_SpikeTouch));
	v0 = dir * qbi::cvar_hget (G->cvarh_vr_nailpistol_speed);
	Ent (n).set (&qfields::velocity, v0);
}

// vr_nailpistol_test.qc:191
float VR_NPT_Spikes (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPT_Spikes);
	int t1 = I (87732); // (read before written on a path: the VM's slot)
	float c = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (E (e)->owner == g_);
		if (t0)
		{
			t1 = QI (E (e)->touch == game::Fn (fnum::VR_NailPistol_SpikeTouch));
		}
		if (QF (t0) && QF (t1))
		{
			c = c + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::spike).ofs ();
	}
	return c;
}

// vr_nailpistol_test.qc:217
Str VR_NPA_Pose (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPA_Pose);
	if (c <= 2.0f)
	{
		return qstr::vr_mock_hand_main_0_03;
	}
	if (c == 3.0f)
	{
		return qstr::vr_mock_hand_main_0_15;
	}
	if (c == 4.0f)
	{
		return qstr::vr_mock_hand_main_0_15_2;
	}
	if (c == 5.0f)
	{
		return qstr::vr_mock_hand_main_0_15_3;
	}
	return qstr::vr_mock_hand_off_0_15;
}

// vr_nailpistol_test.qc:226
void VR_NPA_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPA_End);
	qc::VR_NPT_Trigger (0.0f);
	bi::localcmd (qstr::offhandattack_nl);
	if (G->vr_np_target)
	{
		bi::remove (G->vr_np_target);
		G->vr_np_target = G->world;
	}
	bi::cvar_set (qstr::vr_nailpistol_spread, Str (QI (bi::ftos (G->vr_npa_spread).bits ())));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_npa_grip).bits ())));
	qc::VR_NPT_Freeze (0.0f);
	qc::VR_Test_Verdict ();
	G->vr_npa_on = 0.0f;
}

// vr_nailpistol_test.qc:238
void VR_NPA_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPA_Frame);
	float t1;
	int p = G->vr_npt_player.ofs ();
	G->vr_npa_frames = G->vr_npa_frames + 1.0f;
	if (G->vr_npa_frames > 400.0f)
	{
		bi::sprintf (qstr::case_g_timed_out_step_g, G->vr_npa_case, G->vr_npa_sub);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_NPA_End ();
		return;
	}
	if (G->vr_npa_sub == 0.0f)
	{
		G->vr_npa_offhand = G->vr_npa_case == 6.0f;
		bi::localcmd (bi::strcat (Str (QI (qc::VR_NPA_Pose (G->vr_npa_case).bits ())), qstr::nl));
		if (G->vr_np_target)
		{
			bi::remove (G->vr_np_target);
			G->vr_np_target = G->world;
		}
		G->vr_npa_still = 0.0f;
		G->vr_npa_rot = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->vr_npa_sub = 1.0f;
		G->vr_npa_frames = 0.0f;
		return;
	}
	if (G->vr_npa_sub == 1.0f)
	{
		glm::vec3 r = G->vr_npa_offhand != 0.0f ? E (p)->offshotrot : E (p)->shotrot;
		float t0 = qveq (r, G->vr_npa_rot);
		if (QI (t0))
		{
			t1 = (float)((int)E (p)->flags & (int)qk::FL_ONGROUND);
		}
		G->vr_npa_still = t0 && t1 ? G->vr_npa_still + 1.0f : 0.0f;
		G->vr_npa_rot = r;
		if (G->vr_npa_still < 3.0f)
		{
			return;
		}
		if (G->vr_npa_case <= 2.0f)
		{
			const SelfScope selfScope {Ent (p)};
			qc::VR_NPT_Target (G->vr_npa_case == 0.0f ? 128.0f : (G->vr_npa_case == 1.0f ? 384.0f : 768.0f));
		}
		G->vr_npa_sub = 2.0f;
		G->vr_npa_frames = 0.0f;
		return;
	}
	if (G->vr_npa_sub == 2.0f)
	{
		if (G->vr_npa_offhand != 0.0f)
		{
			bi::localcmd (qstr::offhandattack_nl_2);
		}
		else
		{
			qc::VR_NPT_Trigger (1.0f);
		}
		G->vr_npa_seen = G->vr_np_shots;
		G->vr_npa_sub = 3.0f;
		return;
	}
	if (G->vr_npa_sub == 3.0f)
	{
		if (G->vr_np_shots <= G->vr_npa_seen)
		{
			return;
		}
		if (G->vr_npa_offhand != 0.0f)
		{
			bi::localcmd (qstr::offhandattack_nl);
		}
		else
		{
			qc::VR_NPT_Trigger (0.0f);
		}
		G->vr_npa_sub = 4.0f;
		return;
	}
	if (G->vr_npa_sub == 4.0f)
	{
		if (!QI (G->vr_np_lasthitat))
		{
			return;
		}
		float flight = qc::VR_DegreesBetween (G->vr_np_lasthitvel, G->vr_np_lastfwd);
		float d = qbi::vlen (G->vr_np_lasthit - G->vr_np_lastfrom);
		float hit = qc::VR_DegreesBetween (G->vr_np_lasthit - G->vr_np_lastfrom, G->vr_np_lastfwd);
		int what = bi::sprintf (qstr::case_g_flight_g_deg_off,
		                        G->vr_npa_case,
		                        flight,
		                        hit,
		                        d * qbi::sin (hit * 0.0174532998f),
		                        d,
		                        qbi::vlen (G->vr_np_lasthitvel))
		               .id ();
		qc::VR_Test_Check (float ((flight <= 0.200000003f) && (hit <= 0.200000003f)), Str (what));
		G->vr_npa_case = G->vr_npa_case + 1.0f;
		G->vr_npa_sub = 0.0f;
		G->vr_npa_frames = 0.0f;
		if (G->vr_npa_case >= qk::VR_NPA_CASES)
		{
			qc::VR_NPA_End ();
		}
	}
}

// vr_nailpistol_test.qc:319
float VR_NPH_Wid (float g_)
{
	const FnFrame frame (fnum::VR_NPH_Wid);
	if (g_ == 0.0f)
	{
		return WID_NAILGUN;
	}
	if (g_ == 1.0f)
	{
		return WID_LIGHTNING;
	}
	if (g_ == 2.0f)
	{
		return WID_SHOTGUN;
	}
	if (g_ == 3.0f)
	{
		return WID_NAILPISTOL;
	}
	if (g_ == 4.0f)
	{
		return WID_REVOLVER;
	}
	return WID_FLAREGUN;
}

// vr_nailpistol_test.qc:330
float VR_NPH_Count (Ent p, float g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPH_Count);
	if (g_ == 4.0f)
	{
		return G->vr_rv_shots;
	}
	if (g_ == 3.0f)
	{
		return G->vr_np_shots;
	}
	float t0 = E (p)->ammo_nails + E (p)->ammo_cells;
	t0 = t0 + E (p)->ammo_shells;
	return 0.0f - (t0 + qc::VRGetEntWeaponClip (p, qk::cVR_MainHand));
}

// vr_nailpistol_test.qc:337
void VR_NPH_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPH_End);
	qc::VR_NPT_Trigger (0.0f);
	G->vr_npt_player.set (&qfields::dw_haste_finished, 0.0f);
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_nph_grip).bits ())));
	qc::VR_NPT_Freeze (0.0f);
	qc::VR_Test_Verdict ();
	G->vr_nph_on = 0.0f;
}

// vr_nailpistol_test.qc:347
void VR_NPH_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NPH_Frame);
	float t0;
	int p = G->vr_npt_player.ofs ();
	float g_ = qbi::floor (G->vr_nph_case / 2.0f);
	float hasted = (float)((int)G->vr_nph_case & (int)1.0f);
	G->vr_nph_frames = G->vr_nph_frames + 1.0f;
	if (G->vr_nph_frames == 1.0f)
	{
		float w = qc::VR_NPH_Wid (g_);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), w);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, w, 0.0f, qc::WeaponIdToBaseClipSize (w));
		qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		Ent (p).set (&qfields::ammo_nails, 150.0f);
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		Ent (p).set (&qfields::ammo_shells, 50.0f);
		Ent (p).set (&qfields::dw_haste_finished, hasted != 0.0f ? G->time + 30.0f : 0.0f);
		return;
	}
	if (G->vr_nph_frames == 3.0f)
	{
		G->vr_nph_n0 = qc::VR_NPH_Count (Ent (p), g_);
		qc::VR_NPT_Trigger (1.0f);
		return;
	}
	// if(vr_nph_frames == 3 + VR_NPH_HOLD)
	if (G->vr_nph_frames == 111.0f)
	{
		qc::VR_NPT_Trigger (0.0f);
		return;
	}
	// if(vr_nph_frames < 3 + VR_NPH_HOLD + 30)
	if (G->vr_nph_frames < 141.0f)
	{
		return;
	}
	float t91 = qc::VR_NPH_Count (Ent (p), g_);
	float n = t91 - G->vr_nph_n0;
	I (OFS_RETURN) = qc::WeaponIdToModel (qc::VR_NPH_Wid (g_), 0.0f).id ();
	int what = bi::sprintf (qstr::s_s_g_shots_in_1, F (OFS_RETURN), hasted != 0.0f ? qstr::hasted.id () : qstr::plain.id (), n)
	               .id ();
	if (!QI (hasted))
	{
		G->vr_nph_plain = n;
		if (g_ >= 3.0f)
		{
			t0 = n == 1.0f;
			qc::VR_Test_Check (t0, Str (QI (bi::strcat (Str (what), qstr::semi_automatic_want_1).bits ())));
		}
		else
		{
			t0 = n >= 2.0f;
			qc::VR_Test_Check (t0, Str (QI (bi::strcat (Str (what), qstr::want_2_or_more).bits ())));
		}
	}
	else if (g_ >= 3.0f)
	{
		// (the flare gun holds two)
		float want = g_ == 5.0f ? 2.0f : 4.0f;
		t0 = n >= want;
		bi::sprintf (qstr::s_full_auto_want_g_or, what, want);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		t0 = n >= (G->vr_nph_plain * 1.39999998f);
		bi::sprintf (qstr::s_plain_g_want_1_4, what, G->vr_nph_plain, n / qbi::max_ (1.0f, G->vr_nph_plain));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	G->vr_nph_case = G->vr_nph_case + 1.0f;
	G->vr_nph_frames = 0.0f;
	// if(vr_nph_case >= VR_NPH_GUNS * 2) VR_NPH_End();
	if (G->vr_nph_case >= 12.0f)
	{
		qc::VR_NPH_End ();
	}
}

// vr_nailpistol_test.qc:405
void VR_NailPistol_TestFrame ()
{
	QCPP_ENTERF (21644);
	float t9 = F (77551); // (read before written on a path: the VM's slot)
	float t23;
	float t4, t19, t31;
	if (qc::VR_NPL_Tick () != 0.0f)
	{
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_nph_on != 0.0f)
	{
		{
			const SelfScope selfScope (G->vr_npt_player);
			qc::VR_NPH_Frame (game::self ());
		}
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_npa_on && (qbi::cvar_hget (G->cvarh_vr_np_test) != 5.0f))
	{
		{
			const SelfScope selfScope2 (G->vr_npt_player);
			qc::VR_NPA_Frame ();
		}
		QCPP_LEAVE ();
		return;
	}
	float req = qbi::cvar_hget (G->cvarh_vr_np_test);
	if (req == 8.0f)
	{
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		qc::VR_NPL_Begin ();
		QCPP_LEAVE ();
		return;
	}
	if (req == 7.0f)
	{
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		G->vr_npt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		if (!G->vr_npt_player)
		{
			bi::dprint (qstr::nphaste_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		qc::VR_Test_Begin (qstr::nphaste);
		G->vr_nph_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		QSETF (G->vr_npt_player, fld::flags, 770791, (float)((int)E (G->vr_npt_player)->flags | (int)qk::FL_NOTARGET));
		qc::VR_NPT_Freeze (1.0f);
		G->vr_nph_case = 0.0f;
		G->vr_nph_frames = 0.0f;
		G->vr_nph_on = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (req == 5.0f)
	{
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		G->vr_npt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		if (!G->vr_npt_player)
		{
			bi::dprint (qstr::npaim_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		{
			const SelfScope selfScope3 (G->vr_npt_player);
			qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_NAILPISTOL);
			float t90 = qc::VR_NailPistol_MagSize ();
			qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_NAILPISTOL, 0.0f, t90);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			float t91 = qc::VR_NailPistol_MagSize ();
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILPISTOL, 0.0f, t91);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
			QSETF (G->self, fld::ammo_nails, 770839, qbi::max_ (E (G->self)->ammo_nails, 48.0f));
			QSETF (G->self, fld::flags, 770843, (float)((int)E (G->self)->flags | (int)qk::FL_NOTARGET));
		}
		qc::VR_Test_Begin (qstr::npaim);
		G->vr_npa_spread = qbi::cvar_hget (G->cvarh_vr_nailpistol_spread);
		G->vr_npa_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		bi::cvar_set (qstr::vr_nailpistol_spread, qstr::n0);
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		qc::VR_NPT_Freeze (1.0f);
		G->vr_npa_case = 0.0f;
		G->vr_npa_on = 1.0f;
		G->vr_npa_sub = 0.0f;
		G->vr_npa_frames = 0.0f;
		QCPP_LEAVE ();
		return;
	}
	if (req != 0.0f)
	{
		bi::cvar_set (qstr::vr_np_test, qstr::n0);
		G->vr_npt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		if (!G->vr_npt_player)
		{
			bi::dprint (qstr::nptest_no_player_nl);
			QCPP_LEAVE ();
			return;
		}
		if ((req == 2.0f) || (req == 3.0f))
		{
			{
				const SelfScope selfScope4 (G->vr_npt_player);
				qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_NAILPISTOL);
				float t93 = qc::VR_NailPistol_MagSize ();
				qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, WID_NAILPISTOL, 0.0f, t93);
				qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
				if (req == 3.0f)
				{
					float t94 = qc::VR_NailPistol_MagSize ();
					qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_NAILPISTOL, 0.0f, t94);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
				}
				QSETF (G->self, fld::ammo_nails, 770913, qbi::max_ (E (G->self)->ammo_nails, 48.0f));
				bi::dprint (bi::sprintf (qstr::nptest_a_nail_pistol_in_s,
				                         req == 3.0f ? qstr::both_hands.id () : qstr::the_main_hand.id ()));
			}
			QCPP_LEAVE ();
			return;
		}
		if (req == 4.0f)
		{
			int p4 = G->vr_npt_player.ofs ();
			qc::VR_WeaponUtil_EntAddWeapon (Ent (p4), WID_NAILPISTOL);
			QSETF (p4, fld::holsterweapon3, 770933, WID_NAILPISTOL);
			QSETF (p4, fld::holsterweaponflags3, 770935, 0.0f);
			float t96 = qc::VR_NailPistol_MagSize ();
			int t97 = qc::WeaponInst_Carried (WID_NAILPISTOL, t96, 0.0f).ofs ();
			QSETI (p4, fld::holsterweaponinst3, 770942, t97);
			int t98 = qc::WeaponIdToModel (WID_NAILPISTOL, 0.0f).id ();
			QSETI (p4, fld::holsterweaponmodel3, 770947, t98);
			QSETF (p4, fld::holsterweapon5, 770949, WID_NAILPISTOL);
			QSETF (p4, fld::holsterweaponflags5, 770951, 0.0f);
			float t99 = qc::VR_NailPistol_MagSize ();
			int t100 = qc::WeaponInst_Carried (WID_NAILPISTOL, t99, 0.0f).ofs ();
			QSETI (p4, fld::holsterweaponinst5, 770958, t100);
			int t101 = qc::WeaponIdToModel (WID_NAILPISTOL, 0.0f).id ();
			QSETI (p4, fld::holsterweaponmodel5, 770963, t101);
			bi::dprint (qstr::nptest_a_nail_pistol_in_the);
			QCPP_LEAVE ();
			return;
		}
		if (req == 6.0f)
		{
			qc::VR_NPT_EmptyShow (G->vr_npt_player);
			QCPP_LEAVE ();
			return;
		}
		qc::VR_Test_Begin (qstr::nptest);
		G->vr_npt_mode = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
		G->vr_npt_delay = qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_delay);
		// (steps 1-12: the rack at once, as before the delay; step 13: 0.25)
		bi::localcmd (qstr::tune_vr_nailpistol_slide_delay_0);
		G->vr_npt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		G->vr_npt_notarget = (float)((int)E (G->vr_npt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		QSETF (G->vr_npt_player, fld::flags, 770994, (float)((int)E (G->vr_npt_player)->flags | (int)qk::FL_NOTARGET));
		qc::VR_NPT_Freeze (1.0f);
		G->vr_npt_step = 1.0f;
		G->vr_npt_frames = 0.0f;
	}
	if (!QI (G->vr_npt_step))
	{
		QCPP_LEAVE ();
		return;
	}
	int p = G->vr_npt_player.ofs ();
	int os = G->self.ofs ();
	G->self = Ent (p);
	G->vr_npt_frames = G->vr_npt_frames + 1.0f;
	if (G->vr_np_shots > G->vr_npt_seen)
	{
		if (G->vr_npt_seen > 0.0f)
		{
			G->vr_npt_mingap = qbi::min_ (G->vr_npt_mingap, G->time - G->vr_npt_last);
		}
		G->vr_npt_seen = G->vr_np_shots;
		G->vr_npt_last = G->time;
	}
	// (a safety net only: a stuck step)
	if (G->vr_npt_frames > 1440.0f)
	{
		bi::sprintf (qstr::step_g_timed_out, G->vr_npt_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		G->self = Ent (os);
		qc::VR_NPT_End ();
		QCPP_LEAVE ();
		return;
	}
	float s = G->vr_npt_step;
	if ((s == 1.0f) && (G->time < E (G->vr_npt_player)->vr_readytime))
	{
		// (the player not ready yet after spawning: its guns don't fire)
		G->vr_npt_frames = 0.0f;
	}
	else if ((s == 1.0f) && (G->vr_npt_frames == 1.0f))
	{
		// (the main hand out ahead, aiming level: autopump_test.sh's)
		bi::localcmd (qstr::vr_mock_hand_main_0_15_4);
	}
	else if ((s == 1.0f) && (G->vr_npt_frames < 12.0f))
	{
	}
	else if (s == 1.0f)
	{
		bi::cvar_set (qstr::vr_reload_mode_npistol, qstr::n3);
		// (the engine writes what it draws: vr_np_seen_*)
		bi::cvar_set (qstr::vr_np_probe, qstr::n1);
		QSETF (p, fld::flags, 771059, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		QSETF (p, fld::ammo_nails, 771061, 100.0f);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), WID_NAILPISTOL);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_NAILPISTOL, 0.0f, qc::VR_NailPistol_MagSize ());
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
		qc::VR_NPT_Trigger (0.0f);
		G->vr_np_racks = 0.0f;
		G->vr_np_dry = 0.0f;
		G->vr_np_shots = 0.0f;
		G->vr_npt_seen = 0.0f;
		G->vr_npt_mingap = 1000.0f;
		G->vr_npt_slide1 = -1.0f;
		qc::VR_NPT_Target (80.0f);
		int t103 = qc::WeaponIdToWeaponName (E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f)).id ();
		float t2 = QF (t103);
		float t3 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		t4 = qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand);
		float t106 = qc::VR_Reload_ImmersiveFor (WID_NAILPISTOL);
		bi::dprint (bi::sprintf (qstr::nptest_in_hand_s_clip_g, t2, t3, t4, t106, E (p)->ammo_nails));
		qc::VR_NPT_Next ();
	}
	else if (s == 2.0f)
	{
		qc::VR_NPT_Trigger (float (G->vr_npt_frames <= 40.0f));
		if ((G->vr_np_shots == 1.0f) && (G->vr_npt_slide1 < 0.0f) && (G->time > G->vr_npt_last))
		{
			// vr_npt_slide1 = VRGetWeaponFrame(cVR_MainHand);
			G->vr_npt_slide1 = E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f);
		}
		if (G->vr_npt_frames == 50.0f)
		{
			t4 = G->vr_np_shots == 1.0f;
			bi::sprintf (qstr::semi_automatic_the_trigger_held_0, G->vr_np_shots);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_npt_slide1 == 1 && VRGetWeaponFrame(cVR_MainHand) == 0,
			t4 = (G->vr_npt_slide1 == 1.0f) && ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f);
			// VRGetWeaponFrame(cVR_MainHand)));
			bi::sprintf (qstr::the_slide_back_after_the_shot,
			             G->vr_npt_slide1,
			             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			qc::VR_NPT_Next ();
		}
	}
	else if (s == 3.0f)
	{
		t4 = (float)((int)G->vr_npt_frames & (int)1.0f) != 0.0f;
		if (QI (t4))
		{
			float t107 = qc::VR_NailPistol_MagSize ();
			t9 = G->vr_np_shots < t107;
		}
		qc::VR_NPT_Trigger (float (t4 && t9));
		F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
		if ((G->vr_np_shots >= F (OFS_RETURN)) && !E (p)->button0 && (!G->vr_npt_trigger))
		{
			t4 = (G->vr_np_shots == 12.0f) && (G->vr_np_dry == 0.0f);
			bi::sprintf (qstr::the_magazine_g_shots_want_12, G->vr_np_shots, G->vr_np_dry);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			t4 = qbi::cvar_hget (G->cvarh_vr_nailpistol_cooldown) - 0.00100000005f;
			t4 = G->vr_npt_mingap >= t4;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_nailpistol_cooldown);
			bi::sprintf (qstr::the_cooldown_the_shortest_gap_3f, G->vr_npt_mingap, F (OFS_RETURN), 2.0f * G->frametime);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			qc::VR_NPT_Next ();
		}
	}
	else if (s == 4.0f)
	{
		qc::VR_NPT_Trigger (float ((G->vr_npt_frames >= 12.0f) && (G->vr_npt_frames <= 14.0f)));
		if (G->vr_npt_frames == 30.0f)
		{
			t4 = (G->vr_np_shots == 12.0f) && (G->vr_np_dry == 1.0f);
			bi::sprintf (qstr::the_13th_pull_g_shots_g, G->vr_np_shots, G->vr_np_dry);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			t4 = G->vr_np_hits == 12.0f;
			bi::sprintf (qstr::hits_on_the_target_g_want, G->vr_np_hits);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VRGetWeaponClip(cVR_MainHand) == 0 && VRGetWeaponFrame(cVR_MainHand) == 1,
			t4 = (qc::VRGetWeaponClip (game::self (), 1.0f) == 0.0f) &&
			     ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f);
			float t11 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::empty_clip_g_its_slide_locked,
			             t11,
			             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			G->vr_npt_racks0 = G->vr_np_racks;
			G->vr_npt_walkrun = 0.0f;
			G->vr_npt_walkjit = 0.0f;
		}
		if ((G->vr_npt_frames > 30.0f) && (G->vr_npt_frames <= 130.0f))
		{
			QSETF (p, fld::velocity, 771271, (float)((int)G->vr_npt_frames & (int)1.0f) != 0.0f ? 60.0f : -60.0f);
			QSETF (p, fld::velocity_y, 771273, 0.0f);
			// ($rockrun1..6: the run animation)
			if ((E (p)->frame >= 6.0f) && (E (p)->frame <= 11.0f))
			{
				G->vr_npt_walkrun = G->vr_npt_walkrun + 1.0f;
			}
			// if(vr_npt_frames > 31 && VRGetWeaponFrame(cVR_MainHand) != 1) vr_npt_walkjit++;
			if ((G->vr_npt_frames > 31.0f) && ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) != 1.0f))
			{
				G->vr_npt_walkjit = G->vr_npt_walkjit + 1.0f;
			}
		}
		if (G->vr_npt_frames == 131.0f)
		{
			QSETV3 (p, fld::velocity, 771296, glm::vec3 (0.0f, 0.0f, 0.0f));
			t4 = (G->vr_npt_walkrun > 50.0f) && (G->vr_npt_walkjit == 0.0f);
			bi::sprintf (qstr::walking_empty_the_slide_off_its, G->vr_npt_walkjit, G->vr_npt_walkrun);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			float want4 = qc::VR_NPT_ScreenRides () != 0.0f ? qbi::cvar_hget (G->cvarh_vr_nailpistol_slide_travel) : 0.0f;
			t4 = qbi::fabs (qbi::cvar_hget (G->cvarh_vr_np_seen_screen) - want4) < 0.0199999996f;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_screen);
			bi::sprintf (qstr::locked_back_the_ammo_screen_moved, F (OFS_RETURN), want4);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			qc::VR_NPT_Next ();
		}
	}
	else if (s == 5.0f)
	{
		int m = qc::VR_Reload_Eject (Ent (p), qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, qstr::nptest).ofs ();
		t4 = (m != G->world.ofs ()) && (E (m)->vr_ammo_count == 0.0f) &&
		     QCPP_SEQ (E (m)->model, qstr::progs_vr_mag_npistol_mdl) && !qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand);
		bi::sprintf (qstr::ejected_an_empty_magazine_s_g, E (m)->model.bits (), E (m)->vr_ammo_count);
		qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
		if (m)
		{
			bi::remove (Ent (m));
		}
		// if(VRGetEntWeapon(p, cVR_OffHand) != WID_FIST) { VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0); }
		if (((E (p)->weapon * 0.0f) + E (p)->weapon2) != 0.0f)
		{
			qc::VRGiveEntWeapon (Ent (p), 0.0f, 0.0f, 0.0f, 0.0f);
		}
		float before = E (p)->ammo_nails;
		QSETV3 (p, fld::offhandpos, 771386, E (p)->ammopouchpos - (E (p)->ammopouchy * 0.5f));
		qc::VR_Reload_Take (qk::cVR_OffHand);
		int r = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
		// VR_Test_Check(r != world && r.vr_ammo_wid == WID_NAILPISTOL && r.vr_ammo_count == 12 && p.ammo_nails == before - 12,
		int t17 = QI ((r != G->world.ofs ()) && (E (r)->vr_ammo_wid == 29.0f) && (E (r)->vr_ammo_count == 12.0f) &&
		              (E (p)->ammo_nails == (before - 12.0f)));
		bi::sprintf (qstr::from_the_pouch_a_magazine_of, E (r)->vr_ammo_count, before, E (p)->ammo_nails);
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		// float d = vlen(p.loadportpos - VRGetEntHandPos(p, cVR_MainHand));
		float d = qbi::vlen (E (p)->loadportpos - ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f)));
		t17 = QI (qvne (E (p)->loadportpos, glm::vec3 (0.0f, 0.0f, 0.0f)) && (d < 16.0f));
		bi::sprintf (qstr::the_engine_s_well_on_the, d);
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		if (r)
		{
			qc::VR_Reload_MagAtWell (qk::cVR_OffHand, Ent (r));
		}
		t17 = QI (qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand));
		float t18 = (QF (t17) != 0.0f) && (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 12.0f);
		t17 = QI (QF (t17) && t18);
		if (t17)
		{
			int t108 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
			t18 = t108 == G->world.ofs ();
		}
		t17 = QI (QF (t17) && t18);
		F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		bi::sprintf (qstr::slapped_in_clip_g_the_hand, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		float vb5 = E (p)->vrbits0;
		float pullWas = bi::hostpref (G->cvarh_vr_nailpistol_mag_pull);
		int os5_77518 = G->self.ofs ();
		G->self = Ent (p);
		float pulled = 0.0f;
		float k5 = 0.0f;
		for (;;)
		{
			QCPP_LOOP ();
			if (!(k5 < 2.0f))
				break;
			bi::cvar_set (qstr::vr_nailpistol_mag_pull, Str (k5 != 0.0f ? qstr::n1.id () : qstr::n0.id ()));
			QSETF (p, fld::vrbits0, 771482, (float)((int)vb5 | (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
			t18 = QF (QCPP_ADDRESS (p, fld::vr_mag_pull, 771486));
			QCPP_STOREP (QI (t18), QI ((float)((int)E (p)->vr_mag_pull | (int)1.0f)));
			QSETF (p, fld::vr_mag_pull_apart0, 771488, -1000.0f);
			qc::VR_Reload_MagFrame (qk::cVR_OffHand);
			if (!QI (k5))
			{
				t17 = QI (qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand) &&
				          (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 12.0f));
				t18 = qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand);
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				bi::sprintf (qstr::pulled_off_by_hand_the_magazine, t18, F (OFS_RETURN));
				qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
			}
			else
			{
				t17 = QI (!qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand));
				if (t17)
				{
					int t110 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
					t18 = t110 != G->world.ofs ();
				}
				pulled = QF (t17) && t18;
				qc::VR_Test_Check (pulled, qstr::vr_nailpistol_mag_pull_1_pulled);
			}
			k5 = k5 + 1.0f;
		}
		QSETF (p, fld::vrbits0, 771532, vb5);
		QSETF (p, fld::vr_mag_pull, 771534, 0.0f);
		G->self = Ent (os5_77518);
		bi::cvar_set (qstr::vr_nailpistol_mag_pull, Str (QI (bi::ftos (pullWas).bits ())));
		if (pulled != 0.0f)
		{
			qc::VR_Reload_MagAtWell (qk::cVR_OffHand, qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand));
		}
		t17 = QI (qc::VR_Reload_MagIn (Ent (p), qk::cVR_MainHand) &&
		          (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 12.0f));
		F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
		bi::sprintf (qstr::seated_again_clip_g, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t17), Str (QI (F (OFS_RETURN))));
		qc::VR_NPT_Next ();
	}
	else if (s == 6.0f)
	{
		qc::VR_NPT_Trigger (float (G->vr_npt_frames == 3.0f));
		if (G->vr_npt_frames == 2.0f)
		{
			// VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 0, sprintf("the slide home, loaded (frame %g)",
			t19 = (E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f;
			// VRGetWeaponFrame(cVR_MainHand)));
			bi::sprintf (qstr::the_slide_home_loaded_frame_g,
			             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			t19 = (G->vr_np_racks == 1.0f) && float (G->vr_npt_racks0 == 0.0f);
			bi::sprintf (qstr::re_racked_by_the_new_magazine, G->vr_np_racks, G->vr_npt_racks0);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
		}
		if (G->vr_npt_frames == 20.0f)
		{
			t19 = (G->vr_np_shots == 13.0f) && (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 11.0f);
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			bi::sprintf (qstr::a_shot_from_the_new_magazine, G->vr_np_shots, F (OFS_RETURN));
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			t19 = qbi::fabs (qbi::cvar_hget (G->cvarh_vr_np_seen_screen)) < 0.0199999996f;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_screen);
			bi::sprintf (qstr::the_slide_home_after_it_the, F (OFS_RETURN));
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			bi::remove (G->vr_np_target);
			G->vr_np_target = G->world;
			int sp = bi::find (G->world, fld::classname, qstr::spike).ofs ();
			for (;;)
			{
				QCPP_LOOP ();
				if (!sp)
					break;
				int nx = bi::find (Ent (sp), fld::classname, qstr::spike).ofs ();
				if (E (sp)->owner.ofs () == p)
				{
					bi::remove (Ent (sp));
				}
				sp = nx;
			}
			G->vr_npt_g = qc::VR_NPT_Grunt (256.0f, -1.0f, 0.0f);
			G->vr_npt_n = 0.0f;
			qc::VR_NPT_Next ();
		}
	}
	else
	{
		if ((s == 7.0f) || (s == 8.0f))
		{
			int g_ = G->vr_npt_g.ofs ();
			float alive = (E (g_)->health > 0.0f) && (E (g_)->deadflag == qk::DEAD_NO);
			if (G->vr_npt_frames == 1.0f)
			{
				bi::dprint (bi::sprintf (qstr::nptest_s_health_g_nl, E (g_)->classname.bits (), E (g_)->health));
			}
			if (alive && (G->vr_npt_n < 8.0f) && (qc::mod (G->vr_npt_frames, 6.0f) == 2.0f))
			{
				G->vr_np_hits = 0.0f;
				qc::VR_NPT_NailAt (Ent (g_), s == 7.0f ? 24.0f : 6.0f);
				G->vr_npt_n = G->vr_npt_n + 1.0f;
			}
			if (!alive || ((G->vr_npt_n >= 8.0f) && (qc::mod (G->vr_npt_frames, 6.0f) == 5.0f)))
			{
				if (s == 7.0f)
				{
					t19 = (!alive) && (G->vr_npt_n == 2.0f) && (G->vr_np_lastfactor > 1.39999998f);
					bi::sprintf (qstr::headshots_the_grunt_died_to_g, G->vr_npt_n, G->vr_np_lastfactor);
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					G->vr_npt_g = qc::VR_NPT_Grunt (360.0f, -1.0f, 0.0f);
				}
				else
				{
					t19 = !alive && ((G->vr_npt_n == 3.0f) || (G->vr_npt_n == 4.0f)) &&
					      (qbi::fabs (G->vr_np_lastfactor - 1.0f) < 0.00999999978f);
					bi::sprintf (qstr::body_shots_the_grunt_died_to, G->vr_npt_n, G->vr_np_lastfactor);
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					G->vr_npt_g = qc::VR_NPT_Grunt (400.0f, WID_NAILPISTOL, 0.0f);
				}
				G->vr_npt_n = 0.0f;
				qc::VR_NPT_Next ();
			}
		}
		else
		{
			float t22 = s == 10.0f;
			if ((s == 9.0f) || t22)
			{
				int a = G->vr_npt_g.ofs ();
				if (G->vr_npt_frames == 2.0f)
				{
					G->self = Ent (a);
					QSETI (a, fld::enemy, 771766, p);
					float n0 = qc::VR_NPT_Spikes (Ent (a));
					if (E (a)->vr_ag_prop)
					{
						t22 = QF (QCPP_ADDRESS (E (E (a)->vr_ag_prop)->weaponinst, fld::wi_clip, 771775));
						QCPP_STOREP (QI (t22), I (676));
						qc::VR_AG_ShootProp (E (a)->vr_ag_prop);
					}
					float n1 = qc::VR_NPT_Spikes (Ent (a));
					if (E (a)->vr_ag_prop2)
					{
						t22 = QF (QCPP_ADDRESS (E (E (a)->vr_ag_prop2)->weaponinst, fld::wi_clip, 771786));
						QCPP_STOREP (QI (t22), I (676));
						qc::VR_AG_ShootProp (E (a)->vr_ag_prop2);
					}
					float n2 = qc::VR_NPT_Spikes (Ent (a));
					G->self = Ent (p);
					if (s == 9.0f)
					{
						// VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop.weapon == WID_NAILPISTOL && n1 - n0 == 1,
						t19 = E (a)->vr_ag_prop.bits ();
						if (QI (t19))
						{
							t22 = E (E (a)->vr_ag_prop)->weapon == 29.0f;
						}
						t19 = (t19 && t22) && (n1 - n0) == 1.0f;
						int ternary_77531 = E (a)->vr_ag_prop ? E (E (a)->vr_ag_prop)->netname.id () : qstr::none.id ();
						t22 = n1 - n0;
						bi::sprintf (qstr::an_armed_grunt_s_nail_pistol, ternary_77531, t22);
						qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
						t19 = E (a)->vr_ag_prop.bits ();
						if (QI (t19))
						{
							t22 = E (E (a)->vr_ag_prop)->frame == 1.0f;
						}
						t19 = t19 && t22 && (E (E (a)->vr_ag_prop)->vr_np_slide > G->time);
						bi::sprintf (qstr::the_armed_grunt_s_slide_back,
						             E (a)->vr_ag_prop ? E (E (a)->vr_ag_prop)->frame : -1.0f);
						qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
						qc::VR_AGT_Remove (Ent (a));
						G->vr_npt_g = qc::VR_NPT_Grunt (400.0f, WID_NAILPISTOL, WID_NAILPISTOL);
						qc::VR_NPT_Next ();
						// VR_Test_Check(a.vr_ag_prop && a.vr_ag_prop2 && a.vr_ag_prop2.weapon == WID_NAILPISTOL && n1 - n0 == 1 &&
					}
					else
					{
						t19 = E (a)->vr_ag_prop.bits () && E (a)->vr_ag_prop2.bits () &&
						      (E (E (a)->vr_ag_prop2)->weapon == 29.0f) && ((n1 - n0) == 1.0f) && ((n2 - n1) == 1.0f);
						bi::sprintf (qstr::a_pair_of_nail_pistols_held, float (E (a)->vr_ag_prop2 != G->world), n1 - n0, n2 - n1);
						qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
						qc::VR_AGT_RemovePair (Ent (a));
						qc::VR_NPT_Next ();
					}
				}
			}
			else if (s == 11.0f)
			{
				if (G->vr_npt_frames == 1.0f)
				{
					G->vr_npt_h3 = E (p)->holsterweapon3;
					G->vr_npt_h3f = E (p)->holsterweaponflags3;
					G->vr_npt_h3i = E (p)->holsterweaponinst3;
					G->vr_npt_h3m = E (p)->holsterweaponmodel3;
					G->vr_npt_h5 = E (p)->holsterweapon5;
					G->vr_npt_h5f = E (p)->holsterweaponflags5;
					G->vr_npt_h5i = E (p)->holsterweaponinst5;
					G->vr_npt_h5m = E (p)->holsterweaponmodel5;
					qc::VR_NPT_EmptyShow (Ent (p));
				}
				if (G->vr_npt_frames == 8.0f)
				{
					t19 = qbi::cvar_hget (G->cvarh_vr_np_seen_holster) == 101.0f;
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_holster);
					bi::sprintf (qstr::holstered_the_empty_one_drawn_locked, F (OFS_RETURN));
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					t19 = (G->vr_npt_prop_empty.bits () && G->vr_npt_prop_loaded.bits ()) &&
					      qbi::cvar_hget (G->cvarh_vr_np_seen_prop) == 101.0f;
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_np_seen_prop);
					bi::sprintf (qstr::lying_about_the_empty_one_drawn, F (OFS_RETURN));
					qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
					if (G->vr_npt_prop_empty)
					{
						bi::remove (G->vr_npt_prop_empty);
						G->vr_npt_prop_empty = G->world;
					}
					if (G->vr_npt_prop_loaded)
					{
						bi::remove (G->vr_npt_prop_loaded);
						G->vr_npt_prop_loaded = G->world;
					}
					QSETF (p, fld::holsterweapon3, 771933, G->vr_npt_h3);
					QSETF (p, fld::holsterweaponflags3, 771935, G->vr_npt_h3f);
					QSETI (p, fld::holsterweaponinst3, 771937, G->vr_npt_h3i);
					QSETI (p, fld::holsterweaponmodel3, 771939, G->vr_npt_h3m);
					QSETF (p, fld::holsterweapon5, 771941, G->vr_npt_h5);
					QSETF (p, fld::holsterweaponflags5, 771943, G->vr_npt_h5f);
					QSETI (p, fld::holsterweaponinst5, 771945, G->vr_npt_h5i);
					QSETI (p, fld::holsterweaponmodel5, 771947, G->vr_npt_h5m);
					qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_NAILPISTOL, 0.0f, qc::VR_NailPistol_MagSize ());
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
					qc::VR_NPT_Next ();
				}
			}
			else if (s == 12.0f)
			{
				float m_77533 = qbi::floor ((G->vr_npt_frames - 1.0f) / 8.0f);
				float ph = (G->vr_npt_frames - 1.0f) - (m_77533 * 8.0f);
				if (m_77533 >= 4.0f)
				{
					bi::cvar_set (qstr::vr_reload_mode_npistol, qstr::n3);
					QSETF (p, fld::ammo_nails, 771974, 100.0f);
					qc::VR_NPT_Next ();
					G->self = Ent (os);
					QCPP_LEAVE ();
					return;
				}
				switch (qcpp_case (ph))
				{
					case 0:
						bi::cvar_set (qstr::vr_reload_mode_npistol, Str (QI (bi::ftos (m_77533).bits ())));
						if (m_77533 == 0.0f)
						{
							QSETF (p, fld::ammo_nails, 771988, 0.0f);
						}
						else
						{
							QSETF (p, fld::ammo_nails, 771991, 100.0f);
							qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 0.0f);
						}
						qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
						break;
					case 3:
						// VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("reload mode %g: emptied, locked back (frame %g)", m,
						t23 = (E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f;
						// VRGetWeaponFrame(cVR_MainHand)));
						bi::sprintf (qstr::reload_mode_g_emptied_locked_back,
						             m_77533,
						             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
						qc::VR_Test_Check (t23, Str (QI (F (OFS_RETURN))));
						G->vr_npt_racks0 = G->vr_np_racks;
						if (m_77533 == 0.0f)
						{
							QSETF (p, fld::ammo_nails, 772023, 50.0f);
						}
						else
						{
							qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, qc::VR_NailPistol_MagSize ());
						}
						qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
						break;
					case 6:
						// VR_Test_Check(vr_np_racks == vr_npt_racks0 + 1 && VRGetWeaponFrame(cVR_MainHand) == 0, sprintf(
						t23 = (G->vr_np_racks == (G->vr_npt_racks0 + 1.0f)) &&
						      ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f);
						// VRGetWeaponFrame(cVR_MainHand)));
						bi::sprintf (qstr::reload_mode_g_loaded_again_re,
						             m_77533,
						             G->vr_np_racks - G->vr_npt_racks0,
						             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
						qc::VR_Test_Check (t23, Str (QI (F (OFS_RETURN))));
						bi::dprint (bi::sprintf (qstr::nptest_the_rack_in_reload_mode, m_77533));
						break;
				}
			}
			else if (s == 13.0f)
			{
				float f = G->vr_npt_frames;
				if (f == 1.0f)
				{
					bi::localcmd (qstr::tune_vr_nailpistol_slide_delay_0_2);
					qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, 0.0f);
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
					G->vr_npt_rackf = 0.0f;
				}
				else if (f == 4.0f)
				{
					// VR_Test_Check(VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("delay: emptied, locked back (frame %g)",
					t31 = (E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f;
					// VRGetWeaponFrame(cVR_MainHand)));
					bi::sprintf (qstr::delay_emptied_locked_back_frame_g,
					             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
					G->vr_npt_racks0 = G->vr_np_racks;
					G->vr_npt_shots0 = G->vr_np_shots;
					G->vr_npt_dry0 = G->vr_np_dry;
					F (OFS_RETURN) = qc::VR_NailPistol_MagSize ();
					qc::VRSetEntWeaponClip (Ent (p), qk::cVR_MainHand, F (OFS_RETURN));
					qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
				}
				else
				{
					if ((f > 4.0f) && (G->vr_npt_rackf == 0.0f) && (G->vr_np_racks > G->vr_npt_racks0))
					{
						G->vr_npt_rackf = f;
					}
				}
				if (f == 7.0f)
				{
					qc::VR_NPT_Trigger (1.0f);
				}
				if (f == 9.0f)
				{
					qc::VR_NPT_Trigger (0.0f);
				}
				if (f == 14.0f)
				{
					// VRGetWeaponFrame(cVR_MainHand) == 1, sprintf("delay: 0.19 s after the seat, still locked back (frame %g), "
					t31 = (G->vr_np_racks == G->vr_npt_racks0) && (G->vr_np_shots == G->vr_npt_shots0) &&
					      (G->vr_np_dry == G->vr_npt_dry0) &&
					      ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 1.0f);
					// "%g racks, a pull fired %g shots, %g dry clicks (want 0, 0, 0)", VRGetWeaponFrame(cVR_MainHand),
					float t39 = E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f);
					bi::sprintf (qstr::delay_0_19_s_after_the,
					             t39,
					             G->vr_np_racks - G->vr_npt_racks0,
					             G->vr_np_shots - G->vr_npt_shots0,
					             G->vr_np_dry - G->vr_npt_dry0);
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
				}
				if (f == 30.0f)
				{
					// VR_Test_Check(vr_np_racks == vr_npt_racks0 + 1 && VRGetWeaponFrame(cVR_MainHand) == 0 && vr_npt_rackf >= 21 &&
					t31 = (G->vr_np_racks == (G->vr_npt_racks0 + 1.0f)) &&
					      ((E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f)) == 0.0f) &&
					      (G->vr_npt_rackf >= 21.0f) && (G->vr_npt_rackf <= 24.0f);
					// "21-24), slide frame %g", vr_npt_rackf, VRGetWeaponFrame(cVR_MainHand)));
					bi::sprintf (qstr::delay_racked_once_at_frame_g,
					             G->vr_npt_rackf,
					             E (G->self)->weaponframe + (E (G->self)->weaponframe2 * 0.0f));
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
				}
				if (f == 32.0f)
				{
					qc::VR_NPT_Trigger (1.0f);
				}
				if (f == 40.0f)
				{
					t31 = G->vr_np_shots == (G->vr_npt_shots0 + 1.0f);
					bi::sprintf (qstr::delay_fires_once_closed_g_shots, G->vr_np_shots - G->vr_npt_shots0);
					qc::VR_Test_Check (t31, Str (QI (F (OFS_RETURN))));
					G->self = Ent (os);
					qc::VR_NPT_End ();
					QCPP_LEAVE ();
					return;
				}
			}
		}
	}
	G->self = Ent (os);
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
