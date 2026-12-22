// vr_arena_director.cpp -- the game code of QuakeC's vr_arena_director.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_director.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/tunables/vr_tunables_misc_a.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ar_slot = 4240;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ARENA_DirOn = 20678;
constexpr int VR_ARENA_DirStart = 20679;
constexpr int VR_ARENA_DirMask = 20680;
constexpr int VR_ARENA_DirPlan = 20681;
constexpr int VR_ARENA_DirTheme = 20682;
constexpr int VR_ARENA_DirWaveStart = 20683;
constexpr int VR_ARENA_DirThreatUp = 20684;
constexpr int VR_ARENA_DirStretch = 20685;
constexpr int VR_ARENA_DirGroupDone = 20686;
constexpr int VR_ARENA_DirSector = 20687;
constexpr int VR_ARENA_DirSameGroup = 20688;
constexpr int VR_ARENA_DirCadence = 20689;
constexpr int VR_ARENA_DirWorth = 20690;
constexpr int VR_ARENA_DirClearLine = 20691;
constexpr int VR_ARENA_DirDropWhat = 20692;
constexpr int VR_ARENA_DirDrops = 20693;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_boss_is_coming_nl_nl {72341}; // "A BOSS IS COMING\n\n%s\n"
constexpr game::StrImm arena_budget_director_no_data_arena {72347}; // "arena: budget director: no data/arena_director.txt: the c..."
constexpr game::StrImm arena_budget_director_on_seed_g {72348}; // "arena: budget director on, seed %g\n"
constexpr game::StrImm arena_group_g_of_g_foes {72349}; // "arena: group %g of %g foes, next gap %.1f s (x%.2f now), ..."
constexpr game::StrImm arena_no_free_place_for_supply {72354}; // "arena: no free place for supply %g\n"
constexpr game::StrImm arena_quick_kill_1f_s_after {72352}; // "arena: quick kill %.1f s after it came in: +%g\n"
constexpr game::StrImm arena_supplies_wave_g_hp_2f {72355}; // "arena: supplies wave %g (hp %.2f dom %.2f): %g medkits, a..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g_mega_g_ammo_power_g {72356}; // "%g mega, %g ammo, power %g\n"
constexpr game::StrImm g_quick_kills_g_nl {72353}; // "%g quick kills: +%g\n"
constexpr game::StrImm items_damage2_wav {54017}; // "items/damage2.wav"
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm items_damage_wav {54016}; // "items/damage.wav"
constexpr game::StrImm items_inv1_wav {54011}; // "items/inv1.wav"
constexpr game::StrImm items_inv2_wav {54012}; // "items/inv2.wav"
constexpr game::StrImm items_inv3_wav {54013}; // "items/inv3.wav"
constexpr game::StrImm items_protect2_wav {54004}; // "items/protect2.wav"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm items_protect_wav {54003}; // "items/protect.wav"
constexpr game::StrImm items_r_item1_wav {53884}; // "items/r_item1.wav"
constexpr game::StrImm items_r_item2_wav {53889}; // "items/r_item2.wav"
constexpr game::StrImm maps_b_bh100_bsp {53888}; // "maps/b_bh100.bsp"
constexpr game::StrImm maps_b_bh10_bsp {53883}; // "maps/b_bh10.bsp"
constexpr game::StrImm maps_b_shell0_bsp {53949}; // "maps/b_shell0.bsp"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_invisibl_mdl {54010}; // "progs/invisibl.mdl"
constexpr game::StrImm progs_invulner_mdl {54002}; // "progs/invulner.mdl"
constexpr game::StrImm progs_quaddama_mdl {54015}; // "progs/quaddama.mdl"
constexpr game::StrImm surge_nl_nl_they_come_from {72350}; // "SURGE!\n\nthey come from all sides\n"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_arena_director.qc:62
float VR_ARENA_DirOn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirOn);
	// float() VR_ARENA_DirOn = { return ar_dir && ar_preset_n <= 0; }
	return G->ar_dir && (G->ar_preset_n <= 0.0f);
}

