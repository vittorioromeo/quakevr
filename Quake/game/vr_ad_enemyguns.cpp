// vr_ad_enemyguns.cpp -- the game code of QuakeC's vr_ad_enemyguns.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ad_enemyguns.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_dmgflags.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int weapon = 50;
constexpr int nextthink = 46;
constexpr int classname = 28;
constexpr int punchangle_x = 25;
constexpr int cnt = 519;
constexpr int attack_finished = 475;
constexpr int vr_fueltank_burstat = 3959;
constexpr int angles_y = 20;
constexpr int velocity_z = 18;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ADGun_ForClass = 19591;
constexpr int VR_ADGun_Ensure = 19592;
constexpr int VR_ADGun_Prepare = 19593;
constexpr int AD_WeaponsOnDemand = 19594;
constexpr int VR_ADGun_Placed = 19595;
constexpr int VR_ADGun_LegacyModel = 19596;
constexpr int VR_ADGun_LegacyId = 19597;
constexpr int VR_ADGun_LegacyIds = 19598;
constexpr int VR_ADGun_LegacyWorld = 19599;
constexpr int VR_ADGun_EnsureCarried = 19600;
constexpr int VR_ADGun_Drop = 19601;
constexpr int VR_FuelTank_Fuelled = 19602;
constexpr int VR_FuelTank_Is = 19603;
constexpr int VR_FuelTank_Hush = 19604;
constexpr int VR_FuelTank_Of = 19605;
constexpr int VR_FuelTank_Gun = 19606;
constexpr int VR_FuelTank_WornGun = 19607;
constexpr int VR_FuelTank_ImpactFix = 19608;
constexpr int VR_FuelTank_Think = 19609;
constexpr int VR_FuelTank_Pain = 19610;
constexpr int VR_FuelTank_Impact = 19611;
constexpr int VR_FuelTank_Attach = 19612;
constexpr int VR_FuelTank_Frame = 19613;
constexpr int VR_FuelTank_FreeThink = 19614;
constexpr int VR_HoseCut_Cut = 19615;
constexpr int VR_HoseCut_Ribs = 19616;
constexpr int VR_HoseCut_Melee = 19617;
constexpr int VR_ADGun_LimbCut = 19618;
constexpr int VR_ADGun_FreddieGibbed = 19619;
constexpr int VR_ADGun_FireRocket = 19620;
constexpr int VR_ADGun_FireGrenade = 19621;
constexpr int VR_ADGun_IsElectric = 19622;
constexpr int VR_ADGun_BlastPush = 19623;
constexpr int VR_ADGun_BoltFx = 19624;
constexpr int VR_ADGun_BoltShock = 19625;
constexpr int VR_ADGun_PlasmaTouch = 19626;
constexpr int VR_ADGun_FirePlasma = 19627;
constexpr int VR_ADGun_BoltTouch = 19628;
constexpr int VR_ADGun_FireCrossbow = 19629;
constexpr int VR_ADGun_FireDefender = 19630;
constexpr int VR_ADGun_PoisonThink = 19631;
constexpr int VR_ADGun_Poison = 19632;
constexpr int VR_TankField_Strength = 19633;
constexpr int VR_TankField_Reach = 19634;
constexpr int VR_TankField_Loop = 19635;
constexpr int VR_TankField_Unwhoosh = 19636;
constexpr int VR_TankField_Damage = 19637;
constexpr int VR_TankField_Spot = 19638;
constexpr int VR_TankField_SomeOf = 19639;
constexpr int VR_TankField_Look = 19640;
constexpr int VR_TankFlame_Think = 19641;
constexpr int VR_TankField_Flames = 19642;
constexpr int VR_TankField_Think = 19643;
constexpr int VR_TankField_Make = 19644;
constexpr int VR_FuelTank_Burst = 19645;
constexpr int VR_FuelTank_BurstNow = 19646;
constexpr int VR_ADGun_StreamFx = 19647;
constexpr int VR_ADGun_StreamMuzzle = 19648;
constexpr int VR_ADGun_FlameDoused = 19649;
constexpr int VR_ADGun_FlameScorch = 19650;
constexpr int VR_ADGun_FlameThink = 19651;
constexpr int VR_ADGun_FlameTouch = 19652;
constexpr int VR_ADGun_GetStream = 19653;
constexpr int VR_ADGun_SetStream = 19654;
constexpr int VR_ADGun_FlameLife = 19655;
constexpr int VR_ADGun_FireFlame = 19656;
constexpr int VR_ADGun_MonsterStreamEnd = 19657;
constexpr int VR_ADGun_Frame = 19658;
constexpr int VR_ADGun_Attack = 19659;
constexpr int VR_ADWeapons_Make = 19660;
constexpr int VR_ADWeapons_Take = 19661;
constexpr int VR_ADWeapons_Rounds = 19662;
constexpr int VR_ADWeapons_Fire = 19663;
constexpr int VR_ADWeapons_Report = 19664;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm adgun_a_flame_s_s_into {70655}; // "adgun: a flame (%s's) into water at %v: put out\n"
constexpr game::StrImm adgun_a_flame_s_s_scorches {70656}; // "adgun: a flame (%s's) scorches at %v\n"
constexpr game::StrImm adgun_a_s_tank_bursts_at {70648}; // "adgun: a %s tank bursts at %v (%s): fuel %g of %g, reach ..."
constexpr game::StrImm adgun_a_tank_at_v_goes {70615}; // "adgun: a tank at %v goes with its gun\n"
constexpr game::StrImm adgun_a_tank_bursts_empty_at {70644}; // "adgun: a tank bursts empty at %v (%s)\n"
constexpr game::StrImm adgun_a_tank_s_s_field {70640}; // "adgun: a tank's %s field at %v gone after %.1f s\n"
constexpr game::StrImm adgun_a_tank_s_s_field_2 {70643}; // "adgun: a tank's %s field at %v: %.1f s, reach %.0f\n"
constexpr game::StrImm adgun_bolt_shock_s_alive_before {70625}; // "adgun bolt shock: %s alive before %g, health %g, corpse %..."
constexpr game::StrImm adgun_crossbow_bolt_hit_s_for {70628}; // "adgun: crossbow bolt hit %s for %g (health %g -> %g)\n"
constexpr game::StrImm adgun_crossbow_bolt_launched_at_v {70630}; // "adgun: crossbow bolt launched at %v way %v (from the muzz..."
constexpr game::StrImm adgun_crossbow_bolt_struck_s_at {70629}; // "adgun: crossbow bolt struck %s at %v\n"
constexpr game::StrImm adgun_s_drops_its_s_g {70614}; // "adgun: %s drops its %s (%g in it)\n"
constexpr game::StrImm adgun_s_fired_hand_g_g {70662}; // "adgun: %s fired (hand %g), %g left\n"
constexpr game::StrImm adgun_s_gibbed_a_super_nailgun {70624}; // "adgun: %s gibbed: a super nailgun (%g in it) at %v\n"
constexpr game::StrImm adgun_s_s_gun_arm_off {70623}; // "adgun: %s's gun arm off: a super nailgun (%g in it) at %v\n"
constexpr game::StrImm adgun_s_s_hose_cut_at {70621}; // "adgun: %s's hose cut at %v by %s, its tank free with %.2f..."
constexpr game::StrImm adgun_s_s_hose_not_cut {70622}; // "adgun: %s's hose not cut: %.1f m/s, %.2f along the blade\n"
constexpr game::StrImm adgun_s_s_tank_made_at {70619}; // "adgun: %s's tank made at %v (%s)\n"
constexpr game::StrImm adpoison_s_s_poison_ends_puffs {70633}; // "adpoison: %s's poison ends (puffs %g, health %g, %g s lef..."
constexpr game::StrImm adweapons_report_ad_guns_lying_g {70666}; // "adweapons report: AD guns lying %g (%g with their model a..."
constexpr game::StrImm adweapons_s_hand_weapon_g_s {70663}; // "adweapons: %s: hand weapon %g (%s), upgrade %g, blow x%g:..."
constexpr game::StrImm adweapons_s_hand_weapon_g_s_2 {70664}; // "adweapons: %s: hand weapon %g (%s), upgrade %g, model %s, "
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm beside_it {70620}; // "beside it"
constexpr game::StrImm blast_0f_s_g_reached {70649}; // "blast %.0f, %s, %g reached; "
constexpr game::StrImm burn {70658}; // "burn"
constexpr game::StrImm burning_1f_s {70651}; // "burning %.1f s"
constexpr game::StrImm damage {61478}; // "damage"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_def_ssg_fire_wav {68757}; // "enforcer/def_ssg_fire.wav"
constexpr game::StrImm enforcer_fum_poisonoff_wav {69385}; // "enforcer/fum_poisonoff.wav"
constexpr game::StrImm enforcer_fum_poisonon_wav {69384}; // "enforcer/fum_poisonon.wav"
constexpr game::StrImm enforcer_pyro_flameoff_wav {69378}; // "enforcer/pyro_flameoff.wav"
constexpr game::StrImm enforcer_pyro_flameon_wav {69377}; // "enforcer/pyro_flameon.wav"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm fire {55238}; // "fire"
constexpr game::StrImm fired_rounds_g_g_g_want {70665}; // "fired: rounds %g -> %g (%g, want %g): %s\n"
constexpr game::StrImm fuel {53583}; // "fuel"
constexpr game::StrImm fuel_tank {70616}; // "fuel tank"
constexpr game::StrImm func_weapon_grabbable {58193}; // "func_weapon_grabbable"
constexpr game::StrImm its_field_1f_s_reach_0f {70652}; // "its field %.1f s, reach %.0f%s\n"
constexpr game::StrImm main_hand_g_s_upgrade_g {70667}; // "main hand %g (%s) upgrade %g, magazine %g, rounds with th..."
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm pellets {70631}; // "pellets"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm poison {70641}; // "poison"
constexpr game::StrImm poison_1f_s_for_1f_s {70650}; // "poison %.1f/s for %.1f s"
constexpr game::StrImm poisontime {70659}; // "poisontime"
constexpr game::StrImm progs_flame2_mdl {55323}; // "progs/flame2.mdl"
constexpr game::StrImm progs_vr_fueltank_mdl_6 {70617}; // "progs/vr_fueltank.mdl#6"
constexpr game::StrImm progs_vr_fueltank_mdl_7 {70618}; // "progs/vr_fueltank.mdl#7"
constexpr game::StrImm range {70657}; // "range"
constexpr game::StrImm rate {70660}; // "rate"
constexpr game::StrImm refire {70661}; // "refire"
constexpr game::StrImm soldier_rocket_fire_wav {68842}; // "soldier/rocket_fire.wav"
constexpr game::StrImm soldier_rocket_hit_wav {67655}; // "soldier/rocket_hit.wav"
constexpr game::StrImm speed {70626}; // "speed"
constexpr game::StrImm splash {70627}; // "splash"
constexpr game::StrImm spread {70632}; // "spread"
constexpr game::StrImm the_world {55813}; // "the world"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm traps_steam_loop_wav {68601}; // "traps/steam_loop.wav"
constexpr game::StrImm vr_adflame {70654}; // "vr_adflame"
constexpr game::StrImm vr_adpoison {70635}; // "vr_adpoison"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm vr_derived_plasma_fire_wav {70359}; // "vr/derived/plasma_fire.wav"
constexpr game::StrImm vr_fueltank {55116}; // "vr_fueltank"
constexpr game::StrImm vr_fueltank_worn {55117}; // "vr_fueltank_worn"
constexpr game::StrImm vr_tankfield {70642}; // "vr_tankfield"
constexpr game::StrImm vr_tankflame {70639}; // "vr_tankflame"
constexpr game::StrImm weapons_bolt_hit1_wav {67636}; // "weapons/bolt_hit1.wav"
constexpr game::StrImm weapons_bolt_hit4_wav {67637}; // "weapons/bolt_hit4.wav"
constexpr game::StrImm weapons_crossbow_fire_wav {68889}; // "weapons/crossbow_fire.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm worn_by_s {70653}; // " (worn by %s)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_enemyguns.qc:46
float VR_ADGun_ForClass (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_ForClass);
	float wid;
	// float wid = -1;
	wid = -1.0f;
	// if(t == ad_CT_MONARMYROCKET)       { wid = WID_ADROCKET; }
	if (t == qk::ad_CT_MONARMYROCKET)
	{
		wid = 20.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONARMYGRENADE) { wid = WID_ADGRENADE; }
	if (t == qk::ad_CT_MONARMYGRENADE)
	{
		wid = 21.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONARMYPLASMA)  { wid = WID_ADPLASMA; }
	if (t == qk::ad_CT_MONARMYPLASMA)
	{
		wid = 22.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONDEFENDER)    { wid = WID_ADDEFENDER; }
	if (t == qk::ad_CT_MONDEFENDER)
	{
		wid = 23.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONELIMATOR || t == ad_CT_MONCENTURION) { wid = WID_ADCENTURION; }
	if ((t == qk::ad_CT_MONELIMATOR) || (t == qk::ad_CT_MONCENTURION))
	{
		wid = 25.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONPYRO)        { wid = WID_ADPYRO; }
	if (t == qk::ad_CT_MONPYRO)
	{
		wid = 26.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONFUMIGATOR)   { wid = WID_ADFUMIGATOR; }
	if (t == qk::ad_CT_MONFUMIGATOR)
	{
		wid = 27.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONDCROSS)      { wid = WID_ADCROSSBOW; }   // (the crossbow knight: AD's w_dcrossbow.mdl)
	if (t == qk::ad_CT_MONDCROSS)
	{
		wid = 28.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONARMY)        { wid = WID_GRUNTGUN; }  // (AD's plain soldier: the grunt's own kind of gun)
	if (t == qk::ad_CT_MONARMY)
	{
		wid = 15.0f;
		// return wid;
		return wid;
	}
	// else if(t == ad_CT_MONENFORCER)    { wid = WID_ENFRIFLE; }  // (AD's plain enforcer: the enforcer's laser rifle)
	if (t == qk::ad_CT_MONENFORCER)
	{
		wid = 16.0f;
	}
	// return wid;
	return wid;
}

// vr_ad_enemyguns.qc:66
void VR_ADGun_Ensure (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Ensure);
	float t0;
	int e;
	// if(!VR_IsADGun(wid))
	t0 = qc::VR_IsADGun (wid);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// setmodel(e, WeaponIdToModel(wid, 0));
	bi::setmodel (Ent (e), Str (QI (qc::WeaponIdToModel (wid, 0.0f).bits ())));
	// remove(e);
	bi::remove (Ent (e));
	// };
}

// vr_ad_enemyguns.qc:77
void VR_ADGun_Prepare (float xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Prepare);
	bool t0;
	// if(cvar_hget(cvarh_vr_adgun_drops))
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_drops) != 0.0f;
	if (t0)
	{
		// VR_ADGun_Ensure(VR_ADGun_ForClass(xClass));
		qc::VR_ADGun_Ensure (qc::VR_ADGun_ForClass (xClass));
	}
	// };
}

// vr_ad_enemyguns.qc:88
void AD_WeaponsOnDemand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WeaponsOnDemand);
	float t0;
	// if(!cvar_hget(cvarh_vr_ad_mounted))
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
	if (!QI (t0))
	{
		// return; // (Quake VR's stand-ins without AD's data: their own sounds)
		return;
	}
	// precache_sound("soldier/rocket_fire.wav");
	bi::precache_sound (qstr::soldier_rocket_fire_wav);
	// precache_sound("soldier/rocket_hit.wav");
	bi::precache_sound (qstr::soldier_rocket_hit_wav);
	// precache_sound(ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound(ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// precache_sound(ad_SOUND_MISFIRE);
	bi::precache_sound (Str (G->ad_SOUND_MISFIRE));
	// precache_sound("enforcer/def_ssg_fire.wav");
	bi::precache_sound (qstr::enforcer_def_ssg_fire_wav);
	// precache_sound("traps/steam_loop.wav"); // (a poison tank's burst's cloud: VR_TankField_Loop)
	bi::precache_sound (qstr::traps_steam_loop_wav);
	// precache_sound("enforcer/pyro_flameon.wav");
	bi::precache_sound (qstr::enforcer_pyro_flameon_wav);
	// precache_sound("enforcer/pyro_flameoff.wav");
	bi::precache_sound (qstr::enforcer_pyro_flameoff_wav);
	// precache_sound("enforcer/fum_poisonon.wav");
	bi::precache_sound (qstr::enforcer_fum_poisonon_wav);
	// precache_sound("enforcer/fum_poisonoff.wav");
	bi::precache_sound (qstr::enforcer_fum_poisonoff_wav);
	// precache_sound("weapons/crossbow_fire.wav"); // (the crossbow knight's crossbow: its shot and its bolts' hits)
	bi::precache_sound (qstr::weapons_crossbow_fire_wav);
	// precache_sound("weapons/bolt_hit1.wav");
	bi::precache_sound (qstr::weapons_bolt_hit1_wav);
	// precache_sound("weapons/bolt_hit4.wav");
	bi::precache_sound (qstr::weapons_bolt_hit4_wav);
	// precache_model(ad_MODEL_PROJ_BOLT1);
	bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT1));
	// precache_model(ad_MODEL_PROJ_PGPLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PGPLASMA));
	// precache_model(ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// precache_model(ad_MODEL_PROJ_PLASMAGRN);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
	// precache_model(ad_SEXP_ELECTRIC);
	bi::precache_model (Str (G->ad_SEXP_ELECTRIC));
	// precache_model(ad_SEXP_PLASMA_SMALL);
	bi::precache_model (Str (G->ad_SEXP_PLASMA_SMALL));
	// precache_model(ad_SEXP_POISON_SMALL);
	bi::precache_model (Str (G->ad_SEXP_POISON_SMALL));
	// precache_model(ad_SBURST_SMOKE);
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	// precache_model(ad_MODEL_PROJ_SMOKE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
	// precache_model(ad_MODEL_PROJ_FLESH);
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	// precache_model(ad_MODEL_PROJ_FLESHP);
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
	// };
}

// vr_ad_enemyguns.qc:126
void VR_ADGun_Placed (float wid)
{
	const FnFrame frame (fnum::VR_ADGun_Placed);
	bool t0;
	// if(VR_IsADGun(wid))
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (t0)
	{
		// VR_ADGun_Ensure(wid);
		qc::VR_ADGun_Ensure (wid);
		// AD_WeaponsOnDemand();
		qc::AD_WeaponsOnDemand ();
	}
	// };
}

// vr_ad_enemyguns.qc:140
Str VR_ADGun_LegacyModel (float xWid, Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_LegacyModel);
	// if(xWid != WID_ADELIMINATOR || xModel == "")
	if ((xWid != 24.0f) || QCPP_SEQ (xModel, qstr::empty))
	{
		// return xModel;
		return xModel;
	}
	// return VR_ADGun_Model(WID_ADCENTURION);
	return qc::VR_ADGun_Model (25.0f);
}

// vr_ad_enemyguns.qc:149
float VR_ADGun_LegacyId (float xWid)
{
	const FnFrame frame (fnum::VR_ADGun_LegacyId);
	float ternary;
	// return xWid == WID_ADELIMINATOR ? WID_ADCENTURION : xWid;
	if (xWid == 24.0f)
	{
		ternary = 25.0f;
		return ternary;
	}
	ternary = xWid;
	return ternary;
}

// vr_ad_enemyguns.qc:155
void VR_ADGun_LegacyIds (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_LegacyIds);
	// p.weaponmodel = VR_ADGun_LegacyModel(p.weapon, p.weaponmodel);
	p.set (&qfields::weaponmodel, qc::VR_ADGun_LegacyModel (E (p)->weapon, E (p)->weaponmodel));
	// p.weapon = VR_ADGun_LegacyId(p.weapon);
	p.set (&qfields::weapon, qc::VR_ADGun_LegacyId (E (p)->weapon));
	// p.weaponmodel2 = VR_ADGun_LegacyModel(p.weapon2, p.weaponmodel2);
	p.set (&qfields::weaponmodel2, qc::VR_ADGun_LegacyModel (E (p)->weapon2, E (p)->weaponmodel2));
	// p.weapon2 = VR_ADGun_LegacyId(p.weapon2);
	p.set (&qfields::weapon2, qc::VR_ADGun_LegacyId (E (p)->weapon2));
	// p.holsterweaponmodel0 = VR_ADGun_LegacyModel(p.holsterweapon0, p.holsterweaponmodel0);
	p.set (&qfields::holsterweaponmodel0, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon0, E (p)->holsterweaponmodel0));
	// p.holsterweapon0 = VR_ADGun_LegacyId(p.holsterweapon0);
	p.set (&qfields::holsterweapon0, qc::VR_ADGun_LegacyId (E (p)->holsterweapon0));
	// p.holsterweaponmodel1 = VR_ADGun_LegacyModel(p.holsterweapon1, p.holsterweaponmodel1);
	p.set (&qfields::holsterweaponmodel1, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon1, E (p)->holsterweaponmodel1));
	// p.holsterweapon1 = VR_ADGun_LegacyId(p.holsterweapon1);
	p.set (&qfields::holsterweapon1, qc::VR_ADGun_LegacyId (E (p)->holsterweapon1));
	// p.holsterweaponmodel2 = VR_ADGun_LegacyModel(p.holsterweapon2, p.holsterweaponmodel2);
	p.set (&qfields::holsterweaponmodel2, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon2, E (p)->holsterweaponmodel2));
	// p.holsterweapon2 = VR_ADGun_LegacyId(p.holsterweapon2);
	p.set (&qfields::holsterweapon2, qc::VR_ADGun_LegacyId (E (p)->holsterweapon2));
	// p.holsterweaponmodel3 = VR_ADGun_LegacyModel(p.holsterweapon3, p.holsterweaponmodel3);
	p.set (&qfields::holsterweaponmodel3, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon3, E (p)->holsterweaponmodel3));
	// p.holsterweapon3 = VR_ADGun_LegacyId(p.holsterweapon3);
	p.set (&qfields::holsterweapon3, qc::VR_ADGun_LegacyId (E (p)->holsterweapon3));
	// p.holsterweaponmodel4 = VR_ADGun_LegacyModel(p.holsterweapon4, p.holsterweaponmodel4);
	p.set (&qfields::holsterweaponmodel4, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon4, E (p)->holsterweaponmodel4));
	// p.holsterweapon4 = VR_ADGun_LegacyId(p.holsterweapon4);
	p.set (&qfields::holsterweapon4, qc::VR_ADGun_LegacyId (E (p)->holsterweapon4));
	// p.holsterweaponmodel5 = VR_ADGun_LegacyModel(p.holsterweapon5, p.holsterweaponmodel5);
	p.set (&qfields::holsterweaponmodel5, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon5, E (p)->holsterweaponmodel5));
	// p.holsterweapon5 = VR_ADGun_LegacyId(p.holsterweapon5);
	p.set (&qfields::holsterweapon5, qc::VR_ADGun_LegacyId (E (p)->holsterweapon5));
	// };
}

