// vr_armedgrunt_ammo_test.cpp -- the game code of QuakeC's vr_armedgrunt_ammo_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_armedgrunt_ammo_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGAM_Print = 21308;
constexpr int VR_AGAM_Check = 21309;
constexpr int VR_AGAM_Code = 21310;
constexpr int VR_AGAM_SpawnOk = 21311;
constexpr int VR_AGAM_Expected = 21312;
constexpr int VR_AGAM_Backpack = 21313;
constexpr int VR_AGAM_ClearBackpacks = 21314;
constexpr int VR_AGAM_Begin = 21315;
constexpr int VR_AGAM_Frame = 21316;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_centurion_plasma_gun {74042}; // "AD centurion plasma gun"
constexpr game::StrImm ad_crossbow {74045}; // "AD crossbow"
constexpr game::StrImm ad_defender_shotgun {74041}; // "AD defender shotgun"
constexpr game::StrImm ad_flamethrower {74043}; // "AD flamethrower"
constexpr game::StrImm ad_grenade_launcher {74040}; // "AD grenade launcher"
constexpr game::StrImm ad_plasma_gun {74048}; // "AD plasma gun"
constexpr game::StrImm ad_plasma_rifle {71106}; // "AD plasma rifle"
constexpr game::StrImm ad_poison_sprayer {74044}; // "AD poison sprayer"
constexpr game::StrImm ad_rocket_launcher {74039}; // "AD rocket launcher"
constexpr game::StrImm ad_shadow_axe {74046}; // "AD shadow axe"
constexpr game::StrImm ad_widowmaker {74047}; // "AD widowmaker"
constexpr game::StrImm agammo {74057}; // "agammo"
constexpr game::StrImm agammo_s_nl {74034}; // "agammo: %s\n"
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm backpack_g_g_g_g_g {74069}; // "backpack %g %g %g %g (+%g %g %g)"
constexpr game::StrImm burst_rifle {72226}; // "burst rifle"
constexpr game::StrImm case_end {74074}; // "case end"
constexpr game::StrImm case_g_s {74061}; // "case %g %s"
constexpr game::StrImm case_g_s_skipped_no_arcane {74060}; // "case %g %s: skipped (no Arcane Dimensions data)"
constexpr game::StrImm chainsaw {55232}; // "chainsaw"
constexpr game::StrImm crowbar {57739}; // "crowbar"
constexpr game::StrImm disarmed_burst_rifle {74052}; // "disarmed burst rifle"
constexpr game::StrImm disarmed_shotgun {74051}; // "disarmed shotgun"
constexpr game::StrImm done {72941}; // "done:"
constexpr game::StrImm dual_revolver_nail_pistol {74049}; // "dual revolver + nail pistol"
constexpr game::StrImm dual_shotgun_burst_rifle {74050}; // "dual shotgun + burst rifle"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_rifle {74036}; // "enforcer rifle"
constexpr game::StrImm expected_g_g_g_g_g {74073}; // "expected %g %g %g %g (+%g %g %g):"
constexpr game::StrImm expected_none_g_g_g_g {74072}; // "expected none (%g %g %g %g +%g %g %g not dropped):"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm flare_gun {74037}; // "flare gun"
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm g_shots_g_blows_g_reloads {74066}; // "%g shots, %g blows, %g reloads%s:"
constexpr game::StrImm grenade_launcher {72227}; // "grenade launcher"
constexpr game::StrImm laser_cannon {71100}; // "laser cannon"
constexpr game::StrImm left {74062}; // "; left: "
constexpr game::StrImm mjolnir {57741}; // "mjolnir"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm nail_pistol {72223}; // "nail pistol"
constexpr game::StrImm nailgun {58998}; // "nailgun"
constexpr game::StrImm no_backpack {74070}; // "no backpack"
constexpr game::StrImm no_weapon {74053}; // "no weapon"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm proximity_gun {72230}; // "proximity gun"
constexpr game::StrImm revolver {58166}; // "revolver"
constexpr game::StrImm rocket_launcher {72231}; // "rocket launcher"
constexpr game::StrImm s_clip_g_g_reserve_g {74054}; // "%s clip %g/%g, reserve %g (%.1f magazines)"
constexpr game::StrImm s_damage_g_hits_2f_a {74065}; // "%s damage: %g hits, %.2f a hit before the armed scale, %...."
constexpr game::StrImm s_killed_health_g_s_model {74067}; // "%s killed: health %g, %s, model %s"
constexpr game::StrImm s_knocked_out_of_its_hand {74064}; // "%s: knocked out of its hand, %g in reserve before, %g in ..."
constexpr game::StrImm s_loot_s {74071}; // "%s loot: %s, "
constexpr game::StrImm s_s {56300}; // "%s %s"
constexpr game::StrImm s_spawn_s {74063}; // "%s spawn: %s:"
constexpr game::StrImm s_still_alive_after_the_blow {74068}; // "%s still alive after the blow: health %g, takedamage %g, ..."
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm start_vr_agrunt_damage_scale_g {74059}; // "start: vr_agrunt_damage_scale %g, vr_agrunt_reserve %g, s..."
constexpr game::StrImm super_axe {74038}; // "super axe"
constexpr game::StrImm super_nailgun {72225}; // "super nailgun"
constexpr game::StrImm super_shotgun {58865}; // "super shotgun"
constexpr game::StrImm sword {59838}; // "sword"
constexpr game::StrImm the_test {54858}; // "the test"
constexpr game::StrImm thunderbolt {74035}; // "thunderbolt"
constexpr game::StrImm timed_out {61011}; // " (timed out)"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_debug_sound_log {74058}; // "vr_debug_sound_log"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_armedgrunt_ammo_test.qc:38
void VR_AGAM_Print (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Print);
	// void(string s) VR_AGAM_Print = { bprint(sprintf("agammo: %s\n", s)); };
	bi::bprint (bi::sprintf (qstr::agammo_s_nl, s));
}

