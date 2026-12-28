// vr_armedgrunt_shoveclose_test.cpp -- the game code of QuakeC's vr_armedgrunt_shoveclose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_shoveclose_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGSC_Wid = 21608;
constexpr int VR_AGSC_Dist = 21609;
constexpr int VR_AGSC_Frame = 21610;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm as_before {75247}; // "as before"
constexpr game::StrImm backed_off {75244}; // "backed off"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm its_monster_gone {75240}; // "its monster gone"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm no_shove {75243}; // "no shove"
constexpr game::StrImm s_after_2f_s_g_backing {75241}; // "%s after %.2f s, %g backing steps, %g step-ins, %.0f apart"
constexpr game::StrImm s_after_2f_s_g_step {75246}; // "%s after %.2f s, %g step-ins, %.0f apart"
constexpr game::StrImm shove_close_band_beyond_the_step {75237}; // "shove close: band (beyond the step-in, inside its least d..."
constexpr game::StrImm shove_close_far_g_of_g {75238}; // "shove close: far: %g of %g as before (no step-ins, no sho..."
constexpr game::StrImm shove_close_near_in_reach_just {75236}; // "shove close: near (in reach, just beyond): %g of %g shove..."
constexpr game::StrImm shove_close_trial_g_s {75248}; // "shove close: trial %g: %s"
constexpr game::StrImm shove_close_trial_g_s_band {75239}; // "shove close: trial %g: %s, band %g, %.0f units apart (rea..."
constexpr game::StrImm shoved {75242}; // "shoved"
constexpr game::StrImm stayed {75245}; // "stayed"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_shoveclose_test.qc:34
float VR_AGSC_Wid (float t)
{
	const FnFrame frame (fnum::VR_AGSC_Wid);
	float w = (float)((int)t & (int)3.0f);
	if (w == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (w == 1.0f)
	{
		return WID_NAILPISTOL;
	}
	if (w == 2.0f)
	{
		return WID_NAILGUN;
	}
	return WID_ENFRIFLE;
}

// vr_armedgrunt_shoveclose_test.qc:44
float VR_AGSC_Dist (Ent a, Ent b)
{
	const FnFrame frame (fnum::VR_AGSC_Dist);
	glm::vec3 to = E (a)->origin - E (b)->origin;
	to.z = 0.0f;
	return qbi::vlen (to);
}

// vr_armedgrunt_shoveclose_test.qc:51
void VR_AGSC_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSC_Frame);
	float t3 = F (87733); // (read before written on a path: the VM's slot)
	float t1;
	int t2;
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)qk::FL_GODMODE));
	if ((G->vr_agsc_trial == 0.0f) && (G->vr_agsc_step == 0.0f) && !G->vr_agsc_yaw)
	{
		G->vr_agsc_home = E (pl)->origin;
		G->vr_agsc_yaw = E (pl)->angles.y + 0.00100000005f;
	}
	if (G->vr_agsc_trial >= qk::VR_AGSC_N)
	{
		float nearOk = G->vr_agsc_near_ok >= (0.75f * G->vr_agsc_near_n);
		bi::sprintf (qstr::shove_close_near_in_reach_just, G->vr_agsc_near_ok, G->vr_agsc_near_n, G->vr_agsc_stepins);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_agsc_near_n > 0.0f) && nearOk));
		bi::sprintf (qstr::shove_close_band_beyond_the_step, G->vr_agsc_band_ok, G->vr_agsc_band_n, G->vr_agsc_band_shoved);
		t1 = G->vr_agsc_band_n > 0.0f;
		t2 = QI (F (OFS_RETURN));
		if (QI (t1))
		{
			t3 = G->vr_agsc_band_ok >= (0.75f * G->vr_agsc_band_n);
		}
		qc::VR_AGT_Check (Str (t2), float (t1 && t3 && (G->vr_agsc_band_shoved == 0.0f)));
		bi::sprintf (qstr::shove_close_far_g_of_g, G->vr_agsc_far_ok, G->vr_agsc_far_n);
		t1 = (G->vr_agsc_far_n > 0.0f) && (G->vr_agsc_far_ok == G->vr_agsc_far_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), t1);
		if (g_)
		{
			t1 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if (QF (g_) && t1)
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		qc::VR_AGT_ClearWeapons ();
		bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
		Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)qk::FL_GODMODE));
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		return;
	}
	float wid = qc::VR_AGSC_Wid (G->vr_agsc_trial);
	G->vr_agsc_band = qbi::floor (G->vr_agsc_trial / 4.0f);
	t1 = G->vr_agsc_step == 0.0f;
	if (QI (t1))
	{
		if (g_)
		{
			t1 = QCPP_SNE (E (g_)->classname, qstr::empty);
		}
		if (QF (g_) && t1 && (E (g_)->health > 0.0f))
		{
			qc::VR_AGT_Remove (Ent (g_));
		}
		qc::VR_AGT_ClearWeapons ();
		QSETF (pl, fld::angles_y, 768618, G->vr_agsc_yaw);
		QSETF (pl, fld::v_angle_y, 768620, G->vr_agsc_yaw);
		Ent (pl).set (&qfields::fixangle, 1.0f);
		bi::setorigin (Ent (pl), G->vr_agsc_home);
		Ent (pl).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (pl).set (&qfields::vr_eshove_speed, 0.0f);
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (wid == WID_ENFRIFLE ? qstr::n1.id () : qstr::n0.id ()));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (wid, 300.0f);
		g_ = G->vr_agt_grunt.ofs ();
		Ent (g_).set (&qfields::enemy, Ent (pl));
		float reach = qc::VR_EnemyShove_Reach (Ent (g_));
		float close = qbi::cvar_hget (G->cvarh_vr_agrunt_shove_close);
		qc::VR_AG_Ranges (game::self (), Ent (g_));
		float d = 420.0f;
		switch (qcpp_case (G->vr_agsc_band))
		{
			case 0:
				d = reach - 10.0f;
				break;
			case 1:
				d = reach + (close * 0.600000024f);
				break;
			case 2:
				d = ((reach + close) + G->vr_ag_rmin) * 0.5f;
				break;
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_agsc_yaw);
		glm::vec3 at = G->vr_agsc_home + (G->v_forward * d);
		at.z = E (g_)->origin.z;
		bi::setorigin (Ent (g_), at);
		bi::vectoyaw (E (pl)->origin - E (g_)->origin);
		QSETF (g_, fld::angles_y, 768681, F (OFS_RETURN));
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agsc_d0 = qc::VR_AGSC_Dist (Ent (g_), Ent (pl));
		G->vr_agsc_backs0 = G->vr_ag_range_backs;
		G->vr_agsc_steps0 = G->vr_ag_close_steps;
		G->vr_agsc_at = G->time;
		G->vr_agsc_step = 1.0f;
		int t90 = qc::VR_AGT_Name (wid).id ();
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::shove_close_trial_g_s_band,
		                 G->vr_agsc_trial,
		                 QF (t90),
		                 G->vr_agsc_band,
		                 G->vr_agsc_d0,
		                 reach,
		                 reach + close,
		                 G->vr_ag_rmin)
		        .bits ())));
		return;
	}
	float t = G->time - G->vr_agsc_at;
	float dNow = qc::VR_AGSC_Dist (Ent (g_), Ent (pl));
	float shoved = E (g_)->vr_ag_act == qk::VR_AGP_SHOVE;
	float backs = G->vr_ag_range_backs - G->vr_agsc_backs0;
	float ins = G->vr_ag_close_steps - G->vr_agsc_steps0;
	float done = 0.0f;
	int what = qstr::empty.id ();
	if (QCPP_ENOT (g_) || (E (g_)->health <= 0.0f))
	{
		what = qstr::its_monster_gone.id ();
		done = 1.0f;
	}
	else if (G->vr_agsc_band <= 1.0f)
	{
		if (shoved || (t > 4.0f))
		{
			G->vr_agsc_near_n = G->vr_agsc_near_n + 1.0f;
			float ok = shoved && (backs == 0.0f);
			G->vr_agsc_near_ok = G->vr_agsc_near_ok + ok;
			G->vr_agsc_stepins = G->vr_agsc_stepins + ins;
			what = bi::sprintf (qstr::s_after_2f_s_g_backing,
			                    shoved != 0.0f ? qstr::shoved.id () : qstr::no_shove.id (),
			                    t,
			                    backs,
			                    ins,
			                    dNow)
			           .id ();
			done = 1.0f;
		}
	}
	else if (G->vr_agsc_band == 2.0f)
	{
		if ((shoved || (shoved != 0.0f) || (dNow > (G->vr_agsc_d0 + 24.0f))) || (t > 4.0f))
		{
			G->vr_agsc_band_n = G->vr_agsc_band_n + 1.0f;
			G->vr_agsc_band_shoved = G->vr_agsc_band_shoved + shoved;
			t1 = !shoved;
			if (QI (t1))
			{
				t2 = QI (dNow > (G->vr_agsc_d0 + 24.0f));
			}
			G->vr_agsc_band_ok = G->vr_agsc_band_ok + (t1 && QF (t2));
			what = bi::sprintf (qstr::s_after_2f_s_g_backing,
			                    shoved != 0.0f
			                        ? qstr::shoved.id ()
			                        : (dNow > (G->vr_agsc_d0 + 24.0f) ? qstr::backed_off.id () : qstr::stayed.id ()),
			                    t,
			                    backs,
			                    ins,
			                    dNow)
			           .id ();
			done = 1.0f;
		}
	}
	else if ((shoved || (ins > 0.0f)) || (t > 1.5f))
	{
		G->vr_agsc_far_n = G->vr_agsc_far_n + 1.0f;
		G->vr_agsc_far_ok = G->vr_agsc_far_ok + ((!shoved) && (ins == 0.0f));
		what = bi::sprintf (qstr::s_after_2f_s_g_step, shoved != 0.0f ? qstr::shoved.id () : qstr::as_before.id (), t, ins, dNow)
		           .id ();
		done = 1.0f;
	}
	if (done != 0.0f)
	{
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::shove_close_trial_g_s, G->vr_agsc_trial, what).bits ())));
		G->vr_agsc_trial = G->vr_agsc_trial + 1.0f;
		G->vr_agsc_step = 0.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
