// vr_armedgrunt_shot_test.cpp -- the game code of QuakeC's vr_armedgrunt_shot_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_shot_test.h"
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
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int localcmd = 39;
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGST_Print = 20966;
constexpr int VR_AGST_Check = 20967;
constexpr int VR_AGST_Setup = 20968;
constexpr int VR_AGST_Target = 20969;
constexpr int VR_AGST_AimAt = 20970;
constexpr int VR_AGST_Fire = 20971;
constexpr int VR_AGST_Report = 20972;
constexpr int VR_AGS_TestFrame = 20973;
constexpr int VR_AGPJ_KindName = 20974;
constexpr int VR_AGPJ_WhereName = 20975;
constexpr int VR_AGPJ_Expect = 20976;
constexpr int VR_AGPJ_Damage = 20977;
constexpr int VR_AGPJ_AimAt = 20978;
constexpr int VR_AGPJ_Fire = 20979;
constexpr int VR_AGPJ_Report = 20980;
constexpr int VR_AGS_ProjTestFrame = 20981;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_shot_test.qc:50
void VR_AGST_Print (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Print, 3);
	// void(string s) VR_AGST_Print = { bprint(sprintf("agshot: %s\n", s)); };
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(72910, "agshot: %s\n"), s));
}

// vr_armedgrunt_shot_test.qc:53
void VR_AGST_Check (int what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Check, 2);
	int ternary;
	// VR_AGST_Print(sprintf("%s %s", what, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	qc::VR_AGST_Print(QI(QBUILTINF(qb::sprintf, QSTR(56300, "%s %s"), what, ternary)));
	// VR_Test_Count(ok);
	qc::VR_Test_Count(ok);
	// };
}

