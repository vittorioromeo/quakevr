// vr_armedgrunt_bayonet_test.cpp -- the game code of QuakeC's vr_armedgrunt_bayonet_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_bayonet_test.h"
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
constexpr int classname = 28;
constexpr int nextthink = 46;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int cvar_set = 49;
constexpr int sprintf = 65;
constexpr int localcmd = 39;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int vectoyaw = 12;
constexpr int remove = 14;
constexpr int setmodel = 4;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGBY_ShotAt = 20954;
constexpr int VR_AGBY_Chances = 20955;
constexpr int VR_AGBY_ChancesBack = 20956;
constexpr int VR_AGBY_Spawn = 20957;
constexpr int VR_AGBY_Has = 20958;
constexpr int VR_AGBY_End = 20959;
constexpr int VR_AGBY_To = 20960;
constexpr int VR_AGBY_Frame = 20961;
constexpr int VR_AGBY_SpawnOne = 20962;
constexpr int VR_AGBY_StripFrame = 20963;
constexpr int VR_AGBY_LoopStop = 20964;
constexpr int VR_AGBY_LoopFrame = 20965;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_bayonet_test.qc:36
float VR_AGBY_ShotAt (float i)
{
	const FnFrame frame (fnum::VR_AGBY_ShotAt, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	// return i == 0 ? 0 : i == 1 ? 0.16 : i == 2 ? 0.31 : i == 3 ? 0.37 : i == 4 ? 0.42 : i == 5 ? 0.49 : i == 6 ? 0.62 : 0.85;
	if (i == 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = 0.159999996f;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = 0.310000002f;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = 0.370000005f;
			}
			else
			{
				if (i == 4.0f)
				{
					ternary_77504 = 0.419999987f;
				}
				else
				{
					if (i == 5.0f)
					{
						ternary_77505 = 0.49000001f;
					}
					else
					{
						if (i == 6.0f)
						{
							ternary_77506 = 0.620000005f;
						}
						else
						{
							ternary_77506 = 0.850000024f;
						}
						ternary_77505 = ternary_77506;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_bayonet_test.qc:41
void VR_AGBY_Chances (int xVal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_Chances, 3);
	// cvar_set("vr_agrunt_bayonet_chance_easy", xVal);
	QBUILTIN(qb::cvar_set, QSTR(51232, "vr_agrunt_bayonet_chance_easy"), xVal);
	// cvar_set("vr_agrunt_bayonet_chance_normal", xVal);
	QBUILTIN(qb::cvar_set, QSTR(51235, "vr_agrunt_bayonet_chance_normal"), xVal);
	// cvar_set("vr_agrunt_bayonet_chance_hard", xVal);
	QBUILTIN(qb::cvar_set, QSTR(51233, "vr_agrunt_bayonet_chance_hard"), xVal);
	// cvar_set("vr_agrunt_bayonet_chance_nm", xVal);
	QBUILTIN(qb::cvar_set, QSTR(51234, "vr_agrunt_bayonet_chance_nm"), xVal);
	// };
}

// vr_armedgrunt_bayonet_test.qc:49
void VR_AGBY_ChancesBack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_ChancesBack, 2);
	// cvar_set("vr_agrunt_bayonet_chance_easy", ftos(vr_agby_keep1));
	F(OFS_PARM0) = G->vr_agby_keep1;
	QCPP_BUILTIN(714627, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(51232, "vr_agrunt_bayonet_chance_easy");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(714630, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_bayonet_chance_normal", ftos(vr_agby_keep2));
	F(OFS_PARM0) = G->vr_agby_keep2;
	QCPP_BUILTIN(714632, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(51235, "vr_agrunt_bayonet_chance_normal");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(714635, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_bayonet_chance_hard", ftos(vr_agby_keep3));
	F(OFS_PARM0) = G->vr_agby_keep3;
	QCPP_BUILTIN(714637, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(51233, "vr_agrunt_bayonet_chance_hard");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(714640, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_bayonet_chance_nm", ftos(vr_agby_keep4));
	F(OFS_PARM0) = G->vr_agby_keep4;
	QCPP_BUILTIN(714642, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(51234, "vr_agrunt_bayonet_chance_nm");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(714645, 2, 49); // cvar_set
	// };
}

// vr_armedgrunt_bayonet_test.qc:58
int VR_AGBY_Spawn (float wid, float dist, int xChance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_Spawn, 2);
	int g_;
	// vr_agby_keep1 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_easy);
	G->vr_agby_keep1 = qbi::cvar_hget(G->cvarh_vr_agrunt_bayonet_chance_easy);
	// vr_agby_keep2 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_normal);
	G->vr_agby_keep2 = qbi::cvar_hget(G->cvarh_vr_agrunt_bayonet_chance_normal);
	// vr_agby_keep3 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_hard);
	G->vr_agby_keep3 = qbi::cvar_hget(G->cvarh_vr_agrunt_bayonet_chance_hard);
	// vr_agby_keep4 = cvar_hget(cvarh_vr_agrunt_bayonet_chance_nm);
	G->vr_agby_keep4 = qbi::cvar_hget(G->cvarh_vr_agrunt_bayonet_chance_nm);
	// VR_AGBY_Chances(xChance);
	qc::VR_AGBY_Chances(xChance);
	// entity g = VR_AGT_Spawn(wid, dist);
	g_ = qc::VR_AGT_Spawn(wid, dist);
	// VR_AGBY_ChancesBack();
	qc::VR_AGBY_ChancesBack();
	// return g;
	return g_;
}

// vr_armedgrunt_bayonet_test.qc:69
float VR_AGBY_Has (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_Has, 3);
	int t1 = I(87690); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity g) VR_AGBY_Has = { return g && g.vr_ag_prop && VR_Attach_Of(g.vr_ag_prop.weaponinst) == VR_ATT_BAYONET; };
	t0 = QI(QF(g_) && E(g_)->vr_ag_prop.bits ());
	if (t0)
	{
		F(OFS_RETURN) = qc::VR_Attach_Of(QI(E(E(g_)->vr_ag_prop)->weaponinst.bits ()));
		t1 = QI(F(OFS_RETURN) == G->TRUE_);
	}
	return QF(t0) && QF(t1);
}

// vr_armedgrunt_bayonet_test.qc:72
void VR_AGBY_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_End, 2);
	// localcmd("-grabmain\n-graboff\nvr_test_handcontact 1 0\n");
	I(OFS_PARM0) = QSTR(72880, "-grabmain\n-graboff\nvr_test_handcontact 1 0\n");
	QCPP_BUILTIN(714677, 1, 39); // localcmd
	// cvar_set("vr_agrunt_test", "0");
	I(OFS_PARM0) = QSTR(51441, "vr_agrunt_test");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(714680, 2, 49); // cvar_set
	// };
}

// vr_armedgrunt_bayonet_test.qc:78
void VR_AGBY_To (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_To, 4);
	// vr_agby_case = xCase;
	G->vr_agby_case = xCase;
	// vr_agby_n = 0;
	G->vr_agby_n = 0.0f;
	// vr_agt_until = time + 12;
	G->vr_agt_until = G->time + 12.0f;
	// };
}

// vr_armedgrunt_bayonet_test.qc:85
void VR_AGBY_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_Frame, 5);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float t2 = F(77514); // (read before written on a path: the VM's slot)
	float t4 = F(77516); // (read before written on a path: the VM's slot)
	float ternary, dmg, t0, t3, t6, t8, t9, t10, t12, t13;
	int p, g_, a, b, c, os1, os, w, c5, os5, r6, t5;
	glm::vec3 v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// vr_agby_n = vr_agby_n + 1;
	G->vr_agby_n = G->vr_agby_n + 1.0f;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// entity a = VR_AGBY_Spawn(WID_SHOTGUN, 140, "1");
		a = qc::VR_AGBY_Spawn(4.0f, 140.0f, QSTR(54853, "1"));
		// entity b = VR_AGBY_Spawn(WID_AXE, 140, "1");
		b = qc::VR_AGBY_Spawn(2.0f, 140.0f, QSTR(54853, "1"));
		// entity c = VR_AGBY_Spawn(WID_SHOTGUN, 140, "0");
		c = qc::VR_AGBY_Spawn(4.0f, 140.0f, QSTR(53525, "0"));
		// a.vr_ag_prop ? VR_Attach_Of(a.vr_ag_prop.weaponinst) : -1), VR_AGBY_Has(a));
		if (E(a)->vr_ag_prop)
		{
			t0 = qc::VR_Attach_Of(QI(E(E(a)->vr_ag_prop)->weaponinst.bits ()));
			ternary = t0;
		}
		else
		{
			ternary = -1.0f;
		}
		QBUILTIN(qb::sprintf, QSTR(72881, "agbayonet: chance 1: a shotgun grunt spawns with a bayonet o..."), ternary);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_AGBY_Has(a);
		qc::VR_AGT_Check(QI(t0), F(OFS_RETURN));
		// VR_AGT_Check("agbayonet: chance 1: an axe grunt has none", b.vr_ag_prop && !VR_AGBY_Has(b));
		t0 = E(b)->vr_ag_prop.bits ();
		if (QI(t0))
		{
			t1 = !qc::VR_AGBY_Has(b);
		}
		qc::VR_AGT_Check(QSTR(72882, "agbayonet: chance 1: an axe grunt has none"), float(t0 && t1));
		// VR_AGT_Check("agbayonet: chance 0: a shotgun grunt has none", c.vr_ag_prop && !VR_AGBY_Has(c));
		t0 = E(c)->vr_ag_prop.bits ();
		if (QI(t0))
		{
			t1 = !qc::VR_AGBY_Has(c);
		}
		qc::VR_AGT_Check(QSTR(72883, "agbayonet: chance 0: a shotgun grunt has none"), float(t0 && t1));
		// VR_AGT_Remove(b);
		qc::VR_AGT_Remove(b);
		// VR_AGT_Remove(c);
		qc::VR_AGT_Remove(c);
		// vr_agt_grunt = g = a;
		g_ = a;
		G->vr_agt_grunt = Ent (a);
		// vr_agby_rec = a.vr_ag_prop.weaponinst;
		G->vr_agby_rec = E(E(a)->vr_ag_prop)->weaponinst;
		// localcmd("vr_mock_hand main 0.25 0.8 -0.05 70 0 0\n"); // (your guard down: the gun at your hip)
		QBUILTIN(qb::localcmd, QSTR(72858, "vr_mock_hand main 0.25 0.8 -0.05 70 0 0\n"));
		// makevectors([0, p.angles_y, 0]);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// setorigin(g, [p.origin_x, p.origin_y, g.origin_z] + v_forward * 60); // (up close: in its shove's reach)
		v0.x = E(p)->origin.x;
		v0.y = E(p)->origin.y;
		v0.z = E(g_)->origin.z;
		QBUILTIN(qb::setorigin, g_, v0 + (G->v_forward * 60.0f));
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt(g_);
		// vr_agby_s0 = vr_agp_stabs;
		G->vr_agby_s0 = G->vr_agp_stabs;
		// vr_agby_d0 = vr_ag_player_dmg;
		G->vr_agby_d0 = G->vr_ag_player_dmg;
		// vr_agby_thrust = 0;
		G->vr_agby_thrust = 0.0f;
		// VR_AGBY_To(1);
		qc::VR_AGBY_To(1.0f);
		// return;
		return;
	}
	// if(time >= vr_agt_until)
	if (G->time >= G->vr_agt_until)
	{
		// vr_ag_close_holds, g.vr_ag_strikes));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(72884, "agbayonet: close shoves %g steps %g holds %g, its strikes %g"), G->vr_ag_close_shoves, G->vr_ag_close_steps, G->vr_ag_close_holds, E(g_)->vr_ag_strikes)));
		// vr_agp_stabs - vr_agby_s0, vlen(g.origin - p.origin)), FALSE);
		t0 = G->vr_agp_stabs - G->vr_agby_s0;
		F(OFS_RETURN) = qbi::vlen(E(g_)->origin - E(p)->origin);
		F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(72885, "agbayonet: timed out in case %g (act %g, stabs %g, %.0f unit..."), G->vr_agby_case, E(g_)->vr_ag_act, t0, F(OFS_RETURN));
		F(OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL(714799, 2, qct::VR_AGT_Check);
		// VR_AGBY_End();
		qc::VR_AGBY_End();
		// return;
		return;
	}
	// if(vr_agby_case <= 2 && (!g || g.health <= 0))
	t0 = G->vr_agby_case <= 2.0f;
	if (QI(t0))
	{
		t1 = QCPP_ENOT(g_);
		if (!QI(t1))
		{
			t2 = E(g_)->health <= 0.0f;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// VR_AGT_Check("agbayonet: the grunt is gone", FALSE);
		qc::VR_AGT_Check(QSTR(72886, "agbayonet: the grunt is gone"), G->cVR_OffHand);
		// VR_AGBY_End();
		qc::VR_AGBY_End();
		// return;
		return;
	}
	// if(g.vr_ag_act == VR_AGP_THRUST && !vr_agby_thrust)
	t1 = !G->vr_agby_thrust;
	if ((E(g_)->vr_ag_act == G->QVR_HS_RIGHT_HIP_HOLSTER_) && t1)
	{
		// vr_agby_thrust = 1;
		G->vr_agby_thrust = 1.0f;
	}
	// if(vr_agby_case == 1)
	if (G->vr_agby_case == 1.0f)
	{
		// if(vr_agp_stabs <= vr_agby_s0)
		if (G->vr_agp_stabs <= G->vr_agby_s0)
		{
			// return;
			return;
		}
		// float dmg = vr_ag_player_dmg - vr_agby_d0;
		dmg = G->vr_ag_player_dmg - G->vr_agby_d0;
		// VR_AGT_Check(sprintf("agbayonet: up close it thrusts with the bayonet (act seen %g)", vr_agby_thrust), vr_agby_thrust);
		F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(72887, "agbayonet: up close it thrusts with the bayonet (act seen %g..."), G->vr_agby_thrust);
		F(OFS_PARM1) = G->vr_agby_thrust;
		QCPP_CALL(714833, 2, qct::VR_AGT_Check);
		// cvar_hget(cvarh_vr_agrunt_melee_dmg_fist)), vr_agp_stab_on == p &&
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_agrunt_melee_dmg_fist);
		QBUILTIN(qb::sprintf, QSTR(72888, "agbayonet: its stab lands on you, %g damage (the punch's %g)"), G->vr_agp_stab_dmg, F(OFS_RETURN));
		t0 = G->vr_agp_stab_on.ofs () == p;
		t1 = F(OFS_RETURN);
		if (QI(t0))
		{
			// vr_agp_stab_dmg == cvar_hget(cvarh_vr_agrunt_melee_dmg_bayonet) && vr_agp_stab_dmg > cvar_hget(cvarh_vr_agrunt_melee_dmg_fist));
			t2 = G->vr_agp_stab_dmg == qbi::cvar_hget(G->cvarh_vr_agrunt_melee_dmg_bayonet);
		}
		t0 = t0 && t2;
		if (QI(t0))
		{
			t2 = G->vr_agp_stab_dmg > qbi::cvar_hget(G->cvarh_vr_agrunt_melee_dmg_fist);
		}
		qc::VR_AGT_Check(QI(t1), float(t0 && t2));
		// VR_AGT_Check(sprintf("agbayonet: ... and hurts you (%.0f damage counted)", dmg), dmg > 0);
		QBUILTIN(qb::sprintf, QSTR(72889, "agbayonet: ... and hurts you (%.0f damage counted)"), dmg);
		qc::VR_AGT_Check(QI(F(OFS_RETURN)), float(dmg > 0.0f));
		// VR_AGT_Check("agbayonet: ... never stuck in you (nothing of its stuck to you)", !VR_AxeStick_IsStuck(g.vr_ag_prop));
		t0 = !qc::VR_AxeStick_IsStuck(QI(E(g_)->vr_ag_prop.bits ()));
		qc::VR_AGT_Check(QSTR(72890, "agbayonet: ... never stuck in you (nothing of its stuck to y..."), t0);
		// entity os1 = self;
		os1 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_CROWBAR, 0, 0); // (the meleerules test's guard: the crowbar across)
		qc::VRGiveEntWeapon(p, G->TRUE_, 17.0f, 0.0f, 0.0f);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo();
		// self = os1;
		G->self = Ent (os1);
		// localcmd("vr_mock_hand off -0.35 0.85 0 0 0 0\nvr_mock_hand main 0.15 1.35 -0.35 0 90 0\nwait5\nimpulse 249\n");
		QBUILTIN(qb::localcmd, QSTR(72891, "vr_mock_hand off -0.35 0.85 0 0 0 0\nvr_mock_hand main 0.15 1..."));
		// vr_agby_p0 = vr_parry_count;
		G->vr_agby_p0 = G->vr_parry_count;
		// VR_AGBY_To(2);
		qc::VR_AGBY_To(2.0f);
		// return;
		return;
	}
	// if(vr_agby_case == 2)
	if (G->vr_agby_case == 2.0f)
	{
		// if(vr_agby_n < 3 || (vr_agby_s0 >= 0 && g.vr_ag_act))
		t0 = G->vr_agby_n < 3.0f;
		if (!QI(t0))
		{
			t1 = (G->vr_agby_s0 >= 0.0f) && E(g_)->vr_ag_act;
		}
		if (t0 || t1)
		{
			// return; // (the guard's hand in place; the last thrust over)
			return;
		}
		// if(vr_agby_s0 >= 0)
		if (G->vr_agby_s0 >= 0.0f)
		{
			// entity os = self;
			os = G->self.ofs ();
			// self = g;
			G->self = Ent (g_);
			// VR_AGP_Thrust(); // (its next thrust at once, not after its shove's cool-down)
			qc::VR_AGP_Thrust();
			// self = os;
			G->self = Ent (os);
			// vr_agby_s0 = -1; // (forced)
			G->vr_agby_s0 = -1.0f;
			// vr_agby_p0 = vr_parry_count;
			G->vr_agby_p0 = G->vr_parry_count;
			// return;
			return;
		}
		// if(g.vr_ag_act == VR_AGP_THRUST && vr_agby_thrust < 2)
		if ((E(g_)->vr_ag_act == G->QVR_HS_RIGHT_HIP_HOLSTER_) && (G->vr_agby_thrust < 2.0f))
		{
			// VR_AGT_Check("agbayonet: its thrust is a parryable melee blow (VR_Parry_MeleeMonster)", VR_Parry_MeleeMonster(g));
			F(OFS_RETURN) = qc::VR_Parry_MeleeMonster(g_);
			qc::VR_AGT_Check(QSTR(72892, "agbayonet: its thrust is a parryable melee blow (VR_Parry_Me..."), F(OFS_RETURN));
			// vr_agby_thrust = 2;
			G->vr_agby_thrust = 2.0f;
		}
		// if(g.vr_ag_act)
		if (E(g_)->vr_ag_act != 0.0f)
		{
			// return;
			return;
		}
		// VR_AGT_Print(sprintf("agbayonet: parries of its thrust in the mock: %g (stab on %s)", vr_parry_count - vr_agby_p0,
		// vr_agp_stab_on.classname));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(72893, "agbayonet: parries of its thrust in the mock: %g (stab on %s..."), G->vr_parry_count - G->vr_agby_p0, E(G->vr_agp_stab_on)->classname.bits ())));
		// T_Damage(g, p, p, g.health + 5); // (its death: its gun falls)
		qc::T_Damage(g_, p, p, E(g_)->health + 5.0f);
		// VR_AGBY_To(3);
		qc::VR_AGBY_To(3.0f);
		// return;
		return;
	}
	// if(vr_agby_case == 3)
	t0 = G->vr_agby_case == 3.0f;
	if (QI(t0))
	{
		// entity w = find(world, classname, "thrown_weapon");
		w = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
		// while(w && w.weaponinst != vr_agby_rec)
		for (;;)
		{
			frame.loop (1);
			if (w)
			{
				t0 = E(w)->weaponinst != G->vr_agby_rec;
			}
			t0 = QF(w) && t0;
			if (!QI(t0)) break;
			// w = find(w, classname, "thrown_weapon");
			w = QBUILTINI(qb::find, w, fld::classname, QSTR(53762, "thrown_weapon"));
		}
		// }
		// if(!w)
		if (!w)
		{
			// return;
			return;
		}
		// if(vr_agt_grunt)
		if (G->vr_agt_grunt)
		{
			// VR_AGT_Check(sprintf("agbayonet: the gun it drops as it dies carries the bayonet (kind %g)", VR_Attach_Of(w.weaponinst)),
			F(OFS_RETURN) = qc::VR_Attach_Of(QI(E(w)->weaponinst.bits ()));
			QBUILTIN(qb::sprintf, QSTR(72894, "agbayonet: the gun it drops as it dies carries the bayonet (..."), F(OFS_RETURN));
			// VR_Attach_Of(w.weaponinst) == VR_ATT_BAYONET);
			t0 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_Attach_Of(QI(E(w)->weaponinst.bits ()));
			qc::VR_AGT_Check(QI(t0), float(F(OFS_RETURN) == G->TRUE_));
			// vr_agt_grunt = world;
			G->vr_agt_grunt = G->world;
			// vr_agby_n = 0;
			G->vr_agby_n = 0.0f;
		}
		// if(vr_agby_n < 60)
		if (G->vr_agby_n < 60.0f)
		{
			// return; // (lying still first)
			return;
		}
		// setorigin(p, [w.origin_x, w.origin_y - 30, p.origin_z]);
		v0.x = E(w)->origin.x;
		v0.y = E(w)->origin.y - 30.0f;
		v0.z = E(p)->origin.z;
		QBUILTIN(qb::setorigin, p, v0);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty(p, G->TRUE_);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty(p, G->cVR_OffHand);
		// VR_AGBY_To(4);
		qc::VR_AGBY_To(4.0f);
		// return;
		return;
	}
	// if(vr_agby_case == 4)
	if (G->vr_agby_case == 4.0f)
	{
		// if(vr_agby_n <= 12)
		if (G->vr_agby_n <= 12.0f)
		{
			// if(vr_agby_n % 3 == 1)
			t0 = qc::mod(G->vr_agby_n, 3.0f) == 1.0f;
			if (QI(t0))
			{
				// localcmd("vr_mock_hand_to main weaponpalm 0.5\n");
				QBUILTIN(qb::localcmd, QSTR(60081, "vr_mock_hand_to main weaponpalm 0.5\n"));
			}
			// if(vr_agby_n == 12)
			if (G->vr_agby_n == 12.0f)
			{
				// localcmd("vr_test_handcontact 1 1\n+grabmain\n"); // (attach test 79's pick-up: its grip pressed there)
				QBUILTIN(qb::localcmd, QSTR(60082, "vr_test_handcontact 1 1\n+grabmain\n"));
			}
			// return;
			return;
		}
		// if(VRGetEntWeaponInst(p, cVR_MainHand) != vr_agby_rec && vr_agby_n < 120)
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->TRUE_);
		if ((I(OFS_RETURN) != G->vr_agby_rec.ofs ()) && (G->vr_agby_n < 120.0f))
		{
			// return;
			return;
		}
		// VRGetEntWeapon(p, cVR_MainHand)), VRGetEntWeaponInst(p, cVR_MainHand) == vr_agby_rec && vr_agby_rec.wi_attach == VR_ATT_BAYONET);
		t0 = E(p)->weapon;
		QBUILTIN(qb::sprintf, QSTR(72895, "agbayonet: your hand takes it up: the same record, the bayon..."), t0 + (E(p)->weapon2 * 0.0f));
		t2 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, G->TRUE_);
		t3 = I(OFS_RETURN) == G->vr_agby_rec.ofs ();
		if (QI(t3))
		{
			t4 = E(G->vr_agby_rec)->wi_attach == G->TRUE_;
		}
		qc::VR_AGT_Check(QI(t2), float(t3 && t4));
		// localcmd("vr_test_handcontact 1 0\n+graboff\nwait2\nimpulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(72896, "vr_test_handcontact 1 0\n+graboff\nwait2\nimpulse 52\n"));
		// VR_AGBY_To(5);
		qc::VR_AGBY_To(5.0f);
		// return;
		return;
	}
	// if(vr_agby_case == 5)
	if (G->vr_agby_case == 5.0f)
	{
		// if(vr_agby_n < 8)
		if (G->vr_agby_n < 8.0f)
		{
			// return;
			return;
		}
		// entity c5 = VR_Carry_Held(p, cVR_OffHand);
		c5 = qc::VR_Carry_Held(p, G->cVR_OffHand);
		// vr_agby_rec.wi_attach, c5.classname, VRGetEntWeapon(p, cVR_OffHand), VRGetEntWeapon(p, cVR_MainHand)),
		t4 = E(p)->weapon2;
		t6 = E(p)->weapon;
		QBUILTIN(qb::sprintf, QSTR(72897, "agbayonet: the Attach key takes the bayonet off into your of..."), E(G->vr_agby_rec)->wi_attach, E(c5)->classname.bits (), (E(p)->weapon * 0.0f) + t4, t6 + (E(p)->weapon2 * 0.0f));
		// vr_agby_rec.wi_attach == 0 && c5 != world && c5.classname == "vr_bayonet");
		t8 = F(OFS_RETURN);
		t9 = c5 != G->world.ofs ();
		t5 = QI((E(G->vr_agby_rec)->wi_attach == 0.0f) && t9);
		if (t5)
		{
			t9 = QCPP_SEQ(E(c5)->classname, QSTR(55084, "vr_bayonet"));
		}
		qc::VR_AGT_Check(QI(t8), float(QF(t5) && t9));
		// entity os5 = self;
		os5 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_NAILGUN, 0, 0);
		qc::VRGiveEntWeapon(p, G->TRUE_, 6.0f, 0.0f, 0.0f);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo();
		// self = os5;
		G->self = Ent (os5);
		// localcmd("impulse 52\n");
		QBUILTIN(qb::localcmd, QSTR(60104, "impulse 52\n"));
		// VR_AGBY_To(6);
		qc::VR_AGBY_To(6.0f);
		// return;
		return;
	}
	// if(vr_agby_case == 6)
	if (G->vr_agby_case == 6.0f)
	{
		// if(vr_agby_n < 8)
		if (G->vr_agby_n < 8.0f)
		{
			// return;
			return;
		}
		// entity r6 = VRGetEntWeaponInst(p, cVR_MainHand);
		r6 = qc::VRGetEntWeaponInst(p, G->TRUE_);
		// VR_AGT_Check(sprintf("agbayonet: ... and on a nailgun (weapon %g, kind %g, the off hand empty %g)", VRGetEntWeapon(p, cVR_MainHand),
		t5 = QI(E(p)->weapon);
		t10 = QF(t5) + (E(p)->weapon2 * 0.0f);
		// VR_Attach_Of(r6), VR_Carry_Held(p, cVR_OffHand) == world), VRGetEntWeapon(p, cVR_MainHand) == WID_NAILGUN &&
		F(OFS_RETURN) = qc::VR_Attach_Of(r6);
		t9 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
		t9 = QBUILTINF(qb::sprintf, QSTR(72898, "agbayonet: ... and on a nailgun (weapon %g, kind %g, the off..."), t10, t9, float(I(OFS_RETURN) == G->world.ofs ()));
		t10 = E(p)->weapon;
		t13 = t10 + (E(p)->weapon2 * 0.0f);
		t12 = t13 == 6.0f;
		if (QI(t12))
		{
			// VR_Attach_Of(r6) == VR_ATT_BAYONET && VR_Carry_Held(p, cVR_OffHand) == world);
			F(OFS_RETURN) = qc::VR_Attach_Of(r6);
			t13 = F(OFS_RETURN) == G->TRUE_;
		}
		t12 = t12 && t13;
		if (QI(t12))
		{
			I(OFS_RETURN) = qc::VR_Carry_Held(p, G->cVR_OffHand);
			t13 = I(OFS_RETURN) == G->world.ofs ();
		}
		qc::VR_AGT_Check(QI(t9), float(t12 && t13));
		// VR_AGBY_End();
		qc::VR_AGBY_End();
	}
	// };
}

