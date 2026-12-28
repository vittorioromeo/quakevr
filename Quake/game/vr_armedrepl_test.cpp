// vr_armedrepl_test.cpp -- the game code of QuakeC's vr_armedrepl_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedrepl_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRT_CvarName = 21317;
constexpr int VR_AGRT_Save = 21318;
constexpr int VR_AGRT_Restore = 21319;
constexpr int VR_AGRT_Set = 21320;
constexpr int VR_AGRT_Roll = 21321;
constexpr int VR_AGRT_Share = 21322;
constexpr int VR_AGRT_Own = 21323;
constexpr int VR_AGRT_Make = 21324;
constexpr int VR_AGRT_Ahead = 21325;
constexpr int VR_AGRT_Remove = 21326;
constexpr int VR_AGRT_Stats = 21327;
constexpr int VR_AGRT_Clear = 21328;
constexpr int VR_AGRT_Shots = 21329;
constexpr int VR_AGRT_CountDrops = 21330;
constexpr int VR_AGRT_Balance = 21331;
constexpr int VR_AGRT_StepCheck = 21332;
constexpr int VR_AGRT_OnAxe = 21333;
constexpr int VR_AGRT_GunAxe = 21334;
constexpr int VR_AGRT_Census = 21335;
constexpr int VR_AGRT_Frame = 21336;
constexpr int VR_AGRT_Begin = 21337;
constexpr int vr_ag_takestep = 20029;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm balance_s_damage_a_second_within {74117}; // "balance %s: damage a second within 25%%"
constexpr game::StrImm balance_s_damage_a_shot_accuracy {74119}; // "balance %s: damage a shot (accuracy) within 20%%"
constexpr game::StrImm balance_s_replaced_g_shots_2f {74114}; // "balance %s replaced: %g shots (%.2f/s), %g damage events,..."
constexpr game::StrImm balance_s_shots_a_second_within {74118}; // "balance %s: shots a second within 25%%"
constexpr game::StrImm balance_s_vanilla_g_shots_2f {74113}; // "balance %s vanilla: %g shots (%.2f/s), %g damage events, ..."
constexpr game::StrImm carried {74126}; // "carried"
constexpr game::StrImm common_0_3_easy_x0_5 {74081}; // "common 0.3, easy (x0.5)"
constexpr game::StrImm common_0_3_hard_x1_5 {74082}; // "common 0.3, hard (x1.5), enforcer"
constexpr game::StrImm common_0_3_nightmare_x2 {74085}; // "common 0.3, nightmare (x2)"
constexpr game::StrImm common_0_3_normal {74080}; // "common 0.3, normal"
constexpr game::StrImm common_1_uncommon_1_capped_common {74094}; // "common 1 + uncommon 1 (capped): common"
constexpr game::StrImm common_1_uncommon_1_capped_its {74093}; // "common 1 + uncommon 1 (capped): its own gun"
constexpr game::StrImm determinism_the_same_seeds_twice_g {74105}; // "determinism: the same seeds twice: %g, %g"
constexpr game::StrImm drops_s_a_gun_from_each {74120}; // "drops %s: a gun from each, the same backpacks"
constexpr game::StrImm drops_s_no_extra_weapon_from {74121}; // "drops %s: no extra weapon from a replaced one, the vanill..."
constexpr game::StrImm drops_s_replaced_g_kills_guns {74116}; // "drops %s replaced (%g kills): guns %g, backpacks %g (ammo..."
constexpr game::StrImm drops_s_vanilla_g_kills_guns {74115}; // "drops %s vanilla (%g kills): guns %g, backpacks %g (ammo ..."
constexpr game::StrImm dual_0_5_common_guns {74095}; // "dual 0.5 (common guns)"
constexpr game::StrImm elsewhere {60456}; // "elsewhere"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm gun_and_a_melee_weapon_1 {74098}; // "gun and a melee weapon 1, grunt"
constexpr game::StrImm gun_and_a_melee_weapon_axe {74099}; // "gun and a melee weapon, axe 1 dagger 1: daggers"
constexpr game::StrImm gun_and_a_melee_weapon_axe_2 {74100}; // "gun and a melee weapon, axe 3 dagger 1, enforcer: daggers"
constexpr game::StrImm gun_and_a_melee_weapon_axe_3 {74103}; // "gun and a melee weapon, axe 0: daggers"
constexpr game::StrImm gun_and_a_melee_weapon_dagger {74102}; // "gun and a melee weapon, dagger 0: daggers"
constexpr game::StrImm gun_and_axe_0_4_enforcer {74096}; // "gun and axe 0.4, enforcer"
constexpr game::StrImm gun_and_axe_a_gun_lying {74130}; // "gun and axe: a gun lying near, taken up (%g pickups, %s a..."
constexpr game::StrImm gun_and_axe_at_range_the {74124}; // "gun and axe: at range, the gun fires (%g shots, the axe %s)"
constexpr game::StrImm gun_and_axe_backed_off_the {74128}; // "gun and axe: backed off, the gun again (%g shots, %g swit..."
constexpr game::StrImm gun_and_axe_held_in_their {74123}; // "gun and axe: held in their hands: the gun %.1f right of t..."
constexpr game::StrImm gun_and_axe_its_gun_spent {74129}; // "gun and axe: its gun spent, none near: the axe (%s, %g away)"
constexpr game::StrImm gun_and_axe_spawned_with_s {74122}; // "gun and axe: spawned with %s and %s"
constexpr game::StrImm gun_and_axe_up_close_the {74127}; // "gun and axe: up close, the axe swung (%g blows, %g switches)"
constexpr game::StrImm gun_and_dagger_at_range_the {74132}; // "gun and dagger: at range, the gun fires (%g shots, the da..."
constexpr game::StrImm gun_and_dagger_backed_off_the {74134}; // "gun and dagger: backed off, the gun again (%g shots, %g s..."
constexpr game::StrImm gun_and_dagger_spawned_with_s {74131}; // "gun and dagger: spawned with %s and %s"
constexpr game::StrImm gun_and_dagger_up_close_the {74133}; // "gun and dagger: up close, the dagger drawn and it hits (%..."
constexpr game::StrImm in_its_left_hand {74135}; // "in its left hand"
constexpr game::StrImm in_use {74125}; // "in use"
constexpr game::StrImm map_s_grunts_and_enforcers_g {74137}; // "map %s: grunts and enforcers %g, replaced %g: own gun %g,..."
constexpr game::StrImm map_s_killed_g_of_g {74139}; // "map %s: killed %g of %g"
constexpr game::StrImm map_s_loadouts_hash_g_map {74138}; // "map %s: loadouts hash %g (map seed %g)"
constexpr game::StrImm map_s_monsters_g_live_g {74136}; // "map %s: monsters %g, live %g (waiting %g), killed %g"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm n7 {58852}; // "7"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm off_enforcer_its_own_gun {74079}; // "off, enforcer: its own gun"
constexpr game::StrImm off_grunt_its_own_gun {74078}; // "off, grunt: its own gun"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm rare_0_5_any_map {74092}; // "rare 0.5, any map"
constexpr game::StrImm rare_0_5_on_s_map {74091}; // "rare 0.5 on %s (map index %g, from 4)"
constexpr game::StrImm spawns_16_with_a_gun_and {74104}; // "spawns: 16 with a gun and a melee weapon: %g axes, %g dag..."
constexpr game::StrImm spawns_g_of_12_armed_replacements {74107}; // "spawns: %g of 12 armed replacements, %g with their own gun"
constexpr game::StrImm spawns_off_a_grunt_as_it {74109}; // "spawns: off, a grunt as it was"
constexpr game::StrImm spawns_the_same_spots_twice_the {74108}; // "spawns: the same spots twice, the same loadouts (%g, %g)"
constexpr game::StrImm spawns_vr_test_spawn_0_with {74110}; // "spawns: vr_test_spawn 0 with replacements on, a plain gru..."
constexpr game::StrImm stats_s_g_of_g_3f {74077}; // "stats %s: %g of %g (%.3f, want %.2f..%.2f)"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm uncommon_0_5_none_owned {74087}; // "uncommon 0.5, none owned"
constexpr game::StrImm uncommon_0_5_none_owned_no {74088}; // "uncommon 0.5, none owned: no super shotgun"
constexpr game::StrImm uncommon_0_5_the_super_shotgun {74089}; // "uncommon 0.5, the super shotgun owned"
constexpr game::StrImm uncommon_0_5_the_super_shotgun_2 {74090}; // "uncommon 0.5, the super shotgun owned: all super shotguns"
constexpr game::StrImm vr_agrunt_range {51362}; // "vr_agrunt_range"
constexpr game::StrImm vr_agrunt_repl {51372}; // "vr_agrunt_repl"
constexpr game::StrImm vr_agrunt_repl_common {51374}; // "vr_agrunt_repl_common"
constexpr game::StrImm vr_agrunt_repl_dual {51377}; // "vr_agrunt_repl_dual"
constexpr game::StrImm vr_agrunt_repl_gunaxe {51378}; // "vr_agrunt_repl_gunaxe"
constexpr game::StrImm vr_agrunt_repl_id {51379}; // "vr_agrunt_repl_id"
constexpr game::StrImm vr_agrunt_repl_rare {51381}; // "vr_agrunt_repl_rare"
constexpr game::StrImm vr_agrunt_repl_rare_map {51382}; // "vr_agrunt_repl_rare_map"
constexpr game::StrImm vr_agrunt_repl_seed {51383}; // "vr_agrunt_repl_seed"
constexpr game::StrImm vr_agrunt_repl_seed_7_shuffles {74106}; // "vr_agrunt_repl_seed 7 shuffles them: %g"
constexpr game::StrImm vr_agrunt_repl_uncommon {51388}; // "vr_agrunt_repl_uncommon"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_w_axe {51497}; // "vr_agrunt_w_axe"
constexpr game::StrImm vr_agrunt_w_dagger {51500}; // "vr_agrunt_w_dagger"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::SelfScope;
using game::Str;
} // namespace

