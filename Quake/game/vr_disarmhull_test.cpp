// vr_disarmhull_test.cpp -- the game code of QuakeC's vr_disarmhull_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "gview/vr_disarmhull_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_disarmhull.hpp"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;

// A grab uses the first qualifying sphere, the debug readout the nearest one.
// Compare both to full point queries, including an exact touch on the rounded hull.
bool CheckFistGaps ()
{
	namespace dh = qvr::disarmhull;
	const glm::vec3 points[] = {{-3, -2, -1}, {6, -2, -1}, {-3, 5, -1}, {-3, -2, 4}};
	dh::Hull hull;
	dh::make (points, 4, hull);
	if (!hull.ok)
		return false;
	const dh::Placed placed {&hull, glm::mat3 {{0, 1, 0}, {-1, 0, 0}, {0, 0, 1}}, {128, -128, 16}};
	za::Vector<glm::vec4> fist;
	for (float slack : {0.f, 0.375f})
	{
		hull.slack = slack;
		for (int i = -48; i <= 48; ++i)
		{
			fist.clear ();
			for (int j = 0; j < 5; ++j)
			{
				const glm::vec3 at {0.25f * i, 0.5f * j - 1.f, 0.25f * (j - 3)};
				fist.pushBack (glm::vec4 {placed.origin + placed.axes * at, 0.25f * (j + 1)});
			}
			float best = 1e30f;
			for (const glm::vec4& s : fist)
			{
				const glm::vec3 at {s};
				const float d = dh::gap (placed, at, at, 0.f) - s.w;
				if (d < best)
					best = d;
			}
			if (dh::spheresGap (placed, fist, -1e30f) != best)
				return false;
			for (float limit : {best, best - 0.001f, 0.f, 2.f})
			{
				const float hit = dh::spheresGap (placed, fist, limit, true);
				if ((hit <= limit) != (best <= limit) || (hit <= limit && hit != dh::spheresGap (placed, fist, limit)))
					return false;
			}
		}
	}
	return true;
}
} // namespace

