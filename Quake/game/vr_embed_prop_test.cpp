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
constexpr int VR_EQ_Begin = 4248;
constexpr int VR_EQ_Across = 4249;
constexpr int VR_EQ_Crate = 4250;
constexpr int VR_EQ_Gib = 4251;
constexpr int VR_EQ_Step = 4252;
} // namespace fnum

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
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embed_prop_test.qc:25
void VR_EQ_Begin ()
{
	QCPP_FN (VR_EQ_Begin);
	qc::VR_Test_BeginFlags (QS ("propblade"), qk::VR_TEST_LOUD);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	F (OFS_PARM0) = G->cvarh_vr_embed_props;
	QCPP_BUILTIN (303660, 1, 241); // cvar_hget
	G->vr_ep_props = F (OFS_RETURN);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	G->vr_et_on = 34.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_embed_prop_test.qc:38
float VR_EQ_Across (Ent self, Ent w)
{
	QCPP_FN (VR_EQ_Across);
	// vector gap = w.origin - VRGetHandPos(cVR_MainHand);
	glm::vec3 gap = E (w)->origin - ((self->handpos * 1.0f) + (self->offhandpos * 0.0f));
	G->vr_eq_along = qdot (gap, E (w)->vr_stick_dir);
	return qbi::vlen (gap - (E (w)->vr_stick_dir * G->vr_eq_along));
}

// vr_embed_prop_test.qc:45
void VR_EQ_Crate ()
{
	QCPP_FN (VR_EQ_Crate);
	float t0;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	if (G->vr_et_s < 10.0f)
	{
		if ((G->vr_et_s == 0.0f) && (G->vr_ee_target == G->world))
		{
			bi::setorigin (Ent (p), G->vr_eh_home);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// (as test 30 puts the hand)
			bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
			G->vr_ee_target = qc::VR_EP_Crate (1.0f, 50.0f);
		}
		if (qc::VR_EH_Blow (WID_SWORD, 6.0f, 0.0f, 0.0f, t) != 0.0f)
		{
			qc::VR_ET_To (10.0f);
		}
		return;
	}
	int c = G->vr_et_m.ofs ();
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if (G->vr_et_s == 10.0f)
	{
		// VR_Test_Check(w != world && w.vr_stick_kind == AXESTICK_PROP && w.vr_stick_ent == c, sprintf("a sword's stab into a crate stays in, held (kind %g)", w.vr_stick_
		t0 = (w != G->world.ofs ()) && (E (w)->vr_stick_kind == qk::AXESTICK_PROP) && (E (w)->vr_stick_ent.ofs () == c);
		bi::sprintf (QS ("a sword's stab into a crate stays in, held (kind %g)"), E (w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_EP_Next (game::self ());
			return;
		}
		G->vr_et_w = Ent (w);
		bi::localcmd (QS ("vr_mock_hand_aim main off\n"));
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((G->vr_et_s == 11.0f) && (t > 0.5f))
	{
		float still = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		// VR_Test_Print(sprintf("%s: held, still: the handle %.1f units from the real hand across the blade (%.1f along it: the stab's own, its slack), by its handle %g\n
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("%s: held, still: the handle %.1f units from the real hand across the blade (%.1f along it: the stab's own, its slack), by its handle %g\n"),
		                 G->vr_test_tag,
		                 still,
		                 G->vr_eq_along,
		                 E (G->vr_et_w)->vr_hold_byhandle)
		        .bits ())));
		// VR_Test_Check(w == vr_et_w && still <= 1.5, sprintf("held still, the handle is in the real hand (%.1f units off across the blade, 1.5 allowed; held %g)", still,
		t0 = (w == G->vr_et_w.ofs ()) && (still <= 1.5f);
		bi::sprintf (QS ("held still, the handle is in the real hand (%.1f units off across the blade, 1.5 allowed; held %g)"),
		             still,
		             float (w == G->vr_et_w.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_ep_at = E (c)->origin;
		// vr_ep_from = VRGetHandPos(cVR_MainHand);
		G->vr_ep_from = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
		G->vr_eq_gap = 0.0f;
		glm::vec3 v3 = qc::VR_AxeStick_Turn (G->vr_eh_fw, glm::vec3 (0.0f, 0.0f, 1.0f), 90.0f) * 20.0f;
		qc::VR_EH_HandTo (G->vr_ep_from + v3, 1.0f);
		qc::VR_ET_To (12.0f);
		return;
	}
	if (G->vr_et_s == 12.0f)
	{
		float t90 = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		G->vr_eq_gap = qbi::max_ (G->vr_eq_gap, t90);
		if (!((t > 1.60000002f) || (w != G->vr_et_w.ofs ())))
		{
			return;
		}
		glm::vec3 went = E (c)->origin - G->vr_ep_at;
		went.z = 0.0f;
		float settled = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("%s: the hand moved 20 units aside in 1 s: the crate came %.1f units, the handle %.1f units from the real hand at most across the blade, %.1f settled (pull %.0f N)\n"),
		                 G->vr_test_tag,
		                 qbi::vlen (went),
		                 G->vr_eq_gap,
		                 settled,
		                 E (G->vr_et_w)->vr_hold_proppull)
		        .bits ())));
		qc::VR_Test_Check (float (w == G->vr_et_w.ofs ()), QS ("dragged aside: still held"));
		t0 = qbi::vlen (went) >= 8.0f;
		F (OFS_RETURN) = qbi::vlen (went);
		bi::sprintf (QS ("a held handle pulls the crate (%.1f units of the hand's 20, at least 8)"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(settled <= 3, sprintf("the handle stays in the hand (%.1f units off across the blade settled, 3 allowed; %.1f at most on the way)", settled, vr_eq
		t0 = settled <= 3.0f;
		bi::sprintf (QS ("the handle stays in the hand (%.1f units off across the blade settled, 3 allowed; %.1f at most on the way)"),
		             settled,
		             G->vr_eq_gap);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w != G->vr_et_w.ofs ())
		{
			qc::VR_ET_To (13.0f);
			return;
		}
		G->vr_eq_dir0 = E (G->vr_et_w)->vr_stick_dir;
		G->vr_eq_turned = 0.0f;
		qc::VR_ET_To (15.0f);
		return;
	}
	if (G->vr_et_s == 15.0f)
	{
		if (G->vr_eq_turned < 20.0f)
		{
			G->vr_eq_turned = G->vr_eq_turned + 1.0f;
			bi::localcmd (QS ("vr_mock_hand_turn main 0 1 0\n"));
			return;
		}
		if (!((t > 1.0f) || (w != G->vr_et_w.ofs ())))
		{
			return;
		}
		float turnAlong = qdot (E (G->vr_et_w)->vr_stick_dir, G->vr_eq_dir0);
		float turnedBy = bi::atan2 (qbi::vlen (E (G->vr_et_w)->vr_stick_dir - (G->vr_eq_dir0 * turnAlong)), turnAlong) *
		                 57.2957802f;
		float across = qc::VR_EQ_Across (game::self (), G->vr_et_w);
		// VR_Test_Print(sprintf("%s: the wrist turned 20 degrees: the blade (the crate with it) turned %.1f degrees, the handle %.1f units from the real hand across the b
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("%s: the wrist turned 20 degrees: the blade (the crate with it) turned %.1f degrees, the handle %.1f units from the real hand across the blade (pull %.0f N)\n"),
		                 G->vr_test_tag,
		                 turnedBy,
		                 across,
		                 E (G->vr_et_w)->vr_hold_proppull)
		        .bits ())));
		// VR_Test_Check(w == vr_et_w && turnedBy <= 20, sprintf("the wrist turned on a blade in a crate: still held, the crate turns no further than the wrist (%.1f of it
		t0 = (w == G->vr_et_w.ofs ()) && (turnedBy <= 20.0f);
		bi::sprintf (QS ("the wrist turned on a blade in a crate: still held, the crate turns no further than the wrist (%.1f of its 20 degrees; held %g)"),
		             turnedBy,
		             float (w == G->vr_et_w.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = across <= 3.0f;
		bi::sprintf (QS ("the handle still in the hand (%.1f units off across the blade, 3 allowed)"), across);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (QS ("-grabmain\n"));
		qc::VR_ET_To (13.0f);
		return;
	}
	if ((G->vr_et_s == 13.0f) && (t > 0.400000006f))
	{
		// VR_Test_Check(VR_EH_Blade() == world && vr_et_w.vr_stick_kind == AXESTICK_PROP && vr_et_w.vr_stick_ent == c, sprintf("let go of: it stays in the crate (kind %g)
		I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
		t0 = ((I (OFS_RETURN) == G->world.ofs ()) && (E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_PROP)) &&
		     E (G->vr_et_w)->vr_stick_ent.ofs () == c;
		bi::sprintf (QS ("let go of: it stays in the crate (kind %g)"), E (G->vr_et_w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_eq_d0 = qbi::vlen (E (G->vr_et_w)->vr_stick_at - E (c)->origin);
		G->vr_ep_at = E (c)->origin;
		bi::physicspush (Ent (c), (E (c)->absmin + E (c)->absmax) * 0.5f, G->vr_eh_fw * 250.0f);
		qc::VR_ET_To (14.0f);
		return;
	}
	if ((G->vr_et_s == 14.0f) && (t > 0.600000024f))
	{
		float pushed = qbi::vlen (E (c)->origin - G->vr_ep_at);
		float drift = qbi::fabs (qbi::vlen (E (G->vr_et_w)->vr_stick_at - E (c)->origin) - G->vr_eq_d0);
		t0 = (pushed > 4.0f) && (E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_PROP) && (drift < 1.0f);
		// sprintf("pulling the crate drags the blade: pushed %.1f units, where the blade went in stays on it (%.2f units off its place on the crate, 1 allowed)", pushed,
		bi::sprintf (QS ("pulling the crate drags the blade: pushed %.1f units, where the blade went in stays on it (%.2f units off its place on the crate, 1 allowed)"),
		             pushed,
		             drift);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_EP_Next (game::self ());
	}
}

// vr_embed_prop_test.qc:152
void VR_EQ_Gib ()
{
	QCPP_FN (VR_EQ_Gib);
	float t7, t8;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	int g_ = G->vr_ets_g[0];
	float h = qk::cVR_OffHand;
	if (G->vr_et_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::tune_set (QS ("vr_embed_skewer_most"), QS ("3"));
		bi::cvar_set (QS ("vr_embed_probe"), QS ("reset"));
		bi::cvar_set (QS ("vr_embed_probe_gibsnap"), QS ("-1"));
		// (as test 21 places the other hand)
		bi::localcmd (QS ("vr_mock_hand_to_absolute 0\n+grabmain\n"));
		qc::VR_ET_To (10.0f);
		return;
	}
	// else if(vr_et_s == 10 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand))
	if ((G->vr_et_s == 10.0f) && float (!(!((float)((int)E (p)->vrbits0 & 8)))) +
	                                 ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f))
	{
		qc::VR_EH_Give (game::self (), WID_SWORD, 0.0f);
		int t90 = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
		Ent (t90).set (&qfields::mh_far, glm::vec3 (0.0f, 0.0f, 0.0f));
		// (its line, from the next frame's melee)
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) &&
	    qvne (E (qc::VR_Blow (game::self (), qk::cVR_MainHand))->mh_far, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (E (p)->v_angle);
		QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
		G->vr_ets_g[0] = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN)).ofs ();
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && E (g_)->takedamage)
	{
		qc::VR_ETS_PutOn (Ent (g_), 0.0f);
		qc::VR_ETS_Blow (Ent (p), Ent (g_), qk::VR_MKIND_STAB, 6.0f);
		qc::VR_Test_Check (float (E (g_)->vr_gib && (E (g_)->vr_skewer_p.ofs () == p)),
		                   QS ("a gib on the blade in the main hand"));
		qc::VRSetHandEmpty (Ent (p), h);
		G->vr_eq_off = 16.0f;
		G->vr_eq_tries = 0.0f;
		qc::VR_ET_To (20.0f);
		return;
	}
	if ((G->vr_et_s == 20.0f) && (t > 0.300000012f))
	{
		if (E (g_)->vr_skewer_p.ofs () != p)
		{
			qc::VR_Test_Check (0.0f, QS ("the gib came off the blade before any grip"));
			qc::VR_ET_To (40.0f);
			return;
		}
		// (on the other hand's own side of the blade)
		float t92 = qc::VR_Skewer_Back (Ent (g_), qc::VR_Skewer_Line (Ent (g_)));
		G->vr_et_at = qc::VR_ETS_OffHandOn (Ent (g_), t92, 0.0f - G->vr_eq_off);
		qc::VR_ET_To (21.0f);
		return;
	}
	// (settled: its jump there is no yank)
	if ((G->vr_et_s == 21.0f) &&
	    (qbi::vlen ((E (p)->handvel * float (h != qk::cVR_OffHand)) + (E (p)->offhandvel * float (h == qk::cVR_OffHand))) <
	     0.5f) &&
	    ((qbi::vlen (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
	                  (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
	                 G->vr_et_at) < 1.0f) ||
	     (t > 0.5f)))
	{
		if (qbi::vlen (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
		               G->vr_et_at) >= 1.0f)
		{
			// VR_Test_Check(FALSE, sprintf("the other hand didn't get to its place (%.1f units from it, %.1f off the line; the hand %v, its place %v, you %v)", vlen(VRGetHand
			float t4 = qbi::vlen (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                       (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
			                      G->vr_et_at);
			bi::sprintf (QS ("the other hand didn't get to its place (%.1f units from it, %.1f off the line; the hand %v, its place %v, you %v)"),
			             t4,
			             G->vr_eq_off,
			             (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                 (E (G->self)->offhandpos * float (h == qk::cVR_OffHand)),
			             G->vr_et_at,
			             E (p)->origin);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_ET_To (40.0f);
			return;
		}
		bi::localcmd (QS ("+graboff\n"));
		G->vr_eq_tries = G->vr_eq_tries + 1.0f;
		qc::VR_ET_To (22.0f);
		return;
	}
	if ((G->vr_et_s == 22.0f) && (t > 0.0799999982f))
	{
		if (E (g_)->vr_skewer_grip == (h + 1.0f))
		{
			glm::vec3 hp = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			               (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			float from = qbi::vlen (hp - E (g_)->vr_skewer_c);
			float r = qc::VR_Skewer_Radius (Ent (g_));
			glm::vec3 hold = E (g_)->vr_skewer_c + E (g_)->vr_skewer_gripd;
			bi::makevectors (
			    (E (p)->handrot * float (h != qk::cVR_OffHand)) + (E (p)->offhandrot * float (h == qk::cVR_OffHand)));
			float again = qbi::vlen (bi::carryfit (Ent (g_), hold, G->v_right, G->v_forward, G->v_up));
			// VR_Test_Print(strcat(sprintf("%s: the other hand took hold of the gib %.1f units off the blade's line, %.1f units from its middle (its box's width %.1f), try %g
			bi::sprintf (QS ("%s: the other hand took hold of the gib %.1f units off the blade's line, %.1f units from its middle (its box's width %.1f), try %g; "),
			             G->vr_test_tag,
			             G->vr_eq_off,
			             from,
			             r,
			             G->vr_eq_tries);
			t7 = F (OFS_RETURN);
			t8 = qbi::vlen (hold - hp);
			F (OFS_RETURN) = qbi::vlen (E (g_)->vr_skewer_gripd);
			bi::sprintf (QS ("its hold %.2f units from the hand, %.2f from the gib's middle (the ball's %.1f)\n"),
			             t8,
			             F (OFS_RETURN),
			             r + qk::VR_SKEWER_PALM);
			qc::VR_Test_Print (Str (QI (bi::strcat (Str (QI (t7)), Str (QI (F (OFS_RETURN)))).bits ())));
			t7 = G->vr_eq_tries > 1.0f;
			bi::sprintf (QS ("16 units off it, no hold (%g tries before it took)"), G->vr_eq_tries - 1.0f);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(from <= r + VR_SKEWER_PALM, sprintf("it takes hold only with the hand at the gib as drawn (%.1f units from its middle, its box's width %.1f)", fro
			t7 = from <= (r + qk::VR_SKEWER_PALM);
			bi::sprintf (QS ("it takes hold only with the hand at the gib as drawn (%.1f units from its middle, its box's width %.1f)"),
			             from,
			             r);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vlen(hold - hp) <= 2 && again < 0.2, sprintf("the hand's hold is on the gib's drawn surface, where the hand is (%.2f units from the hand; the fit
			t7 = (qbi::vlen (hold - hp) <= 2.0f) && (again < 0.200000003f);
			F (OFS_RETURN) = qbi::vlen (hold - hp);
			bi::sprintf (QS ("the hand's hold is on the gib's drawn surface, where the hand is (%.2f units from the hand; the fit from there asks %.2f more)"),
			             F (OFS_RETURN),
			             again);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
			qc::VR_ET_To (30.0f);
			return;
		}
		bi::localcmd (QS ("-graboff\n"));
		qc::VR_ET_To (23.0f);
		return;
	}
	if ((G->vr_et_s == 23.0f) && (t > 0.0799999982f) &&
	    !(((!(!((float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING)))) * (h != qk::cVR_OffHand)) +
	      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))))
	{
		G->vr_eq_off = G->vr_eq_off - 1.0f;
		if (G->vr_eq_off < 0.0f)
		{
			qc::VR_Test_Check (0.0f, QS ("the other hand never took hold of the gib, down to the blade's line"));
			qc::VR_ET_To (40.0f);
			return;
		}
		qc::VR_ET_To (20.0f);
		// (no wait: the next try)
		G->vr_et_t0 = G->time - 1.0f;
		return;
	}
	// (the drawn hand gone onto it: the engine's skewerDrawnHand)
	if ((G->vr_et_s == 30.0f) && (t > 0.400000006f))
	{
		float snap = qbi::cvar_hget (G->cvarh_vr_embed_probe_gibsnap);
		float drawnOff = qbi::cvar_hget (G->cvarh_vr_embed_probe_gib);
		// VR_Test_Print(sprintf("%s: as it took hold the drawn hand snapped %.1f cm onto the gib's surface; drawn there since, %.2f cm off at most\n", vr_test_tag, snap,
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("%s: as it took hold the drawn hand snapped %.1f cm onto the gib's surface; drawn there since, %.2f cm off at most\n"),
		                 G->vr_test_tag,
		                 snap,
		                 drawnOff)
		        .bits ())));
		// VR_Test_Check(snap >= 0 && snap < 6 && drawnOff >= 0 && drawnOff < 0.25, sprintf("the drawn hand snaps onto the gib's surface (%.1f cm, under 6; 9.3 onto the ba
		t7 = (snap >= 0.0f) && (snap < 6.0f) && (drawnOff >= 0.0f) && (drawnOff < 0.25f);
		bi::sprintf (QS ("the drawn hand snaps onto the gib's surface (%.1f cm, under 6; 9.3 onto the ball before) and stays there (%.2f cm off)"),
		             snap,
		             drawnOff);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		G->vr_eq_hold = E (g_)->vr_skewer_gripl;
		G->vr_eq_turn = E (g_)->vr_skewer_gript;
		qc::VR_Skewer_Line (Ent (g_));
		// (from where the hand is: no jump, which reads as a tug)
		G->vr_ets_hb = 0.0f - qdot (((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                             (E (G->self)->offhandpos * float (h == qk::cVR_OffHand))) -
		                                G->vr_skewer_tip,
		                            G->vr_skewer_way);
		G->vr_ets_ho = 0.0f - G->vr_eq_off;
		propbladePull.from = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                     (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
		propbladePull.way = G->vr_skewer_way;
		propbladePull.back = G->vr_ets_hb;
		qc::VR_ET_To (31.0f);
		return;
	}
	if (G->vr_et_s == 31.0f)
	{
		if (E (g_)->carry_player.ofs () == p)
		{
			qc::VR_ET_To (32.0f);
			return;
		}
		if ((t > 4.0f) || (E (g_)->vr_skewer_p.ofs () != p))
		{
			// VR_Test_Check(FALSE, sprintf("pulled along the blade past its tip, the hand has it (on the blade %g, gripped %g, carried %g)", g.vr_skewer_p == p, g.vr_skewer_g
			bi::sprintf (QS ("pulled along the blade past its tip, the hand has it (on the blade %g, gripped %g, carried %g)"),
			             float (E (g_)->vr_skewer_p.ofs () == p),
			             E (g_)->vr_skewer_grip,
			             float (E (g_)->carry_player.ofs () == p));
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			bi::localcmd (QS ("-graboff\n"));
			qc::VR_ET_To (40.0f);
			return;
		}
		// (was VR_ETS_OffHandStep(g, -(VR_Skewer_Radius(g) + 12), vr_ets_ho); now on the blade's line as the pull began, propbladePull: VR_ETS_OffHandStep's half a unit a frame along it)
		t8 = qc::VR_Skewer_Radius (Ent (g_)) + 12.0f;
		G->vr_ets_hb = G->vr_ets_hb + qbi::max_ (-0.5f, qbi::min_ (0.5f, (0.0f - t8) - G->vr_ets_hb));
		G->vr_et_at = propbladePull.from - propbladePull.way * (G->vr_ets_hb - propbladePull.back);
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n"), G->vr_et_at));
		return;
	}
	// (a frame or two in the hand: before a gib that has lain about this long fades)
	if ((G->vr_et_s == 32.0f) && (t > 0.0299999993f))
	{
		glm::vec3 v28 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
		glm::vec3 now = bi::skewerhold (Ent (g_),
		                                v28,
		                                (E (p)->handrot * float (h != qk::cVR_OffHand)) +
		                                    (E (p)->offhandrot * float (h == qk::cVR_OffHand)),
		                                0.0f);
		bi::makevectors (bi::skewerhold (Ent (g_),
		                                 glm::vec3 (0.0f, 0.0f, 0.0f),
		                                 (E (p)->handrot * float (h != qk::cVR_OffHand)) +
		                                     (E (p)->offhandrot * float (h == qk::cVR_OffHand)),
		                                 1.0f));
		glm::vec3 f1 = G->v_forward;
		glm::vec3 u1 = G->v_up;
		bi::makevectors (G->vr_eq_turn);
		// (the chord: degrees, near enough when small)
		float turned = qbi::max_ (qbi::vlen (f1 - G->v_forward), qbi::vlen (u1 - G->v_up)) * 57.2999992f;
		bi::makevectors (
		    (E (p)->handrot * float (h != qk::cVR_OffHand)) + (E (p)->offhandrot * float (h == qk::cVR_OffHand)));
		glm::vec3 v40 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
		                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
		float gap = qbi::vlen (
		    bi::carryfit (Ent (g_), v40, h == qk::cVR_MainHand ? G->v_right * -1.0f : G->v_right, G->v_forward, G->v_up));
		float t13 = qbi::vlen (now - G->vr_eq_hold);
		float off = t13 * (100.0f / qc::VRMetersToUnits ());
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("%s: off the blade, in the hand: the hand %.2f cm from its hold on the gib's surface on the blade, the fit asks %.2f units more, its turn on the gib %.1f degrees from the hold's\n"),
		                 G->vr_test_tag,
		                 off,
		                 gap,
		                 turned)
		        .bits ())));
		// VR_Test_Check(off < 0.5 && gap < 0.3 && turned < 2, sprintf("pulled off the blade, the hand stays on the gib's surface where it held it (%.2f cm off, under 0.5;
		t13 = (off < 0.5f) && (gap < 0.300000012f) && (turned < 2.0f);
		bi::sprintf (QS ("pulled off the blade, the hand stays on the gib's surface where it held it (%.2f cm off, under 0.5; the fit %.2f units; turned %.1f degrees)"),
		             off,
		             gap,
		             turned);
		qc::VR_Test_Check (t13, Str (QI (F (OFS_RETURN))));
		bi::localcmd (QS ("-graboff\n"));
		qc::VR_ET_To (40.0f);
		return;
	}
	if ((G->vr_et_s == 40.0f) && (t > 0.100000001f))
	{
		bi::cvar_set (QS ("vr_embed_probe"), QS (""));
		if (G->vr_ets_g[0] != G->world.ofs ())
		{
			if (E (G->vr_ets_g[0])->vr_skewer_p != G->world)
			{
				qc::VR_Skewer_Off (Ent (G->vr_ets_g[0]));
			}
			bi::remove (Ent (G->vr_ets_g[0]));
			G->vr_ets_g[0] = G->world.ofs ();
		}
		qc::VR_EP_Next (game::self ());
	}
}

// vr_embed_prop_test.qc:318
void VR_EQ_Step ()
{
	QCPP_FN (VR_EQ_Step);
	if (G->vr_et_case == 0.0f)
	{
		qc::VR_EQ_Gib ();
		return;
	}
	if (G->vr_et_case == 1.0f)
	{
		qc::VR_EQ_Crate ();
		return;
	}
	bi::localcmd (QS ("vr_mock_hand_to_absolute 0\n"));
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
