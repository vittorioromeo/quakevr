// vr_crush_test.cpp -- the game code of QuakeC's vr_crush_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "gview/vr_crush_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_CST_Mover = 20878;
constexpr int VR_CST_Put = 20879;
constexpr int VR_CST_Move = 20880;
constexpr int VR_CST_Park = 20881;
constexpr int VR_CST_ParkAll = 20882;
constexpr int VR_CST_Name = 20883;
constexpr int VR_CST_Spot = 20884;
constexpr int VR_CST_InBox = 20885;
constexpr int VR_CST_Clear = 20886;
constexpr int VR_CST_Across = 20887;
constexpr int VR_CST_Forearm = 20888;
constexpr int VR_CST_Finish = 20889;
constexpr int VR_CST_Next = 20890;
constexpr int VR_CST_Spawn = 20891;
constexpr int VR_CST_Begin = 20892;
constexpr int VR_CST_Again = 20893;
constexpr int VR_CST_Doors = 20894;
constexpr int VR_CST_Judge = 20895;
constexpr int VR_CrushTest_Frame = 20896;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm arm {72674}; // "arm"
constexpr game::StrImm crush_big {72670}; // "crush_big"
constexpr game::StrImm crush_lift {72673}; // "crush_lift"
constexpr game::StrImm crush_pair_a {72671}; // "crush_pair_a"
constexpr game::StrImm crush_pair_b {72672}; // "crush_pair_b"
constexpr game::StrImm crush_small {72669}; // "crush_small"
constexpr game::StrImm crushtest {72682}; // "crushtest"
constexpr game::StrImm crushtest_part_g_lies_under_the {72680}; // "crushtest: part %g lies under the doors\n"
constexpr game::StrImm crushtest_s_doors_moving_body_at {72689}; // "crushtest: %s: doors moving (body at %v, joint %g)\n"
constexpr game::StrImm crushtest_s_g_crushes_bones_cut {72690}; // "crushtest: %s: %g crushes, bones cut %g, gibbed %g, headl..."
constexpr game::StrImm crushtest_s_grunt_g_lies_with {72684}; // "crushtest: %s: grunt %g lies with the piece too near the ..."
constexpr game::StrImm double_door {72678}; // "double door"
constexpr game::StrImm func_wall {64033}; // "func_wall"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm lift {72677}; // "lift"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm near_miss {72676}; // "near miss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_a_grunt_lying_with_the {72685}; // "%s: a grunt lying with the piece clear of the rest of it ..."
constexpr game::StrImm s_a_grunt_spawned {72681}; // "%s: a grunt spawned"
constexpr game::StrImm s_beheaded_no_gib {72692}; // "%s: beheaded, no gib"
constexpr game::StrImm s_gibbed {72693}; // "%s: gibbed"
constexpr game::StrImm s_nothing_crushed {72694}; // "%s: nothing crushed"
constexpr game::StrImm s_the_body_carried_up_0f {72695}; // "%s: the body carried up (%.0f units)"
constexpr game::StrImm s_the_forearm_s_arm_cut {72691}; // "%s: the forearm's arm cut (bones %g of %g), nothing else,..."
constexpr game::StrImm s_timed_out_in_state_g {58976}; // "%s: timed out in state %g"
constexpr game::StrImm the_map_s_movers_map_vrcrush {72683}; // "the map's movers (map vrcrush)"
constexpr game::StrImm vr_crush_test {51795}; // "vr_crush_test"
constexpr game::StrImm whole_body {72675}; // "whole body"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_crush_test.qc:31
Ent VR_CST_Mover (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Mover);
	return bi::find (G->world, fld::targetname, xName);
}

// vr_crush_test.qc:37
void VR_CST_Put (Ent m, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Put);
	glm::vec3 c = (E (m)->mins + E (m)->maxs) * 0.5f;
	c.z = E (m)->mins.z;
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	m.set (&qfields::think, game::Fn (fnum::SUB_Null));
	m.set (&qfields::nextthink, 0.0f);
	bi::setorigin (m, xAt - c);
}

// vr_crush_test.qc:48
void VR_CST_Move (Ent m, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Move);
	glm::vec3 c = (E (m)->mins + E (m)->maxs) * 0.5f;
	c.z = E (m)->mins.z;
	const SelfScope selfScope (m);
	qc::SUB_CalcMove (game::self (), xTo - c, 100.0f, game::Fn (fnum::SUB_Null));
}