// vr_ad_enemyguns.qc:177
float VR_ADGun_LegacyWorld ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_LegacyWorld);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	float n, before;
	int t2 = I (86633); // (read before written on a path: the VM's slot)
	int e, t0;
	glm::vec3 mn, mx;
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.classname == "player")
		if (QCPP_SEQ (E (e)->classname, qstr::player))
		{
			// float before = (e.weapon == WID_ADELIMINATOR) + (e.weapon2 == WID_ADELIMINATOR);
			t1 = E (e)->weapon2 == 24.0f;
			before = (E (e)->weapon == 24.0f) + t1;
			// VR_ADGun_LegacyIds(e);
			qc::VR_ADGun_LegacyIds (Ent (e));
			// n += before;
			n = n + before;
			// else if(e.weapon == WID_ADELIMINATOR && (e.classname == "thrown_weapon" || e.classname == "func_weapon_grabbable"))
		}
		else
		{
			t0 = QI (E (e)->weapon == 24.0f);
			if (t0)
			{
				t1 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon);
				if (!QI (t1))
				{
					t2 = QI (QCPP_SEQ (E (e)->classname, qstr::func_weapon_grabbable));
				}
				t1 = t1 || QF (t2);
			}
			if (QF (t0) && t1)
			{
				// e.weapon = WID_ADCENTURION;
				Ent (e).set (&qfields::weapon, 25.0f);
				// if(e.model != "")
				if (QI (QCPP_SNE (E (e)->model, qstr::empty)))
				{
					// vector mn = e.mins, mx = e.maxs;
					mn = E (e)->mins;
					mx = E (e)->maxs;
					// VR_ADGun_Ensure(WID_ADCENTURION);
					qc::VR_ADGun_Ensure (25.0f);
					// setmodel(e, VR_ADGun_Model(WID_ADCENTURION));
					bi::setmodel (Ent (e), Str (QI (qc::VR_ADGun_Model (25.0f).bits ())));
					// setsize(e, mn, mx);
					bi::setsize (Ent (e), mn, mx);
				}
				// n++;
				n = n + 1.0f;
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return n;
	return n;
}

// vr_ad_enemyguns.qc:204
void VR_ADGun_EnsureCarried (Ent p)
{
	const FnFrame frame (fnum::VR_ADGun_EnsureCarried);
	// VR_ADGun_LegacyIds(p); // (an older save's eliminator's gun)
	qc::VR_ADGun_LegacyIds (p);
	// VR_ADGun_Placed(p.weapon);
	qc::VR_ADGun_Placed (E (p)->weapon);
	// VR_ADGun_Placed(p.weapon2);
	qc::VR_ADGun_Placed (E (p)->weapon2);
	// VR_ADGun_Placed(p.holsterweapon0);
	qc::VR_ADGun_Placed (E (p)->holsterweapon0);
	// VR_ADGun_Placed(p.holsterweapon1);
	qc::VR_ADGun_Placed (E (p)->holsterweapon1);
	// VR_ADGun_Placed(p.holsterweapon2);
	qc::VR_ADGun_Placed (E (p)->holsterweapon2);
	// VR_ADGun_Placed(p.holsterweapon3);
	qc::VR_ADGun_Placed (E (p)->holsterweapon3);
	// VR_ADGun_Placed(p.holsterweapon4);
	qc::VR_ADGun_Placed (E (p)->holsterweapon4);
	// VR_ADGun_Placed(p.holsterweapon5);
	qc::VR_ADGun_Placed (E (p)->holsterweapon5);
	// };
}

// vr_ad_enemyguns.qc:218
void VR_ADGun_Drop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Drop);
	float wid, t0;
	int ternary;
	// if(!cvar_hget(cvarh_vr_adgun_drops))
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_drops);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float wid = VR_ADGun_ForClass(self.ad_classtype);
	wid = qc::VR_ADGun_ForClass (self->ad_classtype);
	// if(wid < 0)
	if (wid < 0.0f)
	{
		// return;
		return;
	}
	// VR_DropEnemyGun(wid);
	qc::VR_DropEnemyGun (self, wid);
	// if(wid == WID_ADCROSSBOW)
	if (wid == 28.0f)
	{
		// self.ad_gib1mdl = ad_string_null; // (its crossbow fell as ours: AD's gibs throw no second one)
		self.set (&qfields::ad_gib1mdl, G->ad_string_null);
	}
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// VR_IsADGun(wid) ? VR_EnemyGun_Name(wid) : WeaponIdToWeaponName(wid), WeaponIdToBaseClipSize(wid)));
		t0 = qc::VR_IsADGun (wid) != 0.0f;
		if (QI (t0))
		{
			t0 = qc::VR_EnemyGun_Name (wid).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = qc::WeaponIdToWeaponName (wid).id ();
		}
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
		bi::dprint (bi::sprintf (qstr::adgun_s_drops_its_s_g, self->classname.bits (), ternary, F (OFS_RETURN)));
	}
	// };
}

// vr_ad_enemyguns.qc:271
float VR_FuelTank_Fuelled (float xWid)
{
	const FnFrame frame (fnum::VR_FuelTank_Fuelled);
	// float(float xWid) VR_FuelTank_Fuelled = { return xWid == WID_ADPYRO || xWid == WID_ADFUMIGATOR; };
	return (xWid == 26.0f) || (xWid == 27.0f);
}

// vr_ad_enemyguns.qc:283
float VR_FuelTank_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Is);
	int t1 = I (86632); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity e) VR_FuelTank_Is = { return e.classname == "vr_fueltank" || e.classname == "vr_fueltank_worn"; };
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_fueltank));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_fueltank_worn));
	}
	return QF (t0) || QF (t1);
}

// vr_ad_enemyguns.qc:288
void VR_FuelTank_Hush (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Hush);
	// sound(t, CHAN_WEAPON, "misc/null.wav", 0.1, ATTN_NORM);
	qc::sound (t, qk::CHAN_WEAPON, qstr::misc_null_wav, 0.100000001f, qk::ATTN_NORM);
	// sound(t, CHAN_BURN, "misc/null.wav", 0.1, ATTN_NORM);
	qc::sound (t, qk::CHAN_BURN, qstr::misc_null_wav, 0.100000001f, qk::ATTN_NORM);
	// };
}

// vr_ad_enemyguns.qc:295
Ent VR_FuelTank_Of (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Of);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	int t;
	bool t0;
	// entity t = g.vr_fuellink;
	t = E (g_)->vr_fuellink.ofs ();
	// if(!t || !t.modelindex || t.classname != "vr_fueltank" || t.vr_fuellink != g)
	t0 = QCPP_ENOT (t);
	if (!t0)
	{
		t1 = !E (t)->modelindex;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = QCPP_SNE (E (t)->classname, qstr::vr_fueltank);
	}
	if ((t0 || t1) || E (t)->vr_fuellink != g_)
	{
		// return world;
		return G->world;
	}
	// return t;
	return Ent (t);
}

// vr_ad_enemyguns.qc:306
Ent VR_FuelTank_Gun (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Gun);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	int g_;
	bool t0;
	// entity g = t.vr_fuellink;
	g_ = E (t)->vr_fuellink.ofs ();
	// if(!g || !g.modelindex || g.vr_fuellink != t || g.classname != "thrown_weapon" || !VR_FuelTank_Fuelled(g.weapon))
	t0 = QCPP_ENOT (g_);
	if (!t0)
	{
		t1 = !E (g_)->modelindex;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E (g_)->vr_fuellink != t;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = QCPP_SNE (E (g_)->classname, qstr::thrown_weapon);
	}
	if ((t0 || t1) || !qc::VR_FuelTank_Fuelled (E (g_)->weapon))
	{
		// return world;
		return G->world;
	}
	// return g;
	return Ent (g_);
}

// vr_ad_enemyguns.qc:317
Ent VR_FuelTank_WornGun (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornGun);
	float t1;
	int m, p;
	bool t0;
	// entity m = t.owner;
	m = E (t)->owner.ofs ();
	// entity p = t.vr_fuellink;
	p = E (t)->vr_fuellink.ofs ();
	// if(!p || !m || p.classname != "vr_ag_weapon" || p.owner != m || m.vr_ag_prop != p || !VR_FuelTank_Fuelled(p.weapon) ||
	t1 = QCPP_ENOT (m);
	t0 = QCPP_ENOT (p) || t1;
	if (!t0)
	{
		t1 = QCPP_SNE (E (p)->classname, qstr::vr_ag_weapon);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E (p)->owner.ofs () != m;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E (m)->vr_ag_prop.ofs () != p;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = !qc::VR_FuelTank_Fuelled (E (p)->weapon);
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// (p.weaponflags & QVR_WPNFLAG_TANK_BURST))
		t1 = (float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_TANK_BURST);
	}
	if (t0 || t1)
	{
		// return world;
		return G->world;
	}
	// return p;
	return Ent (p);
}

// vr_ad_enemyguns.qc:333
void VR_FuelTank_ImpactFix (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_ImpactFix);
	// if(t.vr_impact != VR_FuelTank_Impact)
	if (E (t)->vr_impact != G->VR_FuelTank_Impact)
	{
		// t.vr_impact = VR_FuelTank_Impact;
		t.set (&qfields::vr_impact, G->VR_FuelTank_Impact);
		// t.throwhit = QVR_THROWHIT_HIT;
		t.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	}
	// };
}

// vr_ad_enemyguns.qc:342
void VR_FuelTank_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Think);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	float t0;
	int g_;
	// VR_FuelTank_ImpactFix(self);
	qc::VR_FuelTank_ImpactFix (G->self);
	// entity g = VR_FuelTank_Gun(self);
	g_ = qc::VR_FuelTank_Gun (G->self).ofs ();
	// if(!g || !cvar_hget(cvarh_vr_adgun_tank_world))
	t0 = QCPP_ENOT (g_);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_adgun_tank_world);
	}
	if (t0 || t1)
	{
		// if(g)
		if (g_)
		{
			// g.vr_fuellink = world;
			Ent (g_).set (&qfields::vr_fuellink, G->world);
		}
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("adgun: a tank at %v goes with its gun\n", self.origin));
			bi::dprint (bi::sprintf (qstr::adgun_a_tank_at_v_goes, E (G->self)->origin));
		}
		// VR_FuelTank_Hush(self);
		qc::VR_FuelTank_Hush (G->self);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(self.vr_fueltank_grace && time >= self.vr_fueltank_grace)
	t0 = E (G->self)->vr_fueltank_grace;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (G->self)->vr_fueltank_grace;
	}
	if (t0 && t1)
	{
		// self.vr_fueltank_grace = 0;
		game::self ().set (&qfields::vr_fueltank_grace, 0.0f);
		// self.owner = g; // (it meets its dropper again; never its own gun: the rope holds them)
		game::self ().set (&qfields::owner, Ent (g_));
	}
	// if(self.vr_fueltank_burstat && time >= self.vr_fueltank_burstat)
	t0 = E (G->self)->vr_fueltank_burstat;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (G->self)->vr_fueltank_burstat;
	}
	if (t0 && t1)
	{
		// VR_FuelTank_BurstNow(self, self.enemy); // (set off by a neighbour's burst)
		qc::VR_FuelTank_BurstNow (G->self, Ent (QI (E (G->self)->enemy.bits ())));
		// return;
		return;
	}
	// self.nextthink = time + 0.01;
	game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
	// };
}

// vr_ad_enemyguns.qc:374
void VR_FuelTank_Pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Pain);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_CONTACTSPARKS, 2);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_CONTACTSPARKS, 2.0f);
	// };
}

// vr_ad_enemyguns.qc:386
void VR_FuelTank_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Impact);
	float spare, t0;
	int was;
	// entity was = self.owner;
	was = E (G->self)->owner.ofs ();
	// float spare = self.vr_fueltank_grace > 0 && self.throwhit != QVR_THROWHIT_NEVER_HIT;
	spare = E (G->self)->vr_fueltank_grace > 0.0f && E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT;
	// VR_SolidProp_Impact(xSpeed);
	qc::VR_SolidProp_Impact (xSpeed);
	// if(spare && self.owner != was)
	t0 = spare != 0.0f;
	if (QI (t0))
	{
		t0 = E (G->self)->owner.ofs () != was;
	}
	if (spare && t0)
	{
		// self.owner = was;
		game::self ().set (&qfields::owner, Ent (was));
	}
	// };
}

// vr_ad_enemyguns.qc:399
void VR_FuelTank_Attach (Ent xGun, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Attach);
	float ternary_77509, ternary_77510, hp, t0;
	int t1 = I (86632); // (read before written on a path: the VM's slot)
	int t, ternary, ternary_77512;
	glm::vec3 from, at, v0;
	// if(!xGun || xGun.classname != "thrown_weapon" || !VR_FuelTank_Fuelled(xGun.weapon) || !cvar_hget(cvarh_vr_adgun_tank_world) ||
	t0 = QCPP_ENOT (xGun);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (xGun)->classname, qstr::thrown_weapon));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_FuelTank_Fuelled (E (xGun)->weapon));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qbi::cvar_hget (G->cvarh_vr_adgun_tank_world));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// VR_FuelTank_Of(xGun) || (xGun.weaponflags & QVR_WPNFLAG_TANK_BURST))
		I (OFS_RETURN) = qc::VR_FuelTank_Of (xGun).ofs ();
	}
	t0 = t0 || F (OFS_RETURN);
	if (!QI (t0))
	{
		t1 = QI ((float)((int)E (xGun)->weaponflags & (int)qk::QVR_WPNFLAG_TANK_BURST));
	}
	if (t0 || QF (t1))
	{
		// return; // (a gun whose tank burst never has one again)
		return;
	}
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "vr_fueltank";
	Ent (t).set (&qfields::classname, qstr::vr_fueltank);
	// t.netname = "fuel tank";
	Ent (t).set (&qfields::netname, qstr::fuel_tank);
	// t.movetype = MOVETYPE_TOSS;
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	// t.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (t).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// setmodel(t, xGun.weapon == WID_ADPYRO ? "progs/vr_fueltank.mdl#6" : "progs/vr_fueltank.mdl#7");
	if (E (xGun)->weapon == 26.0f)
	{
		ternary = qstr::progs_vr_fueltank_mdl_6.id ();
	}
	else
	{
		ternary = qstr::progs_vr_fueltank_mdl_7.id ();
	}
	bi::setmodel (Ent (t), Str (ternary));
	// setsize(t, modelbounds(t, 0), modelbounds(t, 1));
	v0 = bi::modelbounds (Ent (t), 0.0f);
	bi::setsize (Ent (t), v0, bi::modelbounds (Ent (t), 1.0f));
	// vector from = xGun.origin, at;
	from = E (xGun)->origin;
	// t.owner = xGun;
	Ent (t).set (&qfields::owner, xGun);
	// if(xFrom && xFrom != xGun && (xFrom.flags & (FL_CLIENT | FL_MONSTER)))
	t0 = xFrom.bits () && (xFrom != xGun);
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (xFrom)->flags & (int)40.0f));
	}
	if (t0 && QF (t1))
	{
		// makevectors('0 1 0' * xFrom.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (xFrom)->angles.y);
		// from = xFrom.origin;
		from = E (xFrom)->origin;
		// at = from - v_forward * ((xFrom.flags & FL_CLIENT) ? 10 : 14) + '0 0 6';
		if ((float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			ternary_77509 = 10.0f;
		}
		else
		{
			ternary_77509 = 14.0f;
		}
		at = (from - (G->v_forward * ternary_77509)) + glm::vec3 (0.0f, 0.0f, 6.0f);
		// t.velocity = xFrom.velocity * ((xFrom.flags & FL_CLIENT) ? 1 : 0.5);
		v0 = E (xFrom)->velocity;
		if ((float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			ternary_77510 = 1.0f;
		}
		else
		{
			ternary_77510 = 0.5f;
		}
		Ent (t).set (&qfields::velocity, v0 * ternary_77510);
		// t.angles = '0 1 0' * xFrom.angles_y;
		v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * E (xFrom)->angles.y;
		Ent (t).set (&qfields::angles, v0);
		// if(xFrom.flags & FL_CLIENT)
		if ((float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			// t.owner = xFrom; // (out of his body before it meets it)
			Ent (t).set (&qfields::owner, xFrom);
			// t.vr_fueltank_grace = time + 1;
			Ent (t).set (&qfields::vr_fueltank_grace, G->time + 1.0f);
		}
		// else
		// makevectors('0 1 0' * xGun.angles_y);
	}
	else
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (xGun)->angles.y);
		// at = xGun.origin + v_right * 14 + '0 0 4';
		at = (E (xGun)->origin + (G->v_right * 14.0f)) + glm::vec3 (0.0f, 0.0f, 4.0f);
		// t.velocity = xGun.velocity;
		Ent (t).set (&qfields::velocity, E (xGun)->velocity);
		// t.angles = '90 0 0' + '0 1 0' * xGun.angles_y; // (lying on its side)
		v0 = glm::vec3 (90.0f, 0.0f, 0.0f) + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (xGun)->angles.y);
		Ent (t).set (&qfields::angles, v0);
		// traceline(from, at, TRUE, xGun);
	}
	bi::traceline (from, at, 1.0f, xGun);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// at = from + (trace_endpos - from) * 0.7; // (short of a wall)
		at = from + ((G->trace_endpos - from) * 0.699999988f);
	}
	// setorigin(t, at);
	bi::setorigin (Ent (t), at);
	// t.vr_fuellink = xGun;
	Ent (t).set (&qfields::vr_fuellink, xGun);
	// xGun.vr_fuellink = t;
	xGun.set (&qfields::vr_fuellink, Ent (t));
	// t.vr_prop_mass = max(0.2, cvar_hget(cvarh_vr_adgun_tank_mass));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_adgun_tank_mass);
	F (OFS_RETURN) = qbi::max_ (0.200000003f, F (OFS_RETURN));
	Ent (t).set (&qfields::vr_prop_mass, F (OFS_RETURN));
	// t.touch = SUB_Null;
	Ent (t).set (&qfields::touch, G->SUB_Null);
	// t.vr_impact = VR_FuelTank_Impact;
	Ent (t).set (&qfields::vr_impact, G->VR_FuelTank_Impact);
	// t.throwhit = QVR_THROWHIT_HIT; // (not thrown yet: QVR_THROWHIT_NEVER_HIT, 0, is a throw in flight)
	Ent (t).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// t.handtouch = SUB_Null; // (nothing to take: a hand carries it, VR_Carry_Setup)
	Ent (t).set (&qfields::handtouch, G->SUB_Null);
	// VR_Carry_Setup(t);
	qc::VR_Carry_Setup (Ent (t));
	// t.think = VR_FuelTank_Think;
	Ent (t).set (&qfields::think, G->VR_FuelTank_Think);
	// t.nextthink = time + 0.01;
	Ent (t).set (&qfields::nextthink, G->time + 0.00999999978f);
	// float hp = cvar_hget(cvarh_vr_adgun_tank_health);
	hp = qbi::cvar_hget (G->cvarh_vr_adgun_tank_health);
	// if(hp > 0)
	if (hp > 0.0f)
	{
		// t.takedamage = DAMAGE_YES; // (shots and missiles stop at it: a touchable that takes damage, the engine's MOVE_HITGIBS)
		Ent (t).set (&qfields::takedamage, qk::DAMAGE_YES);
		// t.health = hp;
		Ent (t).set (&qfields::health, hp);
		// t.max_health = hp;
		Ent (t).set (&qfields::max_health, hp);
		// t.th_die = VR_FuelTank_Burst;
		Ent (t).set (&qfields::th_die, G->VR_FuelTank_Burst);
		// t.th_pain = VR_FuelTank_Pain;
		Ent (t).set (&qfields::th_pain, G->VR_FuelTank_Pain);
	}
	// vr_fueltank_made++;
	G->vr_fueltank_made = G->vr_fueltank_made + 1.0f;
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// xFrom.classname != "" ? xFrom.classname : "beside it"));
		if (QI (QCPP_SNE (E (xFrom)->classname, qstr::empty)))
		{
			ternary_77512 = E (xFrom)->classname.id ();
		}
		else
		{
			ternary_77512 = qstr::beside_it.id ();
		}
		bi::dprint (bi::sprintf (qstr::adgun_s_s_tank_made_at, E (xGun)->netname.bits (), E (t)->origin, ternary_77512));
	}
	// };
}

// vr_ad_enemyguns.qc:468
void VR_FuelTank_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Frame);
	float t0;
	int g_;
	bool t1;
	// if(time < vr_fueltank_next)
	if (G->time < G->vr_fueltank_next)
	{
		// return;
		return;
	}
	// vr_fueltank_next = time + 0.5;
	G->vr_fueltank_next = G->time + 0.5f;
	// if(!cvar_hget(cvarh_vr_adgun_tank_world))
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_tank_world);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// for(entity g = find(world, classname, "thrown_weapon"); g; g = find(g, classname, "thrown_weapon"))
	g_ = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!g_)
			break;
		// if(VR_FuelTank_Fuelled(g.weapon) && !VR_FuelTank_Of(g))
		t0 = qc::VR_FuelTank_Fuelled (E (g_)->weapon);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = QCPP_ENOT (qc::VR_FuelTank_Of (Ent (g_)));
		}
		if (t0 && t1)
		{
			// VR_FuelTank_Attach(g, world);
			qc::VR_FuelTank_Attach (Ent (g_), G->world);
		}
		// }
		g_ = bi::find (Ent (g_), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// };
}

// vr_ad_enemyguns.qc:511
void VR_FuelTank_FreeThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_FreeThink);
	float t0, t1;
	// VR_FuelTank_ImpactFix(self);
	qc::VR_FuelTank_ImpactFix (G->self);
	// if(self.vr_fueltank_burstat && time >= self.vr_fueltank_burstat)
	t0 = E (G->self)->vr_fueltank_burstat;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (G->self)->vr_fueltank_burstat;
	}
	if (t0 && t1)
	{
		// VR_FuelTank_BurstNow(self, self.enemy);
		qc::VR_FuelTank_BurstNow (G->self, Ent (QI (E (G->self)->enemy.bits ())));
		// return;
		return;
	}
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// vr_ad_enemyguns.qc:523
void VR_HoseCut_Cut (Ent g_, Ent t, glm::vec3 xAt, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HoseCut_Cut);
	float full, fuel, ternary, poison, ternary_77509;
	int ternary_77510, t0;
	// float full = WeaponIdToBaseClipSize(g.weapon);
	full = qc::WeaponIdToBaseClipSize (E (g_)->weapon);
	// float fuel = g.weaponinst ? g.weaponinst.wi_clip : 0;
	if (E (g_)->weaponinst)
	{
		ternary = E (E (g_)->weaponinst)->wi_clip;
	}
	else
	{
		ternary = 0.0f;
	}
	fuel = ternary;
	// float poison = g.weapon == WID_ADFUMIGATOR;
	poison = E (g_)->weapon == 27.0f;
	// t.vr_fueltank_fuel = full > 0 ? clamp(fuel / full, 0, 1) : 0;
	if (full > 0.0f)
	{
		t0 = QI (qc::clamp (fuel / full, 0.0f, 1.0f));
		ternary_77509 = QF (t0);
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	t.set (&qfields::vr_fueltank_fuel, ternary_77509);
	// g.weaponflags = g.weaponflags | QVR_WPNFLAG_TANK_BURST;
	g_.set (&qfields::weaponflags, (float)((int)E (g_)->weaponflags | (int)qk::QVR_WPNFLAG_TANK_BURST));
	// if(g.weaponinst)
	if (E (g_)->weaponinst)
	{
		// g.weaponinst.wi_clip = 0;
		E (g_)->weaponinst.set (&qfields::wi_clip, 0.0f);
	}
	// g.vr_depleted = TRUE;
	g_.set (&qfields::vr_depleted, 1.0f);
	// g.vr_fuellink = world;
	g_.set (&qfields::vr_fuellink, G->world);
	// g.vr_hosecut = time;
	g_.set (&qfields::vr_hosecut, G->time);
	// t.vr_fuellink = world;
	t.set (&qfields::vr_fuellink, G->world);
	// t.owner = world;
	t.set (&qfields::owner, G->world);
	// t.vr_fueltank_grace = 0;
	t.set (&qfields::vr_fueltank_grace, 0.0f);
	// t.vr_hosecut = time;
	t.set (&qfields::vr_hosecut, G->time);
	// t.flags = t.flags | FL_FORCEGRABBABLE;
	t.set (&qfields::flags, (float)((int)E (t)->flags | (int)qk::FL_FORCEGRABBABLE));
	// t.think = VR_FuelTank_FreeThink;
	t.set (&qfields::think, G->VR_FuelTank_FreeThink);
	// t.nextthink = time + 0.05;
	t.set (&qfields::nextthink, G->time + 0.0500000007f);
	// sound(t, CHAN_WEAPON, poison ? "enforcer/fum_poisonoff.wav" : "enforcer/pyro_flameoff.wav", 0.7, ATTN_NORM);
	if (poison != 0.0f)
	{
		ternary_77510 = qstr::enforcer_fum_poisonoff_wav.id ();
	}
	else
	{
		ternary_77510 = qstr::enforcer_pyro_flameoff_wav.id ();
	}
	qc::sound (t, qk::CHAN_WEAPON, Str (ternary_77510), 0.699999988f, qk::ATTN_NORM);
	// sound(g, CHAN_AUTO, "weapons/tink1.wav", 0.6, ATTN_NORM);
	qc::sound (g_, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.600000024f, qk::ATTN_NORM);
	// particle2(xAt, '0 0 0', QVR_PARTICLE_PRESET_CONTACTSPARKS, 3);
	bi::particle2 (xAt, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_CONTACTSPARKS, 3.0f);
	// if(poison)
	if (poison != 0.0f)
	{
		// particle2(xAt, '0 0 0', QVR_PARTICLE_PRESET_POISONPUFF, 1);
		bi::particle2 (xAt, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_POISONPUFF, 1.0f);
		// else
		// particle2(xAt, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 3);
	}
	else
	{
		bi::particle2 (xAt, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 3.0f);
		// vr_hosecut_count++;
	}
	G->vr_hosecut_count = G->vr_hosecut_count + 1.0f;
	// vr_hosecut_tank = t;
	G->vr_hosecut_tank = t;
	// vr_hosecut_gun = g;
	G->vr_hosecut_gun = g_;
	// if(cvar_hget(cvarh_developer))
	t0 = QI (qbi::cvar_hget (G->cvarh_developer) != 0.0f);
	if (t0)
	{
		// xBy.classname, t.vr_fueltank_fuel));
		bi::dprint (bi::sprintf (qstr::adgun_s_s_hose_cut_at,
		                         E (g_)->netname.bits (),
		                         xAt,
		                         E (xBy)->classname.bits (),
		                         E (t)->vr_fueltank_fuel));
	}
	// };
}

