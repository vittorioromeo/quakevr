// vr_armedgrunt_expose_test.cpp -- the game code of QuakeC's vr_armedgrunt_expose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_expose_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "cvar.h"
#include "../vr/cvars/vr_cvars_misc_g.hpp"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// vr_geomod_explosions as it was: off in this test, whose cover must stand for all of a case's shots. (The destructible
// world is on by default since 1f8c01f241: the first rocket opened the crate, and the grunt rightly aimed at the chest.)
float geomodKeptForTest = 0.0f;

// A case's shots, and its seconds at most (were 8 and 10: ~50 shots a pooled arm, whose share of hits moves by ~10% from
// seed to seed, as much as the door frame's check allows between the two aims: seed 1 40% against 60%, seed 2 56% and 56%).
constexpr float shotsPerCase = 32.0f;
constexpr float secsPerCase = 40.0f;

// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGX_Wid = 21280;
constexpr int VR_AGX_PartName = 21282;
constexpr int VR_AGX_Blocked = 21283;
constexpr int VR_AGX_Box = 21284;
constexpr int VR_AGX_InFlight = 21285;
constexpr int VR_AGX_End = 21286;
constexpr int VR_AGX_Frame = 21287;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm behind_a_wall {73937}; // "behind a wall"
constexpr game::StrImm belly {73939}; // "belly"
constexpr game::StrImm chest {73938}; // "chest"
constexpr game::StrImm crate {59927}; // "crate"
constexpr game::StrImm door_frame {73936}; // "door frame"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm expose_s_all_guns_hits_0f {73965}; // "expose: %s, all guns: hits %.0f%% of %g shots, before %.0..."
constexpr game::StrImm expose_s_s_s {73962}; // "expose: %s, %s, %s: "
constexpr game::StrImm expose_the_case_s_box_made {73958}; // "expose: the case's box made (timed out)"
constexpr game::StrImm expose_the_last_box_removed_timed {73954}; // "expose: the last box removed (timed out)"
constexpr game::StrImm expose_the_looks_traces_1f_a {73951}; // "expose: the looks' traces %.1f a second per armed grunt (..."
constexpr game::StrImm expose_yaw_1f_your_box_v {73953}; // "expose: yaw %.1f, your box %v..%v, eyes %.1f, headset %.1..."
constexpr game::StrImm floor {61084}; // "floor"
constexpr game::StrImm floorl {73946}; // "floorL"
constexpr game::StrImm floorr {73947}; // "floorR"
constexpr game::StrImm func_qvr_brush {73948}; // "func_qvr_brush"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm headl {73942}; // "headL"
constexpr game::StrImm headr {73943}; // "headR"
constexpr game::StrImm hipl {73944}; // "hipL"
constexpr game::StrImm hipr {73945}; // "hipR"
constexpr game::StrImm in_the_open {73934}; // "in the open"
constexpr game::StrImm legs {61226}; // "legs"
constexpr game::StrImm low_wall {73935}; // "low wall"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm new_ {61431}; // "new"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm old {61430}; // "old"
constexpr game::StrImm s_g {73961}; // " %s %g"
constexpr game::StrImm shots_g_hits_g_0f_held {73963}; // "shots %g, hits %g (%.0f%%), held %g, aimed at:%s"
constexpr game::StrImm shoulderl {73940}; // "shoulderL"
constexpr game::StrImm shoulderr {73941}; // "shoulderR"
constexpr game::StrImm vr_agrunt_aim_exposed {51225}; // "vr_agrunt_aim_exposed"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_brush_box_v_v_nl {73949}; // "vr_brush_box %v %v\n"
constexpr game::StrImm vr_brush_delete_all_nl {73950}; // "vr_brush_delete all\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_armedgrunt_expose_test.qc:45
float VR_AGX_Wid (float i)
{
	const FnFrame frame (fnum::VR_AGX_Wid);
	if (i == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 2.0f)
	{
		return WID_ENFRIFLE;
	}
	if (i == 3.0f)
	{
		return WID_REVOLVER;
	}
	return WID_ROCKET_LAUNCHER;
}

