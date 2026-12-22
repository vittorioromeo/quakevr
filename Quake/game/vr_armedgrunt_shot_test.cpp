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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_single_far_nail_its_own {72933}; // "a single far nail, its own roll: 0.1..0.35:"
constexpr game::StrImm a_single_far_shot_0_05 {72934}; // "a single far shot: 0.05 at most:"
constexpr game::StrImm a_trial_rolls_2f_shots_stopped {72928}; // "    a trial: rolls %.2f, shots stopped %.2f, health lost ..."
constexpr game::StrImm absorb_pellets_stopped_no_more_health {72938}; // "absorb: pellets stopped, no more health lost than passing..."
constexpr game::StrImm absorb_shotgun_2_m_on_the {72925}; // "absorb: shotgun 2 m on the gun"
constexpr game::StrImm agshot {72940}; // "agshot"
constexpr game::StrImm agshot_s_nl {72910}; // "agshot: %s\n"
constexpr game::StrImm done {72941}; // "done:"
constexpr game::StrImm dual_shotgun_2_m_on_the {72926}; // "dual: shotgun 2 m on the left hand's crowbar"
constexpr game::StrImm dual_the_left_s_alone_g {72939}; // "dual: the left's alone (%g wrong), over 0.3:"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm hand_only_shotgun_2_m_on {72920}; // "hand only: shotgun 2 m on the muzzle end"
constexpr game::StrImm hand_only_shotgun_2_m_on_2 {72921}; // "hand only: shotgun 2 m on the forearm"
constexpr game::StrImm hand_only_the_muzzle_end_0 {72935}; // "hand only, the muzzle end: 0.05 at most:"
constexpr game::StrImm lava_nail {58142}; // "lava nail"
constexpr game::StrImm lightning_0_2_s_0_2 {72932}; // "lightning 0.2 s: 0.2..0.6:"
constexpr game::StrImm lightning_0_2_s_on_the {72918}; // "lightning 0.2 s on the gun, 5 m"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n1_2 {54936}; // "-1"
constexpr game::StrImm n1_nail_on_the_gun_10 {72916}; // "1 nail on the gun, 10 m"
constexpr game::StrImm n1_pellet_on_the_gun_10 {72917}; // "1 pellet on the gun, 10 m"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n3_nails_0_25_0_5 {72931}; // "3 nails: 0.25..0.5:"
constexpr game::StrImm n3_nails_each_its_roll_0 {72930}; // "3 nails, each its roll: 0.3..0.7:"
constexpr game::StrImm n3_nails_in_0_4_s {72915}; // "3 nails in 0.4 s on the gun, 5 m"
constexpr game::StrImm n3_off {72946}; // "3 off"
constexpr game::StrImm n6_off {72947}; // "6 off"
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm on_the_forearm {72945}; // "on the forearm"
constexpr game::StrImm on_the_gun {72944}; // "on the gun"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm pistol_nail {72943}; // "pistol nail"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm projectiles_done {72950}; // "projectiles done:"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm s_g_g_disarmed_2f_hits {72927}; // "%s: %g/%g disarmed (%.2f), hits on weapons %.2f, on hands..."
constexpr game::StrImm s_s {56300}; // "%s %s"
constexpr game::StrImm s_s_g_g_disarmed_2f {72948}; // "%s %s: %g/%g disarmed (%.2f), rolls %g, chance %.3f"
constexpr game::StrImm s_want_3f {72949}; // "%s, want %.3f:"
constexpr game::StrImm shotgun_15_m_on_the_gun {72913}; // "shotgun 15 m on the gun"
constexpr game::StrImm shotgun_2_m_0_5_0 {72929}; // "shotgun 2 m: 0.5..0.8, none stopped:"
constexpr game::StrImm shotgun_2_m_on_the_forearm {72919}; // "shotgun 2 m on the forearm"
constexpr game::StrImm shotgun_2_m_on_the_gun {72911}; // "shotgun 2 m on the gun"
constexpr game::StrImm shotgun_5_m_on_the_gun {72912}; // "shotgun 5 m on the gun"
constexpr game::StrImm super_nail {61186}; // "super nail"
constexpr game::StrImm super_shotgun_2_m_on_the {72914}; // "super shotgun 2 m on the gun"
constexpr game::StrImm toggleconsole_quit_nl {72942}; // "toggleconsole; quit\n"
constexpr game::StrImm volumes_1_shotgun_15_m_on {72923}; // "volumes -1: shotgun 15 m on the gun"
constexpr game::StrImm volumes_3_over_1_2f {72937}; // "volumes +3 over -1 (%.2f):"
constexpr game::StrImm volumes_3_shotgun_15_m_on {72924}; // "volumes +3: shotgun 15 m on the gun"
constexpr game::StrImm vr_agrunt_fall_drop {51272}; // "vr_agrunt_fall_drop"
constexpr game::StrImm vr_agrunt_shotdisarm_block {51402}; // "vr_agrunt_shotdisarm_block"
constexpr game::StrImm vr_agrunt_shotdisarm_parts {51410}; // "vr_agrunt_shotdisarm_parts"
constexpr game::StrImm vr_agrunt_shotdisarm_proj {51411}; // "vr_agrunt_shotdisarm_proj"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_vol_shot_hand {51484}; // "vr_agrunt_vol_shot_hand"
constexpr game::StrImm vr_agrunt_vol_shot_weapon {51485}; // "vr_agrunt_vol_shot_weapon"
constexpr game::StrImm weapon_only_shotgun_2_m_on {72922}; // "weapon only: shotgun 2 m on the forearm"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_shot_test.qc:50
void VR_AGST_Print (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Print);
	// void(string s) VR_AGST_Print = { bprint(sprintf("agshot: %s\n", s)); };
	bi::bprint (bi::sprintf (qstr::agshot_s_nl, s));
}

// vr_armedgrunt_shot_test.qc:53
void VR_AGST_Check (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Check);
	int ternary;
	// VR_AGST_Print(sprintf("%s %s", what, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	qc::VR_AGST_Print (Str (QI (bi::sprintf (qstr::s_s, what, ternary).bits ())));
	// VR_Test_Count(ok);
	qc::VR_Test_Count (ok);
	// };
}