namespace qc
{


// vr_armedrepl_test.qc:28
Str VR_AGRT_CvarName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_CvarName);
	if (i == 0.0f)
	{
		return qstr::vr_agrunt_repl;
	}
	if (i == 1.0f)
	{
		return qstr::vr_agrunt_repl_common;
	}
	if (i == 2.0f)
	{
		return qstr::vr_agrunt_repl_uncommon;
	}
	if (i == 3.0f)
	{
		return qstr::vr_agrunt_repl_rare;
	}
	if (i == 4.0f)
	{
		return qstr::vr_agrunt_repl_rare_map;
	}
	if (i == 5.0f)
	{
		return qstr::vr_agrunt_repl_dual;
	}
	if (i == 6.0f)
	{
		return qstr::vr_agrunt_repl_gunaxe;
	}
	if (i == 7.0f)
	{
		return qstr::vr_agrunt_repl_seed;
	}
	if (i == 8.0f)
	{
		return qstr::vr_agrunt_repl_id;
	}
	if (i == 9.0f)
	{
		return qstr::vr_agrunt_w_axe;
	}
	if (i == 10.0f)
	{
		return qstr::vr_agrunt_w_dagger;
	}
	return qstr::empty;
}

// vr_armedrepl_test.qc:45
void VR_AGRT_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Save);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AGRT_NCVARS))
	{
		game::ref (G->vr_agrt_keep, i) = bi::cvar (Str (QI (qc::VR_AGRT_CvarName (i).bits ())));
		i = i + 1.0f;
	}
	G->vr_agrt_skill = G->skill;
}

// vr_armedrepl_test.qc:55
void VR_AGRT_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Restore);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AGRT_NCVARS))
	{
		int t90 = qc::VR_AGRT_CvarName (i).id ();
		float t0 = QF (t90);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos (game::at (G->vr_agrt_keep, i)).bits ())));
		i = i + 1.0f;
	}
	G->skill = G->vr_agrt_skill;
}

// vr_armedrepl_test.qc:66
void VR_AGRT_Set (float common, float uncommon, float rare, float dual, float gunaxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Set);
	bi::cvar_set (qstr::vr_agrunt_repl, qstr::n1);
	bi::cvar_set (qstr::vr_agrunt_repl_id, qstr::n1);
	bi::cvar_set (qstr::vr_agrunt_repl_common, Str (QI (bi::ftos (common).bits ())));
	bi::cvar_set (qstr::vr_agrunt_repl_uncommon, Str (QI (bi::ftos (uncommon).bits ())));
	bi::cvar_set (qstr::vr_agrunt_repl_rare, Str (QI (bi::ftos (rare).bits ())));
	bi::cvar_set (qstr::vr_agrunt_repl_dual, Str (QI (bi::ftos (dual).bits ())));
	bi::cvar_set (qstr::vr_agrunt_repl_gunaxe, Str (QI (bi::ftos (gunaxe).bits ())));
	bi::cvar_set (qstr::vr_agrunt_repl_rare_map, qstr::n4);
	bi::cvar_set (qstr::vr_agrunt_repl_seed, qstr::n0);
}

// vr_armedrepl_test.qc:92
void VR_AGRT_Roll (float kind, float n, float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Roll);
	glm::vec3 s;
	G->vr_agrt_n = n;
	G->vr_agrt_native = 0.0f;
	G->vr_agrt_t1 = 0.0f;
	G->vr_agrt_t2 = 0.0f;
	G->vr_agrt_t3 = 0.0f;
	G->vr_agrt_dual = 0.0f;
	G->vr_agrt_gunaxe = 0.0f;
	G->vr_agrt_gundagger = 0.0f;
	G->vr_agrt_ssg = 0.0f;
	G->vr_agrt_hash = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		s.x = qc::VR_AGR_Mod (((base + i) * 37.0f) + 11.0f, 30011.0f);
		s.y = qc::VR_AGR_Mod (((base + i) * 101.0f) + 5.0f, 30011.0f);
		s.z = kind + 1.0f;
		qc::VR_AGR_Pick (kind, s);
		if (G->vr_agr_tier == 0.0f)
		{
			G->vr_agrt_native = G->vr_agrt_native + 1.0f;
		}
		if (G->vr_agr_tier == 1.0f)
		{
			G->vr_agrt_t1 = G->vr_agrt_t1 + 1.0f;
		}
		if (G->vr_agr_tier == 2.0f)
		{
			G->vr_agrt_t2 = G->vr_agrt_t2 + 1.0f;
		}
		if (G->vr_agr_tier == 3.0f)
		{
			G->vr_agrt_t3 = G->vr_agrt_t3 + 1.0f;
		}
		if ((G->vr_agr_code2 > 0.0f) && (!G->vr_agr_gunaxe))
		{
			G->vr_agrt_dual = G->vr_agrt_dual + 1.0f;
		}
		if (G->vr_agr_gunaxe != 0.0f)
		{
			G->vr_agrt_gunaxe = G->vr_agrt_gunaxe + 1.0f;
		}
		if (G->vr_agr_gunaxe && (G->vr_agr_code2 == qk::VR_AG_CODE_DAGGER))
		{
			G->vr_agrt_gundagger = G->vr_agrt_gundagger + 1.0f;
		}
		if ((G->vr_agr_code == WID_SUPER_SHOTGUN) || (G->vr_agr_code2 == WID_SUPER_SHOTGUN))
		{
			G->vr_agrt_ssg = G->vr_agrt_ssg + 1.0f;
		}
		G->vr_agrt_hash = qc::VR_AGR_Mod ((((G->vr_agrt_hash * 7.0f) + (G->vr_agr_code * 3.0f)) + G->vr_agr_code2) +
		                                      G->vr_agr_gunaxe,
		                                  30011.0f);
		i = i + 1.0f;
	}
}