// vr_arena_director.qc:66
void VR_ARENA_DirStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirStart);
	float lo, hi, bit, i, seed;
	bool t0;
	// ar_dir = 0;
	G->ar_dir = 0.0f;
	// if(cvar_hget(cvarh_vr_arena_director) == 0 || ar_preset_n > 0) { return; }
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_director) == 0.0f;
	if (t0 || (G->ar_preset_n > 0.0f))
	{
		return;
	}
	// float lo = 0;
	lo = 0.0f;
	// float hi = 0;
	hi = 0.0f;
	// float bit = 1;
	bit = 1.0f;
	// for(i = 0; i < AR_GUN_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_PLASMA_GUN_))
			break;
		// if(i == 17) { bit = 1; }
		if (i == 17.0f)
		{
			bit = 1.0f;
		}
		// if(VR_ARENA_GunOk(i))
		t0 = qc::VR_ARENA_GunOk (i) != 0.0f;
		if (t0)
		{
			// if(i < 17) { lo = lo + bit; } else { hi = hi + bit; }
			if (i < 17.0f)
			{
				lo = lo + bit;
			}
			else
			{
				hi = hi + bit;
				// bit = bit * 2;
			}
		}
		bit = bit * 2.0f;
		// }
		i = i + 1.0f;
	}
	// float seed = cvar_hget(cvarh_vr_arena_seed);
	seed = qbi::cvar_hget (G->cvarh_vr_arena_seed);
	// if(seed <= 0) { seed = 1 + floor(29998 * random()); } // (an unseeded run: its own waves, one base for the run)
	if (seed <= 0.0f)
	{
		seed = 1.0f + qbi::floor (29998.0f * qbi::random ());
	}
	// ar_dir = arenadirstart(VR_ARENA_SkillLevel(), seed, lo, hi);
	G->ar_dir = bi::arenadirstart (qc::VR_ARENA_SkillLevel (), seed, lo, hi);
	// if(!ar_dir) { dprint("arena: budget director: no data/arena_director.txt: the classic waves\n"); return; }
	if (!QI (G->ar_dir))
	{
		bi::dprint (qstr::arena_budget_director_no_data_arena);
		return;
	}
	// dprint(sprintf("arena: budget director on, seed %g\n", seed));
	bi::dprint (bi::sprintf (qstr::arena_budget_director_on_seed_g, seed));
	// precache_model("maps/b_bh10.bsp");
	bi::precache_model (qstr::maps_b_bh10_bsp);
	// precache_model("maps/b_bh100.bsp");
	bi::precache_model (qstr::maps_b_bh100_bsp);
	// precache_model("maps/b_shell0.bsp");
	bi::precache_model (qstr::maps_b_shell0_bsp);
	// precache_model("progs/quaddama.mdl");
	bi::precache_model (qstr::progs_quaddama_mdl);
	// precache_model("progs/invisibl.mdl");
	bi::precache_model (qstr::progs_invisibl_mdl);
	// precache_model("progs/invulner.mdl");
	bi::precache_model (qstr::progs_invulner_mdl);
	// precache_sound("items/r_item1.wav");
	bi::precache_sound (qstr::items_r_item1_wav);
	// precache_sound("items/r_item2.wav");
	bi::precache_sound (qstr::items_r_item2_wav);
	// precache_sound("items/damage.wav");
	bi::precache_sound (qstr::items_damage_wav);
	// precache_sound("items/damage2.wav");
	bi::precache_sound (qstr::items_damage2_wav);
	// precache_sound("items/damage3.wav");
	bi::precache_sound (qstr::items_damage3_wav);
	// precache_sound("items/inv1.wav");
	bi::precache_sound (qstr::items_inv1_wav);
	// precache_sound("items/inv2.wav");
	bi::precache_sound (qstr::items_inv2_wav);
	// precache_sound("items/inv3.wav");
	bi::precache_sound (qstr::items_inv3_wav);
	// precache_sound("items/protect.wav");
	bi::precache_sound (qstr::items_protect_wav);
	// precache_sound("items/protect2.wav");
	bi::precache_sound (qstr::items_protect2_wav);
	// precache_sound("items/protect3.wav");
	bi::precache_sound (qstr::items_protect3_wav);
	// precache_sound("weapons/lock4.wav");
	bi::precache_sound (qstr::weapons_lock4_wav);
	// }
}

// vr_arena_director.qc:110
float VR_ARENA_DirMask (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirMask);
	float mask, need, i;
	// float mask = 3;
	mask = 3.0f;
	// float need = clamp(n, 2, 10) - 2;
	need = qc::clamp (n, 2.0f, 10.0f) - 2.0f;
	// for(i = 2; i < 10 && need > 0; i++)
	i = 2.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i < 10.0f) && (need > 0.0f)))
			break;
		// if(VR_ARENA_Rand() * (10 - i) < need)
		if ((qc::VR_ARENA_Rand () * (10.0f - i)) < need)
		{
			// mask = mask | VR_AgArmor_Bit(i);
			mask = (float)((int)mask | (int)qc::VR_AgArmor_Bit (i));
			// need = need - 1;
			need = need - 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return mask;
	return mask;
}

// A wave's plan made ready for arenadirget and arenadirname: one still to come for the players in the game now, the one
// under way as it was planned (0), whoever has come or gone since.
void VR_ARENA_DirAsk (float xWave)
{
	QCPP_VM ();
	bi::arenadirplan (xWave, xWave > G->ar_wave ? qc::VR_ARENA_Players () : 0.0f);
}

