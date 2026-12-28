// vr_ad_enemyguns.cpp -- the game code of QuakeC's vr_ad_enemyguns.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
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
#include "vr/vr_weapon_ids.h"

namespace
{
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
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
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
	float wid = -1.0f;
	if (t == qk::ad_CT_MONARMYROCKET)
	{
		wid = WID_ADROCKET;
		return wid;
	}
	if (t == qk::ad_CT_MONARMYGRENADE)
	{
		wid = WID_ADGRENADE;
		return wid;
	}
	if (t == qk::ad_CT_MONARMYPLASMA)
	{
		wid = WID_ADPLASMA;
		return wid;
	}
	if (t == qk::ad_CT_MONDEFENDER)
	{
		wid = WID_ADDEFENDER;
		return wid;
	}
	if ((t == qk::ad_CT_MONELIMATOR) || (t == qk::ad_CT_MONCENTURION))
	{
		wid = WID_ADCENTURION;
		return wid;
	}
	if (t == qk::ad_CT_MONPYRO)
	{
		wid = WID_ADPYRO;
		return wid;
	}
	if (t == qk::ad_CT_MONFUMIGATOR)
	{
		wid = WID_ADFUMIGATOR;
		return wid;
	}
	// (the crossbow knight: AD's w_dcrossbow.mdl)
	if (t == qk::ad_CT_MONDCROSS)
	{
		wid = WID_ADCROSSBOW;
		return wid;
	}
	// (AD's plain soldier: the grunt's own kind of gun)
	if (t == qk::ad_CT_MONARMY)
	{
		wid = WID_GRUNTGUN;
		return wid;
	}
	// (AD's plain enforcer: the enforcer's laser rifle)
	if (t == qk::ad_CT_MONENFORCER)
	{
		wid = WID_ENFRIFLE;
	}
	return wid;
}

// vr_ad_enemyguns.qc:66
void VR_ADGun_Ensure (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Ensure);
	if (!QI (qc::VR_IsADGun (wid)))
	{
		return;
	}
	int e = bi::spawn ().ofs ();
	bi::setmodel (Ent (e), Str (QI (qc::WeaponIdToModel (wid, 0.0f).bits ())));
	bi::remove (Ent (e));
}

// vr_ad_enemyguns.qc:77
void VR_ADGun_Prepare (float xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Prepare);
	if (qbi::cvar_hget (G->cvarh_vr_adgun_drops) != 0.0f)
	{
		qc::VR_ADGun_Ensure (qc::VR_ADGun_ForClass (xClass));
	}
}

// vr_ad_enemyguns.qc:88
void AD_WeaponsOnDemand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WeaponsOnDemand);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_ad_mounted)))
	{
		// (Quake VR's stand-ins without AD's data: their own sounds)
		return;
	}
	bi::precache_sound (qstr::soldier_rocket_fire_wav);
	bi::precache_sound (qstr::soldier_rocket_hit_wav);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	bi::precache_sound (Str (G->ad_SOUND_MISFIRE));
	bi::precache_sound (qstr::enforcer_def_ssg_fire_wav);
	// (a poison tank's burst's cloud: VR_TankField_Loop)
	bi::precache_sound (qstr::traps_steam_loop_wav);
	bi::precache_sound (qstr::enforcer_pyro_flameon_wav);
	bi::precache_sound (qstr::enforcer_pyro_flameoff_wav);
	bi::precache_sound (qstr::enforcer_fum_poisonon_wav);
	bi::precache_sound (qstr::enforcer_fum_poisonoff_wav);
	// (the crossbow knight's crossbow: its shot and its bolts' hits)
	bi::precache_sound (qstr::weapons_crossbow_fire_wav);
	bi::precache_sound (qstr::weapons_bolt_hit1_wav);
	bi::precache_sound (qstr::weapons_bolt_hit4_wav);
	bi::precache_model (Str (G->ad_MODEL_PROJ_BOLT1));
	bi::precache_model (Str (G->ad_MODEL_PROJ_PGPLASMA));
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
	bi::precache_model (Str (G->ad_SEXP_ELECTRIC));
	bi::precache_model (Str (G->ad_SEXP_PLASMA_SMALL));
	bi::precache_model (Str (G->ad_SEXP_POISON_SMALL));
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
}

// vr_ad_enemyguns.qc:126
void VR_ADGun_Placed (float wid)
{
	const FnFrame frame (fnum::VR_ADGun_Placed);
	if (qc::VR_IsADGun (wid) != 0.0f)
	{
		qc::VR_ADGun_Ensure (wid);
		qc::AD_WeaponsOnDemand ();
	}
}

// vr_ad_enemyguns.qc:140
Str VR_ADGun_LegacyModel (float xWid, Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_LegacyModel);
	if ((xWid != WID_ADELIMINATOR) || QCPP_SEQ (xModel, qstr::empty))
	{
		return xModel;
	}
	return qc::VR_ADGun_Model (WID_ADCENTURION);
}

// vr_ad_enemyguns.qc:149
float VR_ADGun_LegacyId (float xWid)
{
	const FnFrame frame (fnum::VR_ADGun_LegacyId);
	float ternary;
	// return xWid == WID_ADELIMINATOR ? WID_ADCENTURION : xWid;
	if (xWid == WID_ADELIMINATOR)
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
	p.set (&qfields::weaponmodel, qc::VR_ADGun_LegacyModel (E (p)->weapon, E (p)->weaponmodel));
	p.set (&qfields::weapon, qc::VR_ADGun_LegacyId (E (p)->weapon));
	p.set (&qfields::weaponmodel2, qc::VR_ADGun_LegacyModel (E (p)->weapon2, E (p)->weaponmodel2));
	p.set (&qfields::weapon2, qc::VR_ADGun_LegacyId (E (p)->weapon2));
	p.set (&qfields::holsterweaponmodel0, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon0, E (p)->holsterweaponmodel0));
	p.set (&qfields::holsterweapon0, qc::VR_ADGun_LegacyId (E (p)->holsterweapon0));
	p.set (&qfields::holsterweaponmodel1, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon1, E (p)->holsterweaponmodel1));
	p.set (&qfields::holsterweapon1, qc::VR_ADGun_LegacyId (E (p)->holsterweapon1));
	p.set (&qfields::holsterweaponmodel2, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon2, E (p)->holsterweaponmodel2));
	p.set (&qfields::holsterweapon2, qc::VR_ADGun_LegacyId (E (p)->holsterweapon2));
	p.set (&qfields::holsterweaponmodel3, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon3, E (p)->holsterweaponmodel3));
	p.set (&qfields::holsterweapon3, qc::VR_ADGun_LegacyId (E (p)->holsterweapon3));
	p.set (&qfields::holsterweaponmodel4, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon4, E (p)->holsterweaponmodel4));
	p.set (&qfields::holsterweapon4, qc::VR_ADGun_LegacyId (E (p)->holsterweapon4));
	p.set (&qfields::holsterweaponmodel5, qc::VR_ADGun_LegacyModel (E (p)->holsterweapon5, E (p)->holsterweaponmodel5));
	p.set (&qfields::holsterweapon5, qc::VR_ADGun_LegacyId (E (p)->holsterweapon5));
}

// vr_ad_enemyguns.qc:177
float VR_ADGun_LegacyWorld ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_LegacyWorld);
	float t1 = F (86632); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (E (e)->classname, qstr::player))
		{
			t1 = E (e)->weapon2 == WID_ADELIMINATOR;
			float before = (E (e)->weapon == WID_ADELIMINATOR) + t1;
			qc::VR_ADGun_LegacyIds (Ent (e));
			n = n + before;
			// else if(e.weapon == WID_ADELIMINATOR && (e.classname == "thrown_weapon" || e.classname == "func_weapon_grabbable"))
		}
		else
		{
			int t0 = QI (E (e)->weapon == 24.0f);
			if (t0)
			{
				t1 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) ||
				     QCPP_SEQ (E (e)->classname, qstr::func_weapon_grabbable);
			}
			if (QF (t0) && t1)
			{
				Ent (e).set (&qfields::weapon, WID_ADCENTURION);
				if (QI (QCPP_SNE (E (e)->model, qstr::empty)))
				{
					glm::vec3 mn = E (e)->mins;
					glm::vec3 mx = E (e)->maxs;
					qc::VR_ADGun_Ensure (WID_ADCENTURION);
					// setmodel(e, VR_ADGun_Model(WID_ADCENTURION));
					bi::setmodel (Ent (e), Str (QI (qc::VR_ADGun_Model (25.0f).bits ())));
					bi::setsize (Ent (e), mn, mx);
				}
				n = n + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_ad_enemyguns.qc:204
void VR_ADGun_EnsureCarried (Ent p)
{
	const FnFrame frame (fnum::VR_ADGun_EnsureCarried);
	// (an older save's eliminator's gun)
	qc::VR_ADGun_LegacyIds (p);
	qc::VR_ADGun_Placed (E (p)->weapon);
	qc::VR_ADGun_Placed (E (p)->weapon2);
	qc::VR_ADGun_Placed (E (p)->holsterweapon0);
	qc::VR_ADGun_Placed (E (p)->holsterweapon1);
	qc::VR_ADGun_Placed (E (p)->holsterweapon2);
	qc::VR_ADGun_Placed (E (p)->holsterweapon3);
	qc::VR_ADGun_Placed (E (p)->holsterweapon4);
	qc::VR_ADGun_Placed (E (p)->holsterweapon5);
}

// vr_ad_enemyguns.qc:218
void VR_ADGun_Drop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Drop);
	int ternary;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_adgun_drops)))
	{
		return;
	}
	float wid = qc::VR_ADGun_ForClass (self->ad_classtype);
	if (wid < 0.0f)
	{
		return;
	}
	qc::VR_DropEnemyGun (self, wid);
	if (wid == WID_ADCROSSBOW)
	{
		// (its crossbow fell as ours: AD's gibs throw no second one)
		self.set (&qfields::ad_gib1mdl, G->ad_string_null);
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		if (qc::VR_IsADGun (wid) != 0.0f)
		{
			float t0 = qc::VR_EnemyGun_Name (wid).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = qc::WeaponIdToWeaponName (wid).id ();
		}
		float t90 = qc::WeaponIdToBaseClipSize (wid);
		bi::dprint (bi::sprintf (qstr::adgun_s_drops_its_s_g, self->classname.bits (), ternary, t90));
	}
}

// vr_ad_enemyguns.qc:271
float VR_FuelTank_Fuelled (float xWid)
{
	const FnFrame frame (fnum::VR_FuelTank_Fuelled);
	// float(float xWid) VR_FuelTank_Fuelled = { return xWid == WID_ADPYRO || xWid == WID_ADFUMIGATOR; };
	return (xWid == WID_ADPYRO) || (xWid == WID_ADFUMIGATOR);
}

// vr_ad_enemyguns.qc:283
float VR_FuelTank_Is (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Is);
	// float(entity e) VR_FuelTank_Is = { return e.classname == "vr_fueltank" || e.classname == "vr_fueltank_worn"; };
	return QCPP_SEQ (E (e)->classname, qstr::vr_fueltank) || QCPP_SEQ (E (e)->classname, qstr::vr_fueltank_worn);
}

// vr_ad_enemyguns.qc:288
void VR_FuelTank_Hush (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Hush);
	qc::sound (t, qk::CHAN_WEAPON, qstr::misc_null_wav, 0.100000001f, qk::ATTN_NORM);
	qc::sound (t, qk::CHAN_BURN, qstr::misc_null_wav, 0.100000001f, qk::ATTN_NORM);
}

// vr_ad_enemyguns.qc:295
Ent VR_FuelTank_Of (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Of);
	int t = E (g_)->vr_fuellink.ofs ();
	if ((QCPP_ENOT (t) || !E (t)->modelindex || QCPP_SNE (E (t)->classname, qstr::vr_fueltank)) || E (t)->vr_fuellink != g_)
	{
		return G->world;
	}
	return Ent (t);
}

// vr_ad_enemyguns.qc:306
Ent VR_FuelTank_Gun (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Gun);
	int g_ = E (t)->vr_fuellink.ofs ();
	if ((QCPP_ENOT (g_) || !E (g_)->modelindex || (E (g_)->vr_fuellink != t) ||
	     QCPP_SNE (E (g_)->classname, qstr::thrown_weapon)) ||
	    !qc::VR_FuelTank_Fuelled (E (g_)->weapon))
	{
		return G->world;
	}
	return Ent (g_);
}