namespace qc
{

// vr_disarmhull_test.qc:39
float VR_DHT_Wid (float w)
{
	const FnFrame frame (fnum::VR_DHT_Wid);
	if (w == 0.0f)
	{
		return WID_AXE;
	}
	if (w == 1.0f)
	{
		return WID_SWORD;
	}
	if (w == 2.0f)
	{
		return WID_MJOLNIR;
	}
	if (w == 3.0f)
	{
		return WID_CHAINSAW;
	}
	if (w == 4.0f)
	{
		return WID_SHOTGUN;
	}
	if (w == 5.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	return WID_NAILPISTOL;
}

// vr_disarmhull_test.qc:50
Str VR_DHT_WName (float w)
{
	QCPP_FN (VR_DHT_WName);
	if (w == 0.0f)
	{
		return QS ("axe");
	}
	if (w == 1.0f)
	{
		return QS ("sword");
	}
	if (w == 2.0f)
	{
		return QS ("mjolnir");
	}
	if (w == 3.0f)
	{
		return QS ("chainsaw");
	}
	if (w == 4.0f)
	{
		return QS ("shotgun");
	}
	if (w == 5.0f)
	{
		return QS ("rocket launcher");
	}
	return QS ("nail pistol");
}

// vr_disarmhull_test.qc:63
float VR_DHT_Shot (Ent g_, Ent p, glm::vec3 a, glm::vec3 b)
{
	QCPP_FN (VR_DHT_Shot);
	G->vr_ags_mp = G->world;
	G->vr_ags_ms = 2.0f;
	// (the hulls themselves: no grow, no near misses)
	G->vr_ags_exact = 1.0f;
	qc::VR_AGS_MeetOne (g_, p, a, b);
	G->vr_ags_exact = 0.0f;
	return G->vr_ags_mp == p;
}

// vr_disarmhull_test.qc:75
float VR_DHT_Blow (Ent g_, Ent p, glm::vec3 at)
{
	QCPP_FN (VR_DHT_Blow);
	int pl = G->vr_agt_player.ofs ();
	qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	G->hit_blast = 0.0f;
	qc::VR_Hit_SetZone (g_, 0.0f, at);
	qc::VR_AG_Hit (g_, Ent (pl), Ent (pl), 1000.0f);
	qc::VR_Hit_End ();
	return ((E (g_)->vr_ag_prop == p) || (E (g_)->vr_ag_prop2 == p)) && (p != G->world);
}

// vr_disarmhull_test.qc:87
float VR_DHT_Gap (Ent p, glm::vec3 c, glm::vec3 u, glm::vec3 w, float s)
{
	QCPP_ENTERF (21277);
	glm::vec3 v0 = (c + (u * s)) - (w * 30.0f);
	glm::vec3 v = bi::disarmhull (p, 0.0f, v0, (c + (u * s)) + (w * 30.0f), 0.0f);
	QSETV (OFS_RETURN, v);
	QCPP_LEAVE ();
	return F (OFS_RETURN);
}

// vr_disarmhull_test.qc:94
void VR_DHT_Measure (Ent g_, Ent p, float side, Str wn)
{
	QCPP_FN (VR_DHT_Measure);
	glm::vec3 m = bi::disarmhull (p, 10.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	bi::sprintf (QS ("%s: its weapon's hull holds its drawn vertices (most %.3f out), its box %.3f of theirs, slack %.2f"),
	             wn,
	             m.x,
	             m.y,
	             m.z);
	float t0 = (m.z >= 0.0f) && (m.x <= 0.0500000007f) && (m.y >= 0.970000029f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (m.y <= 1.02999997f)));
	glm::vec3 mh = bi::disarmhull (g_, 11.0f + side, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	bi::sprintf (QS ("%s: its hand's hulls hold its drawn hand (%g vertices) and forearm (%g), most %.3f out"),
	             wn,
	             mh.y,
	             mh.z,
	             mh.x);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((mh.y > 0.0f) && (mh.z > 0.0f) && (mh.x <= 0.0500000007f)));
	glm::vec3 up = bi::disarmhull (g_, 17.0f + side, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	bi::sprintf (QS ("%s: its hand's hulls hold none of its upper arm (%g of its top's vertices in them; the old hull's region had %g of %g off the hand and forearm)"),
	             wn,
	             up.x,
	             up.y,
	             up.z);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (up.x == 0.0f));
	glm::vec3 ax = bi::disarmhull (p, 13.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	glm::vec3 ext = bi::disarmhull (p, 14.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	qc::VR_AG_WeaponLine (p);
	glm::vec3 ld = G->vr_ag_wb - G->vr_ag_wa;
	// (degrees: sin, near enough under 10)
	float ang = qbi::vlen (qc::VR_Cross (qbi::normalize (ld), ax)) * 57.2957993f;
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (QS ("%s: the hull %.1f long, %.1f off its axis; the line %.1f long, %.1f round"),
	                 wn,
	                 ext.x,
	                 ext.y,
	                 qbi::vlen (ld),
	                 G->vr_ag_wr)
	        .bits ())));
	glm::vec3 ga = bi::disarmhull (p, 0.0f, G->vr_ag_wa, G->vr_ag_wa, 0.0f);
	glm::vec3 gb = bi::disarmhull (p, 0.0f, G->vr_ag_wb, G->vr_ag_wb, 0.0f);
	glm::vec3 gl = bi::disarmhull (p, 0.0f, G->vr_ag_wa, G->vr_ag_wb, 0.0f);
	F (OFS_RETURN) = qbi::vlen (ld);
	bi::sprintf (QS ("%s: its line %.1f degrees off the hull's longest span, %.1f long against %.1f, through it (%.2f), its ends %.2f and %.2f off it"),
	             wn,
	             ang,
	             F (OFS_RETURN),
	             ext.x,
	             gl.x,
	             ga.x,
	             gb.x);
	t0 = F (OFS_RETURN);
	float t1 = (qbi::vlen (ld) >= (0.850000024f * ext.x)) && (qbi::vlen (ld) <= (1.01999998f * ext.x)) &&
	           (gl.x <= 0.0f) && (ga.x <= 3.0f);
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && (gb.x <= 3.0f)));
	glm::vec3 c = ((G->vr_ag_wa + G->vr_ag_wb) * 0.5f) + (ax * (ext.x * 0.25f));
	glm::vec3 to = (E (G->vr_agt_player)->origin + E (G->vr_agt_player)->view_ofs) - c;
	glm::vec3 u = qbi::normalize (to - (ax * qdot (to, ax)));
	glm::vec3 w = qbi::normalize (qc::VR_Cross (ax, u));
	float s = 20.0f;
	float g2 = qc::VR_DHT_Gap (p, c, w, u, s);
	float k = 0.0f;
	while (frame.turn () && (k < 4.0f))
	{
		s = s - (g2 - 2.0f);
		g2 = qc::VR_DHT_Gap (p, c, w, u, s);
		k = k + 1.0f;
	}
	float through = qc::VR_DHT_Shot (g_, p, c - (u * 30.0f), c + (u * 30.0f));
	float part = G->vr_ags_mpart;
	glm::vec3 gc = bi::disarmhull (p, 0.0f, c - (u * 30.0f), c + (u * 30.0f), 0.0f);
	t0 = bi::sprintf (QS ("%s: a shot across its far half meets its hull (gap %.2f) and counts (part %g: 2 its hand first)"),
	                  wn,
	                  gc.x,
	                  part)
	         .bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float (through && (gc.x <= 0.0f)));
	float off = qc::VR_DHT_Shot (g_, p, (c + (w * s)) - (u * 30.0f), (c + (w * s)) + (u * 30.0f));
	bi::sprintf (QS ("%s: a shot %.2f units off its hull does not count (part %g)"),
	             wn,
	             g2,
	             off != 0.0f ? G->vr_ags_mpart : 0.0f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((!off) && (g2 >= 1.79999995f) && (g2 <= 2.20000005f)));
	glm::vec3 f = bi::weapondrawnpose (g_, side, 41.0f);
	through = qc::VR_DHT_Shot (g_, p, f + glm::vec3 (0.0f, 0.0f, 30.0f), f - glm::vec3 (0.0f, 0.0f, 30.0f));
	float ternary_77556 = through != 0.0f ? G->vr_ags_mpart : 0.0f;
	qc::VR_AGT_Check (Str (QI (bi::sprintf (Str (PR_SetEngineString ("%s: a shot down through its drawn hand counts (part %g)")),
	                                        wn,
	                                        ternary_77556)
	                               .bits ())),
	                  through);
	glm::vec3 side_77557 = qbi::normalize (qc::VR_Cross (qbi::normalize (to), glm::vec3 (0.0f, 0.0f, 1.0f)));
	float gk = qc::VR_AG_BlowGap (g_, p, f);
	glm::vec3 at = f;
	// (agrunt3fix: up to 16 steps, until within 0.05 of 3 units: the gap is not linear in the step on every hull, and
	// four steps left the enforcer's rocket launcher at 2.43 after the 2026-11-30 pose keys, 1.65 with the old grips)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 16.0f) || qbi::fabs (gk - 3.0f) < 0.05f)
			break;
		at = at + (side_77557 * (3.0f - gk));
		gk = qc::VR_AG_BlowGap (g_, p, at);
		k = k + 1.0f;
	}
	// (held still: no blow disarms, VR_AG_Still)
	bi::cvar_set (QS ("vr_agrunt_freeze"), QS ("0"));
	float kept = qc::VR_DHT_Blow (g_, p, at);
	t0 = bi::sprintf (QS ("%s: a blow %.2f units off its hand and weapon keeps it"), wn, gk).bits ();
	qc::VR_AGT_Check (Str (QI (t0)), float (kept && (gk >= 2.5f)));
	if (kept != 0.0f)
	{
		float gf = qc::VR_AG_BlowGap (g_, p, f);
		float dis = !qc::VR_DHT_Blow (g_, p, f);
		F (OFS_RETURN) = qbi::vlen (G->vr_hr_at - f);
		qc::VR_AGT_Check (Str (QI (bi::sprintf (Str (PR_SetEngineString (
		                                            "%s: a blow on its drawn hand (gap %.2f; struck at %v, %.1f off) disarms it")),
		                                        wn,
		                                        gf,
		                                        G->vr_hr_at,
		                                        F (OFS_RETURN))
		                               .bits ())),
		                  dis);
	}
}