// vr_crush_test.qc:58
void VR_CST_Park (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Park);
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	m.set (&qfields::think, game::Fn (fnum::SUB_Null));
	m.set (&qfields::nextthink, 0.0f);
	bi::setorigin (m, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_crush_test.qc:66
void VR_CST_ParkAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_ParkAll);
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_small).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_big).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_pair_a).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_pair_b).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (qstr::crush_lift).bits ())));
}

// vr_crush_test.qc:75
Str VR_CST_Name (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Name);
	if (xCase == 1.0f)
	{
		return qstr::arm;
	}
	if (xCase == 2.0f)
	{
		return qstr::head;
	}
	if (xCase == 3.0f)
	{
		return qstr::whole_body;
	}
	if (xCase == 4.0f)
	{
		return qstr::near_miss;
	}
	if (xCase == 5.0f)
	{
		return qstr::lift;
	}
	return qstr::double_door;
}

// vr_crush_test.qc:86
glm::vec3 VR_CST_Spot (float xCase)
{
	const FnFrame frame (fnum::VR_CST_Spot);
	return glm::vec3 (1.0f, 0.0f, 0.0f) * (-640.0f + (256.0f * (xCase - 1.0f)));
}

// vr_crush_test.qc:96
float VR_CST_InBox (glm::vec3 xAt, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_InBox);
	return (xAt.x >= (xLo.x - qk::VR_CST_GIRTH)) && (xAt.x <= (xHi.x + qk::VR_CST_GIRTH)) &&
	       (xAt.y >= (xLo.y - qk::VR_CST_GIRTH)) && (xAt.y <= (xHi.y + qk::VR_CST_GIRTH));
}

// vr_crush_test.qc:102
float VR_CST_Clear (Ent g_, glm::vec3 xLo, glm::vec3 xHi, float xAllowed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Clear);
	float b = 0.0f;
	while (frame.turn () && (b < 20.0f))
	{
		if ((float)((int)xAllowed & (int)qc::VR_Limb_Bit (b)))
		{
		}
		else
		{
			if (qc::VR_CST_InBox (bi::ragdollpoint (g_, b, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f), xLo, xHi) ||
			    (b > 0.0f && qc::VR_CST_InBox (bi::ragdollcut (g_, 4.0f, b), xLo, xHi)))
			{
				qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::crushtest_part_g_lies_under_the, b).bits ())));
				return 0.0f;
			}
		}
		b = b + 1.0f;
	}
	return 1.0f;
}

// vr_crush_test.qc:122
glm::vec3 VR_CST_Across (Ent g_, float j)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Across);
	glm::vec3 v0 = bi::ragdollpoint (g_, j + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	glm::vec3 along = v0 - bi::ragdollpoint (g_, j, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	if (qbi::fabs (along.x) < qbi::fabs (along.y))
	{
		return glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	return glm::vec3 (0.0f, 1.0f, 0.0f);
}

// vr_crush_test.qc:130
float VR_CST_Forearm (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Forearm);
	float j = 7.0f;
	while (frame.turn () && (j <= 11.0f))
	{
		if (bi::ragdolllimbs (g_, 5.0f, j) != (j - 1.0f))
		{
		}
		else
		{
			glm::vec3 at = bi::ragdollpoint (g_, j + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
			glm::vec3 half = glm::vec3 (8.0f, 8.0f, 0.0f);
			if (G->vr_cst_case == 6.0f)
			{
				glm::vec3 side = qc::VR_CST_Across (g_, j);
				// (between the two slabs' inner faces as they start)
				half = (side * 10.0f) + ((glm::vec3 (1.0f, 1.0f, 0.0f) - side) * 8.0f);
			}
			at.z = 0.0f;
			glm::vec3 v0 = (at - half) - glm::vec3 (0.0f, 0.0f, 2.0f);
			glm::vec3 v1 = (at + half) + glm::vec3 (0.0f, 0.0f, 48.0f);
			float t0 = qc::VR_Limb_Bit (j);
			t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit (j + 1.0f));
			if (qc::VR_CST_Clear (g_, v0, v1, (float)((int)t0 | (int)qc::VR_Limb_Bit (qk::VR_CST_WEAPON))) != 0.0f)
			{
				return j;
			}
		}
		j = j + 4.0f;
	}
	return -1.0f;
}

// vr_crush_test.qc:154
void VR_CST_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Finish);
	qc::VR_CST_ParkAll ();
	G->vr_cst_state = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_crush_test.qc:164