// vr_ad_enemyguns.qc:317
Ent VR_FuelTank_WornGun (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_WornGun);
	int m = E (t)->owner.ofs ();
	int p = E (t)->vr_fuellink.ofs ();
	float t1 = QCPP_ENOT (m);
	if (QCPP_ENOT (p) || t1 || QCPP_SNE (E (p)->classname, qstr::vr_ag_weapon) || (E (p)->owner.ofs () != m) ||
	    (E (m)->vr_ag_prop.ofs () != p) || !qc::VR_FuelTank_Fuelled (E (p)->weapon) ||
	    (float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_TANK_BURST))
	{
		return G->world;
	}
	return Ent (p);
}

// vr_ad_enemyguns.qc:333
void VR_FuelTank_ImpactFix (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_ImpactFix);
	if (E (t)->vr_impact != game::Fn (fnum::VR_FuelTank_Impact))
	{
		t.set (&qfields::vr_impact, game::Fn (fnum::VR_FuelTank_Impact));
		t.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	}
}

// vr_ad_enemyguns.qc:342
void VR_FuelTank_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Think);
	qc::VR_FuelTank_ImpactFix (G->self);
	int g_ = qc::VR_FuelTank_Gun (G->self).ofs ();
	if (QCPP_ENOT (g_) || !qbi::cvar_hget (G->cvarh_vr_adgun_tank_world))
	{
		if (g_)
		{
			Ent (g_).set (&qfields::vr_fuellink, G->world);
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::adgun_a_tank_at_v_goes, E (G->self)->origin));
		}
		qc::VR_FuelTank_Hush (G->self);
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->vr_fueltank_grace && (G->time >= E (G->self)->vr_fueltank_grace))
	{
		game::self ().set (&qfields::vr_fueltank_grace, 0.0f);
		// (it meets its dropper again; never its own gun: the rope holds them)
		game::self ().set (&qfields::owner, Ent (g_));
	}
	if (E (G->self)->vr_fueltank_burstat && (G->time >= E (G->self)->vr_fueltank_burstat))
	{
		// (set off by a neighbour's burst)
		qc::VR_FuelTank_BurstNow (G->self, Ent (QI (E (G->self)->enemy.bits ())));
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
}

// vr_ad_enemyguns.qc:374
void VR_FuelTank_Pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Pain);
	bi::particle2 (self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_CONTACTSPARKS, 2.0f);
}

// vr_ad_enemyguns.qc:386
void VR_FuelTank_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Impact);
	int was = E (G->self)->owner.ofs ();
	float spare = E (G->self)->vr_fueltank_grace > 0.0f && E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT;
	qc::VR_SolidProp_Impact (xSpeed);
	if (spare && (E (G->self)->owner.ofs () != was))
	{
		game::self ().set (&qfields::owner, Ent (was));
	}
}

// vr_ad_enemyguns.qc:399
void VR_FuelTank_Attach (Ent xGun, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Attach);
	int t90;
	glm::vec3 at;
	float t0 = QCPP_ENOT (xGun) || QCPP_SNE (E (xGun)->classname, qstr::thrown_weapon) ||
	           !qc::VR_FuelTank_Fuelled (E (xGun)->weapon) || !qbi::cvar_hget (G->cvarh_vr_adgun_tank_world);
	if (!QI (t0))
	{
		t90 = qc::VR_FuelTank_Of (xGun).ofs ();
	}
	if (t0 || QF (t90) || (float)((int)E (xGun)->weaponflags & (int)qk::QVR_WPNFLAG_TANK_BURST))
	{
		// (a gun whose tank burst never has one again)
		return;
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_fueltank);
	Ent (t).set (&qfields::netname, qstr::fuel_tank);
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (t).set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	bi::setmodel (Ent (t),
	              Str (E (xGun)->weapon == WID_ADPYRO ? qstr::progs_vr_fueltank_mdl_6.id ()
	                                                  : qstr::progs_vr_fueltank_mdl_7.id ()));
	glm::vec3 v0 = bi::modelbounds (Ent (t), 0.0f);
	bi::setsize (Ent (t), v0, bi::modelbounds (Ent (t), 1.0f));
	glm::vec3 from = E (xGun)->origin;
	Ent (t).set (&qfields::owner, xGun);
	// if(xFrom && xFrom != xGun && (xFrom.flags & (FL_CLIENT | FL_MONSTER)))
	if (xFrom.bits () && (xFrom != xGun) && (float)((int)E (xFrom)->flags & (int)40.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (xFrom)->angles.y);
		from = E (xFrom)->origin;
		at = (from - (G->v_forward * ((float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT) != 0.0f ? 10.0f : 14.0f))) +
		     glm::vec3 (0.0f, 0.0f, 6.0f);
		Ent (t).set (&qfields::velocity,
		             E (xFrom)->velocity * ((float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT) != 0.0f ? 1.0f : 0.5f));
		Ent (t).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * E (xFrom)->angles.y);
		if ((float)((int)E (xFrom)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			// (out of his body before it meets it)
			Ent (t).set (&qfields::owner, xFrom);
			Ent (t).set (&qfields::vr_fueltank_grace, G->time + 1.0f);
		}
	}
	else
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (xGun)->angles.y);
		at = (E (xGun)->origin + (G->v_right * 14.0f)) + glm::vec3 (0.0f, 0.0f, 4.0f);
		Ent (t).set (&qfields::velocity, E (xGun)->velocity);
		// (lying on its side)
		Ent (t).set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f) + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (xGun)->angles.y));
	}
	bi::traceline (from, at, 1.0f, xGun);
	if (G->trace_fraction < 1.0f)
	{
		// (short of a wall)
		at = from + ((G->trace_endpos - from) * 0.699999988f);
	}
	bi::setorigin (Ent (t), at);
	Ent (t).set (&qfields::vr_fuellink, xGun);
	xGun.set (&qfields::vr_fuellink, Ent (t));
	Ent (t).set (&qfields::vr_prop_mass, qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_mass)));
	Ent (t).set (&qfields::touch, game::Fn (fnum::SUB_Null));
	Ent (t).set (&qfields::vr_impact, game::Fn (fnum::VR_FuelTank_Impact));
	// (not thrown yet: QVR_THROWHIT_NEVER_HIT, 0, is a throw in flight)
	Ent (t).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// (nothing to take: a hand carries it, VR_Carry_Setup)
	Ent (t).set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	qc::VR_Carry_Setup (Ent (t));
	Ent (t).set (&qfields::think, game::Fn (fnum::VR_FuelTank_Think));
	Ent (t).set (&qfields::nextthink, G->time + 0.00999999978f);
	float hp = qbi::cvar_hget (G->cvarh_vr_adgun_tank_health);
	if (hp > 0.0f)
	{
		// (shots and missiles stop at it: a touchable that takes damage, the engine's MOVE_HITGIBS)
		Ent (t).set (&qfields::takedamage, qk::DAMAGE_YES);
		Ent (t).set (&qfields::health, hp);
		Ent (t).set (&qfields::max_health, hp);
		Ent (t).set (&qfields::th_die, game::Fn (fnum::VR_FuelTank_Burst));
		Ent (t).set (&qfields::th_pain, game::Fn (fnum::VR_FuelTank_Pain));
	}
	G->vr_fueltank_made = G->vr_fueltank_made + 1.0f;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::adgun_s_s_tank_made_at,
		                         E (xGun)->netname.bits (),
		                         E (t)->origin,
		                         QI (QCPP_SNE (E (xFrom)->classname, qstr::empty)) ? E (xFrom)->classname.id ()
		                                                                           : qstr::beside_it.id ()));
	}
}

// vr_ad_enemyguns.qc:468
void VR_FuelTank_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Frame);
	if (G->time < G->vr_fueltank_next)
	{
		return;
	}
	G->vr_fueltank_next = G->time + 0.5f;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_adgun_tank_world)))
	{
		return;
	}
	int g_ = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && g_)
	{
		if (qc::VR_FuelTank_Fuelled (E (g_)->weapon) && QCPP_ENOT (qc::VR_FuelTank_Of (Ent (g_))))
		{
			qc::VR_FuelTank_Attach (Ent (g_), G->world);
		}
		g_ = bi::find (Ent (g_), fld::classname, qstr::thrown_weapon).ofs ();
	}
}

// vr_ad_enemyguns.qc:511
void VR_FuelTank_FreeThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_FreeThink);
	qc::VR_FuelTank_ImpactFix (G->self);
	if (E (G->self)->vr_fueltank_burstat && (G->time >= E (G->self)->vr_fueltank_burstat))
	{
		qc::VR_FuelTank_BurstNow (G->self, Ent (QI (E (G->self)->enemy.bits ())));
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
}

// vr_ad_enemyguns.qc:523
void VR_HoseCut_Cut (Ent g_, Ent t, glm::vec3 xAt, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HoseCut_Cut);
	float ternary_77509;
	float full = qc::WeaponIdToBaseClipSize (E (g_)->weapon);
	float fuel = E (g_)->weaponinst ? E (E (g_)->weaponinst)->wi_clip : 0.0f;
	float poison = E (g_)->weapon == WID_ADFUMIGATOR;
	if (full > 0.0f)
	{
		int t0 = QI (qc::clamp (fuel / full, 0.0f, 1.0f));
		ternary_77509 = QF (t0);
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	t.set (&qfields::vr_fueltank_fuel, ternary_77509);
	g_.set (&qfields::weaponflags, (float)((int)E (g_)->weaponflags | (int)qk::QVR_WPNFLAG_TANK_BURST));
	if (E (g_)->weaponinst)
	{
		E (g_)->weaponinst.set (&qfields::wi_clip, 0.0f);
	}
	g_.set (&qfields::vr_depleted, 1.0f);
	g_.set (&qfields::vr_fuellink, G->world);
	g_.set (&qfields::vr_hosecut, G->time);
	t.set (&qfields::vr_fuellink, G->world);
	t.set (&qfields::owner, G->world);
	t.set (&qfields::vr_fueltank_grace, 0.0f);
	t.set (&qfields::vr_hosecut, G->time);
	t.set (&qfields::flags, (float)((int)E (t)->flags | (int)qk::FL_FORCEGRABBABLE));
	t.set (&qfields::think, game::Fn (fnum::VR_FuelTank_FreeThink));
	t.set (&qfields::nextthink, G->time + 0.0500000007f);
	qc::sound (t,
	           qk::CHAN_WEAPON,
	           Str (poison != 0.0f ? qstr::enforcer_fum_poisonoff_wav.id () : qstr::enforcer_pyro_flameoff_wav.id ()),
	           0.699999988f,
	           qk::ATTN_NORM);
	qc::sound (g_, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.600000024f, qk::ATTN_NORM);
	bi::particle2 (xAt, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_CONTACTSPARKS, 3.0f);
	if (poison != 0.0f)
	{
		bi::particle2 (xAt, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_POISONPUFF, 1.0f);
	}
	else
	{
		bi::particle2 (xAt, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 3.0f);
	}
	G->vr_hosecut_count = G->vr_hosecut_count + 1.0f;
	G->vr_hosecut_tank = t;
	G->vr_hosecut_gun = g_;
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::adgun_s_s_hose_cut_at,
		                         E (g_)->netname.bits (),
		                         xAt,
		                         E (xBy)->classname.bits (),
		                         E (t)->vr_fueltank_fuel));
	}
}

// vr_ad_enemyguns.qc:570
float VR_HoseCut_Ribs (Ent self, Ent b, Ent t, Ent g_, float xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HoseCut_Ribs);
	glm::vec3 line = E (b)->mh_far - E (b)->mh_grip;
	float len2 = qdot (line, line);
	float least = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_hosecut_speed));
	float k = 0.0f;
	while (frame.turn () && (k < G->vr_rib_n))
	{
		float i = game::at (G->vr_rib_i, k);
		glm::vec3 p0 = game::at (G->vr_rib_p0, (k * 3.0f) / 3.0f);
		glm::vec3 p1 = game::at (G->vr_rib_p1, (k * 3.0f) / 3.0f);
		// (the grip 0, the tip 1)
		float f = qdot (p1 - E (b)->mh_grip, line) / len2;
		float t91 = game::at (G->vr_mpt_kind, i);
		if ((t91 != qk::VR_MPT_EDGE) || qveq (p0, p1) || (f < xFrom))
		{
			// (the blade proper, an axe's head, the saw's bar)
		}
		else
		{
			float t92 = game::at (G->vr_rib_r, k);
			if (bi::hitmodel_segment (t, p0, p1, t92, -1.0f) < 0.0f)
			{
			}
			else
			{
				glm::vec3 at = G->trace_endpos;
				glm::vec3 vp = qc::VR_Melee_PointVel (b, qbi::min_ (1.0f, f));
				float speed = qbi::vlen (vp);
				glm::vec3 axis = qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip);
				float along = speed > 0.0f ? qbi::fabs (qdot (vp, axis)) / speed : 0.0f;
				if (G->vr_hosecut_speed_test > 0.0f)
				{
					speed = G->vr_hosecut_speed_test;
					along = 0.0f;
				}
				if ((speed < least) || (along > qk::VR_HOSECUT_ALONG))
				{
					G->vr_hosecut_refused = G->vr_hosecut_refused + 1.0f;
					if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
					{
						bi::dprint (bi::sprintf (qstr::adgun_s_s_hose_not_cut, E (g_)->netname.bits (), speed, along));
					}
					return 1.0f;
				}
				qc::VR_HoseCut_Cut (g_, t, at, self);
				return 1.0f;
			}
		}
		k = k + 1.0f;
	}
	return 0.0f;
}