// vr_armedgrunt_expose_test.qc:54
Str VR_AGX_CaseName (float c)
{
	QCPP_ENTERF (21281);
	if (c == 0.0f)
	{
		return Str (QRET (qstr::in_the_open.id ()));
	}
	if (c == 1.0f)
	{
		return Str (QRET (qstr::low_wall.id ()));
	}
	if (c == 2.0f)
	{
		return Str (QRET (qstr::door_frame.id ()));
	}
	if (c == 3.0f)
	{
		return Str (QRET (qstr::crate.id ()));
	}
	return Str (QRET (qstr::behind_a_wall.id ()));
}

// vr_armedgrunt_expose_test.qc:63
Str VR_AGX_PartName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_PartName);
	if (i == 1.0f)
	{
		return qstr::chest;
	}
	if (i == 2.0f)
	{
		return qstr::head;
	}
	if (i == 3.0f)
	{
		return qstr::belly;
	}
	if (i == 4.0f)
	{
		return qstr::shoulderl;
	}
	if (i == 5.0f)
	{
		return qstr::shoulderr;
	}
	if (i == 6.0f)
	{
		return qstr::headl;
	}
	if (i == 7.0f)
	{
		return qstr::headr;
	}
	if (i == 8.0f)
	{
		return qstr::hipl;
	}
	if (i == 9.0f)
	{
		return qstr::hipr;
	}
	if (i == 10.0f)
	{
		return qstr::legs;
	}
	if (i == 11.0f)
	{
		return qstr::floor;
	}
	if (i == 12.0f)
	{
		return qstr::floorl;
	}
	if (i == 13.0f)
	{
		return qstr::floorr;
	}
	return qstr::none;
}

// vr_armedgrunt_expose_test.qc:84
float VR_AGX_Blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_Blocked);
	bi::traceline (G->vr_agx_boxc, G->vr_agx_boxc - glm::vec3 (0.0f, 0.0f, 200.0f), 1.0f, G->vr_agt_player);
	return QCPP_SEQ (E (G->trace_ent)->classname, qstr::func_qvr_brush);
}

// vr_armedgrunt_expose_test.qc:92
void VR_AGX_Box (float lo, float hi, float top, float depth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_Box);
	glm::vec3 c = G->vr_agx_start + (G->vr_agx_fw * depth);
	c.z = (qbi::min_ (G->vr_agx_start.z, G->vr_agx_spot.z) + E (G->vr_agt_player)->mins.z) - 1.0f;
	glm::vec3 a = (c - (G->vr_agx_fw * 4.0f)) + (G->vr_agx_side * lo);
	glm::vec3 b = (c + (G->vr_agx_fw * 4.0f)) + (G->vr_agx_side * hi);
	b.z = G->vr_agx_start.z + top;
	G->vr_agx_boxc = c - (G->vr_agx_side * 15.0f);
	G->vr_agx_boxc.z = b.z + 40.0f;
	bi::localcmd (bi::sprintf (qstr::vr_brush_box_v_v_nl, a, b));
}

// vr_armedgrunt_expose_test.qc:105
float VR_AGX_InFlight (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_InFlight);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (E (e)->owner == g_);
		if (t0)
		{
			t1 = (E (e)->movetype == qk::MOVETYPE_FLYMISSILE) || (E (e)->movetype == qk::MOVETYPE_FLY) ||
			     (E (e)->movetype == qk::MOVETYPE_BOUNCE);
		}
		if (QF (t0) && t1)
		{
			return 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return 0.0f;
}