// vr_armedgrunt_ammo_test.qc:41
void VR_AGAM_Check (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Check);
	int ternary;
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	qc::VR_AGAM_Print (Str (QI (bi::sprintf (qstr::s_s, what, ternary).bits ())));
	qc::VR_Test_Count (ok);
}

// vr_armedgrunt_ammo_test.qc:49
float VR_AGAM_Code (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Code);
	float ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507,
	    ternary_77508, ternary_77509, ternary_77510, ternary_77511;
	G->vr_agt_weapon2 = 0.0f;
	float ad = qc::VR_ADGun_Available ();
	if (i == 0.0f)
	{
		G->vr_agam_name = qstr::fists;
		return -1.0f;
	}
	if (i == 1.0f)
	{
		G->vr_agam_name = qstr::axe;
		return WID_AXE;
	}
	if (i == 2.0f)
	{
		G->vr_agam_name = qstr::sword;
		return WID_SWORD;
	}
	if (i == 3.0f)
	{
		G->vr_agam_name = qstr::crowbar;
		return WID_CROWBAR;
	}
	if (i == 4.0f)
	{
		G->vr_agam_name = qstr::chainsaw;
		return WID_CHAINSAW;
	}
	if (i == 5.0f)
	{
		G->vr_agam_name = qstr::mjolnir;
		return WID_MJOLNIR;
	}
	if (i == 6.0f)
	{
		G->vr_agam_name = qstr::shotgun;
		return WID_SHOTGUN;
	}
	if (i == 7.0f)
	{
		G->vr_agam_name = qstr::super_shotgun;
		return WID_SUPER_SHOTGUN;
	}
	if (i == 8.0f)
	{
		G->vr_agam_name = qstr::nailgun;
		return WID_NAILGUN;
	}
	if (i == 9.0f)
	{
		G->vr_agam_name = qstr::super_nailgun;
		return WID_SUPER_NAILGUN;
	}
	if (i == 10.0f)
	{
		G->vr_agam_name = qstr::grenade_launcher;
		return WID_GRENADE_LAUNCHER;
	}
	if (i == 11.0f)
	{
		G->vr_agam_name = qstr::rocket_launcher;
		return WID_ROCKET_LAUNCHER;
	}
	if (i == 12.0f)
	{
		G->vr_agam_name = qstr::thunderbolt;
		return WID_LIGHTNING;
	}
	if (i == 13.0f)
	{
		G->vr_agam_name = qstr::laser_cannon;
		return WID_LASER_CANNON;
	}
	if (i == 14.0f)
	{
		G->vr_agam_name = qstr::proximity_gun;
		return WID_PROXIMITY_GUN;
	}
	if (i == 15.0f)
	{
		G->vr_agam_name = qstr::burst_rifle;
		return WID_GRUNTGUN;
	}
	if (i == 16.0f)
	{
		G->vr_agam_name = qstr::enforcer_rifle;
		return WID_ENFRIFLE;
	}
	if (i == 17.0f)
	{
		G->vr_agam_name = qstr::nail_pistol;
		return WID_NAILPISTOL;
	}
	if (i == 18.0f)
	{
		G->vr_agam_name = qstr::flare_gun;
		return WID_FLAREGUN;
	}
	if (i == 19.0f)
	{
		G->vr_agam_name = qstr::revolver;
		return WID_REVOLVER;
	}
	// if(i == 20) { vr_agam_name = "super axe"; return WID_SUPERAXE; }
	if (i == 20.0f)
	{
		G->vr_agam_name = qstr::super_axe;
		return 18.0f;
	}
	// if(i == 21) { vr_agam_name = "AD rocket launcher"; return ad ? WID_ADROCKET : 0; }
	if (i == 21.0f)
	{
		G->vr_agam_name = qstr::ad_rocket_launcher;
		if (ad != 0.0f)
		{
			ternary = 20.0f;
			return ternary;
		}
		ternary = 0.0f;
		return ternary;
	}
	// if(i == 22) { vr_agam_name = "AD grenade launcher"; return ad ? WID_ADGRENADE : 0; }
	if (i == 22.0f)
	{
		G->vr_agam_name = qstr::ad_grenade_launcher;
		if (ad != 0.0f)
		{
			ternary_77502 = 21.0f;
			return ternary_77502;
		}
		ternary_77502 = 0.0f;
		return ternary_77502;
	}
	// if(i == 23) { vr_agam_name = "AD plasma rifle"; return ad ? WID_ADPLASMA : 0; }
	if (i == 23.0f)
	{
		G->vr_agam_name = qstr::ad_plasma_rifle;
		if (ad != 0.0f)
		{
			ternary_77503 = 22.0f;
			return ternary_77503;
		}
		ternary_77503 = 0.0f;
		return ternary_77503;
	}
	// if(i == 24) { vr_agam_name = "AD defender shotgun"; return ad ? WID_ADDEFENDER : 0; }
	if (i == 24.0f)
	{
		G->vr_agam_name = qstr::ad_defender_shotgun;
		if (ad != 0.0f)
		{
			ternary_77504 = 23.0f;
			return ternary_77504;
		}
		ternary_77504 = 0.0f;
		return ternary_77504;
	}
	// if(i == 25) { vr_agam_name = "AD centurion plasma gun"; return ad ? WID_ADCENTURION : 0; }
	if (i == 25.0f)
	{
		G->vr_agam_name = qstr::ad_centurion_plasma_gun;
		if (ad != 0.0f)
		{
			ternary_77505 = 25.0f;
			return ternary_77505;
		}
		ternary_77505 = 0.0f;
		return ternary_77505;
	}
	// if(i == 26) { vr_agam_name = "AD flamethrower"; return ad ? WID_ADPYRO : 0; }
	if (i == 26.0f)
	{
		G->vr_agam_name = qstr::ad_flamethrower;
		if (ad != 0.0f)
		{
			ternary_77506 = 26.0f;
			return ternary_77506;
		}
		ternary_77506 = 0.0f;
		return ternary_77506;
	}
	// if(i == 27) { vr_agam_name = "AD poison sprayer"; return ad ? WID_ADFUMIGATOR : 0; }
	if (i == 27.0f)
	{
		G->vr_agam_name = qstr::ad_poison_sprayer;
		if (ad != 0.0f)
		{
			ternary_77507 = 27.0f;
			return ternary_77507;
		}
		ternary_77507 = 0.0f;
		return ternary_77507;
	}
	// if(i == 28) { vr_agam_name = "AD crossbow"; return ad ? WID_ADCROSSBOW : 0; }
	if (i == 28.0f)
	{
		G->vr_agam_name = qstr::ad_crossbow;
		if (ad != 0.0f)
		{
			ternary_77508 = 28.0f;
			return ternary_77508;
		}
		ternary_77508 = 0.0f;
		return ternary_77508;
	}
	if (i == 29.0f)
	{
		G->vr_agam_name = qstr::ad_shadow_axe;
		if (ad != 0.0f)
		{
			ternary_77509 = qk::VR_AG_CODE_SHADOWAXE;
			return ternary_77509;
		}
		ternary_77509 = 0.0f;
		return ternary_77509;
	}
	if (i == 30.0f)
	{
		G->vr_agam_name = qstr::ad_widowmaker;
		if (ad != 0.0f)
		{
			ternary_77510 = qk::VR_AG_CODE_WIDOWMAKER;
			return ternary_77510;
		}
		ternary_77510 = 0.0f;
		return ternary_77510;
	}
	if (i == 31.0f)
	{
		G->vr_agam_name = qstr::ad_plasma_gun;
		if (ad != 0.0f)
		{
			ternary_77511 = qk::VR_AG_CODE_PLASMAGUN;
			return ternary_77511;
		}
		ternary_77511 = 0.0f;
		return ternary_77511;
	}
	if (i == 32.0f)
	{
		G->vr_agam_name = qstr::dual_revolver_nail_pistol;
		G->vr_agt_weapon2 = WID_NAILPISTOL;
		return WID_REVOLVER;
	}
	if (i == 33.0f)
	{
		G->vr_agam_name = qstr::dual_shotgun_burst_rifle;
		G->vr_agt_weapon2 = WID_GRUNTGUN;
		return WID_SHOTGUN;
	}
	if (i == 34.0f)
	{
		G->vr_agam_name = qstr::disarmed_shotgun;
		return WID_SHOTGUN;
	}
	if (i == 35.0f)
	{
		G->vr_agam_name = qstr::disarmed_burst_rifle;
		return WID_GRUNTGUN;
	}
	return 0.0f;
}