// vr_arena_director.qc:127
void VR_ARENA_DirPlan (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirPlan);
	float n, i, kind, row, gun, j, row2, am, gun2, arm, t0;
	// VR_ARENA_SeedWaves(xWave + 3000); // (a run row's gun and the plates: their own stream)
	qc::VR_ARENA_SeedWaves (xWave + 3000.0f);
	// ar_plan_n = 0;
	G->ar_plan_n = 0.0f;
	// ar_trickle_n = 0;
	G->ar_trickle_n = 0.0f;
	// float n = arenadirplan(xWave); (for the players in the game now: vr_arena_coop.cpp)
	n = bi::arenadirplan (xWave, qc::VR_ARENA_Players ());
	// for(i = 0; i < n && ar_plan_n < AR_PLAN_MAX; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i < n) && (G->ar_plan_n < 40.0f)))
			break;
		// float kind = arenadirget(0, i, AR_DF_KIND);
		kind = bi::arenadirget (0.0f, i, G->cVR_OffHand);
		// float row = arenadirget(0, i, AR_DF_ROW);
		row = bi::arenadirget (0.0f, i, G->TRUE_);
		// float gun = 0;
		gun = 0.0f;
		// if(row >= 0) { gun = VR_ARENA_GunDeal(row); }
		if (row >= 0.0f)
		{
			gun = qc::VR_ARENA_GunDeal (row);
			// else if(row == -1) { gun = AR_FIST; }
		}
		else if (row == -1.0f)
		{
			gun = G->MGH_HORDE_SQUAD_CAT_ERROR_;
		}
		// float j = ar_plan_n;
		j = G->ar_plan_n;
		// VR_ARENA_PlanAdd(kind, gun, arenadirget(0, i, AR_DF_BOSS));
		qc::VR_ARENA_PlanAdd (kind, gun, bi::arenadirget (0.0f, i, G->QVR_HS_RIGHT_HIP_HOLSTER_));
		// float row2 = arenadirget(0, i, AR_DF_ROW2);
		row2 = bi::arenadirget (0.0f, i, G->VR_ATT_DAGGER_);
		// float am = VR_ARENA_ArmedRow(kind);
		am = qc::VR_ARENA_ArmedRow (kind);
		// if(row2 >= 0 && gun > 0 && am >= 0)
		t0 = (row2 >= 0.0f) && (gun > 0.0f);
		if (t0 && (am >= 0.0f))
		{
			// float gun2 = VR_ARENA_GunDeal(row2);
			gun2 = qc::VR_ARENA_GunDeal (row2);
			// if(VR_AM_UiPairs(VR_AM_UiWeapon(am, gun), VR_AM_UiWeapon(am, gun2))) { ar_plan_gun2[j] = gun2; }
			t0 = qc::VR_AM_UiWeapon (am, gun);
			F (OFS_RETURN) = qc::VR_AM_UiWeapon (am, gun2);
			t0 = qc::VR_AM_UiPairs (t0, F (OFS_RETURN)) != 0.0f;
			if (QI (t0))
			{
				qc::ArraySet_ar_plan_gun2 (j, gun2);
			}
			// float arm = arenadirget(0, i, AR_DF_ARMOUR);
		}
		arm = bi::arenadirget (0.0f, i, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if(arm > 0 && VR_ARENA_ArmsHumanoid(kind))
		t0 = arm > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_ARENA_ArmsHumanoid (kind);
		}
		if (t0 && F (OFS_RETURN))
		{
			// ar_plan_armour[j] = arm;
			qc::ArraySet_ar_plan_armour (j, arm);
			// ar_plan_amask[j] = VR_ARENA_DirMask(arenadirget(0, i, AR_DF_PLATES));
			qc::ArraySet_ar_plan_amask (j, qc::VR_ARENA_DirMask (bi::arenadirget (0.0f, i, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)));
		}
		// }
		i = i + 1.0f;
	}
	// ar_dir_threat = max(1, arenadirget(1, 0, AR_DW_SPENT));
	G->ar_dir_threat = qbi::max_ (1.0f, bi::arenadirget (1.0f, 0.0f, G->VR_ATT_DAGGER_));
	// }
}

// vr_arena_director.qc:161
game::Str VR_ARENA_DirTheme (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirTheme);
	// if(!VR_ARENA_DirOn() || cvar_hget(cvarh_vr_arena_theme_banner) == 0) { return ""; }
	if (!qc::VR_ARENA_DirOn () || qbi::cvar_hget (G->cvarh_vr_arena_theme_banner) == 0.0f)
	{
		return qstr::empty;
	}
	// arenadirplan(xWave);
	qc::VR_ARENA_DirAsk (xWave);
	// return arenadirname(0, 0);
	return bi::arenadirname (0.0f, 0.0f);
}

// vr_arena_director.qc:169
void VR_ARENA_DirWaveStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirWaveStart);
	float ternary, t0;
	// ar_pool = clamp(cvar_hget(cvarh_vr_arena_alive_cap), 1, AR_PLAN_MAX); // (a safety cap, not the pacing)
	// (each further player: more of them -- vr_arena_coop.cpp)
	t0 = qc::clamp (qbi::cvar_hget (G->cvarh_vr_arena_alive_cap), 1.0f, 40.0f);
	G->ar_pool = qbi::min_ (qc::VR_ARENA_SkillWhole (t0 * qc::VR_ARENA_Crowd (qvr::vr_arena_coop_foes.value)), 40.0f);
	// ar_burst_left = 0;
	G->ar_burst_left = 0.0f;
	// ar_dir_last = time - 1000;
	G->ar_dir_last = G->time - 1000.0f;
	// ar_dir_gap = 0;
	G->ar_dir_gap = 0.0f;
	// ar_dir_warn_at = 0;
	G->ar_dir_warn_at = 0.0f;
	// ar_dir_quick = 0;
	G->ar_dir_quick = 0.0f;
	// ar_dir_quick_pts = 0;
	G->ar_dir_quick_pts = 0.0f;
	// ar_dir_groups = 0;
	G->ar_dir_groups = 0.0f;
	// ar_dir_surged = 0;
	G->ar_dir_surged = 0.0f;
	// ar_dir_group_max = 0;
	G->ar_dir_group_max = 0.0f;
	// ar_dir_hp0 = p ? max(1, p.health + 0.5 * p.armorvalue) : 100; (the living player in most need)
	t0 = qc::VR_ARENA_LowestHealth (0.5f);
	ternary = t0 > 0.0f ? qbi::max_ (1.0f, t0) : 100.0f;
	G->ar_dir_hp0 = ternary;
	// }
}