// vr_armedgrunt_expose_test.qc:119
void VR_AGX_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_End);
	qc::VR_AGPT_Clear ();
	bi::localcmd (qstr::vr_brush_delete_all_nl);
	bi::setorigin (G->vr_agt_player, G->vr_agx_start);
	bi::cvar_set (qstr::vr_agrunt_aim_exposed, Str (QI (bi::ftos (G->vr_agx_keep).bits ())));
	Cvar_SetValueQuick (&qvr::vr_geomod_explosions, geomodKeptForTest);
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::expose_the_looks_traces_1f_a,
	                                        G->vr_agx_tr_n / qbi::max_ (0.100000001f, G->vr_agx_tr_secs),
	                                        G->vr_agx_tr_n,
	                                        G->vr_agx_tr_secs)
	                               .bits ())));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_expose_test.qc:130
void VR_AGX_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGX_Frame);
	float i, ok;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agx_start = E (p)->origin;
		bi::makevectors (E (p)->angles);
		G->vr_agx_fw = G->v_forward;
		G->vr_agx_fw.z = 0.0f;
		G->vr_agx_fw = qbi::normalize (G->vr_agx_fw);
		G->vr_agx_side.x = G->vr_agx_fw.y;
		G->vr_agx_side.y = 0.0f - G->vr_agx_fw.x;
		G->vr_agx_side.z = 0.0f;
		G->vr_agx_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_exposed);
		geomodKeptForTest = qvr::vr_geomod_explosions.value;
		Cvar_SetValueQuick (&qvr::vr_geomod_explosions, 0.0f);
		G->vr_agx_w = 0.0f;
		G->vr_agx_case = 0.0f;
		G->vr_agx_mode = 0.0f;
		G->vr_agx_tr_n = 0.0f;
		G->vr_agx_tr_secs = 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < 20.0f))
		{
			game::ref (G->vr_agx_pool, i) = 0.0f;
			i = i + 1.0f;
		}
		float ternary = qvne (E (p)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f))
		                    ? E (p)->headpos.z - E (p)->origin.z
		                    : E (p)->view_ofs.z;
		F (OFS_RETURN) = qc::VR_AGT_Kind ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::expose_yaw_1f_your_box_v, E (p)->angles.y, E (p)->mins, E (p)->maxs, E (p)->view_ofs.z, ternary, F (OFS_RETURN))
		        .bits ())));
		G->vr_agt_step = 1.0f;
	}
	// (you held in place: its shots' knock-back)
	bi::setorigin (Ent (p), G->vr_agx_start);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (g_)
	{
		// (it too: its fighting distance's steps)
		bi::setorigin (Ent (g_), G->vr_agx_spot);
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (G->vr_agt_step == 4.0f)
		{
			// (its pauses between attacks shorter: more shots)
			F (OFS_RETURN) = qbi::min_ (E (g_)->attack_finished, G->time + 0.300000012f);
			Ent (g_).set (&qfields::attack_finished, F (OFS_RETURN));
		}
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGPT_Clear ();
		G->vr_agt_grunt = G->world;
		bi::localcmd (qstr::vr_brush_delete_all_nl);
		G->vr_agx_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (qc::VR_AGX_Blocked () != 0.0f)
		{
			if ((G->time - G->vr_agx_t0) > 2.0f)
			{
				qc::VR_AGT_Check (qstr::expose_the_last_box_removed_timed, 0.0f);
				qc::VR_AGX_End ();
			}
			return;
		}
		bi::cvar_set (qstr::vr_agrunt_aim_exposed, Str (QI (bi::ftos (G->vr_agx_mode).bits ())));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGX_Wid (G->vr_agx_w), 300.0f);
		g_ = G->vr_agt_grunt.ofs ();
		bi::traceline (E (g_)->origin, E (g_)->origin - glm::vec3 (0.0f, 0.0f, 512.0f), 1.0f, Ent (g_));
		// (held on the floor under it)
		G->vr_agx_spot = (G->trace_endpos - (glm::vec3 (0.0f, 0.0f, 1.0f) * E (g_)->mins.z)) + glm::vec3 (0.0f, 0.0f, 0.25f);
		qc::VR_AGT_Hunt (Ent (g_));
		// (no attack before its box stands)
		Ent (g_).set (&qfields::attack_finished, G->time + 0.5f);
		switch (qcpp_case (G->vr_agx_case))
		{
			case 1:
				qc::VR_AGX_Box (-64.0f, 64.0f, 14.0f, 40.0f);
				break;
			case 2:
				qc::VR_AGX_Box (-64.0f, -1.0f, 80.0f, 40.0f);
				break;
			case 3:
				qc::VR_AGX_Box (-20.0f, 20.0f, 17.0f, 40.0f);
				break;
			case 4:
				qc::VR_AGX_Box (-64.0f, 64.0f, 80.0f, 40.0f);
				break;
		}
		G->vr_agx_t0 = G->time;
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if ((G->vr_agx_case > 0.0f) && !qc::VR_AGX_Blocked ())
		{
			if ((G->time - G->vr_agx_t0) > 2.0f)
			{
				qc::VR_AGT_Check (qstr::expose_the_case_s_box_made, 0.0f);
				qc::VR_AGX_End ();
			}
			return;
		}
		G->vr_agx_shots0 = G->vr_ag_shots_fired;
		G->vr_agx_hits0 = G->vr_agr_pl_hits;
		G->vr_agx_held0 = G->vr_ag_xheld;
		G->vr_agx_tr0 = G->vr_ag_xtraces;
		i = 0.0f;
		while (frame.turn () && (i < 14.0f))
		{
			F (OFS_RETURN) = game::at (G->vr_ag_xshots, i);
			game::ref (G->vr_agx_xs0, i) = F (OFS_RETURN);
			i = i + 1.0f;
		}
		G->vr_agx_t0 = G->time;
		G->vr_agt_step = 4.0f;
		return;
	}
	float t0 = G->vr_agt_step == 4.0f;
	if (QI (t0))
	{
		// if(g && g.health > 0 && vr_ag_shots_fired - vr_agx_shots0 < VR_AGX_SHOTS && time - vr_agx_t0 < VR_AGX_SECS)
		if (g_)
		{
			t0 = E (g_)->health > 0.0f;
		}
		if (QF (g_) && t0 && ((G->vr_ag_shots_fired - G->vr_agx_shots0) < shotsPerCase) &&
		    ((G->time - G->vr_agx_t0) < secsPerCase))
		{
			return;
		}
		G->vr_agx_t1 = G->time;
		G->vr_agt_step = 5.0f;
	}
	if (G->vr_agt_step == 5.0f)
	{
		if (g_)
		{
			F (OFS_RETURN) = qc::VR_AGX_InFlight (Ent (g_));
		}
		if (QF (g_) && F (OFS_RETURN) && ((G->time - G->vr_agx_t1) < 2.0f))
		{
			return;
		}
		float shots = G->vr_ag_shots_fired - G->vr_agx_shots0;
		float hits = G->vr_agr_pl_hits - G->vr_agx_hits0;
		float held = G->vr_ag_xheld - G->vr_agx_held0;
		int parts = qstr::empty.id ();
		float chest = 0.0f;
		float aimed = 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < 14.0f))
		{
			t0 = game::at (G->vr_ag_xshots, i);
			float n = t0 - game::at (G->vr_agx_xs0, i);
			if (n > 0.0f)
			{
				I (OFS_RETURN) = qc::VR_AGX_PartName (i).id ();
				bi::sprintf (qstr::s_g, F (OFS_RETURN), n);
				parts = bi::strcat (Str (parts), Str (QI (F (OFS_RETURN)))).id ();
				aimed = aimed + n;
				if (i == 1.0f)
				{
					chest = n;
				}
			}
			i = i + 1.0f;
		}
		int t90 = qc::VR_AGT_Name (qc::VR_AGX_Wid (G->vr_agx_w)).id ();
		t0 = QF (t90);
		I (OFS_RETURN) = qc::VR_AGX_CaseName (G->vr_agx_case).id ();
		int what = bi::sprintf (qstr::expose_s_s_s,
		                        t0,
		                        F (OFS_RETURN),
		                        G->vr_agx_mode != 0.0f ? qstr::new_.id () : qstr::old.id ())
		               .id ();
		bi::sprintf (qstr::shots_g_hits_g_0f_held, shots, hits, (100.0f * hits) / qbi::max_ (1.0f, shots), held, parts);
		what = bi::strcat (Str (what), Str (QI (F (OFS_RETURN)))).id ();
		float pool = (G->vr_agx_case * 4.0f) + (G->vr_agx_mode * 2.0f);
		t0 = game::at (G->vr_agx_pool, pool) + shots;
		game::ref (G->vr_agx_pool, pool) = t0;
		t0 = pool + 1.0f;
		float t1 = game::at (G->vr_agx_pool, pool + 1.0f) + hits;
		game::ref (G->vr_agx_pool, t0) = t1;
		if (G->vr_agx_mode == 0.0f)
		{
			qc::VR_AGT_Print (Str (what));
			G->vr_agx_mode = 1.0f;
		}
		else
		{
			G->vr_agx_tr_n = (G->vr_agx_tr_n + G->vr_ag_xtraces) - G->vr_agx_tr0;
			G->vr_agx_tr_secs = (G->vr_agx_tr_secs + G->time) - G->vr_agx_t0;
			switch (qcpp_case (G->vr_agx_case))
			{
				case 0:
					ok = (shots > 0.0f) && (chest >= (0.699999988f * aimed));
					break;
				case 4:
					ok = shots == 0.0f;
					break;
				case 2:
					ok = shots > 0.0f;
					// (your chest behind it)
					break;
				default:
					ok = (shots > 0.0f) && float (chest == 0.0f);
					break;
			}
			qc::VR_AGT_Check (Str (what), ok);
			G->vr_agx_mode = 0.0f;
			G->vr_agx_case = G->vr_agx_case + 1.0f;
			if (G->vr_agx_case >= qk::VR_AGX_CASES)
			{
				G->vr_agx_case = 0.0f;
				G->vr_agx_w = G->vr_agx_w + 1.0f;
			}
		}
		if ((G->vr_agx_w >= qk::VR_AGX_GUNS) ||
		    ((qbi::cvar_hget (G->cvarh_scratch1) > 0.0f) && (G->vr_agx_w >= qbi::cvar_hget (G->cvarh_scratch1))))
		{
			// for(i = 0; i < VR_AGX_CASES - 1; i++)
			i = 0.0f;
			while (frame.turn () && (i < 4.0f))
			{
				t0 = game::at (G->vr_agx_pool, (i * 4.0f) + 1.0f);
				float t91 = game::at (G->vr_agx_pool, i * 4.0f);
				float oldHit = t0 / qbi::max_ (1.0f, t91);
				float t92 = game::at (G->vr_agx_pool, (i * 4.0f) + 3.0f);
				F (OFS_PARM0) = (i * 4.0f) + 2.0f;
				t0 = t92;
				float t93 = game::at (G->vr_agx_pool, F (OFS_PARM0));
				float newHit = t0 / qbi::max_ (1.0f, t93);
				int ternary_77517 = i == 0.0f ? QI (newHit >= (oldHit - 0.100000001f))
				                              : (i == 2.0f ? QI ((newHit >= 0.25f) && (newHit >= (oldHit - 0.100000001f)))
				                                           : QI ((newHit >= 0.25f) && (newHit > oldHit)));
				float pooled = QF (ternary_77517);
				int t94 = qc::VR_AGX_CaseName (i).id ();
				t0 = 100.0f * newHit;
				F (OFS_PARM0) = (i * 4.0f) + 2.0f;
				t1 = QF (t94);
				float t95 = game::at (G->vr_agx_pool, F (OFS_PARM0));
				float t2 = 100.0f * oldHit;
				float t3 = t95;
				float t96 = game::at (G->vr_agx_pool, i * 4.0f);
				qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::expose_s_all_guns_hits_0f, t1, t0, t3, t2, t96).bits ())),
				                  pooled);
				i = i + 1.0f;
			}
			qc::VR_AGX_End ();
			return;
		}
		G->vr_agt_step = 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
