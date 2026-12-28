// vr_armedgrunt_guard_test.cpp -- the game code of QuakeC's vr_armedgrunt_guard_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_guard_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGGD_End = 21620;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fists_guard_every_frame_within_3 {75266}; // "fists' guard: every frame within 3 of the studio's (worst..."
constexpr game::StrImm fists_guard_hands_never_crossed_g {75267}; // "fists' guard: hands never crossed (%g frames)"
constexpr game::StrImm fists_guard_its_enforcer_gone {75258}; // "fists' guard: its enforcer gone"
constexpr game::StrImm fists_guard_left_hand_s_mean {75265}; // "fists' guard: left hand's mean within 2 of the studio's (..."
constexpr game::StrImm fists_guard_right_hand_s_mean {75264}; // "fists' guard: right hand's mean within 2 of the studio's ..."
constexpr game::StrImm fists_guard_sampled_running_at_you {75263}; // "fists' guard: sampled running at you (%g of %g frames)"
constexpr game::StrImm fists_guard_the_game_s_running {75262}; // "fists' guard: the game's (running at you, %g frames): rig..."
constexpr game::StrImm fists_guard_the_studio_s_aim {75259}; // "fists' guard: the studio's (Aim, held): right %v left %v ..."
constexpr game::StrImm fists_guard_timed_out_g_frames {75268}; // "fists' guard: timed out (%g frames running at you)"
constexpr game::StrImm fists_guard_timed_out_the_studio {75260}; // "fists' guard: timed out (the studio's view never still)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm vr_agrunt_freeze {51281}; // "vr_agrunt_freeze"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_guard_test.qc:28
void VR_AGGD_End (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGGD_End);
	int t0 = I (87731); // (read before written on a path: the VM's slot)
	int g_ = G->vr_agt_grunt.ofs ();
	if (g_)
	{
		t0 = QI (QCPP_SNE (E (g_)->classname, qstr::empty));
	}
	if (QF (g_) && QF (t0))
	{
		qc::VR_AGT_Remove (Ent (g_));
	}
	bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
	G->vr_agk_test_hold = 0.0f;
	bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
	G->vr_agt_player.set (&qfields::flags,
	                      E (G->vr_agt_player)->flags - (float)((int)E (G->vr_agt_player)->flags & (int)qk::FL_GODMODE));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_guard_test.qc:39
