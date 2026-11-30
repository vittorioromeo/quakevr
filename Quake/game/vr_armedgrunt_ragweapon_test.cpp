// vr_armedgrunt_ragweapon_test.cpp -- the game code of QuakeC's vr_armedgrunt_ragweapon_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_ragweapon_test.h"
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
constexpr int strcat = 9630;
constexpr int cvar_set = 49;
constexpr int localcmd = 39;
constexpr int ftos = 23;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int ragdollshovetopple = 161;
constexpr int sprintf = 65;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRW_Cases = 21201;
constexpr int VR_AGRW_Name = 21202;
constexpr int VR_AGRW_Frame = 21203;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_ragweapon_test.qc:25
float VR_AGRW_Cases ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRW_Cases, 2);
	float ternary;
	bool t0;
	// float() VR_AGRW_Cases = { return cvar_hget(cvarh_vr_agknight) ? 6 : 4; }; // (the knight's with vr_agknight: kind 2, a sword)
	t0 = qbi::cvar_hget(G->cvarh_vr_agknight) != 0.0f;
	if (t0)
	{
		ternary = 6.0f;
		return ternary;
	}
	ternary = 4.0f;
	return ternary;
}

// vr_armedgrunt_ragweapon_test.qc:28
int VR_AGRW_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRW_Name, 2);
	float t0;
	int ternary, ternary_77501, ternary_77502;
	// return strcat(floor(c / 2) == 0 ? "grunt" : floor(c / 2) == 1 ? "enforcer" : "knight", (c & 1) ? " topple" : " stagger");
	t0 = qbi::floor(c / 2.0f) == 0.0f;
	if (QI(t0))
	{
		ternary = QSTR(55662, "grunt");
	}
	else
	{
		t0 = qbi::floor(c / 2.0f) == 1.0f;
		if (QI(t0))
		{
			ternary_77501 = QSTR(55673, "enforcer");
		}
		else
		{
			ternary_77501 = QSTR(55675, "knight");
		}
		ternary = ternary_77501;
	}
	if ((float)((int)c & (int)1.0f) != 0.0f)
	{
		ternary_77502 = QSTR(73761, " topple");
	}
	else
	{
		ternary_77502 = QSTR(73762, " stagger");
	}
	return QBUILTINI(qb::strcat, ternary, ternary_77502);
}

