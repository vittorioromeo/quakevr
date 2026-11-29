// vr_armedgrunt_grab_test.cpp -- the game code of QuakeC's vr_armedgrunt_grab_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_aggt_strike_ok = 40548;
constexpr int vr_aggt_strike_n = 40550;
constexpr int vr_aggt_all_ok = 40544;
constexpr int vr_aggt_all_n = 40546;
} // namespace g
namespace fld
{
constexpr int mainhand_lastgrabtime = 568;
constexpr int mainhand_lastreleasetime = 570;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int origin = 10;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int vr_wp_pack = 1006;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int strcat = 9630;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int setorigin = 3;
constexpr int localcmd = 39;
constexpr int tracebox = 208;
constexpr int vectoyaw = 12;
constexpr int disarmhull = 235;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int makevectors = 2;
constexpr int ragdollshovetopple = 161;
constexpr int ragdollfling = 173;
} // namespace qb
} // namespace

namespace qc
{

// vr_armedgrunt_grab_test.qc:34
void ArrayGet_vr_aggt_strike_ok (float __indexg)
{
	QCPP_ENTERF(25087, 2);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_aggt_strike_ok); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_aggt_strike_ok + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76581, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::vr_aggt_strike_ok + 1); return;
}

// vr_armedgrunt_grab_test.qc:34
void ArraySet_vr_aggt_strike_ok (float indexs___, float value___)
{
	QCPP_ENTERF(25088, 2);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_strike_ok[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_strike_ok[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76582, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:34
void ArrayGet_vr_aggt_strike_n (float __indexg)
{
	QCPP_ENTERF(25089, 2);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_aggt_strike_n); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_aggt_strike_n + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76581, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::vr_aggt_strike_n + 1); return;
}

// vr_armedgrunt_grab_test.qc:34
void ArraySet_vr_aggt_strike_n (float indexs___, float value___)
{
	QCPP_ENTERF(25090, 2);
	// float vr_aggt_strike_ok[2], vr_aggt_strike_n[2]; // striking: reported
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_strike_n[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_strike_n[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76582, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:33
void ArrayGet_vr_aggt_all_ok (float __indexg)
{
	QCPP_ENTERF(25091, 2);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_aggt_all_ok); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_aggt_all_ok + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76581, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::vr_aggt_all_ok + 1); return;
}

// vr_armedgrunt_grab_test.qc:33
void ArraySet_vr_aggt_all_ok (float indexs___, float value___)
{
	QCPP_ENTERF(25092, 2);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_all_ok[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_all_ok[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76582, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:33
void ArrayGet_vr_aggt_all_n (float __indexg)
{
	QCPP_ENTERF(25093, 2);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_aggt_all_n); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_aggt_all_n + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76581, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::vr_aggt_all_n + 1); return;
}

// vr_armedgrunt_grab_test.qc:33
void ArraySet_vr_aggt_all_n (float indexs___, float value___)
{
	QCPP_ENTERF(25094, 2);
	// float vr_aggt_all_ok[2], vr_aggt_all_n[2];       // idle, ready, running: the verdict's
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_aggt_all_n[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_aggt_all_n[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76582, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_armedgrunt_grab_test.qc:46
float VR_AGGT_Wid (float c)
{
	QCPP_ENTERF(21126, 2);
	float ternary, ternary_77484, ternary_77485, ternary_77486, ternary_77487, ternary_77488, ternary_77489;
	// return c == 0 ? WID_AXE : c == 1 ? WID_SWORD : c == 2 ? WID_CROWBAR : c == 3 ? WID_CHAINSAW : c == 4 ? WID_SHOTGUN :
	if (c == 0.0f)
	{
		ternary = 2.0f;
		// c == 5 ? WID_NAILGUN : c == 6 ? WID_SHOTGUN : WID_AXE;
		return QRET(ternary);
	}
	// return c == 0 ? WID_AXE : c == 1 ? WID_SWORD : c == 2 ? WID_CROWBAR : c == 3 ? WID_CHAINSAW : c == 4 ? WID_SHOTGUN :
	if (c == 1.0f)
	{
		ternary_77484 = 13.0f;
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77485 = 17.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77486 = 14.0f;
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77487 = 4.0f;
					// c == 5 ? WID_NAILGUN : c == 6 ? WID_SHOTGUN : WID_AXE;
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77488 = 6.0f;
					}
					else
					{
						if (c == 6.0f)
						{
							ternary_77489 = 4.0f;
						}
						else
						{
							ternary_77489 = 2.0f;
						}
						ternary_77488 = ternary_77489;
					}
					ternary_77487 = ternary_77488;
				}
				ternary_77486 = ternary_77487;
			}
			ternary_77485 = ternary_77486;
		}
		ternary_77484 = ternary_77485;
	}
	ternary = ternary_77484;
	return QRET(ternary);
}

// vr_armedgrunt_grab_test.qc:50
float VR_AGGT_Dual (float c)
{
	QCPP_ENTERF(21127, 2);
	// float(float c) VR_AGGT_Dual = { return c >= 6; };
	return QRET(c >= 6.0f);
}

// vr_armedgrunt_grab_test.qc:52
int VR_AGGT_Name (float c)
{
	QCPP_ENTERF(21128, 2);
	int ternary, ternary_77484;
	// return c == 6 ? "dual-shotgun(left)" : c == 7 ? "dual-axe(left)" : VR_AGT_Name(VR_AGGT_Wid(c));
	if (c == 6.0f)
	{
		ternary = QSTR(73408, "dual-shotgun(left)");
		return QRET(ternary);
	}
	if (c == 7.0f)
	{
		ternary_77484 = QSTR(73409, "dual-axe(left)");
	}
	else
	{
		ternary_77484 = qc::VR_AGT_Name(qc::VR_AGGT_Wid(c));
	}
	ternary = ternary_77484;
	return QRET(ternary);
}

// vr_armedgrunt_grab_test.qc:55
int VR_AGGT_StateName (float s)
{
	QCPP_ENTERF(21129, 2);
	int ternary, ternary_77484, ternary_77485;
	// string(float s) VR_AGGT_StateName = { return s == 0 ? "idle" : s == 1 ? "running" : s == 2 ? "ready" : "striking"; };
	if (s == 0.0f)
	{
		ternary = QSTR(56048, "idle");
		return QRET(ternary);
	}
	if (s == 1.0f)
	{
		ternary_77484 = QSTR(57686, "running");
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77485 = QSTR(73410, "ready");
		}
		else
		{
			ternary_77485 = QSTR(73411, "striking");
		}
		ternary_77484 = ternary_77485;
	}
	ternary = ternary_77484;
	return QRET(ternary);
}

// vr_armedgrunt_grab_test.qc:59
int VR_AGGT_Target (int g_)
{
	QCPP_ENTERF(21130, 2);
	float t0;
	int ternary, ternary_77484;
	// if(VR_AGGT_Dual(vr_aggt_case))
	t0 = qc::VR_AGGT_Dual(G->vr_aggt_case) != 0.0f;
	if (QI(t0))
	{
		// return g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : (g.vr_ag_prop2.vr_ag_left ? g.vr_ag_prop2 : world);
		if (E(E(g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary = E(g_)->vr_ag_prop;
			return QRET(ternary);
		}
		if (E(E(g_)->vr_ag_prop2)->vr_ag_left != 0.0f)
		{
			ternary_77484 = E(g_)->vr_ag_prop2;
		}
		else
		{
			ternary_77484 = G->world;
		}
		ternary = ternary_77484;
		return QRET(ternary);
	}
	// return g.vr_ag_prop;
	return QRET(E(g_)->vr_ag_prop);
}

// vr_armedgrunt_grab_test.qc:69
float VR_AGGT_Wanted ()
{
	QCPP_ENTERF(21131, 2);
	float t1 = F(87700); // (read before written on a path: the VM's slot)
	float c, s, t0;
	// float c = cvar_hget(cvarh_scratch1), s = cvar_hget(cvarh_scratch2);
	c = qbi::cvar_hget(G->cvarh_scratch1);
	s = qbi::cvar_hget(G->cvarh_scratch2);
	// return (c <= 0 || vr_aggt_case == c - 1) && (s <= 0 || vr_aggt_state == s - 1) && vr_aggt_bt == vr_aggt_which;
	t0 = c <= 0.0f;
	if (!QI(t0))
	{
		t1 = G->vr_aggt_case == (c - 1.0f);
	}
	t0 = (t0 || t1) && (s <= 0.0f || G->vr_aggt_state == (s - 1.0f));
	return QRET(t0 && (G->vr_aggt_bt == G->vr_aggt_which));
}

// vr_armedgrunt_grab_test.qc:75
void VR_AGGT_GroupEnd ()
{
	QCPP_ENTERF(21132, 8);
	float n, t0, t2;
	int a, ternary, b;
	// float n = vr_aggt_tug + vr_aggt_yank + vr_aggt_fast + vr_aggt_off + vr_aggt_knock + vr_aggt_none;
	n = ((((G->vr_aggt_tug + G->vr_aggt_yank) + G->vr_aggt_fast) + G->vr_aggt_off) + G->vr_aggt_knock) + G->vr_aggt_none;
	// if(n + vr_aggt_nost <= 0)
	if ((n + G->vr_aggt_nost) <= 0.0f)
	{
		// vr_aggt_nost = 0; // (a group not run)
		G->vr_aggt_nost = 0.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// string a = sprintf("grabtable: %s %s %s: %g/%g", VR_AGGT_Name(vr_aggt_case), VR_AGGT_StateName(vr_aggt_state),
	I(OFS_RETURN) = qc::VR_AGGT_Name(G->vr_aggt_case);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_AGGT_StateName(G->vr_aggt_state);
	// vr_aggt_bt ? "bullet" : "normal", vr_aggt_tug + vr_aggt_yank, n);
	t2 = F(OFS_RETURN);
	if (G->vr_aggt_bt != 0.0f)
	{
		ternary = QSTR(73413, "bullet");
	}
	else
	{
		ternary = QSTR(58531, "normal");
	}
	a = QBUILTINI(qb::sprintf, QSTR(73412, "grabtable: %s %s %s: %g/%g"), t0, t2, ternary, G->vr_aggt_tug + G->vr_aggt_yank, n);
	// vr_aggt_tug, vr_aggt_yank, vr_aggt_fast, vr_aggt_off, vr_aggt_knock, vr_aggt_none, vr_aggt_nost);
	b = QBUILTINI(qb::sprintf, QSTR(73414, " (tug %g, at once %g; too fast %g, fist off %g, knocked %g, ..."), G->vr_aggt_tug, G->vr_aggt_yank, G->vr_aggt_fast, G->vr_aggt_off, G->vr_aggt_knock, G->vr_aggt_none, G->vr_aggt_nost);
	// VR_AGT_Print(strcat(a, b));
	qc::VR_AGT_Print(QI(QBUILTINF(qb::strcat, a, b)));
	// if(vr_aggt_state == 3)
	if (G->vr_aggt_state == 3.0f)
	{
		// vr_aggt_strike_ok[vr_aggt_bt] = vr_aggt_strike_ok[vr_aggt_bt] + vr_aggt_tug + vr_aggt_yank;
		qc::ArrayGet_vr_aggt_strike_ok(G->vr_aggt_bt);
		qc::ArraySet_vr_aggt_strike_ok(G->vr_aggt_bt, (F(OFS_RETURN) + G->vr_aggt_tug) + G->vr_aggt_yank);
		// vr_aggt_strike_n[vr_aggt_bt] = vr_aggt_strike_n[vr_aggt_bt] + n;
		t0 = (qc::ArrayGet_vr_aggt_strike_n(G->vr_aggt_bt), F(OFS_RETURN)) + n;
		qc::ArraySet_vr_aggt_strike_n(G->vr_aggt_bt, t0);
		// else
		// vr_aggt_all_ok[vr_aggt_bt] = vr_aggt_all_ok[vr_aggt_bt] + vr_aggt_tug + vr_aggt_yank;
	}
	else
	{
		qc::ArrayGet_vr_aggt_all_ok(G->vr_aggt_bt);
		qc::ArraySet_vr_aggt_all_ok(G->vr_aggt_bt, (F(OFS_RETURN) + G->vr_aggt_tug) + G->vr_aggt_yank);
		// vr_aggt_all_n[vr_aggt_bt] = vr_aggt_all_n[vr_aggt_bt] + n;
		t0 = (qc::ArrayGet_vr_aggt_all_n(G->vr_aggt_bt), F(OFS_RETURN)) + n;
		qc::ArraySet_vr_aggt_all_n(G->vr_aggt_bt, t0);
		// vr_aggt_tug = 0;
	}
	G->vr_aggt_tug = 0.0f;
	// vr_aggt_yank = 0;
	G->vr_aggt_yank = 0.0f;
	// vr_aggt_fast = 0;
	G->vr_aggt_fast = 0.0f;
	// vr_aggt_off = 0;
	G->vr_aggt_off = 0.0f;
	// vr_aggt_knock = 0;
	G->vr_aggt_knock = 0.0f;
	// vr_aggt_none = 0;
	G->vr_aggt_none = 0.0f;
	// vr_aggt_nost = 0;
	G->vr_aggt_nost = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:109
float VR_AGGT_Next ()
{
	QCPP_ENTERF(21133, 3);
	int ternary;
	bool t0;
	// vr_aggt_pt = vr_aggt_pt + 1;
	G->vr_aggt_pt = G->vr_aggt_pt + 1.0f;
	// if(vr_aggt_pt < VR_AGGT_POINTS)
	if (G->vr_aggt_pt < G->MOVETYPE_BOUNCE_)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// vr_aggt_pt = 0;
	G->vr_aggt_pt = 0.0f;
	// VR_AGGT_GroupEnd();
	qc::VR_AGGT_GroupEnd();
	// vr_aggt_state = vr_aggt_state + 1;
s730372:
	QCPP_LOOP(3);
	G->vr_aggt_state = G->vr_aggt_state + 1.0f;
	// if(vr_aggt_state > 3)
	if (G->vr_aggt_state > 3.0f)
	{
		// vr_aggt_state = 0;
		G->vr_aggt_state = 0.0f;
		// vr_aggt_case = vr_aggt_case + 1;
		G->vr_aggt_case = G->vr_aggt_case + 1.0f;
	}
	// if(vr_aggt_case >= VR_AGGT_CASES)
	if (G->vr_aggt_case >= G->FL_CLIENT_)
	{
		// vr_aggt_case = 0;
		G->vr_aggt_case = 0.0f;
		// vr_aggt_bt = vr_aggt_bt + 1;
		G->vr_aggt_bt = G->vr_aggt_bt + 1.0f;
		// cvar_set("vr_timescale", vr_aggt_bt ? "0.3" : ftos(vr_aggt_keepscale));
		if (G->vr_aggt_bt != 0.0f)
		{
			ternary = QSTR(73053, "0.3");
		}
		else
		{
			ternary = QBUILTINI(qb::ftos, G->vr_aggt_keepscale);
		}
		QBUILTIN(qb::cvar_set, QSTR(53359, "vr_timescale"), ternary);
	}
	// if(vr_aggt_bt > 1)
	if (G->vr_aggt_bt > 1.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(VR_AGGT_Wanted())
	t0 = qc::VR_AGGT_Wanted() != 0.0f;
	if (!t0) goto s730372;
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_armedgrunt_grab_test.qc:145
float VR_AGGT_InState (int g_, int p)
{
	QCPP_ENTERF(21134, 7);
	float t1 = F(87700); // (read before written on a path: the VM's slot)
	float sp, melee, d, t0;
	int ternary;
	// float sp = vlen((g.origin - vr_aggt_last) - '0 0 1' * (g.origin_z - vr_aggt_last_z)) / max(0.001, frametime);
	t0 = qbi::vlen((E(g_)->origin - G->vr_aggt_last) - (glm::vec3(0.0f, 0.0f, 1.0f) * (E(g_)->origin.z - G->vr_aggt_last.z)));
	sp = t0 / qbi::max_(0.00100000005f, G->frametime);
	// float melee = VR_AG_Class(g.vr_ag_wid) == VR_AG_CLASS_MELEE;
	melee = qc::VR_AG_Class(E(g_)->vr_ag_wid) == 1.0f;
	// float d = vlen(g.origin - p.origin);
	d = qbi::vlen(E(g_)->origin - E(p)->origin);
	// if(vr_aggt_state == 0)
	if (G->vr_aggt_state == 0.0f)
	{
		// return time > vr_aggt_t0 + 0.4;
		return QRET(G->time > (G->vr_aggt_t0 + 0.400000006f));
	}
	// if(vr_aggt_state == 1)
	if (G->vr_aggt_state == 1.0f)
	{
		// return sp > 40 && d < 90 && !VR_AG_Striking(g); // (near enough to meet: you step in at most VR_AGGT_ROAM)
		t1 = d < 90.0f;
		t0 = (sp > 40.0f) && t1;
		if (QI(t0))
		{
			t1 = !qc::VR_AG_Striking(g_);
		}
		return QRET(t0 && t1);
	}
	// if(vr_aggt_state == 2)
	if (G->vr_aggt_state == 2.0f)
	{
		// return time > vr_aggt_t0 + 0.5 && d < 120 && sp < 20 && !VR_AG_Striking(g) && (melee || g.vr_ag_aimw > 0.5);
		t0 = (G->time > (G->vr_aggt_t0 + 0.5f)) && (d < 120.0f);
		t1 = sp < 20.0f;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !qc::VR_AG_Striking(g_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = melee != 0.0f;
			if (!QI(t1))
			{
				t1 = E(g_)->vr_ag_aimw > 0.5f;
			}
			t1 = melee || t1;
		}
		return QRET(t0 && t1);
	}
	// return melee ? (g.vr_ag_act != 0 && time - g.vr_ag_act_at > 0.03) : (time - g.vr_ag_kick_at < 0.05 || g.vr_ag_act != 0);
	if (melee != 0.0f)
	{
		t0 = E(g_)->vr_ag_act != 0.0f;
		if (QI(t0))
		{
			t1 = (G->time - E(g_)->vr_ag_act_at) > 0.0299999993f;
		}
		ternary = QI(t0 && t1);
		return QRET(QF(ternary));
	}
	t0 = (G->time - E(g_)->vr_ag_kick_at) < 0.0500000007f;
	if (!QI(t0))
	{
		t1 = E(g_)->vr_ag_act != 0.0f;
	}
	ternary = QI(t0 || t1);
	return QRET(QF(ternary));
}

// vr_armedgrunt_grab_test.qc:166
void VR_AGGT_StepIn (int p, int g_, int w)
{
	QCPP_ENTERF(21135, 2);
	float t4;
	glm::vec3 pt, to, at, out, fromHome, v0, v1;
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine(w);
	// vector pt = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * (0.05 + vr_aggt_pt * 0.1);
	pt = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * (0.0500000007f + (G->vr_aggt_pt * 0.100000001f)));
	// vector to = pt - p.origin;
	to = pt - E(p)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// if(vlen(to) <= 26)
	t4 = qbi::vlen(to) <= 26.0f;
	if (QI(t4))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vector at = p.origin + normalize(to) * (vlen(to) - 22);
	v0 = E(p)->origin;
	QSETV(OFS_RETURN, qbi::normalize(to));
	v1 = QV(OFS_RETURN);
	t4 = qbi::vlen(to) - 22.0f;
	at = v0 + (v1 * t4);
	// vector out = at - g.origin;
	out = at - E(g_)->origin;
	// out_z = 0;
	out.z = 0.0f;
	// if(vlen(out) < 36)
	t4 = qbi::vlen(out) < 36.0f;
	if (QI(t4))
	{
		// at = g.origin + normalize(out) * 36;
		v0 = E(g_)->origin;
		v1 = qbi::normalize(out) * 36.0f;
		at = v0 + v1;
		// at_z = p.origin_z;
		at.z = E(p)->origin.z;
	}
	// vector fromHome = at - vr_aggt_home;
	fromHome = at - G->vr_aggt_home;
	// fromHome_z = 0;
	fromHome.z = 0.0f;
	// if(vlen(fromHome) > VR_AGGT_ROAM)
	if (qbi::vlen(fromHome) > G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// vr_aggt_far = 1; // (it went off: not followed; the try isn't counted. Walking about, the hands pressed the hall's
		G->vr_aggt_far = 1.0f;
		// return;          // wall buttons: its VR Calibration button opened the calibration and the run stood still an hour)
		QCPP_LEAVE(); return;
	}
	// setorigin(p, at);
	QBUILTIN(qb::setorigin, p, at);
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:194
void VR_AGGT_Run ()
{
	QCPP_ENTERF(21136, 4);
	float t1 = F(77524); // (read before written on a path: the VM's slot)
	float ternary_77485, dist, ternary_77487, ternary_77488, ternary_77489, ternary_77490, i, ternary_77495, in, ternary_77497, ternary_77499, f, ternary_77502, near_, ternary_77504, tug, yank, knocked, ternary_77522, t0, t2;
	int p, g_, ternary, ternary_77492, ternary_77493, w, ternary_77498, ternary_77501, a, ternary_77515, ternary_77516, ternary_77517, ternary_77518, ternary_77519, ternary_77520, b;
	glm::vec3 ko, ka;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_aggt_case == 0 && vr_aggt_state == 0 && vr_aggt_pt == 0 && vr_aggt_bt == 0)
		t0 = (G->vr_aggt_case == 0.0f) && (G->vr_aggt_state == 0.0f);
		t0 = t0 && (G->vr_aggt_pt == 0.0f);
		if (t0 && (G->vr_aggt_bt == 0.0f))
		{
			// vr_aggt_keepscale = 1; // (normal time between, whatever a run before left)
			G->vr_aggt_keepscale = 1.0f;
			// vr_aggt_home = p.origin;
			G->vr_aggt_home = E(p)->origin;
			// vr_aggt_all_ok[0] = 0;
			G->vr_aggt_all_ok[0] = 0.0f;
			// vr_aggt_all_ok[1] = 0;
			G->vr_aggt_all_ok[1] = 0.0f;
			// vr_aggt_all_n[0] = 0;
			G->vr_aggt_all_n[0] = 0.0f;
			// vr_aggt_all_n[1] = 0;
			G->vr_aggt_all_n[1] = 0.0f;
			// vr_aggt_strike_ok[0] = 0;
			G->vr_aggt_strike_ok[0] = 0.0f;
			// vr_aggt_strike_ok[1] = 0;
			G->vr_aggt_strike_ok[1] = 0.0f;
			// vr_aggt_strike_n[0] = 0;
			G->vr_aggt_strike_n[0] = 0.0f;
			// vr_aggt_strike_n[1] = 0;
			G->vr_aggt_strike_n[1] = 0.0f;
			// if(!VR_AGGT_Wanted())
			t0 = qc::VR_AGGT_Wanted();
			if (!QI(t0))
			{
				// vr_aggt_pt = VR_AGGT_POINTS - 1;
				G->vr_aggt_pt = 9.0f;
				// vr_aggt_nost = -1; // (not run: not printed)
				G->vr_aggt_nost = -1.0f;
				// if(!VR_AGGT_Next())
				t0 = qc::VR_AGGT_Next();
				if (!QI(t0))
				{
					// vr_agt_step = 9;
					G->vr_agt_step = 9.0f;
					// return;
					QCPP_LEAVE(); return;
				}
				// cvar_set("vr_timescale", vr_aggt_bt ? "0.3" : ftos(vr_aggt_keepscale));
			}
			if (G->vr_aggt_bt != 0.0f)
			{
				ternary = QSTR(73053, "0.3");
			}
			else
			{
				ternary = QBUILTINI(qb::ftos, G->vr_aggt_keepscale);
			}
			QBUILTIN(qb::cvar_set, QSTR(53359, "vr_timescale"), ternary);
			// cvar_set("vr_mock_hand_to_absolute", "1"); // (the hand put each frame on the moving weapon follows it)
			QBUILTIN(qb::cvar_set, QSTR(72497, "vr_mock_hand_to_absolute"), QSTR(54846, "1"));
			// if(!cvar_hget(cvarh_vr_agrunt_debug))
			t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug);
			if (!QI(t0))
			{
				// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				QBUILTIN(qb::cvar_set, QSTR(51253, "vr_agrunt_debug"), QSTR(58898, "0.5"));
			}
			// VR_AGPT_EmptyHand(p);
		}
		qc::VR_AGPT_EmptyHand(p);
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59179, "-grabmain\n"));
		// cvar_set("vr_mock_hand_pull", "0");
		QBUILTIN(qb::cvar_set, QSTR(52680, "vr_mock_hand_pull"), QSTR(53518, "0"));
		// cvar_set("vr_mock_hand_lift", "0");
		QBUILTIN(qb::cvar_set, QSTR(52679, "vr_mock_hand_lift"), QSTR(53518, "0"));
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press)
		QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(53518, "0"));
		// p.mainhand_lastgrabtime = time - 2;
		QSETF(p, fld::mainhand_lastgrabtime, 730590, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		QSETF(p, fld::mainhand_lastreleasetime, 730593, G->time - 1.0f);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// setorigin(p, vr_aggt_home); // (the steps in, a try's shoves: never wandered off over the map)
		QBUILTIN(qb::setorigin, p, G->vr_aggt_home);
		// p.velocity = '0 0 0';
		QSETV3(p, fld::velocity, 730599, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_agt_weapon2 = VR_AGGT_Dual(vr_aggt_case) ? VR_AGGT_Wid(vr_aggt_case) : 0;
		t0 = qc::VR_AGGT_Dual(G->vr_aggt_case) != 0.0f;
		if (QI(t0))
		{
			t0 = qc::VR_AGGT_Wid(G->vr_aggt_case);
			ternary_77485 = t0;
		}
		else
		{
			ternary_77485 = 0.0f;
		}
		G->vr_agt_weapon2 = ternary_77485;
		// float dist = vr_aggt_state == 0 ? 60 : vr_aggt_state == 1 ? 300 : vr_aggt_state == 2 ? 90 : 60;
		if (G->vr_aggt_state == 0.0f)
		{
			ternary_77487 = 60.0f;
		}
		else
		{
			if (G->vr_aggt_state == 1.0f)
			{
				ternary_77488 = 300.0f;
			}
			else
			{
				if (G->vr_aggt_state == 2.0f)
				{
					ternary_77489 = 90.0f;
				}
				else
				{
					ternary_77489 = 60.0f;
				}
				ternary_77488 = ternary_77489;
			}
			ternary_77487 = ternary_77488;
		}
		dist = ternary_77487;
		// p.flags = vr_aggt_state == 0 ? p.flags | FL_NOTARGET : p.flags - (p.flags & FL_NOTARGET);
		if (G->vr_aggt_state == 0.0f)
		{
			ternary_77490 = (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_);
		}
		else
		{
			ternary_77490 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		}
		QSETF(p, fld::flags, 730637, ternary_77490);
		// vr_agt_grunt = g = VR_AGT_Spawn(VR_AGGT_Wid(vr_aggt_case), dist);
		I(OFS_RETURN) = qc::VR_AGT_Spawn(qc::VR_AGGT_Wid(G->vr_aggt_case), dist);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = I(OFS_RETURN);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_aggt_hunted = 0; // (hunting you once it has started: walkmonster_start_go, its takedamage)
		G->vr_aggt_hunted = 0.0f;
		// vr_aggt_far = 0;
		G->vr_aggt_far = 0.0f;
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_aggt_last = g.origin;
		G->vr_aggt_last = E(g_)->origin;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 9)
	if (G->vr_agt_step == 9.0f)
	{
		// cvar_set("vr_timescale", ftos(vr_aggt_keepscale));
		QBUILTIN(qb::ftos, G->vr_aggt_keepscale);
		QBUILTIN(qb::cvar_set, QSTR(53359, "vr_timescale"), F(OFS_RETURN));
		// cvar_set("vr_mock_hand_to_absolute", "0");
		QBUILTIN(qb::cvar_set, QSTR(72497, "vr_mock_hand_to_absolute"), QSTR(53518, "0"));
		// for(i = 0; i < 2; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 2.0f)) break;
			// if(vr_aggt_strike_n[i] > 0)
			t0 = (qc::ArrayGet_vr_aggt_strike_n(i), F(OFS_RETURN)) > 0.0f;
			if (QI(t0))
			{
				// VR_AGT_Print(sprintf("grabtable %s, striking: %g/%g taken (reported, no floor)", i ? "bullet time" : "normal time",
				if (i != 0.0f)
				{
					ternary_77492 = QSTR(73424, "bullet time");
				}
				else
				{
					ternary_77492 = QSTR(73425, "normal time");
					// vr_aggt_strike_ok[i], vr_aggt_strike_n[i]));
				}
				qc::ArrayGet_vr_aggt_strike_ok(i);
				t0 = F(OFS_RETURN);
				qc::ArrayGet_vr_aggt_strike_n(i);
				qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73423, "grabtable %s, striking: %g/%g taken (reported, no floor)"), ternary_77492, t0, F(OFS_RETURN))));
			}
			// if(vr_aggt_all_n[i] > 0)
			t0 = (qc::ArrayGet_vr_aggt_all_n(i), F(OFS_RETURN)) > 0.0f;
			if (QI(t0))
			{
				// VR_AGT_Check(sprintf("grabtable %s, idle, ready and running: %g/%g taken (90%% or more):", i ? "bullet time" : "normal time",
				if (i != 0.0f)
				{
					ternary_77493 = QSTR(73424, "bullet time");
				}
				else
				{
					ternary_77493 = QSTR(73425, "normal time");
					// vr_aggt_all_ok[i], vr_aggt_all_n[i]), vr_aggt_all_ok[i] >= 0.9 * vr_aggt_all_n[i]);
				}
				qc::ArrayGet_vr_aggt_all_ok(i);
				t0 = F(OFS_RETURN);
				qc::ArrayGet_vr_aggt_all_n(i);
				QBUILTIN(qb::sprintf, QSTR(73426, "grabtable %s, idle, ready and running: %g/%g taken (90%% or ..."), ternary_77493, t0, F(OFS_RETURN));
				t0 = F(OFS_RETURN);
				qc::ArrayGet_vr_aggt_all_ok(i);
				t1 = F(OFS_RETURN);
				t2 = 0.899999976f * (qc::ArrayGet_vr_aggt_all_n(i), F(OFS_RETURN));
				qc::VR_AGT_Check(QI(t0), float(t1 >= t2));
			}
			// }
			i = i + 1.0f;
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59179, "-grabmain\n"));
		// if(cvar_hget(cvarh_vr_agrunt_debug) == 0.5)
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug) == 0.5f;
		if (QI(t0))
		{
			// cvar_set("vr_agrunt_debug", "0");
			QBUILTIN(qb::cvar_set, QSTR(51253, "vr_agrunt_debug"), QSTR(53518, "0"));
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(54846, "1"));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		QSETF(p, fld::flags, 730738, t0);
		// vr_aggt_case = 0;
		G->vr_aggt_case = 0.0f;
		// vr_aggt_state = 0;
		G->vr_aggt_state = 0.0f;
		// vr_aggt_pt = 0;
		G->vr_aggt_pt = 0.0f;
		// vr_aggt_bt = 0;
		G->vr_aggt_bt = 0.0f;
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51434, "vr_agrunt_test"), QSTR(53518, "0"));
		// return;
		QCPP_LEAVE(); return;
	}
	// entity w = VR_AGGT_Target(g);
	w = qc::VR_AGGT_Target(g_);
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!w || g.health <= 0)
		t0 = QCPP_ENOT(w);
		if (!QI(t0))
		{
			t1 = E(g_)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// vr_aggt_nost = vr_aggt_nost + 1;
			G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
			// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
			t0 = qc::VR_AGGT_Next() != 0.0f;
			if (QI(t0))
			{
				ternary_77495 = 0.0f;
			}
			else
			{
				ternary_77495 = 9.0f;
			}
			G->vr_agt_step = ternary_77495;
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!vr_aggt_hunted)
		if (!QI(G->vr_aggt_hunted))
		{
			// if(!g.takedamage)
			if (!QI(E(g_)->takedamage))
			{
				// return; // (not started yet)
				QCPP_LEAVE(); return;
			}
			// vr_aggt_hunted = 1;
			G->vr_aggt_hunted = 1.0f;
			// if(vr_aggt_state > 0)
			if (G->vr_aggt_state > 0.0f)
			{
				// VR_AGT_Hunt(g);
				qc::VR_AGT_Hunt(g_);
			}
			// vr_aggt_t0 = time;
			G->vr_aggt_t0 = G->time;
		}
		// float in = VR_AGGT_InState(g, p);
		in = qc::VR_AGGT_InState(g_, p);
		// vr_aggt_last = g.origin;
		G->vr_aggt_last = E(g_)->origin;
		// if(!in)
		if (!QI(in))
		{
			// if(time > vr_aggt_t0 + 6)
			if (G->time > (G->vr_aggt_t0 + 6.0f))
			{
				// vr_aggt_nost = vr_aggt_nost + 1;
				G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
				// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
				t0 = qc::VR_AGGT_Next() != 0.0f;
				if (QI(t0))
				{
					ternary_77497 = 0.0f;
				}
				else
				{
					ternary_77497 = 9.0f;
				}
				G->vr_agt_step = ternary_77497;
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGGT_StepIn(p, g, w);
		qc::VR_AGGT_StepIn(p, g_, w);
		// vr_aggt_track = 0;
		G->vr_aggt_track = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// else if(vr_agt_step == 2)
	}
	else if (G->vr_agt_step == 2.0f)
	{
		// if(!w)
		if (!w)
		{
			// vr_aggt_knock = vr_aggt_knock + 1;
			G->vr_aggt_knock = G->vr_aggt_knock + 1.0f;
			// VR_AGT_Print(sprintf("grabtry %s %s %s: its weapon knocked away before the press", VR_AGGT_Name(vr_aggt_case),
			I(OFS_RETURN) = qc::VR_AGGT_Name(G->vr_aggt_case);
			// VR_AGGT_StateName(vr_aggt_state), vr_aggt_bt ? "bullet" : "normal"));
			t0 = F(OFS_RETURN);
			I(OFS_RETURN) = qc::VR_AGGT_StateName(G->vr_aggt_state);
			t2 = F(OFS_RETURN);
			if (G->vr_aggt_bt != 0.0f)
			{
				ternary_77498 = QSTR(73413, "bullet");
			}
			else
			{
				ternary_77498 = QSTR(58531, "normal");
			}
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73427, "grabtry %s %s %s: its weapon knocked away before the press"), t0, t2, ternary_77498)));
			// localcmd("-grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59179, "-grabmain\n"));
			// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
			t0 = qc::VR_AGGT_Next() != 0.0f;
			if (QI(t0))
			{
				ternary_77499 = 0.0f;
			}
			else
			{
				ternary_77499 = 9.0f;
			}
			G->vr_agt_step = ternary_77499;
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_AGGT_StepIn(p, g, w); // (it moved off: you follow)
		qc::VR_AGGT_StepIn(p, g_, w);
	}
	// float f = 0.05 + vr_aggt_pt * 0.1;
	f = 0.0500000007f + (G->vr_aggt_pt * 0.100000001f);
	// if(vr_agt_step == 2 && vr_aggt_track == VR_AGGT_TRACK - 1)
	t1 = G->vr_aggt_track == 11.0f;
	if ((G->vr_agt_step == 2.0f) && t1)
	{
		// vr_aggt_lt = time;
		G->vr_aggt_lt = G->time;
	}
	// if(vr_aggt_track >= 3)
	if (G->vr_aggt_track >= 3.0f)
	{
		// localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g 0 %s\n", f, VR_AGGT_Dual(vr_aggt_case) ? "left" : "either"));
		t0 = qc::VR_AGGT_Dual(G->vr_aggt_case) != 0.0f;
		if (QI(t0))
		{
			ternary_77501 = QSTR(60605, "left");
		}
		else
		{
			ternary_77501 = QSTR(73429, "either");
		}
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73428, "vr_mock_hand_to main agweaponpalm %g 0 %s\n"), f, ternary_77501));
	}
	// vr_aggt_track = vr_aggt_track + 1;
	G->vr_aggt_track = G->vr_aggt_track + 1.0f;
	// if(vr_agt_step == 2 && vr_aggt_far)
	if ((G->vr_agt_step == 2.0f) && G->vr_aggt_far)
	{
		// vr_aggt_nost = vr_aggt_nost + 1;
		G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
		// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
		t0 = qc::VR_AGGT_Next() != 0.0f;
		if (QI(t0))
		{
			ternary_77502 = 0.0f;
		}
		else
		{
			ternary_77502 = 9.0f;
		}
		G->vr_agt_step = ternary_77502;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine(w);
		// float near = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb) <= 5;
		near_ = qc::VR_AG_SegDist(E(p)->handpos, E(p)->handpos, G->vr_ag_wa, G->vr_ag_wb) <= 5.0f;
		// if(vr_aggt_track < VR_AGGT_TRACK || (!near && vr_aggt_track < VR_AGGT_TRACK_MOST))
		t0 = G->vr_aggt_track < G->IID_EMPATHY_SHIELDS_;
		if (!QI(t0))
		{
			t1 = (!near_) && (G->vr_aggt_track < G->VR_GREN_BOUNCE_);
		}
		if (t0 || t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!near)
		if (!QI(near_))
		{
			// vr_aggt_nost = vr_aggt_nost + 1;
			G->vr_aggt_nost = G->vr_aggt_nost + 1.0f;
			// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
			t0 = qc::VR_AGGT_Next() != 0.0f;
			if (QI(t0))
			{
				ternary_77504 = 0.0f;
			}
			else
			{
				ternary_77504 = 9.0f;
			}
			G->vr_agt_step = ternary_77504;
			// return;
			QCPP_LEAVE(); return;
		}
		// vr_aggt_gap = cvar_hget(cvarh_vr_agrunt_grab_gap);
		G->vr_aggt_gap = qbi::cvar_hget(G->cvarh_vr_agrunt_grab_gap);
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine(w);
		// vr_aggt_line = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb);
		G->vr_aggt_line = qc::VR_AG_SegDist(E(p)->handpos, E(p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 1)
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug) >= 1.0f;
		if (QI(t0))
		{
			// vr_ag_wa, vr_ag_wb, w.origin), sprintf(" you at %v, it at %v (%v .. %v)", p.origin, g.origin, g.absmin, g.absmax)));
			QBUILTIN(qb::sprintf, QSTR(73430, "grabpress: hand %v, its line %v .. %v, the weapon at %v;"), E(p)->handpos, G->vr_ag_wa, G->vr_ag_wb, E(w)->origin);
			t0 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(73431, " you at %v, it at %v (%v .. %v)"), E(p)->origin, E(g_)->origin, E(g_)->absmin, E(g_)->absmax);
			qc::VR_AGT_Print(QI(QBUILTINF(qb::strcat, t0, F(OFS_RETURN))));
			// tracebox(p.origin + '0 0 8', '-1 -1 -1', '1 1 1', w.origin, FALSE, p);
			QBUILTIN(qb::tracebox, E(p)->origin + glm::vec3(0.0f, 0.0f, 8.0f), glm::vec3(-1.0f, -1.0f, -1.0f), glm::vec3(1.0f, 1.0f, 1.0f), E(w)->origin, G->cVR_OffHand, p);
			// trace_fraction, trace_ent.classname, trace_ent.takedamage, trace_ent.solid, trace_ent == g));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73432, "grabpress: a box from your chest to its weapon stops at %.2f..."), G->trace_fraction, QF(E(G->trace_ent)->classname), E(G->trace_ent)->takedamage, E(G->trace_ent)->solid, float(G->trace_ent == g_))));
		}
		// vr_aggt_reach = vlen(p.handpos - (p.origin + p.view_ofs));
		G->vr_aggt_reach = qbi::vlen(E(p)->handpos - (E(p)->origin + E(p)->view_ofs));
		// vr_aggt_dt = vlen(w.origin - w.vr_ag_was_o1);
		G->vr_aggt_dt = qbi::vlen(E(w)->origin - E(w)->vr_ag_was_o1);
		// vector ko = w.origin, ka = w.angles;
		ko = E(w)->origin;
		ka = E(w)->angles;
		// w.origin = w.vr_ag_was_o1;
		QSETV3(w, fld::origin, 730969, E(w)->vr_ag_was_o1);
		// w.angles = w.vr_ag_was_a1;
		QSETV3(w, fld::angles, 730972, E(w)->vr_ag_was_a1);
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine(w);
		// vr_aggt_line1 = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb);
		G->vr_aggt_line1 = qc::VR_AG_SegDist(E(p)->handpos, E(p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
		// w.origin = ko;
		QSETV3(w, fld::origin, 730982, ko);
		// w.angles = ka;
		QSETV3(w, fld::angles, 730984, ka);
		// vr_aggt_fast0 = vr_ag_grab_fast;
		G->vr_aggt_fast0 = G->vr_ag_grab_fast;
		// vr_aggt_dis0 = g.vr_ag_disarms;
		G->vr_aggt_dis0 = E(g_)->vr_ag_disarms;
		// cvar_set("vr_agrunt_disarm_yank", "1");
		QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(54846, "1"));
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59138, "+grabmain\n"));
		// p.mainhand_lastgrabtime = time; // (the grip pressed now: VR_HandGrabUtil_StartedHandGrabbing)
		QSETF(p, fld::mainhand_lastgrabtime, 730993, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		QSETF(p, fld::mainhand_lastreleasetime, 730996, G->time - 1.0f);
		// vr_aggt_press = time;
		G->vr_aggt_press = G->time;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// float tug = g.vr_ag_tug_pl == p;
	tug = E(g_)->vr_ag_tug_pl == p;
	// float yank = p.weapon == VR_AGGT_Wid(vr_aggt_case);
	t0 = E(p)->weapon;
	yank = t0 == qc::VR_AGGT_Wid(G->vr_aggt_case);
	// float knocked = !tug && !yank && g.vr_ag_disarms > vr_aggt_dis0;
	t1 = !yank;
	knocked = ((!tug) && t1) && E(g_)->vr_ag_disarms > G->vr_aggt_dis0;
	// if(!tug && !yank && time < vr_aggt_press + 0.15) // (yanked: in your hand a frame after it left its)
	t1 = !yank;
	t0 = (!tug) && t1;
	if (QI(t0))
	{
		t1 = G->time < (G->vr_aggt_press + 0.150000006f);
	}
	if (t0 && t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(tug) { vr_aggt_tug = vr_aggt_tug + 1; }
	if (tug != 0.0f)
	{
		G->vr_aggt_tug = G->vr_aggt_tug + 1.0f;
		// else if(yank) { vr_aggt_yank = vr_aggt_yank + 1; }
	}
	else if (yank != 0.0f)
	{
		G->vr_aggt_yank = G->vr_aggt_yank + 1.0f;
		// else if(knocked) { vr_aggt_knock = vr_aggt_knock + 1; }
	}
	else if (knocked != 0.0f)
	{
		G->vr_aggt_knock = G->vr_aggt_knock + 1.0f;
		// else if(vr_ag_grab_fast > vr_aggt_fast0) { vr_aggt_fast = vr_aggt_fast + 1; }
	}
	else if (G->vr_ag_grab_fast > G->vr_aggt_fast0)
	{
		G->vr_aggt_fast = G->vr_aggt_fast + 1.0f;
		// else if(vr_aggt_gap > 0) { vr_aggt_off = vr_aggt_off + 1; }
	}
	else if (G->vr_aggt_gap > 0.0f)
	{
		G->vr_aggt_off = G->vr_aggt_off + 1.0f;
		// else { vr_aggt_none = vr_aggt_none + 1; }
	}
	else
	{
		G->vr_aggt_none = G->vr_aggt_none + 1.0f;
		// if(cvar_hget(cvarh_vr_agrunt_debug) >= 1 || (!tug && !yank))
	}
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug) >= 1.0f;
	if (!QI(t0))
	{
		t1 = (!tug) && (!yank);
	}
	if (t0 || t1)
	{
		// string a = sprintf("grabtry %s %s %s %.2f: %s", VR_AGGT_Name(vr_aggt_case), VR_AGGT_StateName(vr_aggt_state),
		I(OFS_RETURN) = qc::VR_AGGT_Name(G->vr_aggt_case);
		t0 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VR_AGGT_StateName(G->vr_aggt_state);
		// vr_aggt_bt ? "bullet" : "normal", f, tug ? "tug" : yank ? "at once" : knocked ? "knocked" :
		t2 = F(OFS_RETURN);
		if (G->vr_aggt_bt != 0.0f)
		{
			ternary_77515 = QSTR(73413, "bullet");
		}
		else
		{
			ternary_77515 = QSTR(58531, "normal");
		}
		if (tug != 0.0f)
		{
			ternary_77516 = QSTR(73434, "tug");
		}
		else
		{
			if (yank != 0.0f)
			{
				ternary_77517 = QSTR(73435, "at once");
			}
			else
			{
				if (knocked != 0.0f)
				{
					ternary_77518 = QSTR(73436, "knocked");
					// vr_ag_grab_fast > vr_aggt_fast0 ? "too fast" : vr_aggt_gap > 0 ? "fist off" : "nothing");
				}
				else
				{
					if (G->vr_ag_grab_fast > G->vr_aggt_fast0)
					{
						ternary_77519 = QSTR(73437, "too fast");
					}
					else
					{
						if (G->vr_aggt_gap > 0.0f)
						{
							ternary_77520 = QSTR(73438, "fist off");
						}
						else
						{
							ternary_77520 = QSTR(54835, "nothing");
						}
						ternary_77519 = ternary_77520;
					}
					ternary_77518 = ternary_77519;
				}
				ternary_77517 = ternary_77518;
			}
			ternary_77516 = ternary_77517;
		}
		a = QBUILTINI(qb::sprintf, QSTR(73433, "grabtry %s %s %s %.2f: %s"), t0, t2, ternary_77515, f, ternary_77516);
		// vr_aggt_gap, vr_aggt_line, vr_aggt_line1, vr_aggt_reach, g.vr_ag_act, vr_aggt_dt, vlen(p.velocity));
		F(OFS_RETURN) = qbi::vlen(E(p)->velocity);
		b = QBUILTINI(qb::sprintf, QSTR(73439, " (fist %.1f cm off it at the press; the hand %.1f units off ..."), G->vr_aggt_gap, G->vr_aggt_line, G->vr_aggt_line1, G->vr_aggt_reach, E(g_)->vr_ag_act, G->vr_aggt_dt, F(OFS_RETURN));
		// VR_AGT_Print(strcat(a, b));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::strcat, a, b)));
	}
	// if(g.vr_ag_tug_pl)
	if (E(g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd(g_, G->cVR_OffHand, QSTR(54843, "test"));
	}
	// localcmd("-grabmain\n");
	QBUILTIN(qb::localcmd, QSTR(59179, "-grabmain\n"));
	// vr_agt_step = VR_AGGT_Next() ? 0 : 9;
	t0 = qc::VR_AGGT_Next() != 0.0f;
	if (QI(t0))
	{
		ternary_77522 = 0.0f;
	}
	else
	{
		ternary_77522 = 9.0f;
	}
	G->vr_agt_step = ternary_77522;
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:442
void VR_AGGT_Dual68 ()
{
	QCPP_ENTERF(21137, 4);
	float t4 = F(87701); // (read before written on a path: the VM's slot)
	float t5 = F(87702); // (read before written on a path: the VM's slot)
	float tug, want, ternary_77487, other, ternary_77489, ternary_77490, yours, ternary_77504, ternary_77509, t0;
	int ternary_77508 = I(77508); // (read before written on a path: the VM's slot)
	int t3 = I(87700); // (read before written on a path: the VM's slot)
	int t6 = I(87703); // (read before written on a path: the VM's slot)
	int p, g_, ternary, ternary_77491, ternary_77492, ternary_77493, ternary_77505, ternary_77506, ternary_77507;
	glm::vec3 hp, hg, hm;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_aggt_leg == 0)
		if (G->vr_aggt_leg == 0.0f)
		{
			// cvar_set("vr_mock_hand_to_absolute", "1");
			QBUILTIN(qb::cvar_set, QSTR(72497, "vr_mock_hand_to_absolute"), QSTR(54846, "1"));
			// p.flags = p.flags | FL_NOTARGET;
			QSETF(p, fld::flags, 731141, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear();
			// vr_agt_weapon2 = WID_NAILGUN;
			G->vr_agt_weapon2 = 6.0f;
			// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 60);
			I(OFS_RETURN) = qc::VR_AGT_Spawn(4.0f, 60.0f);
			g_ = I(OFS_RETURN);
			G->vr_agt_grunt = I(OFS_RETURN);
			// vr_agt_weapon2 = 0;
			G->vr_agt_weapon2 = 0.0f;
			// vr_aggt_spot = g.origin;
			G->vr_aggt_spot = E(g_)->origin;
		}
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59179, "-grabmain\n"));
		// cvar_set("vr_agrunt_disarm_yank", "0");
		QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(53518, "0"));
		// p.mainhand_lastgrabtime = time - 2;
		QSETF(p, fld::mainhand_lastgrabtime, 731160, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		QSETF(p, fld::mainhand_lastreleasetime, 731163, G->time - 1.0f);
		// vr_ag_tug_test_force = 0;
		G->vr_ag_tug_test_force = 0.0f;
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_aggt_track = 0;
		G->vr_aggt_track = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || g.vr_knockdown || time < vr_aggt_t0 + 0.4)
		t3 = QI(E(g_)->vr_knockdown);
		t0 = (!E(g_)->takedamage) || QF(t3);
		if (!QI(t0))
		{
			t3 = QI(G->time < (G->vr_aggt_t0 + 0.400000006f));
		}
		if (t0 || QF(t3))
		{
			// if(time > vr_aggt_t0 + 6)
			if (G->time > (G->vr_aggt_t0 + 6.0f))
			{
				// VR_AGT_Check("dual tug: it never stood ready:", FALSE);
				qc::VR_AGT_Check(QSTR(73440, "dual tug: it never stood ready:"), G->cVR_OffHand);
				// vr_agt_step = 9;
				G->vr_agt_step = 9.0f;
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_aggt_leg == 1 && vr_aggt_track == 0)
		if ((G->vr_aggt_leg == 1.0f) && (G->vr_aggt_track == 0.0f))
		{
			// setorigin(g, vr_aggt_spot);
			QBUILTIN(qb::setorigin, g_, G->vr_aggt_spot);
			// g.velocity = '0 0 0';
			QSETV3(g_, fld::velocity, 731196, glm::vec3(0.0f, 0.0f, 0.0f));
			// g.angles_y = vectoyaw(p.origin - g.origin);
			QBUILTIN(qb::vectoyaw, E(p)->origin - E(g_)->origin);
			QSETF(g_, fld::angles_y, 731202, F(OFS_RETURN));
		}
		// localcmd(sprintf("vr_mock_hand_to main agweaponpalm 0.5 0 %s\n", vr_aggt_leg == 0 ? "left" : "either"));
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary = QSTR(60605, "left");
		}
		else
		{
			ternary = QSTR(73429, "either");
		}
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73441, "vr_mock_hand_to main agweaponpalm 0.5 0 %s\n"), ternary));
		// vr_aggt_track = vr_aggt_track + 1;
		G->vr_aggt_track = G->vr_aggt_track + 1.0f;
		// if(vr_aggt_track < VR_AGGT_TRACK)
		if (G->vr_aggt_track < G->IID_EMPATHY_SHIELDS_)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(54846, "1"));
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59138, "+grabmain\n"));
		// p.mainhand_lastgrabtime = time;
		QSETF(p, fld::mainhand_lastgrabtime, 731223, G->time);
		// p.mainhand_lastreleasetime = time - 1;
		QSETF(p, fld::mainhand_lastreleasetime, 731226, G->time - 1.0f);
		// vr_aggt_press = time;
		G->vr_aggt_press = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// float tug = g.vr_ag_tug_pl == p;
		tug = E(g_)->vr_ag_tug_pl == p;
		// if(!tug && time < vr_aggt_press + 0.15)
		t0 = !tug;
		if (QI(t0))
		{
			t3 = QI(G->time < (G->vr_aggt_press + 0.150000006f));
		}
		if (t0 && QF(t3))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// float want = vr_aggt_leg == 0 ? WID_NAILGUN : WID_SHOTGUN;
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77487 = 6.0f;
		}
		else
		{
			ternary_77487 = 4.0f;
		}
		want = ternary_77487;
		// float other = vr_aggt_leg == 0 ? (g.vr_ag_prop2 ? g.vr_ag_prop2.weapon : -1) : -1;
		if (G->vr_aggt_leg == 0.0f)
		{
			if (E(g_)->vr_ag_prop2)
			{
				ternary_77489 = E(E(g_)->vr_ag_prop2)->weapon;
			}
			else
			{
				ternary_77489 = -1.0f;
			}
			ternary_77490 = ternary_77489;
		}
		else
		{
			ternary_77490 = -1.0f;
		}
		other = ternary_77490;
		// VR_AGT_Check(sprintf("dual tug %s: a tug %g over its %s (the left %g), its other hand holding %s:", vr_aggt_leg == 0 ? "left" : "right",
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77491 = QSTR(60605, "left");
		}
		else
		{
			ternary_77491 = QSTR(60604, "right");
			// tug, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_prop.vr_ag_left, other >= 0 ? VR_AGT_Name(other) : "nothing"),
		}
		if (E(g_)->vr_ag_prop)
		{
			ternary_77492 = E(E(g_)->vr_ag_prop)->netname;
		}
		else
		{
			ternary_77492 = QSTR(54835, "nothing");
		}
		t0 = QF(E(g_)->vr_ag_prop);
		if (other >= 0.0f)
		{
			t3 = QI(QF(qc::VR_AGT_Name(other)));
			ternary_77493 = t3;
		}
		else
		{
			ternary_77493 = QSTR(54835, "nothing");
		}
		// tug && g.vr_ag_prop.weapon == want && (vr_aggt_leg == 1 || (other == WID_SHOTGUN && g.vr_ag_prop.vr_ag_left)));
		t0 = QBUILTINF(qb::sprintf, QSTR(73442, "dual tug %s: a tug %g over its %s (the left %g), its other h..."), ternary_77491, tug, ternary_77492, E(QI(t0))->vr_ag_left, ternary_77493);
		t3 = QI(tug != 0.0f);
		if (t3)
		{
			t3 = QI(E(E(g_)->vr_ag_prop)->weapon == want);
		}
		t3 = QI(tug && QF(t3));
		if (t3)
		{
			t4 = G->vr_aggt_leg == 1.0f;
			if (!QI(t4))
			{
				t5 = other == 4.0f;
				if (QI(t5))
				{
					t6 = QI(E(E(g_)->vr_ag_prop)->vr_ag_left);
				}
				t5 = t5 && QF(t6);
			}
			t4 = t4 || t5;
		}
		qc::VR_AGT_Check(QI(t0), float(QF(t3) && t4));
		// if(!tug || cvar_hget(cvarh_vr_agrunt_debug))
		t0 = !tug;
		if (!QI(t0))
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_debug);
		}
		if (t0 || F(OFS_RETURN))
		{
			// vector hp = VRGetEntHandPos(p, cVR_MainHand);
			hp = (E(p)->handpos * 1.0f) + (E(p)->offhandpos * 0.0f);
			// vector hg = disarmhull(g.vr_ag_prop, 0, hp, hp, 0);
			hg = QBUILTINV(qb::disarmhull, QF(E(g_)->vr_ag_prop), 0.0f, hp, hp, 0.0f);
			// vector hm = disarmhull(g.vr_ag_prop, 20, '0 0 0', '0 0 0', 0);
			hm = QBUILTINV(qb::disarmhull, QF(E(g_)->vr_ag_prop), 20.0f, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 0.0f);
			// hg_x, hg_z, vlen(hp - g.vr_ag_prop.origin), vlen(hm - g.vr_ag_prop.origin)));
			F(OFS_RETURN) = qbi::vlen(hp - E(E(g_)->vr_ag_prop)->origin);
			QSETV(OFS_PARM0, hm - E(E(g_)->vr_ag_prop)->origin);
			t0 = F(OFS_RETURN);
			QCPP_BUILTIN(731340, 1, 11); // vlen
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73443, "dual tug: the hand %.1f off its drawn volume (found %g), %.1..."), hg.x, hg.z, t0, F(OFS_RETURN))));
			// hp, hm, g.vr_ag_prop.origin, cvar_hget(cvarh_vr_agrunt_grab_gap)));
			t0 = QF(E(g_)->vr_ag_prop);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_grab_gap);
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73444, "dual tug: the hand at %v, its volume's middle at %v, its ser..."), hp, hm, E(QI(t0))->origin, F(OFS_RETURN))));
			// p.origin, g.origin, g.angles_y, g.absmin, g.absmax, g.vr_ag_prop.angles));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73445, "dual tug: you at %v, it at %v facing %.0f (box %v %v), its w..."), E(p)->origin, E(g_)->origin, E(g_)->angles.y, E(g_)->absmin, E(g_)->absmax, E(E(g_)->vr_ag_prop)->angles)));
		}
		// if(!tug)
		if (!QI(tug))
		{
			// vr_agt_step = 9;
			G->vr_agt_step = 9.0f;
			// return;
			QCPP_LEAVE(); return;
		}
		// vr_ag_tug_test_force = max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * 1.3;
		G->vr_ag_tug_test_force = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_agrunt_tug_break_force)) * 1.29999995f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(g.vr_ag_tug_pl == p && time < vr_aggt_press + 3)
		t0 = E(g_)->vr_ag_tug_pl == p;
		if (QI(t0))
		{
			t3 = QI(G->time < (G->vr_aggt_press + 3.0f));
		}
		if (t0 && QF(t3))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// vr_ag_tug_test_force = 0;
		G->vr_ag_tug_test_force = 0.0f;
		// float yours = vr_aggt_leg == 0 ? WID_NAILGUN : WID_SHOTGUN;
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77504 = 6.0f;
		}
		else
		{
			ternary_77504 = 4.0f;
		}
		yours = ternary_77504;
		// VR_AGT_Check(sprintf("dual tug %s: won (%s): yours %s, it holds %s%s:", vr_aggt_leg == 0 ? "left" : "right", vr_ag_tug_why,
		if (G->vr_aggt_leg == 0.0f)
		{
			ternary_77505 = QSTR(60605, "left");
		}
		else
		{
			ternary_77505 = QSTR(60604, "right");
			// VR_AGT_Name(p.weapon), g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_prop2 ? " and more" : ""),
		}
		I(OFS_RETURN) = qc::VR_AGT_Name(E(p)->weapon);
		t3 = QI(F(OFS_RETURN));
		if (E(g_)->vr_ag_prop)
		{
			ternary_77506 = E(E(g_)->vr_ag_prop)->netname;
		}
		else
		{
			ternary_77506 = QSTR(54835, "nothing");
		}
		if (E(g_)->vr_ag_prop2)
		{
			ternary_77507 = QSTR(73447, " and more");
		}
		else
		{
			ternary_77507 = QSTR(53418, "");
		}
		QBUILTIN(qb::sprintf, QSTR(73446, "dual tug %s: won (%s): yours %s, it holds %s%s:"), ternary_77505, G->vr_ag_tug_why, t3, ternary_77506, ternary_77507);
		// p.weapon == yours && (vr_aggt_leg == 1 ? !g.vr_ag_prop : (g.vr_ag_prop.weapon == WID_SHOTGUN && !g.vr_ag_prop2)));
		t0 = E(p)->weapon == yours;
		t3 = QI(F(OFS_RETURN));
		if (QI(t0))
		{
			if (G->vr_aggt_leg == 1.0f)
			{
				ternary_77508 = QI(QCPP_ENOT(E(g_)->vr_ag_prop));
			}
			else
			{
				t4 = E(E(g_)->vr_ag_prop)->weapon == 4.0f;
				if (QI(t4))
				{
					t5 = QCPP_ENOT(E(g_)->vr_ag_prop2);
				}
				ternary_77508 = QI(t4 && t5);
			}
		}
		qc::VR_AGT_Check(t3, float(t0 && QF(ternary_77508)));
		// vr_aggt_leg = vr_aggt_leg + 1;
		G->vr_aggt_leg = G->vr_aggt_leg + 1.0f;
		// vr_agt_step = vr_aggt_leg > 1 ? 9 : 0;
		if (G->vr_aggt_leg > 1.0f)
		{
			ternary_77509 = 9.0f;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		G->vr_agt_step = ternary_77509;
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_ag_tug_test_force = 0;
	G->vr_ag_tug_test_force = 0.0f;
	// vr_aggt_leg = 0;
	G->vr_aggt_leg = 0.0f;
	// localcmd("-grabmain\n");
	QBUILTIN(qb::localcmd, QSTR(59179, "-grabmain\n"));
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand(p);
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear();
	// cvar_set("vr_mock_hand_to_absolute", "0");
	QBUILTIN(qb::cvar_set, QSTR(72497, "vr_mock_hand_to_absolute"), QSTR(53518, "0"));
	// cvar_set("vr_agrunt_disarm_yank", "1");
	QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_disarm_yank"), QSTR(54846, "1"));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	QSETF(p, fld::flags, 731470, t0);
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51434, "vr_agrunt_test"), QSTR(53518, "0"));
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:579
void VR_AGGT_Saw69 ()
{
	QCPP_ENTERF(21138, 5);
	float t1 = F(87700); // (read before written on a path: the VM's slot)
	float t2 = F(87701); // (read before written on a path: the VM's slot)
	float c, ternary, running, ternary_77490, ternary_77491, t0;
	int p, g_, w, ternary_77488, ternary_77489;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// float c = vr_aggt_case69 - VR_AGGT_CASES69;
	c = G->vr_aggt_case69 - G->AID_PLASMA_;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// p.flags = c == 2 ? p.flags | FL_NOTARGET : p.flags - (p.flags & FL_NOTARGET);
		if (c == 2.0f)
		{
			ternary = (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_);
		}
		else
		{
			ternary = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		}
		QSETF(p, fld::flags, 731490, ternary);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_CHAINSAW, 120);
		I(OFS_RETURN) = qc::VR_AGT_Spawn(14.0f, 120.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = I(OFS_RETURN);
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_aggt_t0 + 0.3)
		t0 = !E(g_)->takedamage;
		if (!QI(t0))
		{
			t1 = G->time < (G->vr_aggt_t0 + 0.300000012f);
		}
		if (t0 || t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(c < 2)
		if (c < 2.0f)
		{
			// VR_AGT_Hunt(g);
			qc::VR_AGT_Hunt(g_);
		}
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 2)
	t0 = G->vr_agt_step == 2.0f;
	if (QI(t0))
	{
		// if(time < vr_aggt_t0 + 0.2)
		if (G->time < (G->vr_aggt_t0 + 0.200000003f))
		{
			// return; // (a moment hunting you)
			QCPP_LEAVE(); return;
		}
		// if(c == 1)
		if (c == 1.0f)
		{
			// VR_AG_Disarm(g, g.origin - p.origin, 120, "the test's blow");
			qc::VR_AG_Disarm(g_, E(g_)->origin - E(p)->origin, 120.0f, QSTR(73448, "the test's blow"));
			// else
			// T_Damage(g, p, p, g.health + 1); // (not gibbed: its gibs flew into the next one's weapon and disarmed it)
		}
		else
		{
			qc::T_Damage(g_, p, p, E(g_)->health + 1.0f);
			// vr_agt_step = 3;
		}
		G->vr_agt_step = 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// entity w = find(world, classname, "thrown_weapon");
	w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53755, "thrown_weapon"));
	// while(w && w.weapon != WID_CHAINSAW)
	for (;;)
	{
		QCPP_LOOP(1);
		if (w)
		{
			t0 = E(w)->weapon != 14.0f;
		}
		t0 = QF(w) && t0;
		if (!QI(t0)) break;
		// w = find(w, classname, "thrown_weapon");
		w = QBUILTINI(qb::find, w, fld::classname, QSTR(53755, "thrown_weapon"));
	}
	// }
	// if(!w && time < vr_aggt_t0 + 3)
	t0 = QCPP_ENOT(w) && G->time < (G->vr_aggt_t0 + 3.0f);
	if (QI(t0))
	{
		// return; // (dropped in its death frames)
		QCPP_LEAVE(); return;
	}
	// float running = w && (w.weaponflags & QVR_WPNFLAG_SAW_RUNNING) != 0;
	if (w)
	{
		t0 = (float)((int)E(w)->weaponflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	}
	running = QF(w) && t0;
	// VR_AGT_Check(sprintf("holdon chainsaw %s: dropped %g, running %g (fuel %g):", c == 0 ? "of one fighting you, killed" :
	if (c == 0.0f)
	{
		ternary_77488 = QSTR(73450, "of one fighting you, killed");
		// c == 1 ? "of one fighting you, disarmed" : "of one that never saw you, killed", w != world, running,
	}
	else
	{
		if (c == 1.0f)
		{
			ternary_77489 = QSTR(73451, "of one fighting you, disarmed");
		}
		else
		{
			ternary_77489 = QSTR(73452, "of one that never saw you, killed");
		}
		ternary_77488 = ternary_77489;
	}
	t0 = w != G->world;
	// w ? w.weaponinst.wi_clip : -1), w != world && running == (c < 2));
	if (w)
	{
		ternary_77490 = E(E(w)->weaponinst)->wi_clip;
	}
	else
	{
		ternary_77490 = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(73449, "holdon chainsaw %s: dropped %g, running %g (fuel %g):"), ternary_77488, t0, running, ternary_77490);
	t0 = w != G->world;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = running == (c < 2.0f);
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && t2));
	// vr_aggt_case69 = vr_aggt_case69 + 1;
	G->vr_aggt_case69 = G->vr_aggt_case69 + 1.0f;
	// vr_agt_step = vr_aggt_case69 >= VR_AGGT_CASES69 + 3 ? 9 : 0;
	if (G->vr_aggt_case69 >= 10.0f)
	{
		ternary_77491 = 9.0f;
	}
	else
	{
		ternary_77491 = 0.0f;
	}
	G->vr_agt_step = ternary_77491;
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:640
int VR_AGGT_Name69 (float c)
{
	QCPP_ENTERF(21139, 2);
	int ternary, ternary_77484, ternary_77485, ternary_77486, ternary_77487, ternary_77488;
	// return c == 0 ? "shoved over" : c == 1 ? "lifted, let go" : c == 2 ? "lifted, slammed down" : c == 3 ? "judo-thrown" :
	if (c == 0.0f)
	{
		ternary = QSTR(73453, "shoved over");
		// c == 4 ? "shoulder-charged" : c == 5 ? "shoulder-charged hard" : "flung while down";
		return QRET(ternary);
	}
	// return c == 0 ? "shoved over" : c == 1 ? "lifted, let go" : c == 2 ? "lifted, slammed down" : c == 3 ? "judo-thrown" :
	if (c == 1.0f)
	{
		ternary_77484 = QSTR(73454, "lifted, let go");
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77485 = QSTR(73455, "lifted, slammed down");
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77486 = QSTR(73456, "judo-thrown");
				// c == 4 ? "shoulder-charged" : c == 5 ? "shoulder-charged hard" : "flung while down";
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77487 = QSTR(73457, "shoulder-charged");
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77488 = QSTR(73458, "shoulder-charged hard");
					}
					else
					{
						ternary_77488 = QSTR(73459, "flung while down");
					}
					ternary_77487 = ternary_77488;
				}
				ternary_77486 = ternary_77487;
			}
			ternary_77485 = ternary_77486;
		}
		ternary_77484 = ternary_77485;
	}
	ternary = ternary_77484;
	return QRET(ternary);
}