// vr_ad_enemyguns.qc:616
void VR_HoseCut_Melee (Ent self, float, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HoseCut_Melee);
	float thing = E (b)->mh_thing;
	// (thing == VR_MTHING_AXE && b.mh_wid != WID_AXE && b.mh_wid != WID_SUPERAXE))
	if (E (b)->mh_free || (E (b)->mh_n <= 0.0f) || (G->vr_rib_n <= 0.0f) ||
	    ((thing != qk::VR_MTHING_SWORD) && (thing != qk::VR_MTHING_AXE) && (thing != qk::VR_MTHING_SAW)) ||
	    ((thing == qk::VR_MTHING_AXE) && (E (b)->mh_wid != WID_AXE) && (E (b)->mh_wid != 18.0f)))
	{
		// (not a blade: a fist, a club, a gun, the crowbar, Mjolnir, the hammer, the mace; one held off its handle)
		return;
	}
	if (!QI (qbi::cvar_hget (G->cvarh_vr_adgun_hosecut)))
	{
		return;
	}
	glm::vec3 line = E (b)->mh_far - E (b)->mh_grip;
	float len2 = qdot (line, line);
	if (len2 < 1.0f)
	{
		return;
	}
	glm::vec3 lo = G->vr_rib_lo - (glm::vec3 (1.0f, 1.0f, 1.0f) * (G->vr_rib_rmax + 2.0f));
	glm::vec3 hi = G->vr_rib_hi + (glm::vec3 (1.0f, 1.0f, 1.0f) * (G->vr_rib_rmax + 2.0f));
	float t0 = qbi::max_ (0.400000006f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_rope));
	float slack = (t0 * qc::VRMetersToUnits ()) * 0.600000024f;
	float from = qc::VR_Blade_From (thing, E (b)->mh_bfrom);
	int e = bi::find (G->world, fld::classname, qstr::vr_fueltank).ofs ();
	while (frame.turn () && e)
	{
		int eg = qc::VR_FuelTank_Gun (Ent (e)).ofs ();
		if (!eg)
		{
		}
		else
		{
			glm::vec3 plo = glm::vec3 (0.0f, 0.0f, 0.0f);
			glm::vec3 phi = glm::vec3 (0.0f, 0.0f, 0.0f);
			plo.x = qbi::min_ (E (e)->origin.x, E (eg)->origin.x) - slack;
			plo.y = qbi::min_ (E (e)->origin.y, E (eg)->origin.y) - slack;
			plo.z = qbi::min_ (E (e)->origin.z, E (eg)->origin.z) - slack;
			phi.x = qbi::max_ (E (e)->origin.x, E (eg)->origin.x) + slack;
			phi.y = qbi::max_ (E (e)->origin.y, E (eg)->origin.y) + slack;
			phi.z = qbi::max_ (E (e)->origin.z, E (eg)->origin.z) + slack;
			if ((plo.x <= hi.x) && (plo.y <= hi.y) && (plo.z <= hi.z) && (phi.x >= lo.x) && (phi.y >= lo.y) &&
			    (phi.z >= lo.z))
			{
				if (qc::VR_HoseCut_Ribs (self, b, Ent (e), Ent (eg), from) != 0.0f)
				{
					return;
				}
			}
		}
		e = bi::find (Ent (e), fld::classname, qstr::vr_fueltank).ofs ();
	}
}

// vr_ad_enemyguns.qc:673
void VR_ADGun_LimbCut (Ent e, float xTakes)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_LimbCut);
	if ((E (e)->ad_classtype != qk::ad_CT_MONFREDDIE) ||
	    !((float)((int)xTakes & (int)qc::VR_Limb_Bit (qk::VR_AD_FREDDIE_GUNBONE))) || E (e)->vr_adgun_freddie_off)
	{
		return;
	}
	e.set (&qfields::vr_adgun_freddie_off, 1.0f);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_adgun_drops)))
	{
		return;
	}
	glm::vec3 at = bi::ragdollcut (e, 0.0f);
	glm::vec3 vel = bi::ragdollcut (e, 2.0f);
	// entity g = CreateThrownWeapon(e, WID_SUPER_NAILGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SUPER_NAILGUN)),
	float t0 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (7.0f)).bits ();
	glm::vec3 v0 = bi::ragdollcut (e, 1.0f);
	// WeaponIdToThrowDamage(WID_SUPER_NAILGUN));
	glm::vec3 v1 = qc::randomVec (60.0f);
	float t90 = qc::WeaponIdToThrowDamage (7.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	int g_ = QCALLI (qc::CreateThrownWeapon, e, 7.0f, 0.0f, t0, at, v0, vel, v1);
	// (vr_enemy_held_drops 0)
	qc::VR_EnemyHeld_Scenery (Ent (g_));
	if (g_ != G->world.ofs ())
	{
		G->vr_adgun_freddie_drops = G->vr_adgun_freddie_drops + 1.0f;
	}
	float t91 = qc::WeaponIdToBaseClipSize (WID_SUPER_NAILGUN);
	bi::dprint (bi::sprintf (qstr::adgun_s_s_gun_arm_off, E (e)->classname.bits (), t91, at));
}

// vr_ad_enemyguns.qc:703
void VR_ADGun_FreddieGibbed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FreddieGibbed);
	if ((self->ad_classtype != qk::ad_CT_MONFREDDIE) || self->vr_adgun_freddie_off)
	{
		return;
	}
	self.set (&qfields::vr_adgun_freddie_off, 1.0f);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_adgun_drops)))
	{
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->angles.y);
	glm::vec3 from = self->origin + glm::vec3 (0.0f, 0.0f, 24.0f);
	glm::vec3 at = (from + (G->v_forward * 16.0f)) - (G->v_right * 24.0f);
	bi::traceline (from, at, 1.0f, self);
	at = G->trace_endpos + (((from - G->trace_endpos) * 0.200000003f) * float (G->trace_fraction < 1.0f));
	glm::vec3 v0 = (G->v_forward * 40.0f) - (G->v_right * 120.0f);
	glm::vec3 vel = (v0 + qc::randomVec (40.0f)) + glm::vec3 (0.0f, 0.0f, 200.0f);
	// entity g = CreateThrownWeapon(self, WID_SUPER_NAILGUN, 0, WeaponInst_New(WeaponIdToBaseClipSize(WID_SUPER_NAILGUN)),
	int t90 = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (7.0f)).ofs ();
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * self->angles.y;
	float t0 = QF (t90);
	// WeaponIdToThrowDamage(WID_SUPER_NAILGUN));
	glm::vec3 v1 = qc::randomVec (120.0f);
	float t91 = qc::WeaponIdToThrowDamage (7.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t91;
	int g_ = QCALLI (qc::CreateThrownWeapon, self, 7.0f, 0.0f, t0, at, v0, vel, v1);
	// (vr_enemy_held_drops 0)
	qc::VR_EnemyHeld_Scenery (Ent (g_));
	if (g_ != G->world.ofs ())
	{
		G->vr_adgun_freddie_drops = G->vr_adgun_freddie_drops + 1.0f;
	}
	float t92 = qc::WeaponIdToBaseClipSize (WID_SUPER_NAILGUN);
	bi::dprint (bi::sprintf (qstr::adgun_s_gibbed_a_super_nailgun, self->classname.bits (), t92, at));
}

// vr_ad_enemyguns.qc:739
void VR_ADGun_FireRocket (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireRocket);
	const Ent self = game::self ();
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::soldier_rocket_fire_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 627586, -2.0f);
	qc::VR_FireRocketMissile (xHand);
	qc::VRGunHaptic (self, xHand, 0.449999988f, 75.0f, 0.899999976f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               3.0f);
}

// vr_ad_enemyguns.qc:750
void VR_ADGun_FireGrenade (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireGrenade);
	const Ent self = game::self ();
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_grenade_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 627617, -2.0f);
	qc::VR_FireGrenadeMissile (xHand);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 0.899999976f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
}

// vr_ad_enemyguns.qc:764
float VR_ADGun_IsElectric (Ent bolt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_IsElectric);
	float k = E (bolt)->ad_classproj;
	return !E (bolt)->ad_poisonous &&
	       ((k == qk::ad_CT_MONARMYPLASMA) || (k == qk::ad_CT_MONELIMATOR) || (k == qk::ad_CT_MONCENTURION));
}

// vr_ad_enemyguns.qc:774
float VR_ADGun_BlastPush (Ent xInflictor, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BlastPush);
	if (E (xInflictor)->ad_classtype == qk::ad_CT_PROJ_PLASMA)
	{
		return qbi::max_ (xDamage, qbi::cvar_hget (G->cvarh_vr_ad_plasma_push));
	}
	return xDamage;
}

// vr_ad_enemyguns.qc:785
void VR_ADGun_BoltFx (glm::vec3 org, glm::vec3 dir, float xHit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BoltFx);
	float ternary_77512;
	glm::vec3 ternary, ternary_77509;
	if (qbi::cvar_hget (G->cvarh_vr_adgun_bolt_fx) != 0.0f)
	{
		dir = qbi::normalize (dir);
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
}

// vr_ad_enemyguns.qc:797
void VR_ADGun_BoltShock (Ent t, float xAlive, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BoltShock);
	if (!(float)((int)E (t)->flags & (int)qk::FL_MONSTER) && !E (t)->vr_corpse)
	{
		return;
	}
	bi::bodyshock (t, 0.75f);
	qc::VR_Shock_Hit (t, xAlive, xAt, xDir);
	bi::dprint (bi::sprintf (qstr::adgun_bolt_shock_s_alive_before,
	                         E (t)->classname.bits (),
	                         xAlive,
	                         E (t)->health,
	                         E (t)->vr_corpse,
	                         qbi::max_ (0.0f, E (t)->vr_shock_until - G->time)));
}

// vr_ad_enemyguns.qc:811
void VR_ADGun_PlasmaTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_PlasmaTouch);
	float ternary;
	if (((E (G->self)->ad_touchedvoid || (G->other == E (G->self)->owner)) || E (G->other)->solid == qk::SOLID_TRIGGER) ||
	    qc::VR_OwnerSpared (game::self (), G->other))
	{
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	glm::vec3 dir = qbi::normalize (E (G->self)->velocity);
	// (every projectile's hit: weapons.qc)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_LASER, E (G->self)->vr_adgun_dmg);
	G->vr_ad_ammo = qk::AD_AMMO_CELLS;
	if (E (G->self)->vr_adgun_splash > 0.0f)
	{
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->vr_adgun_splash, G->other);
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		float before = E (G->other)->health;
		float dmg = E (G->self)->vr_adgun_dmg * G->vr_proj_factor;
		qc::spawn_touchblood (game::self (), dmg);
		glm::vec3 at = G->vr_proj_at;
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
		G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (G->other)->health);
		qc::VR_ADGun_BoltShock (G->other, float (before > 0.0f), at, dir);
	}
	G->vr_ad_ammo = 0.0f;
	qc::VR_Proj_End ();
	bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 8.0f);
	qc::VR_ADGun_BoltFx (E (G->self)->origin, dir, 1.0f);
	if (qbi::random () < 0.300000012f)
	{
		ternary = qk::ad_EXPLODE_PLASMA_SMALL;
	}
	else
	{
		ternary = qk::ad_EXPLODE_ELECT_SMALL;
	}
	qc::ad_SpawnExplosion (ternary, E (G->self)->origin, Str (G->ad_SOUND_PLASMA_HIT));
	qc::ad_entity_remove (G->self, 1.0f);
}

