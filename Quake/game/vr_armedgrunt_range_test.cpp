// vr_armedgrunt_range_test.cpp -- the game code of QuakeC's vr_armedgrunt_range_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "console.h"
#include "../vr/cvars/vr_cvars_misc_g.hpp"
#include <stdio.h>
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_range_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int velocity = 16;
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
constexpr int weapon = 50;
constexpr int weapon2 = 125;
constexpr int velocity_y = 17;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRG_Wid = 21251;
constexpr int VR_AGRG_CaseName = 21252;
constexpr int VR_AGRG_Frame = 21253;
constexpr int VR_AGAIM_Wid = 21254;
constexpr int VR_AGAIM_Frame = 21255;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm aim {73866}; // "aim: "
constexpr game::StrImm aim_kind_g {73859}; // "aim: kind %g"
constexpr game::StrImm alive_holding {73854}; // ", alive, holding "
constexpr game::StrImm bin_shots_right_of_you_aimed {73867}; // " (bin: shots, right of you aimed from its grip / as fired):"
constexpr game::StrImm charging_axe {73850}; // "charging, axe"
constexpr game::StrImm colon {72407}; // ":"
constexpr game::StrImm first_thrust_at_0f_reach_g {73856}; // " first thrust at %.0f (reach %g), %s:"
constexpr game::StrImm g_g_g_1f_1f {73868}; // " %g-%g: %g, %+.1f / %+.1f;"
constexpr game::StrImm g_shoves {73858}; // " %g shoves:"
constexpr game::StrImm it_cut_you {73857}; // "it cut you"
constexpr game::StrImm killed_holding {73855}; // ", killed, holding "
constexpr game::StrImm missed {55811}; // "missed"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm range_s_dist_min_0f_mean {73853}; // "range: %s: dist min %.0f mean %.0f, inside 64 %.2f s, sho..."
constexpr game::StrImm range_vr_agrunt_range_g_scale {73852}; // "range: vr_agrunt_range %g, scale %g, walkfire %g, kind %g"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm vr_agrunt_aim_error {51224}; // "vr_agrunt_aim_error"
constexpr game::StrImm vr_agrunt_range {51362}; // "vr_agrunt_range"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm walking_at_it {73849}; // "walking at it"
constexpr game::StrImm walking_at_it_axe {73851}; // "walking at it, axe"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace
{
// Test 48's own state.
struct TestFixture
{
	float geomod; // vr_geomod as it was
	float idle; // s you were within 64 of it with nothing keeping it from its shove (not staggered)
	char say[160];
} rangeRun;
// ... and at most this long: its shove takes you standing by it its wind-up, then a step's frames
constexpr float kIdleMost = 1.0f;
} // namespace

