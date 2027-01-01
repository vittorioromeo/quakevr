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
#include "game_test.h"

#include <glm/common.hpp>

#ifdef QVR_TESTS

namespace
{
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
	QCPP_FN (VR_CST_Mover);
	return bi::find (G->world, fld::targetname, xName);
}

// vr_crush_test.qc:37
void VR_CST_Put (Ent m, glm::vec3 xAt)
{
	QCPP_FN (VR_CST_Put);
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
	QCPP_FN (VR_CST_Move);
	glm::vec3 c = (E (m)->mins + E (m)->maxs) * 0.5f;
	c.z = E (m)->mins.z;
	const SelfScope selfScope (m);
	qc::SUB_CalcMove (game::self (), xTo - c, 100.0f, game::Fn (fnum::SUB_Null));
}

// vr_crush_test.qc:58
void VR_CST_Park (Ent m)
{
	QCPP_FN (VR_CST_Park);
	m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	m.set (&qfields::think, game::Fn (fnum::SUB_Null));
	m.set (&qfields::nextthink, 0.0f);
	bi::setorigin (m, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_crush_test.qc:66
void VR_CST_ParkAll ()
{
	QCPP_FN (VR_CST_ParkAll);
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (QS ("crush_small")).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (QS ("crush_big")).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (QS ("crush_pair_a")).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (QS ("crush_pair_b")).bits ())));
	qc::VR_CST_Park (Ent (QI (qc::VR_CST_Mover (QS ("crush_lift")).bits ())));
}

// vr_crush_test.qc:75
Str VR_CST_Name (float xCase)
{
	QCPP_FN (VR_CST_Name);
	if (xCase == 1.0f)
	{
		return QS ("arm");
	}
	if (xCase == 2.0f)
	{
		return QS ("head");
	}
	if (xCase == 3.0f)
	{
		return QS ("whole body");
	}
	if (xCase == 4.0f)
	{
		return QS ("near miss");
	}
	if (xCase == 5.0f)
	{
		return QS ("lift");
	}
	return QS ("double door");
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
	QCPP_FN (VR_CST_InBox);
	return (xAt.x >= (xLo.x - qk::VR_CST_GIRTH)) && (xAt.x <= (xHi.x + qk::VR_CST_GIRTH)) &&
	       (xAt.y >= (xLo.y - qk::VR_CST_GIRTH)) && (xAt.y <= (xHi.y + qk::VR_CST_GIRTH));
}