void VR_CST_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Next);
	G->vr_cst_case = G->vr_cst_case + 1.0f;
	if (G->vr_cst_case > G->vr_cst_last)
	{
		qc::VR_CST_Finish ();
		return;
	}
	G->vr_cst_tries = 0.0f;
	qc::VR_CST_Spawn (0.0f);
}

// vr_crush_test.qc:176
void VR_CST_Spawn (float xAgain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Spawn);
	if (xAgain && G->vr_cst_g.bits ())
	{
		bi::remove (G->vr_cst_g);
	}
	G->vr_cst_tries = G->vr_cst_tries + 1.0f;
	qc::VR_CST_ParkAll ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	glm::vec3 spot = qc::VR_CST_Spot (G->vr_cst_case);
	if (G->vr_cst_case == 5.0f)
	{
		qc::VR_CST_Put (Ent (QI (qc::VR_CST_Mover (qstr::crush_lift).bits ())), spot);
		spot.z = 16.0f;
	}
	G->vr_cst_g = qc::VR_Test_Spawn (Ent (p), 0.0f, spot + glm::vec3 (0.0f, 0.0f, 24.0f), 90.0f);
	G->vr_cst_state = 1.0f;
	G->vr_cst_frames = 0.0f;
	G->vr_cst_still = 0.0f;
	if (G->vr_cst_g == G->world)
	{
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		bi::sprintf (qstr::s_a_grunt_spawned, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_CST_Next ();
	}
}

// vr_crush_test.qc:202
void VR_CST_Begin (Ent, float xFirst, float xLast)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Begin);
	qc::VR_Test_Begin (qstr::crushtest);
	if (QCPP_ENOT (qc::VR_CST_Mover (qstr::crush_small)) || QCPP_ENOT (qc::VR_CST_Mover (qstr::crush_lift)))
	{
		qc::VR_Test_Check (0.0f, qstr::the_map_s_movers_map_vrcrush);
		qc::VR_Test_Verdict ();
		return;
	}
	G->vr_cst_case = xFirst - 1.0f;
	G->vr_cst_last = xLast;
	qc::VR_CST_Next ();
}

// vr_crush_test.qc:217
void VR_CST_Again ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Again);
	int t90 = qc::VR_CST_Name (G->vr_cst_case).id ();
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::crushtest_s_grunt_g_lies_with, QF (t90), G->vr_cst_tries).bits ())));
	if (G->vr_cst_tries >= 12.0f)
	{
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		bi::sprintf (qstr::s_a_grunt_lying_with_the, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_CST_Next ();
		return;
	}
	qc::VR_CST_Spawn (1.0f);
}

