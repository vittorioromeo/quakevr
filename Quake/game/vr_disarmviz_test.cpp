// vr_disarmviz_test.cpp -- the game code of QuakeC's vr_disarmviz_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int flags = 76;
constexpr int health = 48;
constexpr int mainhand_lastgrabtime = 568;
constexpr int mainhand_lastreleasetime = 570;
} // namespace fld
namespace qb
{
constexpr int cvar_set = 49;
constexpr int localcmd = 39;
constexpr int sprintf = 65;
constexpr int makevectors = 2;
constexpr int isragdoll = 149;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// vr_disarmviz_test.qc:17
void VR_DVT_Shot (int what)
{
	QCPP_ENTERF(21257, 3);
	float t0;
	// cvar_set("vr_eyeshot", "3"); // (with the UI pass: the debug lines are drawn in it)
	QBUILTIN(qb::cvar_set, QSTR(72741, "vr_eyeshot"), QSTR(54890, "3"));
	// if(!cvar_hget(cvarh_vr_enabled))
	t0 = qbi::cvar_hget(G->cvarh_vr_enabled);
	if (!QI(t0))
	{
		// localcmd("screenshot\n"); // (the flat view: its overlay's lines)
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
	}
	// VR_AGT_Print(sprintf("disarmvizshot: %s", what));
	qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73871, "disarmvizshot: %s"), what)));
	// };
	QCPP_LEAVE(); return;
}