void VR_AGGD_Frame ()
{
	QCPP_ENTERF (21621);
	float t7 = F (87733); // (read before written on a path: the VM's slot)
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	int t1 = QCPP_ADDRESS (pl, fld::flags, 769361);
	QCPP_STOREP (t1, QI ((float)((int)E (pl)->flags | (int)qk::FL_GODMODE)));
	if (G->vr_aggd_step == 0.0f)
	{
		// (the enforcer)
		bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n1);
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n1);
		// vr_agk_test_hold = VR_AGK_AIM + 1;
		G->vr_agk_test_hold = 2.0f;
		G->vr_agt_grunt = qc::VR_AGT_Spawn (-1.0f, 160.0f);
		G->vr_aggd_at = G->time;
		G->vr_aggd_step = 1.0f;
		QCPP_LEAVE ();
		return;
	}
	float t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		qc::VR_AGT_Check (qstr::fists_guard_its_enforcer_gone, 0.0f);
		qc::VR_AGGD_End (0.0f);
		QCPP_LEAVE ();
		return;
	}
	glm::vec3 r = bi::weapondrawnpose (Ent (g_), 0.0f, 29.0f);
	glm::vec3 l = bi::weapondrawnpose (Ent (g_), 1.0f, 29.0f);
	t0 = qbi::vlen (r) > 0.00100000005f;
	if (QI (t0))
	{
		t1 = QI (qbi::vlen (l) > 0.00100000005f);
	}
	float drawn = t0 && QF (t1);
	if (G->vr_aggd_step == 1.0f)
	{
		if (drawn && (qbi::vlen (r - G->vr_aggd_lastR) < 0.0199999996f) &&
		    (qbi::vlen (l - G->vr_aggd_lastL) < 0.0199999996f))
		{
			G->vr_aggd_still = G->vr_aggd_still + 1.0f;
		}
		else
		{
			G->vr_aggd_still = 0.0f;
		}
		G->vr_aggd_lastR = r;
		G->vr_aggd_lastL = l;
		if (G->vr_aggd_still >= 20.0f)
		{
			G->vr_aggd_edR = r;
			G->vr_aggd_edL = l;
			qc::VR_AGT_Print (game::Str (QI (bi::sprintf (qstr::fists_guard_the_studio_s_aim, r, l).bits ())));
			bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
			G->vr_agk_test_hold = 0.0f;
			bi::makevectors (E (pl)->angles);
			glm::vec3 fw = G->v_forward;
			fw.z = 0.0f;
			fw = qbi::normalize (fw);
			bi::traceline (E (pl)->origin, E (pl)->origin + (fw * 600.0f), 1.0f, Ent (pl));
			glm::vec3 at = G->trace_endpos - (fw * 24.0f);
			at.z = E (g_)->origin.z;
			bi::setorigin (Ent (g_), at);
			bi::vectoyaw (E (pl)->origin - at);
			QSETF (g_, fld::angles_y, 769466, F (OFS_RETURN));
			qc::VR_AGT_Hunt (Ent (g_));
			G->vr_aggd_at = G->time;
			G->vr_aggd_step = 2.0f;
			QCPP_LEAVE ();
			return;
		}
		if ((G->time - G->vr_aggd_at) > 10.0f)
		{
			qc::VR_AGT_Check (qstr::fists_guard_timed_out_the_studio, 0.0f);
			qc::VR_AGGD_End (0.0f);
		}
		QCPP_LEAVE ();
		return;
	}
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	glm::vec3 to = E (pl)->origin - E (g_)->origin;
	to.z = 0.0f;
	t0 = E (g_)->frame >= G->vr_am_f_run;
	if (QI (t0))
	{
		t7 = G->vr_am_f_run + 8.0f;
		t1 = QI (E (g_)->frame < t7);
	}
	float running = t0 && QF (t1);
	if (drawn && running && (E (g_)->vr_agp_runw > 0.949999988f) && (E (g_)->vr_ag_readyw > 0.74000001f) &&
	    !E (g_)->vr_ag_act && (qbi::vlen (to) > 100.0f))
	{
		G->vr_aggd_n = G->vr_aggd_n + 1.0f;
		G->vr_aggd_sumR = G->vr_aggd_sumR + r;
		G->vr_aggd_sumL = G->vr_aggd_sumL + l;
		G->vr_aggd_worst = qbi::max_ (G->vr_aggd_worst,
		                              qbi::max_ (qbi::vlen (r - G->vr_aggd_edR), qbi::vlen (l - G->vr_aggd_edL)));
		G->vr_aggd_cross = G->vr_aggd_cross + (r.y >= l.y);
	}
	if ((G->vr_aggd_n >= qk::VR_AGGD_N) || (qbi::vlen (to) <= 100.0f))
	{
		float n = qbi::max_ (1.0f, G->vr_aggd_n);
		glm::vec3 mr = G->vr_aggd_sumR * (1.0f / n);
		glm::vec3 ml = G->vr_aggd_sumL * (1.0f / n);
		t0 = qbi::vlen (mr - G->vr_aggd_edR);
		F (OFS_RETURN) = qbi::vlen (ml - G->vr_aggd_edL);
		qc::VR_AGT_Print (game::Str (QI (
		    bi::sprintf (qstr::fists_guard_the_game_s_running, G->vr_aggd_n, mr, ml, t0, F (OFS_RETURN), G->vr_aggd_worst)
		        .bits ())));
		bi::sprintf (qstr::fists_guard_sampled_running_at_you, G->vr_aggd_n, qk::VR_AGGD_N);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (G->vr_aggd_n >= qk::VR_AGGD_N));
		F (OFS_RETURN) = qbi::vlen (mr - G->vr_aggd_edR);
		bi::sprintf (qstr::fists_guard_right_hand_s_mean, F (OFS_RETURN));
		t0 = G->vr_aggd_n > 0.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t7 = qbi::vlen (mr - G->vr_aggd_edR) < 2.0f;
		}
		qc::VR_AGT_Check (game::Str (t1), float (t0 && t7));
		F (OFS_RETURN) = qbi::vlen (ml - G->vr_aggd_edL);
		bi::sprintf (qstr::fists_guard_left_hand_s_mean, F (OFS_RETURN));
		t0 = G->vr_aggd_n > 0.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t7 = qbi::vlen (ml - G->vr_aggd_edL) < 2.0f;
		}
		qc::VR_AGT_Check (game::Str (t1), float (t0 && t7));
		bi::sprintf (qstr::fists_guard_every_frame_within_3, G->vr_aggd_worst);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((G->vr_aggd_n > 0.0f) && (G->vr_aggd_worst < 3.0f)));
		bi::sprintf (qstr::fists_guard_hands_never_crossed_g, G->vr_aggd_cross);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((G->vr_aggd_n > 0.0f) && (G->vr_aggd_cross == 0.0f)));
		qc::VR_AGGD_End (1.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->time - G->vr_aggd_at) > 15.0f)
	{
		F (OFS_PARM0) = bi::sprintf (qstr::fists_guard_timed_out_g_frames, G->vr_aggd_n).bits ();
		F (OFS_PARM1) = 0.0f;
		QCPP_CALL (769631, 2, game::entry<qc::VR_AGT_Check>);
		qc::VR_AGGD_End (0.0f);
	}
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