// vr_armedrepl_test.qc:125
void VR_AGRT_Share (Str what, float count, float lo, float hi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Share);
	float f = count / qbi::max_ (1.0f, G->vr_agrt_n);
	bi::sprintf (qstr::stats_s_g_of_g_3f, what, count, G->vr_agrt_n, f, lo, hi);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((f >= lo) && (f <= hi)));
}

// vr_armedrepl_test.qc:131
void VR_AGRT_Own (float wid, float has)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Own);
	if (has != 0.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_agt_player, wid);
		return;
	}
	qc::VR_WeaponUtil_EntDelWeapon (G->vr_agt_player, wid);
}

// vr_armedrepl_test.qc:144
Ent VR_AGRT_Make (float kind, glm::vec3 at, float repl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Make);
	int ternary, ternary_77506;
	if (repl != 0.0f)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::vr_agrunt_repl, Str (ternary));
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	if (kind == qk::VR_AM_ENFORCER)
	{
		ternary_77506 = qstr::monster_enforcer.id ();
	}
	else
	{
		ternary_77506 = qstr::monster_army.id ();
	}
	game::self ().set (&qfields::classname, game::Str (ternary_77506));
	bi::setorigin (G->self, at);
	bi::vectoyaw (E (G->vr_agt_player)->origin - at);
	QSETF (G->self, fld::angles_y, 748771, F (OFS_RETURN));
	if (kind == qk::VR_AM_ENFORCER)
	{
		qc::monster_enforcer ();
	}
	else
	{
		qc::monster_army ();
	}
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	return Ent (g_);
}

// vr_armedrepl_test.qc:159
glm::vec3 VR_AGRT_Ahead (float fw, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Ahead);
	bi::makevectors (E (G->vr_agt_player)->angles);
	glm::vec3 f = G->v_forward;
	f.z = 0.0f;
	f = qbi::normalize (f);
	glm::vec3 l = glm::vec3 (0.0f, 0.0f, 0.0f);
	l.x = 0.0f - f.y;
	l.y = f.x;
	return (G->vr_agrt_home + (f * fw)) + (l * side);
}

// vr_armedrepl_test.qc:171
void VR_AGRT_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Remove);
	if (E (g_)->vr_ag != 0.0f)
	{
		qc::VR_AGT_Remove (g_);
		return;
	}
	bi::remove (g_);
}

// An armed grunt's reach for a weapon on the floor cut short (its think no longer the take's, as in pain): that weapon stays
// there and it keeps the one it held, whichever hand each is for (a gun and an axe, `melee`; two guns), and whether or not a
// blow on the weapons `swapped` the two in between.
static void VR_AGRT_ReachCut (bool melee, bool swapped, const char* what)
{
	QCPP_VM ();
	qc::VR_AGRT_Set (melee ? 0.0f : 1.0f, 0.0f, 0.0f, melee ? 0.0f : 1.0f, melee ? 1.0f : 0.0f);
	bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
	const Ent g_ = qc::VR_AGRT_Make (0.0f, qc::VR_AGRT_Ahead (200.0f, 0.0f), 1.0f);
	const Ent lying = qc::VR_AG_DropHeld (g_, glm::vec3 (0.0f)); // (its gun: the other one is its first now)
	const Ent gun = lying ? E (lying)->weaponinst : G->world;
	const Ent held = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->weaponinst : G->world;
	bool reached = false, kept = false;
	if (gun && held)
	{
		const SelfScope selfScope (g_);
		const auto think = E (g_)->think;
		g_.set (&qfields::think, game::Fn (fnum::vr_ag_takestep));
		g_.set (&qfields::vr_ag_seek, lying);
		qc::VR_AG_TakeBegin ();
		const Ent second = E (g_)->vr_ag_prop2;
		reached = second && E (second)->weaponinst == gun;
		if (swapped)
		{
			qc::VR_AG_Swap (g_);
		}
		g_.set (&qfields::think, think);
		qc::VR_AG_PlaceProp (g_, E (g_)->vr_ag_prop);
		const Ent left = E (g_)->vr_ag_prop;
		kept = left && !E (g_)->vr_ag_prop2 && E (left)->weaponinst == held;
	}
	qc::VR_AGT_Check (game::Str (PR_SetEngineString (what)), reached && kept ? 1.0f : 0.0f);
	for (Ent e = bi::nextent (G->world); e;)
	{
		const Ent next = bi::nextent (e);
		if (gun && E (e)->weaponinst == gun && QCPP_SEQ (E (e)->classname, qstr::thrown_weapon))
		{
			bi::remove (e);
		}
		e = next;
	}
	qc::VR_AGRT_Remove (g_);
}