// vr_armedgrunt_shot_test.qc:60
float VR_AGST_Setup (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Setup, 8);
	// vr_agst_wid = WID_SHOTGUN;
	G->vr_agst_wid = 4.0f;
	// vr_agst_kind = 0;
	G->vr_agst_kind = 0.0f;
	// vr_agst_count = 1;
	G->vr_agst_count = 1.0f;
	// vr_agst_dist = 64;
	G->vr_agst_dist = 64.0f;
	// vr_agst_aim = 0;
	G->vr_agst_aim = 0.0f;
	// vr_agst_dual = FALSE;
	G->vr_agst_dual = G->cVR_OffHand;
	// cvar_set("vr_agrunt_shotdisarm_parts", ftos(vr_agst_keep_parts));
	QBUILTIN(qb::ftos, G->vr_agst_keep_parts);
	QBUILTIN(qb::cvar_set, QSTR(51410, "vr_agrunt_shotdisarm_parts"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_vol_shot_weapon", ftos(vr_agst_keep_size));
	QBUILTIN(qb::ftos, G->vr_agst_keep_size);
	QBUILTIN(qb::cvar_set, QSTR(51485, "vr_agrunt_vol_shot_weapon"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_vol_shot_hand", ftos(vr_agst_keep_hand));
	QBUILTIN(qb::ftos, G->vr_agst_keep_hand);
	QBUILTIN(qb::cvar_set, QSTR(51484, "vr_agrunt_vol_shot_hand"), F(OFS_RETURN));
	// cvar_set("vr_agrunt_shotdisarm_block", "0"); // (the cases as measured: on into the body; case 14 stopped)
	QBUILTIN(qb::cvar_set, QSTR(51402, "vr_agrunt_shotdisarm_block"), QSTR(53525, "0"));
	// if(c == 0) { vr_agst_name = "shotgun 2 m on the gun"; return TRUE; }
	if (c == 0.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72911, "shotgun 2 m on the gun"));
		return G->TRUE_;
	}
	// if(c == 1) { vr_agst_name = "shotgun 5 m on the gun"; vr_agst_dist = 160; return TRUE; }
	if (c == 1.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72912, "shotgun 5 m on the gun"));
		G->vr_agst_dist = 160.0f;
		return G->TRUE_;
	}
	// if(c == 2) { vr_agst_name = "shotgun 15 m on the gun"; vr_agst_dist = 480; return TRUE; }
	if (c == 2.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72913, "shotgun 15 m on the gun"));
		G->vr_agst_dist = 480.0f;
		return G->TRUE_;
	}
	// if(c == 3) { vr_agst_name = "super shotgun 2 m on the gun"; vr_agst_kind = 1; return TRUE; }
	if (c == 3.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72914, "super shotgun 2 m on the gun"));
		G->vr_agst_kind = 1.0f;
		return G->TRUE_;
	}
	// if(c == 4) { vr_agst_name = "3 nails in 0.4 s on the gun, 5 m"; vr_agst_kind = 2; vr_agst_count = 3; vr_agst_dist = 160; return TRUE; }
	if (c == 4.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72915, "3 nails in 0.4 s on the gun, 5 m"));
		G->vr_agst_kind = 2.0f;
		G->vr_agst_count = 3.0f;
		G->vr_agst_dist = 160.0f;
		return G->TRUE_;
	}
	// if(c == 5) { vr_agst_name = "1 nail on the gun, 10 m"; vr_agst_kind = 2; vr_agst_dist = 320; return TRUE; }
	if (c == 5.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72916, "1 nail on the gun, 10 m"));
		G->vr_agst_kind = 2.0f;
		G->vr_agst_dist = 320.0f;
		return G->TRUE_;
	}
	// if(c == 6) { vr_agst_name = "1 pellet on the gun, 10 m"; vr_agst_kind = 4; vr_agst_dist = 320; return TRUE; }
	if (c == 6.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72917, "1 pellet on the gun, 10 m"));
		G->vr_agst_kind = 4.0f;
		G->vr_agst_dist = 320.0f;
		return G->TRUE_;
	}
	// if(c == 7) { vr_agst_name = "lightning 0.2 s on the gun, 5 m"; vr_agst_kind = 3; vr_agst_count = 2; vr_agst_dist = 160; return TRUE; }
	if (c == 7.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72918, "lightning 0.2 s on the gun, 5 m"));
		G->vr_agst_kind = 3.0f;
		G->vr_agst_count = 2.0f;
		G->vr_agst_dist = 160.0f;
		return G->TRUE_;
	}
	// if(c == 8) { vr_agst_name = "shotgun 2 m on the forearm"; vr_agst_aim = 1; return TRUE; }
	if (c == 8.0f)
	{
		G->vr_agst_name = game::Str (QSTR(72919, "shotgun 2 m on the forearm"));
		G->vr_agst_aim = 1.0f;
		return G->TRUE_;
	}
	// if(c == 9)
	if (c == 9.0f)
	{
		// vr_agst_name = "hand only: shotgun 2 m on the muzzle end";
		G->vr_agst_name = game::Str (QSTR(72920, "hand only: shotgun 2 m on the muzzle end"));
		// vr_agst_aim = 2;
		G->vr_agst_aim = 2.0f;
		// cvar_set("vr_agrunt_shotdisarm_parts", "1");
		QBUILTIN(qb::cvar_set, QSTR(51410, "vr_agrunt_shotdisarm_parts"), QSTR(54853, "1"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 10)
	if (c == 10.0f)
	{
		// vr_agst_name = "hand only: shotgun 2 m on the forearm";
		G->vr_agst_name = game::Str (QSTR(72921, "hand only: shotgun 2 m on the forearm"));
		// vr_agst_aim = 1;
		G->vr_agst_aim = 1.0f;
		// cvar_set("vr_agrunt_shotdisarm_parts", "1");
		QBUILTIN(qb::cvar_set, QSTR(51410, "vr_agrunt_shotdisarm_parts"), QSTR(54853, "1"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 11)
	if (c == 11.0f)
	{
		// vr_agst_name = "weapon only: shotgun 2 m on the forearm";
		G->vr_agst_name = game::Str (QSTR(72922, "weapon only: shotgun 2 m on the forearm"));
		// vr_agst_aim = 1;
		G->vr_agst_aim = 1.0f;
		// cvar_set("vr_agrunt_shotdisarm_parts", "0");
		QBUILTIN(qb::cvar_set, QSTR(51410, "vr_agrunt_shotdisarm_parts"), QSTR(53525, "0"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 12)
	if (c == 12.0f)
	{
		// vr_agst_name = "volumes -1: shotgun 15 m on the gun";
		G->vr_agst_name = game::Str (QSTR(72923, "volumes -1: shotgun 15 m on the gun"));
		// vr_agst_dist = 480;
		G->vr_agst_dist = 480.0f;
		// cvar_set("vr_agrunt_vol_shot_weapon", "-1");
		QBUILTIN(qb::cvar_set, QSTR(51485, "vr_agrunt_vol_shot_weapon"), QSTR(54936, "-1"));
		// cvar_set("vr_agrunt_vol_shot_hand", "-1");
		QBUILTIN(qb::cvar_set, QSTR(51484, "vr_agrunt_vol_shot_hand"), QSTR(54936, "-1"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 13)
	if (c == 13.0f)
	{
		// vr_agst_name = "volumes +3: shotgun 15 m on the gun";
		G->vr_agst_name = game::Str (QSTR(72924, "volumes +3: shotgun 15 m on the gun"));
		// vr_agst_dist = 480;
		G->vr_agst_dist = 480.0f;
		// cvar_set("vr_agrunt_vol_shot_weapon", "3");
		QBUILTIN(qb::cvar_set, QSTR(51485, "vr_agrunt_vol_shot_weapon"), QSTR(54890, "3"));
		// cvar_set("vr_agrunt_vol_shot_hand", "3");
		QBUILTIN(qb::cvar_set, QSTR(51484, "vr_agrunt_vol_shot_hand"), QSTR(54890, "3"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 14)
	if (c == 14.0f)
	{
		// vr_agst_name = "absorb: shotgun 2 m on the gun";
		G->vr_agst_name = game::Str (QSTR(72925, "absorb: shotgun 2 m on the gun"));
		// cvar_set("vr_agrunt_shotdisarm_block", "1");
		QBUILTIN(qb::cvar_set, QSTR(51402, "vr_agrunt_shotdisarm_block"), QSTR(54853, "1"));
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 15)
	if (c == 15.0f)
	{
		// vr_agst_name = "dual: shotgun 2 m on the left hand's crowbar";
		G->vr_agst_name = game::Str (QSTR(72926, "dual: shotgun 2 m on the left hand's crowbar"));
		// vr_agst_wid = WID_SWORD;
		G->vr_agst_wid = 13.0f;
		// vr_agst_dual = TRUE;
		G->vr_agst_dual = G->TRUE_;
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt_shot_test.qc:135
int VR_AGST_Target (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Target, 2);
	int ternary, ternary_77501;
	// if(vr_agst_dual)
	if (G->vr_agst_dual != 0.0f)
	{
		// return g.vr_ag_prop2.vr_ag_left ? g.vr_ag_prop2 : (g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : world);
		if (E(E(g_)->vr_ag_prop2)->vr_ag_left != 0.0f)
		{
			ternary = E(g_)->vr_ag_prop2.ofs ();
			return ternary;
		}
		if (E(E(g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77501 = E(g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77501 = G->world.ofs ();
		}
		ternary = ternary_77501;
		return ternary;
	}
	// return g.vr_ag_prop;
	return E(g_)->vr_ag_prop.ofs ();
}

// vr_armedgrunt_shot_test.qc:144
glm::vec3 VR_AGST_AimAt (int g_, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_AimAt, 2);
	glm::vec3 v0;
	// if(vr_agst_aim == 1)
	if (G->vr_agst_aim == 1.0f)
	{
		// VR_AGS_HandLine(g, p);
		qc::VR_AGS_HandLine(g_, p);
		// return vr_ags_ha + (vr_ags_hb - vr_ags_ha) * 0.7;
		return G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * 0.699999988f);
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine(p);
	// if(vr_agst_aim == 2)
	if (G->vr_agst_aim == 2.0f)
	{
		// return vr_ag_wb - normalize(vr_ag_wb - p.origin) * 2;
		v0 = qbi::normalize(G->vr_ag_wb - E(p)->origin) * 2.0f;
		return G->vr_ag_wb - v0;
	}
	// return p.origin + (vr_ag_wb - p.origin) * 0.5;
	return E(p)->origin + ((G->vr_ag_wb - E(p)->origin) * 0.5f);
}

// vr_armedgrunt_shot_test.qc:160
void VR_AGST_Fire (int g_, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Fire, 4);
	float n, ternary, ternary_77517, ternary_77524;
	int pl, oldself;
	glm::vec3 at, eye, dir, from, spread, ternary_77521, v0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// vector at = VR_AGST_AimAt(g, p);
	at = qc::VR_AGST_AimAt(g_, p);
	// vector eye = pl.origin + pl.view_ofs;
	eye = E(pl)->origin + E(pl)->view_ofs;
	// vector dir = normalize(at - eye);
	dir = qbi::normalize(at - eye);
	// vector from = at - dir * vr_agst_dist;
	from = at - (dir * G->vr_agst_dist);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = pl;
	G->self = Ent (pl);
	// if(vr_agst_kind == 2)
	if (G->vr_agst_kind == 2.0f)
	{
		// launch_spike(from, dir);
		qc::launch_spike(from, dir);
		// else if(vr_agst_kind == 3)
	}
	else if (G->vr_agst_kind == 3.0f)
	{
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), dir);
		// LightningDamage(from, at + dir * 64, pl, cvar_hget(cvarh_vr_dmg_lightning));
		v0 = at + (dir * 64.0f);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dmg_lightning);
		qc::LightningDamage(from, v0, pl, F(OFS_RETURN));
		// VR_Hit_End();
		qc::VR_Hit_End();
		// else
		// float n = vr_agst_kind == 1 ? 14 : (vr_agst_kind == 4 ? 1 : 6);
	}
	else
	{
		if (G->vr_agst_kind == 1.0f)
		{
			ternary = 14.0f;
		}
		else
		{
			if (G->vr_agst_kind == 4.0f)
			{
				ternary_77517 = 1.0f;
			}
			else
			{
				ternary_77517 = 6.0f;
			}
			ternary = ternary_77517;
		}
		n = ternary;
		// vector spread = vr_agst_kind == 1 ? '0.035 0.025 0' : '0.01 0.01 0';
		if (G->vr_agst_kind == 1.0f)
		{
			ternary_77521 = glm::vec3(0.0350000001f, 0.0250000004f, 0.0f);
		}
		else
		{
			ternary_77521 = glm::vec3(0.00999999978f, 0.00999999978f, 0.0f);
		}
		spread = ternary_77521;
		// vr_pellet_damage = cvar_hget(vr_agst_kind == 1 ? cvarh_vr_dmg_super_shotgun : cvarh_vr_dmg_shotgun);
		if (G->vr_agst_kind == 1.0f)
		{
			ternary_77524 = G->cvarh_vr_dmg_super_shotgun;
		}
		else
		{
			ternary_77524 = G->cvarh_vr_dmg_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget(ternary_77524);
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), dir);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = G->TRUE_;
		// vr_tracer_from = from;
		G->vr_tracer_from = from;
		// FireBulletsImpl(n, dir, spread, from, 2048, FALSE);
		qc::FireBulletsImpl(n, dir, spread, from, 2048.0f, G->cVR_OffHand);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// self = oldself;
	}
	G->self = Ent (oldself);
	// };
}

// vr_armedgrunt_shot_test.qc:195
void VR_AGST_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Report, 3);
	float n, rate, loss, ab, c, proj, t0;
	int ternary, ternary_77506;
	// float n = max(1, vr_agst_n);
	n = qbi::max_(1.0f, G->vr_agst_n);
	// float rate = vr_agst_dis / n;
	rate = G->vr_agst_dis / n;
	// float loss = vr_agst_loss / n;
	loss = G->vr_agst_loss / n;
	// float ab = (vr_ags_absorbed - vr_agst_ab0) / n;
	ab = (G->vr_ags_absorbed - G->vr_agst_ab0) / n;
	// vr_agst_n, rate, (vr_ags_hits_w - vr_agst_hw0) / n, (vr_ags_hits_h - vr_agst_hh0) / n));
	qc::VR_AGST_Print(QI(QBUILTINF(qb::sprintf, QSTR(72927, "%s: %g/%g disarmed (%.2f), hits on weapons %.2f, on hands %...."), G->vr_agst_name, G->vr_agst_dis, G->vr_agst_n, rate, (G->vr_ags_hits_w - G->vr_agst_hw0) / n, (G->vr_ags_hits_h - G->vr_agst_hh0) / n)));
	// VR_AGST_Print(sprintf("    a trial: rolls %.2f, shots stopped %.2f, health lost %.1f", (vr_ags_rolls - vr_agst_r0) / n, ab,
	// loss));
	qc::VR_AGST_Print(QI(QBUILTINF(qb::sprintf, QSTR(72928, "    a trial: rolls %.2f, shots stopped %.2f, health lost %.1..."), (G->vr_ags_rolls - G->vr_agst_r0) / n, ab, loss)));
	// float c = vr_agst_case;
	c = G->vr_agst_case;
	// if(c == 0)
	if (c == 0.0f)
	{
		// vr_agst_rate0 = rate;
		G->vr_agst_rate0 = rate;
		// vr_agst_loss0 = loss;
		G->vr_agst_loss0 = loss;
		// VR_AGST_Check("shotgun 2 m: 0.5..0.8, none stopped:", rate >= 0.5 && rate <= 0.8 && ab == 0);
		t0 = (rate >= 0.5f) && (rate <= 0.800000012f);
		qc::VR_AGST_Check(QSTR(72929, "shotgun 2 m: 0.5..0.8, none stopped:"), float(t0 && (ab == 0.0f)));
	}
	// float proj = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj); // (each nail its own roll, 0.2 a nail: 3 of them 0.49)
	proj = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj);
	// if(c == 4) { VR_AGST_Check(proj ? "3 nails, each its roll: 0.3..0.7:" : "3 nails: 0.25..0.5:", proj ? (rate >= 0.3 && rate <= 0.7) : (rate >= 0.25 && rate <= 0.
	if (c == 4.0f)
	{
		if (proj != 0.0f)
		{
			ternary = QSTR(72930, "3 nails, each its roll: 0.3..0.7:");
		}
		else
		{
			ternary = QSTR(72931, "3 nails: 0.25..0.5:");
		}
		if (proj != 0.0f)
		{
			ternary_77506 = QI((rate >= 0.300000012f) && (rate <= 0.699999988f));
		}
		else
		{
			ternary_77506 = QI((rate >= 0.25f) && (rate <= 0.5f));
		}
		qc::VR_AGST_Check(ternary, QF(ternary_77506));
	}
	// if(c == 7) { VR_AGST_Check("lightning 0.2 s: 0.2..0.6:", rate >= 0.2 && rate <= 0.6); }
	if (c == 7.0f)
	{
		qc::VR_AGST_Check(QSTR(72932, "lightning 0.2 s: 0.2..0.6:"), float((rate >= 0.200000003f) && (rate <= 0.600000024f)));
	}
	// if(c == 5 && proj) { VR_AGST_Check("a single far nail, its own roll: 0.1..0.35:", rate >= 0.1 && rate <= 0.35); }
	if ((c == 5.0f) && proj)
	{
		qc::VR_AGST_Check(QSTR(72933, "a single far nail, its own roll: 0.1..0.35:"), float((rate >= 0.100000001f) && (rate <= 0.349999994f)));
		// else if(c == 5 || c == 6) { VR_AGST_Check("a single far shot: 0.05 at most:", rate <= 0.05); }
	}
	else if ((c == 5.0f) || (c == 6.0f))
	{
		qc::VR_AGST_Check(QSTR(72934, "a single far shot: 0.05 at most:"), float(rate <= 0.0500000007f));
	}
	// if(c == 9) { VR_AGST_Check("hand only, the muzzle end: 0.05 at most:", rate <= 0.05); }
	if (c == 9.0f)
	{
		qc::VR_AGST_Check(QSTR(72935, "hand only, the muzzle end: 0.05 at most:"), float(rate <= 0.0500000007f));
	}
	// if(c == 10) { VR_AGST_Check("hand only, the forearm: over 0.2:", rate > 0.2); }
	if (c == 10.0f)
	{
		qc::VR_AGST_Check(QSTR(72936, "hand only, the forearm: over 0.2:"), float(rate > 0.200000003f));
	}
	// if(c == 12) { vr_agst_small = rate; }
	if (c == 12.0f)
	{
		G->vr_agst_small = rate;
	}
	// if(c == 13) { VR_AGST_Check(sprintf("volumes +3 over -1 (%.2f):", vr_agst_small), rate > vr_agst_small); }
	if (c == 13.0f)
	{
		QBUILTIN(qb::sprintf, QSTR(72937, "volumes +3 over -1 (%.2f):"), G->vr_agst_small);
		qc::VR_AGST_Check(QI(F(OFS_RETURN)), float(rate > G->vr_agst_small));
	}
	// if(c == 14)
	if (c == 14.0f)
	{
		// VR_AGST_Check(sprintf("absorb: pellets stopped, no more health lost than passing through (%.1f):", vr_agst_loss0),
		QBUILTIN(qb::sprintf, QSTR(72938, "absorb: pellets stopped, no more health lost than passing th..."), G->vr_agst_loss0);
		// ab >= 3 && loss < vr_agst_loss0);
		qc::VR_AGST_Check(QI(F(OFS_RETURN)), float((ab >= 3.0f) && (loss < G->vr_agst_loss0)));
	}
	// if(c == 15) { VR_AGST_Check(sprintf("dual: the left's alone (%g wrong), over 0.3:", vr_agst_wrong), vr_agst_wrong == 0 && rate > 0.3); }
	if (c == 15.0f)
	{
		QBUILTIN(qb::sprintf, QSTR(72939, "dual: the left's alone (%g wrong), over 0.3:"), G->vr_agst_wrong);
		qc::VR_AGST_Check(QI(F(OFS_RETURN)), float((G->vr_agst_wrong == 0.0f) && (rate > 0.300000012f)));
	}
	// };
}

// vr_armedgrunt_shot_test.qc:230
void VR_AGS_TestFrame (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_TestFrame, 8);
	float ternary, ternary_77503, ternary_77504, ternary_77508, ternary_77509, t0;
	int t2 = I(87702); // (read before written on a path: the VM's slot)
	int pl, g_, p, ternary_77506, ternary_77507, t1;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agst_g;
	g_ = G->vr_agst_g.ofs ();
	// pl.flags = pl.flags | FL_NOTARGET;
	t1 = QCPP_ADDRESS(pl, fld::flags, 715901);
	QCPP_STOREP(t1, QI((float)((int)E(pl)->flags | (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agst_step == 0)
	if (G->vr_agst_step == 0.0f)
	{
		// if(vr_agst_case == 0)
		if (G->vr_agst_case == 0.0f)
		{
			// vr_agst_keep_parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
			G->vr_agst_keep_parts = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_parts);
			// vr_agst_keep_size = cvar_hget(cvarh_vr_agrunt_vol_shot_weapon);
			G->vr_agst_keep_size = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_weapon);
			// vr_agst_keep_hand = cvar_hget(cvarh_vr_agrunt_vol_shot_hand);
			G->vr_agst_keep_hand = qbi::cvar_hget(G->cvarh_vr_agrunt_vol_shot_hand);
			// vr_agst_keep_absorb = cvar_hget(cvarh_vr_agrunt_shotdisarm_block);
			G->vr_agst_keep_absorb = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_block);
			// vr_agst_keep_disarm = cvar_hget(cvarh_vr_agrunt_fall_drop);
			G->vr_agst_keep_disarm = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_drop);
			// cvar_set("vr_agrunt_fall_drop", "0"); // (only its shots: not a knockdown's drop)
			QBUILTIN(qb::cvar_set, QSTR(51272, "vr_agrunt_fall_drop"), QSTR(53525, "0"));
			// VR_Test_Nest("agshot", VR_TEST_LOUD);
			qc::VR_Test_Nest(QSTR(72940, "agshot"), G->TRUE_);
		}
		// if(!VR_AGST_Setup(vr_agst_case))
		t0 = qc::VR_AGST_Setup(G->vr_agst_case);
		if (!QI(t0))
		{
			// cvar_set("vr_agrunt_fall_drop", ftos(vr_agst_keep_disarm));
			QBUILTIN(qb::ftos, G->vr_agst_keep_disarm);
			QBUILTIN(qb::cvar_set, QSTR(51272, "vr_agrunt_fall_drop"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agst_keep_absorb));
			QBUILTIN(qb::ftos, G->vr_agst_keep_absorb);
			QBUILTIN(qb::cvar_set, QSTR(51402, "vr_agrunt_shotdisarm_block"), F(OFS_RETURN));
			// VR_Test_VerdictPart("done:");
			qc::VR_Test_VerdictPart(QSTR(72941, "done:"));
			// VR_Test_Unnest();
			qc::VR_Test_Unnest();
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E(pl)->flags - (float)((int)E(pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// vr_agst_case = 0;
			G->vr_agst_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// if(cvar_hget(cvarh_scratch2) == 1)
			t0 = qbi::cvar_hget(G->cvarh_scratch2) == 1.0f;
			if (QI(t0))
			{
				// localcmd("toggleconsole; quit\n"); // (a headless run's end, however long it took)
				QBUILTIN(qb::localcmd, QSTR(72942, "toggleconsole; quit\n"));
			}
			// return;
			return;
		}
		// vr_agst_n = cvar_hget(cvarh_scratch1) > 0 ? cvar_hget(cvarh_scratch1) : (vr_agst_case <= 8 ? 100 : 40); // (the defaults' rates: 100)
		t0 = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
		if (QI(t0))
		{
			t0 = qbi::cvar_hget(G->cvarh_scratch1);
			ternary = t0;
		}
		else
		{
			if (G->vr_agst_case <= 8.0f)
			{
				ternary_77503 = 100.0f;
			}
			else
			{
				ternary_77503 = 40.0f;
			}
			ternary = ternary_77503;
		}
		G->vr_agst_n = ternary;
		// vr_agst_trial = 0;
		G->vr_agst_trial = 0.0f;
		// vr_agst_dis = 0;
		G->vr_agst_dis = 0.0f;
		// vr_agst_wrong = 0;
		G->vr_agst_wrong = 0.0f;
		// vr_agst_loss = 0;
		G->vr_agst_loss = 0.0f;
		// vr_agst_hw0 = vr_ags_hits_w;
		G->vr_agst_hw0 = G->vr_ags_hits_w;
		// vr_agst_hh0 = vr_ags_hits_h;
		G->vr_agst_hh0 = G->vr_ags_hits_h;
		// vr_agst_r0 = vr_ags_rolls;
		G->vr_agst_r0 = G->vr_ags_rolls;
		// vr_agst_ab0 = vr_ags_absorbed;
		G->vr_agst_ab0 = G->vr_ags_absorbed;
		// vr_agst_step = 1;
		G->vr_agst_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agst_step == 1)
	if (G->vr_agst_step == 1.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agt_weapon2 = vr_agst_dual ? WID_CROWBAR : 0;
		if (G->vr_agst_dual != 0.0f)
		{
			ternary_77504 = 17.0f;
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		G->vr_agt_weapon2 = ternary_77504;
		// vr_agst_g = VR_AGT_Spawn(vr_agst_wid, 520);
		G->vr_agst_g = Ent (qc::VR_AGT_Spawn(G->vr_agst_wid, 520.0f));
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_agst_g.health = 5000;
		Ent (G->vr_agst_g).set (&qfields::health, 5000.0f);
		// vr_agst_step = 2;
		G->vr_agst_step = 2.0f;
		// vr_agst_shots = 0;
		G->vr_agst_shots = 0.0f;
		// vr_agst_until = time + 0.2;
		G->vr_agst_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(time < vr_agst_until)
	if (G->time < G->vr_agst_until)
	{
		// return;
		return;
	}
	// if(vr_agst_step == 2)
	if (G->vr_agst_step == 2.0f)
	{
		// entity p = VR_AGST_Target(g);
		p = qc::VR_AGST_Target(g_);
		// if(vr_agst_shots == 0)
		if (G->vr_agst_shots == 0.0f)
		{
			// vr_agst_d0 = vr_ags_disarms;
			G->vr_agst_d0 = G->vr_ags_disarms;
			// vr_agst_h0 = g.health; // (its spawn may have set its own since)
			G->vr_agst_h0 = E(g_)->health;
			// vr_agst_right = vr_agst_dual ? (g.vr_ag_prop == p ? g.vr_ag_prop2 : g.vr_ag_prop) : world;
			if (G->vr_agst_dual != 0.0f)
			{
				if (E(g_)->vr_ag_prop.ofs () == p)
				{
					ternary_77506 = E(g_)->vr_ag_prop2.ofs ();
				}
				else
				{
					ternary_77506 = E(g_)->vr_ag_prop.ofs ();
				}
				ternary_77507 = ternary_77506;
			}
			else
			{
				ternary_77507 = G->world.ofs ();
			}
			G->vr_agst_right = Ent (ternary_77507);
		}
		// if(p && vr_ags_disarms == vr_agst_d0)
		if (QF(p) && (G->vr_ags_disarms == G->vr_agst_d0))
		{
			// VR_AGST_Fire(g, p);
			qc::VR_AGST_Fire(g_, p);
		}
		// vr_agst_shots = vr_agst_shots + 1;
		G->vr_agst_shots = G->vr_agst_shots + 1.0f;
		// vr_agst_until = time + (vr_agst_kind == 3 ? 0.1 : 0.2);
		if (G->vr_agst_kind == 3.0f)
		{
			ternary_77508 = 0.100000001f;
		}
		else
		{
			ternary_77508 = 0.200000003f;
		}
		G->vr_agst_until = G->time + ternary_77508;
		// if(vr_agst_shots >= vr_agst_count)
		if (G->vr_agst_shots >= G->vr_agst_count)
		{
			// vr_agst_step = 3;
			G->vr_agst_step = 3.0f;
			// vr_agst_until = time + 0.1 + (vr_agst_kind == 2 ? vr_agst_dist / VR_NailSpeed() : 0); // (a nail's flight; a roll's frame)
			t0 = G->time + 0.100000001f;
			if (G->vr_agst_kind == 2.0f)
			{
				F(OFS_RETURN) = qc::VR_NailSpeed();
				ternary_77509 = G->vr_agst_dist / F(OFS_RETURN);
			}
			else
			{
				ternary_77509 = 0.0f;
			}
			G->vr_agst_until = t0 + ternary_77509;
		}
		// return;
		return;
	}
	// if(vr_ags_disarms > vr_agst_d0)
	if (G->vr_ags_disarms > G->vr_agst_d0)
	{
		// vr_agst_dis = vr_agst_dis + 1;
		G->vr_agst_dis = G->vr_agst_dis + 1.0f;
		// if(vr_agst_dual && (!vr_agst_right || (g.vr_ag_prop != vr_agst_right && g.vr_ag_prop2 != vr_agst_right)))
		t0 = G->vr_agst_dual != 0.0f;
		if (QI(t0))
		{
			t0 = QCPP_ENOT(G->vr_agst_right);
			if (!QI(t0))
			{
				t1 = QI(E(g_)->vr_ag_prop != G->vr_agst_right);
				if (t1)
				{
					t2 = QI(E(g_)->vr_ag_prop2 != G->vr_agst_right);
				}
				t1 = QI(QF(t1) && QF(t2));
			}
			t0 = t0 || QF(t1);
		}
		if (G->vr_agst_dual && t0)
		{
			// vr_agst_wrong = vr_agst_wrong + 1;
			G->vr_agst_wrong = G->vr_agst_wrong + 1.0f;
		}
		// vr_agst_loss = vr_agst_loss + (vr_agst_h0 - g.health);
	}
	G->vr_agst_loss = G->vr_agst_loss + (G->vr_agst_h0 - E(g_)->health);
	// vr_agst_trial = vr_agst_trial + 1;
	G->vr_agst_trial = G->vr_agst_trial + 1.0f;
	// vr_agst_step = 1;
	G->vr_agst_step = 1.0f;
	// if(vr_agst_trial >= vr_agst_n)
	if (G->vr_agst_trial >= G->vr_agst_n)
	{
		// VR_AGST_Report();
		qc::VR_AGST_Report();
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agst_case = vr_agst_case + 1;
		G->vr_agst_case = G->vr_agst_case + 1.0f;
		// vr_agst_step = 0;
		G->vr_agst_step = 0.0f;
	}
	// };
}

// vr_armedgrunt_shot_test.qc:356
int VR_AGPJ_KindName (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_KindName, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	// return k == 0 ? "nail" : k == 1 ? "super nail" : k == 2 ? "pistol nail" : k == 3 ? "lava nail" : "rocket";
	if (k == 0.0f)
	{
		ternary = QSTR(57641, "nail");
		return ternary;
	}
	if (k == 1.0f)
	{
		ternary_77501 = QSTR(61186, "super nail");
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77502 = QSTR(72943, "pistol nail");
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77503 = QSTR(58142, "lava nail");
			}
			else
			{
				ternary_77503 = QSTR(53558, "rocket");
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_shot_test.qc:360
int VR_AGPJ_WhereName (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_WhereName, 2);
	int ternary, ternary_77501, ternary_77502;
	// string(float w) VR_AGPJ_WhereName = { return w == 0 ? "on the gun" : w == 1 ? "on the forearm" : w == 2 ? "3 off" : "6 off"; };
	if (w == 0.0f)
	{
		ternary = QSTR(72944, "on the gun");
		return ternary;
	}
	if (w == 1.0f)
	{
		ternary_77501 = QSTR(72945, "on the forearm");
	}
	else
	{
		if (w == 2.0f)
		{
			ternary_77502 = QSTR(72946, "3 off");
		}
		else
		{
			ternary_77502 = QSTR(72947, "6 off");
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_shot_test.qc:364
float VR_AGPJ_Expect (float dmg, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Expect, 2);
	float c, t0;
	// float c = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_chance) * dmg / max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_ref));
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj_chance) * dmg;
	c = t0 / qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj_ref));
	// return min(cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_max), c) * f;
	t0 = qbi::min_(qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj_max), c) * f;
	return t0;
}

// vr_armedgrunt_shot_test.qc:370
float VR_AGPJ_Damage (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Damage, 2);
	float t0;
	// if(k == 1) { return VR_WpnDmg(vr_agt_player, cvarh_vr_dmg_super_nail, 18); }
	if (k == 1.0f)
	{
		return qc::VR_WpnDmg(G->vr_agt_player.ofs (), G->cvarh_vr_dmg_super_nail, 18.0f);
	}
	// if(k == 2) { return VR_WpnDmg(vr_agt_player, cvarh_vr_dmg_nailpistol, 9); }
	if (k == 2.0f)
	{
		return qc::VR_WpnDmg(G->vr_agt_player.ofs (), G->cvarh_vr_dmg_nailpistol, 9.0f);
	}
	// if(k == 4) { return 110 * VR_WpnDmgScale(vr_agt_player, cvarh_vr_dmg_rocket, 100); }
	if (k == 4.0f)
	{
		t0 = 110.0f * qc::VR_WpnDmgScale(G->vr_agt_player.ofs (), G->cvarh_vr_dmg_rocket, 100.0f);
		return t0;
	}
	// return VR_WpnDmg(vr_agt_player, cvarh_vr_dmg_nail, 9);
	return qc::VR_WpnDmg(G->vr_agt_player.ofs (), G->cvarh_vr_dmg_nail, 9.0f);
}

// vr_armedgrunt_shot_test.qc:379
glm::vec3 VR_AGPJ_AimAt (int g_, int p, float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_AimAt, 2);
	float ternary, ternary_77515;
	glm::vec3 at, eye, dir, off, v0;
	// if(w == 1)
	if (w == 1.0f)
	{
		// VR_AGS_HandLine(g, p);
		qc::VR_AGS_HandLine(g_, p);
		// return vr_ags_ha + (vr_ags_hb - vr_ags_ha) * 0.7;
		return G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * 0.699999988f);
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine(p);
	// vector at = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * (vr_agpj_case >= 16 ? 0.95 : 0.75);
	v0 = G->vr_ag_wb - G->vr_ag_wa;
	if (G->vr_agpj_case >= 16.0f)
	{
		ternary = 0.949999988f;
	}
	else
	{
		ternary = 0.75f;
	}
	at = G->vr_ag_wa + (v0 * ternary);
	// if(w >= 2)
	if (w >= 2.0f)
	{
		// vector eye = vr_agt_player.origin + vr_agt_player.view_ofs;
		eye = E(G->vr_agt_player)->origin + E(G->vr_agt_player)->view_ofs;
		// vector dir = normalize(at - eye);
		dir = qbi::normalize(at - eye);
		// vector off = normalize(VR_Cross(dir, vr_ag_wb - vr_ag_wa));
		off = qbi::normalize(qc::VR_Cross(dir, G->vr_ag_wb - G->vr_ag_wa));
		// if(off_z > 0) { off = off * -1; }
		if (off.z > 0.0f)
		{
			off = off * -1.0f;
		}
		// at = at + off * (VR_AGS_W_RADIUS + (w == 2 ? 3 : 6));
		if (w == 2.0f)
		{
			ternary_77515 = 3.0f;
		}
		else
		{
			ternary_77515 = 6.0f;
		}
		at = at + (off * (G->QVR_HS_LEFT_SHOULDER_HOLSTER_ + ternary_77515));
	}
	// return at;
	return at;
}

// vr_armedgrunt_shot_test.qc:400
void VR_AGPJ_Fire (int g_, int p, float k, float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Fire, 5);
	float ternary;
	int pl, oldself, e;
	glm::vec3 at, dir, from;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// vector at = VR_AGPJ_AimAt(g, p, w);
	at = qc::VR_AGPJ_AimAt(g_, p, w);
	// vector dir = normalize(at - (pl.origin + pl.view_ofs));
	dir = qbi::normalize(at - (E(pl)->origin + E(pl)->view_ofs));
	// vector from = at - dir * (k == 4 ? 64 : 256); // (a rocket's slow flight: from near, its target not moved meanwhile)
	if (k == 4.0f)
	{
		ternary = 64.0f;
	}
	else
	{
		ternary = 256.0f;
	}
	from = at - (dir * ternary);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = pl;
	G->self = Ent (pl);
	// if(k == 4)
	if (k == 4.0f)
	{
		// e = spawn();
		e = QBUILTINI(qb::spawn);
		// e.owner = pl;
		Ent (e).set (&qfields::owner, Ent (pl));
		// e.movetype = MOVETYPE_FLYMISSILE;
		Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// e.solid = SOLID_BBOX;
		Ent (e).set (&qfields::solid, G->VR_ATT_DAGGER_);
		// e.classname = "missile";
		Ent (e).set (&qfields::classname, game::Str (QSTR(55215, "missile")));
		// e.touch = T_MissileTouch;
		Ent (e).set (&qfields::touch, G->T_MissileTouch);
		// e.angles = vectoangles(dir);
		QBUILTIN(qb::vectoangles, dir);
		Ent (e).set (&qfields::angles, QV(OFS_RETURN));
		// setmodel(e, "progs/missile.mdl");
		QBUILTIN(qb::setmodel, e, QSTR(56739, "progs/missile.mdl"));
		// setsize(e, '0 0 0', '0 0 0');
		QBUILTIN(qb::setsize, e, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(e, from);
		QBUILTIN(qb::setorigin, e, from);
		// e.velocity = dir * 1000;
		Ent (e).set (&qfields::velocity, dir * 1000.0f);
		// e.nextthink = time + 5;
		Ent (e).set (&qfields::nextthink, G->time + 5.0f);
		// e.think = SUB_Remove;
		Ent (e).set (&qfields::think, G->SUB_Remove);
		// else
		// e = launch_spike(from, dir);
	}
	else
	{
		e = qc::launch_spike(from, dir);
		// if(k == 1) { e.touch = superspike_touch; }
		if (k == 1.0f)
		{
			Ent (e).set (&qfields::touch, G->superspike_touch);
		}
		// if(k == 2) { e.touch = VR_NailPistol_SpikeTouch; }
		if (k == 2.0f)
		{
			Ent (e).set (&qfields::touch, G->VR_NailPistol_SpikeTouch);
		}
		// if(k == 3) { e.touch = lavaspike_touch; }
		if (k == 3.0f)
		{
			Ent (e).set (&qfields::touch, G->lavaspike_touch);
		}
		// self = oldself;
	}
	G->self = Ent (oldself);
	// };
}

// vr_armedgrunt_shot_test.qc:436
void VR_AGPJ_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Report, 2);
	float t1 = F(77514); // (read before written on a path: the VM's slot)
	float k, w, n, f, ternary, ternary_77504, ternary_77505, want, mean, rate, sd, ok, ternary_77512, t0, t2;
	int what;
	// float k = floor(vr_agpj_case / 4);
	k = qbi::floor(G->vr_agpj_case / 4.0f);
	// float w = vr_agpj_case - k * 4;
	w = G->vr_agpj_case - (k * 4.0f);
	// float n = max(1, vr_agpj_n);
	n = qbi::max_(1.0f, G->vr_agpj_n);
	// float f = w == 2 ? max(0, 1 - 3 / max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_near))) : (w == 3 ? 0 : 1);
	if (w == 2.0f)
	{
		t0 = 3.0f / qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj_near));
		t0 = qbi::max_(0.0f, 1.0f - t0);
		ternary = t0;
	}
	else
	{
		if (w == 3.0f)
		{
			ternary_77504 = 0.0f;
		}
		else
		{
			ternary_77504 = 1.0f;
		}
		ternary = ternary_77504;
	}
	f = ternary;
	// f = w == 3 ? max(0, 1 - 6 / max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_near))) : f;
	if (w == 3.0f)
	{
		t0 = 6.0f / qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj_near));
		t0 = qbi::max_(0.0f, 1.0f - t0);
		ternary_77505 = t0;
	}
	else
	{
		ternary_77505 = f;
	}
	f = ternary_77505;
	// float want = VR_AGPJ_Expect(VR_AGPJ_Damage(k), f);
	want = qc::VR_AGPJ_Expect(qc::VR_AGPJ_Damage(k), f);
	// float mean = vr_agpj_csum / max(1, vr_agpj_rolled);
	mean = G->vr_agpj_csum / qbi::max_(1.0f, G->vr_agpj_rolled);
	// float rate = vr_agpj_dis / n;
	rate = G->vr_agpj_dis / n;
	// string what = sprintf("%s %s: %g/%g disarmed (%.2f), rolls %g, chance %.3f", VR_AGPJ_KindName(k),
	I(OFS_RETURN) = qc::VR_AGPJ_KindName(k);
	// VR_AGPJ_WhereName(w), vr_agpj_dis, n, rate, vr_agpj_rolled, mean);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_AGPJ_WhereName(w);
	what = QBUILTINI(qb::sprintf, QSTR(72948, "%s %s: %g/%g disarmed (%.2f), rolls %g, chance %.3f"), t0, F(OFS_RETURN), G->vr_agpj_dis, n, rate, G->vr_agpj_rolled, mean);
	// float sd = sqrt(want * (1 - want) / n);
	sd = qbi::sqrt((want * (1.0f - want)) / n);
	// float ok = ((vr_agpj_rolled >= n - 1) && (fabs(mean - want) <= (w == 2 ? 0.03 : 0.01)) && (fabs(rate - want) <= max(0.12, 3 * sd)));
	t0 = G->vr_agpj_rolled >= (n - 1.0f);
	if (QI(t0))
	{
		t2 = qbi::fabs(mean - want);
		if (w == 2.0f)
		{
			ternary_77512 = 0.0299999993f;
		}
		else
		{
			ternary_77512 = 0.00999999978f;
		}
		t1 = t2 <= ternary_77512;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		F(OFS_RETURN) = qbi::fabs(rate - want);
		F(OFS_PARM0) = 0.119999997f;
		F(OFS_PARM1) = 3.0f * sd;
		t1 = F(OFS_RETURN);
		QCPP_BUILTIN(716387, 2, 58); // max
		t1 = t1 <= F(OFS_RETURN);
	}
	ok = t0 && t1;
	// if(w == 3) { ok = ((vr_agpj_dis == 0) && (vr_agpj_rolled == 0)); }
	if (w == 3.0f)
	{
		ok = (G->vr_agpj_dis == 0.0f) && (G->vr_agpj_rolled == 0.0f);
	}
	// if(k == 2 && w == 0) { ok = (ok && (rate > 0)); }
	if ((k == 2.0f) && (w == 0.0f))
	{
		ok = ok && (rate > 0.0f);
	}
	// VR_AGST_Check(sprintf("%s, want %.3f:", what, want), ok);
	qc::VR_AGST_Check(QI(QBUILTINF(qb::sprintf, QSTR(72949, "%s, want %.3f:"), what, want)), ok);
	// };
}