// vr_ad_enemyguns.qc:570
float VR_HoseCut_Ribs (Ent self, Ent b, Ent t, Ent g_, float xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HoseCut_Ribs);
	float len2, least, k, i, f, speed, along, ternary, t0;
	glm::vec3 line, p0, p1, at, vp, axis;
	// vector line = b.mh_far - b.mh_grip;
	line = E (b)->mh_far - E (b)->mh_grip;
	// float len2 = line * line;
	len2 = qdot (line, line);
	// float least = max(0, cvar_hget(cvarh_vr_adgun_hosecut_speed));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_adgun_hosecut_speed);
	least = qbi::max_ (0.0f, F (OFS_RETURN));
	// for(float k = 0; k < vr_rib_n; ++k)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->vr_rib_n))
			break;
		// float i = vr_rib_i[k];
		i = game::at (G->vr_rib_i, k);
		// vector p0 = vr_rib_p0[k];
		p0 = game::at (G->vr_rib_p0, (k * 3.0f) / 3.0f);
		// vector p1 = vr_rib_p1[k];
		p1 = game::at (G->vr_rib_p1, (k * 3.0f) / 3.0f);
		// float f = ((p1 - b.mh_grip) * line) / len2; // (the grip 0, the tip 1)
		f = qdot (p1 - E (b)->mh_grip, line) / len2;
		// if(vr_mpt_kind[i] != VR_MPT_EDGE || p0 == p1 || f < xFrom)
		F (OFS_RETURN) = game::at (G->vr_mpt_kind, i);
		t0 = (F (OFS_RETURN) != qk::VR_MPT_EDGE) || qveq (p0, p1);
		if (t0 || (f < xFrom))
		{
			// continue; // (the blade proper, an axe's head, the saw's bar)
			// if(hitmodel_segment(t, p0, p1, vr_rib_r[k], -1) < 0)
		}
		else
		{
			F (OFS_RETURN) = game::at (G->vr_rib_r, k);
			t0 = bi::hitmodel_segment (t, p0, p1, F (OFS_RETURN), -1.0f) < 0.0f;
			if (QI (t0))
			{
				// continue;
				// vector at = trace_endpos;
			}
			else
			{
				at = G->trace_endpos;
				// vector vp = VR_Melee_PointVel(b, min(1, f));
				F (OFS_RETURN) = qbi::min_ (1.0f, f);
				vp = qc::VR_Melee_PointVel (b, F (OFS_RETURN));
				// float speed = vlen(vp);
				speed = qbi::vlen (vp);
				// vector axis = normalize(b.mh_rfar - b.mh_rgrip);
				axis = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
				// float along = speed > 0 ? fabs(vp * axis) / speed : 0;
				if (speed > 0.0f)
				{
					ternary = qbi::fabs (qdot (vp, axis)) / speed;
				}
				else
				{
					ternary = 0.0f;
				}
				along = ternary;
				// if(vr_hosecut_speed_test > 0)
				if (G->vr_hosecut_speed_test > 0.0f)
				{
					// speed = vr_hosecut_speed_test;
					speed = G->vr_hosecut_speed_test;
					// along = 0;
					along = 0.0f;
				}
				// if(speed < least || along > VR_HOSECUT_ALONG)
				if ((speed < least) || (along > qk::VR_HOSECUT_ALONG))
				{
					// vr_hosecut_refused++;
					G->vr_hosecut_refused = G->vr_hosecut_refused + 1.0f;
					// if(cvar_hget(cvarh_developer))
					t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
					if (QI (t0))
					{
						// dprint(sprintf("adgun: %s's hose not cut: %.1f m/s, %.2f along the blade\n", g.netname, speed, along));
						bi::dprint (bi::sprintf (qstr::adgun_s_s_hose_not_cut, E (g_)->netname.bits (), speed, along));
					}
					// return TRUE;
					return 1.0f;
				}
				// VR_HoseCut_Cut(g, t, at, self);
				qc::VR_HoseCut_Cut (g_, t, at, self);
				// return TRUE;
				return 1.0f;
				// }
			}
		}
		k = k + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_ad_enemyguns.qc:616
void VR_HoseCut_Melee (Ent self, float, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HoseCut_Melee);
	float t14 = F (86633); // (read before written on a path: the VM's slot)
	float thing, len2, slack, from, t0, t13;
	int e, eg;
	glm::vec3 line, lo, hi, plo, phi;
	// float thing = b.mh_thing;
	thing = E (b)->mh_thing;
	// if(b.mh_free || b.mh_n <= 0 || vr_rib_n <= 0 || (thing != VR_MTHING_SWORD && thing != VR_MTHING_AXE && thing != VR_MTHING_SAW) ||
	t0 = E (b)->mh_free;
	t13 = t0 != 0.0f;
	if (!QI (t13))
	{
		t13 = E (b)->mh_n <= 0.0f;
	}
	t0 = t0 || t13;
	t13 = G->vr_rib_n <= 0.0f;
	t0 = t0 || t13;
	if (!QI (t0))
	{
		t13 = (thing != qk::VR_MTHING_SWORD) && (thing != qk::VR_MTHING_AXE);
		t14 = thing != qk::VR_MTHING_SAW;
		t13 = t13 && t14;
	}
	t0 = t0 || t13;
	if (!QI (t0))
	{
		// (thing == VR_MTHING_AXE && b.mh_wid != WID_AXE && b.mh_wid != WID_SUPERAXE))
		t13 = thing == qk::VR_MTHING_AXE;
		if (QI (t13))
		{
			t14 = E (b)->mh_wid != 2.0f;
		}
		t13 = t13 && t14;
		if (QI (t13))
		{
			t14 = E (b)->mh_wid != 18.0f;
		}
		t13 = t13 && t14;
	}
	if (t0 || t13)
	{
		// return; // (not a blade: a fist, a club, a gun, the crowbar, Mjolnir, the hammer, the mace; one held off its handle)
		return;
	}
	// if(!cvar_hget(cvarh_vr_adgun_hosecut))
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_hosecut);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector line = b.mh_far - b.mh_grip;
	line = E (b)->mh_far - E (b)->mh_grip;
	// float len2 = line * line;
	len2 = qdot (line, line);
	// if(len2 < 1)
	if (len2 < 1.0f)
	{
		// return;
		return;
	}
	// vector lo = vr_rib_lo - '1 1 1' * (vr_rib_rmax + 2);
	lo = G->vr_rib_lo - (glm::vec3 (1.0f, 1.0f, 1.0f) * (G->vr_rib_rmax + 2.0f));
	// vector hi = vr_rib_hi + '1 1 1' * (vr_rib_rmax + 2);
	hi = G->vr_rib_hi + (glm::vec3 (1.0f, 1.0f, 1.0f) * (G->vr_rib_rmax + 2.0f));
	// float slack = max(0.4, cvar_hget(cvarh_vr_adgun_tank_rope)) * VRMetersToUnits() * 0.6;
	t0 = qbi::max_ (0.400000006f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_rope));
	t0 = t0 * qc::VRMetersToUnits ();
	slack = t0 * 0.600000024f;
	// float from = VR_Blade_From(thing, b.mh_bfrom);
	from = qc::VR_Blade_From (thing, E (b)->mh_bfrom);
	// for(entity e = find(world, classname, "vr_fueltank"); e; e = find(e, classname, "vr_fueltank"))
	e = bi::find (G->world, fld::classname, qstr::vr_fueltank).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity eg = VR_FuelTank_Gun(e);
		eg = qc::VR_FuelTank_Gun (Ent (e)).ofs ();
		// if(!eg)
		if (!eg)
		{
			// continue;
			// vector plo = '0 0 0';
		}
		else
		{
			plo = glm::vec3 (0.0f, 0.0f, 0.0f);
			// vector phi = '0 0 0';
			phi = glm::vec3 (0.0f, 0.0f, 0.0f);
			// plo_x = min(e.origin_x, eg.origin_x) - slack;
			plo.x = qbi::min_ (E (e)->origin.x, E (eg)->origin.x) - slack;
			// plo_y = min(e.origin_y, eg.origin_y) - slack;
			plo.y = qbi::min_ (E (e)->origin.y, E (eg)->origin.y) - slack;
			// plo_z = min(e.origin_z, eg.origin_z) - slack;
			plo.z = qbi::min_ (E (e)->origin.z, E (eg)->origin.z) - slack;
			// phi_x = max(e.origin_x, eg.origin_x) + slack;
			phi.x = qbi::max_ (E (e)->origin.x, E (eg)->origin.x) + slack;
			// phi_y = max(e.origin_y, eg.origin_y) + slack;
			phi.y = qbi::max_ (E (e)->origin.y, E (eg)->origin.y) + slack;
			// phi_z = max(e.origin_z, eg.origin_z) + slack;
			phi.z = qbi::max_ (E (e)->origin.z, E (eg)->origin.z) + slack;
			// if(plo_x <= hi_x && plo_y <= hi_y && plo_z <= hi_z && phi_x >= lo_x && phi_y >= lo_y && phi_z >= lo_z)
			t0 = (plo.x <= hi.x) && (plo.y <= hi.y);
			t0 = t0 && (plo.z <= hi.z);
			t0 = t0 && (phi.x >= lo.x);
			t0 = t0 && (phi.y >= lo.y);
			if (t0 && (phi.z >= lo.z))
			{
				// if(VR_HoseCut_Ribs(b, e, eg, from))
				t0 = qc::VR_HoseCut_Ribs (self, b, Ent (e), Ent (eg), from) != 0.0f;
				if (QI (t0))
				{
					// return;
					return;
				}
				// }
			}
		}
		e = bi::find (Ent (e), fld::classname, qstr::vr_fueltank).ofs ();
	}
	// };
}

// vr_ad_enemyguns.qc:673
void VR_ADGun_LimbCut (Ent e, float xTakes)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_LimbCut);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	float t0;
	int g_;
	glm::vec3 at, vel, v0, v1;
	// if(e.ad_classtype != ad_CT_MONFREDDIE || !(xTakes & VR_Limb_Bit(VR_AD_FREDDIE_GUNBONE)) || e.vr_adgun_freddie_off)
	t0 = E (e)->ad_classtype != qk::ad_CT_MONFREDDIE;
	if (!QI (t0))
	{
		t1 = (float)((int)xTakes & (int)qc::VR_Limb_Bit (qk::VR_AD_FREDDIE_GUNBONE));
		t1 = !t1;
	}
	t0 = t0 || t1;
	if (t0 || E (e)->vr_adgun_freddie_off)
	{
		// return;
		return;
	}
	// e.vr_adgun_freddie_off = TRUE;
	e.set (&qfields::vr_adgun_freddie_off, 1.0f);
	// if(!cvar_hget(cvarh_vr_adgun_drops))
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_drops);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector at = ragdollcut(e, 0);
	at = bi::ragdollcut (e, 0.0f);
	// vector vel = ragdollcut(e, 2);
	vel = bi::ragdollcut (e, 2.0f);
	// entity g = CreateThrownWeapon(e, WID_SUPER_NAILGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SUPER_NAILGUN)),
	// at, ragdollcut(e, 1), vel, randomVec(60),
	t0 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (7.0f)).bits ();
	v0 = bi::ragdollcut (e, 1.0f);
	// WeaponIdToThrowDamage(WID_SUPER_NAILGUN));
	v1 = qc::randomVec (60.0f);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (7.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = F (OFS_RETURN);
	g_ = QCALLI (qc::CreateThrownWeapon, e, 7.0f, 0.0f, t0, at, v0, vel, v1);
	// VR_EnemyHeld_Scenery(g); // (vr_enemy_held_drops 0)
	qc::VR_EnemyHeld_Scenery (Ent (g_));
	// if(g != world)
	if (g_ != G->world.ofs ())
	{
		// vr_adgun_freddie_drops++;
		G->vr_adgun_freddie_drops = G->vr_adgun_freddie_drops + 1.0f;
	}
	// WeaponIdToBaseClipSize(WID_SUPER_NAILGUN), at));
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (7.0f);
	bi::dprint (bi::sprintf (qstr::adgun_s_s_gun_arm_off, E (e)->classname.bits (), F (OFS_RETURN), at));
	// };
}

// vr_ad_enemyguns.qc:703
void VR_ADGun_FreddieGibbed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FreddieGibbed);
	float t0;
	int g_;
	glm::vec3 from, at, vel, v0, v1;
	// if(self.ad_classtype != ad_CT_MONFREDDIE || self.vr_adgun_freddie_off)
	if ((self->ad_classtype != qk::ad_CT_MONFREDDIE) || self->vr_adgun_freddie_off)
	{
		// return;
		return;
	}
	// self.vr_adgun_freddie_off = TRUE;
	self.set (&qfields::vr_adgun_freddie_off, 1.0f);
	// if(!cvar_hget(cvarh_vr_adgun_drops))
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_drops);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// makevectors('0 1 0' * self.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->angles.y);
	// vector from = self.origin + '0 0 24';
	from = self->origin + glm::vec3 (0.0f, 0.0f, 24.0f);
	// vector at = from + v_forward * 16 - v_right * 24;
	at = (from + (G->v_forward * 16.0f)) - (G->v_right * 24.0f);
	// traceline(from, at, TRUE, self);
	bi::traceline (from, at, 1.0f, self);
	// at = trace_endpos + (from - trace_endpos) * 0.2 * (trace_fraction < 1);
	at = G->trace_endpos + (((from - G->trace_endpos) * 0.200000003f) * float (G->trace_fraction < 1.0f));
	// vector vel = v_forward * 40 - v_right * 120 + randomVec(40) + '0 0 200';
	v0 = (G->v_forward * 40.0f) - (G->v_right * 120.0f);
	v0 = v0 + qc::randomVec (40.0f);
	vel = v0 + glm::vec3 (0.0f, 0.0f, 200.0f);
	// entity g = CreateThrownWeapon(self, WID_SUPER_NAILGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SUPER_NAILGUN)),
	I (OFS_RETURN) = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (7.0f)).ofs ();
	// at, '0 1 0' * self.angles_y, vel, randomVec(120),
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * self->angles.y;
	t0 = F (OFS_RETURN);
	// WeaponIdToThrowDamage(WID_SUPER_NAILGUN));
	v1 = qc::randomVec (120.0f);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (7.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = F (OFS_RETURN);
	g_ = QCALLI (qc::CreateThrownWeapon, self, 7.0f, 0.0f, t0, at, v0, vel, v1);
	// VR_EnemyHeld_Scenery(g); // (vr_enemy_held_drops 0)
	qc::VR_EnemyHeld_Scenery (Ent (g_));
	// if(g != world)
	if (g_ != G->world.ofs ())
	{
		// vr_adgun_freddie_drops++;
		G->vr_adgun_freddie_drops = G->vr_adgun_freddie_drops + 1.0f;
	}
	// WeaponIdToBaseClipSize(WID_SUPER_NAILGUN), at));
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (7.0f);
	bi::dprint (bi::sprintf (qstr::adgun_s_gibbed_a_super_nailgun, self->classname.bits (), F (OFS_RETURN), at));
	// };
}

// vr_ad_enemyguns.qc:739
void VR_ADGun_FireRocket (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireRocket);
	const Ent self = game::self ();
	// sound(self, VRGetGunChannel(xHand), "soldier/rocket_fire.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::soldier_rocket_fire_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 627586, -2.0f);
	// VR_FireRocketMissile(xHand);
	qc::VR_FireRocketMissile (xHand);
	// VRGunHaptic(xHand, 0.45, 75, 0.9);
	qc::VRGunHaptic (self, xHand, 0.449999988f, 75.0f, 0.899999976f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 3);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               3.0f);
	// };
}

// vr_ad_enemyguns.qc:750
void VR_ADGun_FireGrenade (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireGrenade);
	const Ent self = game::self ();
	// sound(self, VRGetGunChannel(xHand), "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_grenade_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 627617, -2.0f);
	// VR_FireGrenadeMissile(xHand);
	qc::VR_FireGrenadeMissile (xHand);
	// VRGunHaptic(xHand, 0.4, 75, 0.9);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 0.899999976f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
	// };
}

// vr_ad_enemyguns.qc:764
float VR_ADGun_IsElectric (Ent bolt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_IsElectric);
	float t1 = F (86647); // (read before written on a path: the VM's slot)
	float k, t0;
	// float k = bolt.ad_classproj;
	k = E (bolt)->ad_classproj;
	// return !bolt.ad_poisonous && (k == ad_CT_MONARMYPLASMA || k == ad_CT_MONELIMATOR || k == ad_CT_MONCENTURION);
	t0 = !E (bolt)->ad_poisonous;
	if (QI (t0))
	{
		t1 = (k == qk::ad_CT_MONARMYPLASMA) || (k == qk::ad_CT_MONELIMATOR);
		t1 = t1 || (k == qk::ad_CT_MONCENTURION);
	}
	return t0 && t1;
}

// vr_ad_enemyguns.qc:774
float VR_ADGun_BlastPush (Ent xInflictor, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BlastPush);
	// if(xInflictor.ad_classtype == ad_CT_PROJ_PLASMA)
	if (E (xInflictor)->ad_classtype == qk::ad_CT_PROJ_PLASMA)
	{
		// return max(xDamage, cvar_hget(cvarh_vr_ad_plasma_push));
		return qbi::max_ (xDamage, qbi::cvar_hget (G->cvarh_vr_ad_plasma_push));
	}
	// return xDamage;
	return xDamage;
}

// vr_ad_enemyguns.qc:785
void VR_ADGun_BoltFx (glm::vec3 org, glm::vec3 dir, float xHit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BoltFx);
	float ternary_77512;
	glm::vec3 ternary, ternary_77509;
	bool t0;
	// if(cvar_hget(cvarh_vr_adgun_bolt_fx))
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_bolt_fx) != 0.0f;
	if (t0)
	{
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// particle2(xHit ? org - dir * 4 : org, xHit ? dir * -1 : dir, QVR_PARTICLE_PRESET_ELECTRICSPARKS, xHit ? 10 : 8);
		if (xHit != 0.0f)
		{
			ternary = org - (dir * 4.0f);
		}
		else
		{
			ternary = org;
		}
		if (xHit != 0.0f)
		{
			ternary_77509 = dir * -1.0f;
		}
		else
		{
			ternary_77509 = dir;
		}
		if (xHit != 0.0f)
		{
			ternary_77512 = 10.0f;
		}
		else
		{
			ternary_77512 = 8.0f;
		}
		bi::particle2 (ternary, ternary_77509, qk::QVR_PARTICLE_PRESET_ELECTRICSPARKS, ternary_77512);
	}
	// };
}

// vr_ad_enemyguns.qc:797
void VR_ADGun_BoltShock (Ent t, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BoltShock);
	float t1 = F (86647); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(t.flags & FL_MONSTER) && !t.vr_corpse)
	t0 = !(float)((int)E (t)->flags & (int)qk::FL_MONSTER);
	if (QI (t0))
	{
		t1 = !E (t)->vr_corpse;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// bodyshock(t, 0.75);
	bi::bodyshock (t, 0.75f);
	// VR_Shock_Hit(t, xAlive, xAt, xDir);
	qc::VR_Shock_Hit (t, xAlive, xAt, xDir);
	// t.health, t.vr_corpse, max(0, t.vr_shock_until - time)));
	bi::dprint (bi::sprintf (qstr::adgun_bolt_shock_s_alive_before,
	                         E (t)->classname.bits (),
	                         xAlive,
	                         E (t)->health,
	                         E (t)->vr_corpse,
	                         qbi::max_ (0.0f, E (t)->vr_shock_until - G->time)));
	// };
}

// vr_ad_enemyguns.qc:811
void VR_ADGun_PlasmaTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_PlasmaTouch);
	float before, dmg, ternary, t0, t1;
	glm::vec3 dir, at;
	// if(self.ad_touchedvoid || other == self.owner || other.solid == SOLID_TRIGGER || VR_OwnerSpared(other))
	t0 = E (G->self)->ad_touchedvoid;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = G->other == E (G->self)->owner;
	}
	if (((t0 || t1) || E (G->other)->solid == qk::SOLID_TRIGGER) || qc::VR_OwnerSpared (game::self (), G->other))
	{
		// return;
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// vector dir = normalize(self.velocity);
	dir = qbi::normalize (E (G->self)->velocity);
	// VR_Proj_Begin(QVR_PROJ_LASER, self.vr_adgun_dmg); // (every projectile's hit: weapons.qc)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_LASER, E (G->self)->vr_adgun_dmg);
	// vr_ad_ammo = AD_AMMO_CELLS;
	G->vr_ad_ammo = qk::AD_AMMO_CELLS;
	// if(self.vr_adgun_splash > 0)
	if (E (G->self)->vr_adgun_splash > 0.0f)
	{
		// T_RadiusDamage(self, self.owner, self.vr_adgun_splash, other);
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->vr_adgun_splash, G->other);
	}
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// float before = other.health;
		before = E (G->other)->health;
		// float dmg = self.vr_adgun_dmg * vr_proj_factor;
		dmg = E (G->self)->vr_adgun_dmg * G->vr_proj_factor;
		// spawn_touchblood(dmg);
		qc::spawn_touchblood (game::self (), dmg);
		// vector at = vr_proj_at;
		at = G->vr_proj_at;
		// T_Damage(other, self, self.owner, dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
		// vr_adgun_hits = vr_adgun_hits + max(0, before - other.health);
		G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (G->other)->health);
		// VR_ADGun_BoltShock(other, before > 0, at, dir);
		qc::VR_ADGun_BoltShock (G->other, float (before > 0.0f), at, dir);
	}
	// vr_ad_ammo = 0;
	G->vr_ad_ammo = 0.0f;
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 8);
	bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 8.0f);
	// VR_ADGun_BoltFx(self.origin, dir, TRUE);
	qc::VR_ADGun_BoltFx (E (G->self)->origin, dir, 1.0f);
	// ad_SpawnExplosion(random() < 0.3 ? ad_EXPLODE_PLASMA_SMALL : ad_EXPLODE_ELECT_SMALL, self.origin, ad_SOUND_PLASMA_HIT);
	t0 = qbi::random () < 0.300000012f;
	if (QI (t0))
	{
		ternary = qk::ad_EXPLODE_PLASMA_SMALL;
	}
	else
	{
		ternary = qk::ad_EXPLODE_ELECT_SMALL;
	}
	qc::ad_SpawnExplosion (ternary, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
	// ad_entity_remove(self, 1);
	qc::ad_entity_remove (G->self, 1.0f);
	// };
}