namespace qc
{


// vr_armedgrunt_range_test.qc:40
float VR_AGRG_Wid (float i)
{
	const FnFrame frame (fnum::VR_AGRG_Wid);
	if (i == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (i == 2.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 3.0f)
	{
		return WID_SUPER_NAILGUN;
	}
	if (i == 4.0f)
	{
		return WID_LIGHTNING;
	}
	if (i == 5.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (i == 6.0f)
	{
		return WID_GRUNTGUN;
	}
	if (i == 7.0f)
	{
		return WID_ENFRIFLE;
	}
	if (i == 8.0f)
	{
		return WID_AXE;
	}
	return WID_CHAINSAW;
}

// vr_armedgrunt_range_test.qc:54
Str VR_AGRG_CaseName (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRG_CaseName);
	int ternary, ternary_77501, ternary_77502;
	if (c == 0.0f)
	{
		ternary = qstr::standing.id ();
		return Str (ternary);
	}
	if (c == 1.0f)
	{
		ternary_77501 = qstr::walking_at_it.id ();
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = qstr::charging_axe.id ();
		}
		else
		{
			ternary_77502 = qstr::walking_at_it_axe.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_range_test.qc:59
void VR_AGRG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRG_Frame);
	float t0, t1;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float one = qbi::rint (qbi::cvar_hget (G->cvarh_scratch1));
	// (scratch1 N, scratch2 M: weapons N..M)
	float last = qbi::rint (qbi::cvar_hget (G->cvarh_scratch2));
	if (one < 1.0f)
	{
		last = qk::VR_AGRG_N;
	}
	else if (last < one)
	{
		last = one;
	}
	last = qbi::min_ (last, qk::VR_AGRG_N);
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agrg_start = E (p)->origin;
		G->vr_agrg_yaw0 = E (p)->angles.y;
		G->vr_agrg_keepw = E (p)->weapon;
		G->vr_agrg_keepw2 = E (p)->weapon2;
		G->vr_agrg_keepgrip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		rangeRun.geomod = qvr::vr_geomod.value;
		Cvar_SetValueQuick (&qvr::vr_geomod, 0.0f); // (its rockets' craters and rubble by you filled your start)
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		G->vr_agrg_w = (one >= 1.0f) && (one <= qk::VR_AGRG_N) ? one - 1.0f : 0.0f;
		G->vr_agrg_case = 0.0f;
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_range);
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_range_scale);
		float t2 = qbi::cvar_hget (G->cvarh_vr_agrunt_range_walkfire);
		F (OFS_RETURN) = qc::VR_AGT_Kind ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::range_vr_agrunt_range_g_scale, t0, t1, t2, F (OFS_RETURN)).bits ())));
		G->vr_agt_step = 1.0f;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGPT_Clear ();
		qc::VR_AGT_ClearShots (); // (a rocket of the case before still flying could strike this one's gun out of its hands)
		bi::setorigin (Ent (p), G->vr_agrg_start);
		// (in something solid there, the engine puts you back where the case before left you: beside its ogre)
		bi::tracebox (G->vr_agrg_start, E (p)->mins, E (p)->maxs, G->vr_agrg_start, 0.0f, Ent (p));
		if (G->trace_startsolid != 0.0f)
		{
			static_cast<void> (snprintf (rangeRun.say,
			                             sizeof rangeRun.say,
			                             "range: your start is free (a %s is in it)",
			                             G->trace_ent->classname.c_str ()));
			qc::VR_AGT_Check (Str (PR_SetEngineString (rangeRun.say)), 0.0f);
		}
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (p, fld::angles_y, 742226, G->vr_agrg_yaw0);
		QSETF (p, fld::v_angle_y, 742228, G->vr_agrg_yaw0);
		Ent (p).set (&qfields::fixangle, 1.0f);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGRG_Wid (G->vr_agrg_w), 260.0f);
		g_ = G->vr_agt_grunt.ofs ();
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agrg_t0 = G->time;
		G->vr_agrg_dmin = 99999.0f;
		G->vr_agrg_dsum = 0.0f;
		G->vr_agrg_dn = 0.0f;
		G->vr_agrg_inside = 0.0f;
		G->vr_agrg_shots = 0.0f;
		G->vr_agrg_walkshots = 0.0f;
		G->vr_agrg_lastshots = E (g_)->vr_ag_total_shots;
		G->vr_agrg_lastpos = E (g_)->origin;
		G->vr_agrg_movedat = -1.0f;
		G->vr_agrg_backs0 = G->vr_ag_range_backs;
		G->vr_agrg_shoves0 = G->vr_ag_close_shoves;
		rangeRun.idle = 0.0f;
		G->vr_agrg_saw_d = 0.0f;
		G->vr_agrg_saw_hit = 0.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	float ternary_77504 = G->vr_agrg_case >= 2.0f ? WID_AXE : WID_SHOTGUN;
	t0 = QF (QCPP_ADDRESS (p, fld::weapon, 742262));
	QCPP_STOREP (QI (t0), QI (ternary_77504));
	if (g_)
	{
		t0 = E (g_)->vr_ag_act == qk::VR_AGP_SAW;
	}
	if ((QF (g_) && t0) && (!G->vr_agrg_saw_d))
	{
		// (its first thrust begins)
		G->vr_agrg_saw_d = qbi::vlen (E (g_)->origin - E (p)->origin);
		G->vr_agrg_saw_dmg = G->vr_ag_player_dmg;
		G->vr_agrg_saw_hit = -1.0f;
	}
	if ((G->vr_agrg_saw_hit < 0.0f) && (G->vr_ag_player_dmg > G->vr_agrg_saw_dmg))
	{
		// (it reached you)
		G->vr_agrg_saw_hit = 1.0f;
	}
	// p.weapon2 = WID_FIST;
	t0 = QF (QCPP_ADDRESS (p, fld::weapon2, 742283));
	QCPP_STOREP (QI (t0), I (616));
	if (g_)
	{
		t0 = E (g_)->health > 0.0f;
	}
	float alive = QF (g_) && t0;
	if (alive != 0.0f)
	{
		glm::vec3 to = E (g_)->origin - E (p)->origin;
		to.z = 0.0f;
		float d = qbi::vlen (E (g_)->origin - E (p)->origin);
		float sp = G->vr_agrg_case == 1.0f
		               ? 80.0f
		               : (G->vr_agrg_case == 2.0f ? 280.0f : (G->vr_agrg_case == 3.0f ? 120.0f : 0.0f));
		if (((float)((int)E (p)->flags & (int)qk::FL_ONGROUND)) && (sp > 0.0f))
		{
			glm::vec3 v = (qbi::vlen (to) > 48.0f) &&
			                      (qbi::vlen ((E (p)->origin + (qbi::normalize (to) * 8.0f)) - G->vr_agrg_start) < 300.0f)
			                  ? qbi::normalize (to) * sp
			                  : glm::vec3 (0.0f, 0.0f, 0.0f);
			QSETF (p, fld::velocity, 742342, v.x);
			QSETF (p, fld::velocity_y, 742344, v.y);
		}
		if (sp > 0.0f)
		{
			bi::vectoyaw (to);
			QSETF (p, fld::angles_y, 742350, F (OFS_RETURN));
			QSETF (p, fld::v_angle_y, 742353, E (p)->angles.y);
			Ent (p).set (&qfields::fixangle, 1.0f);
		}
		G->vr_agrg_dmin = qbi::min_ (G->vr_agrg_dmin, d);
		G->vr_agrg_dsum = G->vr_agrg_dsum + d;
		G->vr_agrg_dn = G->vr_agrg_dn + 1.0f;
		if (d < 64.0f)
		{
			G->vr_agrg_inside = G->vr_agrg_inside + G->frametime;
			rangeRun.idle += G->time >= E (g_)->pain_finished ? G->frametime : 0.0f;
		}
		if (qbi::vlen (E (g_)->origin - G->vr_agrg_lastpos) > 0.200000003f)
		{
			G->vr_agrg_movedat = G->time;
		}
		G->vr_agrg_lastpos = E (g_)->origin;
		float ds = E (g_)->vr_ag_total_shots - G->vr_agrg_lastshots;
		if (ds > 0.0f)
		{
			G->vr_agrg_shots = G->vr_agrg_shots + ds;
			if ((G->time - G->vr_agrg_movedat) < 0.00999999978f)
			{
				// (it moved in the frame it fired)
				G->vr_agrg_walkshots = G->vr_agrg_walkshots + ds;
			}
		}
		G->vr_agrg_lastshots = E (g_)->vr_ag_total_shots;
	}
	if (alive && ((G->time - G->vr_agrg_t0) < qk::VR_AGRG_SECS))
	{
		return;
	}
	float wid = qc::VR_AGRG_Wid (G->vr_agrg_w);
	float mean = G->vr_agrg_dsum / qbi::max_ (1.0f, G->vr_agrg_dn);
	t0 = bi::strcat (Str (QI (qc::VR_AGT_Name (wid).bits ())), qstr::space).bits ();
	I (OFS_RETURN) = qc::VR_AGRG_CaseName (G->vr_agrg_case).id ();
	bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN))));
	int s = bi::sprintf (qstr::range_s_dist_min_0f_mean,
	                     F (OFS_RETURN),
	                     G->vr_agrg_dmin,
	                     mean,
	                     G->vr_agrg_inside,
	                     G->vr_agrg_shots,
	                     G->vr_agrg_walkshots,
	                     G->vr_ag_range_backs - G->vr_agrg_backs0)
	            .id ();
	t0 = bi::strcat (Str (s), Str (alive != 0.0f ? qstr::alive_holding.id () : qstr::killed_holding.id ())).bits ();
	bi::strcat (Str (QF (g_) && E (g_)->vr_ag_prop.bits () ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id ()),
	            qstr::colon);
	s = bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).id ();
	if ((wid == WID_CHAINSAW) && (G->vr_agrg_case == 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_saw_start);
		t1 = F (OFS_RETURN);
		bi::sprintf (qstr::first_thrust_at_0f_reach_g,
		             G->vr_agrg_saw_d,
		             t1,
		             G->vr_agrg_saw_hit > 0.0f ? qstr::it_cut_you.id () : qstr::missed.id ());
		s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
		t0 = G->vr_agrg_saw_d > 0.0f;
		if (QI (t0))
		{
			// (or from where the two boxes meet at a corner, no nearer to be had: VR_AG_BodiesMet)
			const float met = 1.4143f * (16.0f + (qc::VR_AGT_Kind () == 6.0f ? 20.0f : 16.0f)) + 1.0f;
			t1 = qbi::max_ (qbi::cvar_hget (G->cvarh_vr_agrunt_saw_start) + 4.0f, met);
			t1 = G->vr_agrg_saw_d <= t1;
		}
		qc::VR_AGT_Check (Str (s), float (t0 && t1 && (G->vr_agrg_saw_hit > 0.0f)));
	}
	else
	{
		if (!QI (qc::VR_AG_RangeOf (wid)))
		{
			if (G->vr_agrg_case == 0.0f)
			{
				// (a melee weapon: it closes in, as before)
				qc::VR_AGT_Check (Str (s), float (G->vr_agrg_dmin < 64.0f));
			}
			else
			{
				qc::VR_AGT_Print (Str (s));
			}
		}
		else if (G->vr_agrg_case == 0.0f)
		{
			qc::VR_AM_Row (qc::VR_AGT_Kind ());
			t0 = G->vr_agrg_inside == 0.0f;
			if (QI (t0))
			{
				t1 = mean >= ((0.800000012f * G->vr_ag_rmin) * G->vr_am_range) / qc::VR_AM_Stand (qc::VR_AGT_Kind ());
			}
			qc::VR_AGT_Check (Str (s), float (t0 && t1));
		}
		else if (G->vr_agrg_case == 3.0f)
		{
			float shoves = G->vr_ag_close_shoves - G->vr_agrg_shoves0;
			bi::sprintf (qstr::g_shoves, shoves);
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
			static_cast<void> (snprintf (rangeRun.say, sizeof rangeRun.say, " by you unstaggered %.2f s:", rangeRun.idle));
			s = bi::strcat (Str (s), Str (PR_SetEngineString (rangeRun.say))).id ();
			// (you walk into one that stands its ground, an ogre, before it has backed off; your axe staggers it, and it
			// can't shove then: it must have shoved only when it was free to for that long)
			t0 = (G->vr_agrg_inside == 0.0f) || float (shoves > 0.0f || rangeRun.idle <= kIdleMost);
			if (QI (t0))
			{
				t1 = G->vr_agrg_shots > 0.0f || qc::VR_AG_Class (wid) == VR_AG_CLASS_EXPLOSIVE;
			}
			qc::VR_AGT_Check (Str (s), float (t0 && t1));
		}
		else
		{
			qc::VR_AGT_Print (Str (s));
		}
	}
	G->vr_agrg_case = G->vr_agrg_case + 1.0f;
	G->vr_agt_step = 1.0f;
	if (G->vr_agrg_case > 3.0f)
	{
		G->vr_agrg_case = 0.0f;
		G->vr_agrg_w = G->vr_agrg_w + 1.0f;
		if (G->vr_agrg_w >= last)
		{
			qc::VR_AGPT_Clear ();
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::setorigin (Ent (p), G->vr_agrg_start);
			Ent (p).set (&qfields::weapon, G->vr_agrg_keepw);
			Ent (p).set (&qfields::weapon2, G->vr_agrg_keepw2);
			Cvar_SetValueQuick (&qvr::vr_geomod, rangeRun.geomod);
			bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_agrg_keepgrip).bits ())));
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		}
	}
}

