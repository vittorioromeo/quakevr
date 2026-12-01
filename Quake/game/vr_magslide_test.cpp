// vr_magslide_test.cpp -- the game code of QuakeC's vr_magslide_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_magslide_test.h"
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
constexpr int VR_MST_Name = 21655;
constexpr int VR_MST_Pose = 21656;
constexpr int VR_MST_Give = 21657;
constexpr int VR_MST_Seat = 21658;
constexpr int VR_MST_Button = 21659;
constexpr int VR_MST_End = 21661;
constexpr int VR_MagSlide_TestFrame = 21662;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_new_one_seated_mid_slide {75397}; // "a new one seated mid-slide: the old free (%g), the new in..."
constexpr game::StrImm eject_time_0_free_at_once {75403}; // "Eject Time 0: free at once, a magazine of %g, popping out..."
constexpr game::StrImm free_at_its_end_a_magazine {75383}; // "free at its end: a magazine of %g"
constexpr game::StrImm it_pops_out_along_the_grip {75385}; // "it pops out along the grip's line at %.0f u/s (want %.0f)"
constexpr game::StrImm its_player_dead_mid_slide_free {75395}; // "its player dead mid-slide: free at once (a magazine of %g)"
constexpr game::StrImm magslide {75377}; // "magslide"
constexpr game::StrImm magslide_no_player_nl {75376}; // "magslide: no player\n"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm nothing_drawn_sliding_after_the_client {75396}; // "nothing drawn sliding after (the client's mode %g)"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm outward_dominant_0f_u_s_along {75387}; // "outward dominant: %.0f u/s along the grip against the han..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_from_2f_to_2f_along {75373}; // "%s: from %.2f to %.2f along the line (want %.2f to %.2f o..."
constexpr game::StrImm s_hand_s_on_the_well {75372}; // "%s, hand %s: on the well's line each of %g frames, the gu..."
constexpr game::StrImm s_no_jump_at_most_3f {75374}; // "%s: no jump: at most %.3f units a frame (want <= %.3f)"
constexpr game::StrImm seat_time_0_home_at_once {75404}; // "Seat Time 0: home at once, no slide"
constexpr game::StrImm seated_hand_s_loaded_at_once {75388}; // "seated, hand %s: loaded at once (clip %g)"
constexpr game::StrImm seating {75389}; // "seating"
constexpr game::StrImm sliding_out {75382}; // "sliding out"
constexpr game::StrImm step_g_timed_out_hand_s {75378}; // "step %g timed out (hand %s: magazine in %g, clip %g, out ..."
constexpr game::StrImm the_button_hand_s_out_of {75381}; // "the button, hand %s: out of the count at once (clip %g), ..."
constexpr game::StrImm the_gun_gone_mid_seat_nothing {75398}; // "the gun gone mid-seat: nothing drawn sliding (the client'..."
constexpr game::StrImm the_gun_gone_mid_slide_free {75394}; // "the gun gone mid-slide: free at once (a magazine of %g), ..."
constexpr game::StrImm the_hand_fast_against_it_0f {75392}; // "the hand fast against it: %.0f u/s still along the grip, ..."
constexpr game::StrImm the_hand_fast_with_it_0f {75393}; // "the hand fast with it: %.0f u/s along the grip"
constexpr game::StrImm the_hand_s_velocity_inherited_1f {75386}; // "the hand's velocity inherited: %.1f u/s of the hand's %.1..."
constexpr game::StrImm the_loose_one_where_the_slide {75384}; // "the loose one where the slide ended: %.2f units from the ..."
constexpr game::StrImm the_nailgun_loaded_at_once_clip {75399}; // "the nailgun: loaded at once (clip %g)"
constexpr game::StrImm the_nailgun_s_button_free_at {75401}; // "the nailgun's button: free at once as ever, no slide (out..."
constexpr game::StrImm the_nailgun_seating {75400}; // "the nailgun seating"
constexpr game::StrImm tune_vr_nailpistol_mag_eject_time {75402}; // "tune vr_nailpistol_mag_eject_time 0\ntune vr_nailpistol_m..."
constexpr game::StrImm tune_vr_nailpistol_mag_eject_time_2 {75405}; // "tune vr_nailpistol_mag_eject_time %g\ntune vr_nailpistol_..."
constexpr game::StrImm vr_magslide_test {52630}; // "vr_magslide_test"
constexpr game::StrImm vr_mock_button_s_secondary_s {75371}; // "vr_mock_button %s secondary %s\n"
constexpr game::StrImm vr_mock_hand_glide_0_6 {75380}; // "vr_mock_hand_glide 0.6\nvr_mock_hand_to %s by 40 0 -10\n"
constexpr game::StrImm vr_mock_hand_glide_0_nl {59417}; // "vr_mock_hand_glide 0\n"
constexpr game::StrImm vr_mock_hand_main_nl {75390}; // "vr_mock_hand main\n"
constexpr game::StrImm vr_mock_hand_off_nl {75391}; // "vr_mock_hand off\n"
constexpr game::StrImm vr_mock_hand_s_g_1 {75370}; // "vr_mock_hand %s %g 1.3 -0.35 %g %g %g\n"
constexpr game::StrImm vr_reload_mode_nail {52937}; // "vr_reload_mode_nail"
constexpr game::StrImm vr_reload_mode_npistol {52938}; // "vr_reload_mode_npistol"
constexpr game::StrImm vr_test_magslide {75375}; // "vr_test_magslide"
constexpr game::StrImm vr_test_magslide_g_nl {75379}; // "vr_test_magslide %g\n"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_magslide_test.qc:38
game::Str VR_MST_Name (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MST_Name);
	int ternary;
	// return xHand == cVR_MainHand ? "main" : "off";
	if (xHand == G->TRUE_)
	{
		ternary = qstr::main.id ();
		return game::Str (ternary);
	}
	ternary = qstr::off.id ();
	return game::Str (ternary);
}