// vr_armedgrunt_ragweapon_test.qc:33
void VR_AGRW_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRW_Frame, 4);
	float ternary, t, t0;
	int p, g_, name, why, ternary_77508;
	glm::vec3 back;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agrw_case == 0)
		if (G->vr_agrw_case == 0.0f)
		{
			// vr_agrw_home = p.origin;
			G->vr_agrw_home = E(p)->origin;
			// vr_agrw_kind0 = cvar_hget(cvarh_vr_agrunt_test_kind);
			G->vr_agrw_kind0 = qbi::cvar_hget(G->cvarh_vr_agrunt_test_kind);
			// vr_agrw_keep = cvar_hget(cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agrw_keep = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_keep_impact);
			// vr_agrw_check = cvar_hget(cvarh_vr_agrunt_ragweapon_check);
			G->vr_agrw_check = qbi::cvar_hget(G->cvarh_vr_agrunt_ragweapon_check);
			// cvar_set("vr_agrunt_fall_keep_impact", "100");
			QBUILTIN(qb::cvar_set, QSTR(51279, "vr_agrunt_fall_keep_impact"), QSTR(61166, "100"));
			// if(!vr_agrw_check)
			if (!QI(G->vr_agrw_check))
			{
				// cvar_set("vr_agrunt_ragweapon_check", "1");
				QBUILTIN(qb::cvar_set, QSTR(51361, "vr_agrunt_ragweapon_check"), QSTR(54853, "1"));
			}
			// if(vr_agrw_case >= VR_AGRW_Cases())
		}
		F(OFS_RETURN) = qc::VR_AGRW_Cases();
		if (G->vr_agrw_case >= F(OFS_RETURN))
		{
			// localcmd("vr_agrunt_ragweapon_err done\n");
			QBUILTIN(qb::localcmd, QSTR(73763, "vr_agrunt_ragweapon_err done\n"));
			// cvar_set("vr_agrunt_test_kind", ftos(vr_agrw_kind0));
			QBUILTIN(qb::ftos, G->vr_agrw_kind0);
			QBUILTIN(qb::cvar_set, QSTR(51443, "vr_agrunt_test_kind"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_fall_keep_impact", ftos(vr_agrw_keep));
			QBUILTIN(qb::ftos, G->vr_agrw_keep);
			QBUILTIN(qb::cvar_set, QSTR(51279, "vr_agrunt_fall_keep_impact"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_ragweapon_check", ftos(vr_agrw_check));
			QBUILTIN(qb::ftos, G->vr_agrw_check);
			QBUILTIN(qb::cvar_set, QSTR(51361, "vr_agrunt_ragweapon_check"), F(OFS_RETURN));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// vr_agrw_case = 0;
			G->vr_agrw_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			return;
		}
		// cvar_set("vr_agrunt_test_kind", ftos(floor(vr_agrw_case / 2)));
		QBUILTIN(qb::ftos, qbi::floor(G->vr_agrw_case / 2.0f));
		QBUILTIN(qb::cvar_set, QSTR(51443, "vr_agrunt_test_kind"), F(OFS_RETURN));
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// setorigin(p, vr_agrw_home);
		QBUILTIN(qb::setorigin, p, G->vr_agrw_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(vr_agrw_case >= 4 ? WID_SWORD : WID_SHOTGUN, 80);
		if (G->vr_agrw_case >= 4.0f)
		{
			ternary = 13.0f;
		}
		else
		{
			ternary = 4.0f;
		}
		I(OFS_RETURN) = qc::VR_AGT_Spawn(ternary, 80.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// g.health = 400; // (a landing's impact damage never kills it)
		Ent (g_).set (&qfields::health, 400.0f);
		// vr_agrw_t0 = time;
		G->vr_agrw_t0 = G->time;
		// vr_agrw_down = 0;
		G->vr_agrw_down = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// string name = VR_AGRW_Name(vr_agrw_case);
	name = qc::VR_AGRW_Name(G->vr_agrw_case);
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agrw_t0 + 0.3)
		if (!E(g_)->takedamage || G->time < (G->vr_agrw_t0 + 0.300000012f))
		{
			// return; // (its arms posed and sent first)
			return;
		}
		// localcmd("vr_agrunt_ragweapon_err clear\n");
		QBUILTIN(qb::localcmd, QSTR(73764, "vr_agrunt_ragweapon_err clear\n"));
		// makevectors('0 1 0' * g.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// vector back = v_forward * -1;
		back = G->v_forward * -1.0f;
		// if(vr_agrw_case & 1)
		if ((float)((int)G->vr_agrw_case & (int)1.0f) != 0.0f)
		{
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start(g_);
			// ragdollshovetopple(g, back, 1, FALSE, 40);
			QBUILTIN(qb::ragdollshovetopple, g_, back, 1.0f, G->cVR_OffHand, 40.0f);
			// else
			// VR_Knockdown_Stagger(g, back, 1, 1);
		}
		else
		{
			qc::VR_Knockdown_Stagger(g_, back, 1.0f, 1.0f);
			// vr_agrw_t0 = time;
		}
		G->vr_agrw_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float t = time - vr_agrw_t0;
	t = G->time - G->vr_agrw_t0;
	// if(g.vr_knockdown)
	if (E(g_)->vr_knockdown != 0.0f)
	{
		// vr_agrw_down = 1;
		G->vr_agrw_down = 1.0f;
	}
	// string why = "";
	why = QSTR(53425, "");
	// if(!g.vr_ag_prop)
	if (!E(g_)->vr_ag_prop)
	{
		// why = "it dropped its weapon";
		why = QSTR(72998, "it dropped its weapon");
		// else if(!vr_agrw_down && t > 1)
	}
	else if ((!G->vr_agrw_down) && (t > 1.0f))
	{
		// why = "never became a ragdoll";
		why = QSTR(73765, "never became a ragdoll");
		// else if(t > 15)
	}
	else if (t > 15.0f)
	{
		// why = "timed out (still down 15 s on)";
		why = QSTR(73766, "timed out (still down 15 s on)");
	}
	// if(why != "")
	if (QI(QCPP_SNE(why, QSTR(53425, ""))))
	{
		// VR_AGT_Check(sprintf("ragweapon %s: %s:", name, why), FALSE);
		F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(73767, "ragweapon %s: %s:"), name, why);
		F(OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL(739148, 2, qct::VR_AGT_Check);
		// else if(!vr_agrw_down || g.vr_knockdown)
	}
	else
	{
		if ((!G->vr_agrw_down) || E(g_)->vr_knockdown)
		{
			// return; // (staggering, down or getting up)
			return;
		}
		// VR_AGT_Print(sprintf("ragweapon %s: up again after %.2f s", name, t));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73768, "ragweapon %s: up again after %.2f s"), name, t)));
		// localcmd(sprintf("vr_agrunt_ragweapon_err \"%s\"%s\n", name, why != "" ? " -1" : "")); // (-1: counted failed)
	}
	if (QI(QCPP_SNE(why, QSTR(53425, ""))))
	{
		ternary_77508 = QSTR(73770, " -1");
	}
	else
	{
		ternary_77508 = QSTR(53425, "");
	}
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73769, "vr_agrunt_ragweapon_err \"%s\"%s\n"), name, ternary_77508));
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove(g_);
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_agrw_case = vr_agrw_case + 1;
	G->vr_agrw_case = G->vr_agrw_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGRW_Cases ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGRW_Cases ();
}
void VR_AGRW_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGRW_Name (F(OFS_PARM0));
}
void VR_AGRW_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGRW_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