// vr_ad_enemyguns.qc:849
void VR_ADGun_FirePlasma (Ent self, float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FirePlasma);
	float kind, speed, t2, t3;
	int ternary, m;
	glm::vec3 dir, v3;
	// sound(self, VRGetGunChannel(xHand), cvar_hget(cvarh_vr_ad_mounted) ? ad_SOUND_PLASMA_FIRE : "vr/derived/plasma_fire.wav", 1,
	t3 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	t2 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
	if (QI (t2))
	{
		ternary = G->ad_SOUND_PLASMA_FIRE;
	}
	else
	{
		ternary = qstr::vr_derived_plasma_fire_wav.id ();
		// ATTN_NORM);
	}
	qc::sound (self, t3, Str (ternary), 1.0f, 1.0f);
	// self.punchangle_x = -1;
	QSETF (self, fld::punchangle_x, 627826, -1.0f);
	// float kind = ad_CT_MONARMYPLASMA;
	kind = qk::ad_CT_MONARMYPLASMA;
	// if(xWid == WID_ADCENTURION || xWid == WID_ADELIMINATOR) { kind = ad_CT_MONCENTURION; }
	if ((xWid == 25.0f) || (xWid == 24.0f))
	{
		kind = qk::ad_CT_MONCENTURION;
	}
	// vector dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	// float speed = max(100, VR_ADGun_Value(xWid, "speed"));
	speed = qbi::max_ (100.0f, qc::VR_ADGun_Value (xWid, qstr::speed));
	// ad_launch_plasma(VRGetMuzzlePos(xHand), dir, kind, speed);
	qc::ad_launch_plasma (self,
	                      (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                          (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                      dir,
	                      kind,
	                      speed);
	// entity m = ad_newmis;
	m = G->ad_newmis.ofs ();
	// m.touch = VR_ADGun_PlasmaTouch;
	Ent (m).set (&qfields::touch, G->VR_ADGun_PlasmaTouch);
	// m.velocity = dir * speed + vrProjectileVelocity(xHand, VR_PROJK_FAST);
	v3 = dir * speed;
	v3 = v3 + qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST);
	Ent (m).set (&qfields::velocity, v3);
	// m.angles = vectoangles(m.velocity);
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	// m.vr_adgun_wid = xWid;
	Ent (m).set (&qfields::vr_adgun_wid, xWid);
	// m.vr_adgun_dmg = VR_ADGun_Value(xWid, "damage");
	Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (xWid, qstr::damage));
	// m.vr_adgun_splash = VR_ADGun_Value(xWid, "splash");
	Ent (m).set (&qfields::vr_adgun_splash, qc::VR_ADGun_Value (xWid, qstr::splash));
	// VR_ShotLaunched(m, xHand); // (its muzzle's crackle: ad_launch_plasma's VR_ADGun_BoltFx, as the monsters')
	qc::VR_ShotLaunched (self, Ent (m), xHand);
	// VRGunHaptic(xHand, 0.3, 60, 0.7);
	qc::VRGunHaptic (self, xHand, 0.300000012f, 60.0f, 0.699999988f);
	// };
}

// vr_ad_enemyguns.qc:881
void VR_ADGun_BoltTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BoltTouch);
	float before, dmg, t0, t1;
	int ternary, ternary_77502;
	// if(self.ad_touchedvoid || other == self.owner || other.solid == SOLID_TRIGGER || VR_OwnerSpared(other))
	t0 = E (G->self)->ad_touchedvoid;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = G->other == E (G->self)->owner;
	}
	if (((t0 || t1) || E (G->other)->solid == qk::SOLID_TRIGGER) || qc::VR_OwnerSpared (game::self (), G->other))
	{
		// return;
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, self.vr_adgun_dmg);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, E (G->self)->vr_adgun_dmg);
	// sound(self, CHAN_WEAPON, random() < 0.3 ? "weapons/bolt_hit1.wav" : "weapons/bolt_hit4.wav", 1, ATTN_NORM);
	t0 = qbi::random () < 0.300000012f;
	if (QI (t0))
	{
		ternary = qstr::weapons_bolt_hit1_wav.id ();
	}
	else
	{
		ternary = qstr::weapons_bolt_hit4_wav.id ();
	}
	qc::sound (G->self, qk::CHAN_WEAPON, Str (ternary), 1.0f, qk::ATTN_NORM);
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// float before = other.health;
		before = E (G->other)->health;
		// float dmg = self.vr_adgun_dmg * vr_proj_factor;
		dmg = E (G->self)->vr_adgun_dmg * G->vr_proj_factor;
		// spawn_touchblood(dmg);
		qc::spawn_touchblood (game::self (), dmg);
		// vr_ad_ammo = AD_AMMO_NAILS;
		G->vr_ad_ammo = qk::AD_AMMO_NAILS;
		// T_Damage(other, self, self.owner, dmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
		// vr_ad_ammo = 0;
		G->vr_ad_ammo = 0.0f;
		// vr_adgun_hits = vr_adgun_hits + max(0, before - other.health);
		G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (G->other)->health);
		// if(cvar_hget(cvarh_vr_debug_shots))
		t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
		if (QI (t0))
		{
			// other.health));
			bi::dprint (bi::sprintf (qstr::adgun_crossbow_bolt_hit_s_for,
			                         E (G->other)->classname.bits (),
			                         dmg,
			                         before,
			                         E (G->other)->health));
		}
		// else
		// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 4);
	}
	else
	{
		bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 4.0f);
		// if(cvar_hget(cvarh_vr_debug_shots))
		t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("adgun: crossbow bolt struck %s at %v\n", other == world ? "the world" : other.classname, self.origin));
			if (G->other == G->world)
			{
				ternary_77502 = qstr::the_world.id ();
			}
			else
			{
				ternary_77502 = E (G->other)->classname.id ();
			}
			bi::dprint (bi::sprintf (qstr::adgun_crossbow_bolt_struck_s_at, ternary_77502, E (G->self)->origin));
		}
		// VR_Proj_End();
	}
	qc::VR_Proj_End ();
	// ad_entity_remove(self, 1);
	qc::ad_entity_remove (G->self, 1.0f);
	// };
}

// vr_ad_enemyguns.qc:923
void VR_ADGun_FireCrossbow (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireCrossbow);
	float speed, drawn, t6;
	int m;
	glm::vec3 dir, org, ofs, groove, v3;
	// sound(self, VRGetGunChannel(xHand), "weapons/crossbow_fire.wav", 1, ATTN_NORM);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_crossbow_fire_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// self.punchangle_x = -1;
	QSETF (self, fld::punchangle_x, 627997, -1.0f);
	// vector dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	// float speed = max(100, VR_ADGun_Value(WID_ADCROSSBOW, "speed"));
	speed = qbi::max_ (100.0f, qc::VR_ADGun_Value (28.0f, qstr::speed));
	// vector org = VRGetMuzzlePos(xHand);
	org = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) + (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	// vector ofs = VR_IMPL_SELECT(xHand, self.offlaunchofs, self.launchofs);
	v3 = self->launchofs * float (xHand != qk::cVR_OffHand);
	ofs = v3 + (self->offlaunchofs * float (xHand == qk::cVR_OffHand));
	// float drawn = 1;
	drawn = 1.0f;
	// if(cvar_hget(cvarh_vr_adgun_crossbow_anim) && ofs != '0 0 0')
	t6 = qbi::cvar_hget (G->cvarh_vr_adgun_crossbow_anim);
	if (t6 && qvne (ofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makevectors(VRGetWeaponFireRot(xHand));
		bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
		// vector groove = org + v_forward * ofs_x + v_right * ofs_y + v_up * ofs_z;
		v3 = (org + (G->v_forward * ofs.x)) + (G->v_right * ofs.y);
		groove = v3 + (G->v_up * ofs.z);
		// traceline(org, groove, TRUE, self);
		bi::traceline (org, groove, 1.0f, self);
		// if(trace_fraction == 1 && !trace_startsolid)
		if ((G->trace_fraction == 1.0f) && (!G->trace_startsolid))
		{
			// org = groove;
			org = groove;
		}
		// drawn = VR_ADXBOW_BOLT_SCALE;
		drawn = 0.75f;
	}
	// ad_launch_projectile(org, dir, ad_CT_PROJ_BOLT1, speed);
	qc::ad_launch_projectile (self, org, dir, qk::ad_CT_PROJ_BOLT1, speed);
	// entity m = ad_newmis;
	m = G->ad_newmis.ofs ();
	// m.scale = drawn;
	Ent (m).set (&qfields::scale, drawn);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t6 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t6))
	{
		// dprint(sprintf("adgun: crossbow bolt launched at %v way %v (from the muzzle %v)\n", org, dir, ofs));
		bi::dprint (bi::sprintf (qstr::adgun_crossbow_bolt_launched_at_v, org, dir, ofs));
	}
	// m.touch = VR_ADGun_BoltTouch;
	Ent (m).set (&qfields::touch, G->VR_ADGun_BoltTouch);
	// m.velocity = dir * speed + vrProjectileVelocity(xHand, VR_PROJK_FAST);
	v3 = dir * speed;
	v3 = v3 + qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST);
	Ent (m).set (&qfields::velocity, v3);
	// m.angles = vectoangles(m.velocity);
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	// m.vr_adgun_wid = WID_ADCROSSBOW;
	Ent (m).set (&qfields::vr_adgun_wid, 28.0f);
	// m.vr_adgun_dmg = VR_ADGun_Value(WID_ADCROSSBOW, "damage");
	Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (28.0f, qstr::damage));
	// VR_ShotLaunched(m, xHand);
	qc::VR_ShotLaunched (self, Ent (m), xHand);
	// VRGunHaptic(xHand, 0.3, 60, 0.7);
	qc::VRGunHaptic (self, xHand, 0.300000012f, 60.0f, 0.699999988f);
	// };
}

// vr_ad_enemyguns.qc:965
void VR_ADGun_FireDefender (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireDefender);
	float pellets, spread;
	glm::vec3 v0;
	// sound(self, VRGetGunChannel(xHand), "enforcer/def_ssg_fire.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::enforcer_def_ssg_fire_wav,
	           1.0f,
	           qk::ATTN_NORM);
	// self.punchangle_x = -3;
	QSETF (G->self, fld::punchangle_x, 628110, -3.0f);
	// float pellets = max(1, rint(VR_ADGun_Value(WID_ADDEFENDER, "pellets")));
	pellets = qbi::max_ (1.0f, qbi::rint (qc::VR_ADGun_Value (23.0f, qstr::pellets)));
	// float spread = max(0, VR_ADGun_Value(WID_ADDEFENDER, "spread"));
	spread = qbi::max_ (0.0f, qc::VR_ADGun_Value (23.0f, qstr::spread));
	// vr_pellet_damage = VR_ADGun_Value(WID_ADDEFENDER, "damage");
	G->vr_pellet_damage = qc::VR_ADGun_Value (23.0f, qstr::damage);
	// FireBullets(xHand, pellets, VRGetWeaponFireRotFwd(xHand), [spread, spread * 0.55, 0]); // (AD's: 0.18 by 0.1)
	QSETV (OFS_RETURN, qc::VRGetWeaponFireRotFwd (game::self (), xHand));
	v0.x = spread;
	v0.y = spread * 0.550000012f;
	v0.z = 0.0f;
	qc::FireBullets (xHand, pellets, QV (OFS_RETURN), v0);
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// VRGunHaptic(xHand, 0.4, 70, 0.9);
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 70.0f, 0.899999976f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
	// };
}

// vr_ad_enemyguns.qc:982
void VR_ADGun_PoisonThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_PoisonThink);
	float before, t0;
	int t1 = I (86683); // (read before written on a path: the VM's slot)
	int v;
	glm::vec3 v0;
	// entity v = self.enemy;
	v = E (G->self)->enemy.ofs ();
	// if(v == world || v.vr_adpoison != self || v.health <= 0 || !v.takedamage || time >= self.attack_finished)
	t0 = v == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QI (E (v)->vr_adpoison != G->self);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (v)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!E (v)->takedamage);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (G->time >= E (G->self)->attack_finished);
	}
	if (t0 || QF (t1))
	{
		// if(v != world && v.vr_adpoison == self)
		t0 = v != G->world.ofs ();
		if (QI (t0))
		{
			t1 = QI (E (v)->vr_adpoison == G->self);
		}
		if (t0 && QF (t1))
		{
			// v.vr_adpoison = world;
			Ent (v).set (&qfields::vr_adpoison, G->world);
		}
		// max(0, self.attack_finished - time)));
		F (OFS_RETURN) = qbi::max_ (0.0f, E (G->self)->attack_finished - G->time);
		bi::dprint (bi::sprintf (qstr::adpoison_s_s_poison_ends_puffs,
		                         E (v)->classname.bits (),
		                         E (G->self)->frags,
		                         E (v)->health,
		                         F (OFS_RETURN)));
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_adgun_stream_fire) > 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) > 0.0f;
	if (QI (t0))
	{
		// particle2(v.origin + (v.mins + v.maxs) * 0.5, (v.maxs - v.mins) * (0.5 / 16), QVR_PARTICLE_PRESET_POISONPUFF, 2);
		v0 = E (v)->origin + ((E (v)->mins + E (v)->maxs) * 0.5f);
		bi::particle2 (v0, (E (v)->maxs - E (v)->mins) * 0.03125f, qk::QVR_PARTICLE_PRESET_POISONPUFF, 2.0f);
		// self.frags = self.frags + 1; // (puffs sent: the tests)
		game::self ().set (&qfields::frags, E (G->self)->frags + 1.0f);
		// else if(!self.cnt)
	}
	else if (!QI (E (G->self)->cnt))
	{
		// particle(v.origin + (v.mins + v.maxs) * 0.5 + randomVec(8), '0 0 10', 56 + rint(random() * 7), 6);
		v0 = E (v)->origin + ((E (v)->mins + E (v)->maxs) * 0.5f);
		v0 = v0 + qc::randomVec (8.0f);
		t0 = 56.0f + qbi::rint (qbi::random () * 7.0f);
		bi::particle (v0, glm::vec3 (0.0f, 0.0f, 10.0f), t0, 6.0f);
	}
	// self.cnt = !self.cnt;
	game::self ().set (&qfields::cnt, !E (G->self)->cnt);
	// if(self.cnt)
	if (E (G->self)->cnt != 0.0f)
	{
		// vr_ad_ammo = AD_AMMO_CELLS;
		G->vr_ad_ammo = qk::AD_AMMO_CELLS;
		// float before = v.health;
		before = E (v)->health;
		// VR_Hit_BeginAs(-1, TRUE); // (poison: no blood, no wound)
		qc::VR_Hit_BeginAs (-1.0f, 1.0f);
		// T_Damage(v, self, self.owner, self.dmg * 0.5);
		qc::T_Damage (Ent (v), G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg * 0.5f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// vr_adgun_hits = vr_adgun_hits + max(0, before - v.health);
		G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (v)->health);
		// vr_ad_ammo = 0;
		G->vr_ad_ammo = 0.0f;
	}
	// self.nextthink = time + 0.25;
	game::self ().set (&qfields::nextthink, G->time + 0.25f);
	// };
}

// vr_ad_enemyguns.qc:1023
void VR_ADGun_Poison (Ent xVictim, Ent xFrom, Ent xBy, float xDps, float xTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Poison);
	float t0, t1;
	int p;
	glm::vec3 v0;
	// if(xDps <= 0 || xTime <= 0 || !xVictim.takedamage || xVictim.health <= 0)
	t1 = xTime <= 0.0f;
	t0 = (xDps <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = !E (xVictim)->takedamage;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (xVictim)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// entity p = xVictim.vr_adpoison;
	p = E (xVictim)->vr_adpoison.ofs ();
	// if(p == world || p.classname != "vr_adpoison" || p.enemy != xVictim)
	t0 = p == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (p)->classname, qstr::vr_adpoison);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (p)->enemy != xVictim;
	}
	if (t0 || t1)
	{
		// p = spawn();
		p = bi::spawn ().ofs ();
		// p.classname = "vr_adpoison";
		Ent (p).set (&qfields::classname, qstr::vr_adpoison);
		// p.enemy = xVictim;
		Ent (p).set (&qfields::enemy, xVictim);
		// p.movetype = MOVETYPE_NONE;
		Ent (p).set (&qfields::movetype, 0.0f);
		// p.solid = SOLID_NOT;
		Ent (p).set (&qfields::solid, 0.0f);
		// p.think = VR_ADGun_PoisonThink;
		Ent (p).set (&qfields::think, G->VR_ADGun_PoisonThink);
		// p.nextthink = time + 0.5;
		Ent (p).set (&qfields::nextthink, G->time + 0.5f);
		// setorigin(p, xVictim.origin);
		bi::setorigin (Ent (p), E (xVictim)->origin);
		// xVictim.vr_adpoison = p;
		xVictim.set (&qfields::vr_adpoison, Ent (p));
		// p.dmg = 0;
		Ent (p).set (&qfields::dmg, 0.0f);
		// p.cnt = 0;
		Ent (p).set (&qfields::cnt, 0.0f);
		// if(cvar_hget(cvarh_vr_adgun_stream_fire) > 0) // (green smoke puffing off it from the first: VR_ADGun_PoisonThink)
		t0 = qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) > 0.0f;
		if (QI (t0))
		{
			// particle2(xVictim.origin + (xVictim.mins + xVictim.maxs) * 0.5, (xVictim.maxs - xVictim.mins) * (0.5 / 16),
			v0 = E (xVictim)->origin + ((E (xVictim)->mins + E (xVictim)->maxs) * 0.5f);
			// QVR_PARTICLE_PRESET_POISONPUFF, 3);
			bi::particle2 (v0, (E (xVictim)->maxs - E (xVictim)->mins) * 0.03125f, qk::QVR_PARTICLE_PRESET_POISONPUFF, 3.0f);
		}
		// p.owner = xBy;
	}
	Ent (p).set (&qfields::owner, xBy);
	// VR_DamageCredit_Inherit(p, xFrom);
	qc::VR_DamageCredit_Inherit (Ent (p), xFrom);
	// p.dmg = max(p.dmg, xDps);
	Ent (p).set (&qfields::dmg, qbi::max_ (E (p)->dmg, xDps));
	// p.attack_finished = max(p.attack_finished, time + xTime);
	Ent (p).set (&qfields::attack_finished, qbi::max_ (E (p)->attack_finished, G->time + xTime));
	// };
}

// vr_ad_enemyguns.qc:1083
float VR_TankField_Strength (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Strength);
	float life;
	// float life = max(0.01, f.vr_tf_end - f.vr_tf_start);
	life = qbi::max_ (0.00999999978f, E (f)->vr_tf_end - E (f)->vr_tf_start);
	// return clamp((f.vr_tf_end - time) / (life * 0.5), 0, 1);
	return qc::clamp ((E (f)->vr_tf_end - G->time) / (life * 0.5f), 0.0f, 1.0f);
}

// vr_ad_enemyguns.qc:1091
float VR_TankField_Reach (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Reach);
	float k;
	// if(f.vr_tf_spread <= 0)
	if (E (f)->vr_tf_spread <= 0.0f)
	{
		// return f.vr_tf_radius;
		return E (f)->vr_tf_radius;
	}
	// float k = clamp((time - f.vr_tf_start) / f.vr_tf_spread, 0, 1);
	k = qc::clamp ((G->time - E (f)->vr_tf_start) / E (f)->vr_tf_spread, 0.0f, 1.0f);
	// return max(8, f.vr_tf_radius * (1 - (1 - k) * (1 - k)));
	return qbi::max_ (8.0f, E (f)->vr_tf_radius * (1.0f - ((1.0f - k) * (1.0f - k))));
}

// vr_ad_enemyguns.qc:1102
void VR_TankField_Loop (Ent f, float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Loop);
	float ternary_77504, ternary_77505, t0;
	int loop, ternary, ternary_77503;
	// if(xLevel == f.vr_tf_level)
	if (xLevel == E (f)->vr_tf_level)
	{
		// return;
		return;
	}
	// string loop = f.vr_tf_kind == 1 ? "ambience/fire1.wav" : (cvar_hget(cvarh_vr_ad_mounted) ? "traps/steam_loop.wav" : "");
	if (E (f)->vr_tf_kind == 1.0f)
	{
		ternary = qstr::ambience_fire1_wav.id ();
	}
	else
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
		if (QI (t0))
		{
			ternary_77503 = qstr::traps_steam_loop_wav.id ();
		}
		else
		{
			ternary_77503 = qstr::empty.id ();
		}
		ternary = ternary_77503;
	}
	loop = ternary;
	// if(xLevel > 0 && loop != "")
	if ((xLevel > 0.0f) && QCPP_SNE (loop, qstr::empty))
	{
		// sound(f, CHAN_BURN, loop, (f.vr_tf_kind == 1 ? 0.9 : 0.6) * xLevel / 4, ATTN_NORM);
		if (E (f)->vr_tf_kind == 1.0f)
		{
			ternary_77504 = 0.899999976f;
		}
		else
		{
			ternary_77504 = 0.600000024f;
		}
		qc::sound (f, qk::CHAN_BURN, Str (loop), (ternary_77504 * xLevel) / 4.0f, 1.0f);
		// vr_tankfield_loops += (f.vr_tf_level <= 0);
		G->vr_tankfield_loops = G->vr_tankfield_loops + (E (f)->vr_tf_level <= 0.0f);
		// else if(f.vr_tf_level > 0)
	}
	else if (E (f)->vr_tf_level > 0.0f)
	{
		// sound(f, CHAN_BURN, "misc/null.wav", 0.1, ATTN_NORM);
		qc::sound (f, qk::CHAN_BURN, qstr::misc_null_wav, 0.100000001f, qk::ATTN_NORM);
		// vr_tankfield_loops = max(0, vr_tankfield_loops - 1);
		G->vr_tankfield_loops = qbi::max_ (0.0f, G->vr_tankfield_loops - 1.0f);
	}
	// f.vr_tf_level = loop != "" ? xLevel : 0;
	if (QI (QCPP_SNE (loop, qstr::empty)))
	{
		ternary_77505 = xLevel;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	f.set (&qfields::vr_tf_level, ternary_77505);
	// };
}