// vr_armedrepl_test.qc:185
void VR_AGRT_Stats ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Stats);
	float t0, t1;
	// (each case a frame of its own: QuakeC's instruction budget)
	float n = 500.0f;
	float st = G->vr_agrt_step;
	G->vr_agrt_step = st + 1.0f;
	G->skill = 1.0f;
	if (st == 0.0f)
	{
		qc::VR_AGRT_Save ();
		G->vr_agrt_home = E (G->vr_agt_player)->origin;
		qc::VR_AGRT_Own (WID_SUPER_SHOTGUN, 0.0f);
		qc::VR_AGRT_Own (WID_NAILGUN, 0.0f);
		qc::VR_AGRT_Own (WID_SUPER_NAILGUN, 0.0f);
		qc::VR_AGRT_Own (WID_ROCKET_LAUNCHER, 0.0f);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::off_grunt_its_own_gun, G->vr_agrt_native, 1.0f, 1.0f);
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::off_enforcer_its_own_gun, G->vr_agrt_native, 1.0f, 1.0f);
		return;
	}
	if (st == 1.0f)
	{
		qc::VR_AGRT_Set (0.300000012f, 0.0f, 0.0f, 0.0f, 0.0f);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::common_0_3_normal, G->vr_agrt_t1, 0.239999995f, 0.360000014f);
		return;
	}
	if (st == 2.0f)
	{
		G->skill = 0.0f;
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::common_0_3_easy_x0_5, G->vr_agrt_t1, 0.100000001f, 0.200000003f);
		return;
	}
	if (st == 3.0f)
	{
		G->skill = 2.0f;
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::common_0_3_hard_x1_5, G->vr_agrt_t1, 0.389999986f, 0.50999999f);
		return;
	}
	if (st == 4.0f)
	{
		G->skill = 3.0f;
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::common_0_3_nightmare_x2, G->vr_agrt_t1, 0.529999971f, 0.670000017f);
		return;
	}
	if (st == 5.0f)
	{
		qc::VR_AGRT_Set (0.0f, 0.5f, 0.0f, 0.0f, 0.0f);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_none_owned, G->vr_agrt_t2, 0.0f, 0.0f);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_none_owned_no, G->vr_agrt_ssg, 0.0f, 0.0f);
		return;
	}
	if (st == 6.0f)
	{
		qc::VR_AGRT_Set (0.0f, 0.5f, 0.0f, 0.0f, 0.0f);
		qc::VR_AGRT_Own (WID_SUPER_SHOTGUN, 1.0f);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_the_super_shotgun, G->vr_agrt_t2, 0.430000007f, 0.569999993f);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_the_super_shotgun_2, G->vr_agrt_ssg, 0.430000007f, 0.569999993f);
		return;
	}
	if (st == 7.0f)
	{
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.5f, 0.0f, 0.0f);
		qc::VR_AGRT_Own (WID_ROCKET_LAUNCHER, 1.0f);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		float t90 = qc::VR_AGR_MapIndex ();
		F (OFS_PARM0) = bi::sprintf (qstr::rare_0_5_on_s_map, G->mapname, t90).bits ();
		F (OFS_PARM1) = G->vr_agrt_t3;
		F (OFS_PARM2) = 0.0f;
		F (OFS_PARM3) = 0.0f;
		QCPP_CALL (748980, 4, game::entry<qc::VR_AGRT_Share>);
		return;
	}
	if (st == 8.0f)
	{
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.5f, 0.0f, 0.0f);
		bi::cvar_set (qstr::vr_agrunt_repl_rare_map, qstr::n0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::rare_0_5_any_map, G->vr_agrt_t3, 0.430000007f, 0.569999993f);
		return;
	}
	if (st == 9.0f)
	{
		qc::VR_AGRT_Set (1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::common_1_uncommon_1_capped_its, G->vr_agrt_native, 0.0f, 0.0f);
		qc::VR_AGRT_Share (qstr::common_1_uncommon_1_capped_common, G->vr_agrt_t1, 0.430000007f, 0.569999993f);
		return;
	}
	if (st == 10.0f)
	{
		qc::VR_AGRT_Set (1.0f, 0.0f, 0.0f, 0.5f, 0.0f);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::dual_0_5_common_guns, G->vr_agrt_dual, 0.430000007f, 0.569999993f);
		return;
	}
	if (st == 11.0f)
	{
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 0.400000006f);
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::gun_and_axe_0_4_enforcer, G->vr_agrt_gunaxe, 0.330000013f, 0.469999999f);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n1);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_1, G->vr_agrt_gunaxe, 1.0f, 1.0f);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_axe, G->vr_agrt_gundagger, 0.430000007f, 0.569999993f);
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n3);
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_axe_2, G->vr_agrt_gundagger, 0.189999998f, 0.310000002f);
		return;
	}
	if (st == 12.0f)
	{
		float nax = 0.0f;
		float ndg = 0.0f;
		float bad = 0.0f;
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n0);
		qc::VR_AGRT_Roll (0.0f, 200.0f, 0.0f);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_dagger, G->vr_agrt_gundagger, 0.0f, 0.0f);
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n0);
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n1);
		qc::VR_AGRT_Roll (1.0f, 200.0f, 0.0f);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_axe_3, G->vr_agrt_gundagger, 1.0f, 1.0f);
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
		float wk = 0.0f;
		while (frame.turn () && (wk < 16.0f))
		{
			t0 = (float)((int)wk & (int)1.0f);
			t1 = qbi::floor (wk / 4.0f) * 60.0f;
			t1 = 200.0f + t1;
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (t1, ((float)((int)wk & (int)3.0f) * 60.0f) - 90.0f));
			int wg = qc::VR_AGRT_Make (t0, QV (OFS_RETURN), 1.0f).ofs ();
			int wb = E (wg)->vr_ag_prop2.ofs ();
			if (wb)
			{
				t0 = E (wb)->weapon == WID_SWORD;
			}
			t0 = QF (wb) && t0;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (wb)->weaponflags);
				t1 = F (OFS_RETURN) == qk::VR_SWORDKIND_DAGGER;
			}
			float dg = t0 && t1;
			if (wb)
			{
				t0 = E (wb)->weapon == WID_AXE;
			}
			float ax = QF (wb) && t0;
			nax = nax + ax;
			ndg = ndg + dg;
			t0 = (!E (wg)->vr_ag_gunaxe || QCPP_ENOT (E (wg)->vr_ag_prop)) || E (E (wg)->vr_ag_prop)->vr_ag_left ||
			     QCPP_ENOT (wb) || !E (wb)->vr_ag_left;
			if (!QI (t0))
			{
				t1 = !(ax || dg);
			}
			bad = bad + (t0 || t1);
			qc::VR_AGRT_Remove (Ent (wg));
			wk = wk + 1.0f;
		}
		bi::sprintf (qstr::spawns_16_with_a_gun_and, nax, ndg, bad);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((nax >= 3.0f) && (ndg >= 3.0f) && (bad == 0.0f)));
		return;
	}
	if (st == 13.0f)
	{
		qc::VR_AGRT_Set (0.300000012f, 0.300000012f, 0.0f, 0.200000003f, 0.200000003f);
		qc::VR_AGRT_Roll (0.0f, 300.0f, 5.0f);
		float h1 = G->vr_agrt_hash;
		qc::VR_AGRT_Roll (0.0f, 300.0f, 5.0f);
		bi::sprintf (qstr::determinism_the_same_seeds_twice_g, h1, G->vr_agrt_hash);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (h1 == G->vr_agrt_hash));
		bi::cvar_set (qstr::vr_agrunt_repl_seed, qstr::n7);
		qc::VR_AGRT_Roll (0.0f, 300.0f, 5.0f);
		bi::sprintf (qstr::vr_agrunt_repl_seed_7_shuffles, G->vr_agrt_hash);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (h1 != G->vr_agrt_hash));
		bi::cvar_set (qstr::vr_agrunt_repl_seed, qstr::n0);
		return;
	}
	if (st == 14.0f)
	{
		qc::VR_AGRT_Set (0.400000006f, 0.300000012f, 0.0f, 0.200000003f, 0.200000003f);
		float sum1 = 0.0f;
		float sum2 = 0.0f;
		float armed = 0.0f;
		float native = 0.0f;
		float plain = 0.0f;
		float pass = 0.0f;
		while (frame.turn () && (pass < 2.0f))
		{
			float k = 0.0f;
			while (frame.turn () && (k < 12.0f))
			{
				t0 = (float)((int)k & (int)1.0f);
				QSETV (OFS_RETURN,
				       qc::VR_AGRT_Ahead (200.0f + (qbi::floor (k / 4.0f) * 60.0f),
				                          ((float)((int)k & (int)3.0f) * 60.0f) - 90.0f));
				int g_ = qc::VR_AGRT_Make (t0, QV (OFS_RETURN), 1.0f).ofs ();
				float code = ((E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->weapon : -1.0f) * 31.0f) +
				             (E (g_)->vr_ag_prop2 ? E (E (g_)->vr_ag_prop2)->weapon : -1.0f);
				if (pass == 0.0f)
				{
					sum1 = qc::VR_AGR_Mod ((sum1 * 7.0f) + code, 30011.0f);
					armed = armed + (E (g_)->vr_ag && E (g_)->vr_agr);
					t0 = E (E (g_)->vr_ag_prop)->vr_ag_native;
					t1 = t0 != 0.0f;
					if (!QI (t1))
					{
						t1 = E (E (g_)->vr_ag_prop2)->vr_ag_native;
					}
					native = native + (t0 || t1);
				}
				else
				{
					sum2 = qc::VR_AGR_Mod ((sum2 * 7.0f) + code, 30011.0f);
				}
				qc::VR_AGRT_Remove (Ent (g_));
				k = k + 1.0f;
			}
			pass = pass + 1.0f;
		}
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (200.0f, 0.0f));
		int v = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), 0.0f).ofs ();
		plain = (!E (v)->vr_ag) * QCPP_SEQ (E (v)->classname, qstr::monster_army);
		qc::VR_AGRT_Remove (Ent (v));
		bi::sprintf (qstr::spawns_g_of_12_armed_replacements, armed, native);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((armed == 12.0f) && (native > 0.0f) && (native < 12.0f)));
		bi::sprintf (qstr::spawns_the_same_spots_twice_the, sum1, sum2);
		t0 = sum1 == sum2;
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), t0);
		qc::VR_AGT_Check (qstr::spawns_off_a_grunt_as_it, plain);
		bi::cvar_set (qstr::vr_agrunt_repl, qstr::n1);
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (200.0f, 0.0f));
		int t = qc::VR_Test_Spawn (G->world, 0.0f, QV (OFS_RETURN), -1.0f).ofs ();
		if (t)
		{
			t0 = !E (t)->vr_ag;
		}
		float tplain = (QF (t) && t0 && !E (t)->vr_agr) && QCPP_SEQ (E (t)->classname, qstr::monster_army);
		if (t)
		{
			qc::VR_AGRT_Remove (Ent (t));
		}
		t0 = bi::sprintf (qstr::spawns_vr_test_spawn_0_with, tplain, G->vr_agr_hold).bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float (tplain && (G->vr_agr_hold == 0.0f)));
		VR_AGRT_ReachCut (true, false, "a reach cut short: a gun-and-axe grunt keeps its axe, the gun stays on the floor");
		VR_AGRT_ReachCut (true, true, "a reach cut short after a blow swapped the two: the axe kept all the same");
		VR_AGRT_ReachCut (false, false, "a reach cut short: a two-gun grunt keeps the gun it held");
		VR_AGRT_ReachCut (false, true, "a reach cut short after a blow swapped the two: the gun it held kept all the same");
		qc::VR_AGRT_Restore ();
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
}