// vr_armedgrunt_range_test.qc:254
float VR_AGAIM_Wid (float i)
{
	const FnFrame frame (fnum::VR_AGAIM_Wid);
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
		return WID_SUPER_NAILGUN;
	}
	if (i == 3.0f)
	{
		return WID_GRUNTGUN;
	}
	return WID_ENFRIFLE;
}

// vr_armedgrunt_range_test.qc:263
void VR_AGAIM_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAIM_Frame);
	float i, ternary;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_agrg_start = E (p)->origin;
		G->vr_agrg_yaw0 = E (p)->angles.y;
		G->vr_agaim_keep_err = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_error);
		G->vr_agaim_keep_range = qbi::cvar_hget (G->cvarh_vr_agrunt_range);
		bi::cvar_set (qstr::vr_agrunt_aim_error, qstr::n0);
		bi::cvar_set (qstr::vr_agrunt_range, qstr::n0);
		G->vr_agaim_w = 0.0f;
		float t90 = qc::VR_AGT_Kind ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::aim_kind_g, t90).bits ())));
		G->vr_agt_step = 1.0f;
	}
	if (G->vr_agt_step == 1.0f)
	{
		qc::VR_AGPT_Clear ();
		bi::setorigin (Ent (p), G->vr_agrg_start);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (qc::VR_AGAIM_Wid (G->vr_agaim_w), 620.0f);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		i = 0.0f;
		while (frame.turn () && (i < 10.0f))
		{
			game::ref (G->vr_agaim_raw, i) = 0.0f;
			game::ref (G->vr_agaim_lat, i) = 0.0f;
			game::ref (G->vr_agaim_cnt, i) = 0.0f;
			i = i + 1.0f;
		}
		G->vr_agaim_t0 = G->time;
		G->vr_agaim_n0 = G->vr_ag_miss_n;
		G->vr_agt_step = 2.0f;
		return;
	}
	QSETF (p, fld::velocity, 742632, 0.0f);
	QSETF (p, fld::velocity_y, 742634, 0.0f);
	float t0 = G->vr_ag_miss_n != G->vr_agaim_n0;
	if (QI (t0))
	{
		// (the last shot this frame: one a frame at most, a pellet volley one shot)
		G->vr_agaim_n0 = G->vr_ag_miss_n;
		float b = qbi::min_ (9.0f, qbi::floor (G->vr_ag_miss_d / 100.0f));
		F (OFS_RETURN) = game::at (G->vr_agaim_raw, b);
		game::ref (G->vr_agaim_raw, b) = F (OFS_RETURN) + G->vr_ag_miss_raw;
		F (OFS_RETURN) = game::at (G->vr_agaim_lat, b);
		game::ref (G->vr_agaim_lat, b) = F (OFS_RETURN) + G->vr_ag_miss_lat;
		t0 = game::at (G->vr_agaim_cnt, b) + 1.0f;
		game::ref (G->vr_agaim_cnt, b) = t0;
	}
	if (g_)
	{
		t0 = qbi::vlen (E (g_)->origin - E (p)->origin);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	float d = ternary;
	if (g_)
	{
		t0 = E (g_)->health > 0.0f;
	}
	if ((QF (g_) && t0) && E (g_)->vr_ag_prop.bits () && (d > 90.0f) && ((G->time - G->vr_agaim_t0) < 10.0f))
	{
		return;
	}
	I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGAIM_Wid (G->vr_agaim_w)).id ();
	int s = bi::strcat (bi::strcat (qstr::aim, Str (QI (F (OFS_RETURN)))), qstr::bin_shots_right_of_you_aimed).id ();
	float ok = 1.0f;
	float any = 0.0f;
	i = 0.0f;
	while (frame.turn () && (i < 10.0f))
	{
		if (game::at (G->vr_agaim_cnt, i) > 0.0f)
		{
			float n = game::at (G->vr_agaim_cnt, i);
			t0 = i * 100.0f;
			int t1 = QI ((i * 100.0f) + 100.0f);
			float t2 = game::at (G->vr_agaim_raw, i) / n;
			float t3 = game::at (G->vr_agaim_lat, i) / n;
			bi::sprintf (qstr::g_g_g_1f_1f, t0, t1, n, t2, t3);
			s = bi::strcat (Str (s), Str (QI (F (OFS_RETURN)))).id ();
			if (qbi::fabs (game::at (G->vr_agaim_lat, i) / n) > 1.5f)
			{
				ok = 0.0f;
			}
			any = any + n;
		}
		i = i + 1.0f;
	}
	qc::VR_AGT_Check (Str (s), float (ok && (any > 0.0f)));
	G->vr_agaim_w = G->vr_agaim_w + 1.0f;
	G->vr_agt_step = 1.0f;
	if (G->vr_agaim_w >= qk::VR_AGAIM_N)
	{
		qc::VR_AGPT_Clear ();
		bi::setorigin (Ent (p), G->vr_agrg_start);
		bi::cvar_set (qstr::vr_agrunt_aim_error, Str (QI (bi::ftos (G->vr_agaim_keep_err).bits ())));
		bi::cvar_set (qstr::vr_agrunt_range, Str (QI (bi::ftos (G->vr_agaim_keep_range).bits ())));
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