// vr_armedgrunt_bayonet_test.qc:280
void VR_AGBY_SpawnOne ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_SpawnOne, 1);
	// VR_AGPT_Clear();
	QCPP_CALL(715144, 0, qct::VR_AGPT_Clear);
	// vr_agt_grunt = VR_AGBY_Spawn(WID_SHOTGUN, 160, "1");
	F(OFS_PARM0) = 4.0f;
	F(OFS_PARM1) = 160.0f;
	I(OFS_PARM2) = QSTR(54853, "1");
	QCPP_CALL(715148, 3, qct::VR_AGBY_Spawn);
	G->vr_agt_grunt = Ent (I(OFS_RETURN));
	// VR_AGT_Hunt(vr_agt_grunt);
	I(OFS_PARM0) = G->vr_agt_grunt.ofs ();
	QCPP_CALL(715151, 1, qct::VR_AGT_Hunt);
	// VR_AGBY_Has(vr_agt_grunt)));
	I(OFS_PARM0) = G->vr_agt_grunt.ofs ();
	QCPP_CALL(715153, 1, qct::VR_AGBY_Has);
	F(OFS_PARM1) = E(G->vr_agt_grunt)->classname.bits ();
	I(OFS_PARM0) = QSTR(72899, "agbayonet: a %s with a bayonet (%g) 160 units ahead, hunting...");
	F(OFS_PARM2) = F(OFS_RETURN);
	QCPP_BUILTIN(715157, 3, 65); // sprintf
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_CALL(715159, 1, qct::VR_AGT_Print);
	// cvar_set("vr_agrunt_test", "0");
	I(OFS_PARM0) = QSTR(51441, "vr_agrunt_test");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(715162, 2, 49); // cvar_set
	// };
}