// vr_armedrepl_test.qc:417
void VR_AGRT_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Clear);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::nextent (Ent (e)).ofs ();
		if (E (e)->vr_agrt_mark || (e == G->vr_agrt_g.ofs ()))
		{
			qc::VR_AGRT_Remove (Ent (e));
		}
		e = next;
	}
	G->vr_agrt_g = G->world;
}

// vr_armedrepl_test.qc:431
float VR_AGRT_Shots ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Shots);
	float ternary;
	// float() VR_AGRT_Shots = { return (vr_agrt_case >= 2) ? vr_agr_shots_enf : vr_agr_shots_grunt; };
	if (G->vr_agrt_case >= 2.0f)
	{
		ternary = G->vr_agr_shots_enf;
		return ternary;
	}
	ternary = G->vr_agr_shots_grunt;
	return ternary;
}

// vr_armedrepl_test.qc:435
void VR_AGRT_CountDrops (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_CountDrops);
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	int t0;
	float at = qbi::max_ (0.0f, c) * 8.0f;
	float on = c >= 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::nextent (Ent (e)).ofs ();
		if (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon))
		{
			// if(e.weapon == WID_GRUNTGUN || e.weapon == WID_ENFRIFLE)
			t0 = QI (E (e)->weapon == 15.0f);
			if (!t0)
			{
				t1 = E (e)->weapon == WID_ENFRIFLE;
			}
			if (QF (t0) || t1)
			{
				t0 = QI (at + 3.0f);
				t1 = game::at (G->vr_agrt_res, at + 3.0f) + on;
				game::ref (G->vr_agrt_res, QF (t0)) = t1;
			}
			else
			{
				t0 = QI (at + 6.0f);
				t1 = game::at (G->vr_agrt_res, at + 6.0f) + on;
				game::ref (G->vr_agrt_res, QF (t0)) = t1;
			}
			Ent (e).set (&qfields::weaponinst, G->world);
			bi::remove (Ent (e));
			// else if(e.model == "progs/backpack.mdl" && (!on || e.vr_wp_state != VR_WP_WORN)) // (a dead grunt's worn pack: its loot)
		}
		else
		{
			// (an enforcer's is its own model since enfpack, 12-02: VR_WP_Model)
			t0 = QI (QCPP_SEQ (E (e)->model, qstr::progs_backpack_mdl) || QCPP_SEQ (E (e)->model, qc::VR_WP_Model (1.0f)));
			if (t0)
			{
				t1 = !on || (E (e)->vr_wp_state != 1.0f);
			}
			if (QF (t0) && t1)
			{
				float mine = on && (!E (e)->vr_wp_state || E (E (e)->vr_wp_wearer)->vr_agrt_mark);
				t0 = QI (at + 4.0f);
				t1 = game::at (G->vr_agrt_res, at + 4.0f) + mine;
				game::ref (G->vr_agrt_res, QF (t0)) = t1;
				t0 = QI (at + 5.0f);
				float t90 = game::at (G->vr_agrt_res, at + 5.0f);
				t1 = E (e)->ammo_shells + E (e)->ammo_cells;
				t1 = t1 + E (e)->ammo_nails;
				t1 = t90 + (mine * (t1 + E (e)->ammo_rockets));
				game::ref (G->vr_agrt_res, QF (t0)) = t1;
				bi::remove (Ent (e));
			}
		}
		e = next;
	}
}