// vr_ad_enemyguns.qc:849
void VR_ADGun_FirePlasma (Ent self, float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FirePlasma);
	// sound(self, VRGetGunChannel(xHand), cvar_hget(cvarh_vr_ad_mounted) ? ad_SOUND_PLASMA_FIRE : "vr/derived/plasma_fire.wav", 1,
	float t3 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	// ATTN_NORM);
	qc::sound (self,
	           t3,
	           Str (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f ? G->ad_SOUND_PLASMA_FIRE
	                                                                : qstr::vr_derived_plasma_fire_wav.id ()),
	           1.0f,
	           1.0f);
	QSETF (self, fld::punchangle_x, 627826, -1.0f);
	float kind = qk::ad_CT_MONARMYPLASMA;
	if ((xWid == WID_ADCENTURION) || (xWid == WID_ADELIMINATOR))
	{
		kind = qk::ad_CT_MONCENTURION;
	}
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	float speed = qbi::max_ (100.0f, qc::VR_ADGun_Value (xWid, qstr::speed));
	qc::ad_launch_plasma (self,
	                      (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                          (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                      dir,
	                      kind,
	                      speed);
	int m = G->ad_newmis.ofs ();
	Ent (m).set (&qfields::touch, game::Fn (fnum::VR_ADGun_PlasmaTouch));
	glm::vec3 v3 = dir * speed;
	Ent (m).set (&qfields::velocity, v3 + qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	Ent (m).set (&qfields::vr_adgun_wid, xWid);
	Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (xWid, qstr::damage));
	Ent (m).set (&qfields::vr_adgun_splash, qc::VR_ADGun_Value (xWid, qstr::splash));
	// (its muzzle's crackle: ad_launch_plasma's VR_ADGun_BoltFx, as the monsters')
	qc::VR_ShotLaunched (self, Ent (m), xHand);
	qc::VRGunHaptic (self, xHand, 0.300000012f, 60.0f, 0.699999988f);
}

// vr_ad_enemyguns.qc:881
void VR_ADGun_BoltTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_BoltTouch);
	int ternary, ternary_77502;
	if (((E (G->self)->ad_touchedvoid || (G->other == E (G->self)->owner)) || E (G->other)->solid == qk::SOLID_TRIGGER) ||
	    qc::VR_OwnerSpared (game::self (), G->other))
	{
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, E (G->self)->vr_adgun_dmg);
	if (qbi::random () < 0.300000012f)
	{
		ternary = qstr::weapons_bolt_hit1_wav.id ();
	}
	else
	{
		ternary = qstr::weapons_bolt_hit4_wav.id ();
	}
	qc::sound (G->self, qk::CHAN_WEAPON, Str (ternary), 1.0f, qk::ATTN_NORM);
	if (E (G->other)->takedamage != 0.0f)
	{
		float before = E (G->other)->health;
		float dmg = E (G->self)->vr_adgun_dmg * G->vr_proj_factor;
		qc::spawn_touchblood (game::self (), dmg);
		G->vr_ad_ammo = qk::AD_AMMO_NAILS;
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
		G->vr_ad_ammo = 0.0f;
		G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (G->other)->health);
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::adgun_crossbow_bolt_hit_s_for,
			                         E (G->other)->classname.bits (),
			                         dmg,
			                         before,
			                         E (G->other)->health));
		}
	}
	else
	{
		bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 4.0f);
		if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
		{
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
	}
	qc::VR_Proj_End ();
	qc::ad_entity_remove (G->self, 1.0f);
}

// vr_ad_enemyguns.qc:923
void VR_ADGun_FireCrossbow (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireCrossbow);
	qc::sound (self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_crossbow_fire_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (self, fld::punchangle_x, 627997, -1.0f);
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	float speed = qbi::max_ (100.0f, qc::VR_ADGun_Value (WID_ADCROSSBOW, qstr::speed));
	glm::vec3 org = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	glm::vec3 v3 = self->launchofs * float (xHand != qk::cVR_OffHand);
	glm::vec3 ofs = v3 + (self->offlaunchofs * float (xHand == qk::cVR_OffHand));
	float drawn = 1.0f;
	if (qbi::cvar_hget (G->cvarh_vr_adgun_crossbow_anim) && qvne (ofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
		v3 = (org + (G->v_forward * ofs.x)) + (G->v_right * ofs.y);
		glm::vec3 groove = v3 + (G->v_up * ofs.z);
		bi::traceline (org, groove, 1.0f, self);
		if ((G->trace_fraction == 1.0f) && (!G->trace_startsolid))
		{
			org = groove;
		}
		// drawn = VR_ADXBOW_BOLT_SCALE;
		drawn = 0.75f;
	}
	qc::ad_launch_projectile (self, org, dir, qk::ad_CT_PROJ_BOLT1, speed);
	int m = G->ad_newmis.ofs ();
	Ent (m).set (&qfields::scale, drawn);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::adgun_crossbow_bolt_launched_at_v, org, dir, ofs));
	}
	Ent (m).set (&qfields::touch, game::Fn (fnum::VR_ADGun_BoltTouch));
	v3 = dir * speed;
	v3 = v3 + qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST);
	Ent (m).set (&qfields::velocity, v3);
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	Ent (m).set (&qfields::vr_adgun_wid, WID_ADCROSSBOW);
	Ent (m).set (&qfields::vr_adgun_dmg, qc::VR_ADGun_Value (WID_ADCROSSBOW, qstr::damage));
	qc::VR_ShotLaunched (self, Ent (m), xHand);
	qc::VRGunHaptic (self, xHand, 0.300000012f, 60.0f, 0.699999988f);
}

// vr_ad_enemyguns.qc:965
void VR_ADGun_FireDefender (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireDefender);
	glm::vec3 v0;
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::enforcer_def_ssg_fire_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 628110, -3.0f);
	float pellets = qbi::max_ (1.0f, qbi::rint (qc::VR_ADGun_Value (WID_ADDEFENDER, qstr::pellets)));
	float spread = qbi::max_ (0.0f, qc::VR_ADGun_Value (WID_ADDEFENDER, qstr::spread));
	G->vr_pellet_damage = qc::VR_ADGun_Value (WID_ADDEFENDER, qstr::damage);
	// (AD's: 0.18 by 0.1)
	QSETV (OFS_RETURN, qc::VRGetWeaponFireRotFwd (game::self (), xHand));
	v0.x = spread;
	v0.y = spread * 0.550000012f;
	v0.z = 0.0f;
	qc::FireBullets (xHand, pellets, QV (OFS_RETURN), v0);
	G->vr_pellet_damage = 0.0f;
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 70.0f, 0.899999976f);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
}

// vr_ad_enemyguns.qc:982
void VR_ADGun_PoisonThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_PoisonThink);
	glm::vec3 v0;
	int v = E (G->self)->enemy.ofs ();
	if ((v == G->world.ofs ()) || (E (v)->vr_adpoison != G->self) || (E (v)->health <= 0.0f) || !E (v)->takedamage ||
	    (G->time >= E (G->self)->attack_finished))
	{
		if ((v != G->world.ofs ()) && (E (v)->vr_adpoison == G->self))
		{
			Ent (v).set (&qfields::vr_adpoison, G->world);
		}
		float t90 = qbi::max_ (0.0f, E (G->self)->attack_finished - G->time);
		bi::dprint (
		    bi::sprintf (qstr::adpoison_s_s_poison_ends_puffs, E (v)->classname.bits (), E (G->self)->frags, E (v)->health, t90));
		bi::remove (G->self);
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) > 0.0f)
	{
		v0 = E (v)->origin + ((E (v)->mins + E (v)->maxs) * 0.5f);
		bi::particle2 (v0, (E (v)->maxs - E (v)->mins) * 0.03125f, qk::QVR_PARTICLE_PRESET_POISONPUFF, 2.0f);
		// (puffs sent: the tests)
		game::self ().set (&qfields::frags, E (G->self)->frags + 1.0f);
	}
	else if (!QI (E (G->self)->cnt))
	{
		v0 = E (v)->origin + ((E (v)->mins + E (v)->maxs) * 0.5f);
		v0 = v0 + qc::randomVec (8.0f);
		bi::particle (v0, glm::vec3 (0.0f, 0.0f, 10.0f), 56.0f + qbi::rint (qbi::random () * 7.0f), 6.0f);
	}
	game::self ().set (&qfields::cnt, !E (G->self)->cnt);
	if (E (G->self)->cnt != 0.0f)
	{
		G->vr_ad_ammo = qk::AD_AMMO_CELLS;
		float before = E (v)->health;
		// (poison: no blood, no wound)
		qc::VR_Hit_BeginAs (-1.0f, 1.0f);
		qc::T_Damage (Ent (v), G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg * 0.5f);
		qc::VR_Hit_End ();
		G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (v)->health);
		G->vr_ad_ammo = 0.0f;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.25f);
}

// vr_ad_enemyguns.qc:1023
void VR_ADGun_Poison (Ent xVictim, Ent xFrom, Ent xBy, float xDps, float xTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Poison);
	if ((xDps <= 0.0f) || (xTime <= 0.0f) || !E (xVictim)->takedamage || (E (xVictim)->health <= 0.0f))
	{
		return;
	}
	int p = E (xVictim)->vr_adpoison.ofs ();
	if ((p == G->world.ofs ()) || QCPP_SNE (E (p)->classname, qstr::vr_adpoison) || (E (p)->enemy != xVictim))
	{
		p = bi::spawn ().ofs ();
		Ent (p).set (&qfields::classname, qstr::vr_adpoison);
		Ent (p).set (&qfields::enemy, xVictim);
		Ent (p).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (p).set (&qfields::solid, qk::SOLID_NOT);
		Ent (p).set (&qfields::think, game::Fn (fnum::VR_ADGun_PoisonThink));
		Ent (p).set (&qfields::nextthink, G->time + 0.5f);
		bi::setorigin (Ent (p), E (xVictim)->origin);
		xVictim.set (&qfields::vr_adpoison, Ent (p));
		Ent (p).set (&qfields::dmg, 0.0f);
		Ent (p).set (&qfields::cnt, 0.0f);
		// (green smoke puffing off it from the first: VR_ADGun_PoisonThink)
		if (qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) > 0.0f)
		{
			glm::vec3 v0 = E (xVictim)->origin + ((E (xVictim)->mins + E (xVictim)->maxs) * 0.5f);
			bi::particle2 (v0, (E (xVictim)->maxs - E (xVictim)->mins) * 0.03125f, qk::QVR_PARTICLE_PRESET_POISONPUFF, 3.0f);
		}
	}
	Ent (p).set (&qfields::owner, xBy);
	qc::VR_DamageCredit_Inherit (Ent (p), xFrom);
	Ent (p).set (&qfields::dmg, qbi::max_ (E (p)->dmg, xDps));
	Ent (p).set (&qfields::attack_finished, qbi::max_ (E (p)->attack_finished, G->time + xTime));
}

// vr_ad_enemyguns.qc:1083
float VR_TankField_Strength (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Strength);
	float life = qbi::max_ (0.00999999978f, E (f)->vr_tf_end - E (f)->vr_tf_start);
	return qc::clamp ((E (f)->vr_tf_end - G->time) / (life * 0.5f), 0.0f, 1.0f);
}

// vr_ad_enemyguns.qc:1091
float VR_TankField_Reach (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Reach);
	if (E (f)->vr_tf_spread <= 0.0f)
	{
		return E (f)->vr_tf_radius;
	}
	float k = qc::clamp ((G->time - E (f)->vr_tf_start) / E (f)->vr_tf_spread, 0.0f, 1.0f);
	return qbi::max_ (8.0f, E (f)->vr_tf_radius * (1.0f - ((1.0f - k) * (1.0f - k))));
}

// vr_ad_enemyguns.qc:1102
void VR_TankField_Loop (Ent f, float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Loop);
	float ternary_77504, ternary_77505;
	int ternary, ternary_77503;
	if (xLevel == E (f)->vr_tf_level)
	{
		return;
	}
	if (E (f)->vr_tf_kind == 1.0f)
	{
		ternary = qstr::ambience_fire1_wav.id ();
	}
	else
	{
		if (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f)
		{
			ternary_77503 = qstr::traps_steam_loop_wav.id ();
		}
		else
		{
			ternary_77503 = qstr::empty.id ();
		}
		ternary = ternary_77503;
	}
	int loop = ternary;
	if ((xLevel > 0.0f) && QCPP_SNE (loop, qstr::empty))
	{
		if (E (f)->vr_tf_kind == 1.0f)
		{
			ternary_77504 = 0.899999976f;
		}
		else
		{
			ternary_77504 = 0.600000024f;
		}
		qc::sound (f, qk::CHAN_BURN, Str (loop), (ternary_77504 * xLevel) / 4.0f, qk::ATTN_NORM);
		G->vr_tankfield_loops = G->vr_tankfield_loops + (E (f)->vr_tf_level <= 0.0f);
	}
	else if (E (f)->vr_tf_level > 0.0f)
	{
		qc::sound (f, qk::CHAN_BURN, qstr::misc_null_wav, 0.100000001f, qk::ATTN_NORM);
		G->vr_tankfield_loops = qbi::max_ (0.0f, G->vr_tankfield_loops - 1.0f);
	}
	if (QI (QCPP_SNE (loop, qstr::empty)))
	{
		ternary_77505 = xLevel;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	f.set (&qfields::vr_tf_level, ternary_77505);
}