// vr_arena_director.qc:186
float VR_ARENA_DirThreatUp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirThreatUp);
	float up;
	int e;
	// float up = 0;
	up = 0.0f;
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0 && e.ar_slot == ar_wave) { up = up + e.ar_cost; }
		if (E (e)->health > 0.0f && E (e)->ar_slot == G->ar_wave)
		{
			up = up + E (e)->ar_cost;
		}
		// e = findflags(e, ar_slot, ar_wave);
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// }
	// return up;
	return up;
}

// vr_arena_director.qc:199
float VR_ARENA_DirStretch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirStretch);
	float share, s, t0;
	// float share = VR_ARENA_DirThreatUp() / max(1, ar_dir_threat);
	t0 = qc::VR_ARENA_DirThreatUp ();
	share = t0 / qbi::max_ (1.0f, G->ar_dir_threat);
	// float s = 1 + arenadirget(1, 0, AR_DW_STRETCH) * share;
	t0 = bi::arenadirget (1.0f, 0.0f, G->AID_PLASMA_) * share;
	s = 1.0f + t0;
	// if(share > arenadirget(1, 0, AR_DW_SOFT)) { s = s * 2; }
	t0 = share > bi::arenadirget (1.0f, 0.0f, G->FL_CLIENT_);
	if (QI (t0))
	{
		s = s * 2.0f;
	}
	// return s;
	return s;
}

// vr_arena_director.qc:210
void VR_ARENA_DirGroupDone (float xN)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirGroupDone);
	float t0, t1;
	// ar_dir_last = time;
	G->ar_dir_last = G->time;
	// ar_dir_gap = VR_ARENA_SkillTime(arenadirget(1, 0, AR_DW_GAP), AR_TICK) * (0.8 + 0.4 * VR_ARENA_Rand()) *
	F (OFS_PARM0) = bi::arenadirget (1.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL (695390, 2, qct::VR_ARENA_SkillTime);
	t0 = F (OFS_RETURN);
	t1 = 0.400000006f * qc::VR_ARENA_Rand ();
	t0 = t0 * (0.800000012f + t1);
	// max(1, ar_dir_group_cost / max(1, arenadirget(1, 0, AR_DW_GAPREF)));
	bi::arenadirget (1.0f, 0.0f, G->VR_GRAB_AMMO_POUCH_);
	G->ar_dir_gap = t0 * qbi::max_ (1.0f, G->ar_dir_group_cost / qbi::max_ (1.0f, F (OFS_RETURN)));
	// ar_dir_group_cost = 0;
	G->ar_dir_group_cost = 0.0f;
	// ar_dir_sectors = 0;
	G->ar_dir_sectors = 0.0f;
	// ar_dir_groups = ar_dir_groups + 1;
	G->ar_dir_groups = G->ar_dir_groups + 1.0f;
	// ar_dir_group_max = max(ar_dir_group_max, xN);
	G->ar_dir_group_max = qbi::max_ (G->ar_dir_group_max, xN);
	// ar_dir_gap, VR_ARENA_DirStretch(), VR_ARENA_DirThreatUp(), ar_dir_threat));
	t0 = qc::VR_ARENA_DirStretch ();
	F (OFS_RETURN) = qc::VR_ARENA_DirThreatUp ();
	bi::dprint (
	    bi::sprintf (qstr::arena_group_g_of_g_foes, G->ar_dir_groups, xN, G->ar_dir_gap, t0, F (OFS_RETURN), G->ar_dir_threat));
	// }
}

// vr_arena_director.qc:225
float VR_ARENA_DirSector (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirSector);
	float yaw, s, bit, k, t0;
	int p;
	// if(!ar_dir_spread) { return TRUE; }
	if (!QI (G->ar_dir_spread))
	{
		return G->TRUE_;
	}
	// (the group's own target)
	p = qc::VR_ARENA_Target ().ofs ();
	// if(p == world) { return TRUE; }
	if (p == G->world.ofs ())
	{
		return G->TRUE_;
	}
	// float yaw = anglemod(vectoyaw(xAt - p.origin) - p.v_angle_y + 30);
	yaw = bi::anglemod ((bi::vectoyaw (xAt - E (p)->origin) - E (p)->v_angle.y) + 30.0f);
	// float s = floor(yaw / 60);
	s = qbi::floor (yaw / 60.0f);
	// float bit = 1;
	bit = 1.0f;
	// for(k = 0; k < s; k++) { bit = bit * 2; }
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < s))
			break;
		bit = bit * 2.0f;
		k = k + 1.0f;
	}
	// if(ar_dir_sectors & bit) { return FALSE; }
	if ((float)((int)G->ar_dir_sectors & (int)bit) != 0.0f)
	{
		return 0.0f;
	}
	// if(ar_dir_ambush && !(ar_dir_sectors & (4 | 8 | 16)) && (s < 2 || s > 4)) { return FALSE; }
	t0 = G->ar_dir_ambush != 0.0f;
	if (QI (t0))
	{
		t0 = !(float)((int)G->ar_dir_sectors & (int)28.0f);
	}
	if ((G->ar_dir_ambush && t0) && ((s < 2.0f) || (s > 4.0f)))
	{
		return 0.0f;
	}
	// ar_dir_sectors = ar_dir_sectors | bit;
	G->ar_dir_sectors = (float)((int)G->ar_dir_sectors | (int)bit);
	// return TRUE;
	return G->TRUE_;
}

