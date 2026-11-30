// vr_armedgrunt_shoveclose_test.cpp -- the game code of QuakeC's vr_armedgrunt_shoveclose_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_shoveclose_test.h"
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
constexpr int angles_y = 20;
constexpr int v_angle_y = 71;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int cvar_set = 49;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int vectoyaw = 12;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGSC_Wid = 21608;
constexpr int VR_AGSC_Dist = 21609;
constexpr int VR_AGSC_Frame = 21610;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_shoveclose_test.qc:34
float VR_AGSC_Wid (float t)
{
	const FnFrame frame (fnum::VR_AGSC_Wid, 3);
	float w;
	// float w = t & 3;
	w = (float)((int)t & (int)3.0f);
	// if(w == 0) { return WID_SHOTGUN; }
	if (w == 0.0f)
	{
		return 4.0f;
	}
	// if(w == 1) { return WID_NAILPISTOL; }
	if (w == 1.0f)
	{
		return 29.0f;
	}
	// if(w == 2) { return WID_NAILGUN; }
	if (w == 2.0f)
	{
		return 6.0f;
	}
	// return WID_ENFRIFLE;
	return 16.0f;
}

// vr_armedgrunt_shoveclose_test.qc:44
float VR_AGSC_Dist (int a, int b)
{
	const FnFrame frame (fnum::VR_AGSC_Dist, 6);
	glm::vec3 to;
	// vector to = a.origin - b.origin;
	to = E(a)->origin - E(b)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// return vlen(to);
	return qbi::vlen(to);
}