// vr_crush_test.qc:102
float VR_CST_Clear (Ent g_, glm::vec3 xLo, glm::vec3 xHi, float xAllowed)
{
	QCPP_FN (VR_CST_Clear);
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
				qc::VR_Test_Print (Str (QI (bi::sprintf (QS ("crushtest: part %g lies under the doors\n"), b).bits ())));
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
	QCPP_FN (VR_CST_Across);
	glm::vec3 v0 = bi::ragdollpoint (g_, j + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	glm::vec3 along = v0 - bi::ragdollpoint (g_, j, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	if (qbi::fabs (along.x) < qbi::fabs (along.y))
	{
		return glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	return glm::vec3 (0.0f, 1.0f, 0.0f);
}

// Where the double door shuts on joint `j`'s hand: 3 units past its middle, clear of the body it lies beside.
static glm::vec3 VR_CST_PastHand (Ent g_, float j)
{
	const glm::vec3 hand = bi::ragdollpoint (g_, j + 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	glm::vec3 along = hand - bi::ragdollpoint (g_, j, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	along = along * (glm::vec3 (1.0f, 1.0f, 0.0f) - qc::VR_CST_Across (g_, j));
	return hand + (qbi::normalize (along) * 3.0f);
}

// Whether the piece of body `g_` that case `test` is about (joint `j`'s hand, or the head) is between or under its doors.
static bool VR_CST_PieceInDoors (float test, Ent g_, float j)
{
	const bool pair = test == 6.0f;
	const Ent a = qc::VR_CST_Mover (pair ? QS ("crush_pair_a") : QS ("crush_small"));
	const Ent b = qc::VR_CST_Mover (pair ? QS ("crush_pair_b") : QS ("crush_small"));
	const glm::vec3 lo = glm::min (E (a)->absmin, E (b)->absmin), hi = glm::max (E (a)->absmax, E (b)->absmax);
	const float bone = test == 2.0f ? bi::ragdolllimbs (g_, 3.0f) : j + 1.0f;
	const glm::vec3 piece = bi::ragdollpoint (g_, bone, glm::vec3 (0.0f, 0.0f, 0.0f), 2.0f);
	qc::VR_Test_Print (
	    Str (QI (bi::sprintf (QS ("crushtest: the piece at %v, the doors %v to %v\n"), piece, lo, hi).bits ())));
	return piece.x > lo.x && piece.x < hi.x && piece.y > lo.y && piece.y < hi.y && piece.z < hi.z;
}

// vr_crush_test.qc:130
float VR_CST_Forearm (Ent g_)
{
	QCPP_FN (VR_CST_Forearm);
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
				at = VR_CST_PastHand (g_, j);
				// (to the two slabs' outer faces as they start: they are put there, onto whatever lies there)
				half = (side * 26.0f) + ((glm::vec3 (1.0f, 1.0f, 0.0f) - side) * 8.0f);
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
	QCPP_FN (VR_CST_Finish);
	qc::VR_CST_ParkAll ();
	bi::cvar_set (QS ("vr_ragdoll_active"), Str (QI (bi::ftos (G->vr_cst_active).bits ())));
	G->vr_cst_state = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_crush_test.qc:164
void VR_CST_Next ()
{
	QCPP_FN (VR_CST_Next);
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
	QCPP_FN (VR_CST_Spawn);
	if (xAgain && G->vr_cst_g.bits ())
	{
		bi::remove (G->vr_cst_g);
	}
	G->vr_cst_tries = G->vr_cst_tries + 1.0f;
	qc::VR_CST_ParkAll ();
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	glm::vec3 spot = qc::VR_CST_Spot (G->vr_cst_case);
	if (G->vr_cst_case == 5.0f)
	{
		qc::VR_CST_Put (Ent (QI (qc::VR_CST_Mover (QS ("crush_lift")).bits ())), spot);
		spot.z = 16.0f;
	}
	G->vr_cst_g = qc::VR_Test_Spawn (Ent (p), 0.0f, spot + glm::vec3 (0.0f, 0.0f, 24.0f), 90.0f);
	G->vr_cst_state = 1.0f;
	G->vr_cst_frames = 0.0f;
	G->vr_cst_still = 0.0f;
	if (G->vr_cst_g == G->world)
	{
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		game::checkf (0.0f, QS ("%s: a grunt spawned"), F (OFS_RETURN));
		qc::VR_CST_Next ();
	}
}

// vr_crush_test.qc:202
void VR_CST_Begin (Ent, float xFirst, float xLast)
{
	QCPP_FN (VR_CST_Begin);
	qc::VR_Test_Begin (QS ("crushtest"));
	if (QCPP_ENOT (qc::VR_CST_Mover (QS ("crush_small"))) || QCPP_ENOT (qc::VR_CST_Mover (QS ("crush_lift"))))
	{
		qc::VR_Test_Check (0.0f, QS ("the map's movers (map vrcrush)"));
		qc::VR_Test_Verdict ();
		return;
	}
	// (limp bodies: a dying grunt staggers off his spot, off the lift's platform or against a wall, before the doors move)
	G->vr_cst_active = qvr::vr_ragdoll_active.value;
	bi::cvar_set (QS ("vr_ragdoll_active"), QS ("0"));
	G->vr_cst_case = xFirst - 1.0f;
	G->vr_cst_last = xLast;
	qc::VR_CST_Next ();
}

// vr_crush_test.qc:217
void VR_CST_Again ()
{
	QCPP_FN (VR_CST_Again);
	int t90 = qc::VR_CST_Name (G->vr_cst_case).id ();
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (QS ("crushtest: %s: grunt %g lies with the piece too near the rest of it: another\n"), QF (t90), G->vr_cst_tries)
	        .bits ())));
	if (G->vr_cst_tries >= qk::VR_CST_TRIES)
	{
		I (OFS_RETURN) = qc::VR_CST_Name (G->vr_cst_case).id ();
		game::checkf (0.0f,
		              QS ("%s: a grunt lying with the piece clear of the rest of it (%g tries)"),
		              F (OFS_RETURN),
		              G->vr_cst_tries);
		qc::VR_CST_Next ();
		return;
	}
	qc::VR_CST_Spawn (1.0f);
}

// vr_crush_test.qc:231
void VR_CST_Doors ()
{
	QCPP_FN (VR_CST_Doors);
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
			int s = qc::VR_CST_Mover (QS ("crush_small")).ofs ();
			qc::VR_CST_Put (Ent (s), at + glm::vec3 (0.0f, 0.0f, 40.0f));
			qc::VR_CST_Move (Ent (s), at - (glm::vec3 (0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
		}
		else
		{
			glm::vec3 side = qc::VR_CST_Across (Ent (g_), G->vr_cst_joint);
			int a = qc::VR_CST_Mover (QS ("crush_pair_a")).ofs ();
			int b = qc::VR_CST_Mover (QS ("crush_pair_b")).ofs ();
			glm::vec3 base = VR_CST_PastHand (Ent (g_), G->vr_cst_joint);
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
		int h = qc::VR_CST_Mover (QS ("crush_small")).ofs ();
		qc::VR_CST_Put (Ent (h), at + glm::vec3 (0.0f, 0.0f, 40.0f));
		qc::VR_CST_Move (Ent (h), at - (glm::vec3 (0.0f, 0.0f, 1.0f) * (at.z - 1.0f)));
	}
	else if ((G->vr_cst_case == 3.0f) || (G->vr_cst_case == 4.0f))
	{
		int w = qc::VR_CST_Mover (QS ("crush_big")).ofs ();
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
		t0 = qc::VR_CST_Mover (QS ("crush_lift")).bits ();
		v0 = qc::VR_CST_Spot (5.0f) + glm::vec3 (0.0f, 0.0f, 96.0f);
		qc::VR_CST_Move (Ent (QI (t0)), v0);
	}
	int t90 = qc::VR_CST_Name (G->vr_cst_case).id ();
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (QS ("crushtest: %s: doors moving (body at %v, joint %g)\n"), QF (t90), E (g_)->origin, G->vr_cst_joint)
	        .bits ())));
	G->vr_cst_state = 3.0f;
	G->vr_cst_frames = 0.0f;
}

// vr_crush_test.qc:310
void VR_CST_Judge ()
{
	QCPP_FN (VR_CST_Judge);
	int g_ = G->vr_cst_g.ofs ();
	int n = qc::VR_CST_Name (G->vr_cst_case).id ();
	float t0 = bi::ragdolllimbs (Ent (g_), 2.0f);
	bi::ragdolllimbs (Ent (g_), 2.0f);
	float cut = t0 - (float)((int)F (OFS_RETURN) & (int)G->vr_cst_cut0);
	float gibbed = G->vr_crush_gibs > G->vr_cst_gibs0;
	float calls = G->vr_crush_calls - G->vr_cst_calls0;
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (QS ("crushtest: %s: %g crushes, bones cut %g, gibbed %g, headless %g, body z %.0f (was %.0f)\n"),
	                 n,
	                 calls,
	                 cut,
	                 gibbed,
	                 E (g_)->vr_headless,
	                 E (g_)->origin.z,
	                 G->vr_cst_z0)
	        .bits ())));
	const bool piece = G->vr_cst_case == 1.0f || G->vr_cst_case == 2.0f || G->vr_cst_case == 6.0f;
	if (piece && calls == 0.0f && cut == 0.0f && !gibbed && !VR_CST_PieceInDoors (G->vr_cst_case, Ent (g_), G->vr_cst_joint))
	{
		// (squeezed out as they shut, not caught: nothing to judge; one still in them uncut fails below)
		qc::VR_CST_Again ();
		return;
	}
	if ((G->vr_cst_case == 1.0f) || (G->vr_cst_case == 6.0f))
	{
		float arm = G->vr_cst_arm;
		t0 = (cut != 0.0f && (float)((int)cut & (int)arm) == cut && !gibbed) && !E (g_)->vr_headless;
		game::checkf (t0, QS ("%s: the forearm's arm cut (bones %g of %g), nothing else, no gib"), n, cut, arm);
	}
	else if (G->vr_cst_case == 2.0f)
	{
		t0 = E (g_)->vr_headless && (!gibbed);
		game::checkf (t0, QS ("%s: beheaded, no gib"), n);
	}
	else if (G->vr_cst_case == 3.0f)
	{
		bi::sprintf (QS ("%s: gibbed"), n);
		qc::VR_Test_Check (gibbed, Str (QI (F (OFS_RETURN))));
	}
	else if (G->vr_cst_case == 4.0f)
	{
		t0 = (calls == 0.0f) && (cut == 0.0f) && (!gibbed);
		game::checkf (t0, QS ("%s: nothing crushed"), n);
	}
	else
	{
		t0 = (calls == 0.0f) && (cut == 0.0f) && (!gibbed);
		game::checkf (t0, QS ("%s: nothing crushed"), n);
		t0 = E (g_)->origin.z > (G->vr_cst_z0 + 60.0f);
		game::checkf (t0, QS ("%s: the body carried up (%.0f units)"), n, E (g_)->origin.z - G->vr_cst_z0);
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
	QCPP_FN (VR_CrushTest_Frame);
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (G->vr_cst_state == 0.0f)
	{
		float req = qvr::vr_crush_test.value;
		if ((!req) || QCPP_ENOT (p))
		{
			return;
		}
		bi::cvar_set (QS ("vr_crush_test"), QS ("0"));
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
		game::checkf (0.0f, QS ("%s: timed out in state %g"), F (OFS_RETURN), G->vr_cst_state);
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
		int e = bi::find (G->world, fld::classname, QS ("func_wall")).ofs ();
		while (frame.turn () && e)
		{
			if (qvne (E (e)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				moving = 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, QS ("func_wall")).ofs ();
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