// vr_magslide_test.qc:44
void VR_MST_Pose (float xTurn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MST_Pose);
	float side, ternary, t0, t1;
	// float side = vr_mst_hand == cVR_MainHand ? 0.25 : -0.25;
	if (G->vr_mst_hand == G->TRUE_)
	{
		ternary = 0.25f;
	}
	else
	{
		ternary = -0.25f;
	}
	side = ternary;
	// localcmd(sprintf("vr_mock_hand %s %g 1.3 -0.35 %g %g %g\n", VR_MST_Name(vr_mst_hand), side, 70 + 20 * sin(xTurn * 0.15),
	t0 = qc::VR_MST_Name (G->vr_mst_hand).bits ();
	t1 = 20.0f * qbi::sin (xTurn * 0.150000006f);
	// xTurn * 3, xTurn * 4));
	bi::localcmd (bi::sprintf (qstr::vr_mock_hand_s_g_1, t0, side, 70.0f + t1, xTurn * 3.0f, xTurn * 4.0f));
	// };
}

// vr_magslide_test.qc:52
void VR_MST_Give (float xWid, float xClip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MST_Give);
	float t3;
	int p;
	// entity p = vr_mst_player;
	p = G->vr_mst_player.ofs ();
	// entity os = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// VR_WeaponUtil_EntAddWeapon(p, xWid);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (p), xWid);
	// VRGiveEntWeapon(p, vr_mst_hand, xWid, 0, xClip);
	qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, xWid, 0.0f, xClip);
	// W_SetCurrentAmmoFor(vr_mst_hand);
	qc::W_SetCurrentAmmoFor (game::self (), G->vr_mst_hand);
	// if(VRGetEntWeapon(p, VRGetOtherHand(vr_mst_hand)) != WID_FIST)
	t3 = (G->cVR_OffHand * (G->vr_mst_hand != G->cVR_OffHand)) + (G->vr_mst_hand == G->cVR_OffHand);
	if (((E (p)->weapon * (t3 != G->cVR_OffHand)) + (E (p)->weapon2 * (t3 == G->cVR_OffHand))) != 0.0f)
	{
		// VRGiveEntWeapon(p, VRGetOtherHand(vr_mst_hand), WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p),
		                     (G->cVR_OffHand * (G->vr_mst_hand != G->cVR_OffHand)) + (G->vr_mst_hand == G->cVR_OffHand),
		                     0.0f,
		                     0.0f,
		                     0.0f);
	}
	// p.ammo_nails = 200;
	Ent (p).set (&qfields::ammo_nails, 200.0f);
	// self = os;
	// };
}

// vr_magslide_test.qc:69
void VR_MST_Seat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MST_Seat);
	float other;
	int p, r;
	// entity p = vr_mst_player;
	p = G->vr_mst_player.ofs ();
	// entity os = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// float other = VRGetOtherHand(vr_mst_hand);
	other = (G->cVR_OffHand * (G->vr_mst_hand != G->cVR_OffHand)) + (G->vr_mst_hand == G->cVR_OffHand);
	// VR_Reload_Take(other);
	qc::VR_Reload_Take (other);
	// entity r = VR_Carry_Held(p, other);
	r = qc::VR_Carry_Held (Ent (p), other).ofs ();
	// if(r)
	if (r)
	{
		// VR_Reload_MagAtWell(other, r);
		qc::VR_Reload_MagAtWell (other, Ent (r));
	}
	// self = os;
	// };
}

// vr_magslide_test.qc:85
void VR_MST_Button (game::Str xPress)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MST_Button);
	// localcmd(sprintf("vr_mock_button %s secondary %s\n", VR_MST_Name(vr_mst_hand), xPress));
	bi::localcmd (bi::sprintf (qstr::vr_mock_button_s_secondary_s, qc::VR_MST_Name (G->vr_mst_hand).bits (), xPress));
	// };
}

// vr_magslide_test.qc:92
void VR_MST_CheckSlide (game::Str xWhat, float xFirst, float xLast, float xStepMost)
{
	QCPP_ENTERF (21660);
	float full, off, n, first, last, step, t0, t1;
	// float full = cvar_hget(cvarh_vr_test_magslide_full);
	full = qbi::cvar_hget (G->cvarh_vr_test_magslide_full);
	// float off = cvar_hget(cvarh_vr_test_magslide_off);
	off = qbi::cvar_hget (G->cvarh_vr_test_magslide_off);
	// float n = cvar_hget(cvarh_vr_test_magslide_frames);
	n = qbi::cvar_hget (G->cvarh_vr_test_magslide_frames);
	// float first = cvar_hget(cvarh_vr_test_magslide_first);
	first = qbi::cvar_hget (G->cvarh_vr_test_magslide_first);
	// float last = cvar_hget(cvarh_vr_test_magslide_last);
	last = qbi::cvar_hget (G->cvarh_vr_test_magslide_last);
	// float step = cvar_hget(cvarh_vr_test_magslide_step);
	step = qbi::cvar_hget (G->cvarh_vr_test_magslide_step);
	// VR_Test_Check(n >= 4 && full > 0 && off < 0.02, sprintf("%s, hand %s: on the well's line each of %g frames, the gun turning (%.3f units off at most: want < 0.02
	t0 = (n >= 4.0f) && (full > 0.0f);
	t1 = off < 0.0199999996f;
	t0 = t0 && t1;
	// xWhat, VR_MST_Name(vr_mst_hand), n, off));
	I (OFS_RETURN) = qc::VR_MST_Name (G->vr_mst_hand).id ();
	bi::sprintf (qstr::s_hand_s_on_the_well, xWhat, F (OFS_RETURN), n, off);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(fabs(first - xFirst * full) < 0.03 * full && fabs(last - xLast * full) < 0.03 * full, sprintf(
	t0 = qbi::fabs (first - (xFirst * full)) < (0.0299999993f * full) &&
	     qbi::fabs (last - (xLast * full)) < (0.0299999993f * full);
	// "%s: from %.2f to %.2f along the line (want %.2f to %.2f of %.2f units)", xWhat, first, last, xFirst * full, xLast * full, full));
	bi::sprintf (qstr::s_from_2f_to_2f_along, xWhat, first, last, xFirst * full, xLast * full, full);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(step <= xStepMost * full, sprintf("%s: no jump: at most %.3f units a frame (want <= %.3f)", xWhat, step, xStepMost * full));
	t0 = step <= (xStepMost * full);
	bi::sprintf (qstr::s_no_jump_at_most_3f, xWhat, step, xStepMost * full);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// };
	QCPP_LEAVE ();
	return;
}

// vr_magslide_test.qc:107
void VR_MST_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MST_End);
	// cvar_set("vr_reload_mode_npistol", ftos(vr_mst_mode0));
	bi::cvar_set (qstr::vr_reload_mode_npistol, game::Str (QI (bi::ftos (G->vr_mst_mode0).bits ())));
	// cvar_set("vr_reload_mode_nail", ftos(vr_mst_mode1));
	bi::cvar_set (qstr::vr_reload_mode_nail, game::Str (QI (bi::ftos (G->vr_mst_mode1).bits ())));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_mst_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, game::Str (QI (bi::ftos (G->vr_mst_grip).bits ())));
	// cvar_set("vr_test_magslide", "0");
	bi::cvar_set (qstr::vr_test_magslide, qstr::n0);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_mst_step = 0;
	G->vr_mst_step = 0.0f;
	// };
}

