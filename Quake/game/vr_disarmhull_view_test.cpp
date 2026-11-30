// vr_disarmhull_view_test.cpp -- the game code of QuakeC's vr_disarmhull_view_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_disarmhull_view_test.h"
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
} // namespace fld
namespace qb
{
constexpr int cvar_set = 49;
constexpr int weapondrawnpose = 95;
constexpr int sprintf = 65;
constexpr int localcmd = 39;
constexpr int ftos = 23;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DHV_Frame = 21256;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_disarmhull_view_test.qc:18
void VR_DHV_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DHV_Frame, 10);
	float t, ternary, ternary_77512, ternary_77513, t0;
	int pl, g_, wn, ternary_77504, p, t1;
	glm::vec3 o, ternary_77509, v0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_dhv_t0;
	t = G->time - G->vr_dhv_t0;
	// pl.flags = pl.flags | FL_GODMODE | FL_NOTARGET;
	t1 = QCPP_ADDRESS(pl, fld::flags, 742774);
	QCPP_STOREP(t1, QI((float)((int)(float)((int)E(pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_dhv_was = cvar_hget(cvarh_vr_debug_disarm);
		G->vr_dhv_was = qbi::cvar_hget(G->cvarh_vr_debug_disarm);
		// cvar_set("vr_debug_disarm", "1");
		QBUILTIN(qb::cvar_set, QSTR(51810, "vr_debug_disarm"), QSTR(54853, "1"));
		// vr_dhv_w = 0;
		G->vr_dhv_w = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// cvar_set("vr_agrunt_freeze", "1");
		QBUILTIN(qb::cvar_set, QSTR(51281, "vr_agrunt_freeze"), QSTR(54853, "1"));
		// vr_agk_test_hold = VR_AGK_AIM + 1;
		G->vr_agk_test_hold = 2.0f;
		// vr_agt_grunt = g = VR_AGT_Spawn(vr_dhv_w ? WID_SWORD : WID_AXE, 48);
		if (G->vr_dhv_w != 0.0f)
		{
			ternary = 13.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		I(OFS_RETURN) = qc::VR_AGT_Spawn(ternary, 48.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// vr_dhv_still = 0;
		G->vr_dhv_still = 0.0f;
		// vr_dhv_last = '0 0 0';
		G->vr_dhv_last = glm::vec3(0.0f, 0.0f, 0.0f);
		// vr_dhv_t0 = time;
		G->vr_dhv_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// string wn = vr_dhv_w ? "Knight's Sword" : "axe";
	if (G->vr_dhv_w != 0.0f)
	{
		ternary_77504 = QSTR(54127, "Knight's Sword");
	}
	else
	{
		ternary_77504 = QSTR(59883, "axe");
	}
	wn = ternary_77504;
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// entity p = g.vr_ag_prop;
		p = E(g_)->vr_ag_prop.ofs ();
		// vector o = p ? weapondrawnpose(p, 0, 30) : '0 0 0';
		if (p)
		{
			v0 = QBUILTINV(qb::weapondrawnpose, p, 0.0f, 30.0f);
			ternary_77509 = v0;
		}
		else
		{
			ternary_77509 = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		o = ternary_77509;
		// vr_dhv_still = (o != '0 0 0' && vlen(o - vr_dhv_last) < 0.05) ? vr_dhv_still + 1 : 0;
		t0 = qvne(o, glm::vec3(0.0f, 0.0f, 0.0f));
		if (QI(t0))
		{
			t1 = QI(qbi::vlen(o - G->vr_dhv_last) < 0.0500000007f);
		}
		if (t0 && QF(t1))
		{
			ternary_77512 = G->vr_dhv_still + 1.0f;
		}
		else
		{
			ternary_77512 = 0.0f;
		}
		G->vr_dhv_still = ternary_77512;
		// vr_dhv_last = o;
		G->vr_dhv_last = o;
		// if(vr_dhv_still < 10)
		if (G->vr_dhv_still < 10.0f)
		{
			// if(t > 10)
			if (t > 10.0f)
			{
				// VR_AGT_Check(sprintf("disarmhullview %s: timed out (its weapon never drawn and still)", wn), FALSE);
				F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(73869, "disarmhullview %s: timed out (its weapon never drawn and sti..."), wn);
				F(OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL(742848, 2, qct::VR_AGT_Check);
				// vr_agt_step = 4;
				G->vr_agt_step = 4.0f;
			}
			// return;
			return;
		}
		// cvar_set("vr_eyeshot", "3"); // (with the UI pass: the debug lines are drawn in it)
		QBUILTIN(qb::cvar_set, QSTR(72741, "vr_eyeshot"), QSTR(54890, "3"));
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// VR_AGT_Print(sprintf("disarmhullview: %s", wn));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73870, "disarmhullview: %s"), wn)));
		// vr_dhv_t0 = time;
		G->vr_dhv_t0 = G->time;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// vr_dhv_still = vr_dhv_still + 1;
		G->vr_dhv_still = G->vr_dhv_still + 1.0f;
		// if(vr_dhv_still < 13)
		if (G->vr_dhv_still < 13.0f)
		{
			// return;
			return;
		}
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// cvar_set("vr_agrunt_freeze", "0");
		QBUILTIN(qb::cvar_set, QSTR(51281, "vr_agrunt_freeze"), QSTR(53525, "0"));
		// vr_agk_test_hold = 0;
		G->vr_agk_test_hold = 0.0f;
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove(g_);
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// vr_dhv_w = vr_dhv_w + 1;
		G->vr_dhv_w = G->vr_dhv_w + 1.0f;
		// vr_agt_step = vr_dhv_w < 2 ? 1 : 5;
		if (G->vr_dhv_w < 2.0f)
		{
			ternary_77513 = 1.0f;
		}
		else
		{
			ternary_77513 = 5.0f;
		}
		G->vr_agt_step = ternary_77513;
		// return;
		return;
	}
	// cvar_set("vr_debug_disarm", ftos(vr_dhv_was));
	QBUILTIN(qb::ftos, G->vr_dhv_was);
	QBUILTIN(qb::cvar_set, QSTR(51810, "vr_debug_disarm"), F(OFS_RETURN));
	// pl.flags = pl.flags - (pl.flags & (FL_GODMODE | FL_NOTARGET));
	t0 = E(pl)->flags - (float)((int)E(pl)->flags & (int)192.0f);
	Ent (pl).set (&qfields::flags, t0);
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_DHV_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DHV_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