// vr_disarmhull_test.qc:173
void VR_DHT_Frame ()
{
	QCPP_FN (VR_DHT_Frame);
	float t0;
	int ternary_77510, t6;
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float t = G->time - G->vr_dht_t0;
	QSETF (pl, fld::flags, 744865, (float)((int)(float)((int)E (pl)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET));
	if (G->vr_agt_step == 0.0f)
	{
		qc::VR_AGT_Check (QS ("disarmhull fist bounds match full queries"), float (CheckFistGaps ()));
		G->vr_dht_kind = qvr::vr_agrunt_test_kind.value;
		G->vr_dht_disarm = qvr::vr_agrunt_disarm.value;
		bi::cvar_set (QS ("vr_agrunt_disarm"), QS ("1"));
		G->vr_dht_k = 0.0f;
		G->vr_dht_w = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	float dual = G->vr_dht_k >= qk::VR_AM_COUNT;
	if (G->vr_agt_step == 1.0f)
	{
		bi::cvar_set (QS ("vr_agrunt_test_kind"), Str (QI (bi::ftos (dual != 0.0f ? 0.0f : G->vr_dht_k).bits ())));
		bi::cvar_set (QS ("vr_agrunt_freeze"), QS ("1"));
		// vr_agk_test_hold = VR_AGK_AIM + 1;
		G->vr_agk_test_hold = 2.0f;
		G->vr_agt_weapon2 = dual != 0.0f ? WID_NAILPISTOL : 0.0f;
		float ternary_77505 = dual != 0.0f ? WID_NAILPISTOL : qc::VR_DHT_Wid (G->vr_dht_w);
		int t90 = qc::VR_AGT_Spawn (ternary_77505, 60.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		G->vr_agt_weapon2 = 0.0f;
		G->vr_dht_still = 0.0f;
		G->vr_dht_last = glm::vec3 (0.0f, 0.0f, 0.0f);
		G->vr_dht_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		int p = dual && (G->vr_dht_w == 1.0f) ? E (g_)->vr_ag_prop2.ofs () : E (g_)->vr_ag_prop.ofs ();
		if (dual != 0.0f)
		{
			t0 = bi::sprintf (QS ("disarmhull Grunt dual nail pistols, the %s one"),
			                  G->vr_dht_w != 0.0f ? QS ("left").id () : QS ("right").id ())
			         .bits ();
			ternary_77510 = QI (t0);
		}
		else
		{
			int t91 = qc::VR_SPT_Name (G->vr_dht_k).id ();
			t0 = QF (t91);
			I (OFS_RETURN) = qc::VR_DHT_WName (G->vr_dht_w).id ();
			ternary_77510 = bi::sprintf (QS ("disarmhull %s %s"), t0, F (OFS_RETURN)).id ();
		}
		int wn = ternary_77510;
		glm::vec3 o = p ? bi::weapondrawnpose (Ent (p), 0.0f, 30.0f) : glm::vec3 (0.0f, 0.0f, 0.0f);
		t0 = qvne (o, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			t6 = QI (qbi::vlen (o - G->vr_dht_last) < 0.0500000007f);
		}
		G->vr_dht_still = t0 && QF (t6) ? G->vr_dht_still + 1.0f : 0.0f;
		G->vr_dht_last = o;
		if (G->vr_dht_still < 10.0f)
		{
			if (t > 10.0f)
			{
				F (OFS_PARM0) = bi::sprintf (QS ("%s: timed out (its weapon never drawn and still)"), wn).bits ();
				F (OFS_PARM1) = 0.0f;
				QCPP_CALL (744988, 2, game::entry<qc::VR_AGT_Check>);
				G->vr_agt_step = 3.0f;
			}
			return;
		}
		if (dual != 0.0f)
		{
			bi::sprintf (QS ("%s: held in its %s hand (left %g)"),
			             wn,
			             G->vr_dht_w != 0.0f ? QS ("left").id () : QS ("right").id (),
			             E (p)->vr_ag_left);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (p)->vr_ag_left == G->vr_dht_w));
		}
		qc::VR_DHT_Measure (Ent (g_), Ent (p), E (p)->vr_ag_left, Str (wn));
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		bi::cvar_set (QS ("vr_agrunt_freeze"), QS ("0"));
		G->vr_agk_test_hold = 0.0f;
		qc::VR_AGT_Remove (Ent (g_));
		// (agrunt3fix: the weapons this case's blows disarmed go too: still flying, one knocked the next case's dual
		// grunt's right nail pistol out of its hand (its left one then its vr_ag_prop: "held in its right hand (left 1)"))
		for (Ent w = bi::find (G->world, fld::classname, QS ("thrown_weapon")); w;)
		{
			const Ent next = bi::find (w, fld::classname, QS ("thrown_weapon"));
			w.set (&qfields::weaponinst, G->world);
			bi::remove (w);
			w = next;
		}
		G->vr_agt_grunt = G->world;
		G->vr_dht_w = G->vr_dht_w + 1.0f;
		if (G->vr_dht_w >= (dual != 0.0f ? 2.0f : qk::VR_DHT_WEAPONS))
		{
			G->vr_dht_w = 0.0f;
			G->vr_dht_k = G->vr_dht_k + 1.0f;
		}
		G->vr_agt_step = G->vr_dht_k <= qk::VR_AM_COUNT ? 1.0f : 5.0f;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		G->vr_dht_debug = qvr::vr_debug_disarm.value;
		bi::cvar_set (QS ("vr_debug_disarm"), QS ("1"));
		int t92 = qc::VR_AGT_Spawn (WID_SHOTGUN, 200.0f).ofs ();
		g_ = t92;
		G->vr_agt_grunt = Ent (t92);
		G->vr_dht_gsum = 0.0f;
		G->vr_dht_srv = 0.0f;
		G->vr_dht_gmax = 0.0f;
		G->vr_dht_bad = 0.0f;
		G->vr_dht_n = 0.0f;
		G->vr_dht_t0 = G->time;
		G->vr_agt_step = 6.0f;
		return;
	}
	if (G->vr_agt_step == 6.0f)
	{
		int hp = E (g_)->vr_ag_prop.ofs ();
		glm::vec3 r = hp ? bi::disarmhull (Ent (g_),
		                                   23.0f + E (hp)->vr_ag_left,
		                                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                                   glm::vec3 (0.0f, 0.0f, 0.0f),
		                                   0.0f)
		                 : glm::vec3 (0.0f, 0.0f, -1.0f);
		if ((r.z < 0.0f) || (r.z > 2.0f))
		{
			if (t > 10.0f)
			{
				qc::VR_AGT_Check (QS ("disarmhull hunt: timed out (no hand hull drawn)"), 0.0f);
				G->vr_agt_step = 7.0f;
			}
			return;
		}
		qc::VR_AG_DrawnFrame (Ent (hp));
		glm::vec3 gr = bi::disarmhull (Ent (g_), 23.0f + E (hp)->vr_ag_left, G->vr_ag_df_o, G->vr_ag_df_o, 0.0f);
		G->vr_dht_n = G->vr_dht_n + 1.0f;
		G->vr_dht_bad = G->vr_dht_bad + (gr.y != 11.0f);
		G->vr_dht_gmax = qbi::max_ (G->vr_dht_gmax, gr.x);
		G->vr_dht_gsum = G->vr_dht_gsum + qbi::max_ (0.0f, gr.x);
		if (G->vr_dht_n < 72.0f)
		{
			return;
		}
		glm::vec3 sq = bi::disarmhull (Ent (g_),
		                               15.0f + E (hp)->vr_ag_left,
		                               glm::vec3 (0.0f, 0.0f, 0.0f),
		                               glm::vec3 (0.0f, 0.0f, 0.0f),
		                               0.0f);
		G->vr_dht_srv = sq.x != 1.0f;
		glm::vec3 gs = bi::disarmhull (Ent (g_), 1.0f + E (hp)->vr_ag_left, G->vr_ag_df_o, G->vr_ag_df_o, 0.0f);
		bi::sprintf (QS ("disarmhull hunt: the drawn hand hull from the drawn rig while drawn every frame (%g of %g frames not: source+10 last %g), the server's query from the rig too (source %g)"),
		             G->vr_dht_bad,
		             G->vr_dht_n,
		             gr.y,
		             sq.x);
		float t7 = G->vr_dht_srv == 0.0f;
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_dht_bad == 0.0f) && t7));
		t0 = G->vr_dht_gsum / G->vr_dht_n;
		F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (G->vr_agt_player)->origin);
		bi::sprintf (QS ("disarmhull hunt: the drawn grip on the drawn hand hull (most %.2f units off, mean %.2f over %g frames; the server's hull now %.2f; %.0f from you)"),
		             G->vr_dht_gmax,
		             t0,
		             G->vr_dht_n,
		             gs.x,
		             F (OFS_RETURN));
		t0 = G->vr_dht_gmax <= 3.5f;
		t6 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t7 = (G->vr_dht_gsum / G->vr_dht_n) <= 2.5f;
		}
		qc::VR_AGT_Check (Str (t6), float (t0 && t7));
		G->vr_agt_step = 7.0f;
		return;
	}
	if (G->vr_agt_step == 7.0f)
	{
		bi::cvar_set (QS ("vr_debug_disarm"), Str (QI (bi::ftos (G->vr_dht_debug).bits ())));
		qc::VR_AGT_Remove (Ent (g_));
		G->vr_agt_grunt = G->world;
		G->vr_agt_step = 4.0f;
		return;
	}
	bi::cvar_set (QS ("vr_agrunt_test_kind"), Str (QI (bi::ftos (G->vr_dht_kind).bits ())));
	bi::cvar_set (QS ("vr_agrunt_disarm"), Str (QI (bi::ftos (G->vr_dht_disarm).bits ())));
	// pl.flags = pl.flags - (pl.flags & (FL_GODMODE | FL_NOTARGET));
	Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)192.0f));
	G->vr_agt_step = 0.0f;
	bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
