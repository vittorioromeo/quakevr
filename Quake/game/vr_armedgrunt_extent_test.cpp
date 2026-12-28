// vr_armedgrunt_extent_test.cpp -- the game code of QuakeC's vr_armedgrunt_extent_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_extent_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGXT_Front = 21034;
constexpr int VR_AGXT_Frame = 21035;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm extent_the_sword_s_front_end {73106}; // "extent: the sword's front end %g units along it"
constexpr game::StrImm extent_timed_out_no_sword_drawn {73105}; // "extent: timed out (no sword drawn)"
constexpr game::StrImm extent_vr_gunmodelscale_put_back_its {73108}; // "extent: vr_gunmodelscale put back, its front end %g (expe..."
constexpr game::StrImm extent_vr_gunmodelscale_x1_5_mid {73107}; // "extent: vr_gunmodelscale x1.5 mid-map, its front end %g (..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_gunmodelscale {52413}; // "vr_gunmodelscale"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_extent_test.qc:16
float VR_AGXT_Front (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGXT_Front);
	float ternary;
	glm::vec3 size = bi::agweaponextent (w);
	if (size.y > 1.0f)
	{
		ternary = G->vr_ag_wx_front.x;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_armedgrunt_extent_test.qc:22
void VR_AGXT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGXT_Frame);
	float t0;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_Clear ();
		G->vr_agxt_keep = qbi::cvar_hget (G->cvarh_vr_gunmodelscale);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SWORD, 60.0f);
		G->vr_agxt_until = G->time + 5.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		t0 = E (g_)->takedamage;
		int t1 = E (g_)->vr_ag_prop.ofs ();
		if (!(t0 && QF (t1) && (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f) &&
		      qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			if (G->time > G->vr_agxt_until)
			{
				qc::VR_AGT_Check (qstr::extent_timed_out_no_sword_drawn, 0.0f);
				G->vr_agt_step = 4.0f;
			}
			return;
		}
		G->vr_agxt_front = qc::VR_AGXT_Front (E (g_)->vr_ag_prop);
		bi::sprintf (qstr::extent_the_sword_s_front_end, G->vr_agxt_front);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agxt_front > 4.0f));
		bi::cvar_set (qstr::vr_gunmodelscale, Str (QI (bi::ftos (G->vr_agxt_keep * 1.5f).bits ())));
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		float f = qc::VR_AGXT_Front (E (g_)->vr_ag_prop);
		bi::sprintf (qstr::extent_vr_gunmodelscale_x1_5_mid, f, G->vr_agxt_front, G->vr_agxt_front * 1.5f);
		F (OFS_PARM0) = f - (G->vr_agxt_front * 1.5f);
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (721801, 1, 37); // fabs
		qc::VR_AGT_Check (Str (QI (t0)), float (F (OFS_RETURN) < (G->vr_agxt_front * 0.100000001f)));
		bi::cvar_set (qstr::vr_gunmodelscale, Str (QI (bi::ftos (G->vr_agxt_keep).bits ())));
		G->vr_agt_step = 3.0f;
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		float b = qc::VR_AGXT_Front (E (g_)->vr_ag_prop);
		bi::sprintf (qstr::extent_vr_gunmodelscale_put_back_its, b, G->vr_agxt_front);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), qbi::fabs (b - G->vr_agxt_front) < 0.00999999978f);
		G->vr_agt_step = 4.0f;
		return;
	}
	bi::cvar_set (qstr::vr_gunmodelscale, Str (QI (bi::ftos (G->vr_agxt_keep).bits ())));
	if (g_)
	{
		qc::VR_AGT_Remove (Ent (g_));
	}
	G->vr_agt_grunt = G->world;
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
