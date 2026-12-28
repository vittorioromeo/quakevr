// vr_magslide_test.cpp -- the game code of QuakeC's vr_magslide_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_magslide_test.h"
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
constexpr int VR_MST_Name = 21655;
constexpr int VR_MST_Pose = 21656;
constexpr int VR_MST_Give = 21657;
constexpr int VR_MST_Seat = 21658;
constexpr int VR_MST_Button = 21659;
constexpr int VR_MST_End = 21661;
constexpr int VR_MagSlide_TestFrame = 21662;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_magslide_test.qc:38
game::Str VR_MST_Name (float xHand)
{
	QCPP_FN (VR_MST_Name);
	int ternary;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = QS ("main").id ();
		return game::Str (ternary);
	}
	ternary = QS ("off").id ();
	return game::Str (ternary);
}

// vr_magslide_test.qc:44
void VR_MST_Pose (float xTurn)
{
	QCPP_FN (VR_MST_Pose);
	float side = G->vr_mst_hand == qk::cVR_MainHand ? 0.25f : -0.25f;
	float t0 = qc::VR_MST_Name (G->vr_mst_hand).bits ();
	bi::localcmd (bi::sprintf (QS ("vr_mock_hand %s %g 1.3 -0.35 %g %g %g\n"),
	                           t0,
	                           side,
	                           70.0f + (20.0f * qbi::sin (xTurn * 0.150000006f)),
	                           xTurn * 3.0f,
	                           xTurn * 4.0f));
}

// vr_magslide_test.qc:52
void VR_MST_Give (float xWid, float xClip)
{
	QCPP_FN (VR_MST_Give);
	int p = G->vr_mst_player.ofs ();
	const SelfScope selfScope {Ent (p)};
	qc::VR_WeaponUtil_EntAddWeapon (Ent (p), xWid);
	qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, xWid, 0.0f, xClip);
	qc::W_SetCurrentAmmoFor (game::self (), G->vr_mst_hand);
	float t3 = (0.0f * (G->vr_mst_hand != 0.0f)) + (G->vr_mst_hand == 0.0f);
	if (((E (p)->weapon * (t3 != 0.0f)) + (E (p)->weapon2 * (t3 == 0.0f))) != WID_FIST)
	{
		// VRGiveEntWeapon(p, VRGetOtherHand(vr_mst_hand), WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), (0.0f * (G->vr_mst_hand != 0.0f)) + (G->vr_mst_hand == 0.0f), 0.0f, 0.0f, 0.0f);
	}
	Ent (p).set (&qfields::ammo_nails, 200.0f);
}

// vr_magslide_test.qc:69
void VR_MST_Seat ()
{
	QCPP_FN (VR_MST_Seat);
	int p = G->vr_mst_player.ofs ();
	const SelfScope selfScope {Ent (p)};
	float other = (0.0f * (G->vr_mst_hand != 0.0f)) + (G->vr_mst_hand == 0.0f);
	qc::VR_Reload_Take (other);
	int r = qc::VR_Carry_Held (Ent (p), other).ofs ();
	if (r)
	{
		qc::VR_Reload_MagAtWell (other, Ent (r));
	}
}

// vr_magslide_test.qc:85
void VR_MST_Button (game::Str xPress)
{
	QCPP_FN (VR_MST_Button);
	bi::localcmd (bi::sprintf (QS ("vr_mock_button %s secondary %s\n"), qc::VR_MST_Name (G->vr_mst_hand).bits (), xPress));
}

// vr_magslide_test.qc:92
void VR_MST_CheckSlide (game::Str xWhat, float xFirst, float xLast, float xStepMost)
{
	QCPP_ENTERF (21660);
	float full = qbi::cvar_hget (G->cvarh_vr_test_magslide_full);
	float off = qbi::cvar_hget (G->cvarh_vr_test_magslide_off);
	float n = qbi::cvar_hget (G->cvarh_vr_test_magslide_frames);
	float first = qbi::cvar_hget (G->cvarh_vr_test_magslide_first);
	float last = qbi::cvar_hget (G->cvarh_vr_test_magslide_last);
	float step = qbi::cvar_hget (G->cvarh_vr_test_magslide_step);
	// VR_Test_Check(n >= 4 && full > 0 && off < 0.02, sprintf("%s, hand %s: on the well's line each of %g frames, the gun turning (%.3f units off at most: want < 0.02
	float t0 = (n >= 4.0f) && (full > 0.0f) && float (off < 0.0199999996f);
	I (OFS_RETURN) = qc::VR_MST_Name (G->vr_mst_hand).id ();
	bi::sprintf (QS ("%s, hand %s: on the well's line each of %g frames, the gun turning (%.3f units off at most: want < 0.02)"),
	             xWhat,
	             F (OFS_RETURN),
	             n,
	             off);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = qbi::fabs (first - (xFirst * full)) < (0.0299999993f * full) &&
	     qbi::fabs (last - (xLast * full)) < (0.0299999993f * full);
	bi::sprintf (QS ("%s: from %.2f to %.2f along the line (want %.2f to %.2f of %.2f units)"),
	             xWhat,
	             first,
	             last,
	             xFirst * full,
	             xLast * full,
	             full);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = step <= (xStepMost * full);
	bi::sprintf (QS ("%s: no jump: at most %.3f units a frame (want <= %.3f)"), xWhat, step, xStepMost * full);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	QCPP_LEAVE ();
	return;
}