// vr_armedgrunt_ammo_test.qc:94
float VR_AGAM_SpawnOk (Ent p, float reserve)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_SpawnOk);
	if (!p)
	{
		G->vr_agam_line = qstr::no_weapon;
		return 1.0f;
	}
	float size = qc::VR_AG_ClipOf (game::self (), E (p)->weapon, E (p)->weaponinst);
	G->vr_agam_line = game::Str (
	    bi::sprintf (qstr::s_clip_g_g_reserve_g,
	                 E (p)->netname.bits (),
	                 E (E (p)->weaponinst)->wi_clip,
	                 size,
	                 reserve,
	                 size > 0.0f ? reserve / size : 0.0f)
	        .id ());
	if (size <= 0.0f)
	{
		return reserve == 0.0f;
	}
	// float full = p.weapon == WID_CHAINSAW ? p.weaponinst.wi_clip >= size - 1 : p.weaponinst.wi_clip == size;
	int ternary_77504 = E (p)->weapon == 14.0f ? QI (E (E (p)->weaponinst)->wi_clip >= (size - 1.0f))
	                                           : QI (E (E (p)->weaponinst)->wi_clip == size);
	float full = QF (ternary_77504);
	return full && (reserve >= (2.0f * size));
}

// vr_armedgrunt_ammo_test.qc:116
void VR_AGAM_Expected (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Expected);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		game::ref (G->vr_agam_e, k) = 0.0f;
		k = k + 1.0f;
	}
	float a1 = E (g_)->vr_ag_wid > 0.0f ? qc::WeaponIdToAmmoId (E (g_)->vr_ag_wid, E (g_)->vr_ag_wflags) : qk::AID_NONE;
	if (a1 != qk::AID_NONE)
	{
		F (OFS_RETURN) = game::at (G->vr_agam_e, a1);
		game::ref (G->vr_agam_e, a1) = F (OFS_RETURN) + E (g_)->vr_ag_reserve;
	}
	float t0 = E (g_)->vr_ag_prop2.bits ();
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_wid2 > 0.0f;
	}
	float a2 = t0 && t1 ? qc::WeaponIdToAmmoId (E (g_)->vr_ag_wid2, E (g_)->vr_ag_wflags2) : qk::AID_NONE;
	if (a2 != qk::AID_NONE)
	{
		F (OFS_RETURN) = game::at (G->vr_agam_e, a2);
		game::ref (G->vr_agam_e, a2) = F (OFS_RETURN) + E (g_)->vr_ag_reserve2;
	}
	// (its pockets)
	k = 1.0f;
	while (frame.turn () && (k < 8.0f))
	{
		t0 = game::at (G->vr_agam_e, k);
		t0 = t0 + qc::VR_AmmoUtil_GetAmmoCountByAmmoId (g_, k);
		game::ref (G->vr_agam_e, k) = t0;
		k = k + 1.0f;
	}
	float total = 0.0f;
	k = 1.0f;
	while (frame.turn () && (k < 8.0f))
	{
		total = total + game::at (G->vr_agam_e, k);
		k = k + 1.0f;
	}
	if (total <= 0.0f)
	{
		qc::VR_AM_Row (E (g_)->vr_ag_kind);
		game::ref (G->vr_agam_e, G->vr_am_loot_aid) = G->vr_am_loot_n;
	}
}