// vr_crush_test.qc:231
void VR_CST_Doors ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Doors);
	float t0;
	glm::vec3 at, v0;
	int g_ = G->vr_cst_g.ofs ();
	G->vr_cst_cut0 = bi::ragdolllimbs (Ent (g_), 2.0f);
	G->vr_cst_calls0 = G->vr_crush_calls;
	G->vr_cst_gibs0 = G->vr_crush_gibs;
	G->vr_cst_z0 = E (g_)->origin.z;
	G->vr_cst_joint = -1.0f;
	if ((G->vr_cst_case == 1.0f) || (G->vr_cst_case == 6.0f))
	{
		G->vr_cst_joint = qc::VR_CST_Forearm (Ent (g_));
		if (G->vr_cst_joint < 0.0f)
		{
			qc::VR_CST_Again ();
			return;
		}
		// (the whole arm from its shoulder, before the cut)
		G->vr_cst_arm = bi::ragdolllimbs (Ent (g_), 4.0f, G->vr_cst_joint - 1.0f);
		// (its hand: the arm's end, clear of the body)
		at = bi::ragdollpoint (Ent (g_), G->vr_cst_joint + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		if (G->vr_cst_case == 1.0f)
		{
			int s = qc::VR_CST_Mover (qstr::crush_small).ofs ();
			qc::VR_CST_Put (Ent (s), at + glm::vec3 (0.0f, 0.0f, 40.0f));
			qc::VR_CST_Move (Ent (s), at - (glm::vec3 (0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
		}
		else
		{
			glm::vec3 side = qc::VR_CST_Across (Ent (g_), G->vr_cst_joint);
			int a = qc::VR_CST_Mover (qstr::crush_pair_a).ofs ();
			int b = qc::VR_CST_Mover (qstr::crush_pair_b).ofs ();
			glm::vec3 base = at;
			base.z = 1.0f;
			qc::VR_CST_Put (Ent (a), base - (side * 18.0f));
			qc::VR_CST_Put (Ent (b), base + (side * 18.0f));
			qc::VR_CST_Move (Ent (a), base - (side * 8.5f));
			qc::VR_CST_Move (Ent (b), base + (side * 8.5f));
		}
	}
	else if (G->vr_cst_case == 2.0f)
	{
		at = bi::ragdollpoint (Ent (g_), bi::ragdolllimbs (Ent (g_), 3.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
		// (from its pelvis out through its head: the block's middle 5 units past the head's,
		glm::vec3 out = at - E (g_)->origin;
		// clear of its chest)
		out.z = 0.0f;
		at = at + (qbi::normalize (out) * 5.0f);
		glm::vec3 lo = at - glm::vec3 (8.0f, 8.0f, 0.0f);
		lo.z = -2.0f;
		// (its head, or its neck: the head's cut)
		v0 = at + glm::vec3 (8.0f, 8.0f, 48.0f);
		t0 = qc::VR_Limb_Bit (3.0f);
		t0 = (float)((int)t0 | (int)qc::VR_Limb_Bit (4.0f));
		if (!QI (qc::VR_CST_Clear (Ent (g_), lo, v0, t0)))
		{
			qc::VR_CST_Again ();
			return;
		}
		int h = qc::VR_CST_Mover (qstr::crush_small).ofs ();
		qc::VR_CST_Put (Ent (h), at + glm::vec3 (0.0f, 0.0f, 40.0f));
		qc::VR_CST_Move (Ent (h), at - (glm::vec3 (0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
	}
	else if ((G->vr_cst_case == 3.0f) || (G->vr_cst_case == 4.0f))
	{
		int w = qc::VR_CST_Mover (qstr::crush_big).ofs ();
		at = (E (g_)->absmin + E (g_)->absmax) * 0.5f;
		if (G->vr_cst_case == 4.0f)
		{
			// (its near edge 24 units off the body's box)
			at.x = (E (g_)->absmax.x + 24.0f) + ((E (w)->maxs.x - E (w)->mins.x) * 0.5f);
		}
		at.z = 1.0f;
		qc::VR_CST_Put (Ent (w), at + glm::vec3 (0.0f, 0.0f, 64.0f));
		qc::VR_CST_Move (Ent (w), at);
	}
	else
	{
		t0 = qc::VR_CST_Mover (qstr::crush_lift).bits ();
		v0 = qc::VR_CST_Spot (5.0f) + glm::vec3 (0.0f, 0.0f, 96.0f);
		qc::VR_CST_Move (Ent (QI (t0)), v0);
	}
	int t90 = qc::VR_CST_Name (G->vr_cst_case).id ();
	qc::VR_Test_Print (Str (
	    QI (bi::sprintf (qstr::crushtest_s_doors_moving_body_at, QF (t90), E (g_)->origin, G->vr_cst_joint).bits ())));
	G->vr_cst_state = 3.0f;
	G->vr_cst_frames = 0.0f;
}

// vr_crush_test.qc:310
void VR_CST_Judge ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CST_Judge);
	int g_ = G->vr_cst_g.ofs ();
	int n = qc::VR_CST_Name (G->vr_cst_case).id ();
	float t0 = bi::ragdolllimbs (Ent (g_), 2.0f);
	bi::ragdolllimbs (Ent (g_), 2.0f);
	float cut = t0 - (float)((int)F (OFS_RETURN) & (int)G->vr_cst_cut0);
	float gibbed = G->vr_crush_gibs > G->vr_cst_gibs0;
	float calls = G->vr_crush_calls - G->vr_cst_calls0;
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::crushtest_s_g_crushes_bones_cut, n, calls, cut, gibbed, E (g_)->vr_headless, E (g_)->origin.z, G->vr_cst_z0)
	        .bits ())));
	if ((G->vr_cst_case == 1.0f) || (G->vr_cst_case == 6.0f))
	{
		float arm = G->vr_cst_arm;
		t0 = (cut != 0.0f && (float)((int)cut & (int)arm) == cut && !gibbed) && !E (g_)->vr_headless;
		bi::sprintf (qstr::s_the_forearm_s_arm_cut, n, cut, arm);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	else if (G->vr_cst_case == 2.0f)
	{
		t0 = E (g_)->vr_headless && (!gibbed);
		bi::sprintf (qstr::s_beheaded_no_gib, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	else if (G->vr_cst_case == 3.0f)
	{
		bi::sprintf (qstr::s_gibbed, n);
		qc::VR_Test_Check (gibbed, Str (QI (F (OFS_RETURN))));
	}
	else if (G->vr_cst_case == 4.0f)
	{
		t0 = (calls == 0.0f) && (cut == 0.0f) && (!gibbed);
		bi::sprintf (qstr::s_nothing_crushed, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		t0 = (calls == 0.0f) && (cut == 0.0f) && (!gibbed);
		bi::sprintf (qstr::s_nothing_crushed, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (g_)->origin.z > (G->vr_cst_z0 + 60.0f);
		bi::sprintf (qstr::s_the_body_carried_up_0f, n, E (g_)->origin.z - G->vr_cst_z0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	if ((!gibbed) && QF (g_))
	{
		bi::remove (Ent (g_));
	}
	qc::VR_CST_Next ();
}

// vr_crush_test.qc:349
void VR_CrushTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CrushTest_Frame);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->vr_cst_state == 0.0f)
	{
		float req = qbi::cvar_hget (G->cvarh_vr_crush_test);
		if ((!req) || QCPP_ENOT (p))
		{
			return;
		}
		bi::cvar_set (qstr::vr_crush_test, qstr::n0);
		if (req == 1.0f)
		{
			qc::VR_CST_Begin (Ent (p), 1.0f, 6.0f);
			return;
		}
		if ((req >= 2.0f) && (req <= 7.0f))
		{
			qc::VR_CST_Begin (Ent (p), req - 1.0f, req - 1.0f);
		}
		return;
	}
	G->vr_cst_frames = G->vr_cst_frames + 1.0f;
	if (G->vr_cst_frames > qk::VR_CST_GIVEUP)
	{
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		bi::sprintf (qstr::s_timed_out_in_state_g, F (OFS_RETURN), G->vr_cst_state);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_CST_Next ();
		return;
	}
	if (G->vr_cst_state == 1.0f)
	{
		if (G->vr_cst_frames < 10.0f)
		{
			// (its spawn done: its health set as it starts)
			return;
		}
		// (put back on its spot: it may have stepped off; the lift's: on it)
		glm::vec3 spot = qc::VR_CST_Spot (G->vr_cst_case) + glm::vec3 (0.0f, 0.0f, 24.0f);
		if (G->vr_cst_case == 5.0f)
		{
			spot.z = spot.z + 16.0f;
		}
		G->vr_cst_g.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (G->vr_cst_g, spot);
		// (no knock: it dies where it is put)
		qc::T_Damage (G->vr_cst_g, G->vr_cst_g, Ent (p), E (G->vr_cst_g)->health + 1.0f);
		G->vr_cst_state = 2.0f;
		G->vr_cst_frames = 0.0f;
		return;
	}
	if (G->vr_cst_state == 2.0f)
	{
		glm::vec3 m = (E (G->vr_cst_g)->absmin + E (G->vr_cst_g)->absmax) * 0.5f;
		G->vr_cst_still = qbi::vlen (m - G->vr_cst_mid) < 0.600000024f ? G->vr_cst_still + 1.0f : 0.0f;
		G->vr_cst_mid = m;
		if (bi::isragdoll (G->vr_cst_g) && (G->vr_cst_still >= 36.0f))
		{
			qc::VR_CST_Doors ();
		}
		return;
	}
	if (G->vr_cst_state == 3.0f)
	{
		float moving = 0.0f;
		int e = bi::find (G->world, fld::classname, qstr::func_wall).ofs ();
		while (frame.turn () && e)
		{
			if (qvne (E (e)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				moving = 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::func_wall).ofs ();
		}
		if (G->vr_crush_gibs != G->vr_cst_gibs0)
		{
			qc::VR_CST_Judge ();
			return;
		}
		if ((G->vr_cst_frames < 3.0f) || moving)
		{
			return;
		}
		// (then a while with the doors shut on it, or resting on the stopped lift)
		G->vr_cst_state = 4.0f;
		G->vr_cst_frames = 0.0f;
		return;
	}
	if ((G->vr_cst_state == 4.0f) &&
	    ((G->vr_crush_gibs != G->vr_cst_gibs0) || (G->vr_cst_frames >= (G->vr_cst_case == 5.0f ? 36.0f : 12.0f))))
	{
		qc::VR_CST_Judge ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