// vr_ad_enemyguns.qc:1123
void VR_TankField_Unwhoosh (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Unwhoosh);
	float t0;
	int ternary;
	// if(!f.vr_tf_hush)
	if (!QI (E (f)->vr_tf_hush))
	{
		// return;
		return;
	}
	// f.vr_tf_hush = 0;
	f.set (&qfields::vr_tf_hush, 0.0f);
	// if(cvar_hget(cvarh_vr_ad_mounted))
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
	if (QI (t0))
	{
		// sound(f, CHAN_WEAPON, f.vr_tf_kind == 2 ? "enforcer/fum_poisonoff.wav" : "enforcer/pyro_flameoff.wav", 0.6, ATTN_NORM);
		if (E (f)->vr_tf_kind == 2.0f)
		{
			ternary = qstr::enforcer_fum_poisonoff_wav.id ();
		}
		else
		{
			ternary = qstr::enforcer_pyro_flameoff_wav.id ();
		}
		qc::sound (f, qk::CHAN_WEAPON, Str (ternary), 0.600000024f, qk::ATTN_NORM);
	}
	// vr_tankfield_whoosh = max(0, vr_tankfield_whoosh - 1);
	G->vr_tankfield_whoosh = qbi::max_ (0.0f, G->vr_tankfield_whoosh - 1.0f);
	// };
}

// vr_ad_enemyguns.qc:1138
void VR_TankField_Damage (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Damage);
	float t4 = F (86693); // (read before written on a path: the VM's slot)
	float fire, scale, top, ternary, burn, dps, ptime, reach, d, t0, t1;
	int e, by, ternary_77519;
	glm::vec3 eye, mid, flat, at;
	// float fire = f.vr_tf_kind == 1;
	fire = E (f)->vr_tf_kind == 1.0f;
	// float scale = max(0, cvar_hget(cvarh_vr_adgun_tank_field_damage));
	scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_damage));
	// float top = f.origin_z + (fire ? 48 : 72);
	t0 = E (f)->origin.z;
	t1 = fire != 0.0f;
	if (QI (t1))
	{
		ternary = 48.0f;
	}
	else
	{
		ternary = 72.0f;
	}
	top = t0 + ternary;
	// float burn = max(0, cvar_hget(cvarh_vr_adgun_tank_burst_burn)) * f.vr_tf_s;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_burn);
	burn = qbi::max_ (0.0f, F (OFS_RETURN)) * E (f)->vr_tf_s;
	// float dps = max(0, cvar_hget(cvarh_vr_adgun_tank_burst_poison)) * f.vr_tf_s * scale;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poison);
	dps = (qbi::max_ (0.0f, F (OFS_RETURN)) * E (f)->vr_tf_s) * scale;
	// float ptime = max(0, cvar_hget(cvarh_vr_adgun_tank_burst_poisontime)) * f.vr_tf_s;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poisontime);
	ptime = qbi::max_ (0.0f, F (OFS_RETURN)) * E (f)->vr_tf_s;
	// vector eye = f.origin + '0 0 16';
	eye = E (f)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// float reach = VR_TankField_Reach(f);
	reach = qc::VR_TankField_Reach (f);
	// for(entity e = findradius(f.origin, reach + 24); e; e = e.chain)
	RadiusList victims (E (f)->origin, reach + 24.0f); // (listed first: a victim's own blast links .chain anew)
	e = victims.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e == f || (!e.takedamage && !(fire && VR_Burn_Can(e))) || e.absmin_z > top || e.absmax_z < f.origin_z - 12)
		t0 = e == f.ofs ();
		if (!QI (t0))
		{
			t1 = !E (e)->takedamage;
			if (QI (t1))
			{
				if (fire != 0.0f)
				{
					F (OFS_RETURN) = qc::VR_Burn_Can (Ent (e));
				}
				t4 = !(fire && F (OFS_RETURN));
			}
			t1 = t1 && t4;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (e)->absmin.z > top;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t4 = E (f)->origin.z - 12.0f;
			t1 = E (e)->absmax.z < t4;
		}
		if (t0 || t1)
		{
			// continue;
			// vector mid = e.origin + (e.mins + e.maxs) * 0.5;
		}
		else
		{
			mid = E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f);
			// vector flat = mid - f.origin;
			flat = mid - E (f)->origin;
			// flat_z = 0;
			flat.z = 0.0f;
			// if(vlen(flat) > reach + max(e.maxs_x, 8))
			t0 = qbi::vlen (flat);
			t1 = reach + qbi::max_ (E (e)->maxs.x, 8.0f);
			if (t0 > t1)
			{
				// continue; // (outside its circle: findradius's ball is wider)
				// traceline(eye, mid, TRUE, f);
			}
			else
			{
				bi::traceline (eye, mid, 1.0f, f);
				// if(trace_fraction < 1 && vlen(trace_endpos - mid) > 24)
				t0 = G->trace_fraction < 1.0f;
				if (QI (t0))
				{
					t1 = qbi::vlen (G->trace_endpos - mid) > 24.0f;
				}
				if (t0 && t1)
				{
					// continue; // (behind a wall)
					// entity by = e == f.owner ? world : f.owner; // (the one who burst it: as anyone, not by himself)
				}
				else
				{
					if (e == E (f)->owner.ofs ())
					{
						ternary_77519 = G->world.ofs ();
					}
					else
					{
						ternary_77519 = E (f)->owner.ofs ();
					}
					by = ternary_77519;
					// if(VR_FuelTank_Is(e))
					t0 = qc::VR_FuelTank_Is (Ent (e)) != 0.0f;
					if (QI (t0))
					{
						// if(fire && !e.vr_fueltank_burstat && e.takedamage)
						t0 = fire != 0.0f;
						if (QI (t0))
						{
							t0 = !E (e)->vr_fueltank_burstat;
						}
						t1 = E (e)->takedamage;
						if ((fire && t0) && t1)
						{
							// e.vr_fueltank_burstat = time + 0.15 + random() * 0.15; // (another tank in the flames: it bursts too)
							t0 = G->time + 0.150000006f;
							t1 = qbi::random () * 0.150000006f;
							t0 = t0 + t1;
							t1 = QF (QCPP_ADDRESS (e, fld::vr_fueltank_burstat, 628618));
							QCPP_STOREP (QI (t1), QI (t0));
							// e.enemy = by;
							Ent (e).set (&qfields::enemy, Ent (by));
						}
						// continue;
						// vr_tankfield_hits++;
					}
					else
					{
						G->vr_tankfield_hits = G->vr_tankfield_hits + 1.0f;
						// vector at = mid;
						at = mid;
						// at_z = max(e.absmin_z + 4, f.origin_z + 4); // (its feet in the flames)
						t1 = E (f)->origin.z + 4.0f;
						at.z = qbi::max_ (E (e)->absmin.z + 4.0f, t1);
						// if(!fire)
						if (!QI (fire))
						{
							// VR_ADGun_Poison(e, f, by, dps, ptime);
							qc::VR_ADGun_Poison (Ent (e), f, Ent (by), dps, ptime);
							// continue;
							// if(pointcontents(at) <= CONTENT_WATER)
						}
						else
						{
							if (bi::pointcontents (at) <= qk::CONTENT_WATER)
							{
								// continue;
								// vr_burn_len = burn;
							}
							else
							{
								G->vr_burn_len = burn;
								// VR_Burn_Ignite(e, by, at, '0 0 1', VR_BURN_TOUCH);
								qc::VR_Burn_Ignite (Ent (e), Ent (by), at, glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f);
								// vr_burn_len = 0;
								G->vr_burn_len = 0.0f;
								// float d = cvar_hget(cvarh_vr_burn_damage) * VR_TANKFIELD_TICK * scale;
								d = (qbi::cvar_hget (G->cvarh_vr_burn_damage) * qk::VR_TANKFIELD_TICK) * scale;
								// if(d > 0 && e.takedamage && e.health > 0 && (e.flags & (FL_CLIENT | FL_MONSTER)))
								t1 = E (e)->takedamage;
								t0 = (d > 0.0f) && t1;
								if (QI (t0))
								{
									t1 = E (e)->health > 0.0f;
								}
								t0 = t0 && t1;
								if (QI (t0))
								{
									t1 = (float)((int)E (e)->flags & (int)40.0f);
								}
								if (t0 && t1)
								{
									// VR_Hit_Begin(QVR_HITKIND_NONE, -1, at, '0 0 1');
									qc::VR_Hit_Begin (0.0f, -1.0f, at, glm::vec3 (0.0f, 0.0f, 1.0f));
									// T_Damage(e, f, by, d);
									qc::T_Damage (Ent (e), f, Ent (by), d);
									// VR_Hit_End();
									qc::VR_Hit_End ();
								}
								// }
							}
						}
					}
				}
			}
		}
		e = victims.next ();
	}
	// };
}

// vr_ad_enemyguns.qc:1208
float VR_TankField_Spot (Ent f, float xReach)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Spot);
	float a, r, t0;
	glm::vec3 p, v0;
	// float a = random() * 6.2831853;
	a = qbi::random () * 6.28318548f;
	// vr_tankfield_out = sqrt(random());
	G->vr_tankfield_out = qbi::sqrt (qbi::random ());
	// float r = vr_tankfield_out * xReach;
	r = G->vr_tankfield_out * xReach;
	// vector p = f.origin + '1 0 0' * (cos(a) * r) + '0 1 0' * (sin(a) * r);
	v0 = E (f)->origin;
	t0 = qbi::cos (a) * r;
	v0 = v0 + (glm::vec3 (1.0f, 0.0f, 0.0f) * t0);
	t0 = qbi::sin (a) * r;
	p = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t0);
	// traceline(f.origin + '0 0 16', p + '0 0 16', TRUE, f);
	bi::traceline (E (f)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), p + glm::vec3 (0.0f, 0.0f, 16.0f), 1.0f, f);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// return FALSE; // (a wall in the way: not through it)
		return 0.0f;
	}
	// traceline(p + '0 0 16', p - '0 0 48', TRUE, f);
	bi::traceline (p + glm::vec3 (0.0f, 0.0f, 16.0f), p - glm::vec3 (0.0f, 0.0f, 48.0f), 1.0f, f);
	// if(trace_fraction >= 1)
	if (G->trace_fraction >= 1.0f)
	{
		// return FALSE; // (no ground there: a ledge)
		return 0.0f;
	}
	// vr_tankfield_spot = trace_endpos + '0 0 1';
	G->vr_tankfield_spot = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f);
	// return TRUE;
	return 1.0f;
}

// vr_ad_enemyguns.qc:1228
float VR_TankField_SomeOf (float x)
{
	const FnFrame frame (fnum::VR_TankField_SomeOf);
	float t0;
	// float(float x) VR_TankField_SomeOf = { return floor(max(0, x) + random()); };
	t0 = qbi::max_ (0.0f, x);
	return qbi::floor (t0 + qbi::random ());
}

// vr_ad_enemyguns.qc:1237
void VR_TankField_Look (Ent f, float xStrength, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Look);
	float reach, area, per, i, n, burst, ternary, edge, t0, t1;
	glm::vec3 look, v0, v1;
	// float reach = VR_TankField_Reach(f);
	reach = qc::VR_TankField_Reach (f);
	// float area = clamp(reach * reach / 1600, 0.25, 9); // (a full tank's 96: 5.8)
	area = qc::clamp ((reach * reach) / 1600.0f, 0.25f, 9.0f);
	// float per = xDt / 0.1;
	per = xDt / 0.100000001f;
	// float i = 0, n = 0;
	i = 0.0f;
	n = 0.0f;
	// vector look = '1 0 0' + '0 1 0' * (0.55 + 0.45 * xStrength) + '0 0 1' * (0.3 + 0.7 * xStrength);
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) + (glm::vec3 (0.0f, 1.0f, 0.0f) * (0.550000012f + (0.449999988f * xStrength)));
	look = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (0.300000012f + (0.699999988f * xStrength)));
	// if(f.vr_tf_kind == 1)
	if (E (f)->vr_tf_kind == 1.0f)
	{
		// n = VR_TankField_SomeOf(max(0, cvar_hget(cvarh_vr_adgun_tank_field_flames)) * area * 3 * per * (0.25 + 0.75 * xStrength));
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_flames)) * area;
		n = qc::VR_TankField_SomeOf (((t0 * 3.0f) * per) * (0.25f + (0.75f * xStrength)));
		// for(i = 0; i < n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			// if(VR_TankField_Spot(f, reach) && (pointcontents(vr_tankfield_spot + '0 0 4') > CONTENT_WATER))
			t0 = qc::VR_TankField_Spot (f, reach);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = bi::pointcontents (G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f)) > qk::CONTENT_WATER;
			}
			if (t0 && t1)
			{
				// particle2(vr_tankfield_spot, look, QVR_PARTICLE_PRESET_TANKFIRE, 2 + floor(2 * xStrength * random() + 0.5));
				t0 = 2.0f * xStrength;
				t0 = t0 * qbi::random ();
				t0 = 2.0f + qbi::floor (t0 + 0.5f);
				bi::particle2 (G->vr_tankfield_spot, look, qk::QVR_PARTICLE_PRESET_TANKFIRE, t0);
				// vr_tankfield_fx_fire++;
				G->vr_tankfield_fx_fire = G->vr_tankfield_fx_fire + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// n = VR_TankField_SomeOf(max(0, cvar_hget(cvarh_vr_adgun_tank_field_smoke)) * clamp(area * 0.45, 0.5, 4) * per * xStrength);
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_smoke));
		t0 = t0 * qc::clamp (area * 0.449999988f, 0.5f, 4.0f);
		n = qc::VR_TankField_SomeOf ((t0 * per) * xStrength);
		// for(i = 0; i < n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			// if(VR_TankField_Spot(f, reach) && (pointcontents(vr_tankfield_spot + '0 0 4') > CONTENT_WATER))
			t0 = qc::VR_TankField_Spot (f, reach);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = bi::pointcontents (G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f)) > qk::CONTENT_WATER;
			}
			if (t0 && t1)
			{
				// particle2(vr_tankfield_spot, look, QVR_PARTICLE_PRESET_TANKSMOKE, 1);
				bi::particle2 (G->vr_tankfield_spot, look, qk::QVR_PARTICLE_PRESET_TANKSMOKE, 1.0f);
				// vr_tankfield_fx_smoke++;
				G->vr_tankfield_fx_smoke = G->vr_tankfield_fx_smoke + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// return;
		return;
	}
	// float burst = (time - f.vr_tf_start < f.vr_tf_spread + 0.3) ? 4 : 1; // (thick at once: a smoke bomb going off)
	if ((G->time - E (f)->vr_tf_start) < (E (f)->vr_tf_spread + 0.300000012f))
	{
		ternary = 4.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	burst = ternary;
	// n = VR_TankField_SomeOf(max(0, cvar_hget(cvarh_vr_adgun_tank_field_cloud)) * clamp(area, 0.5, 9) * per * burst);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_cloud));
	t0 = t0 * qc::clamp (area, 0.5f, 9.0f);
	n = qc::VR_TankField_SomeOf ((t0 * per) * burst);
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// if(VR_TankField_Spot(f, reach))
		t0 = qc::VR_TankField_Spot (f, reach) != 0.0f;
		if (QI (t0))
		{
			// float edge = clamp((1 - vr_tankfield_out) * 3, 0.3, 1); // (thinner toward its edge)
			edge = qc::clamp ((1.0f - G->vr_tankfield_out) * 3.0f, 0.300000012f, 1.0f);
			// particle2(vr_tankfield_spot, '1.5 0 0' + '0 1 0' * (0.7 + 0.3 * reach / max(1, f.vr_tf_radius)) +
			t0 = 0.300000012f * reach;
			t0 = t0 / qbi::max_ (1.0f, E (f)->vr_tf_radius);
			v0 = glm::vec3 (1.5f, 0.0f, 0.0f) + (glm::vec3 (0.0f, 1.0f, 0.0f) * (0.699999988f + t0));
			// '0 0 1' * (edge * xStrength), QVR_PARTICLE_PRESET_TANKCLOUD, 1);
			bi::particle2 (G->vr_tankfield_spot,
			               v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (edge * xStrength)),
			               qk::QVR_PARTICLE_PRESET_TANKCLOUD,
			               1.0f);
			// vr_tankfield_fx_cloud++;
			G->vr_tankfield_fx_cloud = G->vr_tankfield_fx_cloud + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// n = VR_TankField_SomeOf(max(0, cvar_hget(cvarh_vr_adgun_tank_field_flames)) * area * 0.5 * per * xStrength);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_flames)) * area;
	n = qc::VR_TankField_SomeOf (((t0 * 0.5f) * per) * xStrength);
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// if(VR_TankField_Spot(f, reach))
		t0 = qc::VR_TankField_Spot (f, reach) != 0.0f;
		if (QI (t0))
		{
			// particle2(vr_tankfield_spot + '0 0 4', '0 0 0.15' + randomVec(0.08), QVR_PARTICLE_PRESET_ADPOISON, 1);
			v0 = G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f);
			v1 = glm::vec3 (0.0f, 0.0f, 0.150000006f) + qc::randomVec (0.0799999982f);
			bi::particle2 (v0, v1, qk::QVR_PARTICLE_PRESET_ADPOISON, 1.0f);
		}
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_ad_enemyguns.qc:1301
void VR_TankFlame_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankFlame_Think);
	float s, u, v, t0;
	// if(time >= self.vr_tfm_end)
	if (G->time >= self->vr_tfm_end)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// float s = self.vr_tfm_size;
	s = self->vr_tfm_size;
	// if(time < self.vr_tfm_arrive)
	if (G->time < self->vr_tfm_arrive)
	{
		// float u = clamp((time - self.vr_tfm_born) / max(0.01, self.vr_tfm_arrive - self.vr_tfm_born), 0, 1);
		t0 = G->time - self->vr_tfm_born;
		u = qc::clamp (t0 / qbi::max_ (0.00999999978f, self->vr_tfm_arrive - self->vr_tfm_born), 0.0f, 1.0f);
		// s = s * (1.6 - 0.6 * u * u); // (large on its way out)
		s = s * (1.60000002f - ((0.600000024f * u) * u));
		// else if(self.velocity != '0 0 0')
	}
	else if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(self, self.vr_tfm_spot);
		bi::setorigin (self, self->vr_tfm_spot);
	}
	// if(time > self.vr_tfm_fade)
	if (G->time > self->vr_tfm_fade)
	{
		// float v = clamp((self.vr_tfm_end - time) / max(0.01, self.vr_tfm_end - self.vr_tfm_fade), 0, 1);
		t0 = self->vr_tfm_end - G->time;
		v = qc::clamp (t0 / qbi::max_ (0.00999999978f, self->vr_tfm_end - self->vr_tfm_fade), 0.0f, 1.0f);
		// self.alpha = max(0.03, v);
		self.set (&qfields::alpha, qbi::max_ (0.0299999993f, v));
		// s = s * (0.45 + 0.55 * v);
		s = s * (0.449999988f + (0.550000012f * v));
	}
	// self.scale = s;
	self.set (&qfields::scale, s);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// vr_ad_enemyguns.qc:1330
void VR_TankField_Flames (Ent f, float s, float xLife)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Flames);
	float n, spread, lit, i, tries, ok, ternary, t0, t1;
	int m;
	glm::vec3 v0;
	// float n = floor(max(0, cvar_hget(cvarh_vr_adgun_tank_field_models)) * s + 0.5);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_models)) * s;
	n = qbi::floor (t0 + 0.5f);
	// float spread = max(0.05, f.vr_tf_spread);
	spread = qbi::max_ (0.0500000007f, E (f)->vr_tf_spread);
	// float lit = FALSE;
	lit = 0.0f;
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// float tries = 0;
		tries = 0.0f;
		// float ok = FALSE;
		ok = 0.0f;
		// while(!ok && tries < 4)
		for (;;)
		{
			frame.loop ();
			if (!((!ok) && (tries < 4.0f)))
				break;
			// ok = (VR_TankField_Spot(f, f.vr_tf_radius * 0.9) && (pointcontents(vr_tankfield_spot + '0 0 4') > CONTENT_WATER));
			t0 = qc::VR_TankField_Spot (f, E (f)->vr_tf_radius * 0.899999976f);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = bi::pointcontents (G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f)) > qk::CONTENT_WATER;
			}
			ok = t0 && t1;
			// tries++;
			tries = tries + 1.0f;
		}
		// }
		// if(!ok)
		if (!QI (ok))
		{
			// continue;
			// entity m = spawn();
		}
		else
		{
			m = bi::spawn ().ofs ();
			// m.classname = "vr_tankflame";
			Ent (m).set (&qfields::classname, qstr::vr_tankflame);
			// m.owner = f;
			Ent (m).set (&qfields::owner, f);
			// m.movetype = MOVETYPE_NOCLIP;
			Ent (m).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
			// m.solid = SOLID_NOT;
			Ent (m).set (&qfields::solid, 0.0f);
			// setmodel(m, "progs/flame2.mdl");
			bi::setmodel (Ent (m), qstr::progs_flame2_mdl);
			// setsize(m, '0 0 0', '0 0 0');
			bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			// m.frame = 1; // (the large flame)
			Ent (m).set (&qfields::frame, 1.0f);
			// m.angles_y = random() * 360;
			t0 = qbi::random () * 360.0f;
			QSETF (m, fld::angles_y, 629050, t0);
			// setorigin(m, f.origin);
			bi::setorigin (Ent (m), E (f)->origin);
			// m.vr_tfm_spot = vr_tankfield_spot;
			Ent (m).set (&qfields::vr_tfm_spot, G->vr_tankfield_spot);
			// m.vr_tfm_born = time;
			Ent (m).set (&qfields::vr_tfm_born, G->time);
			// m.vr_tfm_arrive = time + spread * (0.6 + 0.4 * vr_tankfield_out);
			Ent (m).set (&qfields::vr_tfm_arrive,
			             G->time + (spread * (0.600000024f + (0.400000006f * G->vr_tankfield_out))));
			// m.velocity = (m.vr_tfm_spot - f.origin) * (1 / (m.vr_tfm_arrive - time));
			v0 = (E (m)->vr_tfm_spot - E (f)->origin) * (1.0f / (E (m)->vr_tfm_arrive - G->time));
			Ent (m).set (&qfields::velocity, v0);
			// m.vr_tfm_end = time + xLife * (0.55 + 0.4 * random());
			t0 = 0.400000006f * qbi::random ();
			Ent (m).set (&qfields::vr_tfm_end, G->time + (xLife * (0.550000012f + t0)));
			// m.vr_tfm_fade = m.vr_tfm_end - min(1.2, xLife * 0.25);
			t0 = E (m)->vr_tfm_end;
			t0 = t0 - qbi::min_ (1.20000005f, xLife * 0.25f);
			Ent (m).set (&qfields::vr_tfm_fade, t0);
			// m.vr_tfm_size = (0.75 + 0.45 * random()) * (0.7 + 0.3 * s);
			t0 = 0.449999988f * qbi::random ();
			t0 = (0.75f + t0) * (0.699999988f + (0.300000012f * s));
			Ent (m).set (&qfields::vr_tfm_size, t0);
			// m.scale = m.vr_tfm_size * 1.6;
			Ent (m).set (&qfields::scale, E (m)->vr_tfm_size * 1.60000002f);
			// m.alpha = lit ? 1 : 0; // (the first lights its place)
			if (lit != 0.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			Ent (m).set (&qfields::alpha, ternary);
			// lit = TRUE;
			lit = 1.0f;
			// m.think = VR_TankFlame_Think;
			Ent (m).set (&qfields::think, G->VR_TankFlame_Think);
			// m.nextthink = time + 0.05;
			Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
			// vr_tankflame_made++;
			G->vr_tankflame_made = G->vr_tankflame_made + 1.0f;
			// }
		}
		i = i + 1.0f;
	}
	// };
}