// vr_armedgrunt_ammo_test.qc:135
Ent VR_AGAM_Backpack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Backpack);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (QCPP_SEQ (E (e)->model, qstr::progs_backpack_mdl));
		if (t0)
		{
			t1 = E (e)->vr_wp_state != qk::VR_WP_WORN;
		}
		if (QF (t0) && t1)
		{
			return Ent (e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return G->world;
}

// vr_armedgrunt_ammo_test.qc:150
void VR_AGAM_ClearBackpacks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_ClearBackpacks);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int n = bi::nextent (Ent (e)).ofs ();
		int t0 = QI (QCPP_SEQ (E (e)->model, qstr::progs_backpack_mdl));
		if (t0)
		{
			t1 = E (e)->vr_wp_state != qk::VR_WP_WORN;
		}
		if (QF (t0) && t1)
		{
			bi::remove (Ent (e));
		}
		e = n;
	}
}

// vr_armedgrunt_ammo_test.qc:164
void VR_AGAM_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Begin);
	// (scratch2 n: from case n-1; scratch3 k: k cases, 1 that one alone)
	G->vr_agam_i = qbi::max_ (0.0f, qbi::rint (qbi::cvar_hget (G->cvarh_scratch2)) - 1.0f);
	G->vr_agam_last = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f
	                      ? qbi::min_ (qk::VR_AGAM_COUNT, G->vr_agam_i + qbi::rint (qbi::cvar_hget (G->cvarh_scratch3)))
	                      : qk::VR_AGAM_COUNT;
	G->vr_agam_step = 0.0f;
	G->vr_agam_nested = 0.0f;
	G->vr_agam_org_set = 0.0f;
}