// vr_armedrepl_test.qc:469
void VR_AGRT_Balance ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Balance);
	float t0;
	int pl = G->vr_agt_player.ofs ();
	float kind = qbi::floor (G->vr_agrt_case / 2.0f);
	float repl = G->vr_agrt_case - (2.0f * qbi::floor (G->vr_agrt_case / 2.0f));
	if (G->vr_agrt_step == 0.0f)
	{
		if (G->vr_agrt_case >= 4.0f)
		{
			float k = 0.0f;
			while (frame.turn () && (k < 2.0f))
			{
				float a = k * 2.0f;
				float b = a + 1.0f;
				int nm = k != 0.0f ? qstr::enforcer.id () : qstr::grunt.id ();
				float dpsA = game::at (G->vr_agrt_res, (a * 8.0f) + 2.0f) / qk::VR_AGRT_FIGHT;
				float dpsB = game::at (G->vr_agrt_res, (b * 8.0f) + 2.0f) / qk::VR_AGRT_FIGHT;
				// (damage a shot: its accuracy; a hit may deal in parts)
				t0 = game::at (G->vr_agrt_res, (a * 8.0f) + 2.0f);
				float t90 = game::at (G->vr_agrt_res, a * 8.0f);
				float accA = t0 / qbi::max_ (1.0f, t90);
				t0 = game::at (G->vr_agrt_res, (b * 8.0f) + 2.0f);
				float t91 = game::at (G->vr_agrt_res, b * 8.0f);
				float accB = t0 / qbi::max_ (1.0f, t91);
				float rateA = game::at (G->vr_agrt_res, a * 8.0f) / qk::VR_AGRT_FIGHT;
				float rateB = game::at (G->vr_agrt_res, b * 8.0f) / qk::VR_AGRT_FIGHT;
				float t92 = game::at (G->vr_agrt_res, a * 8.0f);
				F (OFS_PARM0) = (a * 8.0f) + 1.0f;
				t0 = t92;
				float t93 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				F (OFS_PARM0) = (a * 8.0f) + 7.0f;
				float t1 = t93;
				float t94 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				qc::VR_AGT_Print (Str (
				    QI (bi::sprintf (qstr::balance_s_vanilla_g_shots_2f, nm, t0, rateA, t1, accA, dpsA, t94).bits ())));
				float t95 = game::at (G->vr_agrt_res, b * 8.0f);
				F (OFS_PARM0) = (b * 8.0f) + 1.0f;
				t0 = t95;
				float t96 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				F (OFS_PARM0) = (b * 8.0f) + 7.0f;
				t1 = t96;
				float t97 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				qc::VR_AGT_Print (Str (
				    QI (bi::sprintf (qstr::balance_s_replaced_g_shots_2f, nm, t0, rateB, t1, accB, dpsB, t97).bits ())));
				float t98 = game::at (G->vr_agrt_res, (a * 8.0f) + 3.0f);
				F (OFS_PARM0) = (a * 8.0f) + 4.0f;
				t0 = t98;
				float t99 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				F (OFS_PARM0) = (a * 8.0f) + 5.0f;
				t1 = t99;
				float t100 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				F (OFS_PARM0) = (a * 8.0f) + 6.0f;
				float t2 = t100;
				float t101 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::drops_s_vanilla_g_kills_guns, nm, qk::VR_AGRT_KILLS, t0, t1, t2, t101).bits ())));
				float t102 = game::at (G->vr_agrt_res, (b * 8.0f) + 3.0f);
				F (OFS_PARM0) = (b * 8.0f) + 4.0f;
				t0 = t102;
				float t103 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				F (OFS_PARM0) = (b * 8.0f) + 5.0f;
				t1 = t103;
				float t104 = game::at (G->vr_agrt_res, F (OFS_PARM0));
				F (OFS_PARM0) = (b * 8.0f) + 6.0f;
				t2 = t104;
				F (OFS_RETURN) = game::at (G->vr_agrt_res, F (OFS_PARM0));
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::drops_s_replaced_g_kills_guns, nm, qk::VR_AGRT_KILLS, t0, t1, t2, F (OFS_RETURN))
				        .bits ())));
				bi::sprintf (qstr::balance_s_damage_a_second_within, nm);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
				                  float (qbi::fabs (dpsB - dpsA) <= (0.25f * qbi::max_ (0.100000001f, dpsA))));
				bi::sprintf (qstr::balance_s_shots_a_second_within, nm);
				qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))),
				                  float (qbi::fabs (rateB - rateA) <= (0.25f * qbi::max_ (0.00999999978f, rateA))));
				bi::sprintf (qstr::balance_s_damage_a_shot_accuracy, nm);
				t0 = F (OFS_RETURN);
				t1 = qbi::fabs (accB - accA);
				t2 = 0.200000003f * qbi::max_ (0.100000001f, accA);
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 <= t2));
				bi::sprintf (qstr::drops_s_a_gun_from_each, nm);
				F (OFS_PARM0) = (a * 8.0f) + 3.0f;
				t0 = F (OFS_RETURN);
				t1 = game::at (G->vr_agrt_res, F (OFS_PARM0)) == qk::VR_AGRT_KILLS;
				if (QI (t1))
				{
					t2 = game::at (G->vr_agrt_res, (b * 8.0f) + 3.0f) == qk::VR_AGRT_KILLS;
				}
				t1 = t1 && t2;
				if (QI (t1))
				{
					F (OFS_RETURN) = game::at (G->vr_agrt_res, (a * 8.0f) + 4.0f);
					F (OFS_PARM0) = (b * 8.0f) + 4.0f;
					t2 = F (OFS_RETURN);
					t2 = t2 == game::at (G->vr_agrt_res, F (OFS_PARM0));
				}
				t1 = t1 && t2;
				if (QI (t1))
				{
					F (OFS_RETURN) = game::at (G->vr_agrt_res, (a * 8.0f) + 5.0f);
					F (OFS_PARM0) = (b * 8.0f) + 5.0f;
					t2 = F (OFS_RETURN);
					t2 = t2 == game::at (G->vr_agrt_res, F (OFS_PARM0));
				}
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
				bi::sprintf (qstr::drops_s_no_extra_weapon_from, nm);
				F (OFS_PARM0) = (b * 8.0f) + 6.0f;
				t0 = F (OFS_RETURN);
				t1 = game::at (G->vr_agrt_res, F (OFS_PARM0)) == 0.0f;
				if (QI (t1))
				{
					t2 = game::at (G->vr_agrt_res, (a * 8.0f) + 6.0f) > 0.0f;
				}
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
				k = k + 1.0f;
			}
			qc::VR_AGRT_Restore ();
			bi::cvar_set (qstr::vr_agrunt_range, Str (QI (bi::ftos (G->vr_agrt_range_keep).bits ())));
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			return;
		}
		if (G->vr_agrt_case == 0.0f)
		{
			qc::VR_AGRT_Save ();
			G->vr_agrt_range_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_range);
			bi::cvar_set (qstr::vr_agrunt_range, qstr::n0);
			G->vr_agrt_home = E (pl)->origin;
		}
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
		G->vr_agrt_g = qc::VR_AGRT_Make (kind, QV (OFS_RETURN), repl);
		G->vr_agrt_step = 1.0f;
		G->vr_agrt_until = G->time + 0.600000024f;
		return;
	}
	int g_ = G->vr_agrt_g.ofs ();
	if (G->vr_agrt_step == 1.0f)
	{
		if (G->time < G->vr_agrt_until)
		{
			return;
		}
		qc::VR_AGT_Hunt (Ent (g_));
		G->vr_agrt_shots0 = qc::VR_AGRT_Shots ();
		G->vr_agrt_hits0 = G->vr_agr_pl_hits;
		G->vr_agrt_dmg0 = G->vr_agr_pl_dmg;
		G->vr_agrt_step = 2.0f;
		G->vr_agrt_until = G->time + qk::VR_AGRT_FIGHT;
		G->vr_agrt_dsum = 0.0f;
		G->vr_agrt_dn = 0.0f;
		return;
	}
	if (G->vr_agrt_step == 2.0f)
	{
		if ((E (g_)->enemy.ofs () != pl) && (E (g_)->health > 0.0f))
		{
			// (always on the player)
			qc::VR_AGT_Hunt (Ent (g_));
		}
		G->vr_agrt_dsum = G->vr_agrt_dsum + qbi::vlen (E (g_)->origin - E (pl)->origin);
		G->vr_agrt_dn = G->vr_agrt_dn + 1.0f;
		if (G->time < G->vr_agrt_until)
		{
			return;
		}
		float c = G->vr_agrt_case;
		t0 = c * 8.0f;
		F (OFS_RETURN) = qc::VR_AGRT_Shots ();
		game::ref (G->vr_agrt_res, t0) = F (OFS_RETURN) - G->vr_agrt_shots0;
		game::ref (G->vr_agrt_res, (c * 8.0f) + 1.0f) = G->vr_agr_pl_hits - G->vr_agrt_hits0;
		game::ref (G->vr_agrt_res, (c * 8.0f) + 2.0f) = G->vr_agr_pl_dmg - G->vr_agrt_dmg0;
		// (its mean distance from you)
		t0 = (c * 8.0f) + 7.0f;
		F (OFS_RETURN) = qbi::max_ (1.0f, G->vr_agrt_dn);
		game::ref (G->vr_agrt_res, t0) = G->vr_agrt_dsum / F (OFS_RETURN);
		qc::VR_AGRT_Clear ();
		G->vr_agrt_killed = 0.0f;
		G->vr_agrt_step = 3.0f;
		// (what it dropped lands)
		G->vr_agrt_until = G->time + 0.200000003f;
		return;
	}
	if (G->vr_agrt_step == 3.0f)
	{
		if (G->vr_agrt_killed >= qk::VR_AGRT_KILLS)
		{
			G->vr_agrt_case = G->vr_agrt_case + 1.0f;
			G->vr_agrt_step = 0.0f;
			return;
		}
		if (G->vr_agrt_killed == 0.0f)
		{
			if (G->time < G->vr_agrt_until)
			{
				return;
			}
			// (none counted: what lay about before)
			qc::VR_AGRT_CountDrops (-1.0f);
		}
		float j = 0.0f;
		while (frame.turn () && (j < 8.0f))
		{
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (260.0f, (j - 3.5f) * 48.0f));
			int m = qc::VR_AGRT_Make (kind, QV (OFS_RETURN), repl).ofs ();
			Ent (m).set (&qfields::vr_agrt_mark, 1.0f);
			j = j + 1.0f;
		}
		G->vr_agrt_killed = G->vr_agrt_killed + 8.0f;
		G->vr_agrt_step = 4.0f;
		G->vr_agrt_until = G->time + 1.0f;
		return;
	}
	if (G->time < G->vr_agrt_until)
	{
		return;
	}
	int e = bi::nextent (G->world).ofs ();
	if (G->vr_agrt_step == 4.0f)
	{
		float up = 0.0f;
		while (frame.turn () && e)
		{
			if (E (e)->vr_agrt_mark && (E (e)->health > 0.0f))
			{
				qc::T_Damage (Ent (e), Ent (pl), Ent (pl), E (e)->health + 10.0f);
				up = up + (E (e)->health > 0.0f);
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		if (up > 0.0f)
		{
			// (again next frame: its plates break at last)
			return;
		}
		G->vr_agrt_step = 5.0f;
		G->vr_agrt_until = G->time + 1.5f;
		return;
	}
	qc::VR_AGRT_CountDrops (G->vr_agrt_case);
	qc::VR_AGRT_Clear ();
	G->vr_agrt_step = 3.0f;
}

// vr_armedrepl_test.qc:620
void VR_AGRT_StepCheck (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_StepCheck);
	qc::VR_AGT_Check (what, ok);
	G->vr_agrt_step = G->vr_agrt_step + 1.0f;
	G->vr_agrt_until = G->time + qk::VR_AGRT_GIVEUP;
}