// vr_armedgrunt_grab_test.qc:646
void VR_AGGT_Hold69 ()
{
	QCPP_ENTERF(21140, 3);
	float u, c, r, ternary, t, ternary_77496, most, dropped, hard, ok, ternary_77503, ternary_77504, t0, t1;
	int p, g_, oldself, a, ternary_77502;
	glm::vec3 back, ternary_77493;
	// entity p = vr_agt_player;
	p = G->vr_agt_player;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt;
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits();
	// if(vr_aggt_case69 >= VR_AGGT_CASES69 && vr_aggt_case69 < VR_AGGT_CASES69 + 3 && vr_agt_step < 9)
	t0 = (G->vr_aggt_case69 >= G->AID_PLASMA_) && (G->vr_aggt_case69 < 10.0f);
	t1 = G->vr_agt_step < 9.0f;
	if (t0 && t1)
	{
		// VR_AGGT_Saw69();
		qc::VR_AGGT_Saw69();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(cvar_hget(cvarh_scratch1) > 0)
		t0 = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
		if (QI(t0))
		{
			// vr_aggt_case69 = cvar_hget(cvarh_scratch1) - 1; // (that case alone)
			G->vr_aggt_case69 = qbi::cvar_hget(G->cvarh_scratch1) - 1.0f;
		}
		// p.flags = p.flags | FL_NOTARGET;
		QSETF(p, fld::flags, 731665, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 80);
		I(OFS_RETURN) = qc::VR_AGT_Spawn(4.0f, 80.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = I(OFS_RETURN);
		// g.health = 400; // (a throw's or a landing's impact damage, vr_ragimpact.qc, never kills it: a death drops it anyway)
		QSETF(g_, fld::health, 731675, 400.0f);
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_aggt_drop_at = 0;
		G->vr_aggt_drop_at = 0.0f;
		// vr_aggt_still = 0;
		G->vr_aggt_still = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_aggt_t0 + 0.3)
		t0 = !E(g_)->takedamage;
		if (!QI(t0))
		{
			t1 = G->time < (G->vr_aggt_t0 + 0.300000012f);
		}
		if (t0 || t1)
		{
			// return; // (started)
			QCPP_LEAVE(); return;
		}
		// if(g.vr_wp_pack)
		if (E(g_)->vr_wp_pack)
		{
			// remove(g.vr_wp_pack); // (a worn pack torn off by the landing can hit its weapon: another rule)
			QBUILTIN(qb::remove, QF(E(g_)->vr_wp_pack));
			// g.vr_wp_pack = world;
			QSETI(g_, fld::vr_wp_pack, 731696, G->world);
		}
		// makevectors('0 1 0' * g.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// vector back = v_forward * -1;
		back = G->v_forward * -1.0f;
		// float c = vr_aggt_case69;
		c = G->vr_aggt_case69;
		// float r = 0;
		r = 0.0f;
		// entity oldself = self;
		oldself = G->self;
		// if(c == 0 || c == 6)
		if ((c == 0.0f) || (c == 6.0f))
		{
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start(g_);
			// r = ragdollshovetopple(g, back, 1, FALSE, 40);
			r = QBUILTINF(qb::ragdollshovetopple, g_, back, 1.0f, G->cVR_OffHand, 40.0f);
			// else if(c == 1 || c == 2)
		}
		else if ((c == 1.0f) || (c == 2.0f))
		{
			// self = p;
			G->self = p;
			// r = VR_FoeGrab_Lift(g, cvar_hget(cvarh_vr_foegrab_lift_up), 2);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_foegrab_lift_up);
			r = qc::VR_FoeGrab_Lift(g_, F(OFS_RETURN), 2.0f);
			// self = oldself;
			G->self = oldself;
			// else if(c == 3)
		}
		else if (c == 3.0f)
		{
			// self = p;
			G->self = p;
			// r = VR_FoeGrab_Throw(g, g.angles_y + 90, -1);
			r = qc::VR_FoeGrab_Throw(g_, E(g_)->angles.y + 90.0f, -1.0f);
			// self = oldself;
			G->self = oldself;
			// else
			// r = VR_KdTrig_Bump(VR_KDT_TACKLE, g, p, cvar_hget(cvarh_vr_kdtrig_tackle_weight), back, c == 4 ? 1 : 2, "the test's charge");
		}
		else
		{
			t1 = qbi::cvar_hget(G->cvarh_vr_kdtrig_tackle_weight);
			if (c == 4.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 2.0f;
			}
			r = qc::VR_KdTrig_Bump(G->FL_CLIENT_, g_, p, t1, back, ternary, QSTR(73460, "the test's charge"));
			// VR_AGT_Print(sprintf("holdon %s: begun (%g), down %g", VR_AGGT_Name69(c), r, g.vr_knockdown));
		}
		I(OFS_RETURN) = qc::VR_AGGT_Name69(c);
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73461, "holdon %s: begun (%g), down %g"), F(OFS_RETURN), r, E(g_)->vr_knockdown)));
		// vr_aggt_t0 = time;
		G->vr_aggt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// float t = time - vr_aggt_t0;
		t = G->time - G->vr_aggt_t0;
		// if(!vr_aggt_drop_at && !g.vr_ag_prop)
		if (!G->vr_aggt_drop_at && QCPP_ENOT(E(g_)->vr_ag_prop))
		{
			// vr_aggt_drop_at = time;
			G->vr_aggt_drop_at = G->time;
		}
		// if((vr_aggt_case69 == 2 || vr_aggt_case69 == 6) && t >= 0.35 && t - frametime < 0.35)
		t0 = (G->vr_aggt_case69 == 2.0f) || (G->vr_aggt_case69 == 6.0f);
		t1 = t >= 0.349999994f;
		if ((t0 && t1) && (t - G->frametime) < 0.349999994f)
		{
			// makevectors('0 1 0' * g.angles_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
			// ragdollfling(g, vr_aggt_case69 == 2 ? '0 0 -8' * u : (v_forward * -1 + '0 0 0.3') * 8 * u);
			if (G->vr_aggt_case69 == 2.0f)
			{
				ternary_77493 = glm::vec3(0.0f, 0.0f, -8.0f) * u;
			}
			else
			{
				ternary_77493 = (((G->v_forward * -1.0f) + glm::vec3(0.0f, 0.0f, 0.300000012f)) * 8.0f) * u;
			}
			QBUILTIN(qb::ragdollfling, g_, ternary_77493);
		}
		// vr_aggt_still = (g.vr_knockdown && vlen(g.vr_ag_fall_v) < 10 && t > 0.5) ? vr_aggt_still + 1 : 0;
		t0 = E(g_)->vr_knockdown;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = qbi::vlen(E(g_)->vr_ag_fall_v) < 10.0f;
		}
		t0 = t0 && t1;
		if (t0 && (t > 0.5f))
		{
			ternary_77496 = G->vr_aggt_still + 1.0f;
		}
		else
		{
			ternary_77496 = 0.0f;
		}
		G->vr_aggt_still = ternary_77496;
		// if(vr_aggt_still < 15 && t < 4 && g.vr_knockdown)
		t0 = (G->vr_aggt_still < 15.0f) && (t < 4.0f);
		t1 = E(g_)->vr_knockdown;
		if (t0 && t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// float most = cvar_hget(cvarh_vr_agrunt_fall_keep_impact) * u;
		most = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_keep_impact) * u;
		// float dropped = vr_aggt_drop_at > 0;
		dropped = G->vr_aggt_drop_at > 0.0f;
		// float hard = g.vr_ag_fall_hit >= most;
		hard = E(g_)->vr_ag_fall_hit >= most;
		// float ok = dropped == hard && (!dropped || vr_aggt_drop_at >= g.vr_ag_fall_hit_at);
		t0 = dropped == hard;
		if (QI(t0))
		{
			t1 = !dropped || G->vr_aggt_drop_at >= E(g_)->vr_ag_fall_hit_at;
		}
		ok = t0 && t1;
		// VR_AGGT_Name69(vr_aggt_case69), dropped ? sprintf("dropped at %.2f s", vr_aggt_drop_at - vr_aggt_t0) : "kept",
		I(OFS_RETURN) = qc::VR_AGGT_Name69(G->vr_aggt_case69);
		t1 = F(OFS_RETURN);
		if (dropped != 0.0f)
		{
			t0 = QBUILTINF(qb::sprintf, QSTR(73463, "dropped at %.2f s"), G->vr_aggt_drop_at - G->vr_aggt_t0);
			ternary_77502 = QI(t0);
		}
		else
		{
			ternary_77502 = QSTR(72795, "kept");
			// g.vr_ag_fall_hit / u, g.vr_ag_fall_hit_at ? g.vr_ag_fall_hit_at - vr_aggt_t0 : -1, most / u, g.vr_ag_fall_fling / u,
		}
		t0 = E(g_)->vr_ag_fall_hit / u;
		if (E(g_)->vr_ag_fall_hit_at != 0.0f)
		{
			ternary_77503 = E(g_)->vr_ag_fall_hit_at - G->vr_aggt_t0;
		}
		else
		{
			ternary_77503 = -1.0f;
		}
		// g.vr_ag_fall_down / u);
		a = QBUILTINI(qb::sprintf, QSTR(73462, "holdon %s: %s; hardest impact %.1f m/s (at %.2f s; lets go a..."), t1, ternary_77502, t0, ternary_77503, most / u, E(g_)->vr_ag_fall_fling / u, E(g_)->vr_ag_fall_down / u);
		// VR_AGT_Check(strcat(a, ":"), ok);
		qc::VR_AGT_Check(QI(QBUILTINF(qb::strcat, a, QSTR(72400, ":"))), ok);
		// vr_aggt_case69 = vr_aggt_case69 + 1;
		G->vr_aggt_case69 = G->vr_aggt_case69 + 1.0f;
		// vr_agt_step = cvar_hget(cvarh_scratch1) > 0 ? 9 : 0; // (after the falls, the chainsaw's three: VR_AGGT_Saw69)
		t0 = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
		if (QI(t0))
		{
			ternary_77504 = 9.0f;
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		G->vr_agt_step = ternary_77504;
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_aggt_case69 = 0;
	G->vr_aggt_case69 = 0.0f;
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear();
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	QSETF(p, fld::flags, 731902, t0);
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51434, "vr_agrunt_test"), QSTR(53518, "0"));
	// };
	QCPP_LEAVE(); return;
}

