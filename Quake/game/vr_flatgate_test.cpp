// vr_flatgate_test.cpp -- the game code of QuakeC's vr_flatgate_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_flatgate_test.h"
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
constexpr int VR_FGT_To = 4486;
constexpr int VR_FGT_From = 4487;
constexpr int VR_FGT_Look = 4488;
constexpr int VR_FGT_AngleOff = 4489;
constexpr int VR_FGT_End = 4490;
constexpr int VR_FGT_Walk = 4491;
constexpr int VR_FlatGateTest_Frame = 4492;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_level_change_the_view_is {60676}; // "a level change: the view is the level's start (pitch %.2f)"
constexpr game::StrImm case_g_he_walks_on_the {60671}; // "case %g: he walks on the way he looks (speed %.0f, off by..."
constexpr game::StrImm case_g_the_body_follows_body {60672}; // "case %g: the body follows (body %.1f, view %.1f)"
constexpr game::StrImm case_g_the_hand_s_aim {60673}; // "case %g: the hand's aim follows (off by %.1f)"
constexpr game::StrImm case_g_the_pitch_stays_through {60669}; // "case %g: the pitch stays through the gate (%.2f, was %.2f)"
constexpr game::StrImm case_g_the_yaw_turns_by {60670}; // "case %g: the yaw turns by the gate's %g alone (by %.2f)"
constexpr game::StrImm flatgate {60674}; // "flatgate"
constexpr game::StrImm flatgate_flat_play_off_run_with {60675}; // "flatgate: flat play off: run with -flatscreenmode\n"
constexpr game::StrImm forward_nl {60536}; // "-forward\n"
constexpr game::StrImm forward_nl_2 {59728}; // "+forward\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm plain_teleporter_vr_portals_walk_0 {60668}; // "plain teleporter (vr_portals_walk 0): the view is set, le..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm setpos_g_g_g_g_g {60667}; // "setpos %g %g %g %g %g 0; noclip\n"
constexpr game::StrImm timed_out_test_g_case_g {60644}; // "timed out: test %g, case %g, state %g"
constexpr game::StrImm vr_flatgate_test {52279}; // "vr_flatgate_test"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flatgate_test.qc:22
void VR_FGT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_To);
	G->vr_fgt_s = s;
	G->vr_fgt_wait = frames;
	G->vr_fgt_t0 = G->time;
}

// vr_flatgate_test.qc:30
glm::vec3 VR_FGT_From (float xCase)
{
	const FnFrame frame (fnum::VR_FGT_From);
	// flush_player
	if (xCase == 0.0f)
	{
		return glm::vec3 (-256.0f, 576.0f, 24.0f);
	}
	// turn90
	if (xCase == 1.0f)
	{
		return glm::vec3 (-1280.0f, 704.0f, 24.0f);
	}
	// turn45
	if (xCase == 2.0f)
	{
		return glm::vec3 (-1459.0f, 397.0f, 24.0f);
	}
	// flush_player, looking up
	return glm::vec3 (-256.0f, 576.0f, 24.0f);
}

// vr_flatgate_test.qc:39
glm::vec3 VR_FGT_Look (float xCase)
{
	const FnFrame frame (fnum::VR_FGT_Look);
	if (xCase == 0.0f)
	{
		return glm::vec3 (25.0f, 90.0f, 0.0f);
	}
	if (xCase == 1.0f)
	{
		return glm::vec3 (-20.0f, 90.0f, 90.0f);
	}
	if (xCase == 2.0f)
	{
		return glm::vec3 (30.0f, 225.0f, 135.0f);
	}
	return glm::vec3 (-40.0f, 90.0f, 0.0f);
}

// vr_flatgate_test.qc:47
float VR_FGT_AngleOff (float a, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_AngleOff);
	return qbi::fabs (bi::anglemod ((a - b) + 180.0f) - 180.0f);
}

// vr_flatgate_test.qc:52
void VR_FGT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_End);
	bi::localcmd (qstr::forward_nl);
	qc::VR_Test_Verdict ();
	G->vr_fgt_on = 0.0f;
	bi::cvar_set (qstr::vr_flatgate_test, qstr::n0);
}