// vr_armedrepl_test.qc:626
float VR_AGRT_OnAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_OnAxe);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	// float() VR_AGRT_OnAxe = { return vr_agrt_g.vr_ag_prop && VR_AG_Class(vr_agrt_g.vr_ag_wid) == VR_AG_CLASS_MELEE; };
	int t0 = E (G->vr_agrt_g)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = qc::VR_AG_Class (E (G->vr_agrt_g)->vr_ag_wid) == VR_AG_CLASS_MELEE;
	}
	return QF (t0) && t1;
}

// vr_armedrepl_test.qc:629
void VR_AGRT_GunAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_GunAxe);
	float t2;
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agrt_g.ofs ();
	float t0 = G->vr_agrt_step > 0.0f;
	float timedOut = t0 && float (G->time > G->vr_agrt_until);
	if (g_)
	{
		t0 = E (g_)->health > 0.0f;
	}
	t0 = (QF (g_) && t0) && E (g_)->enemy.ofs () != pl;
	float t1 = G->vr_agrt_step > 0.0f;
	if (t0 && t1)
	{
		qc::VR_AGT_Hunt (Ent (g_));
	}
	if (G->vr_agrt_step == 0.0f)
	{
		qc::VR_AGRT_Save ();
		G->vr_agrt_home = E (pl)->origin;
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
		// (the axe here: the dagger's case after it, steps 6..8)
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n0);
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
		G->vr_agrt_g = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), 1.0f);
		g_ = G->vr_agrt_g.ofs ();
		bi::sprintf (qstr::gun_and_axe_spawned_with_s,
		             E (E (g_)->vr_ag_prop)->netname.bits (),
		             E (E (g_)->vr_ag_prop2)->netname.bits ());
		t0 = E (g_)->vr_ag_gunaxe;
		t1 = F (OFS_RETURN);
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = E (E (g_)->vr_ag_prop)->vr_ag_native;
		}
		t0 = t0 && t2 && (E (E (g_)->vr_ag_prop2)->weapon == WID_AXE);
		if (QI (t0))
		{
			t2 = E (E (g_)->vr_ag_prop2)->vr_ag_left;
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		G->vr_agrt_step = 1.0f;
		G->vr_agrt_until = G->time + qk::VR_AGRT_GIVEUP;
		G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		return;
	}
	// at range: the gun fired
	if (G->vr_agrt_step == 1.0f)
	{
		if ((E (g_)->vr_ag_total_shots > G->vr_agrt_shots0) || timedOut)
		{
			bi::makevectors (E (g_)->angles);
			float gunSide = qdot (E (E (g_)->vr_ag_prop)->origin - E (g_)->origin, G->v_right);
			float axeSide = qdot (E (E (g_)->vr_ag_prop2)->origin - E (g_)->origin, G->v_right);
			bi::sprintf (qstr::gun_and_axe_held_in_their, gunSide - axeSide, gunSide, axeSide);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((gunSide - axeSide) > 8.0f));
			int ternary = qc::VR_AGRT_OnAxe () != 0.0f ? qstr::in_use.id () : qstr::carried.id ();
			t0 = bi::sprintf (qstr::gun_and_axe_at_range_the, E (g_)->vr_ag_total_shots, ternary).bits ();
			t1 = !qc::VR_AGRT_OnAxe ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (t1 && (!timedOut)));
			// (up close)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (56.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			G->vr_agrt_shots0 = E (g_)->vr_ag_strikes;
		}
		return;
	}
	// up close: the axe swung
	if (G->vr_agrt_step == 2.0f)
	{
		if ((qc::VR_AGRT_OnAxe () && (E (g_)->vr_ag_strikes > G->vr_agrt_shots0)) || timedOut)
		{
			bi::sprintf (qstr::gun_and_axe_up_close_the, E (g_)->vr_ag_strikes, E (g_)->vr_agr_switches);
			qc::VR_AGRT_StepCheck (Str (QI (F (OFS_RETURN))), float (!timedOut));
			// (backed off)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (330.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		}
		return;
	}
	// backed off: the gun again
	if (G->vr_agrt_step == 3.0f)
	{
		if ((!qc::VR_AGRT_OnAxe () && (E (g_)->vr_ag_total_shots > G->vr_agrt_shots0)) || timedOut)
		{
			bi::sprintf (qstr::gun_and_axe_backed_off_the, E (g_)->vr_ag_total_shots, E (g_)->vr_agr_switches);
			qc::VR_AGRT_StepCheck (Str (QI (F (OFS_RETURN))), float (!timedOut));
			qc::VR_AGRT_Remove (Ent (g_));
			qc::VR_AGRT_Set (1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
			G->vr_agrt_g = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), 1.0f);
			g_ = G->vr_agrt_g.ofs ();
			if ((E (E (g_)->vr_ag_prop)->weapon == WID_SHOTGUN) || (E (E (g_)->vr_ag_prop)->weapon == WID_NAILPISTOL))
			{
				Ent (E (E (g_)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 0.0f);
				Ent (g_).set (&qfields::vr_ag_reserve, 0.0f);
			}
		}
		return;
	}
	if (G->vr_agrt_step == 4.0f)
	{
		if ((qc::VR_AGRT_OnAxe () && QCPP_ENOT (E (g_)->vr_ag_prop2)) || timedOut)
		{
			t0 = bi::sprintf (qstr::gun_and_axe_its_gun_spent,
			                  E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : qstr::nothing.id (),
			                  qbi::vlen (E (g_)->origin - E (pl)->origin))
			         .bits ();
			t1 = qc::VR_AGRT_OnAxe ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (t1 && (!timedOut)));
			// (its spent gun)
			qc::VR_AGT_ClearWeapons ();
			bi::makevectors (E (g_)->angles);
			// CreateThrownWeapon(g, WID_SHOTGUN, 0, WeaponInst_New(VR_AG_ClipSize(WID_SHOTGUN)), g.origin + v_right * 40 + '0 0 8',
			int t91 = qc::WeaponInst_New (qc::VR_AG_ClipSize (4.0f)).ofs ();
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = 0.0f;
			QCALL (qc::CreateThrownWeapon,
			       g_,
			       4.0f,
			       0.0f,
			       QF (t91),
			       (E (g_)->origin + (G->v_right * 40.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			       glm::vec3 (0.0f, 0.0f, 0.0f),
			       glm::vec3 (0.0f, 0.0f, 0.0f),
			       glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (-250.0f, 0.0f));
			bi::setorigin (Ent (pl), QV (OFS_RETURN));
			G->vr_agrt_shots0 = E (g_)->vr_ag_pickups;
		}
		return;
	}
	if (G->vr_agrt_step == 5.0f)
	{
		if ((E (g_)->vr_ag_pickups > G->vr_agrt_shots0) || timedOut)
		{
			int gunP = qc::VR_AG_Class (E (g_)->vr_ag_wid) == VR_AG_CLASS_MELEE
			               ? E (g_)->vr_ag_prop2.ofs ()
			               : E (g_)->vr_ag_prop.ofs ();
			// float gunR = g.vr_ag_prop2 && gunP.weapon == WID_SHOTGUN && !gunP.vr_ag_left; // (the gun in its right hand)
			t0 = E (g_)->vr_ag_prop2.bits ();
			if (QI (t0))
			{
				t1 = E (gunP)->weapon == 4.0f;
			}
			float gunR = (t0 && t1) && !E (gunP)->vr_ag_left;
			t0 = E (g_)->vr_ag_prop.bits ();
			t0 = bi::sprintf (qstr::gun_and_axe_a_gun_lying,
			                  E (g_)->vr_ag_pickups,
			                  E (QI (t0))->netname.bits (),
			                  E (g_)->vr_ag_prop2 ? E (E (g_)->vr_ag_prop2)->netname.id () : qstr::nothing.id ())
			         .bits ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (gunR && (!timedOut)));
			qc::VR_AGRT_Remove (Ent (g_));
			bi::setorigin (Ent (pl), G->vr_agrt_home);
			bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n0);
			bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n1);
			qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
			G->vr_agrt_g = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), 1.0f);
			g_ = G->vr_agrt_g.ofs ();
			int b = E (g_)->vr_ag_prop2.ofs ();
			bi::sprintf (qstr::gun_and_dagger_spawned_with_s, E (E (g_)->vr_ag_prop)->netname.bits (), E (b)->netname.bits ());
			// g.vr_ag_gunaxe && g.vr_ag_prop.vr_ag_native && b.weapon == WID_SWORD &&
			t0 = E (g_)->vr_ag_gunaxe;
			t1 = F (OFS_RETURN);
			t2 = t0 != 0.0f;
			if (QI (t2))
			{
				t2 = E (E (g_)->vr_ag_prop)->vr_ag_native;
			}
			t0 = t0 && t2 && (E (b)->weapon == 13.0f) &&
			     (qc::VR_ADMelee_Kind (E (b)->weaponflags) == qk::VR_SWORDKIND_DAGGER) && E (b)->vr_ag_left;
			if (QI (t0))
			{
				t2 = !E (E (g_)->vr_ag_prop)->vr_ag_left;
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
			G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		}
		return;
	}
	// at range: the gun fired
	if (G->vr_agrt_step == 6.0f)
	{
		if ((E (g_)->vr_ag_total_shots > G->vr_agrt_shots0) || timedOut)
		{
			int ternary_77511 = qc::VR_AGRT_OnAxe () != 0.0f ? qstr::in_use.id () : qstr::carried.id ();
			t0 = bi::sprintf (qstr::gun_and_dagger_at_range_the, E (g_)->vr_ag_total_shots, ternary_77511).bits ();
			t1 = !qc::VR_AGRT_OnAxe ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (t1 && (!timedOut)));
			// (up close)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (56.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			G->vr_agrt_shots0 = E (g_)->vr_ag_strikes;
			// (the damage dealt you when the dagger comes out)
			G->vr_agrt_dmg0 = -1.0f;
		}
		return;
	}
	// up close: the dagger drawn, swung, and it hits
	if (G->vr_agrt_step == 7.0f)
	{
		if (qc::VR_AGRT_OnAxe () && (G->vr_agrt_dmg0 < 0.0f))
		{
			G->vr_agrt_dmg0 = G->vr_ag_player_dmg;
		}
		float stabbed = (qc::VR_AGRT_OnAxe () && (G->vr_agrt_dmg0 >= 0.0f)) &&
		                E (g_)->vr_ag_strikes > G->vr_agrt_shots0 && float (G->vr_ag_player_dmg > G->vr_agrt_dmg0);
		if (stabbed || timedOut)
		{
			int d = E (g_)->vr_ag_prop.ofs ();
			float dagger = (E (d)->weapon == WID_SWORD) &&
			               (qc::VR_ADMelee_Kind (E (d)->weaponflags) == qk::VR_SWORDKIND_DAGGER);
			t0 = E (g_)->vr_ag_strikes - G->vr_agrt_shots0;
			t0 = bi::sprintf (qstr::gun_and_dagger_up_close_the,
			                  E (d)->netname.bits (),
			                  t0,
			                  G->vr_ag_player_dmg - qbi::max_ (0.0f, G->vr_agrt_dmg0),
			                  E (g_)->vr_agr_switches)
			         .bits ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (dagger && (!timedOut)));
			// (backed off)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (330.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		}
		return;
	}
	// backed off: the gun again, the dagger carried in its left hand
	if (G->vr_agrt_step == 8.0f)
	{
		if ((!qc::VR_AGRT_OnAxe () && (E (g_)->vr_ag_total_shots > G->vr_agrt_shots0)) || timedOut)
		{
			bi::sprintf (qstr::gun_and_dagger_backed_off_the,
			             E (g_)->vr_ag_total_shots,
			             E (g_)->vr_agr_switches,
			             E (E (g_)->vr_ag_prop2)->vr_ag_left != 0.0f ? qstr::in_its_left_hand.id () : qstr::elsewhere.id ());
			qc::VR_AGRT_StepCheck (Str (QI (F (OFS_RETURN))), float (E (E (g_)->vr_ag_prop2)->vr_ag_left && (!timedOut)));
			qc::VR_AGRT_Remove (Ent (g_));
			bi::setorigin (Ent (pl), G->vr_agrt_home);
			qc::VR_AGRT_Restore ();
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		}
		return;
	}
}