// vr_arena_director.qc:242
float VR_ARENA_DirSameGroup (float i, float xBoss, float xSurge)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirSameGroup);
	float t0;
	// if(xBoss) { return ar_plan_boss[i] > 0; }
	if (xBoss != 0.0f)
	{
		t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f;
		return t0;
	}
	// return arenadirget(0, i, AR_DF_SURGE) == xSurge;
	t0 = bi::arenadirget (0.0f, i, G->AID_PLASMA_) == xSurge;
	return t0;
}

// vr_arena_director.qc:249
float VR_ARENA_DirCadence (float xAlive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirCadence);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float cap, i, boss, surge, n, warn, ambush, gmin, g_, t0;
	int say, p;
	// if(ar_plan_left <= 0) { return xAlive; }
	if (G->ar_plan_left <= 0.0f)
	{
		return xAlive;
	}
	// float cap = ar_pool;
	cap = G->ar_pool;
	// float i = ar_plan_n - ar_plan_left;
	i = G->ar_plan_n - G->ar_plan_left;
	// float boss = (ar_plan_boss[i] > 0);
	boss = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f;
	// float surge = arenadirget(0, i, AR_DF_SURGE);
	surge = bi::arenadirget (0.0f, i, G->AID_PLASMA_);
	// float n = 0;
	n = 0.0f;
	// if(ar_dir_warn_at > 0)
	if (G->ar_dir_warn_at > 0.0f)
	{
		// if(time < ar_dir_warn_at) { return xAlive; }
		if (G->time < G->ar_dir_warn_at)
		{
			return xAlive;
		}
		// ar_dir_warn_at = 0;
		G->ar_dir_warn_at = 0.0f;
		// ar_dir_spread = (boss == 0);
		G->ar_dir_spread = boss == 0.0f;
		// ar_dir_ambush = ((boss == 0) && (arenadirget(1, 0, AR_DW_AMBUSH) != 0));
		t0 = boss == 0.0f;
		if (QI (t0))
		{
			t1 = bi::arenadirget (1.0f, 0.0f, G->VR_GRAB_GRENADE_POUCH_) != 0.0f;
		}
		G->ar_dir_ambush = t0 && t1;
		// while(ar_plan_left > 0 && xAlive < cap)
		for (;;)
		{
			frame.loop ();
			if (!((G->ar_plan_left > 0.0f) && (xAlive < cap)))
				break;
			// i = ar_plan_n - ar_plan_left;
			i = G->ar_plan_n - G->ar_plan_left;
			// if(!VR_ARENA_DirSameGroup(i, boss, surge)) { break; }
			t0 = qc::VR_ARENA_DirSameGroup (i, boss, surge);
			if (!QI (t0))
			{
				break;
			}
			// if(!VR_ARENA_SpawnNext()) { break; }
			t0 = qc::VR_ARENA_SpawnNext ();
			if (!QI (t0))
			{
				break;
			}
			// ar_dir_group_cost = ar_dir_group_cost + arenadirget(0, i, AR_DF_COST);
			bi::arenadirget (0.0f, i, G->FL_CLIENT_);
			G->ar_dir_group_cost = G->ar_dir_group_cost + F (OFS_RETURN);
			// xAlive = xAlive + 1;
			xAlive = xAlive + 1.0f;
			// n = n + 1;
			n = n + 1.0f;
		}
		// }
		// ar_dir_spread = 0;
		G->ar_dir_spread = 0.0f;
		// ar_dir_ambush = 0;
		G->ar_dir_ambush = 0.0f;
		// if((n > 0) && (boss == 0)) { ar_dir_surged = ar_dir_surged + 1; }
		if ((n > 0.0f) && (boss == 0.0f))
		{
			G->ar_dir_surged = G->ar_dir_surged + 1.0f;
		}
		// i = ar_plan_n - ar_plan_left;
		i = G->ar_plan_n - G->ar_plan_left;
		// if(ar_plan_left > 0 && VR_ARENA_DirSameGroup(i, boss, surge))
		t0 = G->ar_plan_left > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_ARENA_DirSameGroup (i, boss, surge);
		}
		if (t0 && F (OFS_RETURN))
		{
			// ar_dir_warn_at = time + AR_TICK; // (the rest of it a beat later: the cap, a place not free)
			G->ar_dir_warn_at = G->time + G->cVR_Forcegrab_AfterFoe;
		}
		// if(n > 0) { VR_ARENA_DirGroupDone(n); }
		if (n > 0.0f)
		{
			qc::VR_ARENA_DirGroupDone (n);
		}
		// return xAlive;
		return xAlive;
	}
	// if(time < ar_dir_last + ar_dir_gap * VR_ARENA_DirStretch()) { return xAlive; }
	F (OFS_RETURN) = qc::VR_ARENA_DirStretch ();
	if (G->time < (G->ar_dir_last + (G->ar_dir_gap * F (OFS_RETURN))))
	{
		return xAlive;
	}
	// if(boss || (surge > 0))
	if (boss || (surge > 0.0f))
	{
		// float warn = AR_BOSS_WARN;
		warn = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// if(!boss) { warn = arenadirget(1, 0, AR_DW_WARN); }
		if (!QI (boss))
		{
			warn = bi::arenadirget (1.0f, 0.0f, G->IID_HORN_OF_CONJURING_);
		}
		// if(boss) { VR_ARENA_ShowAll(sprintf("A BOSS IS COMING\n\n%s\n", VR_ARENA_BossName(ar_wave)), AR_BOSS_WARN); }
		if (boss != 0.0f)
		{
			I (OFS_RETURN) = qc::VR_ARENA_BossName (G->ar_wave).id ();
			F (OFS_PARM0) = bi::sprintf (qstr::a_boss_is_coming_nl_nl, F (OFS_RETURN)).bits ();
			F (OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			QCPP_CALL (695585, 2, qct::VR_ARENA_ShowAll);
			// else
			// float ambush = (arenadirget(1, 0, AR_DW_AMBUSH) != 0);
		}
		else
		{
			ambush = bi::arenadirget (1.0f, 0.0f, G->VR_GRAB_GRENADE_POUCH_) != 0.0f;
			// string say = "SURGE!\n\nthey come from all sides\n";
			say = qstr::surge_nl_nl_they_come_from.id ();
			// if(ambush) { say = "AMBUSH!\n\nbehind you\n"; } (vr_arena_coop.cpp: behind whom)
			// VR_ARENA_ShowAll(say, max(1, warn));
			if (ambush != 0.0f)
			{
				qc::VR_ARENA_AmbushSay (qbi::max_ (1.0f, warn));
			}
			else
			{
				qc::VR_ARENA_ShowAll (game::Str (say), qbi::max_ (1.0f, warn));
			}
			// entity p = VR_Player();
			p = bi::find (G->world, fld::classname, qstr::player).ofs ();
			// while(p) { sound_pitch(p, CHAN_AUTO, AR_BEEP_GO, 1, ATTN_NONE, 60); p = VR_NextPlayer(p); }
			for (;;)
			{
				frame.loop ();
				if (!p)
					break;
				qc::sound_pitch (Ent (p), G->cVR_OffHand, game::Str (G->AR_BEEP_GO_), 1.0f, G->cVR_OffHand, 60.0f);
				p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
			}
			// ar_dir_warn_at = time + max(AR_TICK, warn);
		}
		G->ar_dir_warn_at = G->time + qbi::max_ (G->cVR_Forcegrab_AfterFoe, warn);
		// return xAlive;
		return xAlive;
	}
	// float gmin = arenadirget(1, 0, AR_DW_GMIN);
	gmin = bi::arenadirget (1.0f, 0.0f, G->AID_LAVA_NAILS_);
	// float g = gmin + floor(VR_ARENA_Rand() * (arenadirget(1, 0, AR_DW_GMAX) - gmin + 1));
	F (OFS_RETURN) = qc::VR_ARENA_Rand ();
	t0 = F (OFS_RETURN);
	t1 = bi::arenadirget (1.0f, 0.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_) - gmin;
	g_ = gmin + qbi::floor (t0 * (t1 + 1.0f));
	// ar_dir_spread = ((arenadirget(1, 0, AR_DW_SPREAD) != 0) && (g > 1));
	t0 = bi::arenadirget (1.0f, 0.0f, G->QVR_HS_RIGHT_UPPER_HOLSTER_) != 0.0f;
	G->ar_dir_spread = t0 && (g_ > 1.0f);
	// while(n < g && ar_plan_left > 0 && xAlive < cap)
	for (;;)
	{
		frame.loop ();
		t0 = (n < g_) && (G->ar_plan_left > 0.0f);
		if (!(t0 && (xAlive < cap)))
			break;
		// i = ar_plan_n - ar_plan_left;
		i = G->ar_plan_n - G->ar_plan_left;
		// if(ar_plan_boss[i] || (arenadirget(0, i, AR_DF_SURGE) > 0)) { break; }
		t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN));
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			t1 = bi::arenadirget (0.0f, i, G->AID_PLASMA_) > 0.0f;
		}
		if (t0 || t1)
		{
			break;
		}
		// if(!VR_ARENA_SpawnNext()) { break; }
		t0 = qc::VR_ARENA_SpawnNext ();
		if (!QI (t0))
		{
			break;
		}
		// ar_dir_group_cost = ar_dir_group_cost + arenadirget(0, i, AR_DF_COST);
		bi::arenadirget (0.0f, i, G->FL_CLIENT_);
		G->ar_dir_group_cost = G->ar_dir_group_cost + F (OFS_RETURN);
		// xAlive = xAlive + 1;
		xAlive = xAlive + 1.0f;
		// n = n + 1;
		n = n + 1.0f;
	}
	// }
	// ar_dir_spread = 0;
	G->ar_dir_spread = 0.0f;
	// if(n > 0) { VR_ARENA_DirGroupDone(n); }
	if (n > 0.0f)
	{
		qc::VR_ARENA_DirGroupDone (n);
	}
	// return xAlive;
	return xAlive;
}

