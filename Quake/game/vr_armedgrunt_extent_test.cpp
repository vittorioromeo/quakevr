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
	glm::vec3 size;
	// vector size = agweaponextent(w);
	size = bi::agweaponextent (w);
	// return size_y > 1 ? vr_ag_wx_front_x : 0;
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
	float f, b, t0;
	int p, g_, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agxt_keep = cvar_hget(cvarh_vr_gunmodelscale);
		G->vr_agxt_keep = qbi::cvar_hget (G->cvarh_vr_gunmodelscale);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (13.0f, 60.0f);
		// vr_agxt_until = time + 5;
		G->vr_agxt_until = G->time + 5.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!(g.takedamage && g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && weapondrawnpose(g.vr_ag_prop, 0, 31) != '0 0 0'))
		t0 = E (g_)->takedamage;
		t1 = E (g_)->vr_ag_prop.ofs ();
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (qvne (bi::weapondrawnpose (E (g_)->vr_ag_prop, 0.0f, 31.0f), glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		if (!(t0 && QF (t1)))
		{
			// if(time > vr_agxt_until)
			if (G->time > G->vr_agxt_until)
			{
				// VR_AGT_Check("extent: timed out (no sword drawn)", FALSE);
				qc::VR_AGT_Check (qstr::extent_timed_out_no_sword_drawn, 0.0f);
				// vr_agt_step = 4;
				G->vr_agt_step = 4.0f;
			}
			// return;
			return;
		}
		// vr_agxt_front = VR_AGXT_Front(g.vr_ag_prop);
		G->vr_agxt_front = qc::VR_AGXT_Front (E (g_)->vr_ag_prop);
		// VR_AGT_Check(sprintf("extent: the sword's front end %g units along it", vr_agxt_front), vr_agxt_front > 4);
		bi::sprintf (qstr::extent_the_sword_s_front_end, G->vr_agxt_front);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agxt_front > 4.0f));
		// cvar_set("vr_gunmodelscale", ftos(vr_agxt_keep * 1.5));
		bi::cvar_set (qstr::vr_gunmodelscale, Str (QI (bi::ftos (G->vr_agxt_keep * 1.5f).bits ())));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// float f = VR_AGXT_Front(g.vr_ag_prop);
		f = qc::VR_AGXT_Front (E (g_)->vr_ag_prop);
		// vr_agxt_front, vr_agxt_front * 1.5), fabs(f - vr_agxt_front * 1.5) < vr_agxt_front * 0.1);
		bi::sprintf (qstr::extent_vr_gunmodelscale_x1_5_mid, f, G->vr_agxt_front, G->vr_agxt_front * 1.5f);
		F (OFS_PARM0) = f - (G->vr_agxt_front * 1.5f);
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (721801, 1, 37); // fabs
		qc::VR_AGT_Check (Str (QI (t0)), float (F (OFS_RETURN) < (G->vr_agxt_front * 0.100000001f)));
		// cvar_set("vr_gunmodelscale", ftos(vr_agxt_keep));
		bi::cvar_set (qstr::vr_gunmodelscale, Str (QI (bi::ftos (G->vr_agxt_keep).bits ())));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// float b = VR_AGXT_Front(g.vr_ag_prop);
		b = qc::VR_AGXT_Front (E (g_)->vr_ag_prop);
		// VR_AGT_Check(sprintf("extent: vr_gunmodelscale put back, its front end %g (expected %g)", b, vr_agxt_front),
		bi::sprintf (qstr::extent_vr_gunmodelscale_put_back_its, b, G->vr_agxt_front);
		// fabs(b - vr_agxt_front) < 0.01);
		t0 = F (OFS_RETURN);
		t1 = QI (qbi::fabs (b - G->vr_agxt_front) < 0.00999999978f);
		qc::VR_AGT_Check (Str (QI (t0)), QF (t1));
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// cvar_set("vr_gunmodelscale", ftos(vr_agxt_keep));
	bi::cvar_set (qstr::vr_gunmodelscale, Str (QI (bi::ftos (G->vr_agxt_keep).bits ())));
	// if(g)
	if (g_)
	{
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
	}
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGXT_Front ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGXT_Front (Ent (I (OFS_PARM0)));
}
void VR_AGXT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGXT_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