// vr_armedgrunt_grab_test.qc:751
void VR_AGGT_Frame (float t)
{
	QCPP_ENTERF(21141, 4);
	// if(t == 67 || t == 209)
	if ((t == 67.0f) || (t == 209.0f))
	{
		// vr_aggt_which = t == 209;
		G->vr_aggt_which = t == 209.0f;
		// VR_AGGT_Run();
		qc::VR_AGGT_Run();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(t == 68) { VR_AGGT_Dual68(); }
	if (t == 68.0f)
	{
		qc::VR_AGGT_Dual68();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(t == 69) { VR_AGGT_Hold69(); }
	if (t == 69.0f)
	{
		qc::VR_AGGT_Hold69();
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_aggt_strike_ok ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_strike_ok (F(OFS_PARM0));
}
void ArraySet_vr_aggt_strike_ok ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_strike_ok (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_aggt_strike_n ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_strike_n (F(OFS_PARM0));
}
void ArraySet_vr_aggt_strike_n ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_strike_n (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_aggt_all_ok ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_all_ok (F(OFS_PARM0));
}
void ArraySet_vr_aggt_all_ok ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_all_ok (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_aggt_all_n ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_aggt_all_n (F(OFS_PARM0));
}
void ArraySet_vr_aggt_all_n ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_aggt_all_n (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGGT_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGGT_Wid (F(OFS_PARM0));
}
void VR_AGGT_Dual ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGGT_Dual (F(OFS_PARM0));
}
void VR_AGGT_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGGT_Name (F(OFS_PARM0));
}
void VR_AGGT_StateName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGGT_StateName (F(OFS_PARM0));
}
void VR_AGGT_Target ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGGT_Target (I(OFS_PARM0));
}
void VR_AGGT_Wanted ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGGT_Wanted ();
}
void VR_AGGT_GroupEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGGT_GroupEnd ();
	QCPP_DONEG();
}
void VR_AGGT_Next ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGGT_Next ();
}
void VR_AGGT_InState ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGGT_InState (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_AGGT_StepIn ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGGT_StepIn (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AGGT_Run ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGGT_Run ();
	QCPP_DONEG();
}
void VR_AGGT_Dual68 ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGGT_Dual68 ();
	QCPP_DONEG();
}
void VR_AGGT_Saw69 ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGGT_Saw69 ();
	QCPP_DONEG();
}
void VR_AGGT_Name69 ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGGT_Name69 (F(OFS_PARM0));
}
void VR_AGGT_Hold69 ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGGT_Hold69 ();
	QCPP_DONEG();
}
void VR_AGGT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGGT_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