// vr_arena_director.qc:325
float VR_ARENA_DirWorth (Ent xFoe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirWorth);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float worth, more, t0;
	// float worth = VR_ARENA_SkillWorth(VR_ARENA_Opt_ScoreKill() * xFoe.ar_cost / 8);
	F (OFS_RETURN) = qc::VR_ARENA_Opt_ScoreKill ();
	worth = qc::VR_ARENA_SkillWorth ((F (OFS_RETURN) * E (xFoe)->ar_cost) / 8.0f);
	// if(cvar_hget(cvarh_vr_arena_quick_kill) != 0 && time - xFoe.ar_born <= arenadirget(1, 0, AR_DW_QTIME))
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_quick_kill) != 0.0f;
	if (QI (t0))
	{
		t1 = G->time - E (xFoe)->ar_born;
		t1 = t1 <= bi::arenadirget (1.0f, 0.0f, G->IID_WETSUIT_);
	}
	if (t0 && t1)
	{
		// float more = VR_ARENA_SkillWhole(worth * arenadirget(1, 0, AR_DW_QPAY));
		more = qc::VR_ARENA_SkillWhole (worth * bi::arenadirget (1.0f, 0.0f, G->IID_EMPATHY_SHIELDS_));
		// ar_dir_quick = ar_dir_quick + 1;
		G->ar_dir_quick = G->ar_dir_quick + 1.0f;
		// ar_dir_quick_pts = ar_dir_quick_pts + more;
		G->ar_dir_quick_pts = G->ar_dir_quick_pts + more;
		// worth = worth + more;
		worth = worth + more;
		// dprint(sprintf("arena: quick kill %.1f s after it came in: +%g\n", time - xFoe.ar_born, more));
		bi::dprint (bi::sprintf (qstr::arena_quick_kill_1f_s_after, G->time - E (xFoe)->ar_born, more));
	}
	// return worth;
	return worth;
}

