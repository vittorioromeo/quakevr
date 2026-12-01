// vr_armedgrunt_guard_test.cpp -- the game code of QuakeC's vr_armedgrunt_guard_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_guard_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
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
	int g_;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(g && g.classname != "") { VR_AGT_Remove(g); }
	if (g_)
	{
		t0 = QI (QCPP_SNE (E (g_)->classname, qstr::empty));
	}
	if (QF (g_) && QF (t0))
	{
		qc::VR_AGT_Remove (Ent (g_));
	}
	// cvar_set("vr_agrunt_freeze", "0");
	bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
	// vr_agk_test_hold = 0;
	G->vr_agk_test_hold = 0.0f;
	// cvar_set("vr_agrunt_test_kind", "0");
	bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
	// vr_agt_player.flags = vr_agt_player.flags - (vr_agt_player.flags & FL_GODMODE);
	t0 = QI (E (G->vr_agt_player)->flags -
	         (float)((int)E (G->vr_agt_player)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	G->vr_agt_player.set (&qfields::flags, QF (t0));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_guard_test.qc:39
void VR_AGGD_Frame ()
{
	QCPP_ENTERF (21621);
	float t7 = F (87733); // (read before written on a path: the VM's slot)
	float drawn, running, n, t0;
	int pl, g_, t1;
	glm::vec3 r, l, fw, at, to, mr, ml;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// pl.flags = pl.flags | FL_GODMODE;
	t1 = QCPP_ADDRESS (pl, fld::flags, 769361);
	QCPP_STOREP (t1, QI ((float)((int)E (pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	// if(vr_aggd_step == 0)
	if (G->vr_aggd_step == 0.0f)
	{
		// cvar_set("vr_agrunt_test_kind", "1"); // (the enforcer)
		bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n1);
		// cvar_set("vr_agrunt_freeze", "1");
		bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n1);
		// vr_agk_test_hold = VR_AGK_AIM + 1;
		G->vr_agk_test_hold = 2.0f;
		// vr_agt_grunt = VR_AGT_Spawn(-1, 160);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (-1.0f, 160.0f);
		// vr_aggd_at = time;
		G->vr_aggd_at = G->time;
		// vr_aggd_step = 1;
		G->vr_aggd_step = 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(!g || g.health <= 0)
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		// VR_AGT_Check("fists' guard: its enforcer gone", FALSE);
		qc::VR_AGT_Check (qstr::fists_guard_its_enforcer_gone, G->cVR_OffHand);
		// VR_AGGD_End(FALSE);
		qc::VR_AGGD_End (G->cVR_OffHand);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// vector r = weapondrawnpose(g, 0, 29);
	r = bi::weapondrawnpose (Ent (g_), 0.0f, 29.0f);
	// vector l = weapondrawnpose(g, 1, 29);
	l = bi::weapondrawnpose (Ent (g_), 1.0f, 29.0f);
	// float drawn = vlen(r) > 0.001 && vlen(l) > 0.001;
	t0 = qbi::vlen (r) > 0.00100000005f;
	if (QI (t0))
	{
		t1 = QI (qbi::vlen (l) > 0.00100000005f);
	}
	drawn = t0 && QF (t1);
	// if(vr_aggd_step == 1)
	if (G->vr_aggd_step == 1.0f)
	{
		// if(drawn && vlen(r - vr_aggd_lastR) < 0.02 && vlen(l - vr_aggd_lastL) < 0.02)
		t0 = drawn != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::vlen (r - G->vr_aggd_lastR) < 0.0199999996f;
		}
		t0 = drawn && t0;
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (l - G->vr_aggd_lastL) < 0.0199999996f);
		}
		if (t0 && QF (t1))
		{
			// vr_aggd_still = vr_aggd_still + 1;
			G->vr_aggd_still = G->vr_aggd_still + 1.0f;
			// else
			// vr_aggd_still = 0;
		}
		else
		{
			G->vr_aggd_still = 0.0f;
			// vr_aggd_lastR = r;
		}
		G->vr_aggd_lastR = r;
		// vr_aggd_lastL = l;
		G->vr_aggd_lastL = l;
		// if(vr_aggd_still >= 20)
		if (G->vr_aggd_still >= 20.0f)
		{
			// vr_aggd_edR = r;
			G->vr_aggd_edR = r;
			// vr_aggd_edL = l;
			G->vr_aggd_edL = l;
			// r, l));
			qc::VR_AGT_Print (game::Str (QI (bi::sprintf (qstr::fists_guard_the_studio_s_aim, r, l).bits ())));
			// cvar_set("vr_agrunt_freeze", "0");
			bi::cvar_set (qstr::vr_agrunt_freeze, qstr::n0);
			// vr_agk_test_hold = 0;
			G->vr_agk_test_hold = 0.0f;
			// makevectors(pl.angles);
			bi::makevectors (E (pl)->angles);
			// vector fw = v_forward;
			fw = G->v_forward;
			// fw_z = 0;
			fw.z = 0.0f;
			// fw = normalize(fw);
			fw = qbi::normalize (fw);
			// traceline(pl.origin, pl.origin + fw * 600, TRUE, pl);
			bi::traceline (E (pl)->origin, E (pl)->origin + (fw * 600.0f), G->TRUE_, Ent (pl));
			// vector at = trace_endpos - fw * 24;
			at = G->trace_endpos - (fw * 24.0f);
			// at_z = g.origin_z;
			at.z = E (g_)->origin.z;
			// setorigin(g, at);
			bi::setorigin (Ent (g_), at);
			// g.angles_y = vectoyaw(pl.origin - at);
			bi::vectoyaw (E (pl)->origin - at);
			QSETF (g_, fld::angles_y, 769466, F (OFS_RETURN));
			// VR_AGT_Hunt(g);
			qc::VR_AGT_Hunt (Ent (g_));
			// vr_aggd_at = time;
			G->vr_aggd_at = G->time;
			// vr_aggd_step = 2;
			G->vr_aggd_step = 2.0f;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// else if(time - vr_aggd_at > 10)
		if ((G->time - G->vr_aggd_at) > 10.0f)
		{
			// VR_AGT_Check("fists' guard: timed out (the studio's view never still)", FALSE);
			qc::VR_AGT_Check (qstr::fists_guard_timed_out_the_studio, G->cVR_OffHand);
			// VR_AGGD_End(FALSE);
			qc::VR_AGGD_End (G->cVR_OffHand);
		}
		// return;
		QCPP_LEAVE ();
		return;
	}
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vector to = pl.origin - g.origin;
	to = E (pl)->origin - E (g_)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// float running = g.frame >= vr_am_f_run && g.frame < vr_am_f_run + 8;
	t0 = E (g_)->frame >= G->vr_am_f_run;
	if (QI (t0))
	{
		t7 = G->vr_am_f_run + 8.0f;
		t1 = QI (E (g_)->frame < t7);
	}
	running = t0 && QF (t1);
	// if(drawn && running && g.vr_agp_runw > 0.95 && g.vr_ag_readyw > 0.74 && !g.vr_ag_act && vlen(to) > 100)
	t0 = drawn && running;
	if (QI (t0))
	{
		t1 = QI (E (g_)->vr_agp_runw > 0.949999988f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_readyw > 0.74000001f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!E (g_)->vr_ag_act);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (qbi::vlen (to) > 100.0f);
	}
	if (t0 && QF (t1))
	{
		// vr_aggd_n = vr_aggd_n + 1;
		G->vr_aggd_n = G->vr_aggd_n + 1.0f;
		// vr_aggd_sumR = vr_aggd_sumR + r;
		G->vr_aggd_sumR = G->vr_aggd_sumR + r;
		// vr_aggd_sumL = vr_aggd_sumL + l;
		G->vr_aggd_sumL = G->vr_aggd_sumL + l;
		// vr_aggd_worst = max(vr_aggd_worst, max(vlen(r - vr_aggd_edR), vlen(l - vr_aggd_edL)));
		t0 = qbi::vlen (r - G->vr_aggd_edR);
		G->vr_aggd_worst = qbi::max_ (G->vr_aggd_worst, qbi::max_ (t0, qbi::vlen (l - G->vr_aggd_edL)));
		// vr_aggd_cross = vr_aggd_cross + (r_y >= l_y);
		G->vr_aggd_cross = G->vr_aggd_cross + (r.y >= l.y);
	}
	// if(vr_aggd_n >= VR_AGGD_N || vlen(to) <= 100)
	t0 = G->vr_aggd_n >= G->VR_ARC_SETTLE_;
	if (!QI (t0))
	{
		t1 = QI (qbi::vlen (to) <= 100.0f);
	}
	if (t0 || QF (t1))
	{
		// float n = max(1, vr_aggd_n);
		n = qbi::max_ (1.0f, G->vr_aggd_n);
		// vector mr = vr_aggd_sumR * (1 / n);
		mr = G->vr_aggd_sumR * (1.0f / n);
		// vector ml = vr_aggd_sumL * (1 / n);
		ml = G->vr_aggd_sumL * (1.0f / n);
		// "%.2f, %.2f (worst frame %.2f)", vr_aggd_n, mr, ml, vlen(mr - vr_aggd_edR), vlen(ml - vr_aggd_edL),
		t0 = qbi::vlen (mr - G->vr_aggd_edR);
		F (OFS_RETURN) = qbi::vlen (ml - G->vr_aggd_edL);
		// vr_aggd_worst));
		qc::VR_AGT_Print (game::Str (QI (
		    bi::sprintf (qstr::fists_guard_the_game_s_running, G->vr_aggd_n, mr, ml, t0, F (OFS_RETURN), G->vr_aggd_worst)
		        .bits ())));
		// VR_AGT_Check(sprintf("fists' guard: sampled running at you (%g of %g frames)", vr_aggd_n, VR_AGGD_N),
		bi::sprintf (qstr::fists_guard_sampled_running_at_you, G->vr_aggd_n, G->VR_ARC_SETTLE_);
		// vr_aggd_n >= VR_AGGD_N);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float (G->vr_aggd_n >= G->VR_ARC_SETTLE_));
		// VR_AGT_Check(sprintf("fists' guard: right hand's mean within 2 of the studio's (%.2f)", vlen(mr - vr_aggd_edR)),
		F (OFS_RETURN) = qbi::vlen (mr - G->vr_aggd_edR);
		bi::sprintf (qstr::fists_guard_right_hand_s_mean, F (OFS_RETURN));
		// vr_aggd_n > 0 && vlen(mr - vr_aggd_edR) < 2);
		t0 = G->vr_aggd_n > 0.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t7 = qbi::vlen (mr - G->vr_aggd_edR) < 2.0f;
		}
		qc::VR_AGT_Check (game::Str (t1), float (t0 && t7));
		// VR_AGT_Check(sprintf("fists' guard: left hand's mean within 2 of the studio's (%.2f)", vlen(ml - vr_aggd_edL)),
		F (OFS_RETURN) = qbi::vlen (ml - G->vr_aggd_edL);
		bi::sprintf (qstr::fists_guard_left_hand_s_mean, F (OFS_RETURN));
		// vr_aggd_n > 0 && vlen(ml - vr_aggd_edL) < 2);
		t0 = G->vr_aggd_n > 0.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t7 = qbi::vlen (ml - G->vr_aggd_edL) < 2.0f;
		}
		qc::VR_AGT_Check (game::Str (t1), float (t0 && t7));
		// VR_AGT_Check(sprintf("fists' guard: every frame within 3 of the studio's (worst %.2f)", vr_aggd_worst),
		bi::sprintf (qstr::fists_guard_every_frame_within_3, G->vr_aggd_worst);
		// vr_aggd_n > 0 && vr_aggd_worst < 3);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((G->vr_aggd_n > 0.0f) && (G->vr_aggd_worst < 3.0f)));
		// VR_AGT_Check(sprintf("fists' guard: hands never crossed (%g frames)", vr_aggd_cross), vr_aggd_n > 0 && vr_aggd_cross == 0);
		bi::sprintf (qstr::fists_guard_hands_never_crossed_g, G->vr_aggd_cross);
		qc::VR_AGT_Check (game::Str (QI (F (OFS_RETURN))), float ((G->vr_aggd_n > 0.0f) && (G->vr_aggd_cross == 0.0f)));
		// VR_AGGD_End(TRUE);
		qc::VR_AGGD_End (G->TRUE_);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(time - vr_aggd_at > 15)
	if ((G->time - G->vr_aggd_at) > 15.0f)
	{
		// VR_AGT_Check(sprintf("fists' guard: timed out (%g frames running at you)", vr_aggd_n), FALSE);
		F (OFS_PARM0) = bi::sprintf (qstr::fists_guard_timed_out_g_frames, G->vr_aggd_n).bits ();
		F (OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL (769631, 2, qct::VR_AGT_Check);
		// VR_AGGD_End(FALSE);
		qc::VR_AGGD_End (G->cVR_OffHand);
	}
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGGD_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGD_End (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGGD_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGGD_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