// vr_ad_enemyguns.qc:1123
void VR_TankField_Unwhoosh (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Unwhoosh);
	int ternary;
	if (!QI (E (f)->vr_tf_hush))
	{
		return;
	}
	f.set (&qfields::vr_tf_hush, 0.0f);
	if (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f)
	{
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
	G->vr_tankfield_whoosh = qbi::max_ (0.0f, G->vr_tankfield_whoosh - 1.0f);
}

// vr_ad_enemyguns.qc:1138
void VR_TankField_Damage (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Damage);
	float t4 = F (86693); // (read before written on a path: the VM's slot)
	float fire = E (f)->vr_tf_kind == 1.0f;
	float scale = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_damage));
	float t0 = E (f)->origin.z;
	float t1 = fire != 0.0f;
	float top = t0 + (QI (t1) ? 48.0f : 72.0f);
	float burn = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_burn)) * E (f)->vr_tf_s;
	float dps = (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poison)) * E (f)->vr_tf_s) * scale;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poisontime);
	float ptime = qbi::max_ (0.0f, F (OFS_RETURN)) * E (f)->vr_tf_s;
	glm::vec3 eye = E (f)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	float reach = qc::VR_TankField_Reach (f);
	RadiusList victims (E (f)->origin, reach + 24.0f); // (listed first: a victim's own blast links .chain anew)
	int e = victims.next ();
	while (frame.turn () && e)
	{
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
		}
		else
		{
			glm::vec3 mid = E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f);
			glm::vec3 flat = mid - E (f)->origin;
			flat.z = 0.0f;
			t0 = qbi::vlen (flat);
			t1 = reach + qbi::max_ (E (e)->maxs.x, 8.0f);
			if (t0 > t1)
			{
				// (outside its circle: findradius's ball is wider)
			}
			else
			{
				bi::traceline (eye, mid, 1.0f, f);
				t0 = G->trace_fraction < 1.0f;
				if (QI (t0))
				{
					t1 = qbi::vlen (G->trace_endpos - mid) > 24.0f;
				}
				if (t0 && t1)
				{
					// (behind a wall)
					// (the one who burst it: as anyone, not by himself)
				}
				else
				{
					int by = e == E (f)->owner.ofs () ? G->world.ofs () : E (f)->owner.ofs ();
					if (qc::VR_FuelTank_Is (Ent (e)) != 0.0f)
					{
						t0 = (fire != 0.0f) && !E (e)->vr_fueltank_burstat;
						t1 = E (e)->takedamage;
						if ((fire && t0) && t1)
						{
							// (another tank in the flames: it bursts too)
							t0 = G->time + 0.150000006f;
							t0 = t0 + (qbi::random () * 0.150000006f);
							t1 = QF (QCPP_ADDRESS (e, fld::vr_fueltank_burstat, 628618));
							QCPP_STOREP (QI (t1), QI (t0));
							Ent (e).set (&qfields::enemy, Ent (by));
						}
					}
					else
					{
						G->vr_tankfield_hits = G->vr_tankfield_hits + 1.0f;
						glm::vec3 at = mid;
						// (its feet in the flames)
						t1 = E (f)->origin.z + 4.0f;
						at.z = qbi::max_ (E (e)->absmin.z + 4.0f, t1);
						if (!QI (fire))
						{
							qc::VR_ADGun_Poison (Ent (e), f, Ent (by), dps, ptime);
						}
						else
						{
							if (bi::pointcontents (at) <= qk::CONTENT_WATER)
							{
							}
							else
							{
								G->vr_burn_len = burn;
								// VR_Burn_Ignite(e, by, at, '0 0 1', VR_BURN_TOUCH);
								qc::VR_Burn_Ignite (Ent (e), Ent (by), at, glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f);
								G->vr_burn_len = 0.0f;
								float d = (qbi::cvar_hget (G->cvarh_vr_burn_damage) * qk::VR_TANKFIELD_TICK) * scale;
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
									qc::T_Damage (Ent (e), f, Ent (by), d);
									qc::VR_Hit_End ();
								}
							}
						}
					}
				}
			}
		}
		e = victims.next ();
	}
}

// vr_ad_enemyguns.qc:1208
float VR_TankField_Spot (Ent f, float xReach)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Spot);
	float a = qbi::random () * 6.28318548f;
	G->vr_tankfield_out = qbi::sqrt (qbi::random ());
	float r = G->vr_tankfield_out * xReach;
	glm::vec3 p = (E (f)->origin + (glm::vec3 (1.0f, 0.0f, 0.0f) * (qbi::cos (a) * r))) +
	              (glm::vec3 (0.0f, 1.0f, 0.0f) * (qbi::sin (a) * r));
	bi::traceline (E (f)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), p + glm::vec3 (0.0f, 0.0f, 16.0f), 1.0f, f);
	if (G->trace_fraction < 1.0f)
	{
		// (a wall in the way: not through it)
		return 0.0f;
	}
	bi::traceline (p + glm::vec3 (0.0f, 0.0f, 16.0f), p - glm::vec3 (0.0f, 0.0f, 48.0f), 1.0f, f);
	if (G->trace_fraction >= 1.0f)
	{
		// (no ground there: a ledge)
		return 0.0f;
	}
	G->vr_tankfield_spot = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f);
	return 1.0f;
}

// vr_ad_enemyguns.qc:1228
float VR_TankField_SomeOf (float x)
{
	const FnFrame frame (fnum::VR_TankField_SomeOf);
	// float(float x) VR_TankField_SomeOf = { return floor(max(0, x) + random()); };
	return qbi::floor (qbi::max_ (0.0f, x) + qbi::random ());
}

// vr_ad_enemyguns.qc:1237
void VR_TankField_Look (Ent f, float xStrength, float xDt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Look);
	float t0;
	float reach = qc::VR_TankField_Reach (f);
	// (a full tank's 96: 5.8)
	float area = qc::clamp ((reach * reach) / 1600.0f, 0.25f, 9.0f);
	float per = xDt / 0.100000001f;
	float i = 0.0f;
	float n = 0.0f;
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) +
	               (glm::vec3 (0.0f, 1.0f, 0.0f) * (0.550000012f + (0.449999988f * xStrength)));
	glm::vec3 look = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (0.300000012f + (0.699999988f * xStrength)));
	if (E (f)->vr_tf_kind == 1.0f)
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_flames)) * area;
		n = qc::VR_TankField_SomeOf (((t0 * 3.0f) * per) * (0.25f + (0.75f * xStrength)));
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			if (qc::VR_TankField_Spot (f, reach) &&
			    (bi::pointcontents (G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f)) > qk::CONTENT_WATER))
			{
				bi::particle2 (G->vr_tankfield_spot,
				               look,
				               qk::QVR_PARTICLE_PRESET_TANKFIRE,
				               2.0f + qbi::floor (((2.0f * xStrength) * qbi::random ()) + 0.5f));
				G->vr_tankfield_fx_fire = G->vr_tankfield_fx_fire + 1.0f;
			}
			i = i + 1.0f;
		}
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_smoke));
		n = qc::VR_TankField_SomeOf (((t0 * qc::clamp (area * 0.449999988f, 0.5f, 4.0f)) * per) * xStrength);
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			if (qc::VR_TankField_Spot (f, reach) &&
			    (bi::pointcontents (G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f)) > qk::CONTENT_WATER))
			{
				bi::particle2 (G->vr_tankfield_spot, look, qk::QVR_PARTICLE_PRESET_TANKSMOKE, 1.0f);
				G->vr_tankfield_fx_smoke = G->vr_tankfield_fx_smoke + 1.0f;
			}
			i = i + 1.0f;
		}
		return;
	}
	// (thick at once: a smoke bomb going off)
	float burst = (G->time - E (f)->vr_tf_start) < (E (f)->vr_tf_spread + 0.300000012f) ? 4.0f : 1.0f;
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_cloud));
	n = qc::VR_TankField_SomeOf (((t0 * qc::clamp (area, 0.5f, 9.0f)) * per) * burst);
	i = 0.0f;
	while (frame.turn () && (i < n))
	{
		if (qc::VR_TankField_Spot (f, reach) != 0.0f)
		{
			// (thinner toward its edge)
			float edge = qc::clamp ((1.0f - G->vr_tankfield_out) * 3.0f, 0.300000012f, 1.0f);
			v0 = glm::vec3 (1.5f, 0.0f, 0.0f) +
			     (glm::vec3 (0.0f, 1.0f, 0.0f) *
			      (0.699999988f + ((0.300000012f * reach) / qbi::max_ (1.0f, E (f)->vr_tf_radius))));
			bi::particle2 (G->vr_tankfield_spot,
			               v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (edge * xStrength)),
			               qk::QVR_PARTICLE_PRESET_TANKCLOUD,
			               1.0f);
			G->vr_tankfield_fx_cloud = G->vr_tankfield_fx_cloud + 1.0f;
		}
		i = i + 1.0f;
	}
	n = qc::VR_TankField_SomeOf (
	    (((qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_flames)) * area) * 0.5f) * per) * xStrength);
	i = 0.0f;
	while (frame.turn () && (i < n))
	{
		if (qc::VR_TankField_Spot (f, reach) != 0.0f)
		{
			v0 = G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f);
			bi::particle2 (v0,
			               glm::vec3 (0.0f, 0.0f, 0.150000006f) + qc::randomVec (0.0799999982f),
			               qk::QVR_PARTICLE_PRESET_ADPOISON,
			               1.0f);
		}
		i = i + 1.0f;
	}
}

// vr_ad_enemyguns.qc:1301
void VR_TankFlame_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankFlame_Think);
	if (G->time >= self->vr_tfm_end)
	{
		bi::remove (self);
		return;
	}
	float s = self->vr_tfm_size;
	if (G->time < self->vr_tfm_arrive)
	{
		float u = qc::clamp ((G->time - self->vr_tfm_born) /
		                         qbi::max_ (0.00999999978f, self->vr_tfm_arrive - self->vr_tfm_born),
		                     0.0f,
		                     1.0f);
		// (large on its way out)
		s = s * (1.60000002f - ((0.600000024f * u) * u));
	}
	else if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (self, self->vr_tfm_spot);
	}
	if (G->time > self->vr_tfm_fade)
	{
		float v = qc::clamp ((self->vr_tfm_end - G->time) / qbi::max_ (0.00999999978f, self->vr_tfm_end - self->vr_tfm_fade),
		                     0.0f,
		                     1.0f);
		self.set (&qfields::alpha, qbi::max_ (0.0299999993f, v));
		s = s * (0.449999988f + (0.550000012f * v));
	}
	self.set (&qfields::scale, s);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// vr_ad_enemyguns.qc:1330
void VR_TankField_Flames (Ent f, float s, float xLife)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Flames);
	float n = qbi::floor ((qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_models)) * s) + 0.5f);
	float spread = qbi::max_ (0.0500000007f, E (f)->vr_tf_spread);
	float lit = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		float tries = 0.0f;
		float ok = 0.0f;
		while (frame.turn () && (!ok) && (tries < 4.0f))
		{
			ok = qc::VR_TankField_Spot (f, E (f)->vr_tf_radius * 0.899999976f) &&
			     (bi::pointcontents (G->vr_tankfield_spot + glm::vec3 (0.0f, 0.0f, 4.0f)) > qk::CONTENT_WATER);
			tries = tries + 1.0f;
		}
		if (!QI (ok))
		{
		}
		else
		{
			int m = bi::spawn ().ofs ();
			Ent (m).set (&qfields::classname, qstr::vr_tankflame);
			Ent (m).set (&qfields::owner, f);
			Ent (m).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
			Ent (m).set (&qfields::solid, qk::SOLID_NOT);
			bi::setmodel (Ent (m), qstr::progs_flame2_mdl);
			bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			// (the large flame)
			Ent (m).set (&qfields::frame, 1.0f);
			QSETF (m, fld::angles_y, 629050, qbi::random () * 360.0f);
			bi::setorigin (Ent (m), E (f)->origin);
			Ent (m).set (&qfields::vr_tfm_spot, G->vr_tankfield_spot);
			Ent (m).set (&qfields::vr_tfm_born, G->time);
			Ent (m).set (&qfields::vr_tfm_arrive,
			             G->time + (spread * (0.600000024f + (0.400000006f * G->vr_tankfield_out))));
			Ent (m).set (&qfields::velocity,
			             (E (m)->vr_tfm_spot - E (f)->origin) * (1.0f / (E (m)->vr_tfm_arrive - G->time)));
			Ent (m).set (&qfields::vr_tfm_end, G->time + (xLife * (0.550000012f + (0.400000006f * qbi::random ()))));
			Ent (m).set (&qfields::vr_tfm_fade, E (m)->vr_tfm_end - qbi::min_ (1.20000005f, xLife * 0.25f));
			Ent (m).set (&qfields::vr_tfm_size,
			             (0.75f + (0.449999988f * qbi::random ())) * (0.699999988f + (0.300000012f * s)));
			Ent (m).set (&qfields::scale, E (m)->vr_tfm_size * 1.60000002f);
			// (the first lights its place)
			Ent (m).set (&qfields::alpha, lit != 0.0f ? 1.0f : 0.0f);
			lit = 1.0f;
			Ent (m).set (&qfields::think, game::Fn (fnum::VR_TankFlame_Think));
			Ent (m).set (&qfields::nextthink, G->time + 0.0500000007f);
			G->vr_tankflame_made = G->vr_tankflame_made + 1.0f;
		}
		i = i + 1.0f;
	}
}