// The roll's chance for a shot that did `damage` to the hand (a pellet beside it counts half), straight from the settings
// (VR_Disarm_Roll's rule: none under the threshold).
float VR_AGST_ForearmChance (float damage)
{
	QCPP_VM ();
	const float need = qbi::max_ (0.01f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_damage));
	if (damage < need)
	{
		return 0.0f;
	}
	const float chance = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance) +
	                     (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance_scale) * ((damage / need) - 1.0f));
	return qbi::min_ (G->VR_AGS_MAX_CHANCE_, qbi::max_ (0.0f, chance));
}

// vr_armedgrunt_shot_test.qc:60
float VR_AGST_Setup (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Setup);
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
	bi::cvar_set (qstr::vr_agrunt_shotdisarm_parts, Str (QI (bi::ftos (G->vr_agst_keep_parts).bits ())));
	// cvar_set("vr_agrunt_vol_shot_weapon", ftos(vr_agst_keep_size));
	bi::cvar_set (qstr::vr_agrunt_vol_shot_weapon, Str (QI (bi::ftos (G->vr_agst_keep_size).bits ())));
	// cvar_set("vr_agrunt_vol_shot_hand", ftos(vr_agst_keep_hand));
	bi::cvar_set (qstr::vr_agrunt_vol_shot_hand, Str (QI (bi::ftos (G->vr_agst_keep_hand).bits ())));
	// cvar_set("vr_agrunt_shotdisarm_block", "0"); // (the cases as measured: on into the body; case 14 stopped)
	bi::cvar_set (qstr::vr_agrunt_shotdisarm_block, qstr::n0);
	// if(c == 0) { vr_agst_name = "shotgun 2 m on the gun"; return TRUE; }
	if (c == 0.0f)
	{
		G->vr_agst_name = qstr::shotgun_2_m_on_the_gun;
		return G->TRUE_;
	}
	// if(c == 1) { vr_agst_name = "shotgun 5 m on the gun"; vr_agst_dist = 160; return TRUE; }
	if (c == 1.0f)
	{
		G->vr_agst_name = qstr::shotgun_5_m_on_the_gun;
		G->vr_agst_dist = 160.0f;
		return G->TRUE_;
	}
	// if(c == 2) { vr_agst_name = "shotgun 15 m on the gun"; vr_agst_dist = 480; return TRUE; }
	if (c == 2.0f)
	{
		G->vr_agst_name = qstr::shotgun_15_m_on_the_gun;
		G->vr_agst_dist = 480.0f;
		return G->TRUE_;
	}
	// if(c == 3) { vr_agst_name = "super shotgun 2 m on the gun"; vr_agst_kind = 1; return TRUE; }
	if (c == 3.0f)
	{
		G->vr_agst_name = qstr::super_shotgun_2_m_on_the;
		G->vr_agst_kind = 1.0f;
		return G->TRUE_;
	}
	// if(c == 4) { vr_agst_name = "3 nails in 0.4 s on the gun, 5 m"; vr_agst_kind = 2; vr_agst_count = 3; vr_agst_dist = 160; return TRUE; }
	if (c == 4.0f)
	{
		G->vr_agst_name = qstr::n3_nails_in_0_4_s;
		G->vr_agst_kind = 2.0f;
		G->vr_agst_count = 3.0f;
		G->vr_agst_dist = 160.0f;
		return G->TRUE_;
	}
	// if(c == 5) { vr_agst_name = "1 nail on the gun, 10 m"; vr_agst_kind = 2; vr_agst_dist = 320; return TRUE; }
	if (c == 5.0f)
	{
		G->vr_agst_name = qstr::n1_nail_on_the_gun_10;
		G->vr_agst_kind = 2.0f;
		G->vr_agst_dist = 320.0f;
		return G->TRUE_;
	}
	// if(c == 6) { vr_agst_name = "1 pellet on the gun, 10 m"; vr_agst_kind = 4; vr_agst_dist = 320; return TRUE; }
	if (c == 6.0f)
	{
		G->vr_agst_name = qstr::n1_pellet_on_the_gun_10;
		G->vr_agst_kind = 4.0f;
		G->vr_agst_dist = 320.0f;
		return G->TRUE_;
	}
	// if(c == 7) { vr_agst_name = "lightning 0.2 s on the gun, 5 m"; vr_agst_kind = 3; vr_agst_count = 2; vr_agst_dist = 160; return TRUE; }
	if (c == 7.0f)
	{
		G->vr_agst_name = qstr::lightning_0_2_s_on_the;
		G->vr_agst_kind = 3.0f;
		G->vr_agst_count = 2.0f;
		G->vr_agst_dist = 160.0f;
		return G->TRUE_;
	}
	// if(c == 8) { vr_agst_name = "shotgun 2 m on the forearm"; vr_agst_aim = 1; return TRUE; }
	if (c == 8.0f)
	{
		G->vr_agst_name = qstr::shotgun_2_m_on_the_forearm;
		G->vr_agst_aim = 1.0f;
		return G->TRUE_;
	}
	// if(c == 9)
	if (c == 9.0f)
	{
		// vr_agst_name = "hand only: shotgun 2 m on the muzzle end";
		G->vr_agst_name = qstr::hand_only_shotgun_2_m_on;
		// vr_agst_aim = 2;
		G->vr_agst_aim = 2.0f;
		// cvar_set("vr_agrunt_shotdisarm_parts", "1");
		bi::cvar_set (qstr::vr_agrunt_shotdisarm_parts, qstr::n1);
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 10)
	if (c == 10.0f)
	{
		// vr_agst_name = "hand only: shotgun 2 m on the forearm";
		G->vr_agst_name = qstr::hand_only_shotgun_2_m_on_2;
		// vr_agst_aim = 1;
		G->vr_agst_aim = 1.0f;
		// cvar_set("vr_agrunt_shotdisarm_parts", "1");
		bi::cvar_set (qstr::vr_agrunt_shotdisarm_parts, qstr::n1);
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 11)
	if (c == 11.0f)
	{
		// vr_agst_name = "weapon only: shotgun 2 m on the forearm";
		G->vr_agst_name = qstr::weapon_only_shotgun_2_m_on;
		// vr_agst_aim = 1;
		G->vr_agst_aim = 1.0f;
		// cvar_set("vr_agrunt_shotdisarm_parts", "0");
		bi::cvar_set (qstr::vr_agrunt_shotdisarm_parts, qstr::n0);
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 12)
	if (c == 12.0f)
	{
		// vr_agst_name = "volumes -1: shotgun 15 m on the gun";
		G->vr_agst_name = qstr::volumes_1_shotgun_15_m_on;
		// vr_agst_dist = 480;
		G->vr_agst_dist = 480.0f;
		// cvar_set("vr_agrunt_vol_shot_weapon", "-1");
		bi::cvar_set (qstr::vr_agrunt_vol_shot_weapon, qstr::n1_2);
		// cvar_set("vr_agrunt_vol_shot_hand", "-1");
		bi::cvar_set (qstr::vr_agrunt_vol_shot_hand, qstr::n1_2);
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 13)
	if (c == 13.0f)
	{
		// vr_agst_name = "volumes +3: shotgun 15 m on the gun";
		G->vr_agst_name = qstr::volumes_3_shotgun_15_m_on;
		// vr_agst_dist = 480;
		G->vr_agst_dist = 480.0f;
		// cvar_set("vr_agrunt_vol_shot_weapon", "3");
		bi::cvar_set (qstr::vr_agrunt_vol_shot_weapon, qstr::n3);
		// cvar_set("vr_agrunt_vol_shot_hand", "3");
		bi::cvar_set (qstr::vr_agrunt_vol_shot_hand, qstr::n3);
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 14)
	if (c == 14.0f)
	{
		// vr_agst_name = "absorb: shotgun 2 m on the gun";
		G->vr_agst_name = qstr::absorb_shotgun_2_m_on_the;
		// cvar_set("vr_agrunt_shotdisarm_block", "1");
		bi::cvar_set (qstr::vr_agrunt_shotdisarm_block, qstr::n1);
		// return TRUE;
		return G->TRUE_;
	}
	// if(c == 15)
	if (c == 15.0f)
	{
		// vr_agst_name = "dual: shotgun 2 m on the left hand's crowbar";
		G->vr_agst_name = qstr::dual_shotgun_2_m_on_the;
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
Ent VR_AGST_Target (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Target);
	int ternary, ternary_77501;
	// if(vr_agst_dual)
	if (G->vr_agst_dual != 0.0f)
	{
		// return g.vr_ag_prop2.vr_ag_left ? g.vr_ag_prop2 : (g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : world);
		if (E (E (g_)->vr_ag_prop2)->vr_ag_left != 0.0f)
		{
			ternary = E (g_)->vr_ag_prop2.ofs ();
			return Ent (ternary);
		}
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77501 = E (g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77501 = G->world.ofs ();
		}
		ternary = ternary_77501;
		return Ent (ternary);
	}
	// return g.vr_ag_prop;
	return E (g_)->vr_ag_prop;
}

