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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRW_Cases = 21201;
constexpr int VR_AGRW_Name = 21202;
constexpr int VR_AGRW_Frame = 21203;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm it_dropped_its_weapon {72998}; // "it dropped its weapon"
constexpr game::StrImm knight {55675}; // "knight"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n1_2 {73770}; // " -1"
constexpr game::StrImm never_became_a_ragdoll {73765}; // "never became a ragdoll"
constexpr game::StrImm ragweapon_s_s {73767}; // "ragweapon %s: %s:"
constexpr game::StrImm ragweapon_s_up_again_after_2f {73768}; // "ragweapon %s: up again after %.2f s"
constexpr game::StrImm stagger {73762}; // " stagger"
constexpr game::StrImm timed_out_still_down_15_s {73766}; // "timed out (still down 15 s on)"
constexpr game::StrImm topple {73761}; // " topple"
constexpr game::StrImm vr_agrunt_fall_keep_impact {51279}; // "vr_agrunt_fall_keep_impact"
constexpr game::StrImm vr_agrunt_ragweapon_check {51361}; // "vr_agrunt_ragweapon_check"
constexpr game::StrImm vr_agrunt_ragweapon_err_clear_nl {73764}; // "vr_agrunt_ragweapon_err clear\n"
constexpr game::StrImm vr_agrunt_ragweapon_err_done_nl {73763}; // "vr_agrunt_ragweapon_err done\n"
constexpr game::StrImm vr_agrunt_ragweapon_err_s_s {73769}; // "vr_agrunt_ragweapon_err \"%s\"%s\n"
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

// vr_armedgrunt_ragweapon_test.qc:25
float VR_AGRW_Cases ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRW_Cases);
	float ternary;
	bool t0;
	// float() VR_AGRW_Cases = { return cvar_hget(cvarh_vr_agknight) ? 6 : 4; }; // (the knight's with vr_agknight: kind 2, a sword)
	t0 = qbi::cvar_hget (G->cvarh_vr_agknight) != 0.0f;
	if (t0)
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
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRW_Name);
	float t0;
	int ternary, ternary_77501, ternary_77502;
	// return strcat(floor(c / 2) == 0 ? "grunt" : floor(c / 2) == 1 ? "enforcer" : "knight", (c & 1) ? " topple" : " stagger");
	t0 = qbi::floor (c / 2.0f) == 0.0f;
	if (QI (t0))
	{
		ternary = qstr::grunt.id ();
	}
	else
	{
		t0 = qbi::floor (c / 2.0f) == 1.0f;
		if (QI (t0))
		{
			ternary_77501 = qstr::enforcer.id ();
		}
		else
		{
			ternary_77501 = qstr::knight.id ();
		}
		ternary = ternary_77501;
	}
	if ((float)((int)c & (int)1.0f) != 0.0f)
	{
		ternary_77502 = qstr::topple.id ();
	}
	else
	{
		ternary_77502 = qstr::stagger.id ();
	}
	return bi::strcat (Str (ternary), Str (ternary_77502));
}