// vr_ad_enemyguns.qc:1374
void VR_TankField_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Think);
	float k, ternary_77501, t0, t1;
	int ternary;
	// if(self.vr_tf_hush && time >= self.vr_tf_hush)
	t0 = E (G->self)->vr_tf_hush;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = G->time >= E (G->self)->vr_tf_hush;
	}
	if (t0 && t1)
	{
		// VR_TankField_Unwhoosh(self);
		qc::VR_TankField_Unwhoosh (G->self);
	}
	// if(time >= self.vr_tf_end)
	if (G->time >= E (G->self)->vr_tf_end)
	{
		// VR_TankField_Loop(self, 0);
		qc::VR_TankField_Loop (G->self, 0.0f);
		// if(!self.vr_tf_hush)
		if (!QI (E (G->self)->vr_tf_hush))
		{
			// if(cvar_hget(cvarh_developer))
			t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
			if (QI (t0))
			{
				// dprint(sprintf("adgun: a tank's %s field at %v gone after %.1f s\n", self.vr_tf_kind == 1 ? "fire" : "poison",
				if (E (G->self)->vr_tf_kind == 1.0f)
				{
					ternary = qstr::fire.id ();
				}
				else
				{
					ternary = qstr::poison.id ();
					// self.origin, time - self.vr_tf_start));
				}
				bi::dprint (
				    bi::sprintf (qstr::adgun_a_tank_s_s_field, ternary, E (G->self)->origin, G->time - E (G->self)->vr_tf_start));
			}
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// self.nextthink = self.vr_tf_hush;
		game::self ().set (&qfields::nextthink, E (G->self)->vr_tf_hush);
		// return;
		return;
	}
	// float k = VR_TankField_Strength(self);
	k = qc::VR_TankField_Strength (G->self);
	// VR_TankField_Loop(self, ceil(k * 4));
	qc::VR_TankField_Loop (G->self, qbi::ceil (k * 4.0f));
	// VR_TankField_Look(self, k, clamp(time - self.vr_tf_looked, 0.01, 0.2));
	F (OFS_RETURN) = qc::clamp (G->time - E (G->self)->vr_tf_looked, 0.00999999978f, 0.200000003f);
	qc::VR_TankField_Look (G->self, k, F (OFS_RETURN));
	// self.vr_tf_looked = time;
	game::self ().set (&qfields::vr_tf_looked, G->time);
	// if(time >= self.vr_tf_tick)
	if (G->time >= E (G->self)->vr_tf_tick)
	{
		// self.vr_tf_tick = time + VR_TANKFIELD_TICK;
		game::self ().set (&qfields::vr_tf_tick, G->time + qk::VR_TANKFIELD_TICK);
		// VR_TankField_Damage(self);
		qc::VR_TankField_Damage (G->self);
	}
	// self.nextthink = time + (time - self.vr_tf_start < self.vr_tf_spread ? 0.05 : 0.1); // (spreading: smoothly)
	if ((G->time - E (G->self)->vr_tf_start) < E (G->self)->vr_tf_spread)
	{
		ternary_77501 = 0.0500000007f;
	}
	else
	{
		ternary_77501 = 0.100000001f;
	}
	game::self ().set (&qfields::nextthink, G->time + ternary_77501);
	// };
}

// vr_ad_enemyguns.qc:1410
Ent VR_TankField_Make (glm::vec3 at, float poison, float s, float xFuel, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Make);
	float ternary, life, ternary_77509, ternary_77510;
	int f, ternary_77511, ternary_77512, t0;
	// entity f = spawn();
	f = bi::spawn ().ofs ();
	// f.classname = "vr_tankfield";
	Ent (f).set (&qfields::classname, qstr::vr_tankfield);
	// f.movetype = MOVETYPE_NONE;
	Ent (f).set (&qfields::movetype, 0.0f);
	// f.solid = SOLID_NOT;
	Ent (f).set (&qfields::solid, 0.0f);
	// traceline(at, at - '0 0 1024', TRUE, world);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 1024.0f), 1.0f, G->world);
	// setorigin(f, trace_endpos + '0 0 1'); // (on the ground under it: a tank thrown up by another's blast too)
	bi::setorigin (Ent (f), G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
	// f.owner = xBy;
	Ent (f).set (&qfields::owner, xBy);
	// f.vr_tf_kind = poison ? 2 : 1;
	if (poison != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	Ent (f).set (&qfields::vr_tf_kind, ternary);
	// f.vr_tf_s = s;
	Ent (f).set (&qfields::vr_tf_s, s);
	// f.vr_tf_start = time;
	Ent (f).set (&qfields::vr_tf_start, G->time);
	// float life = xFuel > 0 ? max(0, cvar_hget(cvarh_vr_adgun_tank_field_time)) * s : 0;
	if (xFuel > 0.0f)
	{
		ternary_77509 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_time)) * s;
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	life = ternary_77509;
	// f.vr_tf_end = time + life;
	Ent (f).set (&qfields::vr_tf_end, G->time + life);
	// f.vr_tf_radius = max(16, cvar_hget(cvarh_vr_adgun_tank_field_radius)) * s;
	t0 = QI (qbi::max_ (16.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_radius)) * s);
	Ent (f).set (&qfields::vr_tf_radius, QF (t0));
	// f.vr_tf_tick = time + 0.2; // (the burst's own reach first)
	Ent (f).set (&qfields::vr_tf_tick, G->time + 0.200000003f);
	// f.vr_tf_spread = max(0, cvar_hget(cvarh_vr_adgun_tank_field_spread));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_spread);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	Ent (f).set (&qfields::vr_tf_spread, F (OFS_RETURN));
	// f.vr_tf_looked = time;
	Ent (f).set (&qfields::vr_tf_looked, G->time);
	// f.think = VR_TankField_Think;
	Ent (f).set (&qfields::think, G->VR_TankField_Think);
	// f.nextthink = time + (f.vr_tf_spread > 0 ? 0.05 : 0.1);
	if (E (f)->vr_tf_spread > 0.0f)
	{
		ternary_77510 = 0.0500000007f;
	}
	else
	{
		ternary_77510 = 0.100000001f;
	}
	Ent (f).set (&qfields::nextthink, G->time + ternary_77510);
	// if(xFuel > 0)
	if (xFuel > 0.0f)
	{
		// if(cvar_hget(cvarh_vr_ad_mounted))
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f);
		if (t0)
		{
			// AD_WeaponsOnDemand(); // (the whoosh, its end, the hiss: precached as a burst comes, any map)
			qc::AD_WeaponsOnDemand ();
			// sound(f, CHAN_WEAPON, poison ? "enforcer/fum_poisonon.wav" : "enforcer/pyro_flameon.wav", 1, ATTN_NORM);
			if (poison != 0.0f)
			{
				ternary_77511 = qstr::enforcer_fum_poisonon_wav.id ();
			}
			else
			{
				ternary_77511 = qstr::enforcer_pyro_flameon_wav.id ();
			}
			qc::sound (Ent (f), qk::CHAN_WEAPON, Str (ternary_77511), 1.0f, qk::ATTN_NORM);
			// f.vr_tf_hush = time + VR_TANKFIELD_HUSH;
			Ent (f).set (&qfields::vr_tf_hush, G->time + qk::VR_TANKFIELD_HUSH);
			// vr_tankfield_whoosh++;
			G->vr_tankfield_whoosh = G->vr_tankfield_whoosh + 1.0f;
		}
		// sound(f, CHAN_BODY, "weapons/r_exp3.wav", 0.4 + 0.6 * (s - 0.4) / 0.6, ATTN_NORM);
		qc::sound (Ent (f),
		           qk::CHAN_BODY,
		           qstr::weapons_r_exp3_wav,
		           0.400000006f + ((0.600000024f * (s - 0.400000006f)) / 0.600000024f),
		           qk::ATTN_NORM);
	}
	// if(life > 0)
	if (life > 0.0f)
	{
		// vr_tankfield_made++;
		G->vr_tankfield_made = G->vr_tankfield_made + 1.0f;
		// VR_TankField_Loop(f, 4);
		qc::VR_TankField_Loop (Ent (f), 4.0f);
		// VR_TankField_Look(f, 1, 0.05); // (its first flames or puffs at the tank at once)
		qc::VR_TankField_Look (Ent (f), 1.0f, 0.0500000007f);
		// if(!poison)
		if (!QI (poison))
		{
			// VR_TankField_Flames(f, s, life);
			qc::VR_TankField_Flames (Ent (f), s, life);
		}
		// if(cvar_hget(cvarh_developer))
		t0 = QI (qbi::cvar_hget (G->cvarh_developer) != 0.0f);
		if (!t0)
		{
			return Ent (f);
		}
		// dprint(sprintf("adgun: a tank's %s field at %v: %.1f s, reach %.0f\n", poison ? "poison" : "fire", f.origin, life,
		if (poison != 0.0f)
		{
			ternary_77512 = qstr::poison.id ();
		}
		else
		{
			ternary_77512 = qstr::fire.id ();
			// f.vr_tf_radius));
		}
		bi::dprint (bi::sprintf (qstr::adgun_a_tank_s_s_field_2, ternary_77512, E (f)->origin, life, E (f)->vr_tf_radius));
		// return f;
		return Ent (f);
	}
	// else if(!f.vr_tf_hush)
	if (!QI (E (f)->vr_tf_hush))
	{
		// f.nextthink = time + 0.1; // (nothing to play: gone at its first think)
		Ent (f).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// return f;
	return Ent (f);
}

// vr_ad_enemyguns.qc:1464
void VR_FuelTank_Burst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Burst);
	// VR_FuelTank_BurstNow(self, self.enemy);
	F (OFS_PARM1) = E (G->self)->enemy.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	QCPP_CALL (629349, 2, qct::VR_FuelTank_BurstNow);
	// };
}

// vr_ad_enemyguns.qc:1470
void VR_FuelTank_BurstNow (Ent t, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_BurstNow);
	float t4 = F (86683); // (read before written on a path: the VM's slot)
	float worn, poison, full, ternary_77509, fuel, ternary_77511, f, ternary_77513, s, radius, blast, ternary_77521,
	    burn, dps, ptime, n, i, ternary_77530, k, t0;
	int m, ternary, g_, ternary_77505, ternary_77507, dropped, field, e, by, ternary_77538, ternary_77542,
	    ternary_77543, ternary_77544;
	glm::vec3 at, d, mid, dir, v0;
	// if(!VR_FuelTank_Is(t) || !t.modelindex)
	t0 = !qc::VR_FuelTank_Is (t);
	if (!QI (t0))
	{
		t4 = !E (t)->modelindex;
	}
	if (t0 || t4)
	{
		// return;
		return;
	}
	// float worn = t.classname == "vr_fueltank_worn";
	worn = QCPP_SEQ (E (t)->classname, qstr::vr_fueltank_worn);
	// entity m = worn ? t.owner : world; // (its wearer)
	if (worn != 0.0f)
	{
		ternary = E (t)->owner.ofs ();
	}
	else
	{
		ternary = G->world.ofs ();
	}
	m = ternary;
	// entity g = worn ? VR_FuelTank_WornGun(t) : VR_FuelTank_Gun(t);
	if (worn != 0.0f)
	{
		t0 = qc::VR_FuelTank_WornGun (t).bits ();
		ternary_77505 = QI (t0);
	}
	else
	{
		ternary_77505 = qc::VR_FuelTank_Gun (t).ofs ();
	}
	g_ = ternary_77505;
	// float poison = g ? (g.weapon == WID_ADFUMIGATOR) : (t.model == "progs/vr_fueltank.mdl#7");
	if (g_)
	{
		ternary_77507 = QI (E (g_)->weapon == 27.0f);
	}
	else
	{
		ternary_77507 = QI (QCPP_SEQ (E (t)->model, qstr::progs_vr_fueltank_mdl_7));
	}
	poison = QF (ternary_77507);
	// float full = g ? WeaponIdToBaseClipSize(g.weapon) : 0;
	if (g_)
	{
		t0 = qc::WeaponIdToBaseClipSize (E (g_)->weapon);
		ternary_77509 = t0;
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	full = ternary_77509;
	// float fuel = (g && g.weaponinst) ? g.weaponinst.wi_clip : 0;
	if (QF (g_) && E (g_)->weaponinst.bits ())
	{
		ternary_77511 = E (E (g_)->weaponinst)->wi_clip;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	fuel = ternary_77511;
	// float f = full > 0 ? clamp(fuel / full, 0, 1) : 0;
	if (full > 0.0f)
	{
		t0 = qc::clamp (fuel / full, 0.0f, 1.0f);
		ternary_77513 = t0;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	f = ternary_77513;
	// if(!g && t.vr_hosecut)
	if (QCPP_ENOT (g_) && E (t)->vr_hosecut)
	{
		// f = clamp(t.vr_fueltank_fuel, 0, 1); // (cut free of its gun: the fuel it kept; "Cutting the hose")
		f = qc::clamp (E (t)->vr_fueltank_fuel, 0.0f, 1.0f);
		// fuel = f;
		fuel = f;
	}
	// vector at = t.origin + (t.mins + t.maxs) * 0.5;
	at = E (t)->origin + ((E (t)->mins + E (t)->maxs) * 0.5f);
	// if(!worn)
	if (!QI (worn))
	{
		// VR_Carry_Forget(t); // (a hand holding it lets go)
		qc::VR_Carry_Forget (t);
	}
	// if(g)
	if (g_)
	{
		// g.weaponflags = g.weaponflags | QVR_WPNFLAG_TANK_BURST;
		Ent (g_).set (&qfields::weaponflags, (float)((int)E (g_)->weaponflags | (int)qk::QVR_WPNFLAG_TANK_BURST));
		// if(g.weaponinst)
		if (E (g_)->weaponinst)
		{
			// g.weaponinst.wi_clip = 0;
			E (g_)->weaponinst.set (&qfields::wi_clip, 0.0f);
		}
		// g.vr_depleted = TRUE;
		Ent (g_).set (&qfields::vr_depleted, 1.0f);
		// g.vr_fuellink = world;
		Ent (g_).set (&qfields::vr_fuellink, G->world);
	}
	// if(worn && g)
	if (worn && QF (g_))
	{
		// m.vr_ag_wflags = m.vr_ag_wflags | QVR_WPNFLAG_TANK_BURST;
		Ent (m).set (&qfields::vr_ag_wflags, (float)((int)E (m)->vr_ag_wflags | (int)qk::QVR_WPNFLAG_TANK_BURST));
		// m.vr_ag_reserve = 0;
		Ent (m).set (&qfields::vr_ag_reserve, 0.0f);
		// makevectors('0 1 0' * m.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
		// entity dropped = VR_AG_DropHeld(m, v_forward * 120 + v_right * crandom() * 60 + '0 0 140');
		v0 = G->v_forward * 120.0f;
		F (OFS_RETURN) = qc::crandom ();
		dropped = qc::VR_AG_DropHeld (Ent (m),
		                              (v0 + ((G->v_right * F (OFS_RETURN)) * 60.0f)) + glm::vec3 (0.0f, 0.0f, 140.0f))
		              .ofs ();
		// if(dropped)
		if (dropped)
		{
			// dropped.vr_depleted = TRUE;
			Ent (dropped).set (&qfields::vr_depleted, 1.0f);
		}
		// vr_fueltank_bursts++;
	}
	G->vr_fueltank_bursts = G->vr_fueltank_bursts + 1.0f;
	// vr_fueltank_burst_hit = 0;
	G->vr_fueltank_burst_hit = 0.0f;
	// VR_FuelTank_Hush(t);
	qc::VR_FuelTank_Hush (t);
	// t.takedamage = DAMAGE_NO;
	t.set (&qfields::takedamage, 0.0f);
	// t.th_die = SUB_Null;
	t.set (&qfields::th_die, G->SUB_Null);
	// t.solid = SOLID_NOT;
	t.set (&qfields::solid, 0.0f);
	// t.vr_fuellink = world;
	t.set (&qfields::vr_fuellink, G->world);
	// setmodel(t, "");
	bi::setmodel (t, qstr::empty);
	// t.think = SUB_Remove;
	t.set (&qfields::think, G->SUB_Remove);
	// t.nextthink = time + 0.1;
	t.set (&qfields::nextthink, G->time + 0.100000001f);
	// if(f <= 0)
	if (f <= 0.0f)
	{
		// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 4);
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 4.0f);
		// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_SMOKE, 1);
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 1.0f);
		// sound(t, CHAN_AUTO, "weapons/tink1.wav", 0.8, ATTN_NORM);
		qc::sound (t, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.800000012f, qk::ATTN_NORM);
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("adgun: a tank bursts empty at %v (%s)\n", at, xBy.classname));
			bi::dprint (bi::sprintf (qstr::adgun_a_tank_bursts_empty_at, at, E (xBy)->classname.bits ()));
		}
		// return;
		return;
	}
	// float s = 0.4 + 0.6 * f; // (its reach, burning and poison: 40% near empty, all of it full)
	s = 0.400000006f + (0.600000024f * f);
	// float radius = max(16, cvar_hget(cvarh_vr_adgun_tank_burst_radius)) * s;
	radius = qbi::max_ (16.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_radius)) * s;
	// float blast = max(0, cvar_hget(cvarh_vr_adgun_tank_burst_damage)) * f * (poison ? 0.5 : 1);
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_damage)) * f;
	if (poison != 0.0f)
	{
		ternary_77521 = 0.5f;
	}
	else
	{
		ternary_77521 = 1.0f;
	}
	blast = t0 * ternary_77521;
	// float burn = max(0, cvar_hget(cvarh_vr_adgun_tank_burst_burn)) * s;
	burn = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_burn)) * s;
	// float dps = max(0, cvar_hget(cvarh_vr_adgun_tank_burst_poison)) * s;
	dps = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poison)) * s;
	// float ptime = max(0, cvar_hget(cvarh_vr_adgun_tank_burst_poisontime)) * s;
	ptime = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poisontime)) * s;
	// float n = 4 + floor(14 * f);
	n = 4.0f + qbi::floor (14.0f * f);
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// vector d = normalize(randomVec(1) + '0 0 0.4');
		d = qbi::normalize (qc::randomVec (1.0f) + glm::vec3 (0.0f, 0.0f, 0.400000006f));
		// traceline(at, at + d * radius * random() * 0.8, TRUE, t);
		v0 = d * radius;
		v0 = v0 * qbi::random ();
		bi::traceline (at, at + (v0 * 0.800000012f), 1.0f, t);
		// particle2(trace_endpos, d * 2, poison ? QVR_PARTICLE_PRESET_ADPOISON : QVR_PARTICLE_PRESET_ADFLAME, 2 + floor(3 * f));
		v0 = d * 2.0f;
		if (poison != 0.0f)
		{
			ternary_77530 = qk::QVR_PARTICLE_PRESET_ADPOISON;
		}
		else
		{
			ternary_77530 = qk::QVR_PARTICLE_PRESET_ADFLAME;
		}
		t0 = 2.0f + qbi::floor (3.0f * f);
		bi::particle2 (G->trace_endpos, v0, ternary_77530, t0);
		// if(poison)
		if (poison != 0.0f)
		{
			// particle2(trace_endpos, '0 0 0', QVR_PARTICLE_PRESET_POISONPUFF, 1);
			bi::particle2 (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_POISONPUFF, 1.0f);
		}
		// }
		i = i + 1.0f;
	}
	// if(poison)
	if (poison != 0.0f)
	{
		// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_POISONPUFF, 3 + floor(5 * f));
		t0 = 3.0f + qbi::floor (5.0f * f);
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_POISONPUFF, t0);
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteCoord(MSG_BROADCAST, at_x);
		qc::WriteCoord (to::everyoneLossy (), at.x);
		// WriteCoord(MSG_BROADCAST, at_y);
		qc::WriteCoord (to::everyoneLossy (), at.y);
		// WriteCoord(MSG_BROADCAST, at_z);
		qc::WriteCoord (to::everyoneLossy (), at.z);
		// entity field = VR_TankField_Make(at, poison, s, fuel, xBy);
	}
	field = qc::VR_TankField_Make (at, poison, s, fuel, xBy).ofs ();
	// for(entity e = findradius(at, radius); e; e = e.chain)
	RadiusList victims (at, radius); // (listed first: a victim's own blast links .chain anew)
	e = victims.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e == t || e == g || !e.takedamage)
		t4 = e == g_;
		t0 = (e == t.ofs ()) || t4;
		if (!QI (t0))
		{
			t4 = !E (e)->takedamage;
		}
		if (t0 || t4)
		{
			// continue;
			// vector mid = e.origin + (e.mins + e.maxs) * 0.5;
		}
		else
		{
			mid = E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f);
			// traceline(at, mid, TRUE, t);
			bi::traceline (at, mid, 1.0f, t);
			// if(trace_fraction < 1 && vlen(trace_endpos - mid) > 24)
			t0 = G->trace_fraction < 1.0f;
			if (QI (t0))
			{
				t4 = qbi::vlen (G->trace_endpos - mid) > 24.0f;
			}
			if (t0 && t4)
			{
				// continue; // (behind a wall)
				// if(VR_FuelTank_Is(e))
			}
			else
			{
				t0 = qc::VR_FuelTank_Is (Ent (e)) != 0.0f;
				if (QI (t0))
				{
					// if(!e.vr_fueltank_burstat)
					if (!QI (E (e)->vr_fueltank_burstat))
					{
						// e.vr_fueltank_burstat = time + 0.15 + random() * 0.15;
						t0 = G->time + 0.150000006f;
						t4 = qbi::random () * 0.150000006f;
						t0 = t0 + t4;
						Ent (e).set (&qfields::vr_fueltank_burstat, t0);
						// e.enemy = xBy;
						Ent (e).set (&qfields::enemy, xBy);
					}
					// continue;
					// float k = 1 - 0.6 * clamp(vlen(mid - at) / radius, 0, 1); // (weaker at the edge)
				}
				else
				{
					t0 = 0.600000024f * qc::clamp (qbi::vlen (mid - at) / radius, 0.0f, 1.0f);
					k = 1.0f - t0;
					// entity by = e == xBy ? world : xBy; // (the one who burst it is set on fire or poisoned as anyone: not by himself)
					if (e == xBy.ofs ())
					{
						ternary_77538 = G->world.ofs ();
					}
					else
					{
						ternary_77538 = xBy.ofs ();
					}
					by = ternary_77538;
					// vector dir = normalize(mid - at);
					dir = qbi::normalize (mid - at);
					// vr_fueltank_burst_hit++;
					G->vr_fueltank_burst_hit = G->vr_fueltank_burst_hit + 1.0f;
					// if(blast > 0)
					if (blast > 0.0f)
					{
						// VR_Hit_Begin(QVR_HITKIND_NONE, -1, mid, dir);
						qc::VR_Hit_Begin (qk::QVR_HITKIND_NONE, -1.0f, mid, dir);
						// T_Damage(e, t, by, blast * k);
						qc::T_Damage (Ent (e), t, Ent (by), blast * k);
						// VR_Hit_End();
						qc::VR_Hit_End ();
					}
					// if(!e.takedamage)
					if (!QI (E (e)->takedamage))
					{
						// continue; // (gone: gibbed)
						// if(poison)
					}
					else if (poison != 0.0f)
					{
						// VR_ADGun_Poison(e, t, by, dps * k, ptime);
						qc::VR_ADGun_Poison (Ent (e), t, Ent (by), dps * k, ptime);
						// else if(burn > 0 && pointcontents(mid) > CONTENT_WATER)
					}
					else
					{
						t0 = burn > 0.0f;
						if (QI (t0))
						{
							t4 = bi::pointcontents (mid) > qk::CONTENT_WATER;
						}
						if (t0 && t4)
						{
							// vr_burn_len = burn;
							G->vr_burn_len = burn;
							// VR_Burn_Ignite(e, by, mid - dir * 8, dir, VR_BURN_TOUCH);
							qc::VR_Burn_Ignite (Ent (e), Ent (by), mid - (dir * 8.0f), dir, qk::VR_BURN_TOUCH);
							// vr_burn_len = 0;
							G->vr_burn_len = 0.0f;
						}
						// }
					}
				}
			}
		}
		e = victims.next ();
	}
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("adgun: a %s tank bursts at %v (%s): fuel %g of %g, reach %.0f, ", poison ? "poison" : "fuel", at,
		if (poison != 0.0f)
		{
			ternary_77542 = qstr::poison.id ();
		}
		else
		{
			ternary_77542 = qstr::fuel.id ();
			// xBy.classname, fuel, full, radius));
		}
		bi::dprint (
		    bi::sprintf (qstr::adgun_a_s_tank_bursts_at, ternary_77542, at, E (xBy)->classname.bits (), fuel, full, radius));
		// poison ? sprintf("poison %.1f/s for %.1f s", dps, ptime) : sprintf("burning %.1f s", burn), vr_fueltank_burst_hit));
		if (poison != 0.0f)
		{
			t0 = bi::sprintf (qstr::poison_1f_s_for_1f_s, dps, ptime).bits ();
			ternary_77543 = QI (t0);
		}
		else
		{
			ternary_77543 = bi::sprintf (qstr::burning_1f_s, burn).id ();
		}
		bi::dprint (bi::sprintf (qstr::blast_0f_s_g_reached, blast, ternary_77543, G->vr_fueltank_burst_hit));
		// dprint(sprintf("its field %.1f s, reach %.0f%s\n", field.vr_tf_end - time, field.vr_tf_radius,
		t0 = E (field)->vr_tf_end - G->time;
		// worn ? sprintf(" (worn by %s)", m.classname) : ""));
		if (worn != 0.0f)
		{
			t4 = bi::sprintf (qstr::worn_by_s, E (m)->classname.bits ()).bits ();
			ternary_77544 = QI (t4);
		}
		else
		{
			ternary_77544 = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::its_field_1f_s_reach_0f, t0, E (field)->vr_tf_radius, ternary_77544));
	}
	// };
}