// vr_flatgate_test.qc:60
void VR_FGT_Walk (game::Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_Walk);
	float t0;
	if (G->vr_fgt_s == 0.0f)
	{
		if (G->vr_fgt_case >= (G->vr_fgt_on == 2.0f ? 1.0f : qk::VR_FGT_CASES))
		{
			qc::VR_FGT_End ();
			return;
		}
		glm::vec3 at = qc::VR_FGT_From (G->vr_fgt_case);
		glm::vec3 look = qc::VR_FGT_Look (G->vr_fgt_case);
		bi::localcmd (bi::sprintf (qstr::setpos_g_g_g_g_g, at.x, at.y, at.z, look.x, look.y));
		// (the hands settled, the lag gone: counted)
		qc::VR_FGT_To (1.0f, 70.0f);
		return;
	}
	if (G->vr_fgt_s == 1.0f)
	{
		glm::vec3 lk = qc::VR_FGT_Look (G->vr_fgt_case);
		if ((E (p)->movetype != qk::MOVETYPE_WALK) || !(float)((int)E (p)->flags & (int)qk::FL_ONGROUND) ||
		    (qbi::fabs (E (p)->v_angle.x - lk.x) > 0.5f))
		{
			return;
		}
		G->vr_fgt_last = E (p)->origin;
		G->vr_fgt_look = E (p)->v_angle;
		bi::localcmd (qstr::forward_nl_2);
		qc::VR_FGT_To (2.0f, 0.0f);
		return;
	}
	// on until the jump
	if (G->vr_fgt_s == 2.0f)
	{
		if (qbi::vlen (E (p)->origin - G->vr_fgt_last) > 64.0f)
		{
			// (the word to the client and its move back)
			qc::VR_FGT_To (3.0f, 6.0f);
			return;
		}
		G->vr_fgt_last = E (p)->origin;
		G->vr_fgt_look = E (p)->v_angle;
		return;
	}
	if (G->vr_fgt_s == 3.0f)
	{
		bi::localcmd (qstr::forward_nl);
		glm::vec3 want = qc::VR_FGT_Look (G->vr_fgt_case);
		if (G->vr_fgt_on == 2.0f)
		{
			// VR_Test_Check(fabs(p.v_angle_x) < 1, sprintf("plain teleporter (vr_portals_walk 0): the view is set, level (pitch %.2f, was %.2f)", p.v_angle_x, vr_fgt_look_x))
			t0 = qbi::fabs (E (p)->v_angle.x) < 1.0f;
			bi::sprintf (qstr::plain_teleporter_vr_portals_walk_0, E (p)->v_angle.x, G->vr_fgt_look.x);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		else
		{
			float yawOff = qc::VR_FGT_AngleOff (E (p)->v_angle.y, G->vr_fgt_look.y);
			// VR_Test_Check(fabs(p.v_angle_x - vr_fgt_look_x) < 0.5, sprintf("case %g: the pitch stays through the gate (%.2f, was %.2f)", vr_fgt_case, p.v_angle_x, vr_fgt_lo
			t0 = qbi::fabs (E (p)->v_angle.x - G->vr_fgt_look.x) < 0.5f;
			bi::sprintf (qstr::case_g_the_pitch_stays_through, G->vr_fgt_case, E (p)->v_angle.x, G->vr_fgt_look.x);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = qbi::fabs (yawOff - want.z) < 0.5f;
			bi::sprintf (qstr::case_g_the_yaw_turns_by, G->vr_fgt_case, want.z, yawOff);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			glm::vec3 flat = E (p)->velocity;
			flat.z = 0.0f;
			float headingOff = qc::VR_FGT_AngleOff (bi::vectoyaw (flat), E (p)->v_angle.y);
			// VR_Test_Check(vlen(flat) > 100 && headingOff < 5, sprintf("case %g: he walks on the way he looks (speed %.0f, off by %.1f)", vr_fgt_case, vlen(flat), headingOff
			t0 = (qbi::vlen (flat) > 100.0f) && (headingOff < 5.0f);
			F (OFS_RETURN) = qbi::vlen (flat);
			bi::sprintf (qstr::case_g_he_walks_on_the, G->vr_fgt_case, F (OFS_RETURN), headingOff);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			t0 = qc::VR_FGT_AngleOff (E (p)->angles.y, E (p)->v_angle.y) < 25.0f;
			bi::sprintf (qstr::case_g_the_body_follows_body, G->vr_fgt_case, E (p)->angles.y, E (p)->v_angle.y);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
			// makevectors(VRGetEntHandRot(p, cVR_MainHand));
			bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
			float aimOff = qc::VR_FGT_AngleOff (bi::vectoyaw (G->v_forward), E (p)->v_angle.y);
			t0 = aimOff < 12.0f;
			bi::sprintf (qstr::case_g_the_hand_s_aim, G->vr_fgt_case, aimOff);
			qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		}
		G->vr_fgt_case = G->vr_fgt_case + 1.0f;
		qc::VR_FGT_To (0.0f, 4.0f);
		return;
	}
}

// vr_flatgate_test.qc:130
void VR_FlatGateTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGateTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_flatgate_test);
	if (!QI (ask))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (G->vr_fgt_on != ask)
	{
		qc::VR_Test_Begin (qstr::flatgate);
		G->vr_fgt_on = ask;
		G->vr_fgt_case = 0.0f;
		qc::VR_FGT_To (0.0f, 0.0f);
		if (!QI (qc::VR_FlatPlay (game::Ent (p))))
		{
			bi::bprint (qstr::flatgate_flat_play_off_run_with);
		}
	}
	if (G->vr_fgt_wait > 0.0f)
	{
		G->vr_fgt_wait = G->vr_fgt_wait - 1.0f;
		return;
	}
	if (ask == 3.0f)
	{
		float t0 = qbi::fabs (E (p)->v_angle.x) < 1.0f;
		bi::sprintf (qstr::a_level_change_the_view_is, E (p)->v_angle.x);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		qc::VR_FGT_End ();
		return;
	}
	if ((G->time - G->vr_fgt_t0) > qk::VR_FGT_GIVEUP)
	{
		bi::sprintf (qstr::timed_out_test_g_case_g, ask, G->vr_fgt_case, G->vr_fgt_s);
		qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
		qc::VR_FGT_End ();
		return;
	}
	if (ask == 1.0f)
	{
		qc::VR_FGT_Walk (game::Ent (p));
	}
	if (ask == 2.0f)
	{
		qc::VR_FGT_Walk (game::Ent (p));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