// vr_armedgrunt_bayonet_test.qc:291
void VR_AGBY_StripFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_StripFrame, 4);
	float t1 = F(87701); // (read before written on a path: the VM's slot)
	float side, s, t0;
	int p, g_, t, ternary, os;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float side = cvar_hget(cvarh_scratch1) == 0;
	side = qbi::cvar_hget(G->cvarh_scratch1) == 0.0f;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agt_grunt = g = VR_AGBY_Spawn(WID_SHOTGUN, 110, "1");
		I(OFS_RETURN) = qc::VR_AGBY_Spawn(4.0f, 110.0f, QSTR(54853, "1"));
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// if(!vr_agby_tgt)
		if (!G->vr_agby_tgt)
		{
			// vr_agby_tgt = spawn();
			G->vr_agby_tgt = Ent (QBUILTINI(qb::spawn));
		}
		// makevectors('0 1 0' * p.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// setorigin(vr_agby_tgt, g.origin + v_right * 60 + '0 0 6');
		QBUILTIN(qb::setorigin, G->vr_agby_tgt, (E(g_)->origin + (G->v_right * 60.0f)) + glm::vec3(0.0f, 0.0f, 6.0f));
		// setsize(vr_agby_tgt, '-8 -8 -24', '8 8 32');
		QBUILTIN(qb::setsize, G->vr_agby_tgt, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
		// vr_agby_shot = 0;
		G->vr_agby_shot = 0.0f;
		// vr_agt_until = time + 1.2; // (its gun up, aimed at its target)
		G->vr_agt_until = G->time + 1.20000005f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(!g || g.health <= 0)
	t0 = QCPP_ENOT(g_);
	if (!QI(t0))
	{
		t1 = E(g_)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// VR_AGT_Print("agbystrip: the grunt is gone");
		qc::VR_AGT_Print(QSTR(72900, "agbystrip: the grunt is gone"));
		// VR_AGT_Print("agbystrip: done");
		qc::VR_AGT_Print(QSTR(72901, "agbystrip: done"));
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
		// return;
		return;
	}
	// entity t = side ? vr_agby_tgt : p;
	if (side != 0.0f)
	{
		ternary = G->vr_agby_tgt.ofs ();
	}
	else
	{
		ternary = p;
	}
	t = ternary;
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// g.enemy = t;
		Ent (g_).set (&qfields::enemy, Ent (t));
		// g.nextthink = time + 1;
		t1 = QF(QCPP_ADDRESS(g_, fld::nextthink, 715224));
		QCPP_STOREP(QI(t1), QI(G->time + 1.0f));
		// g.angles_y = vectoyaw(t.origin - g.origin);
		QBUILTIN(qb::vectoyaw, E(t)->origin - E(g_)->origin);
		QSETF(g_, fld::angles_y, 715230, F(OFS_RETURN));
		// makevectors([0, g.angles_y, 0]);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// g.vr_ag_aim = v_forward; // (aimed at it: the thrust's start)
		Ent (g_).set (&qfields::vr_ag_aim, G->v_forward);
		// if(time < vr_agt_until)
		if (G->time < G->vr_agt_until)
		{
			// return;
			return;
		}
		// entity os = self;
		os = G->self.ofs ();
		// self = g;
		G->self = Ent (g_);
		// VR_AGP_Thrust();
		qc::VR_AGP_Thrust();
		// self = os;
		G->self = Ent (os);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
	}
	// float s = time - g.vr_ag_act_at;
	s = G->time - E(g_)->vr_ag_act_at;
	// if(vr_agby_shot < VR_AGBY_SHOTS && s >= VR_AGBY_ShotAt(vr_agby_shot))
	if (G->vr_agby_shot < G->FL_CLIENT_ && s >= qc::VR_AGBY_ShotAt(G->vr_agby_shot))
	{
		// VR_AGT_Print(sprintf("agbystrip: shot %g at %.2f s (act %g, out %.1f)", vr_agby_shot, s, g.vr_ag_act, vr_agp_thrust_out));
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(72902, "agbystrip: shot %g at %.2f s (act %g, out %.1f)"), G->vr_agby_shot, s, E(g_)->vr_ag_act, G->vr_agp_thrust_out)));
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
		// vr_agby_shot = vr_agby_shot + 1;
		G->vr_agby_shot = G->vr_agby_shot + 1.0f;
	}
	// if(vr_agby_shot >= VR_AGBY_SHOTS)
	if (G->vr_agby_shot >= G->FL_CLIENT_)
	{
		// g.think = SUB_Null; // (held after: nothing more of its AI)
		Ent (g_).set (&qfields::think, G->SUB_Null);
		// g.nextthink = -1;
		Ent (g_).set (&qfields::nextthink, -1.0f);
		// VR_AGT_Print("agbystrip: done");
		qc::VR_AGT_Print(QSTR(72901, "agbystrip: done"));
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	}
	// };
}