// vr_ad_enemyguns.qc:1632
void VR_ADGun_StreamFx (Ent flame, float poison)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_StreamFx);
	float a, ternary, n, ternary_77504, sp, ternary_77512, t0, t1;
	int t2 = I (86693); // (read before written on a path: the VM's slot)
	glm::vec3 v, ternary_77509, v0;
	// float a = cvar_hget(cvarh_vr_adgun_stream_alpha);
	a = qbi::cvar_hget (G->cvarh_vr_adgun_stream_alpha);
	// flame.alpha = (a > 0 && a < 1) ? max(0.1, a) : 0; // (0: opaque)
	if ((a > 0.0f) && (a < 1.0f))
	{
		t0 = qbi::max_ (0.100000001f, a);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	flame.set (&qfields::alpha, ternary);
	// float n = cvar_hget(cvarh_vr_adgun_stream_fire) * (flame.classname == "vr_adflame" ? 0.5 : 1);
	t1 = qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire);
	if (QCPP_SEQ (E (flame)->classname, qstr::vr_adflame))
	{
		ternary_77504 = 0.5f;
	}
	else
	{
		ternary_77504 = 1.0f;
	}
	n = t1 * ternary_77504;
	// if(n <= 0 || (!poison && flame.model != ad_SBURST_FLAME))
	t0 = n <= 0.0f;
	if (!QI (t0))
	{
		t1 = !poison;
		if (QI (t1))
		{
			t2 = QI (QCPP_SNE (E (flame)->model, G->ad_SBURST_FLAME));
		}
		t1 = t1 && QF (t2);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// n = floor(n + random()); // (a half: every other think on average)
	n = qbi::floor (n + qbi::random ());
	// if(n > 0)
	if (n > 0.0f)
	{
		// float sp = vlen(flame.velocity);
		sp = qbi::vlen (E (flame)->velocity);
		// vector v = sp > 750 ? flame.velocity * (750 / sp) : flame.velocity; // (as sent: under 8 a unit, by 1/16)
		if (sp > 750.0f)
		{
			ternary_77509 = E (flame)->velocity * (750.0f / sp);
		}
		else
		{
			ternary_77509 = E (flame)->velocity;
		}
		v = ternary_77509;
		// particle2(flame.origin, v * 0.01, poison ? QVR_PARTICLE_PRESET_ADPOISON : QVR_PARTICLE_PRESET_ADFLAME, n);
		v0 = v * 0.00999999978f;
		if (poison != 0.0f)
		{
			ternary_77512 = qk::QVR_PARTICLE_PRESET_ADPOISON;
		}
		else
		{
			ternary_77512 = qk::QVR_PARTICLE_PRESET_ADFLAME;
		}
		bi::particle2 (E (flame)->origin, v0, ternary_77512, n);
	}
	// };
}

// vr_ad_enemyguns.qc:1653
void VR_ADGun_StreamMuzzle (glm::vec3 org, glm::vec3 dir, float poison, float water)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_StreamMuzzle);
	float ternary;
	glm::vec3 v0;
	bool t0;
	// if(cvar_hget(cvarh_vr_adgun_stream_fire) <= 0 || water)
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) <= 0.0f;
	if (t0 || water)
	{
		// return;
		return;
	}
	// particle2(org, normalize(dir) * 0.6, poison ? QVR_PARTICLE_PRESET_ADPOISON : QVR_PARTICLE_PRESET_ADFLAME, 1);
	v0 = qbi::normalize (dir) * 0.600000024f;
	if (poison != 0.0f)
	{
		ternary = qk::QVR_PARTICLE_PRESET_ADPOISON;
	}
	else
	{
		ternary = qk::QVR_PARTICLE_PRESET_ADFLAME;
	}
	bi::particle2 (org, v0, ternary, 1.0f);
	// if(!poison && random() < 0.3)
	if (!poison && qbi::random () < 0.300000012f)
	{
		// particle2(org, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
		bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 1.0f);
	}
	// };
}

// vr_ad_enemyguns.qc:1674
float VR_ADGun_FlameDoused (Ent flame, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameDoused);
	float t1 = F (86683); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 before, at, ternary;
	// vector before = flame.oldorigin;
	before = E (flame)->oldorigin;
	// flame.oldorigin = flame.origin;
	flame.set (&qfields::oldorigin, E (flame)->origin);
	// if(flame.model != ad_SBURST_FLAME || !VR_Liquid_WetAt(flame.origin) || cvar_hget(cvarh_vr_burn_water_douse) <= 0)
	t0 = QI (QCPP_SNE (E (flame)->model, G->ad_SBURST_FLAME));
	if (!t0)
	{
		t1 = !qc::VR_Liquid_WetAt (E (flame)->origin);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_burn_water_douse) <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(before == '0 0 0')
	if (qveq (before, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// before = flame.origin - flame.velocity * xStep;
		before = E (flame)->origin - (E (flame)->velocity * xStep);
	}
	// vector at = VR_Liquid_WetAt(before) ? flame.origin : VR_Burn_WaterSurface(before, flame.origin);
	t0 = QI (qc::VR_Liquid_WetAt (before) != 0.0f);
	if (t0)
	{
		ternary = E (flame)->origin;
	}
	else
	{
		ternary = qc::VR_Burn_WaterSurface (before, E (flame)->origin);
	}
	at = ternary;
	// VR_Burn_Doused(at, 2, flame);
	qc::VR_Burn_Doused (at, 2.0f, flame);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("adgun: a flame (%s's) into water at %v: put out\n", flame.owner.classname, at));
		bi::dprint (bi::sprintf (qstr::adgun_a_flame_s_s_into, E (E (flame)->owner)->classname.bits (), at));
	}
	// return TRUE;
	return 1.0f;
}

// vr_ad_enemyguns.qc:1698
void VR_ADGun_FlameScorch (Ent flame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameScorch);
	float ternary, t0, t1;
	glm::vec3 v0;
	// if(flame.vr_adgun_scorched || flame.model != ad_SBURST_FLAME || cvar_hget(cvarh_vr_adgun_fx_scorch) <= 0)
	t0 = E (flame)->vr_adgun_scorched;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = QCPP_SNE (E (flame)->model, G->ad_SBURST_FLAME);
	}
	if ((t0 || t1) || qbi::cvar_hget (G->cvarh_vr_adgun_fx_scorch) <= 0.0f)
	{
		// return;
		return;
	}
	// flame.vr_adgun_scorched = TRUE;
	flame.set (&qfields::vr_adgun_scorched, 1.0f);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("adgun: a flame (%s's) scorches at %v\n", flame.owner.classname, flame.origin));
		bi::dprint (
		    bi::sprintf (qstr::adgun_a_flame_s_s_scorches, E (E (flame)->owner)->classname.bits (), E (flame)->origin));
	}
	// particle2(flame.origin, normalize(flame.velocity) * 2, QVR_PARTICLE_PRESET_ADFLAMEHIT,
	v0 = qbi::normalize (E (flame)->velocity) * 2.0f;
	// cvar_hget(cvarh_vr_adgun_stream_fire) > 0 ? 1 : 0);
	t0 = qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) > 0.0f;
	if (QI (t0))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::particle2 (E (flame)->origin, v0, qk::SVC_TEMPENTITY, ternary);
	// };
}

// vr_ad_enemyguns.qc:1713
void VR_ADGun_FlameThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameThink);
	float t0;
	int t1;
	// if(VR_ADGun_FlameDoused(self, 0.05))
	t0 = qc::VR_ADGun_FlameDoused (self, 0.0500000007f) != 0.0f;
	if (QI (t0))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.cnt = self.cnt + 1;
	t1 = QCPP_ADDRESS (self, fld::cnt, 630004);
	QCPP_STOREP (t1, QI (self->cnt + 1.0f));
	// if(self.cnt > 13 || time >= self.attack_finished)
	t0 = self->cnt > 13.0f;
	if (!QI (t0))
	{
		t1 = QI (G->time >= self->attack_finished);
	}
	if (t0 || QF (t1))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.frame = min(6, floor(self.cnt / 2));
	F (OFS_RETURN) = qbi::floor (self->cnt / 2.0f);
	F (OFS_RETURN) = qbi::min_ (6.0f, F (OFS_RETURN));
	self.set (&qfields::frame, F (OFS_RETURN));
	// self.velocity_z = self.velocity_z + 5 + random() * 10;
	t0 = self->velocity.z + 5.0f;
	t1 = QI (qbi::random () * 10.0f);
	t0 = t0 + QF (t1);
	QSETF (self, fld::velocity_z, 630029, t0);
	// self.velocity = self.velocity - self.movedir * 0.0625;
	self.set (&qfields::velocity, self->velocity - (self->movedir * 0.0625f));
	// self.nextthink = time + 0.05;
	t1 = QCPP_ADDRESS (self, fld::nextthink, 630038);
	QCPP_STOREP (t1, QI (G->time + 0.0500000007f));
	// VR_ADGun_StreamFx(self, self.vr_adgun_poison > 0 || self.model == ad_SBURST_POISON);
	t0 = self->vr_adgun_poison > 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (self->model, G->ad_SBURST_POISON));
	}
	qc::VR_ADGun_StreamFx (self, float (t0 || QF (t1)));
	// };
}

// vr_ad_enemyguns.qc:1734
void VR_ADGun_FlameTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameTouch);
	float t1 = F (86683); // (read before written on a path: the VM's slot)
	float ternary, before;
	int t0;
	glm::vec3 dir;
	// if(other == self.owner || VR_OwnerSpared(other) || other.solid == SOLID_TRIGGER)
	t0 = QI (G->other == E (G->self)->owner);
	if (!t0)
	{
		F (OFS_RETURN) = qc::VR_OwnerSpared (game::self (), G->other);
	}
	t0 = QI (QF (t0) || F (OFS_RETURN));
	if (!t0)
	{
		t1 = E (G->other)->solid == qk::SOLID_TRIGGER;
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_BSP || other == world)
	t1 = G->other == G->world;
	if ((E (G->other)->solid == qk::SOLID_BSP) || t1)
	{
		// VR_ADGun_FlameScorch(self); // (spent on a wall, the floor or a brush: a scorch where it struck)
		qc::VR_ADGun_FlameScorch (G->self);
		// if(!other.takedamage)
		if (!QI (E (G->other)->takedamage))
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// if(!other.takedamage)
	}
	if (!QI (E (G->other)->takedamage))
	{
		// return;
		return;
	}
	// vector dir = normalize(self.velocity);
	dir = qbi::normalize (E (G->self)->velocity);
	// vr_ad_ammo = self.vr_adgun_poison > 0 ? AD_AMMO_CELLS : AD_AMMO_ROCKETS;
	if (E (G->self)->vr_adgun_poison > 0.0f)
	{
		ternary = qk::AD_AMMO_CELLS;
	}
	else
	{
		ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	G->vr_ad_ammo = ternary;
	// float before = other.health;
	before = E (G->other)->health;
	// VR_Hit_BeginBloodless(self.origin, dir); // (it burns or poisons: no blood, no wound, no gore: combat.qc VR_Hit_Bloodless)
	qc::VR_Hit_BeginBloodless (E (G->self)->origin, dir);
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// T_Damage(other, self, self.owner, self.vr_adgun_dmg);
	qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->vr_adgun_dmg);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// vr_adgun_hits = vr_adgun_hits + max(0, before - other.health);
	G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (G->other)->health);
	// vr_ad_ammo = 0;
	G->vr_ad_ammo = 0.0f;
	// if(self.vr_adgun_burn > 0 && pointcontents(self.origin) > CONTENT_WATER)
	t0 = QI (E (G->self)->vr_adgun_burn > 0.0f);
	if (t0)
	{
		t1 = bi::pointcontents (E (G->self)->origin) > qk::CONTENT_WATER;
	}
	if (QF (t0) && t1)
	{
		// vr_burn_len = self.vr_adgun_burn;
		G->vr_burn_len = E (G->self)->vr_adgun_burn;
		// VR_Burn_Ignite(other, self.owner, self.origin, dir, VR_BURN_NAIL);
		qc::VR_Burn_Ignite (G->other, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->origin, dir, qk::VR_BURN_NAIL);
		// vr_burn_len = 0;
		G->vr_burn_len = 0.0f;
	}
	// if(self.vr_adgun_poison > 0)
	if (E (G->self)->vr_adgun_poison > 0.0f)
	{
		// VR_ADGun_Poison(other, self, self.owner, self.vr_adgun_poison, self.vr_adgun_ptime);
		qc::VR_ADGun_Poison (G->other,
		                     G->self,
		                     Ent (QI (E (G->self)->owner.bits ())),
		                     E (G->self)->vr_adgun_poison,
		                     E (G->self)->vr_adgun_ptime);
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_ad_enemyguns.qc:1774
float VR_ADGun_GetStream (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_GetStream);
	float ternary;
	// float(float xHand) VR_ADGun_GetStream = { return xHand == cVR_OffHand ? self.vr_adgun_stream2 : self.vr_adgun_stream; };
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->vr_adgun_stream2;
		return ternary;
	}
	ternary = self->vr_adgun_stream;
	return ternary;
}

// vr_ad_enemyguns.qc:1776
void VR_ADGun_SetStream (Ent self, float xHand, float xTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_SetStream);
	// if(xHand == cVR_OffHand) { self.vr_adgun_stream2 = xTime; }
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_adgun_stream2, xTime);
		// };
		return;
	}
	// else { self.vr_adgun_stream = xTime; }
	self.set (&qfields::vr_adgun_stream, xTime);
	// };
}

// vr_ad_enemyguns.qc:1785
float VR_ADGun_FlameLife (float xRange, float xSpeed)
{
	const FnFrame frame (fnum::VR_ADGun_FlameLife);
	float q, t0;
	// float q = 1 - 2.5 * xRange / xSpeed;
	q = 1.0f - ((2.5f * xRange) / xSpeed);
	// if(q <= 0.015625) // ((1 - 1.25 * 0.7)^2: farther than it flies in 0.7 s)
	if (q <= 0.015625f)
	{
		// return 0.7;
		return 0.699999988f;
	}
	// return max(0.1, (1 - sqrt(q)) / 1.25);
	t0 = 1.0f - qbi::sqrt (q);
	return qbi::max_ (0.100000001f, t0 / 1.25f);
}

// vr_ad_enemyguns.qc:1795
void VR_ADGun_FireFlame (Ent self, float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireFlame);
	float poison, water, speed, ternary_77514, ternary_77515, ternary_77516, ternary_77517, t0, t3;
	int ternary, f, ternary_77511, ternary_77512;
	glm::vec3 dir, org, v3;
	// float poison = (xWid == WID_ADFUMIGATOR);
	poison = xWid == 27.0f;
	// if(!VR_ADGun_GetStream(xHand))
	t0 = qc::VR_ADGun_GetStream (self, xHand);
	if (!QI (t0))
	{
		// AD_WeaponsOnDemand();
		qc::AD_WeaponsOnDemand ();
		// sound(self, VRGetGunChannel(xHand), poison ? "enforcer/fum_poisonon.wav" : "enforcer/pyro_flameon.wav", 1, ATTN_NORM);
		t3 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
		if (poison != 0.0f)
		{
			ternary = qstr::enforcer_fum_poisonon_wav.id ();
		}
		else
		{
			ternary = qstr::enforcer_pyro_flameon_wav.id ();
		}
		qc::sound (self, t3, Str (ternary), 1.0f, qk::ATTN_NORM);
	}
	// VR_ADGun_SetStream(xHand, time);
	qc::VR_ADGun_SetStream (self, xHand, G->time);
	// vector dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	// vector org = VRGetMuzzlePos(xHand);
	org = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) + (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	// entity f = spawn();
	f = bi::spawn ().ofs ();
	// f.classname = "vr_adflame";
	Ent (f).set (&qfields::classname, qstr::vr_adflame);
	Ent (f).set (&qfields::vr_dmgflags, (float)(dmgf::fire | dmgf::noImpulse | dmgf::bloodless)); // (sysdmg)
	// VR_DamageCredit_FromHand(f, self, xHand);
	qc::VR_DamageCredit_FromHand (Ent (f), self, xHand);
	// f.owner = self;
	Ent (f).set (&qfields::owner, self);
	// f.movetype = MOVETYPE_FLYMISSILE;
	Ent (f).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// f.solid = SOLID_TRIGGER;
	Ent (f).set (&qfields::solid, qk::SOLID_TRIGGER);
	// float water = (pointcontents(org) <= CONTENT_WATER);
	water = bi::pointcontents (org) <= qk::CONTENT_WATER;
	// setmodel(f, poison ? ad_SBURST_POISON : (water ? ad_SBURST_SMOKE : ad_SBURST_FLAME));
	if (poison != 0.0f)
	{
		ternary_77511 = G->ad_SBURST_POISON;
	}
	else
	{
		if (water != 0.0f)
		{
			ternary_77512 = G->ad_SBURST_SMOKE;
		}
		else
		{
			ternary_77512 = G->ad_SBURST_FLAME;
		}
		ternary_77511 = ternary_77512;
	}
	bi::setmodel (Ent (f), Str (ternary_77511));
	// setorigin(f, org);
	bi::setorigin (Ent (f), org);
	// f.oldorigin = org; // (where it was at its last think: VR_ADGun_FlameThink's surface, going into water)
	Ent (f).set (&qfields::oldorigin, org);
	// setsize(f, '0 0 0', '0 0 0');
	bi::setsize (Ent (f), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// float speed = max(100, VR_ADGun_Value(xWid, "speed"));
	speed = qbi::max_ (100.0f, qc::VR_ADGun_Value (xWid, qstr::speed));
	// f.movedir = dir * speed + randomVec(10);
	v3 = dir * speed;
	v3 = v3 + qc::randomVec (10.0f);
	Ent (f).set (&qfields::movedir, v3);
	// f.velocity = f.movedir + vrProjectileVelocity(xHand, VR_PROJK_SPRAY);
	v3 = E (f)->movedir;
	v3 = v3 + qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_SPRAY);
	Ent (f).set (&qfields::velocity, v3);
	// f.angles_z = anglemod(350 + random() * 20);
	t3 = qbi::random () * 20.0f;
	bi::anglemod (350.0f + t3);
	QSETF (f, fld::angles_z, 630260, F (OFS_RETURN));
	// f.cnt = 0;
	Ent (f).set (&qfields::cnt, 0.0f);
	// f.attack_finished = time + VR_ADGun_FlameLife(VR_ADGun_Value(xWid, "range"), speed);
	F (OFS_RETURN) = qc::VR_ADGun_FlameLife (qc::VR_ADGun_Value (xWid, qstr::range), speed);
	Ent (f).set (&qfields::attack_finished, G->time + F (OFS_RETURN));
	// f.vr_adgun_wid = xWid;
	Ent (f).set (&qfields::vr_adgun_wid, xWid);
	// f.vr_adgun_dmg = (water && !poison) ? 0 : VR_ADGun_Value(xWid, "damage");
	if (water && (!poison))
	{
		ternary_77514 = 0.0f;
	}
	else
	{
		ternary_77514 = qc::VR_ADGun_Value (xWid, qstr::damage);
	}
	Ent (f).set (&qfields::vr_adgun_dmg, ternary_77514);
	// f.vr_adgun_burn = (poison || water) ? 0 : VR_ADGun_Value(xWid, "burn");
	if (poison || water)
	{
		ternary_77515 = 0.0f;
	}
	else
	{
		ternary_77515 = qc::VR_ADGun_Value (xWid, qstr::burn);
	}
	Ent (f).set (&qfields::vr_adgun_burn, ternary_77515);
	// f.vr_adgun_poison = poison ? VR_ADGun_Value(xWid, "poison") : 0;
	if (poison != 0.0f)
	{
		t3 = qc::VR_ADGun_Value (xWid, qstr::poison);
		ternary_77516 = t3;
	}
	else
	{
		ternary_77516 = 0.0f;
	}
	Ent (f).set (&qfields::vr_adgun_poison, ternary_77516);
	// f.vr_adgun_ptime = poison ? VR_ADGun_Value(xWid, "poisontime") : 0;
	if (poison != 0.0f)
	{
		t3 = qc::VR_ADGun_Value (xWid, qstr::poisontime);
		ternary_77517 = t3;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	Ent (f).set (&qfields::vr_adgun_ptime, ternary_77517);
	// f.think = VR_ADGun_FlameThink;
	Ent (f).set (&qfields::think, G->VR_ADGun_FlameThink);
	// f.nextthink = time + 0.05;
	Ent (f).set (&qfields::nextthink, G->time + 0.0500000007f);
	// f.touch = VR_ADGun_FlameTouch;
	Ent (f).set (&qfields::touch, G->VR_ADGun_FlameTouch);
	// VR_ADGun_StreamFx(f, poison);
	qc::VR_ADGun_StreamFx (Ent (f), poison);
	// VR_ADGun_StreamMuzzle(org, dir, poison, water);
	qc::VR_ADGun_StreamMuzzle (org, dir, poison, water);
	// if(self.ishuman)
	if (self->ishuman != 0.0f)
	{
		// weaponfired(self, xHand + 2);
		bi::weaponfired (self, xHand + 2.0f);
	}
	// };
}

// vr_ad_enemyguns.qc:1850
void VR_ADGun_MonsterStreamEnd (Ent m, float xWid, float xGone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_MonsterStreamEnd);
	int ternary;
	// if(!m.vr_adgun_stream)
	if (!QI (E (m)->vr_adgun_stream))
	{
		// return;
		return;
	}
	// m.vr_adgun_stream = 0;
	m.set (&qfields::vr_adgun_stream, 0.0f);
	// vr_ag_stream_ends++;
	G->vr_ag_stream_ends = G->vr_ag_stream_ends + 1.0f;
	// vr_ag_stream_ends_gone += (xGone != 0);
	G->vr_ag_stream_ends_gone = G->vr_ag_stream_ends_gone + (xGone != 0.0f);
	// sound(m, CHAN_WEAPON, xWid == WID_ADFUMIGATOR ? "enforcer/fum_poisonoff.wav" : "enforcer/pyro_flameoff.wav", 1, ATTN_NORM);
	if (xWid == 27.0f)
	{
		ternary = qstr::enforcer_fum_poisonoff_wav.id ();
	}
	else
	{
		ternary = qstr::enforcer_pyro_flameoff_wav.id ();
	}
	qc::sound (m, qk::CHAN_WEAPON, Str (ternary), 1.0f, qk::ATTN_NORM);
	// };
}