// vr_ad_enemyguns.qc:1374
void VR_TankField_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Think);
	if (E (G->self)->vr_tf_hush && (G->time >= E (G->self)->vr_tf_hush))
	{
		qc::VR_TankField_Unwhoosh (G->self);
	}
	if (G->time >= E (G->self)->vr_tf_end)
	{
		qc::VR_TankField_Loop (G->self, 0.0f);
		if (!QI (E (G->self)->vr_tf_hush))
		{
			if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::adgun_a_tank_s_s_field,
				                         E (G->self)->vr_tf_kind == 1.0f ? qstr::fire.id () : qstr::poison.id (),
				                         E (G->self)->origin,
				                         G->time - E (G->self)->vr_tf_start));
			}
			bi::remove (G->self);
			return;
		}
		game::self ().set (&qfields::nextthink, E (G->self)->vr_tf_hush);
		return;
	}
	float k = qc::VR_TankField_Strength (G->self);
	qc::VR_TankField_Loop (G->self, qbi::ceil (k * 4.0f));
	float t90 = qc::clamp (G->time - E (G->self)->vr_tf_looked, 0.00999999978f, 0.200000003f);
	qc::VR_TankField_Look (G->self, k, t90);
	game::self ().set (&qfields::vr_tf_looked, G->time);
	if (G->time >= E (G->self)->vr_tf_tick)
	{
		game::self ().set (&qfields::vr_tf_tick, G->time + qk::VR_TANKFIELD_TICK);
		qc::VR_TankField_Damage (G->self);
	}
	// (spreading: smoothly)
	game::self ().set (&qfields::nextthink,
	                   G->time + ((G->time - E (G->self)->vr_tf_start) < E (G->self)->vr_tf_spread ? 0.0500000007f
	                                                                                               : 0.100000001f));
}

// vr_ad_enemyguns.qc:1410
Ent VR_TankField_Make (glm::vec3 at, float poison, float s, float xFuel, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TankField_Make);
	int f = bi::spawn ().ofs ();
	Ent (f).set (&qfields::classname, qstr::vr_tankfield);
	Ent (f).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (f).set (&qfields::solid, qk::SOLID_NOT);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 1024.0f), 1.0f, G->world);
	// (on the ground under it: a tank thrown up by another's blast too)
	bi::setorigin (Ent (f), G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
	Ent (f).set (&qfields::owner, xBy);
	Ent (f).set (&qfields::vr_tf_kind, poison != 0.0f ? 2.0f : 1.0f);
	Ent (f).set (&qfields::vr_tf_s, s);
	Ent (f).set (&qfields::vr_tf_start, G->time);
	float life = xFuel > 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_time)) * s : 0.0f;
	Ent (f).set (&qfields::vr_tf_end, G->time + life);
	Ent (f).set (&qfields::vr_tf_radius, qbi::max_ (16.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_radius)) * s);
	// (the burst's own reach first)
	Ent (f).set (&qfields::vr_tf_tick, G->time + 0.200000003f);
	Ent (f).set (&qfields::vr_tf_spread, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_field_spread)));
	Ent (f).set (&qfields::vr_tf_looked, G->time);
	Ent (f).set (&qfields::think, game::Fn (fnum::VR_TankField_Think));
	Ent (f).set (&qfields::nextthink, G->time + (E (f)->vr_tf_spread > 0.0f ? 0.0500000007f : 0.100000001f));
	if (xFuel > 0.0f)
	{
		if (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f)
		{
			// (the whoosh, its end, the hiss: precached as a burst comes, any map)
			qc::AD_WeaponsOnDemand ();
			qc::sound (Ent (f),
			           qk::CHAN_WEAPON,
			           Str (poison != 0.0f ? qstr::enforcer_fum_poisonon_wav.id () : qstr::enforcer_pyro_flameon_wav.id ()),
			           1.0f,
			           qk::ATTN_NORM);
			Ent (f).set (&qfields::vr_tf_hush, G->time + qk::VR_TANKFIELD_HUSH);
			G->vr_tankfield_whoosh = G->vr_tankfield_whoosh + 1.0f;
		}
		qc::sound (Ent (f),
		           qk::CHAN_BODY,
		           qstr::weapons_r_exp3_wav,
		           0.400000006f + ((0.600000024f * (s - 0.400000006f)) / 0.600000024f),
		           qk::ATTN_NORM);
	}
	if (life > 0.0f)
	{
		G->vr_tankfield_made = G->vr_tankfield_made + 1.0f;
		qc::VR_TankField_Loop (Ent (f), 4.0f);
		// (its first flames or puffs at the tank at once)
		qc::VR_TankField_Look (Ent (f), 1.0f, 0.0500000007f);
		if (!QI (poison))
		{
			qc::VR_TankField_Flames (Ent (f), s, life);
		}
		if (!(qbi::cvar_hget (G->cvarh_developer) != 0.0f))
		{
			return Ent (f);
		}
		bi::dprint (bi::sprintf (qstr::adgun_a_tank_s_s_field_2,
		                         poison != 0.0f ? qstr::poison.id () : qstr::fire.id (),
		                         E (f)->origin,
		                         life,
		                         E (f)->vr_tf_radius));
		return Ent (f);
	}
	if (!QI (E (f)->vr_tf_hush))
	{
		// (nothing to play: gone at its first think)
		Ent (f).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	return Ent (f);
}

// vr_ad_enemyguns.qc:1464
void VR_FuelTank_Burst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_Burst);
	F (OFS_PARM1) = E (G->self)->enemy.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	QCPP_CALL (629349, 2, game::entry<qc::VR_FuelTank_BurstNow>);
}

// vr_ad_enemyguns.qc:1470
void VR_FuelTank_BurstNow (Ent t, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FuelTank_BurstNow);
	float t0;
	int ternary_77505, ternary_77543, ternary_77544;
	if (!qc::VR_FuelTank_Is (t) || !E (t)->modelindex)
	{
		return;
	}
	float worn = QCPP_SEQ (E (t)->classname, qstr::vr_fueltank_worn);
	// (its wearer)
	int m = worn != 0.0f ? E (t)->owner.ofs () : G->world.ofs ();
	if (worn != 0.0f)
	{
		t0 = qc::VR_FuelTank_WornGun (t).bits ();
		ternary_77505 = QI (t0);
	}
	else
	{
		ternary_77505 = qc::VR_FuelTank_Gun (t).ofs ();
	}
	int g_ = ternary_77505;
	// float poison = g ? (g.weapon == WID_ADFUMIGATOR) : (t.model == "progs/vr_fueltank.mdl#7");
	int ternary_77507 = g_ ? QI (E (g_)->weapon == 27.0f) : QI (QCPP_SEQ (E (t)->model, qstr::progs_vr_fueltank_mdl_7));
	float poison = QF (ternary_77507);
	float full = g_ ? qc::WeaponIdToBaseClipSize (E (g_)->weapon) : 0.0f;
	float fuel = QF (g_) && E (g_)->weaponinst.bits () ? E (E (g_)->weaponinst)->wi_clip : 0.0f;
	float f = full > 0.0f ? qc::clamp (fuel / full, 0.0f, 1.0f) : 0.0f;
	if (QCPP_ENOT (g_) && E (t)->vr_hosecut)
	{
		// (cut free of its gun: the fuel it kept; "Cutting the hose")
		f = qc::clamp (E (t)->vr_fueltank_fuel, 0.0f, 1.0f);
		fuel = f;
	}
	glm::vec3 at = E (t)->origin + ((E (t)->mins + E (t)->maxs) * 0.5f);
	if (!QI (worn))
	{
		// (a hand holding it lets go)
		qc::VR_Carry_Forget (t);
	}
	if (g_)
	{
		Ent (g_).set (&qfields::weaponflags, (float)((int)E (g_)->weaponflags | (int)qk::QVR_WPNFLAG_TANK_BURST));
		if (E (g_)->weaponinst)
		{
			E (g_)->weaponinst.set (&qfields::wi_clip, 0.0f);
		}
		Ent (g_).set (&qfields::vr_depleted, 1.0f);
		Ent (g_).set (&qfields::vr_fuellink, G->world);
	}
	if (worn && QF (g_))
	{
		Ent (m).set (&qfields::vr_ag_wflags, (float)((int)E (m)->vr_ag_wflags | (int)qk::QVR_WPNFLAG_TANK_BURST));
		Ent (m).set (&qfields::vr_ag_reserve, 0.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
		int dropped = qc::VR_AG_DropHeld (Ent (m),
		                                  ((G->v_forward * 120.0f) + ((G->v_right * qc::crandom ()) * 60.0f)) +
		                                      glm::vec3 (0.0f, 0.0f, 140.0f))
		                  .ofs ();
		if (dropped)
		{
			Ent (dropped).set (&qfields::vr_depleted, 1.0f);
		}
	}
	G->vr_fueltank_bursts = G->vr_fueltank_bursts + 1.0f;
	G->vr_fueltank_burst_hit = 0.0f;
	qc::VR_FuelTank_Hush (t);
	t.set (&qfields::takedamage, qk::DAMAGE_NO);
	t.set (&qfields::th_die, game::Fn (fnum::SUB_Null));
	t.set (&qfields::solid, qk::SOLID_NOT);
	t.set (&qfields::vr_fuellink, G->world);
	bi::setmodel (t, qstr::empty);
	t.set (&qfields::think, game::Fn (fnum::SUB_Remove));
	t.set (&qfields::nextthink, G->time + 0.100000001f);
	if (f <= 0.0f)
	{
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 4.0f);
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 1.0f);
		qc::sound (t, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.800000012f, qk::ATTN_NORM);
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::adgun_a_tank_bursts_empty_at, at, E (xBy)->classname.bits ()));
		}
		return;
	}
	// (its reach, burning and poison: 40% near empty, all of it full)
	float s = 0.400000006f + (0.600000024f * f);
	float radius = qbi::max_ (16.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_radius)) * s;
	float blast = (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_damage)) * f) *
	              (poison != 0.0f ? 0.5f : 1.0f);
	float burn = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_burn)) * s;
	float dps = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poison)) * s;
	float ptime = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_burst_poisontime)) * s;
	float n = 4.0f + qbi::floor (14.0f * f);
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		glm::vec3 d = qbi::normalize (qc::randomVec (1.0f) + glm::vec3 (0.0f, 0.0f, 0.400000006f));
		bi::traceline (at, at + (((d * radius) * qbi::random ()) * 0.800000012f), 1.0f, t);
		bi::particle2 (G->trace_endpos,
		               d * 2.0f,
		               poison != 0.0f ? qk::QVR_PARTICLE_PRESET_ADPOISON : qk::QVR_PARTICLE_PRESET_ADFLAME,
		               2.0f + qbi::floor (3.0f * f));
		if (poison != 0.0f)
		{
			bi::particle2 (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_POISONPUFF, 1.0f);
		}
		i = i + 1.0f;
	}
	if (poison != 0.0f)
	{
		bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_POISONPUFF, 3.0f + qbi::floor (5.0f * f));
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
		qc::WriteCoord (to::everyoneLossy (), at.x);
		qc::WriteCoord (to::everyoneLossy (), at.y);
		qc::WriteCoord (to::everyoneLossy (), at.z);
	}
	int field = qc::VR_TankField_Make (at, poison, s, fuel, xBy).ofs ();
	RadiusList victims (at, radius); // (listed first: a victim's own blast links .chain anew)
	int e = victims.next ();
	while (frame.turn () && e)
	{
		if ((e == t.ofs ()) || (e == g_) || !E (e)->takedamage)
		{
		}
		else
		{
			glm::vec3 mid = E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f);
			bi::traceline (at, mid, 1.0f, t);
			if ((G->trace_fraction < 1.0f) && (qbi::vlen (G->trace_endpos - mid) > 24.0f))
			{
				// (behind a wall)
			}
			else
			{
				if (qc::VR_FuelTank_Is (Ent (e)) != 0.0f)
				{
					if (!QI (E (e)->vr_fueltank_burstat))
					{
						Ent (e).set (&qfields::vr_fueltank_burstat,
						             (G->time + 0.150000006f) + (qbi::random () * 0.150000006f));
						Ent (e).set (&qfields::enemy, xBy);
					}
					// (weaker at the edge)
				}
				else
				{
					float k = 1.0f - (0.600000024f * qc::clamp (qbi::vlen (mid - at) / radius, 0.0f, 1.0f));
					// (the one who burst it is set on fire or poisoned as anyone: not by himself)
					int by = e == xBy.ofs () ? G->world.ofs () : xBy.ofs ();
					glm::vec3 dir = qbi::normalize (mid - at);
					G->vr_fueltank_burst_hit = G->vr_fueltank_burst_hit + 1.0f;
					if (blast > 0.0f)
					{
						qc::VR_Hit_Begin (qk::QVR_HITKIND_NONE, -1.0f, mid, dir);
						qc::T_Damage (Ent (e), t, Ent (by), blast * k);
						qc::VR_Hit_End ();
					}
					if (!QI (E (e)->takedamage))
					{
						// (gone: gibbed)
					}
					else if (poison != 0.0f)
					{
						qc::VR_ADGun_Poison (Ent (e), t, Ent (by), dps * k, ptime);
					}
					else
					{
						if ((burn > 0.0f) && (bi::pointcontents (mid) > qk::CONTENT_WATER))
						{
							G->vr_burn_len = burn;
							qc::VR_Burn_Ignite (Ent (e), Ent (by), mid - (dir * 8.0f), dir, qk::VR_BURN_TOUCH);
							G->vr_burn_len = 0.0f;
						}
					}
				}
			}
		}
		e = victims.next ();
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::adgun_a_s_tank_bursts_at,
		                         poison != 0.0f ? qstr::poison.id () : qstr::fuel.id (),
		                         at,
		                         E (xBy)->classname.bits (),
		                         fuel,
		                         full,
		                         radius));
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
		t0 = E (field)->vr_tf_end - G->time;
		if (worn != 0.0f)
		{
			float t4 = bi::sprintf (qstr::worn_by_s, E (m)->classname.bits ()).bits ();
			ternary_77544 = QI (t4);
		}
		else
		{
			ternary_77544 = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::its_field_1f_s_reach_0f, t0, E (field)->vr_tf_radius, ternary_77544));
	}
}

