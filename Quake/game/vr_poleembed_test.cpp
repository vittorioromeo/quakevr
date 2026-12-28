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
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_poleembed_test.qc:34
void VR_PE_Finish ()
{
	QCPP_FN (VR_PE_Finish);
	bi::localcmd (QS ("-offhandattack\n"));
	bi::cvar_set (QS ("vr_knockdown"), Str (QI (bi::ftos (G->vr_pe_saved_kd).bits ())));
	bi::cvar_set (QS ("vr_hit_stagger"), Str (QI (bi::ftos (G->vr_pe_saved_stag).bits ())));
	bi::cvar_set (QS ("vr_melee_push"), Str (QI (bi::ftos (G->vr_pe_saved_push).bits ())));
	bi::localcmd (QS ("tune_reset vr_embed_ragdoll_smooth_time\n"));
	bi::cvar_set (QS ("vr_embed_probe"), QS (""));
	qc::VR_Test_Verdict ();
	G->vr_et_on = 0.0f;
}

// vr_poleembed_test.qc:46
void VR_PE_Begin (float xTest)
{
	QCPP_FN (VR_PE_Begin);
	int ternary;
	if (xTest == 71.0f)
	{
		ternary = QS ("poleembed").id ();
	}
	else
	{
		ternary = QS ("poleembedjit").id ();
	}
	qc::VR_Test_BeginFlags (Str (ternary), qk::VR_TEST_LOUD);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	G->vr_pe_saved_smooth = qbi::cvar_hget (G->cvarh_vr_embed_ragdoll_smooth_time);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	// (the blow's push would carry the body off the blade)
	bi::cvar_set (QS ("vr_melee_push"), QS ("0"));
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	G->vr_et_on = xTest;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_poleembed_test.qc:62
void VR_PE_Next (Ent self)
{
	QCPP_FN (VR_PE_Next);
	bi::localcmd (QS ("-offhandattack\n"));
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	qc::VR_EH_NextCase (self);
}

// vr_poleembed_test.qc:70
void VR_PE_PoleCheck (Str xState)
{
	QCPP_FN (VR_PE_PoleCheck);
	float d = qbi::cvar_hget (G->cvarh_vr_embed_probe_pdist);
	float r = qbi::cvar_hget (G->cvarh_vr_embed_probe_pturn);
	float n = qbi::cvar_hget (G->cvarh_vr_embed_probe_pon);
	float f = qbi::cvar_hget (G->cvarh_vr_embed_probe_pmet);
	float t0 = (n >= qk::VR_PE_FRAMES) && (d >= 0.0f) && (d <= qk::VR_PE_DIST) && (r >= 0.0f) &&
	           (r <= qk::VR_PE_TURN) && (f >= qk::VR_PE_FINGERS);
	bi::sprintf (QS ("%s, %s: the other hand round the drawn shaft (%.2f cm off its line, %.1f degrees off its way, %g of 4 fingers on it, %g frames)"),
	             G->vr_pe_name,
	             xState,
	             d,
	             r,
	             f,
	             n);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if (qbi::cvar_hget (G->cvarh_vr_embed_probe_shots) != 0.0f)
	{
		// (flatgrip3: vr_embed_probe_shots 1 for a picture of each state, the probe's last frame)
		bi::localcmd (QS ("screenshot\n"));
	}
}

// vr_poleembed_test.qc:86
void VR_PE_HoldStill ()
{
	QCPP_FN (VR_PE_HoldStill);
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
	QCPP_FN (VR_PE_Grunt);
	int p = G->self.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	G->vr_et_m = qc::VR_ET_Grunt (xAhead);
	bi::setorigin (G->vr_et_m, (E (p)->origin + (G->v_forward * xAhead)) - glm::vec3 (0.0f, 0.0f, 1.0f));
}

// vr_poleembed_test.qc:105
void VR_PE_PoleFrame ()
{
	QCPP_FN (VR_PE_PoleFrame);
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
		bi::sprintf (QS ("timed out: case %s state %g"), G->vr_pe_name, G->vr_et_s);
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
		G->vr_pe_name = game::Str (G->vr_et_case == 0.0f ? QS ("spear").id () : QS ("Crystal Lance").id ());
		if (G->vr_et_case == 0.0f)
		{
			float t90 = qc::VR_ADMelee_Flags (WID_SWORD);
			qc::VR_EH_Give (game::self (), qk::VR_SWORDKIND_SPEAR, t90);
		}
		else
		{
			qc::VRSetHandEmpty (Ent (p), h);
			// (the Lance in the main hand, as Dwell's own draw sets it up)
			bi::localcmd (QS ("vr_ad_test 207\n"));
		}
		G->vr_et_m = G->world;
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.800000012f))
	{
		float t0 = qc::VR_PoleHeld (game::self (), h);
		bi::sprintf (QS ("%s held in the main hand (a pole weapon; holds %g)"),
		             G->vr_pe_name,
		             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (QS ("held upright"));
		// (no other ammo: its grip flips)
		bi::localcmd (QS ("impulse 43\n"));
		qc::VR_ET_To (3.0f);
		return;
	}
	if ((G->vr_et_s == 3.0f) && (t > 0.400000006f))
	{
		t8 = (float)((int)((E (p)->weaponflags * (h != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (h == qk::cVR_OffHand))) &
		             (int)qk::QVR_WPNFLAG_REVGRIP);
		bi::sprintf (QS ("%s: impulse 43 flips its grip"), G->vr_pe_name);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (QS ("the flipped grip"));
		bi::localcmd (QS ("impulse 43\n"));
		qc::VR_ET_To (5.0f);
		return;
	}
	if ((G->vr_et_s == 5.0f) && (t > 0.400000006f))
	{
		// (the right mouse button held: the parry guard)
		bi::localcmd (QS ("+offhandattack\n"));
		qc::VR_ET_To (6.0f);
		return;
	}
	if ((G->vr_et_s == 6.0f) && (t > 0.5f))
	{
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_ET_To (7.0f);
		return;
	}
	if ((G->vr_et_s == 7.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (QS ("the parry guard"));
		bi::localcmd (QS ("-offhandattack\n"));
		qc::VR_PE_Grunt (G->vr_et_case == 0.0f ? qk::VR_PE_SPEAR_AHEAD : 42.0f);
		qc::VR_ET_To (8.0f);
		return;
	}
	if ((G->vr_et_s == 8.0f) && (t > 0.600000024f))
	{
		bi::localcmd (QS ("vr_flat_punch v\n"));
		qc::VR_ET_To (9.0f);
		return;
	}
	if ((G->vr_et_s == 9.0f) && ((w != G->world.ofs ()) || (t > 0.899999976f)))
	{
		t8 = w != G->world.ofs ();
		bi::sprintf (QS ("%s: V's thrust sticks it in the grunt"), G->vr_pe_name);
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
		bi::sprintf (QS ("%s: stuck, both hands on it (hands %g)"),
		             G->vr_pe_name,
		             w != G->world.ofs () ? E (w)->vr_hold_hands : 0.0f);
		qc::VR_Test_Check (t8, Str (QI (F (OFS_RETURN))));
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((G->vr_et_s == 11.0f) && (t > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (QS ("stuck in a body"));
		qc::VR_PE_Next (game::self ());
	}
}

// vr_poleembed_test.qc:210
void VR_PE_JitterFrame ()
{
	QCPP_FN (VR_PE_JitterFrame);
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
		bi::sprintf (QS ("timed out: case %s state %g"), G->vr_pe_name, G->vr_et_s);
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
		G->vr_pe_name = game::Str (G->vr_et_case == 0.0f ? QS ("smoothed").id () : QS ("smoothing off").id ());
		bi::localcmd (Str (G->vr_et_case == 0.0f ? QS ("tune_reset vr_embed_ragdoll_smooth_time\n").id ()
		                                         : QS ("tune vr_embed_ragdoll_smooth_time 0\n").id ()));
		// (the hand's place on the sword held, kept before it goes in: embedGripProbe)
		bi::cvar_set (QS ("vr_embed_probe"), QS ("on"));
		qc::VR_EH_Give (game::self (), WID_SWORD, 0.0f);
		qc::VR_PE_Grunt (42.0f);
		qc::VR_ET_To (1.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.400000006f) && E (G->vr_et_m)->takedamage)
	{
		bi::localcmd (QS ("vr_flat_punch v\n"));
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && ((w != G->world.ofs ()) || (t > 0.899999976f)))
	{
		t0 = w != G->world.ofs ();
		bi::sprintf (QS ("%s: V's thrust sticks the sword in the grunt"), G->vr_pe_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_PE_Next (game::self ());
			return;
		}
		G->vr_et_m.set (&qfields::health, 1.0f);
		// (a ragdoll with the sword in, the hand on it)
		qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
		bi::localcmd (QS ("vr_embed_probe reset\n"));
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
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (QS ("%s: %g frames, jitter in the body %.3f, drawn %.3f, the most lag %.2f cm, the hand %.2f cm off the handle\n"),
		                 G->vr_test_tag,
		                 n,
		                 raw,
		                 drawn,
		                 lag,
		                 hoff)
		        .bits ())));
		t0 = n >= 20.0f;
		bi::sprintf (QS ("%s: the held blade measured in the ragdoll (%g frames, held %g)"),
		             G->vr_pe_name,
		             n,
		             float (w != G->world.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = raw > 0.0f;
		bi::sprintf (QS ("%s: the ragdoll moves it (jitter %.3f in the body)"), G->vr_pe_name, raw);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_et_case == 0.0f)
		{
			t0 = G->vr_pe_saved_smooth > 0.0f;
			bi::sprintf (QS ("vr_embed_ragdoll_smooth_time on by default (%g)"), G->vr_pe_saved_smooth);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = drawn <= (raw * qk::VR_PE_CALM);
			// drawn, raw, raw > 0 ? drawn / raw * 100 : 0, VR_PE_CALM * 100));
			bi::sprintf (QS ("%s: drawn with less jitter than in the body (%.3f of %.3f: %.0f%%, at most %.0f%%)"),
			             G->vr_pe_name,
			             drawn,
			             raw,
			             raw > 0.0f ? (drawn / raw) * 100.0f : 0.0f,
			             85.0f);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(lag >= 0 && lag <= most + 0.1, sprintf("%s: the drawn blade trails its wound by %.2f cm at most (vr_embed_ragdoll_smooth_max_pos %g)", vr_pe_name,
			t0 = lag >= 0.0f && lag <= (most + 0.100000001f);
			bi::sprintf (QS ("%s: the drawn blade trails its wound by %.2f cm at most (vr_embed_ragdoll_smooth_max_pos %g)"),
			             G->vr_pe_name,
			             lag,
			             most);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = qbi::fabs (drawn - raw) <= ((raw * 0.0199999996f) + 0.00100000005f);
			bi::sprintf (QS ("%s: drawn as in the body (jitter %.3f of %.3f)"), G->vr_pe_name, drawn, raw);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = (lag >= 0.0f) && (lag < 0.0500000007f);
			bi::sprintf (QS ("%s: no lag (%.2f cm)"), G->vr_pe_name, lag);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		t0 = (hoff >= 0.0f) && (hoff <= qk::VR_PE_HANDLE);
		bi::sprintf (QS ("%s: the hand on the handle as the blade is drawn (%.2f cm off it)"), G->vr_pe_name, hoff);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PE_Next (game::self ());
	}
}

// vr_poleembed_test.qc:313
void VR_VS_To (float xS)
{
	QCPP_FN (VR_VS_To);
	G->vr_vs_s = xS;
	G->vr_vs_t0 = G->time;
}

// vr_poleembed_test.qc:319
void VR_VS_Begin (float xAsk)
{
	QCPP_FN (VR_VS_Begin);
	float ternary, ternary_77501;
	qc::VR_Test_BeginFlags (QS ("vrspear"), qk::VR_TEST_LOUD);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	bi::cvar_set (QS ("vr_knockdown"), QS ("0"));
	bi::cvar_set (QS ("vr_hit_stagger"), QS ("0"));
	bi::cvar_set (QS ("vr_melee_push"), QS ("0"));
	bi::localcmd (QS ("vr_mock_hand_to_absolute 1\n"));
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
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
	QCPP_FN (VR_VS_Next);
	bi::localcmd (QS ("-grableft\nvr_mock_button off grip 0\nvr_mock_hand_glide 0\n"));
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	qc::VR_VS_To (0.0f);
	qc::VR_EH_NextCase (self);
}

// vr_poleembed_test.qc:345
void VR_VS_Frame ()
{
	QCPP_FN (VR_VS_Frame);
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
		bi::localcmd (QS ("vr_pole_grip_fixed 1\nvr_mock_hand_to_absolute 0\n"));
		qc::VR_PE_Finish ();
		return;
	}
	if (((G->vr_vs_s == 0.0f) && (t > qk::VR_ET_GIVEUP)) || ((G->vr_vs_s > 0.0f) && (u > qk::VR_ET_GIVEUP)))
	{
		bi::sprintf (QS ("timed out: case %g state %g/%g"), G->vr_et_case, G->vr_et_s, G->vr_vs_s);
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
			    G->vr_et_case == 0.0f ? QS ("Crystal Lance").id ()
			                          : (fixed != 0.0f ? QS ("spear").id () : QS ("spear, sliding").id ()));
			bi::localcmd (bi::sprintf (QS ("vr_pole_grip_fixed %g\nvr_embed_probe reset\n"), fixed));
			qc::VRSetHandEmpty (Ent (p), off);
			G->vr_eh_flags = G->vr_et_case == 0.0f ? 0.0f : qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
			G->vr_eh_givecmd = game::Str (G->vr_et_case == 0.0f ? QS ("vr_ad_test 207\n").id () : QS ("").id ());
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
			bi::sprintf (QS ("%s held in the main hand (a pole weapon; holds %g)"),
			             G->vr_pe_name,
			             E (p)->weapon + (E (p)->weapon2 * 0.0f));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to off held %g %g\n"), G->vr_vs_spot, G->vr_vs_cm));
		qc::VR_VS_To (2.0f);
		return;
	}
	if ((G->vr_vs_s == 2.0f) && (u > 0.100000001f))
	{
		// (again: from where it got to)
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to off held %g %g\n"), G->vr_vs_spot, G->vr_vs_cm));
		qc::VR_VS_To (3.0f);
		return;
	}
	if ((G->vr_vs_s == 3.0f) && (u > 0.100000001f))
	{
		bi::localcmd (QS ("+grableft\nvr_mock_button off grip 1\n"));
		if (G->vr_et_case > 0.0f)
		{
			// (the main hand's grip closed: it holds, it doesn't slide)
			bi::localcmd (QS ("vr_mock_fingers main 0 1\n"));
		}
		qc::VR_VS_To (4.0f);
		return;
	}
	if (G->vr_vs_s == 4.0f && bi::weaponanygrip (Ent (p), off) == 0.0f && (u > 0.600000024f) && (G->vr_vs_cm > -2.0f))
	{
		G->vr_vs_cm = G->vr_vs_cm - 1.0f;
		bi::localcmd (QS ("-grableft\nvr_mock_button off grip 0\n"));
		qc::VR_VS_To (1.0f);
		return;
	}
	if ((G->vr_vs_s == 4.0f) && (((bi::weaponanygrip (Ent (p), off) != 0.0f) && (u > 0.300000012f)) || (u > 1.5f)))
	{
		t0 = bi::weaponanygrip (Ent (p), off) != 0.0f;
		bi::sprintf (QS ("%s: the off hand %g of the way up, %g cm over the shaft, takes the pole"),
		             G->vr_pe_name,
		             G->vr_vs_spot,
		             G->vr_vs_cm);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (bi::weaponanygrip (Ent (p), off) == 0.0f)
		{
			qc::VR_VS_Next (game::self ());
			return;
		}
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_VS_To (5.0f);
		return;
	}
	if ((G->vr_vs_s == 5.0f) && (u > qk::VR_PE_MEASURE))
	{
		qc::VR_PE_PoleCheck (Str (QI (bi::sprintf (QS ("held (the hand put %g cm over the shaft)"), G->vr_vs_cm).bits ())));
		bi::localcmd (bi::sprintf (QS ("vr_embed_probe reset\nvr_mock_hand_to off held %g %g\n"),
		                           G->vr_vs_spot + qk::VR_VS_SLIDE,
		                           G->vr_vs_cm));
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
			bi::sprintf (QS ("%s: the hand moved along the pole, the drawn hand stays where it took hold (%.2f cm along it; holds %g)"),
			             G->vr_pe_name,
			             slid,
			             F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = slid >= qk::VR_VS_SLID && bi::weaponanygrip (Ent (p), off) != 0.0f;
			bi::sprintf (QS ("vr_pole_grip_fixed 0: the drawn hand slides along the pole with it (%.2f cm; holds %g)"),
			             slid,
			             bi::weaponanygrip (Ent (p), off));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// (back where it took hold)
		}
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to off held %g %g\n"), G->vr_vs_spot, G->vr_vs_cm));
		qc::VR_VS_To (7.0f);
		return;
	}
	if ((G->vr_vs_s == 7.0f) && (u > 0.400000006f))
	{
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_VS_To (8.0f);
		return;
	}
	if ((G->vr_vs_s == 8.0f) && (u > 0.200000003f))
	{
		G->vr_vs_along = qbi::cvar_hget (G->cvarh_vr_embed_probe_palong);
		// (its state 3: the main hand's stab glide)
		qc::VR_EH_Blow (G->vr_et_case == 0.0f ? WID_LIGHTNING : WID_SWORD, 6.0f, 0.0f, 0.0f, t);
		// (the off hand with it, as glided)
		bi::localcmd (bi::sprintf (QS ("vr_mock_hand_to off by %v\n"), G->vr_eh_end - G->vr_eh_start));
		qc::VR_VS_To (9.0f);
		return;
	}
	if ((G->vr_vs_s == 9.0f) && (w != G->world.ofs () || u > (G->vr_eh_for + 0.400000006f)))
	{
		t0 = w != G->world.ofs ();
		bi::sprintf (QS ("%s: the stab with both hands sticks it in the grunt"), G->vr_pe_name);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (w == G->world.ofs ())
		{
			qc::VR_VS_Next (game::self ());
			return;
		}
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_VS_To (10.0f);
		return;
	}
	if ((G->vr_vs_s == 10.0f) && (u > 0.100000001f))
	{
		t0 = E (w)->vr_hold_hands == 3.0f;
		bi::sprintf (QS ("%s: stuck, both hands on it (hands %g)"), G->vr_pe_name, E (w)->vr_hold_hands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (QS ("vr_embed_probe reset\n"));
		qc::VR_VS_To (11.0f);
		return;
	}
	if ((G->vr_vs_s == 11.0f) && (u > qk::VR_PE_MEASURE))
	{
		float at = qbi::cvar_hget (G->cvarh_vr_embed_probe_palong);
		// VR_Test_Check(w != world && w.vr_hold_hands == 3, sprintf("%s: the off hand still on it %.1f s on (hands %g)", vr_pe_name, VR_PE_MEASURE + 0.1, w != world ? w.v
		t0 = w != G->world.ofs () && E (w)->vr_hold_hands == 3.0f;
		bi::sprintf (QS ("%s: the off hand still on it %.1f s on (hands %g)"),
		             G->vr_pe_name,
		             0.600000024f,
		             w != G->world.ofs () ? E (w)->vr_hold_hands : 0.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_PE_PoleCheck (QS ("stuck in the grunt"));
		t0 = qbi::fabs (at - G->vr_vs_along) <= qk::VR_VS_KEEP &&
		     qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide) <= qk::VR_VS_STILL;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_embed_probe_pslide);
		bi::sprintf (QS ("%s: the off hand stays where it held the shaft (%.2f cm along it, held %.2f; it moved %.2f cm along it)"),
		             G->vr_pe_name,
		             at,
		             G->vr_vs_along,
		             F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_VS_Next (game::self ());
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