// vr_armedgrunt_shot_test.qc:144
glm::vec3 VR_AGST_AimAt (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_AimAt);
	glm::vec3 v0;
	// if(vr_agst_aim == 1)
	if (G->vr_agst_aim == 1.0f)
	{
		// (The forearm the shot meets is the drawn one, disarmhull's hull of the body's forearm vertices: aim at its
		// middle. The old aim, 0.7 along the guessed grip-to-shoulder line, now lies off the drawn arm: 3 hand hits a
		// shot, 0.5 along it 0.3; testdebt 3, ROUND26.)
		// vector m = disarmhull(g, p.vr_ag_left ? 26 : 25, '0 0 0', '0 0 0', 0);
		v0 = bi::disarmhull (g_, E (p)->vr_ag_left != 0.0f ? 26.0f : 25.0f, glm::vec3 (0.0f), glm::vec3 (0.0f), 0.0f);
		// if(vlen(m - p.origin) < 48) return m;
		if (qbi::vlen (v0 - E (p)->origin) < 48.0f)
		{
			return v0;
		}
		// VR_AGS_HandLine(g, p);
		qc::VR_AGS_HandLine (g_, p);
		// return vr_ags_ha + (vr_ags_hb - vr_ags_ha) * 0.7;
		return G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * 0.699999988f);
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// if(vr_agst_aim == 2)
	if (G->vr_agst_aim == 2.0f)
	{
		// return vr_ag_wb - normalize(vr_ag_wb - p.origin) * 2;
		v0 = qbi::normalize (G->vr_ag_wb - E (p)->origin) * 2.0f;
		return G->vr_ag_wb - v0;
	}
	// return p.origin + (vr_ag_wb - p.origin) * 0.5;
	return E (p)->origin + ((G->vr_ag_wb - E (p)->origin) * 0.5f);
}

// vr_armedgrunt_shot_test.qc:160
void VR_AGST_Fire (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Fire);
	float n, ternary, ternary_77517, ternary_77524;
	int pl;
	glm::vec3 at, eye, dir, from, spread, ternary_77521, v0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// vector at = VR_AGST_AimAt(g, p);
	at = qc::VR_AGST_AimAt (g_, p);
	// vector eye = pl.origin + pl.view_ofs;
	eye = E (pl)->origin + E (pl)->view_ofs;
	// vector dir = normalize(at - eye);
	dir = qbi::normalize (at - eye);
	// vector from = at - dir * vr_agst_dist;
	from = at - (dir * G->vr_agst_dist);
	// entity oldself = self;
	// self = pl;
	const SelfScope selfScope {Ent (pl)};
	// if(vr_agst_kind == 2)
	if (G->vr_agst_kind == 2.0f)
	{
		// launch_spike(from, dir);
		qc::launch_spike (from, dir);
		// else if(vr_agst_kind == 3)
	}
	else if (G->vr_agst_kind == 3.0f)
	{
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		// LightningDamage(from, at + dir * 64, pl, cvar_hget(cvarh_vr_dmg_lightning));
		v0 = at + (dir * 64.0f);
		qc::LightningDamage (from, v0, Ent (pl), qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
		// VR_Hit_End();
		qc::VR_Hit_End ();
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
			ternary_77521 = glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f);
		}
		else
		{
			ternary_77521 = glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f);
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
		G->vr_pellet_damage = qbi::cvar_hget (ternary_77524);
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = G->TRUE_;
		// vr_tracer_from = from;
		G->vr_tracer_from = from;
		// FireBulletsImpl(n, dir, spread, from, 2048, FALSE);
		qc::FireBulletsImpl (n, dir, spread, from, 2048.0f, G->cVR_OffHand, G->vr_agst_kind == 0.f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// self = oldself;
	}
	// };
}