// vr_ad_enemyguns.qc:1632
void VR_ADGun_StreamFx (Ent flame, float poison)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_StreamFx);
	float a = qbi::cvar_hget (G->cvarh_vr_adgun_stream_alpha);
	// (0: opaque)
	flame.set (&qfields::alpha, (a > 0.0f) && (a < 1.0f) ? qbi::max_ (0.100000001f, a) : 0.0f);
	float n = qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) *
	          (QCPP_SEQ (E (flame)->classname, qstr::vr_adflame) ? 0.5f : 1.0f);
	if ((n <= 0.0f) || (!poison && QCPP_SNE (E (flame)->model, G->ad_SBURST_FLAME)))
	{
		return;
	}
	// (a half: every other think on average)
	n = qbi::floor (n + qbi::random ());
	if (n > 0.0f)
	{
		float sp = qbi::vlen (E (flame)->velocity);
		// (as sent: under 8 a unit, by 1/16)
		glm::vec3 v = sp > 750.0f ? E (flame)->velocity * (750.0f / sp) : E (flame)->velocity;
		bi::particle2 (E (flame)->origin,
		               v * 0.00999999978f,
		               poison != 0.0f ? qk::QVR_PARTICLE_PRESET_ADPOISON : qk::QVR_PARTICLE_PRESET_ADFLAME,
		               n);
	}
}

// vr_ad_enemyguns.qc:1653
void VR_ADGun_StreamMuzzle (glm::vec3 org, glm::vec3 dir, float poison, float water)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_StreamMuzzle);
	float ternary;
	if ((qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) <= 0.0f) || water)
	{
		return;
	}
	glm::vec3 v0 = qbi::normalize (dir) * 0.600000024f;
	if (poison != 0.0f)
	{
		ternary = qk::QVR_PARTICLE_PRESET_ADPOISON;
	}
	else
	{
		ternary = qk::QVR_PARTICLE_PRESET_ADFLAME;
	}
	bi::particle2 (org, v0, ternary, 1.0f);
	if (!poison && qbi::random () < 0.300000012f)
	{
		bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 1.0f);
	}
}

// vr_ad_enemyguns.qc:1674
float VR_ADGun_FlameDoused (Ent flame, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameDoused);
	glm::vec3 ternary;
	glm::vec3 before = E (flame)->oldorigin;
	flame.set (&qfields::oldorigin, E (flame)->origin);
	if (QCPP_SNE (E (flame)->model, G->ad_SBURST_FLAME) || !qc::VR_Liquid_WetAt (E (flame)->origin) ||
	    (qbi::cvar_hget (G->cvarh_vr_burn_water_douse) <= 0.0f))
	{
		return 0.0f;
	}
	if (qveq (before, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		before = E (flame)->origin - (E (flame)->velocity * xStep);
	}
	if (qc::VR_Liquid_WetAt (before) != 0.0f)
	{
		ternary = E (flame)->origin;
	}
	else
	{
		ternary = qc::VR_Burn_WaterSurface (before, E (flame)->origin);
	}
	glm::vec3 at = ternary;
	qc::VR_Burn_Doused (at, 2.0f, flame);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::adgun_a_flame_s_s_into, E (E (flame)->owner)->classname.bits (), at));
	}
	return 1.0f;
}

// vr_ad_enemyguns.qc:1698
void VR_ADGun_FlameScorch (Ent flame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameScorch);
	float t0 = E (flame)->vr_adgun_scorched;
	float t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = QCPP_SNE (E (flame)->model, G->ad_SBURST_FLAME);
	}
	if ((t0 || t1) || qbi::cvar_hget (G->cvarh_vr_adgun_fx_scorch) <= 0.0f)
	{
		return;
	}
	flame.set (&qfields::vr_adgun_scorched, 1.0f);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::adgun_a_flame_s_s_scorches, E (E (flame)->owner)->classname.bits (), E (flame)->origin));
	}
	// particle2(flame.origin, normalize(flame.velocity) * 2, QVR_PARTICLE_PRESET_ADFLAMEHIT,
	glm::vec3 v0 = qbi::normalize (E (flame)->velocity) * 2.0f;
	bi::particle2 (E (flame)->origin, v0, qk::SVC_TEMPENTITY, qbi::cvar_hget (G->cvarh_vr_adgun_stream_fire) > 0.0f ? 1.0f : 0.0f);
}

// vr_ad_enemyguns.qc:1713
void VR_ADGun_FlameThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameThink);
	int t1;
	if (qc::VR_ADGun_FlameDoused (self, 0.0500000007f) != 0.0f)
	{
		bi::remove (self);
		return;
	}
	QSETF (self, fld::cnt, 630004, self->cnt + 1.0f);
	if ((self->cnt > 13.0f) || (G->time >= self->attack_finished))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::frame, qbi::min_ (6.0f, qbi::floor (self->cnt / 2.0f)));
	QSETF (self, fld::velocity_z, 630029, (self->velocity.z + 5.0f) + (qbi::random () * 10.0f));
	self.set (&qfields::velocity, self->velocity - (self->movedir * 0.0625f));
	QSETF (self, fld::nextthink, 630038, G->time + 0.0500000007f);
	float t0 = self->vr_adgun_poison > 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (self->model, G->ad_SBURST_POISON));
	}
	qc::VR_ADGun_StreamFx (self, float (t0 || QF (t1)));
}

// vr_ad_enemyguns.qc:1734
void VR_ADGun_FlameTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FlameTouch);
	if ((G->other == E (G->self)->owner) || qc::VR_OwnerSpared (game::self (), G->other) ||
	    (E (G->other)->solid == qk::SOLID_TRIGGER))
	{
		return;
	}
	if ((E (G->other)->solid == qk::SOLID_BSP) || (G->other == G->world))
	{
		// (spent on a wall, the floor or a brush: a scorch where it struck)
		qc::VR_ADGun_FlameScorch (G->self);
		if (!QI (E (G->other)->takedamage))
		{
			bi::remove (G->self);
			return;
		}
	}
	if (!QI (E (G->other)->takedamage))
	{
		return;
	}
	glm::vec3 dir = qbi::normalize (E (G->self)->velocity);
	G->vr_ad_ammo = E (G->self)->vr_adgun_poison > 0.0f ? qk::AD_AMMO_CELLS : qk::AD_AMMO_ROCKETS;
	float before = E (G->other)->health;
	// (it burns or poisons: no blood, no wound, no gore: combat.qc VR_Hit_Bloodless)
	qc::VR_Hit_BeginBloodless (E (G->self)->origin, dir);
	// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->vr_adgun_dmg);
	qc::VR_Hit_End ();
	G->vr_adgun_hits = G->vr_adgun_hits + qbi::max_ (0.0f, before - E (G->other)->health);
	G->vr_ad_ammo = 0.0f;
	if ((E (G->self)->vr_adgun_burn > 0.0f) && (bi::pointcontents (E (G->self)->origin) > qk::CONTENT_WATER))
	{
		G->vr_burn_len = E (G->self)->vr_adgun_burn;
		qc::VR_Burn_Ignite (G->other, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->origin, dir, qk::VR_BURN_NAIL);
		G->vr_burn_len = 0.0f;
	}
	if (E (G->self)->vr_adgun_poison > 0.0f)
	{
		qc::VR_ADGun_Poison (G->other,
		                     G->self,
		                     Ent (QI (E (G->self)->owner.bits ())),
		                     E (G->self)->vr_adgun_poison,
		                     E (G->self)->vr_adgun_ptime);
	}
	bi::remove (G->self);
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
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_adgun_stream2, xTime);
		return;
	}
	self.set (&qfields::vr_adgun_stream, xTime);
}

// vr_ad_enemyguns.qc:1785
float VR_ADGun_FlameLife (float xRange, float xSpeed)
{
	const FnFrame frame (fnum::VR_ADGun_FlameLife);
	float q = 1.0f - ((2.5f * xRange) / xSpeed);
	// ((1 - 1.25 * 0.7)^2: farther than it flies in 0.7 s)
	if (q <= 0.015625f)
	{
		return 0.699999988f;
	}
	return qbi::max_ (0.100000001f, (1.0f - qbi::sqrt (q)) / 1.25f);
}

// vr_ad_enemyguns.qc:1795
void VR_ADGun_FireFlame (Ent self, float xHand, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FireFlame);
	float poison = xWid == WID_ADFUMIGATOR;
	if (!QI (qc::VR_ADGun_GetStream (self, xHand)))
	{
		qc::AD_WeaponsOnDemand ();
		float t3 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
		qc::sound (self,
		           t3,
		           Str (poison != 0.0f ? qstr::enforcer_fum_poisonon_wav.id () : qstr::enforcer_pyro_flameon_wav.id ()),
		           1.0f,
		           qk::ATTN_NORM);
	}
	qc::VR_ADGun_SetStream (self, xHand, G->time);
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	glm::vec3 org = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	int f = bi::spawn ().ofs ();
	Ent (f).set (&qfields::classname, qstr::vr_adflame);
	Ent (f).set (&qfields::vr_dmgflags, (float)(dmgf::fire | dmgf::noImpulse | dmgf::bloodless)); // (sysdmg)
	qc::VR_DamageCredit_FromHand (Ent (f), self, xHand);
	Ent (f).set (&qfields::owner, self);
	Ent (f).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (f).set (&qfields::solid, qk::SOLID_TRIGGER);
	float water = bi::pointcontents (org) <= qk::CONTENT_WATER;
	bi::setmodel (Ent (f),
	              Str (poison != 0.0f ? G->ad_SBURST_POISON : (water != 0.0f ? G->ad_SBURST_SMOKE : G->ad_SBURST_FLAME)));
	bi::setorigin (Ent (f), org);
	// (where it was at its last think: VR_ADGun_FlameThink's surface, going into water)
	Ent (f).set (&qfields::oldorigin, org);
	bi::setsize (Ent (f), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	float speed = qbi::max_ (100.0f, qc::VR_ADGun_Value (xWid, qstr::speed));
	glm::vec3 v3 = dir * speed;
	Ent (f).set (&qfields::movedir, v3 + qc::randomVec (10.0f));
	v3 = E (f)->movedir;
	Ent (f).set (&qfields::velocity, v3 + qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_SPRAY));
	bi::anglemod (350.0f + (qbi::random () * 20.0f));
	QSETF (f, fld::angles_z, 630260, F (OFS_RETURN));
	Ent (f).set (&qfields::cnt, 0.0f);
	float t90 = qc::VR_ADGun_FlameLife (qc::VR_ADGun_Value (xWid, qstr::range), speed);
	Ent (f).set (&qfields::attack_finished, G->time + t90);
	Ent (f).set (&qfields::vr_adgun_wid, xWid);
	Ent (f).set (&qfields::vr_adgun_dmg, water && (!poison) ? 0.0f : qc::VR_ADGun_Value (xWid, qstr::damage));
	Ent (f).set (&qfields::vr_adgun_burn, poison || water ? 0.0f : qc::VR_ADGun_Value (xWid, qstr::burn));
	Ent (f).set (&qfields::vr_adgun_poison, poison != 0.0f ? qc::VR_ADGun_Value (xWid, qstr::poison) : 0.0f);
	Ent (f).set (&qfields::vr_adgun_ptime, poison != 0.0f ? qc::VR_ADGun_Value (xWid, qstr::poisontime) : 0.0f);
	Ent (f).set (&qfields::think, game::Fn (fnum::VR_ADGun_FlameThink));
	Ent (f).set (&qfields::nextthink, G->time + 0.0500000007f);
	Ent (f).set (&qfields::touch, game::Fn (fnum::VR_ADGun_FlameTouch));
	qc::VR_ADGun_StreamFx (Ent (f), poison);
	qc::VR_ADGun_StreamMuzzle (org, dir, poison, water);
	if (self->ishuman != 0.0f)
	{
		bi::weaponfired (self, xHand + 2.0f);
	}
}