// vr_armedrepl_test.qc:794
void VR_AGRT_Census ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Census);
	float t1;
	int pl = G->vr_agt_player.ofs ();
	if (G->vr_agrt_step == 0.0f)
	{
		// (the map's monsters down on their floors, its replacements rolled)
		G->vr_agrt_until = G->time + 3.0f;
		G->vr_agrt_step = 1.0f;
		return;
	}
	if (G->time < G->vr_agrt_until)
	{
		return;
	}
	if (G->vr_agrt_step == 1.0f)
	{
		float live = 0.0f;
		float armed = 0.0f;
		float native = 0.0f;
		float varied = 0.0f;
		float waiting = 0.0f;
		float pending = 0.0f;
		float humans = 0.0f;
		// (the loadouts' and armour's hash, in edict order: the map content seed's check, vr_fresh_map_seeds)
		float lh = 7.0f;
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->MG_deferred != 0.0f)
			{
				waiting = waiting + 1.0f;
			}
			else
			{
				if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f))
				{
					live = live + 1.0f;
					float t0 = (lh * 31.0f) + (E (e)->weapon * 7.0f);
					t0 = t0 + (E (e)->weapon2 * 13.0f);
					t0 = t0 + (E (e)->vr_ar_type * 5.0f);
					lh = qc::VR_AGR_Mod (t0 + qc::VR_AGR_Mod (E (e)->vr_ar_mask, 1021.0f), 30011.0f);
					t0 = QCPP_SEQ (E (e)->classname, qstr::monster_army);
					if (!QI (t0))
					{
						t1 = QCPP_SEQ (E (e)->classname, qstr::monster_enforcer);
					}
					humans = humans + (t0 || t1);
					if (E (e)->vr_agr != 0.0f)
					{
						armed = armed + 1.0f;
						native = native + qc::VR_AGR_NativeAlone (Ent (e));
						varied = varied + float (!qc::VR_AGR_NativeAlone (Ent (e)));
						pending = pending + E (e)->vr_agr_pending;
					}
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::map_s_monsters_g_live_g, G->mapname, G->total_monsters, live, waiting, G->killed_monsters)
		        .bits ())));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::map_s_grunts_and_enforcers_g, G->mapname, humans, armed, native, varied, pending).bits ())));
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::map_s_loadouts_hash_g_map, G->mapname, lh, G->vr_map_content_seed).bits ())));
		e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f) && !E (e)->MG_deferred)
			{
				qc::T_Damage (Ent (e), Ent (pl), Ent (pl), E (e)->health + 100.0f);
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		G->vr_agrt_until = G->time + 2.0f;
		G->vr_agrt_step = 2.0f;
		return;
	}
	qc::VR_AGT_Print (
	    Str (QI (bi::sprintf (qstr::map_s_killed_g_of_g, G->mapname, G->killed_monsters, G->total_monsters).bits ())));
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedrepl_test.qc:858
void VR_AGRT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGRT_Frame);
	if (t == 70.0f)
	{
		qc::VR_AGRT_Stats ();
		return;
	}
	if (t == 71.0f)
	{
		qc::VR_AGRT_Balance ();
		return;
	}
	if (t == 72.0f)
	{
		qc::VR_AGRT_GunAxe ();
		return;
	}
	if (t == 73.0f)
	{
		qc::VR_AGRT_Census ();
	}
}

// vr_armedrepl_test.qc:867
void VR_AGRT_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Begin);
	G->vr_agrt_step = 0.0f;
	G->vr_agrt_case = 0.0f;
	G->vr_agrt_g = G->world;
	float i = 0.0f;
	while (frame.turn () && (i < 32.0f))
	{
		game::ref (G->vr_agrt_res, i) = 0.0f;
		i = i + 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