// vr_ad_enemyguns.qc:1863
void VR_ADGun_Frame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Frame);
	float last, wid, gap, t4, t5, t7;
	int ternary;
	// float last = VR_ADGun_GetStream(xHand);
	last = qc::VR_ADGun_GetStream (self, xHand);
	// if(!last)
	if (!QI (last))
	{
		// return;
		return;
	}
	// float wid = VRGetWeapon(xHand);
	wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	// float gap = max(0.05, VR_ADGun_Value(WID_ADPYRO, "rate")) * 2 + 0.05;
	t4 = qbi::max_ (0.0500000007f, qc::VR_ADGun_Value (26.0f, qstr::rate)) * 2.0f;
	gap = t4 + 0.0500000007f;
	// if(wid == WID_ADPYRO || wid == WID_ADFUMIGATOR)
	t5 = wid == 27.0f;
	if ((wid == 26.0f) || t5)
	{
		// gap = max(0.05, VR_ADGun_Value(wid, "rate")) * 2 + 0.05;
		t4 = qbi::max_ (0.0500000007f, qc::VR_ADGun_Value (wid, qstr::rate)) * 2.0f;
		gap = t4 + 0.0500000007f;
	}
	// if(time - last < gap && (wid == WID_ADPYRO || wid == WID_ADFUMIGATOR))
	if ((G->time - last) < gap && ((wid == 26.0f) || (wid == 27.0f)))
	{
		// return;
		return;
	}
	// VR_ADGun_SetStream(xHand, 0);
	qc::VR_ADGun_SetStream (self, xHand, 0.0f);
	// sound(self, VRGetGunChannel(xHand), wid == WID_ADFUMIGATOR ? "enforcer/fum_poisonoff.wav" : "enforcer/pyro_flameoff.wav", 1,
	t7 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	if (wid == 27.0f)
	{
		ternary = qstr::enforcer_fum_poisonoff_wav.id ();
	}
	else
	{
		ternary = qstr::enforcer_pyro_flameoff_wav.id ();
		// ATTN_NORM);
	}
	qc::sound (self, t7, Str (ternary), 1.0f, 1.0f);
	// };
}

// vr_ad_enemyguns.qc:1890
float VR_ADGun_Attack (float xHand, float xWeapon, float, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Attack);
	float heardAs, stream, next, t0;
	int ternary;
	// if(!VR_IsADGun(xWeapon) || VRGetWeaponClip(xHand) < 1)
	if (!qc::VR_IsADGun (xWeapon) || qc::VRGetWeaponClip (game::self (), xHand) < 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// RuneApplyBlackNoise(self);
	qc::RuneApplyBlackNoise (G->self);
	// SuperDamageSound();
	qc::SuperDamageSound (game::self ());
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	// self.show_hostile = time + 1; // wake monsters up
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// float heardAs = WID_ROCKET_LAUNCHER;
	heardAs = 10.0f;
	// if(xWeapon == WID_ADDEFENDER)       { heardAs = WID_SUPER_SHOTGUN; }
	switch (qcpp_case (xWeapon))
	{
		case 23:
			heardAs = 5.0f;
			// else if(xWeapon == WID_ADGRENADE)   { heardAs = WID_GRENADE_LAUNCHER; }
			break;
		case 21:
			heardAs = 8.0f;
			// else if(xWeapon == WID_ADCROSSBOW)  { heardAs = WID_NAILGUN; } // (a crossbow: as quiet as the nailgun)
			break;
		case 28:
			heardAs = 6.0f;
			break;
	}
	// VR_Stealth_Shot(self, heardAs); // QVR: heard (vr_stealth.qc)
	qc::VR_Stealth_Shot (G->self, heardAs);
	// VRSetWeaponClip(xHand, VRGetWeaponClip(xHand) - 1);
	t0 = qc::VRGetWeaponClip (game::self (), xHand) - 1.0f;
	qc::VRSetWeaponClip (game::self (), xHand, t0);
	// float stream = (xWeapon == WID_ADPYRO || xWeapon == WID_ADFUMIGATOR);
	stream = (xWeapon == 26.0f) || (xWeapon == 27.0f);
	// if(!stream)
	if (!QI (stream))
	{
		// player_shot1(xHand);
		qc::player_shot1 (game::self (), xHand);
	}
	// if(xWeapon == WID_ADROCKET)          { VR_ADGun_FireRocket(xHand); }
	switch (qcpp_case (xWeapon))
	{
		case 20:
			qc::VR_ADGun_FireRocket (xHand);
			// else if(xWeapon == WID_ADGRENADE)    { VR_ADGun_FireGrenade(xHand); }
			break;
		case 21:
			qc::VR_ADGun_FireGrenade (xHand);
			// else if(xWeapon == WID_ADDEFENDER)   { VR_ADGun_FireDefender(xHand); }
			break;
		case 23:
			qc::VR_ADGun_FireDefender (xHand);
			// else if(xWeapon == WID_ADCROSSBOW)   { VR_ADGun_FireCrossbow(xHand); }
			break;
		case 28:
			qc::VR_ADGun_FireCrossbow (game::self (), xHand);
			// else if(stream)                      { VR_ADGun_FireFlame(xHand, xWeapon); }
			break;
		default:
			if (stream != 0.0f)
			{
				qc::VR_ADGun_FireFlame (game::self (), xHand, xWeapon);
				// else                                 { VR_ADGun_FirePlasma(xHand, xWeapon); }
			}
			else
			{
				qc::VR_ADGun_FirePlasma (game::self (), xHand, xWeapon);
				// if(!stream)
			}
			break;
	}
	if (!QI (stream))
	{
		// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
		qc::VR_WeaponFired (game::self (), xHand);
	}
	// float next = VR_ADGun_Value(xWeapon, stream ? "rate" : "refire");
	if (stream != 0.0f)
	{
		ternary = qstr::rate.id ();
	}
	else
	{
		ternary = qstr::refire.id ();
	}
	next = qc::VR_ADGun_Value (xWeapon, Str (ternary));
	// *xOutAttackFinished = time + RuneApplyHell(max(0.05, next), self);
	F (OFS_PARM0) = qbi::max_ (0.0500000007f, next);
	I (OFS_PARM1) = G->self.ofs ();
	QCPP_CALL (630516, 2, qct::RuneApplyHell);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// updateAmmoCounters();
	qc::updateAmmoCounters (game::self ());
	// if(VRGetWeaponClip(xHand) < 1)
	t0 = qc::VRGetWeaponClip (game::self (), xHand) < 1.0f;
	if (QI (t0))
	{
		// VR_EnemyGun_Spent(xHand);
		qc::VR_EnemyGun_Spent (game::self (), xHand);
	}
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("adgun: %s fired (hand %g), %g left\n", VR_ADGun_Name(xWeapon), xHand, VRGetWeaponClip(xHand)));
		t0 = qc::VR_ADGun_Name (xWeapon).bits ();
		F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), xHand);
		bi::dprint (bi::sprintf (qstr::adgun_s_fired_hand_g_g, t0, xHand, F (OFS_RETURN)));
	}
	// return TRUE;
	return 1.0f;
}

// vr_ad_enemyguns.qc:1970
Ent VR_ADWeapons_Make (Ent p, float choice, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Make);
	float wid;
	int e, ternary, t;
	// makevectors(p.angles_y * '0 1 0');
	bi::makevectors (E (p)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// setorigin(e, p.origin + v_forward * xDist + '0 0 8');
	bi::setorigin (Ent (e), (E (p)->origin + (G->v_forward * xDist)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	// entity was = self;
	// self = e;
	{
		const SelfScope selfScope {Ent (e)};
		// VR_EnemyDispenser_Spawn(choice);
		qc::VR_EnemyDispenser_Spawn (choice);
		// self = was;
	}
	// if(choice < 312)
	if (choice < 312.0f)
	{
		// return e.model != "" ? e : world; // (an upgrade's pickup: removed outside Weapon Upgrades' scope)
		if (QI (QCPP_SNE (E (e)->model, qstr::empty)))
		{
			ternary = e;
			return Ent (ternary);
		}
		ternary = G->world.ofs ();
		return Ent (ternary);
	}
	// float wid = WID_ADROCKET + choice - 312;
	wid = (20.0f + choice) - 312.0f;
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.weapon == wid && t.vr_drop_born == time)
		if (E (t)->weapon == wid && E (t)->vr_drop_born == G->time)
		{
			// return t;
			return Ent (t);
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return world;
	return G->world;
}

// vr_ad_enemyguns.qc:1995
void VR_ADWeapons_Take (Ent p, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Take);
	float catching;
	int was, wasOther;
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	// entity was = self;
	was = G->self.ofs ();
	// entity wasOther = other;
	wasOther = G->other.ofs ();
	// p.touchinghand = cVR_MainHand;
	p.set (&qfields::touchinghand, qk::cVR_MainHand);
	// w.handtouch_hand = cVR_MainHand;
	w.set (&qfields::handtouch_hand, qk::cVR_MainHand);
	// w.handtouch_ent = p;
	w.set (&qfields::handtouch_ent, p);
	// other = p;
	G->other = p;
	// self = w;
	G->self = w;
	// float catching = forcegrabCatching;
	catching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = 1.0f;
	// w.handtouch();
	QCALLD (E (w)->handtouch);
	// forcegrabCatching = catching;
	G->forcegrabCatching = catching;
	// self = was;
	G->self = Ent (was);
	// other = wasOther;
	G->other = Ent (wasOther);
	// };
}

// vr_ad_enemyguns.qc:2014
float VR_ADWeapons_Rounds (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Rounds);
	float wid, ammo, reserve, ternary, t0, t2;
	// float wid = VRGetEntWeapon(p, cVR_MainHand);
	t0 = E (p)->weapon;
	wid = t0 + (E (p)->weapon2 * 0.0f);
	// float ammo = WeaponIdToAmmoId(wid, 0);
	ammo = qc::WeaponIdToAmmoId (wid, 0.0f);
	// float reserve = (VR_IsADGun(wid) || ammo == AID_NONE) ? 0 : VR_AmmoUtil_GetAmmoCountByAmmoId(p, ammo);
	t2 = qc::VR_IsADGun (wid);
	if (t2 || (ammo == qk::AID_NONE))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, ammo);
	}
	reserve = ternary;
	// return VRGetEntWeaponClip(p, cVR_MainHand) + reserve;
	t2 = qc::VRGetEntWeaponClip (p, qk::cVR_MainHand) + reserve;
	return t2;
}

// vr_ad_enemyguns.qc:2024
float VR_ADWeapons_Fire (Ent p, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Fire);
	float t5 = F (86716); // (read before written on a path: the VM's slot)
	float wid, before, code, ok, spent, scale, want, ternary_77511, t0, t2, t3;
	int inst, was, ternary, ternary_77512;
	// float wid = VRGetEntWeapon(p, cVR_MainHand);
	t0 = E (p)->weapon;
	wid = t0 + (E (p)->weapon2 * 0.0f);
	// entity inst = VRGetEntWeaponInst(p, cVR_MainHand);
	inst = qc::VRGetEntWeaponInst (p, qk::cVR_MainHand).ofs ();
	// float before = VR_ADWeapons_Rounds(p);
	before = qc::VR_ADWeapons_Rounds (p);
	// float code = AD_UpgradeCode(inst);
	code = qc::AD_UpgradeCode (Ent (inst));
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = p;
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	// float spent = 0;
	spent = 0.0f;
	// if(wid == WID_AXE)
	if (wid == 2.0f)
	{
		// float scale = AD_AxeScale(cVR_MainHand);
		scale = qc::AD_AxeScale (qk::cVR_MainHand);
		// ok = scale > 1;
		ok = scale > 1.0f;
		// self = was;
		G->self = Ent (was);
		// WeaponIdToWeaponName(wid), code, scale, ok ? "PASS" : "FAIL"));
		t3 = qc::WeaponIdToWeaponName (wid).bits ();
		if (ok != 0.0f)
		{
			ternary = qstr::pass.id ();
		}
		else
		{
			ternary = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::adweapons_s_hand_weapon_g_s, xWhat, wid, t3, code, scale, ternary));
		// return ok;
		return ok;
	}
	// self.attack_finished = 0;
	game::self ().set (&qfields::attack_finished, 0.0f);
	// W_AttackImpl(cVR_MainHand, wid, self.weaponflags, 0, &self.weapon, &self.attack_finished);
	t2 = QF (QCPP_ADDRESS (G->self, fld::weapon, 630692));
	t3 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 630693));
	qc::W_AttackImpl (qk::cVR_MainHand, wid, E (G->self)->weaponflags, 0.0f, QI (t2), QI (t3));
	// self = was;
	G->self = Ent (was);
	// spent = before - VR_ADWeapons_Rounds(p);
	spent = before - qc::VR_ADWeapons_Rounds (p);
	// float want = 1;
	want = 1.0f;
	// if(wid == WID_SUPER_SHOTGUN) { want = (code & 2) ? 3 : 2; } // (the Widowmaker: a third shell from the reserve)
	if (wid == 5.0f)
	{
		if ((float)((int)code & (int)2.0f) != 0.0f)
		{
			ternary_77511 = 3.0f;
		}
		else
		{
			ternary_77511 = 2.0f;
		}
		want = ternary_77511;
	}
	// ok = ((spent == want) && (VRGetEntWeapon(p, cVR_MainHand) == wid));
	t2 = spent == want;
	if (QI (t2))
	{
		t3 = E (p)->weapon;
		t5 = (t3 + (E (p)->weapon2 * 0.0f)) == wid;
	}
	ok = t2 && t5;
	// bprint(sprintf("adweapons: %s: hand weapon %g (%s), upgrade %g, model %s, ", xWhat, wid, WeaponIdToWeaponName(wid), code,
	// WeaponIdToModel(wid, 0)));
	t2 = qc::WeaponIdToWeaponName (wid).bits ();
	I (OFS_RETURN) = qc::WeaponIdToModel (wid, 0.0f).id ();
	bi::bprint (bi::sprintf (qstr::adweapons_s_hand_weapon_g_s_2, xWhat, wid, t2, code, F (OFS_RETURN)));
	// bprint(sprintf("fired: rounds %g -> %g (%g, want %g): %s\n", before, before - spent, spent, want, ok ? "PASS" : "FAIL"));
	t2 = before - spent;
	if (ok != 0.0f)
	{
		ternary_77512 = qstr::pass.id ();
	}
	else
	{
		ternary_77512 = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::fired_rounds_g_g_g_want, before, t2, spent, want, ternary_77512));
	// return ok;
	return ok;
}

// vr_ad_enemyguns.qc:2058
void VR_ADWeapons_Report (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Report);
	float guns, gunsOk, pickups, wid, t0, t2, t3, t4;
	int t1 = I (77507); // (read before written on a path: the VM's slot)
	int t, e;
	// float guns = 0, gunsOk = 0, pickups = 0;
	guns = 0.0f;
	gunsOk = 0.0f;
	pickups = 0.0f;
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(VR_IsADGun(t.weapon))
		t0 = qc::VR_IsADGun (E (t)->weapon) != 0.0f;
		if (QI (t0))
		{
			// guns++;
			guns = guns + 1.0f;
			// gunsOk += (t.modelindex > 0 && t.model == WeaponIdToModel(t.weapon, 0) && t.weaponinst.wi_clip > 0);
			t0 = E (t)->modelindex > 0.0f;
			if (QI (t0))
			{
				t1 = E (t)->model.id ();
				t1 = QI (QCPP_SEQ (t1, qc::WeaponIdToModel (E (t)->weapon, 0.0f)));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (E (t)->weaponinst)->wi_clip > 0.0f);
			}
			gunsOk = gunsOk + (t0 && QF (t1));
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// pickups += (e.vr_ad_upgrade != 0 && e.model != "" && e.modelindex > 0);
		t0 = E (e)->vr_ad_upgrade != 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->model, qstr::empty));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (e)->modelindex > 0.0f);
		}
		pickups = pickups + (t0 && QF (t1));
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// float wid = VRGetEntWeapon(p, cVR_MainHand);
	t0 = E (p)->weapon;
	wid = t0 + (E (p)->weapon2 * 0.0f);
	// pickups));
	bi::bprint (bi::sprintf (qstr::adweapons_report_ad_guns_lying_g, guns, gunsOk, pickups));
	// bprint(sprintf("main hand %g (%s) upgrade %g, magazine %g, rounds with the reserve %g\n", wid, WeaponIdToWeaponName(wid),
	// AD_UpgradeCode(VRGetEntWeaponInst(p, cVR_MainHand)), VRGetEntWeaponClip(p, cVR_MainHand), VR_ADWeapons_Rounds(p)));
	t2 = qc::WeaponIdToWeaponName (wid).bits ();
	t3 = qc::AD_UpgradeCode (Ent (QI (qc::VRGetEntWeaponInst (p, qk::cVR_MainHand).bits ())));
	t4 = qc::VRGetEntWeaponClip (p, qk::cVR_MainHand);
	F (OFS_RETURN) = qc::VR_ADWeapons_Rounds (p);
	bi::bprint (bi::sprintf (qstr::main_hand_g_s_upgrade_g, wid, t2, t3, t4, F (OFS_RETURN)));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ADGun_ForClass ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_ForClass (F (OFS_PARM0));
}
void VR_ADGun_Ensure ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_Ensure (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ADGun_Prepare ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_Prepare (F (OFS_PARM0));
	QCPP_DONEG ();
}
void AD_WeaponsOnDemand ()
{
	float* const qg = qcvm->globals;
	qc::AD_WeaponsOnDemand ();
	QCPP_DONEG ();
}
void VR_ADGun_Placed ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_Placed (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ADGun_LegacyModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ADGun_LegacyModel (F (OFS_PARM0), Str (I (OFS_PARM1))).id ();
}
void VR_ADGun_LegacyId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_LegacyId (F (OFS_PARM0));
}
void VR_ADGun_LegacyIds ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_LegacyIds (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ADGun_LegacyWorld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_LegacyWorld ();
}
void VR_ADGun_EnsureCarried ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_EnsureCarried (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ADGun_Drop ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_Drop (game::self ());
	QCPP_DONEG ();
}
void VR_FuelTank_Fuelled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FuelTank_Fuelled (F (OFS_PARM0));
}
void VR_FuelTank_Is ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FuelTank_Is (Ent (I (OFS_PARM0)));
}
void VR_FuelTank_Hush ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Hush (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FuelTank_Of ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FuelTank_Of (Ent (I (OFS_PARM0))).ofs ();
}
void VR_FuelTank_Gun ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FuelTank_Gun (Ent (I (OFS_PARM0))).ofs ();
}
void VR_FuelTank_WornGun ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FuelTank_WornGun (Ent (I (OFS_PARM0))).ofs ();
}
void VR_FuelTank_ImpactFix ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_ImpactFix (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FuelTank_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Think ();
	QCPP_DONEG ();
}
void VR_FuelTank_Pain ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FuelTank_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Impact (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FuelTank_Attach ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Attach (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FuelTank_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Frame ();
	QCPP_DONEG ();
}
void VR_FuelTank_FreeThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_FreeThink ();
	QCPP_DONEG ();
}
void VR_HoseCut_Cut ()
{
	float* const qg = qcvm->globals;
	qc::VR_HoseCut_Cut (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_HoseCut_Ribs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HoseCut_Ribs (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_HoseCut_Melee ()
{
	float* const qg = qcvm->globals;
	qc::VR_HoseCut_Melee (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ADGun_LimbCut ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_LimbCut (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADGun_FreddieGibbed ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FreddieGibbed (game::self ());
	QCPP_DONEG ();
}
void VR_ADGun_FireRocket ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FireRocket (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ADGun_FireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FireGrenade (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ADGun_IsElectric ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_IsElectric (Ent (I (OFS_PARM0)));
}
void VR_ADGun_BlastPush ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_BlastPush (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ADGun_BoltFx ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_BoltFx (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ADGun_BoltShock ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_BoltShock (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_ADGun_PlasmaTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_PlasmaTouch ();
	QCPP_DONEG ();
}
void VR_ADGun_FirePlasma ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FirePlasma (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADGun_BoltTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_BoltTouch ();
	QCPP_DONEG ();
}
void VR_ADGun_FireCrossbow ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FireCrossbow (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ADGun_FireDefender ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FireDefender (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ADGun_PoisonThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_PoisonThink ();
	QCPP_DONEG ();
}
void VR_ADGun_Poison ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_Poison (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_TankField_Strength ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TankField_Strength (Ent (I (OFS_PARM0)));
}
void VR_TankField_Reach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TankField_Reach (Ent (I (OFS_PARM0)));
}
void VR_TankField_Loop ()
{
	float* const qg = qcvm->globals;
	qc::VR_TankField_Loop (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_TankField_Unwhoosh ()
{
	float* const qg = qcvm->globals;
	qc::VR_TankField_Unwhoosh (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_TankField_Damage ()
{
	float* const qg = qcvm->globals;
	qc::VR_TankField_Damage (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_TankField_Spot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TankField_Spot (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_TankField_SomeOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TankField_SomeOf (F (OFS_PARM0));
}
void VR_TankField_Look ()
{
	float* const qg = qcvm->globals;
	qc::VR_TankField_Look (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_TankFlame_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_TankFlame_Think (game::self ());
	QCPP_DONEG ();
}
void VR_TankField_Flames ()
{
	float* const qg = qcvm->globals;
	qc::VR_TankField_Flames (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_TankField_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_TankField_Think ();
	QCPP_DONEG ();
}
void VR_TankField_Make ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_TankField_Make (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), Ent (I (OFS_PARM4)))
	                     .ofs ();
}
void VR_FuelTank_Burst ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_Burst ();
	QCPP_DONEG ();
}
void VR_FuelTank_BurstNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_FuelTank_BurstNow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ADGun_StreamFx ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_StreamFx (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADGun_StreamMuzzle ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_StreamMuzzle (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_ADGun_FlameDoused ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_FlameDoused (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ADGun_FlameScorch ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FlameScorch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ADGun_FlameThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FlameThink (game::self ());
	QCPP_DONEG ();
}
void VR_ADGun_FlameTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FlameTouch ();
	QCPP_DONEG ();
}
void VR_ADGun_GetStream ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_GetStream (game::self (), F (OFS_PARM0));
}
void VR_ADGun_SetStream ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_SetStream (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADGun_FlameLife ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_FlameLife (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ADGun_FireFlame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FireFlame (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADGun_MonsterStreamEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_MonsterStreamEnd (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ADGun_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_Frame (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ADGun_Attack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADGun_Attack (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), I (OFS_PARM3));
}
void VR_ADWeapons_Make ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ADWeapons_Make (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_ADWeapons_Take ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADWeapons_Take (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ADWeapons_Rounds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADWeapons_Rounds (Ent (I (OFS_PARM0)));
}
void VR_ADWeapons_Fire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADWeapons_Fire (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
}
void VR_ADWeapons_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADWeapons_Report (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