// vr_arena_director.qc:340
game::Str VR_ARENA_DirClearLine ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirClearLine);
	bool t0;
	// if(!VR_ARENA_DirOn() || ar_dir_quick <= 0) { return ""; }
	t0 = !qc::VR_ARENA_DirOn ();
	if (t0 || (G->ar_dir_quick <= 0.0f))
	{
		return qstr::empty;
	}
	// return sprintf("%g quick kills: +%g\n", ar_dir_quick, ar_dir_quick_pts);
	return bi::sprintf (qstr::g_quick_kills_g_nl, G->ar_dir_quick, G->ar_dir_quick_pts);
}

// vr_arena_director.qc:347
float VR_ARENA_DirDropWhat (float xCode)
{
	const FnFrame frame (fnum::VR_ARENA_DirDropWhat);
	// if(xCode == 1) { return 5; }  // a small medkit
	if (xCode == 1.0f)
	{
		return 5.0f;
	}
	// if(xCode == 2) { return 1; }  // a medkit
	if (xCode == 2.0f)
	{
		return 1.0f;
	}
	// if(xCode == 3) { return 6; }  // a megahealth
	if (xCode == 3.0f)
	{
		return 6.0f;
	}
	// if(xCode == 4) { return 4; }  // a shard
	if (xCode == 4.0f)
	{
		return 4.0f;
	}
	// if(xCode == 5) { return 2; }  // green
	if (xCode == 5.0f)
	{
		return 2.0f;
	}
	// if(xCode == 6) { return 3; }  // yellow
	if (xCode == 6.0f)
	{
		return 3.0f;
	}
	// if(xCode == 7) { return 7; }  // red
	if (xCode == 7.0f)
	{
		return 7.0f;
	}
	// if(xCode == 8) { return 8; }  // ammo
	if (xCode == 8.0f)
	{
		return 8.0f;
	}
	// if(xCode == 9) { return 9; }  // quad
	if (xCode == 9.0f)
	{
		return 9.0f;
	}
	// if(xCode == 10) { return 10; } // ring
	if (xCode == 10.0f)
	{
		return 10.0f;
	}
	// return 11;                    // pent
	return 11.0f;
}

