// vr_disarmviz_test.cpp -- the game code of QuakeC's vr_disarmviz_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_disarmviz_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DVT_Shot = 21257;
constexpr int VR_DVT_Frame = 21258;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm disarmviz_a_pellet_through_its_weapon {73877}; // "disarmviz: a pellet through its weapon counted"
constexpr game::StrImm disarmviz_a_tug_begun {73875}; // "disarmviz: a tug begun"
constexpr game::StrImm disarmviz_an_active_ragdoll_holding_its {73876}; // "disarmviz: an active ragdoll holding its weapon"
constexpr game::StrImm disarmviz_it_holds_its_weapon {73872}; // "disarmviz: it holds its weapon"
constexpr game::StrImm disarmviz_on_its_weapon_g_the {73878}; // "disarmviz: ... on its weapon (%g), the forearm %.1f units..."
constexpr game::StrImm disarmvizshot_s {73871}; // "disarmvizshot: %s"
constexpr game::StrImm grabmain_nl {59145}; // "+grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59186}; // "-grabmain\n"
constexpr game::StrImm hover {73874}; // "hover"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm ragdoll {59928}; // "ragdoll"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm tug {73441}; // "tug"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_debug_disarm {51810}; // "vr_debug_disarm"
constexpr game::StrImm vr_eyeshot {72741}; // "vr_eyeshot"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm {73873}; // "vr_mock_hand_to main agweaponpalm 0.5 0 either\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_disarmviz_test.qc:17
void VR_DVT_Shot (Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DVT_Shot);
	float t0;
	// cvar_set("vr_eyeshot", "3"); // (with the UI pass: the debug lines are drawn in it)
	bi::cvar_set (qstr::vr_eyeshot, qstr::n3);
	// if(!cvar_hget(cvarh_vr_enabled))
	t0 = qbi::cvar_hget (G->cvarh_vr_enabled);
	if (!QI (t0))
	{
		// localcmd("screenshot\n"); // (the flat view: its overlay's lines)
		bi::localcmd (qstr::screenshot_nl);
	}
	// VR_AGT_Print(sprintf("disarmvizshot: %s", what));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::disarmvizshot_s, what).bits ())));
	// };
}