// vr_magslide_test.qc:117
void VR_MagSlide_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MagSlide_TestFrame);
	[[maybe_unused]] float full;
	float req, bit, ternary, s, f, eject, seat, pop, share, mode, ejectStep, seatStep, ternary_77513, ternary_77514,
	    ternary_77515, ternary_77516, ternary_77517, ternary_77518, ternary_77519, ternary_77520, ternary_77521, along,
	    ternary_77536, ternary_77537, hp, t0, t1, t2, t10, t11, t12;
	int p, r, os9, m15;
	glm::vec3 way, end, hand, got, hv, w9, v9, v0, v1;
	// float req = cvar_hget(cvarh_vr_magslide_test);
	req = qbi::cvar_hget (G->cvarh_vr_magslide_test);
	// if(req)
	if (req != 0.0f)
	{
		// cvar_set("vr_magslide_test", "0");
		bi::cvar_set (qstr::vr_magslide_test, qstr::n0);
		// vr_mst_player = VR_Player();
		G->vr_mst_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_mst_player) { dprint("magslide: no player\n"); return; }
		if (!G->vr_mst_player)
		{
			bi::dprint (qstr::magslide_no_player_nl);
			return;
		}
		// if(req == 2)
		if (req == 2.0f)
		{
			// vr_mst_hand = cVR_MainHand;
			G->vr_mst_hand = G->TRUE_;
			// VR_MST_Seat();
			qc::VR_MST_Seat ();
			// return;
			return;
		}
		// VR_Test_Begin("magslide");
		qc::VR_Test_Begin (qstr::magslide);
		// vr_mst_mode0 = cvar_hget(cvarh_vr_reload_mode_npistol);
		G->vr_mst_mode0 = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
		// vr_mst_mode1 = cvar_hget(cvarh_vr_reload_mode_nail);
		G->vr_mst_mode1 = qbi::cvar_hget (G->cvarh_vr_reload_mode_nail);
		// vr_mst_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_mst_grip = qbi::cvar_hget (G->cvarh_vr_weapon_grip_mode);
		// vr_mst_eject0 = cvar_hget(cvarh_vr_nailpistol_mag_eject_time);
		G->vr_mst_eject0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_time);
		// vr_mst_seat0 = cvar_hget(cvarh_vr_nailpistol_mag_seat_time);
		G->vr_mst_seat0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_seat_time);
		// cvar_set("vr_reload_mode_npistol", "3");
		bi::cvar_set (qstr::vr_reload_mode_npistol, qstr::n3);
		// cvar_set("vr_reload_mode_nail", "3");
		bi::cvar_set (qstr::vr_reload_mode_nail, qstr::n3);
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// vr_mst_hand = cVR_MainHand;
		G->vr_mst_hand = G->TRUE_;
		// vr_mst_step = 1;
		G->vr_mst_step = 1.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// vr_mst_seen = 0;
		G->vr_mst_seen = 0.0f;
		// vr_mst_turn = 0;
		G->vr_mst_turn = 0.0f;
		// vr_mst_r0 = vr_reload_out_r;
		G->vr_mst_r0 = G->vr_reload_out_r;
	}
	// if(!vr_mst_step) return;
	if (!QI (G->vr_mst_step))
	{
		return;
	}
	// entity p = vr_mst_player;
	p = G->vr_mst_player.ofs ();
	// float bit = vr_mst_hand == cVR_MainHand ? 2 : 1;
	if (G->vr_mst_hand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float s = vr_mst_step;
	s = G->vr_mst_step;
	// float f = ++vr_mst_frames;
	G->vr_mst_frames = G->vr_mst_frames + 1.0f;
	f = G->vr_mst_frames;
	// if(f > 72 * 5) // (a safety net only: a stuck step)
	if (f > 360.0f)
	{
		// VR_Test_Check(FALSE, sprintf("step %g timed out (hand %s: magazine in %g, clip %g, out bits %g, client mode %g)", s, VR_MST_Name(vr_mst_hand), VR_Reload_MagIn(p
		I (OFS_RETURN) = qc::VR_MST_Name (G->vr_mst_hand).id ();
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand);
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_test_magslide_mode);
		bi::sprintf (qstr::step_g_timed_out_hand_s, s, t0, t1, t2, E (p)->vr_mag_out, F (OFS_RETURN));
		qc::VR_Test_Check (G->cVR_OffHand, game::Str (QI (F (OFS_RETURN))));
		// VR_MST_End();
		qc::VR_MST_End ();
		// return;
		return;
	}
	// vr_mst_turn++;
	G->vr_mst_turn = G->vr_mst_turn + 1.0f;
	// float eject = cvar_hget(cvarh_vr_nailpistol_mag_eject_time);
	eject = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_time);
	// float seat = cvar_hget(cvarh_vr_nailpistol_mag_seat_time);
	seat = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_seat_time);
	// float pop = cvar_hget(cvarh_vr_nailpistol_mag_eject_speed);
	pop = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_speed);
	// float share = cvar_hget(cvarh_vr_nailpistol_mag_eject_hand);
	share = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_hand);
	// float full = cvar_hget(cvarh_vr_test_magslide_full);
	full = qbi::cvar_hget (G->cvarh_vr_test_magslide_full);
	// float mode = cvar_hget(cvarh_vr_test_magslide_mode);
	mode = qbi::cvar_hget (G->cvarh_vr_test_magslide_mode);
	// float ejectStep = 2.5 / (72 * max(eject - 1 / 72, 0.01));
	t0 = 72.0f * qbi::max_ (eject - 0.013888889f, 0.00999999978f);
	ejectStep = 2.5f / t0;
	// float seatStep = 2.5 / (72 * max(seat, 0.01));
	t0 = 72.0f * qbi::max_ (seat, 0.00999999978f);
	seatStep = 2.5f / t0;
	// if(s == 1 || s == 6 || s == 11 || s == 12 || s == 13)
	t0 = (s == 1.0f) || (s == 6.0f);
	t0 = t0 || (s == 11.0f);
	t0 = t0 || (s == 12.0f);
	if (t0 || (s == 13.0f))
	{
		// if(f == 1)
		if (f == 1.0f)
		{
			// VR_MST_Give(WID_NAILPISTOL, 12);
			qc::VR_MST_Give (29.0f, 12.0f);
			// localcmd(sprintf("vr_test_magslide %g\n", vr_mst_hand == cVR_MainHand ? 1 : 2));
			if (G->vr_mst_hand == G->TRUE_)
			{
				ternary_77513 = 1.0f;
			}
			else
			{
				ternary_77513 = 2.0f;
			}
			bi::localcmd (bi::sprintf (qstr::vr_test_magslide_g_nl, ternary_77513));
			// VR_MST_Pose(0);
			qc::VR_MST_Pose (0.0f);
			// return;
			return;
		}
		// if(f < 12) { return; }
		if (f < 12.0f)
		{
			return;
		}
		// if(s == 6 && f == 12)
		if ((s == 6.0f) && (f == 12.0f))
		{
			// localcmd(sprintf("vr_mock_hand_glide 0.6\nvr_mock_hand_to %s by 40 0 -10\n", VR_MST_Name(vr_mst_hand)));
			I (OFS_RETURN) = qc::VR_MST_Name (G->vr_mst_hand).id ();
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_6, F (OFS_RETURN)));
			// return;
			return;
		}
		// if(s == 6 && f < 18) { return; }
		if ((s == 6.0f) && (f < 18.0f))
		{
			return;
		}
		// VR_MST_Button("1");
		qc::VR_MST_Button (qstr::n1);
		// vr_mst_step = s == 1 ? 2 : s == 6 ? 7 : s == 11 ? 21 : s == 12 ? 31 : 41;
		if (s == 1.0f)
		{
			ternary_77514 = 2.0f;
		}
		else
		{
			if (s == 6.0f)
			{
				ternary_77515 = 7.0f;
			}
			else
			{
				if (s == 11.0f)
				{
					ternary_77516 = 21.0f;
				}
				else
				{
					if (s == 12.0f)
					{
						ternary_77517 = 31.0f;
					}
					else
					{
						ternary_77517 = 41.0f;
					}
					ternary_77516 = ternary_77517;
				}
				ternary_77515 = ternary_77516;
			}
			ternary_77514 = ternary_77515;
		}
		G->vr_mst_step = ternary_77514;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// vr_mst_seen = 0;
		G->vr_mst_seen = 0.0f;
		// vr_mst_r0 = vr_reload_out_r;
		G->vr_mst_r0 = G->vr_reload_out_r;
		// return;
		return;
	}
	// if(s == 2 || s == 7 || s == 21 || s == 31 || s == 41)
	t0 = (s == 2.0f) || (s == 7.0f);
	t0 = t0 || (s == 21.0f);
	t0 = t0 || (s == 31.0f);
	t1 = s == 41.0f;
	if (t0 || t1)
	{
		// if(!(p.vr_mag_out & bit)) { if(s != 7) { VR_MST_Pose(vr_mst_turn); } return; }
		if (!QI ((float)((int)E (p)->vr_mag_out & (int)bit)))
		{
			if (s != 7.0f)
			{
				qc::VR_MST_Pose (G->vr_mst_turn);
			}
			return;
		}
		// VR_Test_Check(!VR_Reload_MagIn(p, vr_mst_hand) && VRGetEntWeaponClip(p, vr_mst_hand) == 0 && vr_reload_out_r == vr_mst_r0, sprintf(
		t0 = !qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) && qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) == 0.0f;
		t0 = t0 && (G->vr_reload_out_r == G->vr_mst_r0);
		// "the button, hand %s: out of the count at once (clip %g), not loose yet", VR_MST_Name(vr_mst_hand), VRGetEntWeaponClip(p, vr_mst_hand)));
		I (OFS_RETURN) = qc::VR_MST_Name (G->vr_mst_hand).id ();
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (qstr::the_button_hand_s_out_of, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_MST_Button("0");
		qc::VR_MST_Button (qstr::n0);
		// vr_mst_step = s == 2 ? 3 : s == 7 ? 8 : s == 21 ? 22 : s == 31 ? 32 : 42;
		if (s == 2.0f)
		{
			ternary_77518 = 3.0f;
		}
		else
		{
			if (s == 7.0f)
			{
				ternary_77519 = 8.0f;
			}
			else
			{
				if (s == 21.0f)
				{
					ternary_77520 = 22.0f;
				}
				else
				{
					if (s == 31.0f)
					{
						ternary_77521 = 32.0f;
					}
					else
					{
						ternary_77521 = 42.0f;
					}
					ternary_77520 = ternary_77521;
				}
				ternary_77519 = ternary_77520;
			}
			ternary_77518 = ternary_77519;
		}
		G->vr_mst_step = ternary_77518;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 3 || s == 8)
	t1 = s == 8.0f;
	if ((s == 3.0f) || t1)
	{
		// if(s == 3) { VR_MST_Pose(vr_mst_turn); }
		if (s == 3.0f)
		{
			qc::VR_MST_Pose (G->vr_mst_turn);
		}
		// if(p.vr_mag_out & bit) { return; }
		if ((float)((int)E (p)->vr_mag_out & (int)bit) != 0.0f)
		{
			return;
		}
		// VR_MST_CheckSlide("sliding out", 0, 1, ejectStep);
		qc::VR_MST_CheckSlide (qstr::sliding_out, 0.0f, 1.0f, ejectStep);
		// entity r = vr_reload_out_r;
		r = G->vr_reload_out_r.ofs ();
		// vector way = vr_reload_out_way;
		way = G->vr_reload_out_way;
		// VR_Test_Check(r != vr_mst_r0 && r.vr_ammo_count == 12 && r.vr_ammo_wid == WID_NAILPISTOL, sprintf("free at its end: a magazine of %g", r.vr_ammo_count));
		t0 = r != G->vr_mst_r0.ofs ();
		if (QI (t0))
		{
			t1 = E (r)->vr_ammo_count == 12.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (r)->vr_ammo_wid == 29.0f;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::free_at_its_end_a_magazine, E (r)->vr_ammo_count);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vector end = '1 0 0' * cvar_hget(cvarh_vr_test_magslide_x) + '0 1 0' * cvar_hget(cvarh_vr_test_magslide_y) + '0 0 1' * cvar_hget(cvarh_vr_test_magslide_z);
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_test_magslide_x);
		v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_test_magslide_y);
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_test_magslide_z);
		end = v0 + v1;
		// VR_Test_Check(vlen(vr_reload_out_at - end) < 1.5, sprintf("the loose one where the slide ended: %.2f units from the magazine last drawn (want < 1.5)", vlen(vr_r
		t0 = qbi::vlen (G->vr_reload_out_at - end) < 1.5f;
		F (OFS_RETURN) = qbi::vlen (G->vr_reload_out_at - end);
		bi::sprintf (qstr::the_loose_one_where_the_slide, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vector hand = vr_reload_out_hand * share;
		hand = G->vr_reload_out_hand * share;
		// float along = vr_reload_out_vel * way;
		along = qdot (G->vr_reload_out_vel, way);
		// if(s == 3)
		if (s == 3.0f)
		{
			// VR_Test_Check(fabs(along - pop) < 1 + vlen(hand), sprintf("it pops out along the grip's line at %.0f u/s (want %.0f)", along, pop));
			t0 = qbi::fabs (along - pop);
			t1 = 1.0f + qbi::vlen (hand);
			t0 = t0 < t1;
			bi::sprintf (qstr::it_pops_out_along_the_grip, along, pop);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// else
			// vector got = vr_reload_out_vel - way * pop;
		}
		else
		{
			got = G->vr_reload_out_vel - (way * pop);
			// VR_Test_Check(vlen(hand) > 10 && vlen(got - hand) < 1, sprintf("the hand's velocity inherited: %.1f u/s of the hand's %.1f (share %g; %.1f off)",
			t0 = qbi::vlen (hand) > 10.0f && qbi::vlen (got - hand) < 1.0f;
			// vlen(got), vlen(vr_reload_out_hand), share, vlen(got - hand)));
			t1 = qbi::vlen (got);
			t2 = qbi::vlen (G->vr_reload_out_hand);
			F (OFS_RETURN) = qbi::vlen (got - hand);
			bi::sprintf (qstr::the_hand_s_velocity_inherited_1f, t1, t2, share, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(along > vlen(hand), sprintf("outward dominant: %.0f u/s along the grip against the hand's %.0f", along, vlen(hand)));
			t0 = along > qbi::vlen (hand);
			F (OFS_RETURN) = qbi::vlen (hand);
			bi::sprintf (qstr::outward_dominant_0f_u_s_along, along, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// localcmd("vr_mock_hand_glide 0\n");
			bi::localcmd (qstr::vr_mock_hand_glide_0_nl);
			// vr_mst_step = s == 3 ? 4 : 9;
		}
		if (s == 3.0f)
		{
			ternary_77536 = 4.0f;
		}
		else
		{
			ternary_77536 = 9.0f;
		}
		G->vr_mst_step = ternary_77536;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 4 || s == 9)
	if ((s == 4.0f) || (s == 9.0f))
	{
		// VR_MST_Seat();
		qc::VR_MST_Seat ();
		// VR_Test_Check(VR_Reload_MagIn(p, vr_mst_hand) && VRGetEntWeaponClip(p, vr_mst_hand) == 12, sprintf("seated, hand %s: loaded at once (clip %g)",
		t0 = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) == 12.0f;
		}
		t0 = t0 && t1;
		// VR_MST_Name(vr_mst_hand), VRGetEntWeaponClip(p, vr_mst_hand)));
		I (OFS_RETURN) = qc::VR_MST_Name (G->vr_mst_hand).id ();
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (qstr::seated_hand_s_loaded_at_once, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_mst_step = s == 4 ? 5 : 10;
		if (s == 4.0f)
		{
			ternary_77537 = 5.0f;
		}
		else
		{
			ternary_77537 = 10.0f;
		}
		G->vr_mst_step = ternary_77537;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// vr_mst_seen = 0;
		G->vr_mst_seen = 0.0f;
		// return;
		return;
	}
	// if(s == 5 || s == 10)
	t1 = s == 10.0f;
	if ((s == 5.0f) || t1)
	{
		// VR_MST_Pose(vr_mst_turn);
		qc::VR_MST_Pose (G->vr_mst_turn);
		// if(mode == 1) { vr_mst_seen = 1; return; }
		if (mode == 1.0f)
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		// if(!vr_mst_seen) { return; }
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		// VR_MST_CheckSlide("seating", 1, 0, seatStep);
		qc::VR_MST_CheckSlide (qstr::seating, 1.0f, 0.0f, seatStep);
		// if(s == 5)
		if (s == 5.0f)
		{
			// vr_mst_step = 6;
			G->vr_mst_step = 6.0f;
			// vr_mst_frames = 0;
			G->vr_mst_frames = 0.0f;
			// return;
			return;
		}
		// if(vr_mst_hand == cVR_MainHand)
		if (G->vr_mst_hand == G->TRUE_)
		{
			// VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
			// localcmd("vr_mock_hand main\n");
			bi::localcmd (qstr::vr_mock_hand_main_nl);
			// vr_mst_hand = cVR_OffHand;
			G->vr_mst_hand = G->cVR_OffHand;
			// vr_mst_step = 1;
			G->vr_mst_step = 1.0f;
			// vr_mst_frames = 0;
			G->vr_mst_frames = 0.0f;
			// return;
			return;
		}
		// VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
		// localcmd("vr_mock_hand off\n");
		bi::localcmd (qstr::vr_mock_hand_off_nl);
		// vr_mst_hand = cVR_MainHand;
		G->vr_mst_hand = G->TRUE_;
		// entity os9 = self;
		os9 = G->self.ofs ();
		// vector hv = p.handvel;
		hv = E (p)->handvel;
		// vector w9 = '0 0 -1';
		w9 = glm::vec3 (0.0f, 0.0f, -1.0f);
		// p.handvel = '0 0 40';
		Ent (p).set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 40.0f));
		// vector v9 = VR_Reload_MagOutVel(p, cVR_MainHand, w9);
		v9 = qc::VR_Reload_MagOutVel (Ent (p), G->TRUE_, w9);
		// VR_Test_Check(v9 * w9 > vlen(v9 - w9 * pop) && vlen(v9 - w9 * pop) <= pop * vr_reload_out_hand_most + 0.01, sprintf(
		t0 = qdot (v9, w9);
		t0 = t0 > qbi::vlen (v9 - (w9 * pop)) &&
		     qbi::vlen (v9 - (w9 * pop)) <= ((pop * G->vr_reload_out_hand_most) + 0.00999999978f);
		// "the hand fast against it: %.0f u/s still along the grip, the hand's %.0f (at most %.2f of the pop)", v9 * w9, vlen(v9 - w9 * pop), vr_reload_out_hand_most));
		t1 = qdot (v9, w9);
		F (OFS_RETURN) = qbi::vlen (v9 - (w9 * pop));
		bi::sprintf (qstr::the_hand_fast_against_it_0f, t1, F (OFS_RETURN), G->vr_reload_out_hand_most);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// p.handvel = '0 0 -40';
		Ent (p).set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, -40.0f));
		// v9 = VR_Reload_MagOutVel(p, cVR_MainHand, w9);
		v9 = qc::VR_Reload_MagOutVel (Ent (p), G->TRUE_, w9);
		// VR_Test_Check(v9 * w9 > pop, sprintf("the hand fast with it: %.0f u/s along the grip", v9 * w9));
		t0 = qdot (v9, w9) > pop;
		bi::sprintf (qstr::the_hand_fast_with_it_0f, qdot (v9, w9));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// p.handvel = hv;
		Ent (p).set (&qfields::handvel, hv);
		// self = os9;
		G->self = Ent (os9);
		// vr_mst_step = 11;
		G->vr_mst_step = 11.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 22)
	if (s == 22.0f)
	{
		// if(mode == 2 && !vr_mst_seen) { vr_mst_seen = 1; return; }
		if ((mode == 2.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		// if(!vr_mst_seen) { return; }
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		// VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
		// vr_mst_step = 23;
		G->vr_mst_step = 23.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 23)
	if (s == 23.0f)
	{
		// if(f < 3) { return; }
		if (f < 3.0f)
		{
			return;
		}
		// VR_Test_Check(!(p.vr_mag_out & bit) && vr_reload_out_r != vr_mst_r0 && vr_reload_out_r.vr_ammo_count == 12 && mode == 0, sprintf(
		t1 = G->vr_reload_out_r != G->vr_mst_r0;
		t0 = (!(float)((int)E (p)->vr_mag_out & (int)bit)) && t1;
		if (QI (t0))
		{
			t1 = E (G->vr_reload_out_r)->vr_ammo_count == 12.0f;
		}
		t0 = t0 && t1;
		t0 = t0 && (mode == 0.0f);
		// "the gun gone mid-slide: free at once (a magazine of %g), nothing sliding (the client's mode %g)", vr_reload_out_r.vr_ammo_count, mode));
		bi::sprintf (qstr::the_gun_gone_mid_slide_free, E (G->vr_reload_out_r)->vr_ammo_count, mode);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_mst_step = 12;
		G->vr_mst_step = 12.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 32)
	if (s == 32.0f)
	{
		// if(mode == 2 && !vr_mst_seen) { vr_mst_seen = 1; return; }
		if ((mode == 2.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		// if(!vr_mst_seen) { return; }
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		// entity os32 = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// float hp = p.health;
			hp = E (p)->health;
			// p.health = -1;
			Ent (p).set (&qfields::health, -1.0f);
			// VR_Reload_MagOutFrame();
			qc::VR_Reload_MagOutFrame (game::self ());
			// p.health = hp;
			Ent (p).set (&qfields::health, hp);
			// self = os32;
		}
		// VR_Test_Check(!(p.vr_mag_out & bit) && vr_reload_out_r != vr_mst_r0 && vr_reload_out_r.vr_ammo_count == 12, sprintf(
		t1 = G->vr_reload_out_r != G->vr_mst_r0;
		t0 = (!(float)((int)E (p)->vr_mag_out & (int)bit)) && t1;
		if (QI (t0))
		{
			t1 = E (G->vr_reload_out_r)->vr_ammo_count == 12.0f;
		}
		t0 = t0 && t1;
		// "its player dead mid-slide: free at once (a magazine of %g)", vr_reload_out_r.vr_ammo_count));
		bi::sprintf (qstr::its_player_dead_mid_slide_free, E (G->vr_reload_out_r)->vr_ammo_count);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_mst_step = 33;
		G->vr_mst_step = 33.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 33)
	if (s == 33.0f)
	{
		// if(f < 3) { return; }
		if (f < 3.0f)
		{
			return;
		}
		// VR_Test_Check(mode == 0, sprintf("nothing drawn sliding after (the client's mode %g)", mode));
		t0 = mode == 0.0f;
		bi::sprintf (qstr::nothing_drawn_sliding_after_the_client, mode);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_mst_step = 13;
		G->vr_mst_step = 13.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 42)
	if (s == 42.0f)
	{
		// if(mode == 2 && !vr_mst_seen) { vr_mst_seen = 1; return; }
		if ((mode == 2.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		// if(!vr_mst_seen) { return; }
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		// VR_MST_Seat();
		qc::VR_MST_Seat ();
		// VR_Test_Check(!(p.vr_mag_out & bit) && vr_reload_out_r != vr_mst_r0 && vr_reload_out_r.vr_ammo_count == 12 && VR_Reload_MagIn(p, vr_mst_hand) &&
		t1 = G->vr_reload_out_r != G->vr_mst_r0;
		t0 = (!(float)((int)E (p)->vr_mag_out & (int)bit)) && t1;
		if (QI (t0))
		{
			t1 = E (G->vr_reload_out_r)->vr_ammo_count == 12.0f;
		}
		t0 = (t0 && t1) && qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand);
		if (QI (t0))
		{
			// VRGetEntWeaponClip(p, vr_mst_hand) == 12, sprintf("a new one seated mid-slide: the old free (%g), the new in (clip %g)",
			t1 = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) == 12.0f;
		}
		t0 = t0 && t1;
		// vr_reload_out_r.vr_ammo_count, VRGetEntWeaponClip(p, vr_mst_hand)));
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (qstr::a_new_one_seated_mid_slide, E (G->vr_reload_out_r)->vr_ammo_count, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_mst_step = 43;
		G->vr_mst_step = 43.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// vr_mst_seen = 0;
		G->vr_mst_seen = 0.0f;
		// return;
		return;
	}
	// if(s == 43)
	if (s == 43.0f)
	{
		// if(mode == 1 && !vr_mst_seen) { vr_mst_seen = 1; VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0); return; }
		if ((mode == 1.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
			return;
		}
		// if(!vr_mst_seen) { return; }
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		// if(f < 4) { return; }
		if (f < 4.0f)
		{
			return;
		}
		// VR_Test_Check(mode == 0, sprintf("the gun gone mid-seat: nothing drawn sliding (the client's mode %g)", mode));
		t0 = mode == 0.0f;
		bi::sprintf (qstr::the_gun_gone_mid_seat_nothing, mode);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// vr_mst_step = 15;
		G->vr_mst_step = 15.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 15)
	if (s == 15.0f)
	{
		// if(f == 1)
		if (f == 1.0f)
		{
			// VR_MST_Give(WID_NAILGUN, 0);
			qc::VR_MST_Give (6.0f, 0.0f);
			// VRSetEntWeaponFlags(p, vr_mst_hand, VRGetEntWeaponFlags(p, vr_mst_hand) | QVR_WPNFLAG_NOMAG);
			qc::VRSetEntWeaponFlags (Ent (p),
			                         G->vr_mst_hand,
			                         (float)((int)((E (p)->weaponflags * (G->vr_mst_hand != G->cVR_OffHand)) +
			                                       (E (p)->weaponflags2 * (G->vr_mst_hand == G->cVR_OffHand))) |
			                                 (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
			// VR_MST_Pose(0);
			qc::VR_MST_Pose (0.0f);
			// return;
			return;
		}
		// if(f < 12) { return; }
		if (f < 12.0f)
		{
			return;
		}
		// entity os15 = self;
		// self = p;
		{
			const SelfScope selfScope2 {Ent (p)};
			// VR_Reload_Take(VRGetOtherHand(vr_mst_hand));
			qc::VR_Reload_Take (
			    (G->cVR_OffHand * (G->vr_mst_hand != G->cVR_OffHand)) + float (G->vr_mst_hand == G->cVR_OffHand));
			// entity m15 = VR_Carry_Held(p, VRGetOtherHand(vr_mst_hand));
			m15 = qc::VR_Carry_Held (Ent (p),
			                         (G->cVR_OffHand * (G->vr_mst_hand != G->cVR_OffHand)) +
			                             (G->vr_mst_hand == G->cVR_OffHand))
			          .ofs ();
			// if(m15) { VR_Reload_MagAtWell(VRGetOtherHand(vr_mst_hand), m15); }
			if (m15)
			{
				qc::VR_Reload_MagAtWell ((G->cVR_OffHand * (G->vr_mst_hand != G->cVR_OffHand)) +
				                             float (G->vr_mst_hand == G->cVR_OffHand),
				                         Ent (m15));
			}
			// self = os15;
		}
		// VR_Test_Check(VR_Reload_MagIn(p, vr_mst_hand) && VRGetEntWeaponClip(p, vr_mst_hand) > 0, sprintf("the nailgun: loaded at once (clip %g)", VRGetEntWeaponClip(p,
		t10 = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand);
		t11 = t10 != 0.0f;
		if (QI (t11))
		{
			t11 = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) > 0.0f;
		}
		t10 = t10 && t11;
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (qstr::the_nailgun_loaded_at_once_clip, F (OFS_RETURN));
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		// vr_mst_step = 16;
		G->vr_mst_step = 16.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// vr_mst_seen = 0;
		G->vr_mst_seen = 0.0f;
		// return;
		return;
	}
	// if(s == 16)
	if (s == 16.0f)
	{
		// VR_MST_Pose(vr_mst_turn);
		qc::VR_MST_Pose (G->vr_mst_turn);
		// if(mode == 1) { vr_mst_seen = 1; return; }
		if (mode == 1.0f)
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		// if(!vr_mst_seen) { return; }
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		// VR_MST_CheckSlide("the nailgun seating", 1, 0, 2.5 / (72 * cvar_hget(cvarh_vr_reload_mag_seat_time)));
		t10 = 72.0f * qbi::cvar_hget (G->cvarh_vr_reload_mag_seat_time);
		qc::VR_MST_CheckSlide (qstr::the_nailgun_seating, 1.0f, 0.0f, 2.5f / t10);
		// VR_MST_Button("1");
		qc::VR_MST_Button (qstr::n1);
		// vr_mst_r0 = vr_reload_out_r;
		G->vr_mst_r0 = G->vr_reload_out_r;
		// vr_mst_step = 17;
		G->vr_mst_step = 17.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 17)
	if (s == 17.0f)
	{
		// if(VR_Reload_MagIn(p, vr_mst_hand)) { return; }
		t10 = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) != 0.0f;
		if (QI (t10))
		{
			return;
		}
		// VR_Test_Check(!p.vr_mag_out && vr_reload_out_r == vr_mst_r0 && f < 10, sprintf("the nailgun's button: free at once as ever, no slide (out bits %g)", p.vr_mag_ou
		t10 = (!E (p)->vr_mag_out) && (G->vr_reload_out_r == G->vr_mst_r0);
		t10 = t10 && (f < 10.0f);
		bi::sprintf (qstr::the_nailgun_s_button_free_at, E (p)->vr_mag_out);
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		// VR_MST_Button("0");
		qc::VR_MST_Button (qstr::n0);
		// vr_mst_step = 18;
		G->vr_mst_step = 18.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 18)
	if (s == 18.0f)
	{
		// if(f == 1)
		if (f == 1.0f)
		{
			// localcmd("tune vr_nailpistol_mag_eject_time 0\ntune vr_nailpistol_mag_seat_time 0\n");
			bi::localcmd (qstr::tune_vr_nailpistol_mag_eject_time);
			// VR_MST_Give(WID_NAILPISTOL, 12);
			qc::VR_MST_Give (29.0f, 12.0f);
			// return;
			return;
		}
		// if(f < 12) { return; }
		if (f < 12.0f)
		{
			return;
		}
		// VR_MST_Button("1");
		qc::VR_MST_Button (qstr::n1);
		// vr_mst_r0 = vr_reload_out_r;
		G->vr_mst_r0 = G->vr_reload_out_r;
		// vr_mst_step = 19;
		G->vr_mst_step = 19.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// return;
		return;
	}
	// if(s == 19)
	if (s == 19.0f)
	{
		// if(VR_Reload_MagIn(p, vr_mst_hand)) { return; }
		t10 = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) != 0.0f;
		if (QI (t10))
		{
			return;
		}
		// VR_Test_Check(!p.vr_mag_out && vr_reload_out_r != vr_mst_r0 && vr_reload_out_r.vr_ammo_count == 12 && fabs(vr_reload_out_vel * vr_reload_out_way - pop) < 1 + vl
		t11 = G->vr_reload_out_r != G->vr_mst_r0;
		t10 = (!E (p)->vr_mag_out) && t11;
		if (QI (t10))
		{
			t11 = E (G->vr_reload_out_r)->vr_ammo_count == 12.0f;
		}
		t10 = t10 && t11;
		if (QI (t10))
		{
			t11 = qbi::fabs (qdot (G->vr_reload_out_vel, G->vr_reload_out_way) - pop);
			t12 = 1.0f + qbi::vlen (G->vr_reload_out_hand * share);
			t11 = t11 < t12;
		}
		t10 = t10 && t11;
		// sprintf("Eject Time 0: free at once, a magazine of %g, popping out at %.0f u/s", vr_reload_out_r.vr_ammo_count, vr_reload_out_vel * vr_reload_out_way));
		bi::sprintf (qstr::eject_time_0_free_at_once,
		             E (G->vr_reload_out_r)->vr_ammo_count,
		             qdot (G->vr_reload_out_vel, G->vr_reload_out_way));
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		// VR_MST_Button("0");
		qc::VR_MST_Button (qstr::n0);
		// VR_MST_Seat();
		qc::VR_MST_Seat ();
		// vr_mst_step = 20;
		G->vr_mst_step = 20.0f;
		// vr_mst_frames = 0;
		G->vr_mst_frames = 0.0f;
		// vr_mst_seen = 0;
		G->vr_mst_seen = 0.0f;
		// return;
		return;
	}
	// if(s == 20)
	if (s == 20.0f)
	{
		// if(mode != 0) { vr_mst_seen = 1; }
		if (mode != 0.0f)
		{
			G->vr_mst_seen = 1.0f;
		}
		// if(f < 6) { return; }
		if (f < 6.0f)
		{
			return;
		}
		// VR_Test_Check(!vr_mst_seen && VR_Reload_MagIn(p, vr_mst_hand), "Seat Time 0: home at once, no slide");
		t10 = !G->vr_mst_seen;
		if (QI (t10))
		{
			F (OFS_RETURN) = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand);
		}
		qc::VR_Test_Check (float (t10 && F (OFS_RETURN)), qstr::seat_time_0_home_at_once);
		// localcmd(sprintf("tune vr_nailpistol_mag_eject_time %g\ntune vr_nailpistol_mag_seat_time %g\n", 0.14, 0.12));
		bi::localcmd (bi::sprintf (qstr::tune_vr_nailpistol_mag_eject_time_2, 0.140000001f, 0.119999997f));
		// localcmd("vr_mock_hand main\n");
		bi::localcmd (qstr::vr_mock_hand_main_nl);
		// VR_MST_End();
		qc::VR_MST_End ();
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MST_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_MST_Name (F (OFS_PARM0)).id ();
}
void VR_MST_Pose ()
{
	float* const qg = qcvm->globals;
	qc::VR_MST_Pose (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_MST_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_MST_Give (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_MST_Seat ()
{
	float* const qg = qcvm->globals;
	qc::VR_MST_Seat ();
	QCPP_DONEG ();
}
void VR_MST_Button ()
{
	float* const qg = qcvm->globals;
	qc::VR_MST_Button (game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MST_CheckSlide ()
{
	float* const qg = qcvm->globals;
	qc::VR_MST_CheckSlide (game::Str (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_MST_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_MST_End ();
	QCPP_DONEG ();
}
void VR_MagSlide_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_MagSlide_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