// vr_magslide_test.qc:107
void VR_MST_End ()
{
	QCPP_FN (VR_MST_End);
	bi::cvar_set (QS ("vr_reload_mode_npistol"), game::Str (QI (bi::ftos (G->vr_mst_mode0).bits ())));
	bi::cvar_set (QS ("vr_reload_mode_nail"), game::Str (QI (bi::ftos (G->vr_mst_mode1).bits ())));
	bi::cvar_set (QS ("vr_weapon_grip_mode"), game::Str (QI (bi::ftos (G->vr_mst_grip).bits ())));
	bi::cvar_set (QS ("vr_test_magslide"), QS ("0"));
	qc::VR_Test_Verdict ();
	G->vr_mst_step = 0.0f;
}

// vr_magslide_test.qc:117
void VR_MagSlide_TestFrame ()
{
	QCPP_FN (VR_MagSlide_TestFrame);
	[[maybe_unused]] float full;
	float t0, t1, t2, t10;
	float req = qbi::cvar_hget (G->cvarh_vr_magslide_test);
	if (req != 0.0f)
	{
		bi::cvar_set (QS ("vr_magslide_test"), QS ("0"));
		G->vr_mst_player = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
		if (!G->vr_mst_player)
		{
			bi::dprint (QS ("magslide: no player\n"));
			return;
		}
		if (req == 2.0f)
		{
			G->vr_mst_hand = qk::cVR_MainHand;
			qc::VR_MST_Seat ();
			return;
		}
		qc::VR_Test_Begin (QS ("magslide"));
		G->vr_mst_mode0 = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
		G->vr_mst_mode1 = qbi::cvar_hget (G->cvarh_vr_reload_mode_nail);
		G->vr_mst_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		G->vr_mst_eject0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_time);
		G->vr_mst_seat0 = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_seat_time);
		bi::cvar_set (QS ("vr_reload_mode_npistol"), QS ("3"));
		bi::cvar_set (QS ("vr_reload_mode_nail"), QS ("3"));
		bi::cvar_set (QS ("vr_weapon_grip_mode"), QS ("1"));
		G->vr_mst_hand = qk::cVR_MainHand;
		G->vr_mst_step = 1.0f;
		G->vr_mst_frames = 0.0f;
		G->vr_mst_seen = 0.0f;
		G->vr_mst_turn = 0.0f;
		G->vr_mst_r0 = G->vr_reload_out_r;
	}
	if (!QI (G->vr_mst_step))
	{
		return;
	}
	int p = G->vr_mst_player.ofs ();
	float bit = G->vr_mst_hand == qk::cVR_MainHand ? 2.0f : 1.0f;
	float s = G->vr_mst_step;
	G->vr_mst_frames = G->vr_mst_frames + 1.0f;
	float f = G->vr_mst_frames;
	// (a safety net only: a stuck step)
	if (f > 360.0f)
	{
		// VR_Test_Check(FALSE, sprintf("step %g timed out (hand %s: magazine in %g, clip %g, out bits %g, client mode %g)", s, VR_MST_Name(vr_mst_hand), VR_Reload_MagIn(p
		int t90 = qc::VR_MST_Name (G->vr_mst_hand).id ();
		t0 = QF (t90);
		t1 = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand);
		t2 = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_test_magslide_mode);
		bi::sprintf (QS ("step %g timed out (hand %s: magazine in %g, clip %g, out bits %g, client mode %g)"),
		             s,
		             t0,
		             t1,
		             t2,
		             E (p)->vr_mag_out,
		             F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_MST_End ();
		return;
	}
	G->vr_mst_turn = G->vr_mst_turn + 1.0f;
	float eject = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_time);
	float seat = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_seat_time);
	float pop = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_speed);
	float share = qbi::cvar_hget (G->cvarh_vr_nailpistol_mag_eject_hand);
	full = qbi::cvar_hget (G->cvarh_vr_test_magslide_full);
	float mode = qbi::cvar_hget (G->cvarh_vr_test_magslide_mode);
	float ejectStep = 2.5f / (72.0f * qbi::max_ (eject - 0.013888889f, 0.00999999978f));
	float seatStep = 2.5f / (72.0f * qbi::max_ (seat, 0.00999999978f));
	if ((s == 1.0f) || (s == 6.0f) || (s == 11.0f) || (s == 12.0f) || (s == 13.0f))
	{
		if (f == 1.0f)
		{
			qc::VR_MST_Give (WID_NAILPISTOL, 12.0f);
			bi::localcmd (bi::sprintf (QS ("vr_test_magslide %g\n"), G->vr_mst_hand == qk::cVR_MainHand ? 1.0f : 2.0f));
			qc::VR_MST_Pose (0.0f);
			return;
		}
		if (f < 12.0f)
		{
			return;
		}
		if ((s == 6.0f) && (f == 12.0f))
		{
			int t93 = qc::VR_MST_Name (G->vr_mst_hand).id ();
			bi::localcmd (bi::sprintf (QS ("vr_mock_hand_glide 0.6\nvr_mock_hand_to %s by 40 0 -10\n"), QF (t93)));
			return;
		}
		if ((s == 6.0f) && (f < 18.0f))
		{
			return;
		}
		qc::VR_MST_Button (QS ("1"));
		G->vr_mst_step = s == 1.0f ? 2.0f : (s == 6.0f ? 7.0f : (s == 11.0f ? 21.0f : (s == 12.0f ? 31.0f : 41.0f)));
		G->vr_mst_frames = 0.0f;
		G->vr_mst_seen = 0.0f;
		G->vr_mst_r0 = G->vr_reload_out_r;
		return;
	}
	if ((s == 2.0f) || (s == 7.0f) || (s == 21.0f) || (s == 31.0f) || (s == 41.0f))
	{
		if (!QI ((float)((int)E (p)->vr_mag_out & (int)bit)))
		{
			if (s != 7.0f)
			{
				qc::VR_MST_Pose (G->vr_mst_turn);
			}
			return;
		}
		t0 = !qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) &&
		     qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) == 0.0f && (G->vr_reload_out_r == G->vr_mst_r0);
		int t94 = qc::VR_MST_Name (G->vr_mst_hand).id ();
		t1 = QF (t94);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (QS ("the button, hand %s: out of the count at once (clip %g), not loose yet"), t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_MST_Button (QS ("0"));
		G->vr_mst_step = s == 2.0f ? 3.0f : (s == 7.0f ? 8.0f : (s == 21.0f ? 22.0f : (s == 31.0f ? 32.0f : 42.0f)));
		G->vr_mst_frames = 0.0f;
		return;
	}
	if ((s == 3.0f) || (s == 8.0f))
	{
		if (s == 3.0f)
		{
			qc::VR_MST_Pose (G->vr_mst_turn);
		}
		if ((float)((int)E (p)->vr_mag_out & (int)bit) != 0.0f)
		{
			return;
		}
		qc::VR_MST_CheckSlide (QS ("sliding out"), 0.0f, 1.0f, ejectStep);
		int r = G->vr_reload_out_r.ofs ();
		glm::vec3 way = G->vr_reload_out_way;
		t0 = (r != G->vr_mst_r0.ofs ()) && (E (r)->vr_ammo_count == 12.0f) && (E (r)->vr_ammo_wid == WID_NAILPISTOL);
		bi::sprintf (QS ("free at its end: a magazine of %g"), E (r)->vr_ammo_count);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_test_magslide_x);
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::cvar_hget (G->cvarh_vr_test_magslide_y));
		glm::vec3 end = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::cvar_hget (G->cvarh_vr_test_magslide_z));
		// VR_Test_Check(vlen(vr_reload_out_at - end) < 1.5, sprintf("the loose one where the slide ended: %.2f units from the magazine last drawn (want < 1.5)", vlen(vr_r
		t0 = qbi::vlen (G->vr_reload_out_at - end) < 1.5f;
		F (OFS_RETURN) = qbi::vlen (G->vr_reload_out_at - end);
		bi::sprintf (QS ("the loose one where the slide ended: %.2f units from the magazine last drawn (want < 1.5)"),
		             F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		glm::vec3 hand = G->vr_reload_out_hand * share;
		float along = qdot (G->vr_reload_out_vel, way);
		if (s == 3.0f)
		{
			t0 = qbi::fabs (along - pop);
			t0 = t0 < (1.0f + qbi::vlen (hand));
			bi::sprintf (QS ("it pops out along the grip's line at %.0f u/s (want %.0f)"), along, pop);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		else
		{
			glm::vec3 got = G->vr_reload_out_vel - (way * pop);
			t0 = qbi::vlen (hand) > 10.0f && qbi::vlen (got - hand) < 1.0f;
			t1 = qbi::vlen (got);
			t2 = qbi::vlen (G->vr_reload_out_hand);
			F (OFS_RETURN) = qbi::vlen (got - hand);
			bi::sprintf (QS ("the hand's velocity inherited: %.1f u/s of the hand's %.1f (share %g; %.1f off)"),
			             t1,
			             t2,
			             share,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = along > qbi::vlen (hand);
			F (OFS_RETURN) = qbi::vlen (hand);
			bi::sprintf (QS ("outward dominant: %.0f u/s along the grip against the hand's %.0f"), along, F (OFS_RETURN));
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("vr_mock_hand_glide 0\n"));
		}
		G->vr_mst_step = s == 3.0f ? 4.0f : 9.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if ((s == 4.0f) || (s == 9.0f))
	{
		qc::VR_MST_Seat ();
		t0 = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) && (qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) == 12.0f);
		int t95 = qc::VR_MST_Name (G->vr_mst_hand).id ();
		t1 = QF (t95);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (QS ("seated, hand %s: loaded at once (clip %g)"), t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_mst_step = s == 4.0f ? 5.0f : 10.0f;
		G->vr_mst_frames = 0.0f;
		G->vr_mst_seen = 0.0f;
		return;
	}
	if ((s == 5.0f) || (s == 10.0f))
	{
		qc::VR_MST_Pose (G->vr_mst_turn);
		if (mode == 1.0f)
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		qc::VR_MST_CheckSlide (QS ("seating"), 1.0f, 0.0f, seatStep);
		if (s == 5.0f)
		{
			G->vr_mst_step = 6.0f;
			G->vr_mst_frames = 0.0f;
			return;
		}
		if (G->vr_mst_hand == qk::cVR_MainHand)
		{
			// VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
			bi::localcmd (QS ("vr_mock_hand main\n"));
			G->vr_mst_hand = qk::cVR_OffHand;
			G->vr_mst_step = 1.0f;
			G->vr_mst_frames = 0.0f;
			return;
		}
		// VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
		bi::localcmd (QS ("vr_mock_hand off\n"));
		G->vr_mst_hand = qk::cVR_MainHand;
		int os9 = G->self.ofs ();
		glm::vec3 hv = E (p)->handvel;
		glm::vec3 w9 = glm::vec3 (0.0f, 0.0f, -1.0f);
		Ent (p).set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 40.0f));
		glm::vec3 v9 = qc::VR_Reload_MagOutVel (Ent (p), qk::cVR_MainHand, w9);
		t0 = qdot (v9, w9);
		t0 = t0 > qbi::vlen (v9 - (w9 * pop)) && qbi::vlen (v9 - (w9 * pop)) <= ((pop * 0.449999988f) + 0.00999999978f);
		t1 = qdot (v9, w9);
		F (OFS_RETURN) = qbi::vlen (v9 - (w9 * pop));
		bi::sprintf (QS ("the hand fast against it: %.0f u/s still along the grip, the hand's %.0f (at most %.2f of the pop)"),
		             t1,
		             F (OFS_RETURN),
		             0.449999988f);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, -40.0f));
		v9 = qc::VR_Reload_MagOutVel (Ent (p), qk::cVR_MainHand, w9);
		t0 = qdot (v9, w9) > pop;
		bi::sprintf (QS ("the hand fast with it: %.0f u/s along the grip"), qdot (v9, w9));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::handvel, hv);
		G->self = Ent (os9);
		G->vr_mst_step = 11.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 22.0f)
	{
		if ((mode == 2.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		// VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
		G->vr_mst_step = 23.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 23.0f)
	{
		if (f < 3.0f)
		{
			return;
		}
		t0 = (!(float)((int)E (p)->vr_mag_out & (int)bit)) && (G->vr_reload_out_r != G->vr_mst_r0) &&
		     (E (G->vr_reload_out_r)->vr_ammo_count == 12.0f) && (mode == 0.0f);
		bi::sprintf (QS ("the gun gone mid-slide: free at once (a magazine of %g), nothing sliding (the client's mode %g)"),
		             E (G->vr_reload_out_r)->vr_ammo_count,
		             mode);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_mst_step = 12.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 32.0f)
	{
		if ((mode == 2.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		{
			const SelfScope selfScope {Ent (p)};
			float hp = E (p)->health;
			Ent (p).set (&qfields::health, -1.0f);
			qc::VR_Reload_MagOutFrame (game::self ());
			Ent (p).set (&qfields::health, hp);
		}
		t0 = (!(float)((int)E (p)->vr_mag_out & (int)bit)) && (G->vr_reload_out_r != G->vr_mst_r0) &&
		     (E (G->vr_reload_out_r)->vr_ammo_count == 12.0f);
		bi::sprintf (QS ("its player dead mid-slide: free at once (a magazine of %g)"),
		             E (G->vr_reload_out_r)->vr_ammo_count);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_mst_step = 33.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 33.0f)
	{
		if (f < 3.0f)
		{
			return;
		}
		t0 = mode == 0.0f;
		bi::sprintf (QS ("nothing drawn sliding after (the client's mode %g)"), mode);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_mst_step = 13.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 42.0f)
	{
		if ((mode == 2.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		qc::VR_MST_Seat ();
		t1 = G->vr_reload_out_r != G->vr_mst_r0;
		t0 = ((!(float)((int)E (p)->vr_mag_out & (int)bit)) && t1 && (E (G->vr_reload_out_r)->vr_ammo_count == 12.0f)) &&
		     qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) && (qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) == 12.0f);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (QS ("a new one seated mid-slide: the old free (%g), the new in (clip %g)"),
		             E (G->vr_reload_out_r)->vr_ammo_count,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_mst_step = 43.0f;
		G->vr_mst_frames = 0.0f;
		G->vr_mst_seen = 0.0f;
		return;
	}
	if (s == 43.0f)
	{
		// if(mode == 1 && !vr_mst_seen) { vr_mst_seen = 1; VRGiveEntWeapon(p, vr_mst_hand, WID_FIST, 0, 0); return; }
		if ((mode == 1.0f) && (!G->vr_mst_seen))
		{
			G->vr_mst_seen = 1.0f;
			qc::VRGiveEntWeapon (Ent (p), G->vr_mst_hand, 0.0f, 0.0f, 0.0f);
			return;
		}
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		if (f < 4.0f)
		{
			return;
		}
		t0 = mode == 0.0f;
		bi::sprintf (QS ("the gun gone mid-seat: nothing drawn sliding (the client's mode %g)"), mode);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_mst_step = 15.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 15.0f)
	{
		if (f == 1.0f)
		{
			qc::VR_MST_Give (WID_NAILGUN, 0.0f);
			qc::VRSetEntWeaponFlags (Ent (p),
			                         G->vr_mst_hand,
			                         (float)((int)((E (p)->weaponflags * (G->vr_mst_hand != 0.0f)) +
			                                       (E (p)->weaponflags2 * (G->vr_mst_hand == 0.0f))) |
			                                 (int)qk::QVR_WPNFLAG_NOMAG));
			qc::VR_MST_Pose (0.0f);
			return;
		}
		if (f < 12.0f)
		{
			return;
		}
		{
			const SelfScope selfScope2 {Ent (p)};
			qc::VR_Reload_Take ((0.0f * (G->vr_mst_hand != 0.0f)) + float (G->vr_mst_hand == 0.0f));
			int m15 = qc::VR_Carry_Held (Ent (p), (0.0f * (G->vr_mst_hand != 0.0f)) + (G->vr_mst_hand == 0.0f)).ofs ();
			if (m15)
			{
				qc::VR_Reload_MagAtWell ((0.0f * (G->vr_mst_hand != 0.0f)) + float (G->vr_mst_hand == 0.0f), Ent (m15));
			}
		}
		// VR_Test_Check(VR_Reload_MagIn(p, vr_mst_hand) && VRGetEntWeaponClip(p, vr_mst_hand) > 0, sprintf("the nailgun: loaded at once (clip %g)", VRGetEntWeaponClip(p,
		t10 = qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) && (qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand) > 0.0f);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->vr_mst_hand);
		bi::sprintf (QS ("the nailgun: loaded at once (clip %g)"), F (OFS_RETURN));
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		G->vr_mst_step = 16.0f;
		G->vr_mst_frames = 0.0f;
		G->vr_mst_seen = 0.0f;
		return;
	}
	if (s == 16.0f)
	{
		qc::VR_MST_Pose (G->vr_mst_turn);
		if (mode == 1.0f)
		{
			G->vr_mst_seen = 1.0f;
			return;
		}
		if (!QI (G->vr_mst_seen))
		{
			return;
		}
		qc::VR_MST_CheckSlide (QS ("the nailgun seating"),
		                       1.0f,
		                       0.0f,
		                       2.5f / (72.0f * qbi::cvar_hget (G->cvarh_vr_reload_mag_seat_time)));
		qc::VR_MST_Button (QS ("1"));
		G->vr_mst_r0 = G->vr_reload_out_r;
		G->vr_mst_step = 17.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 17.0f)
	{
		if (qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) != 0.0f)
		{
			return;
		}
		// VR_Test_Check(!p.vr_mag_out && vr_reload_out_r == vr_mst_r0 && f < 10, sprintf("the nailgun's button: free at once as ever, no slide (out bits %g)", p.vr_mag_ou
		t10 = (!E (p)->vr_mag_out) && (G->vr_reload_out_r == G->vr_mst_r0) && (f < 10.0f);
		bi::sprintf (QS ("the nailgun's button: free at once as ever, no slide (out bits %g)"), E (p)->vr_mag_out);
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		qc::VR_MST_Button (QS ("0"));
		G->vr_mst_step = 18.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 18.0f)
	{
		if (f == 1.0f)
		{
			bi::localcmd (QS ("tune vr_nailpistol_mag_eject_time 0\ntune vr_nailpistol_mag_seat_time 0\n"));
			qc::VR_MST_Give (WID_NAILPISTOL, 12.0f);
			return;
		}
		if (f < 12.0f)
		{
			return;
		}
		qc::VR_MST_Button (QS ("1"));
		G->vr_mst_r0 = G->vr_reload_out_r;
		G->vr_mst_step = 19.0f;
		G->vr_mst_frames = 0.0f;
		return;
	}
	if (s == 19.0f)
	{
		if (qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand) != 0.0f)
		{
			return;
		}
		// VR_Test_Check(!p.vr_mag_out && vr_reload_out_r != vr_mst_r0 && vr_reload_out_r.vr_ammo_count == 12 && fabs(vr_reload_out_vel * vr_reload_out_way - pop) < 1 + vl
		float t11 = G->vr_reload_out_r != G->vr_mst_r0;
		t10 = (!E (p)->vr_mag_out) && t11;
		if (QI (t10))
		{
			t11 = E (G->vr_reload_out_r)->vr_ammo_count == 12.0f;
		}
		t10 = t10 && t11;
		if (QI (t10))
		{
			t11 = qbi::fabs (qdot (G->vr_reload_out_vel, G->vr_reload_out_way) - pop);
			t11 = t11 < (1.0f + qbi::vlen (G->vr_reload_out_hand * share));
		}
		t10 = t10 && t11;
		bi::sprintf (QS ("Eject Time 0: free at once, a magazine of %g, popping out at %.0f u/s"),
		             E (G->vr_reload_out_r)->vr_ammo_count,
		             qdot (G->vr_reload_out_vel, G->vr_reload_out_way));
		qc::VR_Test_Check (t10, game::Str (QI (F (OFS_RETURN))));
		qc::VR_MST_Button (QS ("0"));
		qc::VR_MST_Seat ();
		G->vr_mst_step = 20.0f;
		G->vr_mst_frames = 0.0f;
		G->vr_mst_seen = 0.0f;
		return;
	}
	if (s == 20.0f)
	{
		if (mode != 0.0f)
		{
			G->vr_mst_seen = 1.0f;
		}
		if (f < 6.0f)
		{
			return;
		}
		qc::VR_Test_Check (float (!G->vr_mst_seen && qc::VR_Reload_MagIn (Ent (p), G->vr_mst_hand)),
		                   QS ("Seat Time 0: home at once, no slide"));
		bi::localcmd (bi::sprintf (QS ("tune vr_nailpistol_mag_eject_time %g\ntune vr_nailpistol_mag_seat_time %g\n"),
		                           0.140000001f,
		                           0.119999997f));
		bi::localcmd (QS ("vr_mock_hand main\n"));
		qc::VR_MST_End ();
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
