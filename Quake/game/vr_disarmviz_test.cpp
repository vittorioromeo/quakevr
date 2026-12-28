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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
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
	// (with the UI pass: the debug lines are drawn in it)
	bi::cvar_set (qstr::vr_eyeshot, qstr::n3);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_enabled)))
	{
		// (the flat view: its overlay's lines)
		bi::localcmd (qstr::screenshot_nl);
	}
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::disarmvizshot_s, what).bits ())));
}

// vr_disarmviz_test.qc:27
void VR_DVT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DVT_Frame);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float t = G->time - G->vr_dvt_t0;
	if (G->vr_agt_step == 0.0f)
	{
		G->vr_dvt_was = qbi::cvar_hget (G->cvarh_vr_debug_disarm);
		bi::cvar_set (qstr::vr_debug_disarm, qstr::n2);
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		G->vr_dvt_home = E (p)->origin;
		int t90 = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		Ent (g_).set (&qfields::health, 400.0f);
		G->vr_dvt_t0 = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (t < 0.400000006f)
		{
			// (its arms posed and sent first)
			return;
		}
		qc::VR_AGT_Check (qstr::disarmviz_it_holds_its_weapon, float (E (g_)->vr_ag_prop != G->world));
		qc::VR_DVT_Shot (qstr::alive);
		G->vr_agt_step = 2.0f;
		G->vr_dvt_t0 = G->time;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		bi::localcmd (qstr::vr_mock_hand_to_main_agweaponpalm);
		G->vr_agt_step = 3.0f;
		G->vr_dvt_t0 = G->time;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if (t < 0.25f)
		{
			// (the hand there: a few frames)
			return;
		}
		qc::VR_DVT_Shot (qstr::hover);
		bi::localcmd (qstr::grabmain_nl);
		// (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		G->vr_agt_step = 4.0f;
		G->vr_dvt_t0 = G->time;
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		if ((E (g_)->vr_ag_tug_pl.ofs () != p) && (t < 1.0f))
		{
			return;
		}
		qc::VR_AGT_Check (qstr::disarmviz_a_tug_begun, float (E (g_)->vr_ag_tug_pl.ofs () == p));
		G->vr_agt_step = 5.0f;
		G->vr_dvt_t0 = G->time;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		if ((t < 0.300000012f) && (E (g_)->vr_ag_tug_pl.ofs () == p))
		{
			return;
		}
		qc::VR_DVT_Shot (qstr::tug);
		G->vr_agt_step = 6.0f;
		G->vr_dvt_t0 = G->time;
		return;
	}
	if (G->vr_agt_step == 6.0f)
	{
		bi::localcmd (qstr::grabmain_nl_2);
		if ((E (g_)->vr_ag_tug_pl.ofs () == p) && (t < 1.0f))
		{
			return;
		}
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward * -1.0f, 1.0f, 1.0f);
		G->vr_agt_step = 7.0f;
		G->vr_dvt_t0 = G->time;
		return;
	}
	if (G->vr_agt_step == 7.0f)
	{
		if (!(bi::isragdoll (Ent (g_)) && E (g_)->vr_knockdown) && (t < 1.0f))
		{
			return;
		}
		if (t < 0.300000012f)
		{
			// (its ragdoll a few frames on)
			return;
		}
		float t0 = bi::isragdoll (Ent (g_));
		qc::VR_AGT_Check (qstr::disarmviz_an_active_ragdoll_holding_its,
		                  float (t0 && (t0 != 0.0f) && (E (g_)->vr_ag_prop != G->world)));
		if (E (g_)->vr_ag_prop)
		{
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			glm::vec3 mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
			glm::vec3 from = E (p)->origin + E (p)->view_ofs;
			float n = G->vr_ags_hits_w + G->vr_ags_hits_h;
			float nw = G->vr_ags_hits_w;
			qc::VR_AGS_Shot (Ent (p),
			                 from,
			                 mid + (qbi::normalize (mid - from) * 16.0f),
			                 qbi::normalize (mid - from),
			                 1.0f,
			                 qk::QVR_AGS_PELLET);
			qc::VR_AGT_Check (qstr::disarmviz_a_pellet_through_its_weapon,
			                  float ((G->vr_ags_hits_w + G->vr_ags_hits_h) > n));
			qc::VR_AGS_HandLine (Ent (g_), E (g_)->vr_ag_prop);
			t0 = G->vr_ags_hits_w - nw;
			F (OFS_RETURN) = qc::VR_AG_SegDist (mid, mid, G->vr_ags_ha, G->vr_ags_hb);
			bi::sprintf (qstr::disarmviz_on_its_weapon_g_the, t0, F (OFS_RETURN));
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_ags_hits_w > nw));
		}
		qc::VR_DVT_Shot (qstr::ragdoll);
		G->vr_agt_step = 8.0f;
		G->vr_dvt_t0 = G->time;
		return;
	}
	if (t < 0.100000001f)
	{
		// (the eye images taken)
		return;
	}
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	bi::cvar_set (qstr::vr_debug_disarm, Str (QI (bi::ftos (G->vr_dvt_was).bits ())));
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	G->vr_agt_step = 0.0f;
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