// vr_armedgrunt_shoveclose_test.qc:51
void VR_AGSC_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGSC_Frame, 12);
	float t3 = F(87733); // (read before written on a path: the VM's slot)
	float nearOk, wid, reach, close, d, t, dNow, shoved, backs, ins, done, ok, t1;
	int pl, g_, ternary, what, ternary_77518, ternary_77519, ternary_77520, ternary_77521, t2;
	glm::vec3 at;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// pl.flags = pl.flags | FL_GODMODE;
	Ent (pl).set (&qfields::flags, (float)((int)E(pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// if(vr_agsc_trial == 0 && vr_agsc_step == 0 && !vr_agsc_yaw)
	t1 = (G->vr_agsc_trial == 0.0f) && (G->vr_agsc_step == 0.0f);
	t2 = QI(!G->vr_agsc_yaw);
	if (t1 && QF(t2))
	{
		// vr_agsc_home = pl.origin;
		G->vr_agsc_home = E(pl)->origin;
		// vr_agsc_yaw = pl.angles_y + 0.001;
		G->vr_agsc_yaw = E(pl)->angles.y + 0.00100000005f;
	}
	// if(vr_agsc_trial >= VR_AGSC_N)
	if (G->vr_agsc_trial >= G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
	{
		// float nearOk = vr_agsc_near_ok >= 0.75 * vr_agsc_near_n;
		nearOk = G->vr_agsc_near_ok >= (0.75f * G->vr_agsc_near_n);
		// "step-ins):", vr_agsc_near_ok, vr_agsc_near_n, vr_agsc_stepins), vr_agsc_near_n > 0 && nearOk);
		QBUILTIN(qb::sprintf, QSTR(75236, "shove close: near (in reach, just beyond): %g of %g shoved w..."), G->vr_agsc_near_ok, G->vr_agsc_near_n, G->vr_agsc_stepins);
		qc::VR_AGT_Check(QI(F(OFS_RETURN)), float((G->vr_agsc_near_n > 0.0f) && nearOk));
		// "shoved:", vr_agsc_band_ok, vr_agsc_band_n, vr_agsc_band_shoved),
		QBUILTIN(qb::sprintf, QSTR(75237, "shove close: band (beyond the step-in, inside its least dist..."), G->vr_agsc_band_ok, G->vr_agsc_band_n, G->vr_agsc_band_shoved);
		// vr_agsc_band_n > 0 && vr_agsc_band_ok >= 0.75 * vr_agsc_band_n && vr_agsc_band_shoved == 0);
		t1 = G->vr_agsc_band_n > 0.0f;
		t2 = QI(F(OFS_RETURN));
		if (QI(t1))
		{
			t3 = G->vr_agsc_band_ok >= (0.75f * G->vr_agsc_band_n);
		}
		t1 = t1 && t3;
		qc::VR_AGT_Check(t2, float(t1 && (G->vr_agsc_band_shoved == 0.0f)));
		// VR_AGT_Check(sprintf("shove close: far: %g of %g as before (no step-ins, no shove):", vr_agsc_far_ok, vr_agsc_far_n),
		QBUILTIN(qb::sprintf, QSTR(75238, "shove close: far: %g of %g as before (no step-ins, no shove)..."), G->vr_agsc_far_ok, G->vr_agsc_far_n);
		// vr_agsc_far_n > 0 && vr_agsc_far_ok == vr_agsc_far_n);
		t1 = (G->vr_agsc_far_n > 0.0f) && (G->vr_agsc_far_ok == G->vr_agsc_far_n);
		qc::VR_AGT_Check(QI(F(OFS_RETURN)), t1);
		// if(g && g.classname != "") { VR_AGT_Remove(g); }
		if (g_)
		{
			t1 = QCPP_SNE(E(g_)->classname, QSTR(53425, ""));
		}
		if (QF(g_) && t1)
		{
			qc::VR_AGT_Remove(g_);
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons();
		// cvar_set("vr_agrunt_test_kind", "0");
		QBUILTIN(qb::cvar_set, QSTR(51443, "vr_agrunt_test_kind"), QSTR(53525, "0"));
		// pl.flags = pl.flags - (pl.flags & FL_GODMODE);
		t1 = E(pl)->flags - (float)((int)E(pl)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (pl).set (&qfields::flags, t1);
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
		// return;
		return;
	}
	// float wid = VR_AGSC_Wid(vr_agsc_trial);
	wid = qc::VR_AGSC_Wid(G->vr_agsc_trial);
	// vr_agsc_band = floor(vr_agsc_trial / 4);
	G->vr_agsc_band = qbi::floor(G->vr_agsc_trial / 4.0f);
	// if(vr_agsc_step == 0)
	t1 = G->vr_agsc_step == 0.0f;
	if (QI(t1))
	{
		// if(g && g.classname != "" && g.health > 0) { VR_AGT_Remove(g); }
		if (g_)
		{
			t1 = QCPP_SNE(E(g_)->classname, QSTR(53425, ""));
		}
		t1 = QF(g_) && t1;
		if (QI(t1))
		{
			t2 = QI(E(g_)->health > 0.0f);
		}
		if (t1 && QF(t2))
		{
			qc::VR_AGT_Remove(g_);
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons();
		// pl.angles_y = vr_agsc_yaw;
		QSETF(pl, fld::angles_y, 768618, G->vr_agsc_yaw);
		// pl.v_angle_y = vr_agsc_yaw;
		QSETF(pl, fld::v_angle_y, 768620, G->vr_agsc_yaw);
		// pl.fixangle = TRUE;
		Ent (pl).set (&qfields::fixangle, G->TRUE_);
		// setorigin(pl, vr_agsc_home);
		QBUILTIN(qb::setorigin, pl, G->vr_agsc_home);
		// pl.velocity = '0 0 0';
		Ent (pl).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// pl.vr_eshove_speed = 0;
		Ent (pl).set (&qfields::vr_eshove_speed, 0.0f);
		// cvar_set("vr_agrunt_test_kind", wid == WID_ENFRIFLE ? "1" : "0");
		if (wid == 16.0f)
		{
			ternary = QSTR(54853, "1");
		}
		else
		{
			ternary = QSTR(53525, "0");
		}
		QBUILTIN(qb::cvar_set, QSTR(51443, "vr_agrunt_test_kind"), ternary);
		// vr_agt_grunt = VR_AGT_Spawn(wid, 300);
		G->vr_agt_grunt = Ent (qc::VR_AGT_Spawn(wid, 300.0f));
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// g.enemy = pl;
		Ent (g_).set (&qfields::enemy, Ent (pl));
		// float reach = VR_EnemyShove_Reach(g);
		reach = qc::VR_EnemyShove_Reach(g_);
		// float close = cvar_hget(cvarh_vr_agrunt_shove_close);
		close = qbi::cvar_hget(G->cvarh_vr_agrunt_shove_close);
		// VR_AG_Ranges(g);
		qc::VR_AG_Ranges(g_);
		// float d = 420;
		d = 420.0f;
		// if(vr_agsc_band == 0) { d = reach - 10; }
		switch (qcpp_case(G->vr_agsc_band))
		{
		case 0:
			d = reach - 10.0f;
			// else if(vr_agsc_band == 1) { d = reach + close * 0.6; }
			break;
		case 1:
			d = reach + (close * 0.600000024f);
			// else if(vr_agsc_band == 2) { d = (reach + close + vr_ag_rmin) * 0.5; }
			break;
		case 2:
			d = ((reach + close) + G->vr_ag_rmin) * 0.5f;
			break;
		}
		// makevectors([0, vr_agsc_yaw, 0]);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * G->vr_agsc_yaw);
		// vector at = vr_agsc_home + v_forward * d;
		at = G->vr_agsc_home + (G->v_forward * d);
		// at_z = g.origin_z;
		at.z = E(g_)->origin.z;
		// setorigin(g, at);
		QBUILTIN(qb::setorigin, g_, at);
		// g.angles_y = vectoyaw(pl.origin - g.origin);
		QBUILTIN(qb::vectoyaw, E(pl)->origin - E(g_)->origin);
		QSETF(g_, fld::angles_y, 768681, F(OFS_RETURN));
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt(g_);
		// vr_agsc_d0 = VR_AGSC_Dist(g, pl);
		G->vr_agsc_d0 = qc::VR_AGSC_Dist(g_, pl);
		// vr_agsc_backs0 = vr_ag_range_backs;
		G->vr_agsc_backs0 = G->vr_ag_range_backs;
		// vr_agsc_steps0 = vr_ag_close_steps;
		G->vr_agsc_steps0 = G->vr_ag_close_steps;
		// vr_agsc_at = time;
		G->vr_agsc_at = G->time;
		// vr_agsc_step = 1;
		G->vr_agsc_step = 1.0f;
		// "%.0f)", vr_agsc_trial, VR_AGT_Name(wid), vr_agsc_band, vr_agsc_d0, reach, reach + close, vr_ag_rmin));
		I(OFS_RETURN) = qc::VR_AGT_Name(wid);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(75239, "shove close: trial %g: %s, band %g, %.0f units apart (reach ..."), G->vr_agsc_trial, F(OFS_RETURN), G->vr_agsc_band, G->vr_agsc_d0, reach, reach + close, G->vr_ag_rmin)));
		// return;
		return;
	}
	// float t = time - vr_agsc_at;
	t = G->time - G->vr_agsc_at;
	// float dNow = VR_AGSC_Dist(g, pl);
	dNow = qc::VR_AGSC_Dist(g_, pl);
	// float shoved = g.vr_ag_act == VR_AGP_SHOVE;
	shoved = E(g_)->vr_ag_act == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// float backs = vr_ag_range_backs - vr_agsc_backs0;
	backs = G->vr_ag_range_backs - G->vr_agsc_backs0;
	// float ins = vr_ag_close_steps - vr_agsc_steps0;
	ins = G->vr_ag_close_steps - G->vr_agsc_steps0;
	// float done = FALSE;
	done = 0.0f;
	// string what = "";
	what = QSTR(53425, "");
	// if(!g || g.health <= 0)
	t1 = QCPP_ENOT(g_);
	if (!QI(t1))
	{
		t2 = QI(E(g_)->health <= 0.0f);
	}
	if (t1 || QF(t2))
	{
		// what = "its monster gone";
		what = QSTR(75240, "its monster gone");
		// done = TRUE;
		done = G->TRUE_;
		// else if(vr_agsc_band <= 1)
	}
	else if (G->vr_agsc_band <= 1.0f)
	{
		// if(shoved || t > 4)
		if (shoved || (t > 4.0f))
		{
			// vr_agsc_near_n = vr_agsc_near_n + 1;
			G->vr_agsc_near_n = G->vr_agsc_near_n + 1.0f;
			// float ok = shoved && backs == 0;
			ok = shoved && (backs == 0.0f);
			// vr_agsc_near_ok = vr_agsc_near_ok + ok;
			G->vr_agsc_near_ok = G->vr_agsc_near_ok + ok;
			// vr_agsc_stepins = vr_agsc_stepins + ins;
			G->vr_agsc_stepins = G->vr_agsc_stepins + ins;
			// what = sprintf("%s after %.2f s, %g backing steps, %g step-ins, %.0f apart", shoved ? "shoved" : "no shove",
			if (shoved != 0.0f)
			{
				ternary_77518 = QSTR(75242, "shoved");
			}
			else
			{
				ternary_77518 = QSTR(75243, "no shove");
				// t, backs, ins, dNow);
			}
			what = QBUILTINI(qb::sprintf, QSTR(75241, "%s after %.2f s, %g backing steps, %g step-ins, %.0f apart"), ternary_77518, t, backs, ins, dNow);
			// done = TRUE;
			done = G->TRUE_;
		}
		// else if(vr_agsc_band == 2)
	}
	else if (G->vr_agsc_band == 2.0f)
	{
		// if(shoved || dNow > vr_agsc_d0 + 24 || t > 4)
		t1 = shoved != 0.0f;
		if (!QI(t1))
		{
			t1 = dNow > (G->vr_agsc_d0 + 24.0f);
		}
		t2 = QI(t > 4.0f);
		if ((shoved || t1) || QF(t2))
		{
			// vr_agsc_band_n = vr_agsc_band_n + 1;
			G->vr_agsc_band_n = G->vr_agsc_band_n + 1.0f;
			// vr_agsc_band_shoved = vr_agsc_band_shoved + shoved;
			G->vr_agsc_band_shoved = G->vr_agsc_band_shoved + shoved;
			// vr_agsc_band_ok = vr_agsc_band_ok + (!shoved && dNow > vr_agsc_d0 + 24);
			t1 = !shoved;
			if (QI(t1))
			{
				t2 = QI(dNow > (G->vr_agsc_d0 + 24.0f));
			}
			G->vr_agsc_band_ok = G->vr_agsc_band_ok + (t1 && QF(t2));
			// what = sprintf("%s after %.2f s, %g backing steps, %g step-ins, %.0f apart", shoved ? "shoved" :
			if (shoved != 0.0f)
			{
				ternary_77519 = QSTR(75242, "shoved");
				// (dNow > vr_agsc_d0 + 24 ? "backed off" : "stayed"), t, backs, ins, dNow);
			}
			else
			{
				if (dNow > (G->vr_agsc_d0 + 24.0f))
				{
					ternary_77520 = QSTR(75244, "backed off");
				}
				else
				{
					ternary_77520 = QSTR(75245, "stayed");
				}
				ternary_77519 = ternary_77520;
			}
			what = QBUILTINI(qb::sprintf, QSTR(75241, "%s after %.2f s, %g backing steps, %g step-ins, %.0f apart"), ternary_77519, t, backs, ins, dNow);
			// done = TRUE;
			done = G->TRUE_;
		}
		// else
		// if(shoved || ins > 0 || t > 1.5)
	}
	else if ((shoved || (ins > 0.0f)) || (t > 1.5f))
	{
		// vr_agsc_far_n = vr_agsc_far_n + 1;
		G->vr_agsc_far_n = G->vr_agsc_far_n + 1.0f;
		// vr_agsc_far_ok = vr_agsc_far_ok + (!shoved && ins == 0);
		G->vr_agsc_far_ok = G->vr_agsc_far_ok + ((!shoved) && (ins == 0.0f));
		// what = sprintf("%s after %.2f s, %g step-ins, %.0f apart", shoved ? "shoved" : "as before", t, ins, dNow);
		if (shoved != 0.0f)
		{
			ternary_77521 = QSTR(75242, "shoved");
		}
		else
		{
			ternary_77521 = QSTR(75247, "as before");
		}
		what = QBUILTINI(qb::sprintf, QSTR(75246, "%s after %.2f s, %g step-ins, %.0f apart"), ternary_77521, t, ins, dNow);
		// done = TRUE;
		done = G->TRUE_;
	}
	// if(done)
	if (done != 0.0f)
	{
		// VR_AGT_Print(sprintf("shove close: trial %g: %s", vr_agsc_trial, what));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(75248, "shove close: trial %g: %s"), G->vr_agsc_trial, what)));
		// vr_agsc_trial = vr_agsc_trial + 1;
		G->vr_agsc_trial = G->vr_agsc_trial + 1.0f;
		// vr_agsc_step = 0;
		G->vr_agsc_step = 0.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGSC_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGSC_Wid (F(OFS_PARM0));
}
void VR_AGSC_Dist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGSC_Dist (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_AGSC_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGSC_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