// vr_disarmviz_test.qc:27
void VR_DVT_Frame ()
{
	QCPP_ENTERF(21258, 5);
	float t, n, nw, t0;
	int t1 = I(87717); // (read before written on a path: the VM's slot)
	int p, g_;
	glm::vec3 mid, from, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// float t = time - vr_dvt_t0;
	t = G->time - G->vr_dvt_t0;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_dvt_was = cvar_hget(cvarh_vr_debug_disarm);
		G->vr_dvt_was = qbi::cvar_hget(G->cvarh_vr_debug_disarm);
		// cvar_set("vr_debug_disarm", "2");
		QBUILTIN(qb::cvar_set, QSTR(51810, "vr_debug_disarm"), QSTR(54925, "2"));
		// p.flags = p.flags | FL_NOTARGET;
		QSETF(p, fld::flags, 742932, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_dvt_home = p.origin;
		G->vr_dvt_home = E(p)->origin;
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 60);
		I(OFS_RETURN) = qc::VR_AGT_Spawn(4.0f, 60.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = I(OFS_RETURN);
		// g.health = 400;
		QSETF(g_, fld::health, 742940, 400.0f);
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(t < 0.4)
		if (t < 0.400000006f)
		{
			// return; // (its arms posed and sent first)
			QCPP_LEAVE(); return;
		}
		// VR_AGT_Check("disarmviz: it holds its weapon", g.vr_ag_prop != world);
		qc::VR_AGT_Check(QSTR(73872, "disarmviz: it holds its weapon"), float(E(g_)->vr_ag_prop != G->world));
		// VR_DVT_Shot("alive");
		qc::VR_DVT_Shot(QSTR(56219, "alive"));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// localcmd("vr_mock_hand_to main agweaponpalm 0.5 0 either\n");
		QBUILTIN(qb::localcmd, QSTR(73873, "vr_mock_hand_to main agweaponpalm 0.5 0 either\n"));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(t < 0.25)
		if (t < 0.25f)
		{
			// return; // (the hand there: a few frames)
			QCPP_LEAVE(); return;
		}
		// VR_DVT_Shot("hover");
		qc::VR_DVT_Shot(QSTR(73874, "hover"));
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		QSETF(p, fld::mainhand_lastgrabtime, 742976, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		QSETF(p, fld::mainhand_lastreleasetime, 742979, G->time - 1.0f);
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(g.vr_ag_tug_pl != p && t < 1)
		if ((E(g_)->vr_ag_tug_pl != p) && (t < 1.0f))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGT_Check("disarmviz: a tug begun", g.vr_ag_tug_pl == p);
		qc::VR_AGT_Check(QSTR(73875, "disarmviz: a tug begun"), float(E(g_)->vr_ag_tug_pl == p));
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// if(t < 0.3 && g.vr_ag_tug_pl == p)
		t0 = t < 0.300000012f;
		if (QI(t0))
		{
			t1 = QI(E(g_)->vr_ag_tug_pl == p);
		}
		if (t0 && QF(t1))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_DVT_Shot("tug");
		qc::VR_DVT_Shot(QSTR(73441, "tug"));
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 6)
	if (G->vr_agt_step == 6.0f)
	{
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// if(g.vr_ag_tug_pl == p && t < 1)
		if ((E(g_)->vr_ag_tug_pl == p) && (t < 1.0f))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// makevectors('0 1 0' * g.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// VR_Knockdown_Stagger(g, v_forward * -1, 1, 1);
		qc::VR_Knockdown_Stagger(g_, G->v_forward * -1.0f, 1.0f, 1.0f);
		// vr_agt_step = 7;
		G->vr_agt_step = 7.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// if(!(isragdoll(g) && g.vr_knockdown) && t < 1)
		t0 = QBUILTINF(qb::isragdoll, g_);
		t0 = !(t0 && E(g_)->vr_knockdown);
		if (t0 && (t < 1.0f))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(t < 0.3)
		if (t < 0.300000012f)
		{
			// return; // (its ragdoll a few frames on)
			QCPP_LEAVE(); return;
		}
		// VR_AGT_Check("disarmviz: an active ragdoll holding its weapon", isragdoll(g) && g.vr_ag_prop != world);
		t0 = QBUILTINF(qb::isragdoll, g_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(g_)->vr_ag_prop != G->world);
		}
		qc::VR_AGT_Check(QSTR(73876, "disarmviz: an active ragdoll holding its weapon"), float(t0 && QF(t1)));
		// if(g.vr_ag_prop)
		if (E(g_)->vr_ag_prop)
		{
			// VR_AG_WeaponLine(g.vr_ag_prop);
			qc::VR_AG_WeaponLine(QI(QF(E(g_)->vr_ag_prop)));
			// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
			mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
			// vector from = p.origin + p.view_ofs;
			from = E(p)->origin + E(p)->view_ofs;
			// float n = vr_ags_hits_w + vr_ags_hits_h;
			n = G->vr_ags_hits_w + G->vr_ags_hits_h;
			// float nw = vr_ags_hits_w;
			nw = G->vr_ags_hits_w;
			// VR_AGS_Shot(p, from, mid + normalize(mid - from) * 16, normalize(mid - from), 1, QVR_AGS_PELLET);
			v0 = qbi::normalize(mid - from) * 16.0f;
			v0 = mid + v0;
			QSETV(OFS_RETURN, qbi::normalize(mid - from));
			qc::VR_AGS_Shot(p, from, v0, QV(OFS_RETURN), 1.0f, G->cVR_OffHand);
			// VR_AGT_Check("disarmviz: a pellet through its weapon counted", vr_ags_hits_w + vr_ags_hits_h > n);
			qc::VR_AGT_Check(QSTR(73877, "disarmviz: a pellet through its weapon counted"), float((G->vr_ags_hits_w + G->vr_ags_hits_h) > n));
			// VR_AGS_HandLine(g, g.vr_ag_prop);
			qc::VR_AGS_HandLine(g_, QI(QF(E(g_)->vr_ag_prop)));
			// vr_ags_hits_w - nw, VR_AG_SegDist(mid, mid, vr_ags_ha, vr_ags_hb)), vr_ags_hits_w > nw);
			t0 = G->vr_ags_hits_w - nw;
			F(OFS_RETURN) = qc::VR_AG_SegDist(mid, mid, G->vr_ags_ha, G->vr_ags_hb);
			QBUILTIN(qb::sprintf, QSTR(73878, "disarmviz: ... on its weapon (%g), the forearm %.1f units fr..."), t0, F(OFS_RETURN));
			qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(G->vr_ags_hits_w > nw));
		}
		// VR_DVT_Shot("ragdoll");
		qc::VR_DVT_Shot(QSTR(59928, "ragdoll"));
		// vr_agt_step = 8;
		G->vr_agt_step = 8.0f;
		// vr_dvt_t0 = time;
		G->vr_dvt_t0 = G->time;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(t < 0.1)
	if (t < 0.100000001f)
	{
		// return; // (the eye images taken)
		QCPP_LEAVE(); return;
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove(g_);
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// cvar_set("vr_debug_disarm", ftos(vr_dvt_was));
	QBUILTIN(qb::ftos, G->vr_dvt_was);
	QBUILTIN(qb::cvar_set, QSTR(51810, "vr_debug_disarm"), F(OFS_RETURN));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	QSETF(p, fld::flags, 743129, t0);
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DVT_Shot ()
{
	float *const qg = qcvm->globals;
	qc::VR_DVT_Shot (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_DVT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DVT_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