// vr_armedgrunt_bayonet_test.qc:365
void VR_AGBY_LoopStop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_LoopStop, 3);
	// if(vr_agt_grunt && vr_agt_grunt == vr_agby_lg)
	if (G->vr_agt_grunt.bits () && (G->vr_agt_grunt == G->vr_agby_lg))
	{
		// VR_AGT_Remove(vr_agby_lg); // (the loop's grunt only: the map's own kept)
		qc::VR_AGT_Remove(G->vr_agby_lg.ofs ());
		// vr_agby_lg = world;
		G->vr_agby_lg = G->world;
	}
	// if(vr_agby_tgt)
	if (G->vr_agby_tgt)
	{
		// remove(vr_agby_tgt);
		QBUILTIN(qb::remove, G->vr_agby_tgt);
		// vr_agby_tgt = world;
		G->vr_agby_tgt = G->world;
	}
	// VR_AGT_Print("agbyloop: stopped");
	qc::VR_AGT_Print(QSTR(72903, "agbyloop: stopped"));
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
}

// vr_armedgrunt_bayonet_test.qc:381
void VR_AGBY_LoopFrame (float atYou)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGBY_LoopFrame, 6);
	float ok, most, t0, t1;
	int p, g_, ternary, ternary_77503, t, ternary_77505, ternary_77507, os;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0 || !g || g.health <= 0 || g != vr_agby_lg)
	t1 = QCPP_ENOT(g_);
	t0 = (G->vr_agt_step == 0.0f) || t1;
	if (!QI(t0))
	{
		t1 = E(g_)->health <= 0.0f;
	}
	t0 = t0 || t1;
	t0 = t0 || (g_ != G->vr_agby_lg.ofs ());
	if (QI(t0))
	{
		// if(vr_agby_lg && vr_agby_lg.health > 0)
		if (G->vr_agby_lg)
		{
			t0 = E(G->vr_agby_lg)->health > 0.0f;
		}
		if (G->vr_agby_lg.bits () && t0)
		{
			// VR_AGT_Remove(vr_agby_lg); // (a loop before: its grunt only, the map's own kept)
			qc::VR_AGT_Remove(G->vr_agby_lg.ofs ());
		}
		// vr_agt_grunt = g = VR_AGBY_Spawn(WID_SHOTGUN, 110, "1");
		I(OFS_RETURN) = qc::VR_AGBY_Spawn(4.0f, 110.0f, QSTR(54853, "1"));
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// vr_agby_lg = g;
		G->vr_agby_lg = Ent (g_);
		// vr_agby_min = 999;
		G->vr_agby_min = 999.0f;
		// vr_agby_home = g.origin;
		G->vr_agby_home = E(g_)->origin;
		// if(!vr_agby_tgt)
		if (!G->vr_agby_tgt)
		{
			// vr_agby_tgt = spawn();
			G->vr_agby_tgt = Ent (QBUILTINI(qb::spawn));
			// vr_agby_tgt.classname = "vr_agby_dummy";
			Ent (G->vr_agby_tgt).set (&qfields::classname, game::Str (QSTR(72904, "vr_agby_dummy")));
		}
		// makevectors('0 1 0' * p.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// setmodel(vr_agby_tgt, atYou ? "" : "progs/player.mdl");
		if (atYou != 0.0f)
		{
			ternary = QSTR(53425, "");
		}
		else
		{
			ternary = QSTR(55482, "progs/player.mdl");
		}
		QBUILTIN(qb::setmodel, G->vr_agby_tgt, ternary);
		// setorigin(vr_agby_tgt, g.origin + v_right * 60);
		QBUILTIN(qb::setorigin, G->vr_agby_tgt, E(g_)->origin + (G->v_right * 60.0f));
		// setsize(vr_agby_tgt, '-8 -8 -24', '8 8 32');
		QBUILTIN(qb::setsize, G->vr_agby_tgt, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
		// vr_agby_tgt.angles_y = vectoyaw(g.origin - vr_agby_tgt.origin);
		QBUILTIN(qb::vectoyaw, E(g_)->origin - E(G->vr_agby_tgt)->origin);
		QSETF(G->vr_agby_tgt, fld::angles_y, 715351, F(OFS_RETURN));
		// vr_agby_loops = 0;
		G->vr_agby_loops = 0.0f;
		// vr_agby_next = time + 1.2; // (its gun up, aimed at its target)
		G->vr_agby_next = G->time + 1.20000005f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// g.classname, VR_AGBY_Has(g), atYou ? "you" : "a dummy, side on"));
		F(OFS_RETURN) = qc::VR_AGBY_Has(g_);
		t1 = F(OFS_RETURN);
		if (atYou != 0.0f)
		{
			ternary_77503 = QSTR(55862, "you");
		}
		else
		{
			ternary_77503 = QSTR(72906, "a dummy, side on");
		}
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(72905, "agbyloop: a %s with a bayonet (%g) thrusting on a loop at %s..."), E(g_)->classname.bits (), t1, ternary_77503)));
		// if(cvar_hget(cvarh_vr_agrunt_freeze))
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_freeze) != 0.0f;
		if (QI(t0))
		{
			// VR_AGT_Print("agbyloop: Hold Still (vr_agrunt_freeze) is on: it stands frozen until it is off");
			qc::VR_AGT_Print(QSTR(72907, "agbyloop: Hold Still (vr_agrunt_freeze) is on: it stands fro..."));
		}
		// return;
		return;
	}
	// entity t = atYou ? p : vr_agby_tgt;
	if (atYou != 0.0f)
	{
		ternary_77505 = p;
	}
	else
	{
		ternary_77505 = G->vr_agby_tgt.ofs ();
	}
	t = ternary_77505;
	// g.enemy = t;
	Ent (g_).set (&qfields::enemy, Ent (t));
	// if(g.vr_ag_act == VR_AGP_THRUST)
	if (E(g_)->vr_ag_act == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// vr_agby_min = min(vr_agby_min, vr_agp_thrust_out);
		G->vr_agby_min = qbi::min_(G->vr_agby_min, G->vr_agp_thrust_out);
		// vr_agby_max = max(vr_agby_max, vr_agp_thrust_out);
		G->vr_agby_max = qbi::max_(G->vr_agby_max, G->vr_agp_thrust_out);
		// return;
		return;
	}
	// g.nextthink = time + 1;
	Ent (g_).set (&qfields::nextthink, G->time + 1.0f);
	// if(vlen(g.origin - vr_agby_home) > 0.5)
	t0 = qbi::vlen(E(g_)->origin - G->vr_agby_home) > 0.5f;
	if (QI(t0))
	{
		// setorigin(g, vr_agby_home);
		QBUILTIN(qb::setorigin, g_, G->vr_agby_home);
	}
	// g.angles_y = vectoyaw(t.origin - g.origin);
	QBUILTIN(qb::vectoyaw, E(t)->origin - E(g_)->origin);
	QSETF(g_, fld::angles_y, 715413, F(OFS_RETURN));
	// makevectors([0, g.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
	// g.vr_ag_aim = v_forward;
	Ent (g_).set (&qfields::vr_ag_aim, G->v_forward);
	// if(vr_agby_loops > 0 && vr_agby_min < 999)
	if ((G->vr_agby_loops > 0.0f) && (G->vr_agby_min < 999.0f))
	{
		// float ok = vr_agby_min < -1 && vr_agby_max > 10 && fabs(vr_agp_thrust_out) < 1;
		t1 = G->vr_agby_max > 10.0f;
		ok = ((G->vr_agby_min < -1.0f) && t1) && qbi::fabs(G->vr_agp_thrust_out) < 1.0f;
		// VR_Test_Count(ok);
		qc::VR_Test_Count(ok);
		// VR_AGT_Print(sprintf("agbyloop: thrust %g %s: out %.1f .. %.1f", vr_agby_loops, ok ? "PASS" : "FAIL", vr_agby_min,
		if (ok != 0.0f)
		{
			ternary_77507 = QSTR(53506, "PASS");
		}
		else
		{
			ternary_77507 = QSTR(53507, "FAIL");
			// vr_agby_max));
		}
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(72908, "agbyloop: thrust %g %s: out %.1f .. %.1f"), G->vr_agby_loops, ternary_77507, G->vr_agby_min, G->vr_agby_max)));
		// vr_agby_min = 999;
		G->vr_agby_min = 999.0f;
		// float most = cvar_hget(cvarh_scratch2);
		most = qbi::cvar_hget(G->cvarh_scratch2);
		// if(most > 0 && vr_agby_loops >= most)
		if ((most > 0.0f) && (G->vr_agby_loops >= most))
		{
			// VR_Test_VerdictPart("agbyloop:");
			qc::VR_Test_VerdictPart(QSTR(72909, "agbyloop:"));
			// VR_AGBY_LoopStop();
			qc::VR_AGBY_LoopStop();
			// return;
			return;
		}
		// if(time < vr_agby_next)
	}
	if (G->time < G->vr_agby_next)
	{
		// return;
		return;
	}
	// entity os = self;
	os = G->self.ofs ();
	// self = g;
	G->self = Ent (g_);
	// VR_AGP_Thrust();
	qc::VR_AGP_Thrust();
	// self.vr_ag_act_hit = 2; // (no blow dealt: harmless, at you too)
	game::self ().set (&qfields::vr_ag_act_hit, 2.0f);
	// self = os;
	G->self = Ent (os);
	// vr_agby_loops = vr_agby_loops + 1;
	G->vr_agby_loops = G->vr_agby_loops + 1.0f;
	// vr_agby_min = 0;
	G->vr_agby_min = 0.0f;
	// vr_agby_max = 0;
	G->vr_agby_max = 0.0f;
	// vr_agby_next = time + VR_AGP_Length(g) + 0.8;
	F(OFS_RETURN) = qc::VR_AGP_Length(g_);
	G->vr_agby_next = (G->time + F(OFS_RETURN)) + 0.800000012f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGBY_ShotAt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGBY_ShotAt (F(OFS_PARM0));
}
void VR_AGBY_Chances ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_Chances (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGBY_ChancesBack ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_ChancesBack ();
	QCPP_DONEG();
}
void VR_AGBY_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGBY_Spawn (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_AGBY_Has ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGBY_Has (I(OFS_PARM0));
}
void VR_AGBY_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_End ();
	QCPP_DONEG();
}
void VR_AGBY_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_To (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGBY_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_Frame ();
	QCPP_DONEG();
}
void VR_AGBY_SpawnOne ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_SpawnOne ();
	QCPP_DONEG();
}
void VR_AGBY_StripFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_StripFrame ();
	QCPP_DONEG();
}
void VR_AGBY_LoopStop ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_LoopStop ();
	QCPP_DONEG();
}
void VR_AGBY_LoopFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGBY_LoopFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