// vr_disarmviz_test.qc:27
void VR_DVT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DVT_Frame);
	float t, n, nw, t0;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int p, g_;
	glm::vec3 mid, from, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_dvt_t0;
	t = G->time - G->vr_dvt_t0;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_dvt_was = cvar_hget(cvarh_vr_debug_disarm);
		G->vr_dvt_was = qbi::cvar_hget (G->cvarh_vr_debug_disarm);
		// cvar_set("vr_debug_disarm", "2");
		bi::cvar_set (qstr::vr_debug_disarm, qstr::n2);
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		// vr_dvt_home = p.origin;
		G->vr_dvt_home = E (p)->origin;
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 60);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 60.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// g.health = 400;
		Ent (g_).set (&qfields::health, 400.0f);
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(t < 0.4)
		if (t < 0.400000006f)
		{
			// return; // (its arms posed and sent first)
			return;
		}
		// VR_AGT_Check("disarmviz: it holds its weapon", g.vr_ag_prop != world);
		qc::VR_AGT_Check (qstr::disarmviz_it_holds_its_weapon, float (E (g_)->vr_ag_prop != G->world));
		// VR_DVT_Shot("alive");
		qc::VR_DVT_Shot (qstr::alive);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// localcmd("vr_mock_hand_to main agweaponpalm 0.5 0 either\n");
		bi::localcmd (qstr::vr_mock_hand_to_main_agweaponpalm);
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(t < 0.25)
		if (t < 0.25f)
		{
			// return; // (the hand there: a few frames)
			return;
		}
		// VR_DVT_Shot("hover");
		qc::VR_DVT_Shot (qstr::hover);
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(g.vr_ag_tug_pl != p && t < 1)
		if ((E (g_)->vr_ag_tug_pl.ofs () != p) && (t < 1.0f))
		{
			// return;
			return;
		}
		// VR_AGT_Check("disarmviz: a tug begun", g.vr_ag_tug_pl == p);
		qc::VR_AGT_Check (qstr::disarmviz_a_tug_begun, float (E (g_)->vr_ag_tug_pl.ofs () == p));
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// if(t < 0.3 && g.vr_ag_tug_pl == p)
		t0 = t < 0.300000012f;
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_tug_pl.ofs () == p);
		}
		if (t0 && QF (t1))
		{
			// return;
			return;
		}
		// VR_DVT_Shot("tug");
		qc::VR_DVT_Shot (qstr::tug);
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_agt_step == 6)
	if (G->vr_agt_step == 6.0f)
	{
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// if(g.vr_ag_tug_pl == p && t < 1)
		if ((E (g_)->vr_ag_tug_pl.ofs () == p) && (t < 1.0f))
		{
			// return;
			return;
		}
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// VR_Knockdown_Stagger(g, v_forward * -1, 1, 1);
		qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward * -1.0f, 1.0f, 1.0f);
		// vr_agt_step = 7;
		G->vr_agt_step = 7.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// if(!(isragdoll(g) && g.vr_knockdown) && t < 1)
		t0 = bi::isragdoll (Ent (g_));
		t0 = !(t0 && E (g_)->vr_knockdown);
		if (t0 && (t < 1.0f))
		{
			// return;
			return;
		}
		// if(t < 0.3)
		if (t < 0.300000012f)
		{
			// return; // (its ragdoll a few frames on)
			return;
		}
		// VR_AGT_Check("disarmviz: an active ragdoll holding its weapon", isragdoll(g) && g.vr_ag_prop != world);
		t0 = bi::isragdoll (Ent (g_));
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (g_)->vr_ag_prop != G->world);
		}
		qc::VR_AGT_Check (qstr::disarmviz_an_active_ragdoll_holding_its, float (t0 && QF (t1)));
		// if(g.vr_ag_prop)
		if (E (g_)->vr_ag_prop)
		{
			// VR_AG_WeaponLine(g.vr_ag_prop);
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
			mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
			// vector from = p.origin + p.view_ofs;
			from = E (p)->origin + E (p)->view_ofs;
			// float n = vr_ags_hits_w + vr_ags_hits_h;
			n = G->vr_ags_hits_w + G->vr_ags_hits_h;
			// float nw = vr_ags_hits_w;
			nw = G->vr_ags_hits_w;
			// VR_AGS_Shot(p, from, mid + normalize(mid - from) * 16, normalize(mid - from), 1, QVR_AGS_PELLET);
			v0 = qbi::normalize (mid - from) * 16.0f;
			v0 = mid + v0;
			qc::VR_AGS_Shot (Ent (p), from, v0, qbi::normalize (mid - from), 1.0f, qk::QVR_AGS_PELLET);
			// VR_AGT_Check("disarmviz: a pellet through its weapon counted", vr_ags_hits_w + vr_ags_hits_h > n);
			qc::VR_AGT_Check (qstr::disarmviz_a_pellet_through_its_weapon,
			                  float ((G->vr_ags_hits_w + G->vr_ags_hits_h) > n));
			// VR_AGS_HandLine(g, g.vr_ag_prop);
			qc::VR_AGS_HandLine (Ent (g_), E (g_)->vr_ag_prop);
			// vr_ags_hits_w - nw, VR_AG_SegDist(mid, mid, vr_ags_ha, vr_ags_hb)), vr_ags_hits_w > nw);
			t0 = G->vr_ags_hits_w - nw;
			F (OFS_RETURN) = qc::VR_AG_SegDist (mid, mid, G->vr_ags_ha, G->vr_ags_hb);
			bi::sprintf (qstr::disarmviz_on_its_weapon_g_the, t0, F (OFS_RETURN));
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_ags_hits_w > nw));
		}
		// VR_DVT_Shot("ragdoll");
		qc::VR_DVT_Shot (qstr::ragdoll);
		// vr_agt_step = 8;
		G->vr_agt_step = 8.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		return;
	}
	// if(t < 0.1)
	if (t < 0.100000001f)
	{
		// return; // (the eye images taken)
		return;
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// cvar_set("vr_debug_disarm", ftos(vr_dvt_was));
	bi::cvar_set (qstr::vr_debug_disarm, Str (QI (bi::ftos (G->vr_dvt_was).bits ())));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
	Ent (p).set (&qfields::flags, t0);
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DVT_Shot ()
{
	float* const qg = qcvm->globals;
	qc::VR_DVT_Shot (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_DVT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_DVT_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