// vr_armedgrunt_ammo_test.qc:173
void VR_AGAM_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAM_Frame);
	float t1 = F (77532); // (read before written on a path: the VM's slot)
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float ternary_77513;
	int ternary_77529, t0;
	int g_ = G->vr_agam_g.ofs ();
	int pl = G->vr_agt_player.ofs ();
	// (its damage as dealt: no armour's share)
	Ent (pl).set (&qfields::armorvalue, 0.0f);
	Ent (pl).set (&qfields::armortype, 0.0f);
	if (G->vr_agam_org_set != 0.0f)
	{
		bi::setorigin (Ent (pl), G->vr_agam_org);
		Ent (pl).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else
	{
		G->vr_agam_org = E (pl)->origin;
		G->vr_agam_org_set = 1.0f;
	}
	if (G->vr_agam_step == 0.0f)
	{
		if (!QI (G->vr_agam_nested))
		{
			qc::VR_Test_Nest (qstr::agammo, qk::VR_TEST_LOUD);
			G->vr_agam_nested = 1.0f;
		}
		if ((G->vr_test_pass + G->vr_test_fail) == 0.0f)
		{
			bi::cvar_set (qstr::vr_debug_sound_log, qstr::n2);
			int bt = bi::find (G->world, fld::classname, qstr::func_button).ofs ();
			while (frame.turn () && bt)
			{
				Ent (bt).set (&qfields::takedamage, qk::DAMAGE_NO);
				bt = bi::find (Ent (bt), fld::classname, qstr::func_button).ofs ();
			}
			t0 = QI (qbi::cvar_hget (G->cvarh_vr_agrunt_damage_scale));
			t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_reserve);
			F (OFS_RETURN) = qc::VR_ADGun_Available ();
			qc::VR_AGAM_Print (
			    Str (QI (bi::sprintf (qstr::start_vr_agrunt_damage_scale_g, t0, t1, G->skill, F (OFS_RETURN)).bits ())));
		}
		if (G->vr_agam_i >= G->vr_agam_last)
		{
			bi::cvar_set (qstr::vr_debug_sound_log, qstr::n0);
			qc::VR_Test_VerdictPart (qstr::done);
			float agamPass = G->vr_test_pass;
			float agamFail = G->vr_test_fail;
			qc::VR_Test_Unnest ();
			// (agtest's "test N over" counts these)
			G->vr_test_pass = agamPass;
			G->vr_test_fail = agamFail;
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			return;
		}
		float code = qc::VR_AGAM_Code (G->vr_agam_i);
		if (code == 0.0f)
		{
			qc::VR_AGAM_Print (
			    Str (QI (bi::sprintf (qstr::case_g_s_skipped_no_arcane, G->vr_agam_i, G->vr_agam_name).bits ())));
			G->vr_agam_i = G->vr_agam_i + 1.0f;
			return;
		}
		qc::VR_AGT_ClearWeapons ();
		qc::VR_AGAM_ClearBackpacks ();
		// (the last case's gibbed body's limbs knocked the next one's gun out of its hand)
		qc::VR_AGT_ClearGibs ();
		// (a grenade the last case's enemy had fired went off beside this one's and killed it before its first shot)
		qc::VR_AGT_ClearShots ();
		float c = qc::VR_AGT_Class (code);
		float dist = (c == VR_AG_CLASS_MELEE) || (c == VR_AG_CLASS_FISTS)
		                 ? 70.0f
		                 : (c == VR_AG_CLASS_EXPLOSIVE ? 360.0f : 240.0f);
		g_ = qc::VR_AGT_Spawn (code, dist).ofs ();
		G->vr_agt_weapon2 = 0.0f;
		G->vr_agam_g = Ent (g_);
		qc::VR_AGAM_Print (Str (QI (bi::sprintf (qstr::case_g_s, G->vr_agam_i, G->vr_agam_name).bits ())));
		float ok = qc::VR_AGAM_SpawnOk (E (g_)->vr_ag_prop, E (g_)->vr_ag_reserve);
		int line = G->vr_agam_line.id ();
		if (E (g_)->vr_ag_prop2)
		{
			ok = qc::VR_AGAM_SpawnOk (E (g_)->vr_ag_prop2, E (g_)->vr_ag_reserve2) && ok;
			// (strcat takes two: a third was dropped)
			bi::strcat (qstr::left, G->vr_agam_line);
			line = bi::strcat (Str (line), Str (QI (F (OFS_RETURN)))).id ();
		}
		qc::VR_AGAM_Check (Str (QI (bi::sprintf (qstr::s_spawn_s, G->vr_agam_name, line).bits ())), ok);
		G->vr_agam_disarmed = 0.0f;
		G->vr_agam_disarm_aid = qk::AID_NONE;
		t0 = QI ((G->vr_agam_i == 34.0f) || (G->vr_agam_i == 35.0f));
		if (t0)
		{
			G->vr_agam_disarmed = E (g_)->vr_ag_reserve;
			G->vr_agam_disarm_aid = qc::WeaponIdToAmmoId (E (g_)->vr_ag_wid, E (g_)->vr_ag_wflags);
			float dwid = E (g_)->vr_ag_wid;
			qc::VR_AG_Disarm (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), 150.0f, qstr::the_test);
			if (G->vr_agam_disarm_aid != qk::AID_NONE)
			{
				t0 = QI (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (g_), G->vr_agam_disarm_aid));
				ternary_77513 = QF (t0);
			}
			else
			{
				ternary_77513 = E (g_)->vr_ag_pocket_wid == dwid ? E (g_)->vr_ag_pocket_n : 0.0f;
			}
			float kept = ternary_77513;
			bi::sprintf (qstr::s_knocked_out_of_its_hand, G->vr_agam_name, G->vr_agam_disarmed, kept);
			t0 = QI (kept == G->vr_agam_disarmed);
			qc::VR_AGAM_Check (Str (QI (F (OFS_RETURN))), QF (t0));
		}
		G->vr_agam_reload = 0.0f;
		int p = E (g_)->vr_ag_prop.ofs ();
		// if(p && VR_AG_Class(p.weapon) != VR_AG_CLASS_MELEE && VR_AG_ClipOf(p.weapon, p.weaponinst) > 1 && g.vr_ag_reserve > 0)
		if (p)
		{
			t0 = QI (qc::VR_AG_Class (E (p)->weapon) != 1.0f);
		}
		if (QF (p) && QF (t0) && (qc::VR_AG_ClipOf (game::self (), E (p)->weapon, E (p)->weaponinst) > 1.0f) &&
		    (E (g_)->vr_ag_reserve > 0.0f))
		{
			E (p)->weaponinst.set (&qfields::wi_clip, 1.0f);
			G->vr_agam_reload = 1.0f;
		}
		G->vr_agam_step = 1.0f;
		// (as test 1's: it lands and stands first)
		G->vr_agam_until = G->time + 0.600000024f;
		return;
	}
	if (G->vr_agam_step == 1.0f)
	{
		if (G->time < G->vr_agam_until)
		{
			return;
		}
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agam_hits0 = G->vr_agr_pl_hits;
		G->vr_agam_raw0 = G->vr_agr_pl_raw;
		G->vr_agam_dmg0 = G->vr_agr_pl_dmg;
		G->vr_agam_step = 2.0f;
		// (a safety net: the case ends on its hits and its reload)
		G->vr_agam_until = G->time + 15.0f;
		return;
	}
	t0 = QI (G->vr_agam_step == 2.0f);
	if (t0)
	{
		float hits = G->vr_agr_pl_hits - G->vr_agam_hits0;
		t0 = QI (hits >= 3.0f);
		if (!t0)
		{
			t1 = G->vr_agam_i == 14.0f;
			if (QI (t1))
			{
				t2 = E (g_)->vr_ag_total_shots >= 1.0f;
			}
			t1 = t1 && t2;
		}
		t0 = QI (QF (t0) || t1);
		if (t0)
		{
			t1 = !G->vr_agam_reload;
			if (!QI (t1))
			{
				t2 = E (g_)->vr_ag_reloads >= 1.0f;
			}
			t1 = t1 || t2;
		}
		float done = QF (t0) && t1;
		if ((!done) && (G->time < G->vr_agam_until) && (E (g_)->health > 0.0f))
		{
			return;
		}
		float raw = G->vr_agr_pl_raw - G->vr_agam_raw0;
		float dmg = G->vr_agr_pl_dmg - G->vr_agam_dmg0;
		bi::sprintf (qstr::s_damage_g_hits_2f_a,
		             G->vr_agam_name,
		             hits,
		             hits > 0.0f ? raw / hits : 0.0f,
		             hits > 0.0f ? dmg / hits : 0.0f);
		t1 = F (OFS_RETURN);
		bi::sprintf (qstr::g_shots_g_blows_g_reloads,
		             E (g_)->vr_ag_total_shots,
		             E (g_)->vr_ag_strikes,
		             E (g_)->vr_ag_reloads,
		             done != 0.0f ? qstr::empty.id () : qstr::timed_out.id ());
		bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN))));
		// (the proximity gun: test 1's
		t0 = QI (G->vr_agam_i == 14.0f);
		t1 = F (OFS_RETURN);
		if (!t0)
		{
			t2 = hits > 0.0f && (!G->vr_agam_reload || E (g_)->vr_ag_reloads >= 1.0f);
		}
		qc::VR_AGAM_Check (Str (QI (t1)), float (QF (t0) || t2));
		qc::VR_AGAM_Expected (Ent (g_));
		// (the next one is its)
		qc::VR_AGAM_ClearBackpacks ();
		qc::T_Damage (Ent (g_), Ent (pl), Ent (pl), 5000.0f);
		qc::VR_AGAM_Print (Str (
		    QI (bi::sprintf (qstr::s_killed_health_g_s_model,
		                     G->vr_agam_name,
		                     E (g_)->health,
		                     E (g_)->classname.bits (),
		                     E (g_)->model.bits ())
		            .bits ())));
		G->vr_agam_step = 3.0f;
		G->vr_agam_until = G->time;
		return;
	}
	if (g_)
	{
		t0 = QI (E (g_)->health > 0.0f);
	}
	if (QF (g_) && QF (t0) && QCPP_SEQ (E (g_)->classname, qstr::monster_army) && (G->time < (G->vr_agam_until + 3.0f)))
	{
		qc::VR_AGAM_Print (Str (QI (
		    bi::sprintf (qstr::s_still_alive_after_the_blow,
		                 G->vr_agam_name,
		                 E (g_)->health,
		                 E (g_)->takedamage,
		                 E (g_)->vr_knockdown,
		                 E (g_)->vr_ar_type,
		                 E (g_)->vr_ar_mask,
		                 G->vr_ar_last_save)
		        .bits ())));
		qc::T_Damage (Ent (g_), Ent (pl), Ent (pl), 5000.0f);
		return;
	}
	int b = qc::VR_AGAM_Backpack ().ofs ();
	if (QCPP_ENOT (b) && (G->time < (G->vr_agam_until + 3.0f)))
	{
		// (a safety net: it drops one within a few frames)
		return;
	}
	float same = b != G->world.ofs ();
	float k = 1.0f;
	while (frame.turn () && (k < 8.0f))
	{
		t0 = QI (same != 0.0f);
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (b), k);
			t0 = QI (F (OFS_RETURN));
			t0 = QI (QF (t0) == game::at (G->vr_agam_e, k));
		}
		same = same && QF (t0);
		k = k + 1.0f;
	}
	// (melee-only, its fists: no pack, no loot: vr_wornpack.qc)
	float none = qc::VR_WP_Packless (Ent (g_));
	int ternary_77527 = none != 0.0f ? QI (QCPP_ENOT (b)) : QI (same);
	same = QF (ternary_77527);
	if (b)
	{
		t0 = QI (bi::sprintf (qstr::backpack_g_g_g_g_g,
		                      E (b)->ammo_shells,
		                      E (b)->ammo_nails,
		                      E (b)->ammo_rockets,
		                      E (b)->ammo_cells,
		                      E (b)->ammo_lava_nails,
		                      E (b)->ammo_multi_rockets,
		                      E (b)->ammo_plasma)
		             .bits ());
		ternary_77529 = t0;
	}
	else
	{
		ternary_77529 = qstr::no_backpack.id ();
	}
	int got = ternary_77529;
	// VR_AGAM_Check(strcat(sprintf("%s loot: %s, ", vr_agam_name, got), sprintf(none ? "expected none (%g %g %g %g +%g %g %g not dropped):" : "expected %g %g %g %g (+
	bi::sprintf (qstr::s_loot_s, G->vr_agam_name, got);
	t1 = F (OFS_RETURN);
	bi::sprintf (Str (none != 0.0f ? qstr::expected_none_g_g_g_g.id () : qstr::expected_g_g_g_g_g.id ()),
	             G->vr_agam_e[1],
	             G->vr_agam_e[2],
	             G->vr_agam_e[3],
	             G->vr_agam_e[4],
	             G->vr_agam_e[5],
	             G->vr_agam_e[6],
	             G->vr_agam_e[7]);
	qc::VR_AGAM_Check (Str (QI (bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))).bits ())), same);
	qc::VR_AGAM_Print (qstr::case_end);
	G->vr_agam_i = G->vr_agam_i + 1.0f;
	G->vr_agam_step = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
