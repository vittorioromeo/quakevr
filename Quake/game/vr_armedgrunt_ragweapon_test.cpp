// vr_armedgrunt_ragweapon_test.cpp -- the game code of QuakeC's vr_armedgrunt_ragweapon_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_ragweapon_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRW_Cases = 21201;
constexpr int VR_AGRW_Name = 21202;
constexpr int VR_AGRW_Frame = 21203;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_ragweapon_test.qc:25
float VR_AGRW_Cases ()
{
	QCPP_FN (VR_AGRW_Cases);
	float ternary;
	// float() VR_AGRW_Cases = { return cvar_hget(cvarh_vr_agknight) ? 6 : 4; }; // (the knight's with vr_agknight: kind 2, a sword)
	if (qbi::cvar_hget (G->cvarh_vr_agknight) != 0.0f)
	{
		ternary = 6.0f;
		return ternary;
	}
	ternary = 4.0f;
	return ternary;
}

// vr_armedgrunt_ragweapon_test.qc:28
Str VR_AGRW_Name (float c)
{
	QCPP_FN (VR_AGRW_Name);
	int ternary, ternary_77501, ternary_77502;
	if (qbi::floor (c / 2.0f) == 0.0f)
	{
		ternary = QS ("grunt").id ();
	}
	else
	{
		if (qbi::floor (c / 2.0f) == 1.0f)
		{
			ternary_77501 = QS ("enforcer").id ();
		}
		else
		{
			ternary_77501 = QS ("knight").id ();
		}
		ternary = ternary_77501;
	}
	if ((float)((int)c & (int)1.0f) != 0.0f)
	{
		ternary_77502 = QS (" topple").id ();
	}
	else
	{
		ternary_77502 = QS (" stagger").id ();
	}
	return bi::strcat (Str (ternary), Str (ternary_77502));
}

// vr_armedgrunt_ragweapon_test.qc:33
void VR_AGRW_Frame ()
{
	QCPP_FN (VR_AGRW_Frame);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_agrw_case == 0.0f)
		{
			G->vr_agrw_home = E (p)->origin;
			G->vr_agrw_kind0 = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
			G->vr_agrw_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agrw_check = qbi::cvar_hget (G->cvarh_vr_agrunt_ragweapon_check);
			bi::cvar_set (QS ("vr_agrunt_fall_keep_impact"), QS ("100"));
			if (!QI (G->vr_agrw_check))
			{
				bi::cvar_set (QS ("vr_agrunt_ragweapon_check"), QS ("1"));
			}
		}
		float t90 = qc::VR_AGRW_Cases ();
		if (G->vr_agrw_case >= t90)
		{
			bi::localcmd (QS ("vr_agrunt_ragweapon_err done\n"));
			bi::cvar_set (QS ("vr_agrunt_test_kind"), Str (QI (bi::ftos (G->vr_agrw_kind0).bits ())));
			bi::cvar_set (QS ("vr_agrunt_fall_keep_impact"), Str (QI (bi::ftos (G->vr_agrw_keep).bits ())));
			bi::cvar_set (QS ("vr_agrunt_ragweapon_check"), Str (QI (bi::ftos (G->vr_agrw_check).bits ())));
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			G->vr_agrw_case = 0.0f;
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		bi::cvar_set (QS ("vr_agrunt_test_kind"), Str (QI (bi::ftos (qbi::floor (G->vr_agrw_case / 2.0f)).bits ())));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		bi::setorigin (Ent (p), G->vr_agrw_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		int t91 = qc::VR_AGT_Spawn (G->vr_agrw_case >= 4.0f ? WID_SWORD : WID_SHOTGUN, 80.0f).ofs ();
		g_ = t91;
		G->vr_agt_grunt = Ent (t91);
		// (a landing's impact damage never kills it)
		Ent (g_).set (&qfields::health, 400.0f);
		G->vr_agrw_t0 = G->time;
		G->vr_agrw_down = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	int name = qc::VR_AGRW_Name (G->vr_agrw_case).id ();
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < (G->vr_agrw_t0 + 0.300000012f))
		{
			// (its arms posed and sent first)
			return;
		}
		bi::localcmd (QS ("vr_agrunt_ragweapon_err clear\n"));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		glm::vec3 back = G->v_forward * -1.0f;
		if ((float)((int)G->vr_agrw_case & (int)1.0f) != 0.0f)
		{
			qc::VR_Knockdown_Start (Ent (g_));
			bi::ragdollshovetopple (Ent (g_), back, 1.0f, 0.0f, 40.0f);
		}
		else
		{
			qc::VR_Knockdown_Stagger (Ent (g_), back, 1.0f, 1.0f);
		}
		G->vr_agrw_t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	float t = G->time - G->vr_agrw_t0;
	if (E (g_)->vr_knockdown != 0.0f)
	{
		G->vr_agrw_down = 1.0f;
	}
	int why = QS ("").id ();
	if (!E (g_)->vr_ag_prop)
	{
		why = QS ("it dropped its weapon").id ();
	}
	else if ((!G->vr_agrw_down) && (t > 1.0f))
	{
		why = QS ("never became a ragdoll").id ();
	}
	else if (t > 15.0f)
	{
		why = QS ("timed out (still down 15 s on)").id ();
	}
	if (QI (QCPP_SNE (why, QS (""))))
	{
		F (OFS_PARM0) = bi::sprintf (QS ("ragweapon %s: %s:"), name, why).bits ();
		F (OFS_PARM1) = 0.0f;
		QCPP_CALL (739148, 2, game::entry<qc::VR_AGT_Check>);
	}
	else
	{
		if ((!G->vr_agrw_down) || E (g_)->vr_knockdown)
		{
			// (staggering, down or getting up)
			return;
		}
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("ragweapon %s: up again after %.2f s"), name, t).bits ())));
		// (-1: counted failed)
	}
	bi::localcmd (bi::sprintf (QS ("vr_agrunt_ragweapon_err \"%s\"%s\n"),
	                           name,
	                           QI (QCPP_SNE (why, QS (""))) ? QS (" -1").id () : QS ("").id ()));
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	G->vr_agrw_case = G->vr_agrw_case + 1.0f;
	G->vr_agt_step = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