// vr_armedgrunt_shot_test.qc:195
void VR_AGST_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Report);
	float n, rate, loss, ab, c, proj, t0;
	int ternary, ternary_77506;
	// float n = max(1, vr_agst_n);
	n = qbi::max_ (1.0f, G->vr_agst_n);
	// float rate = vr_agst_dis / n;
	rate = G->vr_agst_dis / n;
	// float loss = vr_agst_loss / n;
	loss = G->vr_agst_loss / n;
	// float ab = (vr_ags_absorbed - vr_agst_ab0) / n;
	ab = (G->vr_ags_absorbed - G->vr_agst_ab0) / n;
	// vr_agst_n, rate, (vr_ags_hits_w - vr_agst_hw0) / n, (vr_ags_hits_h - vr_agst_hh0) / n));
	qc::VR_AGST_Print (Str (QI (
	    bi::sprintf (qstr::s_g_g_disarmed_2f_hits,
	                 G->vr_agst_name,
	                 G->vr_agst_dis,
	                 G->vr_agst_n,
	                 rate,
	                 (G->vr_ags_hits_w - G->vr_agst_hw0) / n,
	                 (G->vr_ags_hits_h - G->vr_agst_hh0) / n)
	        .bits ())));
	// VR_AGST_Print(sprintf("    a trial: rolls %.2f, shots stopped %.2f, health lost %.1f", (vr_ags_rolls - vr_agst_r0) / n, ab,
	// loss));
	qc::VR_AGST_Print (Str (QI (
	    bi::sprintf (qstr::a_trial_rolls_2f_shots_stopped, (G->vr_ags_rolls - G->vr_agst_r0) / n, ab, loss).bits ())));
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
		qc::VR_AGST_Check (qstr::shotgun_2_m_0_5_0, float (t0 && (ab == 0.0f)));
	}
	// float proj = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj); // (each nail its own roll, 0.2 a nail: 3 of them 0.49)
	proj = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj);
	// if(c == 4) { VR_AGST_Check(proj ? "3 nails, each its roll: 0.3..0.7:" : "3 nails: 0.25..0.5:", proj ? (rate >= 0.3 && rate <= 0.7) : (rate >= 0.25 && rate <= 0.
	if (c == 4.0f)
	{
		if (proj != 0.0f)
		{
			ternary = qstr::n3_nails_each_its_roll_0.id ();
		}
		else
		{
			ternary = qstr::n3_nails_0_25_0_5.id ();
		}
		if (proj != 0.0f)
		{
			ternary_77506 = QI ((rate >= 0.300000012f) && (rate <= 0.699999988f));
		}
		else
		{
			ternary_77506 = QI ((rate >= 0.25f) && (rate <= 0.5f));
		}
		qc::VR_AGST_Check (Str (ternary), QF (ternary_77506));
	}
	// if(c == 7) { VR_AGST_Check("lightning 0.2 s: 0.2..0.6:", rate >= 0.2 && rate <= 0.6); }
	if (c == 7.0f)
	{
		qc::VR_AGST_Check (qstr::lightning_0_2_s_0_2, float ((rate >= 0.200000003f) && (rate <= 0.600000024f)));
	}
	// if(c == 5 && proj) { VR_AGST_Check("a single far nail, its own roll: 0.1..0.35:", rate >= 0.1 && rate <= 0.35); }
	if ((c == 5.0f) && proj)
	{
		// At 3206.25 u/s, some direct shots enter the near zone one tick
		// before contact. Check the actual chance independently of the dice.
		const float expected = qc::VR_AGPJ_Expect (qc::VR_AGPJ_Damage (0.0f), 1.0f);
		const float mean = G->vr_agpj_csum / n;
		qc::VR_AGST_Check (bi::sprintf (Str::engine ("direct nail at 10 m, mean chance %.3f (want %.3f)"), mean, expected),
		                   float (qbi::fabs (mean - expected) < 0.01f));
		qc::VR_AGST_Check (qstr::a_single_far_nail_its_own, float ((rate >= 0.100000001f) && (rate <= 0.349999994f)));
		// else if(c == 5 || c == 6) { VR_AGST_Check("a single far shot: 0.05 at most:", rate <= 0.05); }
	}
	else if ((c == 5.0f) || (c == 6.0f))
	{
		qc::VR_AGST_Check (qstr::a_single_far_shot_0_05, float (rate <= 0.0500000007f));
	}
	// if(c == 9) { VR_AGST_Check("hand only, the muzzle end: 0.05 at most:", rate <= 0.05); }
	if (c == 9.0f)
	{
		qc::VR_AGST_Check (qstr::hand_only_the_muzzle_end_0, float (rate <= 0.0500000007f));
	}
	// (2026-12-22: "over 0.2" of 40 shots before, which failed on and off. The share isn't one number: the drawn arm rests
	// in one of two places, the same for a whole map and changing from one map load to the next in one game (why is not
	// found; not vr_agarms_lod, not the elbow kept from the last grunt of its number). In the one 5.3 to 5.6 of the 6
	// pellets count on the hand and about 0.54 of the shots disarm, in the other, the forearm 1.8 units higher, 3.4 to 3.9
	// and about 0.2 (0.17 at the least of ten runs of 100 shots). So the chance is checked against the damage each shot did to
	// the hand, and the dice against it; and it is over 0.1 in either place: pellets that count for too little fail.)
	if (c == 10.0f)
	{
		const float mean = G->vr_agpj_csum / n, want = G->vr_agst_small / n;
		qc::VR_AGST_Check (bi::sprintf (Str::engine ("hand only, the forearm, mean chance %.3f (want %.3f by its damage, over 0.1)"),
		                                mean,
		                                want),
		                   float (want > 0.1f && qbi::fabs (mean - want) < 0.01f));
		// (4 standard deviations: once in 16000 by chance)
		const float off = qbi::fabs (G->vr_agst_dis - G->vr_agpj_csum), most = 4.0f * qbi::sqrt (G->vr_agst_wrong);
		qc::VR_AGST_Check (bi::sprintf (Str::engine ("hand only, the forearm, disarmed as rolled (%.1f off, %.1f at most)"),
		                                off,
		                                most),
		                   float (off <= most));
		const float hits = (G->vr_ags_hits_h - G->vr_agst_hh0) / n;
		qc::VR_AGST_Check (bi::sprintf (Str::engine ("hand only, the forearm, %.2f of 6 pellets on it (over 2.5)"), hits),
		                   float (hits > 2.5f));
	}
	// if(c == 12) { vr_agst_small = rate; }
	if (c == 12.0f)
	{
		G->vr_agst_small = rate;
	}
	// if(c == 13) { VR_AGST_Check(sprintf("volumes +3 over -1 (%.2f):", vr_agst_small), rate > vr_agst_small); }
	if (c == 13.0f)
	{
		bi::sprintf (qstr::volumes_3_over_1_2f, G->vr_agst_small);
		qc::VR_AGST_Check (Str (QI (F (OFS_RETURN))), float (rate > G->vr_agst_small));
	}
	// if(c == 14)
	if (c == 14.0f)
	{
		// VR_AGST_Check(sprintf("absorb: pellets stopped, no more health lost than passing through (%.1f):", vr_agst_loss0),
		bi::sprintf (qstr::absorb_pellets_stopped_no_more_health, G->vr_agst_loss0);
		// ab >= 3 && loss < vr_agst_loss0);
		qc::VR_AGST_Check (Str (QI (F (OFS_RETURN))), float ((ab >= 3.0f) && (loss < G->vr_agst_loss0)));
	}
	// if(c == 15) { VR_AGST_Check(sprintf("dual: the left's alone (%g wrong), over 0.3:", vr_agst_wrong), vr_agst_wrong == 0 && rate > 0.3); }
	if (c == 15.0f)
	{
		bi::sprintf (qstr::dual_the_left_s_alone_g, G->vr_agst_wrong);
		qc::VR_AGST_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_agst_wrong == 0.0f) && (rate > 0.300000012f)));
	}
	// };
}