// vr_arena_director.qc:362
void VR_ARENA_DirDrops (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DirDrops);
	float hp, dom, n, i, code, what, ternary_77512, t0;
	glm::vec3 at;
	// (the living player in most need, by health and by health and armour against the wave's start)
	t0 = qc::VR_ARENA_LowestHealth (0.0f);
	hp = t0 > 0.0f ? qc::clamp (t0 / 100.0f, 0.0f, 1.0f) : 0.5f;
	t0 = qc::VR_ARENA_LowestHealth (0.5f);
	dom = t0 > 0.0f ? qc::clamp (t0 / qbi::max_ (1.0f, G->ar_dir_hp0), 0.0f, 1.0f) : 0.5f;
	// float n = arenadirsupply(xWave, ar_dir_threat, hp, dom);
	n = bi::arenadirsupply (xWave, G->ar_dir_threat, hp, dom);
	// ar_drop_health = 0;
	G->ar_drop_health = 0.0f;
	// ar_drop_armour = 0;
	G->ar_drop_armour = 0.0f;
	// ar_drop_armour_kind = 0;
	G->ar_drop_armour_kind = 0.0f;
	// ar_drop_shards = 0;
	G->ar_drop_shards = 0.0f;
	// ar_dir_drop_power = 0;
	G->ar_dir_drop_power = 0.0f;
	// ar_dir_drop_mega = 0;
	G->ar_dir_drop_mega = 0.0f;
	// ar_dir_drop_ammo = 0;
	G->ar_dir_drop_ammo = 0.0f;
	// VR_ARENA_ScatterBegin(xWave);
	qc::VR_ARENA_ScatterBegin (xWave);
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// float code = arenadirget(2, i, 0);
		code = bi::arenadirget (2.0f, i, 0.0f);
		// float what = VR_ARENA_DirDropWhat(code);
		what = qc::VR_ARENA_DirDropWhat (code);
		// vector at = VR_ARENA_DropPlace(i);
		at = qc::VR_ARENA_DropPlace (i);
		// if(!ar_place_ok) { dprint(sprintf("arena: no free place for supply %g\n", code)); continue; }
		if (!QI (G->ar_place_ok))
		{
			bi::dprint (bi::sprintf (qstr::arena_no_free_place_for_supply, code));
			// if(!VR_ARENA_SpawnDrop(what, at)) { continue; }
		}
		else
		{
			t0 = qc::VR_ARENA_SpawnDrop (what, at).bits ();
			if (!QI (t0))
			{
				// if(what == 1 || what == 5) { ar_drop_health = ar_drop_health + 1; }
			}
			else if ((what == 1.0f) || (what == 5.0f))
			{
				G->ar_drop_health = G->ar_drop_health + 1.0f;
				// else if(what == 4) { ar_drop_shards = ar_drop_shards + 1; }
			}
			else if (what == 4.0f)
			{
				G->ar_drop_shards = G->ar_drop_shards + 1.0f;
				// else if(what == 2 || what == 3 || what == 7) { ar_drop_armour = 1; ar_drop_armour_kind = what == 7 ? 4 : what; }
			}
			else
			{
				t0 = (what == 2.0f) || (what == 3.0f);
				if (t0 || (what == 7.0f))
				{
					G->ar_drop_armour = 1.0f;
					if (what == 7.0f)
					{
						ternary_77512 = 4.0f;
					}
					else
					{
						ternary_77512 = what;
					}
					G->ar_drop_armour_kind = ternary_77512;
					// else if(what == 6) { ar_dir_drop_mega = ar_dir_drop_mega + 1; }
				}
				else if (what == 6.0f)
				{
					G->ar_dir_drop_mega = G->ar_dir_drop_mega + 1.0f;
					// else if(what == 8) { ar_dir_drop_ammo = ar_dir_drop_ammo + 1; }
				}
				else if (what == 8.0f)
				{
					G->ar_dir_drop_ammo = G->ar_dir_drop_ammo + 1.0f;
					// else { ar_dir_drop_power = what; }
				}
				else
				{
					G->ar_dir_drop_power = what;
					// }
				}
			}
		}
		i = i + 1.0f;
	}
	// ar_drop_health, ar_drop_armour_kind, ar_drop_shards));
	bi::dprint (
	    bi::sprintf (qstr::arena_supplies_wave_g_hp_2f, xWave, hp, dom, G->ar_drop_health, G->ar_drop_armour_kind, G->ar_drop_shards));
	// dprint(sprintf("%g mega, %g ammo, power %g\n", ar_dir_drop_mega, ar_dir_drop_ammo, ar_dir_drop_power));
	bi::dprint (bi::sprintf (qstr::g_mega_g_ammo_power_g, G->ar_dir_drop_mega, G->ar_dir_drop_ammo, G->ar_dir_drop_power));
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ARENA_DirOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirOn ();
}
void VR_ARENA_DirStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_DirStart ();
	QCPP_DONEG ();
}
void VR_ARENA_DirMask ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirMask (F (OFS_PARM0));
}
void VR_ARENA_DirPlan ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_DirPlan (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_DirTheme ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_DirTheme (F (OFS_PARM0)).id ();
}
void VR_ARENA_DirWaveStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_DirWaveStart ();
	QCPP_DONEG ();
}
void VR_ARENA_DirThreatUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirThreatUp ();
}
void VR_ARENA_DirStretch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirStretch ();
}
void VR_ARENA_DirGroupDone ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_DirGroupDone (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_DirSector ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirSector (QV (OFS_PARM0));
}
void VR_ARENA_DirSameGroup ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirSameGroup (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_ARENA_DirCadence ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirCadence (F (OFS_PARM0));
}
void VR_ARENA_DirWorth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirWorth (Ent (I (OFS_PARM0)));
}
void VR_ARENA_DirClearLine ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_DirClearLine ().id ();
}
void VR_ARENA_DirDropWhat ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_DirDropWhat (F (OFS_PARM0));
}
void VR_ARENA_DirDrops ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_DirDrops (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