// vr_ad_enemyguns.qc:1850
void VR_ADGun_MonsterStreamEnd (Ent m, float xWid, float xGone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_MonsterStreamEnd);
	int ternary;
	if (!QI (E (m)->vr_adgun_stream))
	{
		return;
	}
	m.set (&qfields::vr_adgun_stream, 0.0f);
	G->vr_ag_stream_ends = G->vr_ag_stream_ends + 1.0f;
	G->vr_ag_stream_ends_gone = G->vr_ag_stream_ends_gone + (xGone != 0.0f);
	if (xWid == WID_ADFUMIGATOR)
	{
		ternary = qstr::enforcer_fum_poisonoff_wav.id ();
	}
	else
	{
		ternary = qstr::enforcer_pyro_flameoff_wav.id ();
	}
	qc::sound (m, qk::CHAN_WEAPON, Str (ternary), 1.0f, qk::ATTN_NORM);
}

// vr_ad_enemyguns.qc:1863
void VR_ADGun_Frame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Frame);
	float last = qc::VR_ADGun_GetStream (self, xHand);
	if (!QI (last))
	{
		return;
	}
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float gap = (qbi::max_ (0.0500000007f, qc::VR_ADGun_Value (WID_ADPYRO, qstr::rate)) * 2.0f) + 0.0500000007f;
	if ((wid == WID_ADPYRO) || (wid == WID_ADFUMIGATOR))
	{
		gap = (qbi::max_ (0.0500000007f, qc::VR_ADGun_Value (wid, qstr::rate)) * 2.0f) + 0.0500000007f;
	}
	if ((G->time - last) < gap && ((wid == WID_ADPYRO) || (wid == WID_ADFUMIGATOR)))
	{
		return;
	}
	qc::VR_ADGun_SetStream (self, xHand, 0.0f);
	// sound(self, VRGetGunChannel(xHand), wid == WID_ADFUMIGATOR ? "enforcer/fum_poisonoff.wav" : "enforcer/pyro_flameoff.wav", 1,
	float t7 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	// ATTN_NORM);
	qc::sound (self,
	           t7,
	           Str (wid == 27.0f ? qstr::enforcer_fum_poisonoff_wav.id () : qstr::enforcer_pyro_flameoff_wav.id ()),
	           1.0f,
	           1.0f);
}

// vr_ad_enemyguns.qc:1890
float VR_ADGun_Attack (float xHand, float xWeapon, float, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_Attack);
	if (!qc::VR_IsADGun (xWeapon) || qc::VRGetWeaponClip (game::self (), xHand) < 1.0f)
	{
		return 0.0f;
	}
	qc::RuneApplyBlackNoise (G->self);
	qc::SuperDamageSound (game::self ());
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	// wake monsters up
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	float heardAs = WID_ROCKET_LAUNCHER;
	// if(xWeapon == WID_ADDEFENDER)       { heardAs = WID_SUPER_SHOTGUN; }
	switch (qcpp_case (xWeapon))
	{
		case 23:
			heardAs = WID_SUPER_SHOTGUN;
			// else if(xWeapon == WID_ADGRENADE)   { heardAs = WID_GRENADE_LAUNCHER; }
			break;
		case 21:
			heardAs = WID_GRENADE_LAUNCHER;
			// else if(xWeapon == WID_ADCROSSBOW)  { heardAs = WID_NAILGUN; } // (a crossbow: as quiet as the nailgun)
			break;
		case 28:
			heardAs = WID_NAILGUN;
			break;
	}
	// QVR: heard (vr_stealth.qc)
	qc::VR_Stealth_Shot (G->self, heardAs);
	float t0 = qc::VRGetWeaponClip (game::self (), xHand) - 1.0f;
	qc::VRSetWeaponClip (game::self (), xHand, t0);
	float stream = (xWeapon == WID_ADPYRO) || (xWeapon == WID_ADFUMIGATOR);
	if (!QI (stream))
	{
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
			break;
		default:
			if (stream != 0.0f)
			{
				qc::VR_ADGun_FireFlame (game::self (), xHand, xWeapon);
			}
			else
			{
				qc::VR_ADGun_FirePlasma (game::self (), xHand, xWeapon);
			}
			break;
	}
	if (!QI (stream))
	{
		// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
		qc::VR_WeaponFired (game::self (), xHand);
	}
	float next = qc::VR_ADGun_Value (xWeapon, Str (stream != 0.0f ? qstr::rate.id () : qstr::refire.id ()));
	F (OFS_PARM0) = qbi::max_ (0.0500000007f, next);
	I (OFS_PARM1) = G->self.ofs ();
	QCPP_CALL (630516, 2, game::entry<qc::RuneApplyHell>);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	qc::updateAmmoCounters (game::self ());
	if (qc::VRGetWeaponClip (game::self (), xHand) < 1.0f)
	{
		qc::VR_EnemyGun_Spent (game::self (), xHand);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		t0 = qc::VR_ADGun_Name (xWeapon).bits ();
		bi::dprint (bi::sprintf (qstr::adgun_s_fired_hand_g_g, t0, xHand, qc::VRGetWeaponClip (game::self (), xHand)));
	}
	return 1.0f;
}

// vr_ad_enemyguns.qc:1970
Ent VR_ADWeapons_Make (Ent p, float choice, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Make);
	int ternary;
	bi::makevectors (E (p)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	int e = bi::spawn ().ofs ();
	bi::setorigin (Ent (e), (E (p)->origin + (G->v_forward * xDist)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	{
		const SelfScope selfScope {Ent (e)};
		qc::VR_EnemyDispenser_Spawn (choice);
	}
	if (choice < 312.0f)
	{
		// (an upgrade's pickup: removed outside Weapon Upgrades' scope)
		if (QI (QCPP_SNE (E (e)->model, qstr::empty)))
		{
			ternary = e;
			return Ent (ternary);
		}
		ternary = G->world.ofs ();
		return Ent (ternary);
	}
	float wid = (WID_ADROCKET + choice) - 312.0f;
	int t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->weapon == wid && E (t)->vr_drop_born == G->time)
		{
			return Ent (t);
		}
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return G->world;
}

// vr_ad_enemyguns.qc:1995
void VR_ADWeapons_Take (Ent p, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Take);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	int was = G->self.ofs ();
	int wasOther = G->other.ofs ();
	p.set (&qfields::touchinghand, qk::cVR_MainHand);
	w.set (&qfields::handtouch_hand, qk::cVR_MainHand);
	w.set (&qfields::handtouch_ent, p);
	G->other = p;
	G->self = w;
	float catching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (w)->handtouch);
	G->forcegrabCatching = catching;
	G->self = Ent (was);
	G->other = Ent (wasOther);
}

// vr_ad_enemyguns.qc:2014
float VR_ADWeapons_Rounds (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Rounds);
	// float wid = VRGetEntWeapon(p, cVR_MainHand);
	float wid = E (p)->weapon + (E (p)->weapon2 * 0.0f);
	float ammo = qc::WeaponIdToAmmoId (wid, 0.0f);
	float reserve = qc::VR_IsADGun (wid) || (ammo == qk::AID_NONE) ? 0.0f : qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, ammo);
	return qc::VRGetEntWeaponClip (p, qk::cVR_MainHand) + reserve;
}

// vr_ad_enemyguns.qc:2024
float VR_ADWeapons_Fire (Ent p, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Fire);
	float ok, t3;
	// float wid = VRGetEntWeapon(p, cVR_MainHand);
	float wid = E (p)->weapon + (E (p)->weapon2 * 0.0f);
	int inst = qc::VRGetEntWeaponInst (p, qk::cVR_MainHand).ofs ();
	float before = qc::VR_ADWeapons_Rounds (p);
	float code = qc::AD_UpgradeCode (Ent (inst));
	int was = G->self.ofs ();
	G->self = p;
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	float spent = 0.0f;
	if (wid == WID_AXE)
	{
		float scale = qc::AD_AxeScale (qk::cVR_MainHand);
		ok = scale > 1.0f;
		G->self = Ent (was);
		t3 = qc::WeaponIdToWeaponName (wid).bits ();
		bi::bprint (bi::sprintf (qstr::adweapons_s_hand_weapon_g_s,
		                         xWhat,
		                         wid,
		                         t3,
		                         code,
		                         scale,
		                         ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
		return ok;
	}
	game::self ().set (&qfields::attack_finished, 0.0f);
	float t2 = QF (QCPP_ADDRESS (G->self, fld::weapon, 630692));
	t3 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 630693));
	qc::W_AttackImpl (qk::cVR_MainHand, wid, E (G->self)->weaponflags, 0.0f, QI (t2), QI (t3));
	G->self = Ent (was);
	spent = before - qc::VR_ADWeapons_Rounds (p);
	float want = 1.0f;
	// (the Widowmaker: a third shell from the reserve)
	if (wid == WID_SUPER_SHOTGUN)
	{
		want = (float)((int)code & (int)2.0f) != 0.0f ? 3.0f : 2.0f;
	}
	// ok = ((spent == want) && (VRGetEntWeapon(p, cVR_MainHand) == wid));
	ok = (spent == want) && ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == wid);
	t2 = qc::WeaponIdToWeaponName (wid).bits ();
	int t90 = qc::WeaponIdToModel (wid, 0.0f).id ();
	bi::bprint (bi::sprintf (qstr::adweapons_s_hand_weapon_g_s_2, xWhat, wid, t2, code, QF (t90)));
	bi::bprint (bi::sprintf (qstr::fired_rounds_g_g_g_want,
	                         before,
	                         before - spent,
	                         spent,
	                         want,
	                         ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
	return ok;
}

// vr_ad_enemyguns.qc:2058
void VR_ADWeapons_Report (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADWeapons_Report);
	float t0;
	int t1 = I (77507); // (read before written on a path: the VM's slot)
	float guns = 0.0f;
	float gunsOk = 0.0f;
	float pickups = 0.0f;
	int t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && t)
	{
		if (qc::VR_IsADGun (E (t)->weapon) != 0.0f)
		{
			guns = guns + 1.0f;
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
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = (E (e)->vr_ad_upgrade != 0.0f) && QCPP_SNE (E (e)->model, qstr::empty);
		if (QI (t0))
		{
			t1 = QI (E (e)->modelindex > 0.0f);
		}
		pickups = pickups + (t0 && QF (t1));
		e = bi::nextent (Ent (e)).ofs ();
	}
	// float wid = VRGetEntWeapon(p, cVR_MainHand);
	float wid = E (p)->weapon + (E (p)->weapon2 * 0.0f);
	bi::bprint (bi::sprintf (qstr::adweapons_report_ad_guns_lying_g, guns, gunsOk, pickups));
	float t2 = qc::WeaponIdToWeaponName (wid).bits ();
	float t3 = qc::AD_UpgradeCode (Ent (QI (qc::VRGetEntWeaponInst (p, qk::cVR_MainHand).bits ())));
	float t4 = qc::VRGetEntWeaponClip (p, qk::cVR_MainHand);
	bi::bprint (bi::sprintf (qstr::main_hand_g_s_upgrade_g, wid, t2, t3, t4, qc::VR_ADWeapons_Rounds (p)));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