// vr_armedgrunt_ragweapon_test.qc:33
void VR_AGRW_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRW_Frame);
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
			G->vr_agrw_home = E (p)->origin;
			// vr_agrw_kind0 = cvar_hget(cvarh_vr_agrunt_test_kind);
			G->vr_agrw_kind0 = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
			// vr_agrw_keep = cvar_hget(cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agrw_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			// vr_agrw_check = cvar_hget(cvarh_vr_agrunt_ragweapon_check);
			G->vr_agrw_check = qbi::cvar_hget (G->cvarh_vr_agrunt_ragweapon_check);
			// cvar_set("vr_agrunt_fall_keep_impact", "100");
			bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, qstr::n100);
			// if(!vr_agrw_check)
			if (!QI (G->vr_agrw_check))
			{
				// cvar_set("vr_agrunt_ragweapon_check", "1");
				bi::cvar_set (qstr::vr_agrunt_ragweapon_check, qstr::n1);
			}
			// if(vr_agrw_case >= VR_AGRW_Cases())
		}
		F (OFS_RETURN) = qc::VR_AGRW_Cases ();
		if (G->vr_agrw_case >= F (OFS_RETURN))
		{
			// localcmd("vr_agrunt_ragweapon_err done\n");
			bi::localcmd (qstr::vr_agrunt_ragweapon_err_done_nl);
			// cvar_set("vr_agrunt_test_kind", ftos(vr_agrw_kind0));
			bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (G->vr_agrw_kind0).bits ())));
			// cvar_set("vr_agrunt_fall_keep_impact", ftos(vr_agrw_keep));
			bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, Str (QI (bi::ftos (G->vr_agrw_keep).bits ())));
			// cvar_set("vr_agrunt_ragweapon_check", ftos(vr_agrw_check));
			bi::cvar_set (qstr::vr_agrunt_ragweapon_check, Str (QI (bi::ftos (G->vr_agrw_check).bits ())));
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// vr_agrw_case = 0;
			G->vr_agrw_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// cvar_set("vr_agrunt_test_kind", ftos(floor(vr_agrw_case / 2)));
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (qbi::floor (G->vr_agrw_case / 2.0f)).bits ())));
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// setorigin(p, vr_agrw_home);
		bi::setorigin (Ent (p), G->vr_agrw_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(vr_agrw_case >= 4 ? WID_SWORD : WID_SHOTGUN, 80);
		if (G->vr_agrw_case >= 4.0f)
		{
			ternary = 13.0f;
		}
		else
		{
			ternary = 4.0f;
		}
		I (OFS_RETURN) = qc::VR_AGT_Spawn (ternary, 80.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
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
	name = qc::VR_AGRW_Name (G->vr_agrw_case).id ();
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agrw_t0 + 0.3)
		if (!E (g_)->takedamage || G->time < (G->vr_agrw_t0 + 0.300000012f))
		{
			// return; // (its arms posed and sent first)
			return;
		}
		// localcmd("vr_agrunt_ragweapon_err clear\n");
		bi::localcmd (qstr::vr_agrunt_ragweapon_err_clear_nl);
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// vector back = v_forward * -1;
		back = G->v_forward * -1.0f;
		// if(vr_agrw_case & 1)
		if ((float)((int)G->vr_agrw_case & (int)1.0f) != 0.0f)
		{
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start (Ent (g_));
			// ragdollshovetopple(g, back, 1, FALSE, 40);
			bi::ragdollshovetopple (Ent (g_), back, 1.0f, G->cVR_OffHand, 40.0f);
			// else
			// VR_Knockdown_Stagger(g, back, 1, 1);
		}
		else
		{
			qc::VR_Knockdown_Stagger (Ent (g_), back, 1.0f, 1.0f);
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
	if (E (g_)->vr_knockdown != 0.0f)
	{
		// vr_agrw_down = 1;
		G->vr_agrw_down = 1.0f;
	}
	// string why = "";
	why = qstr::empty.id ();
	// if(!g.vr_ag_prop)
	if (!E (g_)->vr_ag_prop)
	{
		// why = "it dropped its weapon";
		why = qstr::it_dropped_its_weapon.id ();
		// else if(!vr_agrw_down && t > 1)
	}
	else if ((!G->vr_agrw_down) && (t > 1.0f))
	{
		// why = "never became a ragdoll";
		why = qstr::never_became_a_ragdoll.id ();
		// else if(t > 15)
	}
	else if (t > 15.0f)
	{
		// why = "timed out (still down 15 s on)";
		why = qstr::timed_out_still_down_15_s.id ();
	}
	// if(why != "")
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		// VR_AGT_Check(sprintf("ragweapon %s: %s:", name, why), FALSE);
		F (OFS_PARM0) = bi::sprintf (qstr::ragweapon_s_s, name, why).bits ();
		F (OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL (739148, 2, qct::VR_AGT_Check);
		// else if(!vr_agrw_down || g.vr_knockdown)
	}
	else
	{
		if ((!G->vr_agrw_down) || E (g_)->vr_knockdown)
		{
			// return; // (staggering, down or getting up)
			return;
		}
		// VR_AGT_Print(sprintf("ragweapon %s: up again after %.2f s", name, t));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ragweapon_s_up_again_after_2f, name, t).bits ())));
		// localcmd(sprintf("vr_agrunt_ragweapon_err \"%s\"%s\n", name, why != "" ? " -1" : "")); // (-1: counted failed)
	}
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		ternary_77508 = qstr::n1_2.id ();
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
	}
	bi::localcmd (bi::sprintf (qstr::vr_agrunt_ragweapon_err_s_s, name, ternary_77508));
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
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
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRW_Cases ();
}
void VR_AGRW_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRW_Name (F (OFS_PARM0)).id ();
}
void VR_AGRW_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRW_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