// vr_armedgrunt_shot_test.qc:230
void VR_AGS_TestFrame (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_TestFrame);
	float ternary, ternary_77503, ternary_77504, ternary_77508, ternary_77509, t0;
	int t2 = I (87702); // (read before written on a path: the VM's slot)
	int pl, g_, p, ternary_77506, ternary_77507, t1;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agst_g;
	g_ = G->vr_agst_g.ofs ();
	// pl.flags = pl.flags | FL_NOTARGET;
	t1 = QCPP_ADDRESS (pl, fld::flags, 715901);
	QCPP_STOREP (t1, QI ((float)((int)E (pl)->flags | (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agst_step == 0)
	if (G->vr_agst_step == 0.0f)
	{
		// if(vr_agst_case == 0)
		if (G->vr_agst_case == 0.0f)
		{
			// vr_agst_keep_parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
			G->vr_agst_keep_parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
			// vr_agst_keep_size = cvar_hget(cvarh_vr_agrunt_vol_shot_weapon);
			G->vr_agst_keep_size = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_weapon);
			// vr_agst_keep_hand = cvar_hget(cvarh_vr_agrunt_vol_shot_hand);
			G->vr_agst_keep_hand = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_shot_hand);
			// vr_agst_keep_absorb = cvar_hget(cvarh_vr_agrunt_shotdisarm_block);
			G->vr_agst_keep_absorb = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
			// vr_agst_keep_disarm = cvar_hget(cvarh_vr_agrunt_fall_drop);
			G->vr_agst_keep_disarm = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop);
			// cvar_set("vr_agrunt_fall_drop", "0"); // (only its shots: not a knockdown's drop)
			bi::cvar_set (qstr::vr_agrunt_fall_drop, qstr::n0);
			// VR_Test_Nest("agshot", VR_TEST_LOUD);
			qc::VR_Test_Nest (qstr::agshot, G->TRUE_);
		}
		// if(!VR_AGST_Setup(vr_agst_case))
		t0 = qc::VR_AGST_Setup (G->vr_agst_case);
		if (!QI (t0))
		{
			// cvar_set("vr_agrunt_fall_drop", ftos(vr_agst_keep_disarm));
			bi::cvar_set (qstr::vr_agrunt_fall_drop, Str (QI (bi::ftos (G->vr_agst_keep_disarm).bits ())));
			// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agst_keep_absorb));
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_block, Str (QI (bi::ftos (G->vr_agst_keep_absorb).bits ())));
			// VR_Test_VerdictPart("done:");
			qc::VR_Test_VerdictPart (qstr::done);
			// VR_Test_Unnest();
			// QVR (testdebt, 2026-12-04): agshot's checks counted in agtest's tally ("test 52 over: 0 passed, 0
			// failed" before: Unnest put the outer tally back, its FAIL lines in no verdict)
			{
				const float innerPass = G->vr_test_pass, innerFail = G->vr_test_fail;
				qc::VR_Test_Unnest ();
				G->vr_test_pass = G->vr_test_pass + innerPass;
				G->vr_test_fail = G->vr_test_fail + innerFail;
			}
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// vr_agst_case = 0;
			G->vr_agst_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// if(cvar_hget(cvarh_scratch2) == 1)
			t0 = qbi::cvar_hget (G->cvarh_scratch2) == 1.0f;
			if (QI (t0))
			{
				// localcmd("toggleconsole; quit\n"); // (a headless run's end, however long it took)
				bi::localcmd (qstr::toggleconsole_quit_nl);
			}
			// return;
			return;
		}
		// vr_agst_n = cvar_hget(cvarh_scratch1) > 0 ? cvar_hget(cvarh_scratch1) : (vr_agst_case <= 8 ? 100 : 40); // (the defaults' rates: 100)
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_scratch1);
			ternary = t0;
		}
		else
		{
			if (G->vr_agst_case <= 8.0f || G->vr_agst_case == 10.0f)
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
		if (G->vr_agst_case == 5.0f || G->vr_agst_case == 10.0f)
			G->vr_agpj_csum = 0.0f;
		if (G->vr_agst_case == 10.0f)
			G->vr_agst_small = 0.0f; // (the chances wanted, their sum; vr_agst_wrong below: the dice's variance)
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
		qc::VR_AGPT_Clear ();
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
		G->vr_agst_g = qc::VR_AGT_Spawn (G->vr_agst_wid, 520.0f);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_agst_g.health = 5000;
		G->vr_agst_g.set (&qfields::health, 5000.0f);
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
		p = qc::VR_AGST_Target (Ent (g_)).ofs ();
		// if(vr_agst_shots == 0)
		if (G->vr_agst_shots == 0.0f)
		{
			// vr_agst_d0 = vr_ags_disarms;
			G->vr_agst_d0 = G->vr_ags_disarms;
			if (G->vr_agst_case == 5.0f)
				G->vr_ags_last_chance = 0.0f;
			if (G->vr_agst_case == 10.0f)
				G->vr_disarm_chance = 0.0f; // (no roll, no chance)
			// vr_agst_h0 = g.health; // (its spawn may have set its own since)
			G->vr_agst_h0 = E (g_)->health;
			// vr_agst_right = vr_agst_dual ? (g.vr_ag_prop == p ? g.vr_ag_prop2 : g.vr_ag_prop) : world;
			if (G->vr_agst_dual != 0.0f)
			{
				if (E (g_)->vr_ag_prop.ofs () == p)
				{
					ternary_77506 = E (g_)->vr_ag_prop2.ofs ();
				}
				else
				{
					ternary_77506 = E (g_)->vr_ag_prop.ofs ();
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
		if (QF (p) && (G->vr_ags_disarms == G->vr_agst_d0))
		{
			// VR_AGST_Fire(g, p);
			qc::VR_AGST_Fire (Ent (g_), Ent (p));
			if (G->vr_agst_case == 10.0f)
				G->vr_agst_small += VR_AGST_ForearmChance (E (p)->vr_ags_acc); // (rolled in the frame after)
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
				F (OFS_RETURN) = qc::VR_NailSpeed ();
				ternary_77509 = G->vr_agst_dist / F (OFS_RETURN);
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
	if (G->vr_agst_case == 5.0f)
		G->vr_agpj_csum += G->vr_ags_last_chance;
	if (G->vr_agst_case == 10.0f)
	{
		G->vr_agpj_csum += G->vr_disarm_chance;
		G->vr_agst_wrong += G->vr_disarm_chance * (1.0f - G->vr_disarm_chance);
	}
	// if(vr_ags_disarms > vr_agst_d0)
	if (G->vr_ags_disarms > G->vr_agst_d0)
	{
		// vr_agst_dis = vr_agst_dis + 1;
		G->vr_agst_dis = G->vr_agst_dis + 1.0f;
		// if(vr_agst_dual && (!vr_agst_right || (g.vr_ag_prop != vr_agst_right && g.vr_ag_prop2 != vr_agst_right)))
		t0 = G->vr_agst_dual != 0.0f;
		if (QI (t0))
		{
			t0 = QCPP_ENOT (G->vr_agst_right);
			if (!QI (t0))
			{
				t1 = QI (E (g_)->vr_ag_prop != G->vr_agst_right);
				if (t1)
				{
					t2 = QI (E (g_)->vr_ag_prop2 != G->vr_agst_right);
				}
				t1 = QI (QF (t1) && QF (t2));
			}
			t0 = t0 || QF (t1);
		}
		if (G->vr_agst_dual && t0)
		{
			// vr_agst_wrong = vr_agst_wrong + 1;
			G->vr_agst_wrong = G->vr_agst_wrong + 1.0f;
		}
		// vr_agst_loss = vr_agst_loss + (vr_agst_h0 - g.health);
	}
	G->vr_agst_loss = G->vr_agst_loss + (G->vr_agst_h0 - E (g_)->health);
	// vr_agst_trial = vr_agst_trial + 1;
	G->vr_agst_trial = G->vr_agst_trial + 1.0f;
	// vr_agst_step = 1;
	G->vr_agst_step = 1.0f;
	// if(vr_agst_trial >= vr_agst_n)
	if (G->vr_agst_trial >= G->vr_agst_n)
	{
		// VR_AGST_Report();
		qc::VR_AGST_Report ();
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agst_case = vr_agst_case + 1;
		G->vr_agst_case = G->vr_agst_case + 1.0f;
		// vr_agst_step = 0;
		G->vr_agst_step = 0.0f;
	}
	// };
}

// vr_armedgrunt_shot_test.qc:356
Str VR_AGPJ_KindName (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_KindName);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	// return k == 0 ? "nail" : k == 1 ? "super nail" : k == 2 ? "pistol nail" : k == 3 ? "lava nail" : "rocket";
	if (k == 0.0f)
	{
		ternary = qstr::nail.id ();
		return Str (ternary);
	}
	if (k == 1.0f)
	{
		ternary_77501 = qstr::super_nail.id ();
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77502 = qstr::pistol_nail.id ();
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77503 = qstr::lava_nail.id ();
			}
			else
			{
				ternary_77503 = qstr::rocket.id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_shot_test.qc:360
Str VR_AGPJ_WhereName (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_WhereName);
	int ternary, ternary_77501, ternary_77502;
	// string(float w) VR_AGPJ_WhereName = { return w == 0 ? "on the gun" : w == 1 ? "on the forearm" : w == 2 ? "3 off" : "6 off"; };
	if (w == 0.0f)
	{
		ternary = qstr::on_the_gun.id ();
		return Str (ternary);
	}
	if (w == 1.0f)
	{
		ternary_77501 = qstr::on_the_forearm.id ();
	}
	else
	{
		if (w == 2.0f)
		{
			ternary_77502 = qstr::n3_off.id ();
		}
		else
		{
			ternary_77502 = qstr::n6_off.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_shot_test.qc:364
float VR_AGPJ_Expect (float dmg, float f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Expect);
	float c, t0;
	// float c = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_chance) * dmg / max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_ref));
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_chance) * dmg;
	c = t0 / qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_ref));
	// return min(cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_max), c) * f;
	t0 = qbi::min_ (qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_max), c) * f;
	return t0;
}

// vr_armedgrunt_shot_test.qc:370
float VR_AGPJ_Damage (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Damage);
	float t0;
	// if(k == 1) { return VR_WpnDmg(vr_agt_player, cvarh_vr_dmg_super_nail, 18); }
	if (k == 1.0f)
	{
		return qc::VR_WpnDmg (G->vr_agt_player, G->cvarh_vr_dmg_super_nail, 18.0f);
	}
	// if(k == 2) { return VR_WpnDmg(vr_agt_player, cvarh_vr_dmg_nailpistol, 9); }
	if (k == 2.0f)
	{
		return qc::VR_WpnDmg (G->vr_agt_player, G->cvarh_vr_dmg_nailpistol, 9.0f);
	}
	// if(k == 4) { return 110 * VR_WpnDmgScale(vr_agt_player, cvarh_vr_dmg_rocket, 100); }
	if (k == 4.0f)
	{
		t0 = 110.0f * qc::VR_WpnDmgScale (G->vr_agt_player, G->cvarh_vr_dmg_rocket, 100.0f);
		return t0;
	}
	// return VR_WpnDmg(vr_agt_player, cvarh_vr_dmg_nail, 9);
	return qc::VR_WpnDmg (G->vr_agt_player, G->cvarh_vr_dmg_nail, 9.0f);
}

// vr_armedgrunt_shot_test.qc:379
glm::vec3 VR_AGPJ_AimAt (Ent g_, Ent p, float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_AimAt);
	float ternary, ternary_77515;
	glm::vec3 at, eye, dir, off, v0;
	// if(w == 1)
	if (w == 1.0f)
	{
		// VR_AGS_HandLine(g, p);
		qc::VR_AGS_HandLine (g_, p);
		// return vr_ags_ha + (vr_ags_hb - vr_ags_ha) * 0.7;
		return G->vr_ags_ha + ((G->vr_ags_hb - G->vr_ags_ha) * 0.699999988f);
	}
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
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
		eye = E (G->vr_agt_player)->origin + E (G->vr_agt_player)->view_ofs;
		// vector dir = normalize(at - eye);
		dir = qbi::normalize (at - eye);
		// vector off = normalize(VR_Cross(dir, vr_ag_wb - vr_ag_wa));
		off = qbi::normalize (qc::VR_Cross (dir, G->vr_ag_wb - G->vr_ag_wa));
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
void VR_AGPJ_Fire (Ent g_, Ent p, float k, float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Fire);
	float ternary;
	int pl, e;
	glm::vec3 at, dir, from;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// vector at = VR_AGPJ_AimAt(g, p, w);
	at = qc::VR_AGPJ_AimAt (g_, p, w);
	// vector dir = normalize(at - (pl.origin + pl.view_ofs));
	dir = qbi::normalize (at - (E (pl)->origin + E (pl)->view_ofs));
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
	// self = pl;
	const SelfScope selfScope {Ent (pl)};
	// if(k == 4)
	if (k == 4.0f)
	{
		// e = spawn();
		e = bi::spawn ().ofs ();
		// e.owner = pl;
		Ent (e).set (&qfields::owner, Ent (pl));
		// e.movetype = MOVETYPE_FLYMISSILE;
		Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// e.solid = SOLID_BBOX;
		Ent (e).set (&qfields::solid, G->VR_ATT_DAGGER_);
		// e.classname = "missile";
		Ent (e).set (&qfields::classname, qstr::missile);
		// e.touch = T_MissileTouch;
		Ent (e).set (&qfields::touch, G->T_MissileTouch);
		// e.angles = vectoangles(dir);
		Ent (e).set (&qfields::angles, bi::vectoangles (dir));
		// setmodel(e, "progs/missile.mdl");
		bi::setmodel (Ent (e), qstr::progs_missile_mdl);
		// setsize(e, '0 0 0', '0 0 0');
		bi::setsize (Ent (e), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(e, from);
		bi::setorigin (Ent (e), from);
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
		e = qc::launch_spike (from, dir).ofs ();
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
	// };
}

// vr_armedgrunt_shot_test.qc:436
void VR_AGPJ_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGPJ_Report);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float k, w, n, f, ternary, ternary_77504, ternary_77505, want, mean, rate, sd, ok, ternary_77512, t0, t2;
	int what;
	// float k = floor(vr_agpj_case / 4);
	k = qbi::floor (G->vr_agpj_case / 4.0f);
	// float w = vr_agpj_case - k * 4;
	w = G->vr_agpj_case - (k * 4.0f);
	// float n = max(1, vr_agpj_n);
	n = qbi::max_ (1.0f, G->vr_agpj_n);
	// float f = w == 2 ? max(0, 1 - 3 / max(0.01, cvar_hget(cvarh_vr_agrunt_shotdisarm_proj_near))) : (w == 3 ? 0 : 1);
	if (w == 2.0f)
	{
		t0 = 3.0f / qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_near));
		t0 = qbi::max_ (0.0f, 1.0f - t0);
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
		t0 = 6.0f / qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj_near));
		t0 = qbi::max_ (0.0f, 1.0f - t0);
		ternary_77505 = t0;
	}
	else
	{
		ternary_77505 = f;
	}
	f = ternary_77505;
	// float want = VR_AGPJ_Expect(VR_AGPJ_Damage(k), f);
	want = qc::VR_AGPJ_Expect (qc::VR_AGPJ_Damage (k), f);
	// float mean = vr_agpj_csum / max(1, vr_agpj_rolled);
	mean = G->vr_agpj_csum / qbi::max_ (1.0f, G->vr_agpj_rolled);
	// float rate = vr_agpj_dis / n;
	rate = G->vr_agpj_dis / n;
	// string what = sprintf("%s %s: %g/%g disarmed (%.2f), rolls %g, chance %.3f", VR_AGPJ_KindName(k),
	// VR_AGPJ_WhereName(w), vr_agpj_dis, n, rate, vr_agpj_rolled, mean);
	t0 = qc::VR_AGPJ_KindName (k).bits ();
	I (OFS_RETURN) = qc::VR_AGPJ_WhereName (w).id ();
	what = bi::sprintf (qstr::s_s_g_g_disarmed_2f, t0, F (OFS_RETURN), G->vr_agpj_dis, n, rate, G->vr_agpj_rolled, mean).id ();
	// float sd = sqrt(want * (1 - want) / n);
	sd = qbi::sqrt ((want * (1.0f - want)) / n);
	// float ok = ((vr_agpj_rolled >= n - 1) && (fabs(mean - want) <= (w == 2 ? 0.03 : 0.01)) && (fabs(rate - want) <= max(0.12, 3 * sd)));
	t0 = G->vr_agpj_rolled >= (n - 1.0f);
	if (QI (t0))
	{
		t2 = qbi::fabs (mean - want);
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
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::fabs (rate - want);
		F (OFS_PARM0) = 0.119999997f;
		F (OFS_PARM1) = 3.0f * sd;
		t1 = F (OFS_RETURN);
		QCPP_BUILTIN (716387, 2, 58); // max
		t1 = t1 <= F (OFS_RETURN);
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
	qc::VR_AGST_Check (Str (QI (bi::sprintf (qstr::s_want_3f, what, want).bits ())), ok);
	// };
}