// vr_armedgrunt_shot_test.qc:457
void VR_AGS_ProjTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjTestFrame, 8);
	float w0, ternary, ternary_77503, k, w, won, ternary_77507, t0;
	int pl, g_, t1;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agpj_g;
	g_ = G->vr_agpj_g.ofs ();
	// pl.flags = pl.flags | FL_NOTARGET;
	t1 = QCPP_ADDRESS(pl, fld::flags, 716414);
	QCPP_STOREP(t1, QI((float)((int)E(pl)->flags | (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agpj_step == 0)
	if (G->vr_agpj_step == 0.0f)
	{
		// if(vr_agpj_case == 0)
		if (G->vr_agpj_case == 0.0f)
		{
			// vr_agpj_keep_proj = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj);
			G->vr_agpj_keep_proj = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_proj);
			// vr_agpj_keep_drop = cvar_hget(cvarh_vr_agrunt_fall_drop);
			G->vr_agpj_keep_drop = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_drop);
			// vr_agpj_keep_block = cvar_hget(cvarh_vr_agrunt_shotdisarm_block);
			G->vr_agpj_keep_block = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_block);
			// vr_agpj_keep_parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
			G->vr_agpj_keep_parts = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_parts);
			// cvar_set("vr_agrunt_shotdisarm_proj", "1");
			QBUILTIN(qb::cvar_set, QSTR(51411, "vr_agrunt_shotdisarm_proj"), QSTR(54853, "1"));
			// cvar_set("vr_agrunt_fall_drop", "0");
			QBUILTIN(qb::cvar_set, QSTR(51272, "vr_agrunt_fall_drop"), QSTR(53525, "0"));
			// cvar_set("vr_agrunt_shotdisarm_block", "0"); // (each nail on into the body: its roll only)
			QBUILTIN(qb::cvar_set, QSTR(51402, "vr_agrunt_shotdisarm_block"), QSTR(53525, "0"));
			// cvar_set("vr_agrunt_shotdisarm_parts", "2");
			QBUILTIN(qb::cvar_set, QSTR(51410, "vr_agrunt_shotdisarm_parts"), QSTR(54925, "2"));
			// VR_Test_Nest("agshot", VR_TEST_LOUD);
			qc::VR_Test_Nest(QSTR(72940, "agshot"), G->TRUE_);
		}
		// if(vr_agpj_case >= 20)
		if (G->vr_agpj_case >= 20.0f)
		{
			// cvar_set("vr_agrunt_shotdisarm_proj", ftos(vr_agpj_keep_proj));
			QBUILTIN(qb::ftos, G->vr_agpj_keep_proj);
			QBUILTIN(qb::cvar_set, QSTR(51411, "vr_agrunt_shotdisarm_proj"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_fall_drop", ftos(vr_agpj_keep_drop));
			QBUILTIN(qb::ftos, G->vr_agpj_keep_drop);
			QBUILTIN(qb::cvar_set, QSTR(51272, "vr_agrunt_fall_drop"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agpj_keep_block));
			QBUILTIN(qb::ftos, G->vr_agpj_keep_block);
			QBUILTIN(qb::cvar_set, QSTR(51402, "vr_agrunt_shotdisarm_block"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_shotdisarm_parts", ftos(vr_agpj_keep_parts));
			QBUILTIN(qb::ftos, G->vr_agpj_keep_parts);
			QBUILTIN(qb::cvar_set, QSTR(51410, "vr_agrunt_shotdisarm_parts"), F(OFS_RETURN));
			// VR_Test_VerdictPart("projectiles done:");
			qc::VR_Test_VerdictPart(QSTR(72950, "projectiles done:"));
			// VR_Test_Unnest();
			qc::VR_Test_Unnest();
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E(pl)->flags - (float)((int)E(pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear();
			// vr_agpj_case = 0;
			G->vr_agpj_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			return;
		}
		// float w0 = vr_agpj_case - floor(vr_agpj_case / 4) * 4;
		t0 = qbi::floor(G->vr_agpj_case / 4.0f) * 4.0f;
		w0 = G->vr_agpj_case - t0;
		// vr_agpj_n = cvar_hget(cvarh_scratch1) > 0 ? cvar_hget(cvarh_scratch1) : (w0 == 0 ? 40 : 12);
		t0 = qbi::cvar_hget(G->cvarh_scratch1) > 0.0f;
		if (QI(t0))
		{
			t0 = qbi::cvar_hget(G->cvarh_scratch1);
			ternary = t0;
		}
		else
		{
			if (w0 == 0.0f)
			{
				ternary_77503 = 40.0f;
			}
			else
			{
				ternary_77503 = 12.0f;
			}
			ternary = ternary_77503;
		}
		G->vr_agpj_n = ternary;
		// vr_agpj_shot = 0;
		G->vr_agpj_shot = 0.0f;
		// vr_agpj_rolled = 0;
		G->vr_agpj_rolled = 0.0f;
		// vr_agpj_dis = 0;
		G->vr_agpj_dis = 0.0f;
		// vr_agpj_csum = 0;
		G->vr_agpj_csum = 0.0f;
		// vr_agpj_step = 1;
		G->vr_agpj_step = 1.0f;
		// return;
		return;
	}
	// float k = floor(vr_agpj_case / 4);
	k = qbi::floor(G->vr_agpj_case / 4.0f);
	// float w = vr_agpj_case - k * 4;
	w = G->vr_agpj_case - (k * 4.0f);
	// if(vr_agpj_step == 1)
	if (G->vr_agpj_step == 1.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agpj_g = VR_AGT_Spawn(WID_SHOTGUN, 520);
		G->vr_agpj_g = Ent (qc::VR_AGT_Spawn(4.0f, 520.0f));
		// vr_agpj_g.health = 5000;
		Ent (G->vr_agpj_g).set (&qfields::health, 5000.0f);
		// vr_agpj_step = 2;
		G->vr_agpj_step = 2.0f;
		// vr_agpj_until = time + 0.2;
		G->vr_agpj_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(time < vr_agpj_until)
	if (G->time < G->vr_agpj_until)
	{
		// return;
		return;
	}
	// if(vr_agpj_step == 2)
	if (G->vr_agpj_step == 2.0f)
	{
		// if(!g.vr_ag_prop)
		if (!E(g_)->vr_ag_prop)
		{
			// vr_agpj_step = 1; // (gone: a fresh one)
			G->vr_agpj_step = 1.0f;
			// return;
			return;
		}
		// vr_agpj_rolls0 = vr_ags_rolls;
		G->vr_agpj_rolls0 = G->vr_ags_rolls;
		// vr_agpj_dis0 = vr_ags_disarms;
		G->vr_agpj_dis0 = G->vr_ags_disarms;
		// vr_ags_last_chance = 0;
		G->vr_ags_last_chance = 0.0f;
		// VR_AGPJ_Fire(g, g.vr_ag_prop, k, w);
		qc::VR_AGPJ_Fire(g_, QI(E(g_)->vr_ag_prop.bits ()), k, w);
		// vr_agpj_step = 3;
		G->vr_agpj_step = 3.0f;
		// vr_agpj_until = time + 0.2; // (its flight: a nail's 256 units, a rocket's 64 at 1000 u/s)
		G->vr_agpj_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(vr_ags_rolls > vr_agpj_rolls0)
	if (G->vr_ags_rolls > G->vr_agpj_rolls0)
	{
		// vr_agpj_rolled = vr_agpj_rolled + 1;
		G->vr_agpj_rolled = G->vr_agpj_rolled + 1.0f;
		// vr_agpj_csum = vr_agpj_csum + vr_ags_last_chance;
		G->vr_agpj_csum = G->vr_agpj_csum + G->vr_ags_last_chance;
	}
	// float won = vr_ags_disarms > vr_agpj_dis0;
	won = G->vr_ags_disarms > G->vr_agpj_dis0;
	// vr_agpj_dis = vr_agpj_dis + won;
	G->vr_agpj_dis = G->vr_agpj_dis + won;
	// vr_agpj_shot = vr_agpj_shot + 1;
	G->vr_agpj_shot = G->vr_agpj_shot + 1.0f;
	// vr_agpj_step = (won || k == 4 || g.health < 4000 || !g.vr_ag_prop) ? 1 : 2; // (a fresh grunt: disarmed, blasted)
	t0 = won || (k == 4.0f);
	if (!QI(t0))
	{
		t1 = QI(E(g_)->health < 4000.0f);
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(QCPP_ENOT(E(g_)->vr_ag_prop));
	}
	if (t0 || QF(t1))
	{
		ternary_77507 = 1.0f;
	}
	else
	{
		ternary_77507 = 2.0f;
	}
	G->vr_agpj_step = ternary_77507;
	// if(vr_agpj_shot >= vr_agpj_n)
	if (G->vr_agpj_shot >= G->vr_agpj_n)
	{
		// VR_AGPJ_Report();
		qc::VR_AGPJ_Report();
		// vr_agpj_case = vr_agpj_case + 1;
		G->vr_agpj_case = G->vr_agpj_case + 1.0f;
		// vr_agpj_step = 0;
		G->vr_agpj_step = 0.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGST_Print ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_Print (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGST_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_Check (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGST_Setup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGST_Setup (F(OFS_PARM0));
}
void VR_AGST_Target ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGST_Target (I(OFS_PARM0));
}
void VR_AGST_AimAt ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGST_AimAt (I(OFS_PARM0), I(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_AGST_Fire ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_Fire (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGST_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGST_Report ();
	QCPP_DONEG();
}
void VR_AGS_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGS_TestFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AGPJ_KindName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGPJ_KindName (F(OFS_PARM0));
}
void VR_AGPJ_WhereName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGPJ_WhereName (F(OFS_PARM0));
}
void VR_AGPJ_Expect ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPJ_Expect (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_AGPJ_Damage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGPJ_Damage (F(OFS_PARM0));
}
void VR_AGPJ_AimAt ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPJ_AimAt (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void VR_AGPJ_Fire ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPJ_Fire (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_AGPJ_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGPJ_Report ();
	QCPP_DONEG();
}
void VR_AGS_ProjTestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGS_ProjTestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