// vr_armedgrunt_shot_test.qc:457
void VR_AGS_ProjTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGS_ProjTestFrame);
	float w0, ternary, ternary_77503, k, w, won, ternary_77507, t0;
	int pl, g_, t1;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agpj_g;
	g_ = G->vr_agpj_g.ofs ();
	// pl.flags = pl.flags | FL_NOTARGET;
	t1 = QCPP_ADDRESS (pl, fld::flags, 716414);
	QCPP_STOREP (t1, QI ((float)((int)E (pl)->flags | (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agpj_step == 0)
	if (G->vr_agpj_step == 0.0f)
	{
		// if(vr_agpj_case == 0)
		if (G->vr_agpj_case == 0.0f)
		{
			// vr_agpj_keep_proj = cvar_hget(cvarh_vr_agrunt_shotdisarm_proj);
			G->vr_agpj_keep_proj = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_proj);
			// vr_agpj_keep_drop = cvar_hget(cvarh_vr_agrunt_fall_drop);
			G->vr_agpj_keep_drop = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop);
			// vr_agpj_keep_block = cvar_hget(cvarh_vr_agrunt_shotdisarm_block);
			G->vr_agpj_keep_block = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
			// vr_agpj_keep_parts = cvar_hget(cvarh_vr_agrunt_shotdisarm_parts);
			G->vr_agpj_keep_parts = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_parts);
			// cvar_set("vr_agrunt_shotdisarm_proj", "1");
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_proj, qstr::n1);
			// cvar_set("vr_agrunt_fall_drop", "0");
			bi::cvar_set (qstr::vr_agrunt_fall_drop, qstr::n0);
			// cvar_set("vr_agrunt_shotdisarm_block", "0"); // (each nail on into the body: its roll only)
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_block, qstr::n0);
			// cvar_set("vr_agrunt_shotdisarm_parts", "2");
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_parts, qstr::n2);
			// VR_Test_Nest("agshot", VR_TEST_LOUD);
			qc::VR_Test_Nest (qstr::agshot, G->TRUE_);
		}
		// if(vr_agpj_case >= 20)
		if (G->vr_agpj_case >= 20.0f)
		{
			// cvar_set("vr_agrunt_shotdisarm_proj", ftos(vr_agpj_keep_proj));
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_proj, Str (QI (bi::ftos (G->vr_agpj_keep_proj).bits ())));
			// cvar_set("vr_agrunt_fall_drop", ftos(vr_agpj_keep_drop));
			bi::cvar_set (qstr::vr_agrunt_fall_drop, Str (QI (bi::ftos (G->vr_agpj_keep_drop).bits ())));
			// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agpj_keep_block));
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_block, Str (QI (bi::ftos (G->vr_agpj_keep_block).bits ())));
			// cvar_set("vr_agrunt_shotdisarm_parts", ftos(vr_agpj_keep_parts));
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_parts, Str (QI (bi::ftos (G->vr_agpj_keep_parts).bits ())));
			// VR_Test_VerdictPart("projectiles done:");
			qc::VR_Test_VerdictPart (qstr::projectiles_done);
			// VR_Test_Unnest();
			qc::VR_Test_Unnest ();
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// vr_agpj_case = 0;
			G->vr_agpj_case = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// float w0 = vr_agpj_case - floor(vr_agpj_case / 4) * 4;
		t0 = qbi::floor (G->vr_agpj_case / 4.0f) * 4.0f;
		w0 = G->vr_agpj_case - t0;
		// vr_agpj_n = cvar_hget(cvarh_scratch1) > 0 ? cvar_hget(cvarh_scratch1) : (w0 == 0 ? 40 : 12);
		t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_scratch1);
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
	k = qbi::floor (G->vr_agpj_case / 4.0f);
	// float w = vr_agpj_case - k * 4;
	w = G->vr_agpj_case - (k * 4.0f);
	// if(vr_agpj_step == 1)
	if (G->vr_agpj_step == 1.0f)
	{
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agpj_g = VR_AGT_Spawn(WID_SHOTGUN, 520);
		G->vr_agpj_g = qc::VR_AGT_Spawn (4.0f, 520.0f);
		// vr_agpj_g.health = 5000;
		G->vr_agpj_g.set (&qfields::health, 5000.0f);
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
		if (!E (g_)->vr_ag_prop)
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
		qc::VR_AGPJ_Fire (Ent (g_), E (g_)->vr_ag_prop, k, w);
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
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health < 4000.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	if (t0 || QF (t1))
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
		qc::VR_AGPJ_Report ();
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
	float* const qg = qcvm->globals;
	qc::VR_AGST_Print (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGST_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGST_Check (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGST_Setup ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGST_Setup (F (OFS_PARM0));
}
void VR_AGST_Target ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGST_Target (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AGST_AimAt ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGST_AimAt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QSETV (OFS_RETURN, r);
}
void VR_AGST_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGST_Fire (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGST_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGST_Report ();
	QCPP_DONEG ();
}
void VR_AGS_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_TestFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGPJ_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPJ_KindName (F (OFS_PARM0)).id ();
}
void VR_AGPJ_WhereName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGPJ_WhereName (F (OFS_PARM0)).id ();
}
void VR_AGPJ_Expect ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPJ_Expect (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGPJ_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGPJ_Damage (F (OFS_PARM0));
}
void VR_AGPJ_AimAt ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGPJ_AimAt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AGPJ_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPJ_Fire (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGPJ_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGPJ_Report ();
	QCPP_DONEG ();
}
void VR_AGS_ProjTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGS_ProjTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
