// vr_ad_bridge.cpp -- the game code of QuakeC's vr_ad_bridge.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_ad_bridge.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
constexpr int AD_KEY_WIDS_ = 35853;
constexpr int AD_KEY_BITS_ = 35846;
constexpr int AD_UPGRADES_ = 35867;
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int parm1_43 = 43;
constexpr int parm64 = 143;
constexpr int return_ = 1;
constexpr int parm2 = 10;
constexpr int world = 30;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int velocity_z = 18;
constexpr int ad_moditems = 3188;
constexpr int weapon = 50;
constexpr int wi_adup = 716;
constexpr int weapon2 = 125;
constexpr int holsterweapon0 = 141;
constexpr int holsterweapon1 = 142;
constexpr int holsterweapon2 = 143;
constexpr int holsterweapon3 = 144;
constexpr int holsterweapon4 = 145;
constexpr int holsterweapon5 = 146;
constexpr int ad_bodyonflr = 3569;
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AD_Extensions = 19373;
constexpr int VR_AD_WaterAlpha = 19374;
constexpr int VR_AD_Fog = 19375;
constexpr int VR_AD_RemoveAttachments = 19376;
constexpr int AD_BreakKind = 19377;
constexpr int AD_Run = 19378;
constexpr int VR_AD_DamageOurs = 19379;
constexpr int VR_AD_Hit = 19380;
constexpr int VR_AD_SetCurrentAmmo = 19381;
constexpr int VR_AD_PelletDamage = 19382;
constexpr int AD_Damage = 19383;
constexpr int AD_WorldSpawn = 19384;
constexpr int AD_SendSkybox = 19385;
constexpr int VR_AD_Skybox = 19386;
constexpr int VR_AD_SkyFog = 19387;
constexpr int AD_Frame = 19388;
constexpr int AD_SelectSpawnPoint = 19389;
constexpr int AD_PlayerSpawned = 19390;
constexpr int AD_PlayerPreThink = 19391;
constexpr int AD_PlayerPostThink = 19392;
constexpr int AD_PlayerLanded = 19393;
constexpr int AD_ItemAppear = 19394;
constexpr int AD_ItemStartOff = 19395;
constexpr int AD_ItemRespawnUse = 19396;
constexpr int AD_ItemTaken = 19397;
constexpr int AD_MegaRot = 19398;
constexpr int AD_SetChangeParms = 19399;
constexpr int AD_ParmWid = 19400;
constexpr int AD_ParmSet = 19401;
constexpr int AD_WorldWeaponKeys = 19403;
constexpr int AD_DecodeLevelParms = 19404;
constexpr int AD_ChangelevelSpawn = 19405;
constexpr int AD_ChangelevelUse = 19406;
constexpr int AD_ChangelevelTouch = 19407;
constexpr int AD_SyncActivator = 19408;
constexpr int AD_ShareActivator = 19409;
constexpr int AD_ForgetKindKeys = 19410;
constexpr int AD_ForgetDeathTarget = 19411;
constexpr int AD_MonsterKilled = 19412;
constexpr int AD_ProjectileRules = 19413;
constexpr int AD_Pellets = 19414;
constexpr int AD_MonsterSpeed = 19415;
constexpr int AD_FirePellets = 19416;
constexpr int AD_EnemyPellets = 19417;
constexpr int AD_WeaponUpgraded = 19418;
constexpr int AD_UpgradeRow = 19419;
constexpr int AD_UpgradeWid = 19420;
constexpr int AD_UpgradeMapClass = 19421;
constexpr int AD_UpgradeVRModel = 19422;
constexpr int AD_UpgradeFor = 19423;
constexpr int AD_VRModelName = 19424;
constexpr int AD_EnsureVRModel = 19425;
constexpr int AD_WeaponModel = 19426;
constexpr int AD_SyncModel = 19427;
constexpr int AD_SyncWeaponModels = 19428;
constexpr int AD_UpgradeGiven = 19429;
constexpr int AD_UpgradeCode = 19430;
constexpr int AD_UpgradeDecode = 19431;
constexpr int AD_CarriedInst = 19432;
constexpr int AD_PackWeaponUpgrades = 19433;
constexpr int AD_HandUpgraded = 19436;
constexpr int AD_ShadowAxeIn = 19437;
constexpr int AD_AxeScale = 19438;
constexpr int AD_AxeMark = 19439;
constexpr int VR_AD_ShadowAxeHit = 19440;
constexpr int AD_CarriesUpgrade = 19441;
constexpr int VR_AD_HasUpgrade = 19442;
constexpr int AD_ShadowAxeChop = 19443;
constexpr int AD_FireWidowmaker = 19444;
constexpr int AD_Widowmaker = 19445;
constexpr int AD_WidowmakerSpin = 19446;
constexpr int AD_WidowmakerSpunUp = 19447;
constexpr int AD_WidowmakerSpinFrame = 19448;
constexpr int AD_WidowmakerSpinHook = 19449;
constexpr int AD_WidowmakerIn = 19450;
constexpr int AD_PlasmaGunInst = 19451;
constexpr int AD_PlasmaGun = 19452;
constexpr int AD_PlasmaFireSound = 19453;
constexpr int AD_FirePlasma = 19454;
constexpr int VR_AD_WeaponTouch = 19455;
constexpr int AD_UpgradeGate = 19456;
constexpr int AD_UpgradeItem = 19457;
constexpr int weapon_upgrade_axe = 19458;
constexpr int weapon_hammer = 19459;
constexpr int weapon_upgrade_ssg = 19460;
constexpr int weapon_upgrade_lg = 19461;
constexpr int weapon_plasmagun = 19462;
constexpr int AD_UpgradeProp = 19463;
constexpr int toolgun_upgrade_axe = 19464;
constexpr int toolgun_upgrade_ssg = 19465;
constexpr int toolgun_upgrade_lg = 19466;
constexpr int weapon_upgrade_ghook = 19467;
constexpr int VR_AD_PelletPrepare = 19468;
constexpr int VR_AD_PelletLaunch = 19469;
constexpr int VR_AD_Cuts = 19470;
constexpr int VR_AD_PopTopUp = 19471;
constexpr int VR_AD_PelletHit = 19472;
constexpr int VR_AD_RocketBoom = 19473;
constexpr int VR_AD_Ordnance = 19474;
constexpr int VR_AD_PelletSpeed = 19475;
constexpr int AD_AmmoModel = 19476;
constexpr int AD_AmmoBoxFit = 19477;
constexpr int VR_AD_ShaftBlocked = 19478;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_tears {70369}; // "ad_tears"
constexpr game::StrImm adshots_pellet_s_part_g_damage {70390}; // "adshots: pellet %s part %g damage %g pop %g at %v\n"
constexpr game::StrImm adshots_pop_blast_g_chance_3f {70389}; // "adshots: pop blast %g chance %.3f before %.3f roll %.3f\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm falling {56575}; // "falling"
constexpr game::StrImm func_weapon_grabbable {58193}; // "func_weapon_grabbable"
constexpr game::StrImm maps_start_bsp {53881}; // "maps/start.bsp"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_h2ojump_wav {56590}; // "player/h2ojump.wav"
constexpr game::StrImm player_land2_wav {56591}; // "player/land2.wav"
constexpr game::StrImm player_land_wav {53912}; // "player/land.wav"
constexpr game::StrImm progs_ammo {70391}; // "progs/ammo_"
constexpr game::StrImm progs_ammo_cells0_mdl {68140}; // "progs/ammo_cells0.mdl"
constexpr game::StrImm progs_ammo_cells1_mdl {68139}; // "progs/ammo_cells1.mdl"
constexpr game::StrImm progs_ammo_nails0_mdl {68130}; // "progs/ammo_nails0.mdl"
constexpr game::StrImm progs_ammo_nails1_mdl {68129}; // "progs/ammo_nails1.mdl"
constexpr game::StrImm progs_ammo_rockets0_mdl {68133}; // "progs/ammo_rockets0.mdl"
constexpr game::StrImm progs_ammo_rockets1_mdl {68132}; // "progs/ammo_rockets1.mdl"
constexpr game::StrImm progs_ammo_shells0_mdl {68126}; // "progs/ammo_shells0.mdl"
constexpr game::StrImm progs_ammo_shells1_mdl {68124}; // "progs/ammo_shells1.mdl"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm vr_ad_s_own_s_pickup {70388}; // "VR: AD's own %s pickup is not taken by a Quake VR player\n"
constexpr game::StrImm vr_ad_s_sky_s_sent {70360}; // "VR: AD's sky %s sent\n"
constexpr game::StrImm vr_ad_test {51140}; // "vr_ad_test"
constexpr game::StrImm vr_derived_plasma_fire_wav {70359}; // "vr/derived/plasma_fire.wav"
constexpr game::StrImm vr_s_the_s_in_hand {70375}; // "VR: %s: the %s in hand %g (weapon %g) is upgraded\n"
constexpr game::StrImm vr_the_shadow_axe_chops_s {70383}; // "VR: the Shadow Axe chops %s's body\n"
constexpr game::StrImm vr_torch_light_wav {55291}; // "vr/torch_light.wav"
constexpr game::StrImm vr_widowmaker_shot_wav {70358}; // "vr/widowmaker_shot.wav"
constexpr game::StrImm widowmaker_hand_g_fired_from_s {70387}; // "widowmaker: hand %g fired from %s, %g in its tube\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_bridge.qc:641
void ArrayGet_AD_KEY_WIDS (float __indexg)
{
	QCPP_ENTERF (24993);
	// float AD_KEY_WIDS[7] = { WID_SHOTGUN, WID_SUPER_SHOTGUN, WID_NAILGUN, WID_SUPER_NAILGUN, WID_GRENADE_LAUNCHER,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::AD_KEY_WIDS_);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::AD_KEY_WIDS_ + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::AD_KEY_WIDS_ + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::AD_KEY_WIDS_ + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::AD_KEY_WIDS_ + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::AD_KEY_WIDS_ + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::AD_KEY_WIDS_ + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (g::AD_KEY_WIDS_ + 6);
	return;
}

// vr_ad_bridge.qc:639
void ArrayGet_AD_KEY_BITS (float __indexg)
{
	QCPP_ENTERF (24994);
	// float AD_KEY_BITS[7] = { ad_IT_SHOTGUN, ad_IT_SUPER_SHOTGUN, ad_IT_NAILGUN, ad_IT_SUPER_NAILGUN, ad_IT_GRENADE_LAUNCHER,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::AD_KEY_BITS_);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::AD_KEY_BITS_ + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::AD_KEY_BITS_ + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::AD_KEY_BITS_ + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::AD_KEY_BITS_ + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::AD_KEY_BITS_ + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::AD_KEY_BITS_ + 6);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 7.0f));
	QCPP_RETURNG (g::AD_KEY_BITS_ + 6);
	return;
}

// vr_ad_bridge.qc:691
void ArrayGet_order (float __indexg)
{
	QCPP_ENTERF (24995);
	constexpr int l_order = 77508;
	// float order[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_order);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_order + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_order + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (l_order + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_order + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_order + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_order + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (l_order + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (l_order + 7);
	return;
}

// vr_ad_bridge.qc:987
void ArrayGet_AD_UPGRADES (float __indexg)
{
	QCPP_ENTERF (24996);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 11.0f)
		{
			if (__indexg < 6.0f)
			{
				if (__indexg < 3.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::AD_UPGRADES_);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::AD_UPGRADES_ + 1);
						return;
					}
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::AD_UPGRADES_ + 2);
					return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::AD_UPGRADES_ + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::AD_UPGRADES_ + 4);
					return;
				}
			}
			if (__indexg < 8.0f)
			{
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::AD_UPGRADES_ + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::AD_UPGRADES_ + 6);
					return;
				}
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 9);
				return;
			}
		}
		if (__indexg < 16.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::AD_UPGRADES_ + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::AD_UPGRADES_ + 11);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 12);
				return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 13);
				return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 14);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::AD_UPGRADES_ + 17);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			QCPP_RETURNG (g::AD_UPGRADES_ + 18);
			return;
		}
		if (__indexg < 20.0f)
		{
			QCPP_RETURNG (g::AD_UPGRADES_ + 19);
			return;
		}
		if (__indexg < 21.0f)
		{
			QCPP_RETURNG (g::AD_UPGRADES_ + 20);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 21.0f));
	QCPP_RETURNG (g::AD_UPGRADES_ + 20);
	return;
}

// vr_ad_bridge.qc:1182
void ArrayGet_wids_24997 (float __indexg)
{
	QCPP_ENTERF (24997);
	constexpr int l_wids = 77501;
	// float wids[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_wids);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_wids + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_wids + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (l_wids + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_wids + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_wids + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_wids + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (l_wids + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (l_wids + 7);
	return;
}

// vr_ad_bridge.qc:1207
void ArrayGet_wids_24998 (float __indexg)
{
	QCPP_ENTERF (24998);
	constexpr int l_wids = 77501;
	// float wids[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_wids);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_wids + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_wids + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (l_wids + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_wids + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_wids + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_wids + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (l_wids + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (l_wids + 7);
	return;
}


// vr_ad_bridge.qc:19
float VR_AD_Extensions ()
{
	const FnFrame frame (fnum::VR_AD_Extensions);
	// return FALSE;
	return 0.0f;
}

// vr_ad_bridge.qc:26
void VR_AD_WaterAlpha (float)
{
	const FnFrame frame (fnum::VR_AD_WaterAlpha);
	// };
}

// vr_ad_bridge.qc:31
float VR_AD_Fog (Ent client, float density, glm::vec3 colour)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Fog);
	// if(client.flags & FL_CLIENT)
	if ((float)((int)E (client)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// VR_Fog_Set(client, density, colour);
		qc::VR_Fog_Set (client, density, colour, 0.0f);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:43
void VR_AD_RemoveAttachments (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_RemoveAttachments);
	float i, t0, t1;
	int a, b, c, x, ternary, ternary_77506;
	// if(!(e.flags & FL_MONSTER))
	if (!QI ((float)((int)E (e)->flags & (int)G->FL_MONSTER_)))
	{
		// return;
		return;
	}
	// entity a = e.ad_attachment, b = e.ad_attachment2, c = e.ad_attachment3;
	a = E (e)->ad_attachment.ofs ();
	b = E (e)->ad_attachment2.ofs ();
	c = E (e)->ad_attachment3.ofs ();
	// e.ad_attachment = e.ad_attachment2 = e.ad_attachment3 = world;
	e.set (&qfields::ad_attachment3, G->world);
	e.set (&qfields::ad_attachment2, G->world);
	e.set (&qfields::ad_attachment, G->world);
	// for(float i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// entity x = i == 0 ? a : (i == 1 ? b : c);
		if (i == 0.0f)
		{
			ternary = a;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77506 = b;
			}
			else
			{
				ternary_77506 = c;
			}
			ternary = ternary_77506;
		}
		x = ternary;
		// if(x != world && x != e && !(x.flags & (FL_CLIENT | FL_MONSTER)))
		t1 = x != e.ofs ();
		t0 = (x != G->world.ofs ()) && t1;
		if (QI (t0))
		{
			t1 = !(float)((int)E (x)->flags & (int)40.0f);
		}
		if (t0 && t1)
		{
			// remove(x);
			bi::remove (Ent (x));
		}
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_ad_bridge.qc:63
float AD_BreakKind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BreakKind);
	float s, t0;
	// if(e.ad_classgroup != ad_CG_BREAKABLE || (e.ad_classtype != ad_CT_FUNCBREAK && e.ad_classtype != ad_CT_FUNCBREAKMDL))
	if (E (e)->ad_classgroup != G->ad_CG_BREAKABLE ||
	    (E (e)->ad_classtype != G->ad_CT_FUNCBREAK && E (e)->ad_classtype != G->ad_CT_FUNCBREAKMDL))
	{
		// return VR_PROPK_NONE;
		return 0.0f;
	}
	// float s = e.style;
	s = E (e)->style;
	// if(s == ad_BTYPE_GLASS || s == ad_BTYPE_CERAMIC)
	if ((s == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (s == G->QVR_HS_RIGHT_UPPER_HOLSTER_))
	{
		// return VR_PROPK_GLASS;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(s == ad_BTYPE_METAL)
	if (s == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return VR_PROPK_METAL;
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(s == ad_BTYPE_WOOD || s == ad_BTYPE_FLESH || s == ad_BTYPE_CUSTOM)
	t0 = (s == G->VR_ATT_DAGGER_) || (s == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (t0 || (s == G->MOVETYPE_BOUNCE_))
	{
		// return VR_PROPK_WOOD;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return VR_PROPK_STONE; // (rock, brick)
	return G->AID_LAVA_NAILS_;
}

// vr_ad_bridge.qc:89
float AD_Run (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Run);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// return !(e.flags & FL_CLIENT) && (e.ad_classtype || e.ad_th_die || e.ad_th_pain) && e.vr_corpse != 2 &&
	t0 = !(float)((int)E (e)->flags & (int)G->FL_CLIENT_);
	if (QI (t0))
	{
		t1 = E (e)->ad_classtype;
		t1 = t1 || E (e)->ad_th_die.bits ();
		t1 = t1 || E (e)->ad_th_pain.bits ();
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->vr_corpse != 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// !e.vr_corpse_dying && !e.vr_shootnade && !e.vr_gib && e.th_die != VR_Gib_Die;
		t1 = !E (e)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (e)->vr_shootnade;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (e)->vr_gib;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->th_die != G->VR_Gib_Die;
	}
	return t0 && t1;
}

// vr_ad_bridge.qc:98
float VR_AD_DamageOurs (Ent targ, Ent inflictor, Ent attacker, float damage, float checkarmor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DamageOurs);
	float type, oldOurs, t0, t1;
	// if(AD_Run(targ))
	t0 = qc::AD_Run (targ) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!targ.takedamage || damage <= 0)
	t1 = damage <= 0.0f;
	if ((!E (targ)->takedamage) || t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float type = targ.armortype;
	type = E (targ)->armortype;
	// if(checkarmor == ad_NOARMOR)
	if (checkarmor == G->VR_ATT_DAGGER_)
	{
		// targ.armortype = 0;
		targ.set (&qfields::armortype, 0.0f);
	}
	// float oldOurs = vr_ad_ourdamage;
	oldOurs = G->vr_ad_ourdamage;
	// vr_ad_ourdamage = TRUE; // (AD's code applied its ammo resistance already: AD_Resist)
	G->vr_ad_ourdamage = G->TRUE_;
	// T_Damage(targ, inflictor, attacker, damage);
	qc::T_Damage (targ, inflictor, attacker, damage);
	// vr_ad_ourdamage = oldOurs;
	G->vr_ad_ourdamage = oldOurs;
	// if(checkarmor == ad_NOARMOR && targ.armortype == 0)
	if (checkarmor == G->VR_ATT_DAGGER_ && E (targ)->armortype == 0.0f)
	{
		// targ.armortype = type;
		targ.set (&qfields::armortype, type);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:128
void VR_AD_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Hit);
	// (sysdmg: the hooks are the one post-hit's, VR_PostHit (combat.cpp), Copper's too; AD keeps its knockdown's save)
	if (qc::VR_PostHit (targ, inflictor, attacker, take, G->vr_ad_melee, true) != 0.0f)
	{
		// VR_AD_KdSave(targ, inflictor);
		qc::VR_AD_KdSave (targ, inflictor);
	}
	// };
}

// vr_ad_bridge.qc:158
float VR_AD_SetCurrentAmmo (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_SetCurrentAmmo);
	// if(!(targ.flags & FL_CLIENT)) return FALSE;
	if (!QI ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_)))
	{
		return 0.0f;
	}
	// entity oldSelf = self;
	// self = targ;
	{
		const SelfScope selfScope (targ);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// W_SetCurrentAmmoFor(cVR_OffHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->cVR_OffHand);
		// self = oldSelf;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:170
float VR_AD_PelletDamage (Ent pellet)
{
	const FnFrame frame (fnum::VR_AD_PelletDamage);
	float ternary;
	// return pellet.vr_ad_pelletscale ? pellet.vr_ad_pelletscale : 1;
	if (E (pellet)->vr_ad_pelletscale != 0.0f)
	{
		ternary = E (pellet)->vr_ad_pelletscale;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_ad_bridge.qc:180
float AD_Damage (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Damage);
	float alive, before, oldMelee, take, t0, t1;
	// if(!targ.takedamage)
	if (!QI (E (targ)->takedamage))
	{
		// return FALSE;
		return 0.0f;
	}
	// if((attacker.flags & FL_CLIENT) && (targ.flags & FL_MONSTER))
	t0 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		// damage = damage * cvar_hget(cvarh_vr_damage_to_enemies) * VR_Stealth_SneakMult(targ, attacker);
		t0 = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_enemies);
		damage = t0 * qc::VR_Stealth_SneakMult (targ, attacker);
	}
	// VR_Motion_Hit(targ, attacker, damage, isVRMelee);
	qc::VR_Motion_Hit (targ, attacker, damage, isVRMelee);
	// float alive = targ.health > 0;
	alive = E (targ)->health > 0.0f;
	// float before = targ.health;
	before = E (targ)->health;
	// float oldMelee = vr_ad_melee;
	oldMelee = G->vr_ad_melee;
	// vr_ad_melee = isVRMelee;
	G->vr_ad_melee = isVRMelee;
	// ad_T_Damage(targ, inflictor, attacker, damage, ad_DAMARMOR);
	qc::ad_T_Damage (targ, inflictor, attacker, damage, G->TRUE_);
	// vr_ad_melee = oldMelee;
	G->vr_ad_melee = oldMelee;
	// if(isVRMelee && alive && (targ.flags & FL_MONSTER) && getVRMeleeBloodlust() == QVR_MELEEBLOODLUST_ENABLED) // (enemies only)
	t0 = isVRMelee && alive;
	if (QI (t0))
	{
		t1 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::getVRMeleeBloodlust ();
		t1 = F (OFS_RETURN) == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// float take = before - targ.health;
		take = before - E (targ)->health;
		// if(targ.health <= 0)
		if (E (targ)->health <= 0.0f)
		{
			// T_Heal(attacker, ceil(1 + take / 12) * cvar_hget(cvarh_vr_melee_bloodlust_mult) * 0.75, 1);
			t0 = qbi::ceil (1.0f + (take / 12.0f));
			t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_bloodlust_mult);
			qc::T_Heal (attacker, t0 * 0.75f, 1.0f);
			// return TRUE;
			return G->TRUE_;
		}
		// else if(take > 0)
		if (take > 0.0f)
		{
			// T_Heal(attacker, ceil(take / 12), 1);
			qc::T_Heal (attacker, qbi::ceil (take / 12.0f), 1.0f);
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// vr_ad_bridge.qc:217
void AD_WorldSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WorldSpawn);
	float t0;
	bool t1;
	// vr_ad_data = (VR_Pack_AD() && cvar_hget(cvarh_vr_ad_mounted) != 0);
	t0 = qc::VR_Pack_AD ();
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
	}
	G->vr_ad_data = t0 && t1;
	// precache_sound("vr/widowmaker_shot.wav"); // (the Widowmaker's shot: AD_FireWidowmaker; its stand-in model too)
	bi::precache_sound (qstr::vr_widowmaker_shot_wav);
	// precache_sound("vr/derived/plasma_fire.wav"); // (the Plasma Gun's shot without AD's data: AD_PlasmaFireSound)
	bi::precache_sound (qstr::vr_derived_plasma_fire_wav);
	// if(vr_ad_data)
	if (G->vr_ad_data != 0.0f)
	{
		// precache_sound("vr/torch_light.wav"); // (AD's burning lights our fire: vr_ad_player.qc)
		bi::precache_sound (qstr::vr_torch_light_wav);
		// AD_EvilStart(); // (AD's Evil skill: the choice for this level; AD's flag agreeing; vr_ad_player.qc)
		qc::AD_EvilStart ();
	}
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// if(vr_ad_data)
		if (G->vr_ad_data != 0.0f)
		{
			// AD_WorldDefaults(); // (outside AD maps: AD's defaults for its artifacts, pickups and debuffs; vr_ad_items.qc)
			qc::AD_WorldDefaults ();
		}
		// return;
		return;
	}
	// ad_worldspawn();
	qc::ad_worldspawn (self);
	// };
}

// vr_ad_bridge.qc:247
void AD_SendSkybox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SendSkybox);
	// if(ad_trig_skybox == "")
	if (QCPP_SEQ (G->ad_trig_skybox, qstr::empty))
	{
		// return;
		return;
	}
	// WriteByte(MSG_ALL, SVC_SKYBOX);
	qc::WriteByte (to::everyone (), G->IID_PLASMA_AMMO_);
	// WriteString(MSG_ALL, ad_trig_skybox);
	qc::WriteString (to::everyone (), G->ad_trig_skybox);
	// vr_ad_skysent = TRUE;
	G->vr_ad_skysent = G->TRUE_;
	// dprint(sprintf("VR: AD's sky %s sent\n", ad_trig_skybox));
	bi::dprint (bi::sprintf (qstr::vr_ad_s_sky_s_sent, G->ad_trig_skybox));
	// };
}

// vr_ad_bridge.qc:259
float VR_AD_Skybox (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Skybox);
	// AD_SendSkybox();
	qc::AD_SendSkybox ();
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:265
float VR_AD_SkyFog (Ent client, float density)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_SkyFog);
	float t0;
	// if(client.flags & FL_CLIENT)
	if ((float)((int)E (client)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// client.vr_ad_skyfog = 1 + max(0, min(1, density));
		t0 = 1.0f + qbi::max_ (0.0f, qbi::min_ (1.0f, density));
		client.set (&qfields::vr_ad_skyfog, t0);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:274
void AD_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Frame);
	float request;
	bool t0;
	// if(!vr_ad_data)
	if (!QI (G->vr_ad_data))
	{
		// return;
		return;
	}
	// if(!vr_ad_skysent && ad_trig_skybox != "" && time > 0.3 && VR_Player())
	t0 = (!G->vr_ad_skysent) && QCPP_SNE (G->ad_trig_skybox, qstr::empty);
	t0 = t0 && (G->time > 0.300000012f);
	if (t0)
	{
		bi::find (G->world, fld::classname, qstr::player);
	}
	if (t0 && F (OFS_RETURN))
	{
		// AD_SendSkybox(); // (a loaded game's: the clients have the map's own sky again)
		qc::AD_SendSkybox ();
	}
	// if(AD_Rules())
	t0 = qc::AD_Rules () != 0.0f;
	if (t0)
	{
		// ad_StartFrame();
		qc::ad_StartFrame ();
		// else
		// ad_skill = skill; // (AD's entities outside AD maps: vr_ad_items.qc)
	}
	else
	{
		G->ad_skill = G->skill;
		// ad_framecount = ad_framecount + 1;
		G->ad_framecount = G->ad_framecount + 1.0f;
		// AD_EvilFrame(); // (AD's Evil skill: AD's skill 4 for its code; a loaded game's choice; vr_ad_player.qc)
	}
	qc::AD_EvilFrame ();
	// float request = cvar_hget(cvarh_vr_ad_test);
	request = qbi::cvar_hget (G->cvarh_vr_ad_test);
	// if(request)
	if (request != 0.0f)
	{
		// cvar_set("vr_ad_test", "0");
		bi::cvar_set (qstr::vr_ad_test, qstr::n0);
#ifdef QVR_TESTS
		// AD_Test(request);
		qc::AD_Test (request);
#endif
	}
	// };
}

// vr_ad_bridge.qc:313
Ent AD_SelectSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SelectSpawnPoint);
	bool t0;
	// vr_ad_spot = world;
	G->vr_ad_spot = G->world;
	// if(!AD_Rules() || coop || deathmatch)
	t0 = !qc::AD_Rules ();
	if ((t0 || G->coop) || G->deathmatch)
	{
		// return world;
		return G->world;
	}
	// vr_ad_spot = ad_SelectSpawnPoint();
	G->vr_ad_spot = qc::ad_SelectSpawnPoint ();
	// return vr_ad_spot;
	return G->vr_ad_spot;
}

// Each player's bit in vr_ad_firstframe (its bit 0: the map's own first frame done), by his entity number, 1 to 16: set
// once he has had the sky and the fog as they are, cleared as he spawns (AD_PlayerSpawned). Not saved: after a load each
// is told again.
static int adToldBit (Ent player)
{
	return 1 << NUM_FOR_EDICT (PROG_TO_EDICT (player.ofs ()));
}

// vr_ad_bridge.qc:326
void AD_PlayerSpawned (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlayerSpawned);
	float t0;
	int ternary;
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	G->vr_ad_firstframe = (float)((int)G->vr_ad_firstframe & ~adToldBit (self)); // (the sky and the fog told again)
	// ad_client_ent = self;
	G->ad_client_ent = self;
	// self.ad_classtype = ad_CT_PLAYER;
	self.set (&qfields::ad_classtype, G->AID_PLASMA_);
	// self.ad_classgroup = ad_CG_PLAYERS;
	self.set (&qfields::ad_classgroup, G->MG3_BASE_HEALTH_);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.ad_gibhealth = -40;
	self.set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_bbmins = self.mins;
	self.set (&qfields::ad_bbmins, self->mins);
	// self.ad_bbmaxs = self.maxs;
	self.set (&qfields::ad_bbmaxs, self->maxs);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_intermission_running = ad_cinematic_running = 0;
	G->ad_cinematic_running = 0.0f;
	G->ad_intermission_running = 0.0f;
	// if(world.ad_ckeyhint == TRUE) self.ad_ckeyhint = TRUE;
	if (E (G->world)->ad_ckeyhint == G->TRUE_)
	{
		self.set (&qfields::ad_ckeyhint, G->TRUE_);
	}
	// ad_ResetPowerSystem(self, 0, TRUE); // (AD's own powerups; Quake VR's are ours)
	qc::ad_ResetPowerSystem (self, 0.0f, G->TRUE_);
	// ad_ResetDebuffSystem(self);
	qc::ad_ResetDebuffSystem (self);
	// self.ad_target2 = vr_ad_spot ? vr_ad_spot.target : "";
	if (G->vr_ad_spot)
	{
		ternary = E (G->vr_ad_spot)->target.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	self.set (&qfields::ad_target2, game::Str (ternary));
	// };
}

// vr_ad_bridge.qc:350
void AD_PlayerPreThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlayerPreThink);
	float ternary, t0;
	// if(!vr_ad_data || self.deadflag)
	if ((!G->vr_ad_data) || self->deadflag)
	{
		// return;
		return;
	}
	// if(VR_AD_LadderManual(self))
	t0 = qc::VR_AD_LadderManual (self) != 0.0f;
	if (QI (t0))
	{
		// self.ad_onladder = ad_LADDER_NONE;
		self.set (&qfields::ad_onladder, 0.0f);
		// if(self.vr_ad_laddergravity) self.gravity = self.vr_ad_laddergravity;
		if (self->vr_ad_laddergravity != 0.0f)
		{
			self.set (&qfields::gravity, self->vr_ad_laddergravity);
		}
		// self.vr_ad_laddergravity = 0;
		self.set (&qfields::vr_ad_laddergravity, 0.0f);
		// return;
		return;
	}
	// if(self.ad_onladder == ad_LADDER_JUMP)
	if (self->ad_onladder == G->TRUE_)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		self.set (&qfields::ad_onladder, 0.0f);
		// if(!self.vr_ad_laddergravity) self.vr_ad_laddergravity = self.gravity ? self.gravity : 1;
		if (!QI (self->vr_ad_laddergravity))
		{
			if (self->gravity != 0.0f)
			{
				ternary = self->gravity;
			}
			else
			{
				ternary = 1.0f;
			}
			self.set (&qfields::vr_ad_laddergravity, ternary);
		}
		// if(self.button2)
		if (self->button2 != 0.0f)
		{
			// self.velocity = '0 0 0';
			self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.velocity_z = self.ad_entladder.speed;
			QSETF (self, fld::velocity_z, 616287, E (self->ad_entladder)->speed);
			// self.gravity = 0.0000001;
			self.set (&qfields::gravity, 1.00000001e-07f);
			// if(self.ad_timeladder < time)
			if (!(self->ad_timeladder < G->time))
			{
				return;
			}
			// self.ad_timeladder = time + self.ad_entladder.waitmin;
			self.set (&qfields::ad_timeladder, G->time + E (self->ad_entladder)->waitmin);
			// ad_Client_LadderSounds(self);
			qc::ad_Client_LadderSounds (self);
			// else
			return;
		}
		// self.flags = self.flags | FL_JUMPRELEASED;
		self.set (&qfields::flags, (float)((int)self->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// self.velocity = 0.9 * self.velocity;
		self.set (&qfields::velocity, 0.899999976f * self->velocity);
		// self.velocity_z = 0;
		QSETF (self, fld::velocity_z, 616310, 0.0f);
		// self.gravity = 0.0000001;
		self.set (&qfields::gravity, 1.00000001e-07f);
		// };
		return;
	}
	// if(self.ad_onladder == ad_LADDER_VEL)
	if (self->ad_onladder == G->VR_ATT_DAGGER_)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		self.set (&qfields::ad_onladder, 0.0f);
	}
	// if(self.vr_ad_laddergravity)
	if (self->vr_ad_laddergravity != 0.0f)
	{
		// self.gravity = self.vr_ad_laddergravity;
		self.set (&qfields::gravity, self->vr_ad_laddergravity);
		// self.vr_ad_laddergravity = 0;
		self.set (&qfields::vr_ad_laddergravity, 0.0f);
	}
	// };
}

// The sky and the fog AD's triggers have set by now, to one player: he joined after they were sent.
static void adTellSkyAndFog (Ent player, bool fog)
{
	QCPP_VM ();
	if (G->vr_ad_skysent != 0.0f && QCPP_SNE (G->ad_trig_skybox, qstr::empty))
	{
		const to::Whom them = to::one (player);
		qc::WriteByte (them, 37.0f); // svc_skybox
		qc::WriteString (them, G->ad_trig_skybox);
	}
	// (Fog that only a trigger brought leaves ad_fog_active 0: the controller's player has had it then.)
	if (fog && G->ad_fog_control && (G->ad_fog_active != 0.0f || E (E (G->ad_fog_control)->owner)->MG_fog_valid != 0.0f))
	{
		qc::ad_change_fog (player);
	}
}

// vr_ad_bridge.qc:403
void AD_PlayerPostThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlayerPostThink);
	float ternary, t0;
	int fire;
	// if(!vr_ad_data)
	if (!QI (G->vr_ad_data))
	{
		// return;
		return;
	}
	// if(self.ad_mega_health <= 0)
	if (E (G->self)->ad_mega_health <= 0.0f)
	{
		// self.ad_mega_health = VR_MegaHealthCap(self);
		F (OFS_RETURN) = qc::VR_MegaHealthCap (G->self);
		game::self ().set (&qfields::ad_mega_health, F (OFS_RETURN));
	}
	// AD_ArtifactsTick(); // (any map: AD's artifacts' time, the HUD's readings; vr_ad_items.qc)
	qc::AD_ArtifactsTick (game::self ());
	// AD_SyncWeaponModels(self); // (any map: the upgraded weapons' models)
	qc::AD_SyncWeaponModels (G->self);
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// AD_DebuffsTick(); // (any map: AD's poison and bleeding; vr_ad_player.qc)
		qc::AD_DebuffsTick ();
		// return;
		return;
	}
	const bool mapsFirst = G->vr_ad_firstframe == 0.0f;
	// if(!vr_ad_firstframe)
	if (!QI (G->vr_ad_firstframe))
	{
		// vr_ad_firstframe = TRUE;
		G->vr_ad_firstframe = G->TRUE_;
		// ad_prethink = TRUE;
		G->ad_prethink = G->TRUE_;
		// ad_postthink = TRUE;
		G->ad_postthink = G->TRUE_;
		// ad_mapvar_cvar = TRUE;
		G->ad_mapvar_cvar = G->TRUE_;
		// ad_sync_configflag();
		qc::ad_sync_configflag ();
		// ad_liquid_alpha = world.ad_water_alpha ? world.ad_water_alpha : cvar_hget(cvarh_r_wateralpha);
		if (E (G->world)->ad_water_alpha != 0.0f)
		{
			ternary = E (G->world)->ad_water_alpha;
		}
		else
		{
			ternary = qbi::cvar_hget (G->cvarh_r_wateralpha);
		}
		G->ad_liquid_alpha = ternary;
		// if(ad_fog_active) ad_change_fog(self);
		if (G->ad_fog_active != 0.0f)
		{
			qc::ad_change_fog (G->self);
			// else ad_setup_fog_controller();
		}
		else
		{
			qc::ad_setup_fog_controller (game::self ());
			// if(self.deadflag || ad_cinematic_running > 0)
		}
	}
	if (const int told = adToldBit (G->self); ((int)G->vr_ad_firstframe & told) == 0)
	{
		G->vr_ad_firstframe = (float)((int)G->vr_ad_firstframe | told);
		adTellSkyAndFog (G->self, !mapsFirst); // (the map's first frame gave him the fog, just above)
	}
	t0 = E (G->self)->deadflag;
	if (t0 || (G->ad_cinematic_running > 0.0f))
	{
		// return;
		return;
	}
	// if(self.ad_target2 != "")
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		// string fire = self.ad_target2;
		fire = E (G->self)->ad_target2.id ();
		// self.ad_target2 = "";
		game::self ().set (&qfields::ad_target2, qstr::empty);
		// ad_trigger_strs(fire, self);
		qc::ad_trigger_strs (Str (fire), G->self);
	}
	// AD_DebuffsTick();
	qc::AD_DebuffsTick ();
	// };
}

// vr_ad_bridge.qc:449
float AD_PlayerLanded ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlayerLanded);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if((self.jump_flag < ad_map_fallspeedlow) && (self.flags & FL_ONGROUND) && (self.health > 0))
	t0 = E (G->self)->jump_flag < G->ad_map_fallspeedlow;
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (G->self)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if(self.watertype == CONTENT_WATER)
		if (E (G->self)->watertype == G->CONTENT_WATER_)
		{
			// sound(self, CHAN_BODY, "player/h2ojump.wav", 1, ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_h2ojump_wav, 1.0f, G->TRUE_);
			// if(ad_map_falldmgwater > 0)
			if (G->ad_map_falldmgwater > 0.0f)
			{
				// self.deathtype = "falling";
				game::self ().set (&qfields::deathtype, qstr::falling);
				// T_Damage(self, world, world, ad_map_falldmgwater);
				qc::T_Damage (G->self, G->world, G->world, G->ad_map_falldmgwater);
				// sound(self, CHAN_VOICE, "player/land.wav", 1, ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_land_wav, 1.0f, G->TRUE_);
			}
			// else if(self.jump_flag < ad_map_fallspeedhigh && ad_map_falldmg > 0)
		}
		else
		{
			t1 = G->ad_map_falldmg > 0.0f;
			if ((E (G->self)->jump_flag < G->ad_map_fallspeedhigh) && t1)
			{
				// self.deathtype = "falling";
				game::self ().set (&qfields::deathtype, qstr::falling);
				// T_Damage(self, world, world, ad_map_falldmg);
				qc::T_Damage (G->self, G->world, G->world, G->ad_map_falldmg);
				// sound(self, CHAN_VOICE, "player/land2.wav", 1, ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_land2_wav, 1.0f, G->TRUE_);
				// else
				// sound(self, CHAN_VOICE, "player/land.wav", 1, ATTN_NORM);
			}
			else
			{
				qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_land_wav, 1.0f, G->TRUE_);
				// if(self.watertype != CONTENT_WATER && time - self.stl_climb_time > 0.5)
			}
		}
		if (E (G->self)->watertype != G->CONTENT_WATER_ && (G->time - E (G->self)->stl_climb_time) > 0.5f)
		{
			// VR_Stealth_Noise(self.origin, min(500, -self.jump_flag * 0.6), self, STL_N_STEP);
			qc::VR_Stealth_Noise (E (G->self)->origin,
			                      qbi::min_ (500.0f, (0.0f - E (G->self)->jump_flag) * 0.600000024f),
			                      G->self,
			                      G->TRUE_);
		}
		// self.jump_flag = 0;
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:489
void AD_ItemAppear (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemAppear);
	// if(self.vr_ad_offmodel == "")
	if (QCPP_SEQ (self->vr_ad_offmodel, qstr::empty))
	{
		// return;
		return;
	}
	// setmodel(self, self.vr_ad_offmodel);
	bi::setmodel (self, self->vr_ad_offmodel);
	// setsize(self, self.vr_ad_offmins, self.vr_ad_offmaxs);
	bi::setsize (self, self->vr_ad_offmins, self->vr_ad_offmaxs);
	// self.vr_ad_offmodel = "";
	self.set (&qfields::vr_ad_offmodel, qstr::empty);
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = PlaceItem;
	self.set (&qfields::think, G->PlaceItem);
	// };
}

// vr_ad_bridge.qc:505
float AD_ItemStartOff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemStartOff);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if(!VR_SF_Has(self, VR_SF_STARTOFF) || self.targetname == "" || self.model == "")
	t0 = !qc::VR_SF_Has (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (self->targetname, qstr::empty));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (self->model, qstr::empty));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// self.vr_ad_offmodel = self.model;
	self.set (&qfields::vr_ad_offmodel, self->model);
	// self.vr_ad_offmins = self.mins;
	self.set (&qfields::vr_ad_offmins, self->mins);
	// self.vr_ad_offmaxs = self.maxs;
	self.set (&qfields::vr_ad_offmaxs, self->maxs);
	// setmodel(self, "");
	bi::setmodel (self, qstr::empty);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.use = AD_ItemAppear;
	self.set (&qfields::use, G->AD_ItemAppear);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:521
void AD_ItemRespawnUse (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemRespawnUse);
	// if(self.model != string_null)
	if (QI (QCPP_SNE (self->model, G->string_null)))
	{
		// return;
		return;
	}
	// self.use = SUB_Null;
	self.set (&qfields::use, G->SUB_Null);
	// VR_PickupObj_Regen();
	qc::VR_PickupObj_Regen (self);
	// };
}

// vr_ad_bridge.qc:533
void AD_ItemTaken (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemTaken);
	float ternary;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if(xItem.ad_touch2 == ad_BackpackTouch) return; // AD support: AD-owned bags keep their own respawn state
	if (E (xItem)->ad_touch2 == G->ad_BackpackTouch)
	{
		return;
	}
	// if(!VR_SF_Has(xItem, VR_SF_ITEM_RESPAWN) || xItem.model != string_null)
	t0 = QI (!qc::VR_SF_Has (xItem, G->AID_LAVA_NAILS_));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (xItem)->model, G->string_null));
	}
	if (QF (t0) || QF (t1))
	{
		// return;
		return;
	}
	// if(xItem.ad_respawn_count > 0)
	if (E (xItem)->ad_respawn_count > 0.0f)
	{
		// xItem.ad_respawn_count = xItem.ad_respawn_count - 1;
		xItem.set (&qfields::ad_respawn_count, E (xItem)->ad_respawn_count - 1.0f);
		// if(xItem.ad_respawn_count == 0) xItem.spawnflags = xItem.spawnflags - VR_SF_Bit(VR_RULES_AD, VR_SF_ITEM_RESPAWN);
		if (E (xItem)->ad_respawn_count == 0.0f)
		{
			t0 = QI (E (xItem)->spawnflags);
			t0 = QI (QF (t0) - qc::VR_SF_Bit (G->VR_ATT_DAGGER_, G->AID_LAVA_NAILS_));
			xItem.set (&qfields::spawnflags, QF (t0));
		}
		// if(xItem.ad_respawn_trig || xItem.ad_respawn_time < 0)
	}
	t0 = QI (E (xItem)->ad_respawn_trig);
	t1 = QI (QF (t0) != 0.0f);
	if (!t1)
	{
		t1 = QI (E (xItem)->ad_respawn_time < 0.0f);
	}
	if (QF (t0) || QF (t1))
	{
		// xItem.use = AD_ItemRespawnUse;
		xItem.set (&qfields::use, G->AD_ItemRespawnUse);
		// return;
		return;
	}
	// xItem.think2 = VR_PickupObj_Regen;
	xItem.set (&qfields::think2, G->VR_PickupObj_Regen);
	// xItem.nextthink2 = time + (xItem.ad_respawn_time > 0 ? max(1, xItem.ad_respawn_time) : 30);
	if (E (xItem)->ad_respawn_time > 0.0f)
	{
		t0 = QI (qbi::max_ (1.0f, E (xItem)->ad_respawn_time));
		ternary = QF (t0);
	}
	else
	{
		ternary = 30.0f;
	}
	xItem.set (&qfields::nextthink2, G->time + ternary);
	// };
}

// vr_ad_bridge.qc:558
float AD_MegaRot (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MegaRot);
	float t0;
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// ad_RotDeBuff(p, 0);
	qc::ad_RotDeBuff (p, 0.0f);
	// VR_ItemUtil_EntAddItem(p, IID_SUPERHEALTH);
	qc::VR_ItemUtil_EntAddItem (p, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:578
float AD_SetChangeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SetChangeParms);
	float t0;
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// parm57 = ad_mapvar[0]; parm58 = ad_mapvar[1]; parm59 = ad_mapvar[2];
	G->parm57 = G->ad_mapvar[0];
	G->parm58 = G->ad_mapvar[1];
	G->parm59 = G->ad_mapvar[2];
	// parm60 = ad_mapvar[3]; parm61 = ad_mapvar[4]; parm62 = ad_mapvar[5];
	G->parm60 = G->ad_mapvar[3];
	G->parm61 = G->ad_mapvar[4];
	G->parm62 = G->ad_mapvar[5];
	// parm63 = 0;
	G->parm63 = 0.0f;
	// if(self.health > 0 && !vr_ad_resetinv)
	if ((E (G->self)->health > 0.0f) && (!G->vr_ad_resetinv))
	{
		// parm63 = self.ad_moditems - (self.ad_moditems & ad_IT_MODRESET);
		G->parm63 = E (G->self)->ad_moditems - (float)((int)E (G->self)->ad_moditems & (int)G->ad_IT_MODRESET);
	}
	// if(vr_ad_resetinv)
	if (G->vr_ad_resetinv != 0.0f)
	{
		// vr_ad_resetinv = FALSE;
		G->vr_ad_resetinv = G->cVR_OffHand;
		// SetNewParms();
		qc::SetNewParms ();
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_ad_bridge.qc:611
float AD_ParmWid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ParmWid);
	// if(i == 0) return parm8;
	if (i == 0.0f)
	{
		return G->parm8;
	}
	// if(i == 1) return parm10;
	if (i == 1.0f)
	{
		return G->parm10;
	}
	// if(i == 2) return parm11;
	if (i == 2.0f)
	{
		return G->parm11;
	}
	// if(i == 3) return parm12;
	if (i == 3.0f)
	{
		return G->parm12;
	}
	// if(i == 4) return parm13;
	if (i == 4.0f)
	{
		return G->parm13;
	}
	// if(i == 5) return parm14;
	if (i == 5.0f)
	{
		return G->parm14;
	}
	// if(i == 6) return parm15;
	if (i == 6.0f)
	{
		return G->parm15;
	}
	// return parm16;
	return G->parm16;
}

// vr_ad_bridge.qc:624
void AD_ParmSet (float i, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ParmSet);
	float k, code, t0;
	// if(i == 0) { parm8 = xWid; parm23 = 0; parm31 = 0; parm41 = 0; }
	switch (qcpp_case (i))
	{
		case 0:
			G->parm8 = xWid;
			G->parm23 = 0.0f;
			G->parm31 = 0.0f;
			G->parm41 = 0.0f;
			// else if(i == 1) { parm10 = xWid; parm24 = 0; parm32 = 0; parm42 = 0; }
			break;
		case 1:
			G->parm10 = xWid;
			G->parm24 = 0.0f;
			G->parm32 = 0.0f;
			G->parm42 = 0.0f;
			// else if(i == 2) { parm11 = xWid; parm25 = 0; parm33 = 0; parm43 = 0; }
			break;
		case 2:
			G->parm11 = xWid;
			G->parm25 = 0.0f;
			G->parm33 = 0.0f;
			G->parm43 = 0.0f;
			// else if(i == 3) { parm12 = xWid; parm26 = 0; parm34 = 0; parm44 = 0; }
			break;
		case 3:
			G->parm12 = xWid;
			G->parm26 = 0.0f;
			G->parm34 = 0.0f;
			G->parm44 = 0.0f;
			// else if(i == 4) { parm13 = xWid; parm27 = 0; parm35 = 0; parm45 = 0; }
			break;
		case 4:
			G->parm13 = xWid;
			G->parm27 = 0.0f;
			G->parm35 = 0.0f;
			G->parm45 = 0.0f;
			// else if(i == 5) { parm14 = xWid; parm28 = 0; parm36 = 0; parm46 = 0; }
			break;
		case 5:
			G->parm14 = xWid;
			G->parm28 = 0.0f;
			G->parm36 = 0.0f;
			G->parm46 = 0.0f;
			// else if(i == 6) { parm15 = xWid; parm29 = 0; parm37 = 0; parm47 = 0; }
			break;
		case 6:
			G->parm15 = xWid;
			G->parm29 = 0.0f;
			G->parm37 = 0.0f;
			G->parm47 = 0.0f;
			// else { parm16 = xWid; parm30 = 0; parm38 = 0; parm48 = 0; }
			break;
		default:
			G->parm16 = xWid;
			G->parm30 = 0.0f;
			G->parm38 = 0.0f;
			G->parm48 = 0.0f;
			// float k = pow(8, i);
			break;
	}
	k = bi::pow (8.0f, i);
	// float code = floor(parm64 / k) - floor(parm64 / (k * 8)) * 8;
	F (OFS_RETURN) = qbi::floor (G->parm64 / k);
	F (OFS_PARM0) = G->parm64 / (k * 8.0f);
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (616709, 1, 33); // floor
	code = t0 - (F (OFS_RETURN) * 8.0f);
	// parm64 = parm64 - code * k;
	G->parm64 = G->parm64 - (code * k);
	// };
}

// vr_ad_bridge.qc:647
void AD_WorldWeaponKeysWith (float p0, float p1, float p2)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	qcpp_parm (qg, OFS_PARM2, p2);
	QCCpp_EnterFn (vm, 19402);
	constexpr int l_xNone = 77501;
	constexpr int l_return = 1;
	constexpr int l_i = 77502;
	constexpr int l_n = 77503;
	constexpr int l_wid = 77504;
	constexpr int l_bit = 77505;
	constexpr int l_xTake = 77500;
	constexpr int l_xGive = 77499;
	constexpr int l_carried = 77506;
	constexpr int l_slot = 77507;
	constexpr int l_order = 77508;
	constexpr int l_ternary = 77516;
	// if(xNone && !AD_Evil())
	F (86473) = F (l_xNone) != 0.0f;
	if (I (86473))
	{
		QCPP_CALL (616717, 0, qct::AD_Evil);
		F (86473) = !F (l_return);
	}
	F (86473) = F (l_xNone) && F (86473);
	if (I (86473))
	{
		// for(i = 0; i < 8; i++)
		F (l_i) = 0.0f;
		for (;;)
		{
			F (86473) = F (l_i) < 8.0f;
			if (!I (86473))
				break;
			// AD_ParmSet(i, WID_FIST);
			I (g::parm0) = I (l_i);
			F (g::parm1) = 0.0f;
			QCPP_CALL (616726, 2, qct::AD_ParmSet);
			// }
			F (l_i) = F (l_i) + 1.0f;
		}
		// IT_ROCKET_LAUNCHER | IT_LIGHTNING));
		F (86473) = (float)((int)F (g::parm1_43) & (int)F (47848));
		F (g::parm1_43) = F (g::parm1_43) - F (86473);
		// parm64 = 0;
		F (g::parm64) = 0.0f;
		// dprint("VR: AD's no_axestart: the level starts with no weapon\n");
		I (g::parm0) = PR_SetEngineString ("VR: AD's no_axestart: the level starts with no weapon\n");
		QCPP_BUILTIN (616733, 1, 22); // dprint
		// return;
		QCPP_RETURN (0, 616734);
		return;
	}
	// for(n = 0; n < 7; n++)
	F (l_n) = 0.0f;
	for (;;)
	{
		F (86473) = F (l_n) < 7.0f;
		if (!I (86473))
			break;
		// float wid = AD_KEY_WIDS[n];
		I (g::parm0) = I (l_n);
		QCPP_CALL (616739, 1, qct::ArrayGet_AD_KEY_WIDS);
		I (l_wid) = I (l_return);
		// float bit = AD_KEY_BITS[n];
		I (g::parm0) = I (l_n);
		QCPP_CALL (616742, 1, qct::ArrayGet_AD_KEY_BITS);
		I (l_bit) = I (l_return);
		// if(xTake & bit)
		F (86473) = (float)((int)F (l_xTake) & (int)F (l_bit));
		F (86473) = F (86473) != 0.0f;
		if (I (86473))
		{
			// for(i = 0; i < 8; i++)
			F (l_i) = 0.0f;
			for (;;)
			{
				F (86473) = F (l_i) < 8.0f;
				if (!I (86473))
					break;
				// if(AD_ParmWid(i) == wid)
				I (g::parm0) = I (l_i);
				QCPP_CALL (616751, 1, qct::AD_ParmWid);
				F (86473) = F (l_return) == F (l_wid);
				if (I (86473))
				{
					// AD_ParmSet(i, WID_FIST);
					I (g::parm0) = I (l_i);
					F (g::parm1) = 0.0f;
					QCPP_CALL (616756, 2, qct::AD_ParmSet);
				}
				// }
				F (l_i) = F (l_i) + 1.0f;
			}
			// parm1 = parm1 - (parm1 & bit);
			F (86473) = (float)((int)F (g::parm1_43) & (int)F (l_bit));
			F (g::parm1_43) = F (g::parm1_43) - F (86473);
			// dprint(sprintf("VR: AD's take_weapons: the %s taken\n", WeaponIdToWeaponName(wid)));
			I (g::parm0) = I (l_wid);
			QCPP_CALL (616762, 1, qct::WeaponIdToWeaponName);
			I (g::parm0) = PR_SetEngineString ("VR: AD's take_weapons: the %s taken\n");
			I (g::parm1) = I (l_return);
			QCPP_BUILTIN (616765, 2, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (616767, 1, 22); // dprint
		}
		// if(xGive & bit)
		F (86473) = (float)((int)F (l_xGive) & (int)F (l_bit));
		F (86473) = F (86473) != 0.0f;
		if (I (86473))
		{
			// float carried = FALSE;
			F (l_carried) = 0.0f;
			// for(i = 0; i < 8; i++)
			F (l_i) = 0.0f;
			for (;;)
			{
				F (86473) = F (l_i) < 8.0f;
				if (!I (86473))
					break;
				// carried = (carried || AD_ParmWid(i) == wid);
				F (86473) = F (l_carried) != 0.0f;
				if (!I (86473))
				{
					I (g::parm0) = I (l_i);
					QCPP_CALL (616778, 1, qct::AD_ParmWid);
					F (86473) = F (l_return) == F (l_wid);
				}
				F (l_carried) = F (l_carried) || F (86473);
				// }
				F (l_i) = F (l_i) + 1.0f;
			}
			// parm1 = parm1 | bit;
			F (g::parm1_43) = (float)((int)F (g::parm1_43) | (int)F (l_bit));
			// if(carried)
			F (86473) = F (l_carried) != 0.0f;
			if (I (86473))
			{
				// continue;
				// float slot = -1;
			}
			else
			{
				F (l_slot) = -1.0f;
				// order[0] = 4; order[1] = 5; order[2] = 6; order[3] = 7; order[4] = 2; order[5] = 3; order[6] = 0; order[7] = 1;
				F (l_order) = 4.0f;
				F (l_order + 1) = 5.0f;
				F (l_order + 2) = 6.0f;
				F (l_order + 3) = 7.0f;
				F (l_order + 4) = 2.0f;
				F (l_order + 5) = 3.0f;
				F (l_order + 6) = 0.0f;
				F (l_order + 7) = 1.0f;
				// for(i = 0; i < 8 && slot < 0; i++)
				F (l_i) = 0.0f;
				for (;;)
				{
					F (86473) = F (l_i) < 8.0f;
					F (86474) = F (l_slot) < 0.0f;
					F (86473) = F (86473) && F (86474);
					if (!I (86473))
						break;
					// if(AD_ParmWid(order[i]) == WID_FIST)
					I (g::parm0) = I (l_i);
					QCPP_CALL (616802, 1, qct::ArrayGet_order);
					I (g::parm0) = I (l_return);
					QCPP_CALL (616804, 1, qct::AD_ParmWid);
					F (86473) = F (l_return) == 0.0f;
					if (I (86473))
					{
						// slot = order[i];
						I (g::parm0) = I (l_i);
						QCPP_CALL (616808, 1, qct::ArrayGet_order);
						I (l_slot) = I (l_return);
					}
					// }
					F (l_i) = F (l_i) + 1.0f;
				}
				// if(slot >= 0)
				F (86473) = F (l_slot) >= 0.0f;
				if (I (86473))
				{
					// AD_ParmSet(slot, wid);
					I (g::parm0) = I (l_slot);
					I (g::parm1) = I (l_wid);
					QCPP_CALL (616816, 2, qct::AD_ParmSet);
				}
				// dprint(sprintf("VR: AD's give_weapons: the %s %s\n", WeaponIdToWeaponName(wid),
				I (g::parm0) = I (l_wid);
				QCPP_CALL (616818, 1, qct::WeaponIdToWeaponName);
				// slot >= 0 ? "put in a free holster or hand" : "owned (no holster or hand free)"));
				F (86473) = F (l_slot) >= 0.0f;
				I (86474) = I (g::return_);
				if (I (86473))
				{
					I (l_ternary) = PR_SetEngineString ("put in a free holster or hand");
				}
				else
				{
					I (l_ternary) = I (70368); // "owned (no holster or hand free)"
				}
				I (g::parm0) = PR_SetEngineString ("VR: AD's give_weapons: the %s %s\n");
				I (g::parm1) = I (86474);
				I (g::parm2) = I (l_ternary);
				QCPP_BUILTIN (616828, 3, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (616830, 1, 22); // dprint
				// }
			}
		}
		F (l_n) = F (l_n) + 1.0f;
	}
	// };
	QCPP_RETURN (0, 616833);
	return;
}

// vr_ad_bridge.qc:711
void AD_WorldWeaponKeys ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WorldWeaponKeys);
	// AD_WorldWeaponKeysWith(world.ad_give_weapons, world.ad_take_weapons, world.ad_no_axestart);
	qc::AD_WorldWeaponKeysWith (E (G->world)->ad_give_weapons, E (G->world)->ad_take_weapons, E (G->world)->ad_no_axestart);
	// };
}

// vr_ad_bridge.qc:719
void AD_DecodeLevelParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_DecodeLevelParms);
	float ternary, ternary_77500, ternary_77501, ternary_77502, value, ternary_77504, ternary_77505, ternary_77506,
	    ternary_77507, ternary_77508, ternary_77509, ternary_77510, t0, t1;
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// ad_mapvar_cvar = TRUE;
	G->ad_mapvar_cvar = G->TRUE_;
	// if((serverflags & ad_SVR_RUNE_ALL) && world.model == "maps/start.bsp")
	t0 = (float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp);
	}
	if (t0 && t1)
	{
		// SetNewParms(); // (AD: every rune found, back to the hub: a new episode)
		qc::SetNewParms ();
	}
	// ad_sync_serverflags();
	qc::ad_sync_serverflags ();
	// if(world.ad_reset_health > 0 && world.ad_reset_health <= ad_HEAL_PLAYMAX) parm2 = world.ad_reset_health;
	if (E (G->world)->ad_reset_health > 0.0f && E (G->world)->ad_reset_health <= G->VR_SHOVE_MINSPEED_)
	{
		G->parm2 = E (G->world)->ad_reset_health;
		// else if(world.max_health > 0 && parm2 < world.max_health) parm2 = world.max_health;
	}
	else
	{
		if (E (G->world)->max_health > 0.0f && G->parm2 < E (G->world)->max_health)
		{
			G->parm2 = E (G->world)->max_health;
		}
		// if(world.ammo_shells || (world.currentammo && parm4 > 0)) parm4 = world.currentammo ? world.ammo_shells : max(parm4, world.ammo_shells);
	}
	t0 = E (G->world)->ammo_shells;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm4 > 0.0f);
	}
	if (t0 || t1)
	{
		if (E (G->world)->currentammo != 0.0f)
		{
			ternary = E (G->world)->ammo_shells;
		}
		else
		{
			ternary = qbi::max_ (G->parm4, E (G->world)->ammo_shells);
		}
		G->parm4 = ternary;
	}
	// if(world.ammo_nails || (world.currentammo && parm5 > 0)) parm5 = world.currentammo ? world.ammo_nails : max(parm5, world.ammo_nails);
	t0 = E (G->world)->ammo_nails;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm5 > 0.0f);
	}
	if (t0 || t1)
	{
		if (E (G->world)->currentammo != 0.0f)
		{
			ternary_77500 = E (G->world)->ammo_nails;
		}
		else
		{
			ternary_77500 = qbi::max_ (G->parm5, E (G->world)->ammo_nails);
		}
		G->parm5 = ternary_77500;
	}
	// if(world.ammo_rockets || (world.currentammo && parm6 > 0)) parm6 = world.currentammo ? world.ammo_rockets : max(parm6, world.ammo_rockets);
	t0 = E (G->world)->ammo_rockets;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm6 > 0.0f);
	}
	if (t0 || t1)
	{
		if (E (G->world)->currentammo != 0.0f)
		{
			ternary_77501 = E (G->world)->ammo_rockets;
		}
		else
		{
			ternary_77501 = qbi::max_ (G->parm6, E (G->world)->ammo_rockets);
		}
		G->parm6 = ternary_77501;
	}
	// if(world.ammo_cells || (world.currentammo && parm7 > 0)) parm7 = world.currentammo ? world.ammo_cells : max(parm7, world.ammo_cells);
	t0 = E (G->world)->ammo_cells;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm7 > 0.0f);
	}
	if (t0 || t1)
	{
		if (E (G->world)->currentammo != 0.0f)
		{
			ternary_77502 = E (G->world)->ammo_cells;
		}
		else
		{
			ternary_77502 = qbi::max_ (G->parm7, E (G->world)->ammo_cells);
		}
		G->parm7 = ternary_77502;
	}
	// parm4 = clamp(parm4, 0, ad_AMMO_MAXSHELLS); parm5 = clamp(parm5, 0, ad_AMMO_MAXNAILS);
	G->parm4 = qc::clamp (G->parm4, 0.0f, G->MAX_CHARMER_DISTANCE_);
	G->parm5 = qc::clamp (G->parm5, 0.0f, G->MAX_CHARMER_DISTANCE_);
	// parm6 = clamp(parm6, 0, ad_AMMO_MAXROCKETS); parm7 = clamp(parm7, 0, ad_AMMO_MAXROCKETS);
	G->parm6 = qc::clamp (G->parm6, 0.0f, G->VR_SHOVE_MINSPEED_);
	G->parm7 = qc::clamp (G->parm7, 0.0f, G->VR_SHOVE_MINSPEED_);
	// if(world.armortype >= 1 && world.armortype <= 3)
	t0 = E (G->world)->armortype >= 1.0f;
	if (QI (t0))
	{
		t1 = E (G->world)->armortype <= 3.0f;
	}
	if (t0 && t1)
	{
		// parm1 = parm1 - (parm1 & (IT_ARMOR1 | IT_ARMOR2 | IT_ARMOR3));
		G->parm1 = G->parm1 - (float)((int)G->parm1 & (int)57344.0f);
		// float value = world.armortype == 1 ? ad_ARMOR_GRN_VALUE : world.armortype == 2 ? ad_ARMOR_YEL_VALUE : ad_ARMOR_RED_VALUE;
		if (E (G->world)->armortype == 1.0f)
		{
			ternary_77504 = G->VR_SHOVE_MINSPEED_;
		}
		else
		{
			if (E (G->world)->armortype == 2.0f)
			{
				ternary_77505 = G->MIN_CHARMER_DISTANCE_;
			}
			else
			{
				ternary_77505 = G->MAX_CHARMER_DISTANCE_;
			}
			ternary_77504 = ternary_77505;
		}
		value = ternary_77504;
		// parm1 = parm1 | (world.armortype == 1 ? IT_ARMOR1 : world.armortype == 2 ? IT_ARMOR2 : IT_ARMOR3);
		if (E (G->world)->armortype == 1.0f)
		{
			ternary_77506 = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
		}
		else
		{
			if (E (G->world)->armortype == 2.0f)
			{
				ternary_77507 = G->QVR_VRBITS0_HANDSTRACKED_;
			}
			else
			{
				ternary_77507 = G->FL_FORCEGRABBABLE_;
			}
			ternary_77506 = ternary_77507;
		}
		G->parm1 = (float)((int)G->parm1 | (int)ternary_77506);
		// parm9 = (world.armortype == 1 ? ad_ARMOR_GRN_TYPE : world.armortype == 2 ? ad_ARMOR_YEL_TYPE : ad_ARMOR_RED_TYPE) * 100;
		if (E (G->world)->armortype == 1.0f)
		{
			ternary_77508 = G->VR_BLADE_FROM_CLUB_;
		}
		else
		{
			if (E (G->world)->armortype == 2.0f)
			{
				ternary_77509 = G->VR_MELEE_POMMEL_SWORD_;
			}
			else
			{
				ternary_77509 = G->VR_MELEE_RELOAD_DOWN_;
			}
			ternary_77508 = ternary_77509;
		}
		G->parm9 = ternary_77508 * 100.0f;
		// parm3 = world.armorvalue > 0 ? min(world.armorvalue, value) : value;
		if (E (G->world)->armorvalue > 0.0f)
		{
			t0 = qbi::min_ (E (G->world)->armorvalue, value);
			ternary_77510 = t0;
		}
		else
		{
			ternary_77510 = value;
		}
		G->parm3 = ternary_77510;
	}
	// ad_mapvar[0] = parm57; ad_mapvar[1] = parm58; ad_mapvar[2] = parm59;
	G->ad_mapvar[0] = G->parm57;
	G->ad_mapvar[1] = G->parm58;
	G->ad_mapvar[2] = G->parm59;
	// ad_mapvar[3] = parm60; ad_mapvar[4] = parm61; ad_mapvar[5] = parm62;
	G->ad_mapvar[3] = G->parm60;
	G->ad_mapvar[4] = G->parm61;
	G->ad_mapvar[5] = G->parm62;
	// self.ad_moditems = parm63;
	game::self ().set (&qfields::ad_moditems, G->parm63);
	// AD_WorldWeaponKeys(); // (give_weapons, take_weapons, no_axestart: on our hands and holsters)
	qc::AD_WorldWeaponKeys ();
	// };
}

// vr_ad_bridge.qc:757
void AD_ChangelevelSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ChangelevelSpawn);
	float ternary, t0;
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(!self.map) self.map = mapname;
	if (QCPP_SNOT (self->map))
	{
		self.set (&qfields::map, G->mapname);
	}
	// if(mapname == "ad_tears") self.map = "start";
	if (QCPP_SEQ (G->mapname, qstr::ad_tears))
	{
		self.set (&qfields::map, qstr::start);
	}
	// self.ad_estate = VR_SF_Has(self, VR_SF_STARTOFF) ? ad_ESTATE_OFF : ad_ESTATE_ON;
	t0 = qc::VR_SF_Has (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI (t0))
	{
		ternary = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	self.set (&qfields::ad_estate, ternary);
	// if(self.targetname != "") self.use = AD_ChangelevelUse;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->AD_ChangelevelUse);
	}
	// };
}

// vr_ad_bridge.qc:770
void AD_ChangelevelUse (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ChangelevelUse);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// vr_ad_bridge.qc:777
float AD_ChangelevelTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ChangelevelTouch);
	float n, ternary, ternary_77501, ternary_77502, ternary_77503, t0;
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.ad_estate & ad_ESTATE_BLOCK)
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// ad_ResetPowerSystem(other, 0, TRUE);
	qc::ad_ResetPowerSystem (G->other, 0.0f, G->TRUE_);
	// ad_ResetDebuffSystem(other);
	qc::ad_ResetDebuffSystem (G->other);
	// if(self.ad_mapvar_update != '0 0 0') ad_mapvar_range(self.ad_mapvar_update);
	if (qvne (self->ad_mapvar_update, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::ad_mapvar_range (self->ad_mapvar_update);
	}
	// float n = (self.ad_startspawn2 >= 1 && self.ad_startspawn2 <= 7) ? self.ad_startspawn2 : 0;
	if (self->ad_startspawn2 >= 1.0f && self->ad_startspawn2 <= 7.0f)
	{
		ternary = self->ad_startspawn2;
	}
	else
	{
		ternary = 0.0f;
	}
	n = ternary;
	// ad_update_configflag(ad_SVR_SPAWN_BIT1, n & 1 ? TRUE : FALSE);
	if ((float)((int)n & (int)1.0f) != 0.0f)
	{
		ternary_77501 = G->TRUE_;
	}
	else
	{
		ternary_77501 = G->cVR_OffHand;
	}
	qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, ternary_77501);
	// ad_update_configflag(ad_SVR_SPAWN_BIT2, n & 2 ? TRUE : FALSE);
	if ((float)((int)n & (int)2.0f) != 0.0f)
	{
		ternary_77502 = G->TRUE_;
	}
	else
	{
		ternary_77502 = G->cVR_OffHand;
	}
	qc::ad_update_configflag (G->FL_MONSTER_, ternary_77502);
	// ad_update_configflag(ad_SVR_SPAWN_BIT3, n & 4 ? TRUE : FALSE);
	if ((float)((int)n & (int)4.0f) != 0.0f)
	{
		ternary_77503 = G->TRUE_;
	}
	else
	{
		ternary_77503 = G->cVR_OffHand;
	}
	qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_RELOADING_, ternary_77503);
	// vr_ad_resetinv = VR_SF_Has(self, VR_SF_EXIT_RESETINV);
	G->vr_ad_resetinv = qc::VR_SF_Has (self, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:804
void AD_SyncActivator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SyncActivator);
	float t0;
	// if(vr_ad_data && !(activator.flags & FL_CLIENT) && (ad_activator.flags & FL_CLIENT))
	t0 = G->vr_ad_data != 0.0f;
	if (QI (t0))
	{
		t0 = !(float)((int)E (G->activator)->flags & (int)G->FL_CLIENT_);
	}
	if ((G->vr_ad_data && t0) && (float)((int)E (G->ad_activator)->flags & (int)G->FL_CLIENT_))
	{
		// activator = ad_activator;
		G->activator = G->ad_activator;
	}
	// };
}

// vr_ad_bridge.qc:813
void AD_ShareActivator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShareActivator);
	float t0;
	// if(vr_ad_data && (activator.flags & FL_CLIENT))
	t0 = G->vr_ad_data != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (G->activator)->flags & (int)G->FL_CLIENT_);
	}
	if (G->vr_ad_data && t0)
	{
		// ad_activator = activator;
		G->ad_activator = G->activator;
	}
	// };
}

// vr_ad_bridge.qc:823
void AD_ForgetKindKeys (Ent e)
{
	const FnFrame frame (fnum::AD_ForgetKindKeys);
	// e.ad_bboxtype = 0;
	e.set (&qfields::ad_bboxtype, 0.0f);
	// e.ad_exactskin = 0;
	e.set (&qfields::ad_exactskin, 0.0f);
	// e.ad_randomskin = 0;
	e.set (&qfields::ad_randomskin, 0.0f);
	// };
}

// vr_ad_bridge.qc:831
void AD_ForgetDeathTarget (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ForgetDeathTarget);
	// e.ad_deathtarget = "";
	e.set (&qfields::ad_deathtarget, qstr::empty);
	// };
}

// vr_ad_bridge.qc:837
void AD_MonsterKilled (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MonsterKilled);
	// if(!AD_Rules() || !(targ.flags & FL_MONSTER) || AD_Run(targ))
	if ((!qc::AD_Rules () || !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_)) || qc::AD_Run (targ))
	{
		// return;
		return;
	}
	// if(targ.ad_deathtarget != "")
	if (QI (QCPP_SNE (E (targ)->ad_deathtarget, qstr::empty)))
	{
		// ad_trigger_strs(targ.ad_deathtarget, attacker);
		qc::ad_trigger_strs (E (targ)->ad_deathtarget, attacker);
	}
	// };
}

// vr_ad_bridge.qc:854
float AD_ProjectileRules ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ProjectileRules);
	float mode, t0;
	// float mode = cvar_hget(cvarh_vr_ad_projectiles);
	mode = qbi::cvar_hget (G->cvarh_vr_ad_projectiles);
	// if(mode == 1 || !cvar_hget(cvarh_vr_ad_mounted))
	if (mode == 1.0f || !qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		// return FALSE;
		return 0.0f;
	}
	// return mode == 2 || AD_Rules();
	t0 = mode == 2.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::AD_Rules ();
	}
	return t0 || F (OFS_RETURN);
}

// vr_ad_bridge.qc:864
float AD_Pellets (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Pellets);
	float t0, t1;
	// if(AD_Rules() && world.ad_no_sgprojectile > 0)
	t0 = qc::AD_Rules ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->world)->ad_no_sgprojectile > 0.0f;
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return AD_ProjectileRules();
	return qc::AD_ProjectileRules ();
}

// vr_ad_bridge.qc:875
float AD_MonsterSpeed (float idSpeed, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MonsterSpeed);
	float s, t0;
	// if(!AD_ProjectileRules())
	t0 = qc::AD_ProjectileRules ();
	if (!QI (t0))
	{
		// return idSpeed;
		return idSpeed;
	}
	// float s = skill;
	s = G->skill;
	// if(kind == AD_PROJ_HKNIGHT) return ad_SPEED_HKSPIKE + s * ad_SPEED_HKSKILL;
	if (kind == G->TRUE_)
	{
		return G->MAX_CHARMER_DISTANCE_ + (s * G->MG3_BASE_HEALTH_);
	}
	// if(kind == AD_PROJ_WIZARD) return ad_SPEED_WIZSPIKE + s * ad_SPEED_WIZSKILL;
	if (kind == G->VR_ATT_DAGGER_)
	{
		return G->VR_SHOVE_FRICTION_ + (s * G->MG3_BASE_HEALTH_);
	}
	// if(kind == AD_PROJ_OGRE) return ad_SPEED_MONGRENADE + s * ad_SPEED_MONGLSKILL;
	if (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return G->VR_SHOVE_FRICTION_ + (s * G->MG3_BASE_HEALTH_);
	}
	// if(kind == AD_PROJ_ZOMBIE) return ad_SPEED_ZOMBFLESH + s * ad_SPEED_ZOMBIESKILL;
	if (kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return G->ad_CT_REFLECTLIGHT + (s * G->IID_ROCKETS_);
	}
	// return idSpeed;
	return idSpeed;
}

// vr_ad_bridge.qc:892
void AD_FirePellets (Ent self, float xHand, float shotcount, glm::vec3 dir, glm::vec3 spread, glm::vec3 muzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_FirePellets);
	float t7 = F (77545); // (read before written on a path: the VM's slot)
	float ssg, wid, shotgun, speed, ternary_77523, scale, ternary_77525, pellets, serial, ternary_77531, ternary_77532,
	    ternary_77533, ternary_77534, t4, t5;
	glm::vec3 pattern, ternary, ternary_77519, d, v0;
	// float ssg = shotcount > 6; // (a super shotgun's pair of barrels; one barrel fires as the shotgun, as ours)
	ssg = shotcount > 6.0f;
	// float wid = VRGetWeapon(xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float shotgun = wid == WID_SHOTGUN || wid == WID_SUPER_SHOTGUN || wid == WID_GRUNTGUN;
	t4 = (wid == 4.0f) || (wid == 5.0f);
	t5 = wid == 15.0f;
	shotgun = t4 || t5;
	// if(wid == WID_GRUNTGUN && ((self.flags & FL_CLIENT) || cvar_hget(cvarh_vr_grunt_burst))) shotgun = FALSE;
	t4 = wid == 15.0f;
	if (QI (t4))
	{
		t5 = (float)((int)self->flags & (int)G->FL_CLIENT_);
		if (!(t5 != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_grunt_burst);
		}
		t5 = t5 || F (OFS_RETURN);
	}
	if (t4 && t5)
	{
		shotgun = G->cVR_OffHand;
	}
	// vector pattern = (shotgun ? AD_SharpSpread(ssg ? ad_SPREAD_SSG : ad_SPREAD_SG) : spread);
	if (shotgun != 0.0f)
	{
		if (ssg != 0.0f)
		{
			ternary = G->ad_SPREAD_SSG;
		}
		else
		{
			ternary = G->ad_SPREAD_SG;
		}
		v0 = qc::AD_SharpSpread (self, ternary);
		ternary_77519 = v0;
	}
	else
	{
		ternary_77519 = spread;
	}
	pattern = ternary_77519;
	// pattern = pattern * cvar_hget(cvarh_vr_ad_pellet_spread);
	pattern = pattern * qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
	// float speed = (ssg ? ad_SPEED_PLAYERSSG : ad_SPEED_PLAYERSG) * max(0.1, cvar_hget(cvarh_vr_ad_pellet_speed));
	if (ssg != 0.0f)
	{
		ternary_77523 = G->CHARMED_RADIUS_;
	}
	else
	{
		ternary_77523 = G->VR_LEAN_RANGE_;
	}
	speed = ternary_77523 * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_pellet_speed));
	// float scale = cvar_hget(cvarh_vr_ad_pellet_damage) * (vr_pellet_damage ? vr_pellet_damage : ad_DAMAGE_PSHELL) / ad_DAMAGE_PSHELL;
	t5 = qbi::cvar_hget (G->cvarh_vr_ad_pellet_damage);
	if (G->vr_pellet_damage != 0.0f)
	{
		ternary_77525 = G->vr_pellet_damage;
	}
	else
	{
		ternary_77525 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	scale = (t5 * ternary_77525) / G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// if(shotgun && VRGet2HAiming(self))
	if (shotgun != 0.0f)
	{
		t7 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
	}
	if (shotgun && t7)
	{
		// pattern = pattern * cvar_hget(cvarh_vr_2h_spread_reduction);
		pattern = pattern * qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction);
	}
	// if(shotgun)
	if (shotgun != 0.0f)
	{
		// pattern = pattern * (1 + vr_fire_spread_extra); // (an armed monster's dual-wielded gun: vr_armedgrunt.qc)
		pattern = pattern * (1.0f + G->vr_fire_spread_extra);
	}
	// float pellets = shotcount;
	pellets = shotcount;
	// vr_sgib_blastserial++;
	G->vr_sgib_blastserial = G->vr_sgib_blastserial + 1.0f;
	// float serial = vr_sgib_blastserial;
	serial = G->vr_sgib_blastserial;
	// makevectors(vectoangles(dir));
	bi::makevectors (bi::vectoangles (dir));
	// ad_Launch_Bullet(muzzle, dir, ad_CT_PROJ_TRACE, speed);
	qc::ad_Launch_Bullet (self, muzzle, dir, G->ad_CT_PROJ_TRACE, speed);
	// while(shotcount > 0)
	for (;;)
	{
		frame.loop ();
		if (!(shotcount > 0.0f))
			break;
		// vector d = dir + crandom() * pattern_x * v_right + crandom() * pattern_y * v_up;
		t7 = qc::crandom () * pattern.x;
		v0 = dir + (t7 * G->v_right);
		t7 = qc::crandom () * pattern.y;
		d = v0 + (t7 * G->v_up);
		// ad_Launch_Bullet(muzzle, d, ssg ? ad_CT_PROJ_SSG : ad_CT_PROJ_SG, speed + crandom() * 10);
		if (ssg != 0.0f)
		{
			ternary_77531 = G->ad_CT_PROJ_SSG;
		}
		else
		{
			ternary_77531 = G->ad_CT_PROJ_SG;
		}
		t7 = qc::crandom () * 10.0f;
		qc::ad_Launch_Bullet (self, muzzle, d, ternary_77531, speed + t7);
		// VR_DamageCredit_FromHand(ad_newmis, self, xHand);
		qc::VR_DamageCredit_FromHand (G->ad_newmis, self, xHand);
		// if(wid == WID_SUPER_SHOTGUN && AD_HandUpgraded(xHand, ad_IT_UPGRADE_SSG))
		t7 = wid == 5.0f;
		if (QI (t7))
		{
			F (OFS_RETURN) = qc::AD_HandUpgraded (self, xHand, G->VR_ATT_DAGGER_);
		}
		if (t7 && F (OFS_RETURN))
		{
			// ad_newmis.weapon = TRUE; // (AD's: the Widowmaker's pellets kill zombies; it asked the player's upgrade)
			G->ad_newmis.set (&qfields::weapon, G->TRUE_);
		}
		// ad_newmis.vr_ad_pelletscale = scale;
		G->ad_newmis.set (&qfields::vr_ad_pelletscale, scale);
		// ad_newmis.vr_ad_shotserial = serial;
		G->ad_newmis.set (&qfields::vr_ad_shotserial, serial);
		// ad_newmis.vr_ad_shotweapon = vr_decap_weapon ? vr_decap_weapon : (shotgun ? (ssg ? QVR_DECAP_SSG : QVR_DECAP_SHOTGUN) : 0);
		if (G->vr_decap_weapon != 0.0f)
		{
			ternary_77532 = G->vr_decap_weapon;
		}
		else
		{
			if (shotgun != 0.0f)
			{
				if (ssg != 0.0f)
				{
					ternary_77533 = G->AID_LAVA_NAILS_;
				}
				else
				{
					ternary_77533 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				}
				ternary_77534 = ternary_77533;
			}
			else
			{
				ternary_77534 = 0.0f;
			}
			ternary_77532 = ternary_77534;
		}
		G->ad_newmis.set (&qfields::vr_ad_shotweapon, ternary_77532);
		// ad_newmis.vr_ad_heavymult = vr_pellet_heavy_mult;
		G->ad_newmis.set (&qfields::vr_ad_heavymult, G->vr_pellet_heavy_mult);
		// ad_newmis.vr_ad_heavyhealth = vr_pellet_heavy_health;
		G->ad_newmis.set (&qfields::vr_ad_heavyhealth, G->vr_pellet_heavy_health);
		// ad_newmis.vr_ad_shotpellets = pellets;
		G->ad_newmis.set (&qfields::vr_ad_shotpellets, pellets);
		// ad_newmis.vr_ad_shotfrom = muzzle;
		G->ad_newmis.set (&qfields::vr_ad_shotfrom, muzzle);
		// ad_newmis.vr_ad_shothand = xHand;
		G->ad_newmis.set (&qfields::vr_ad_shothand, xHand);
		// shotcount = shotcount - 1;
		shotcount = shotcount - 1.0f;
	}
	// }
	// };
}

// vr_ad_bridge.qc:942
float AD_EnemyPellets (Ent self, float shotcount, glm::vec3 dir, glm::vec3 spread, glm::vec3 src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EnemyPellets);
	float speed, t0;
	glm::vec3 d, v0;
	// if(!AD_Pellets(self))
	t0 = qc::AD_Pellets (self);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float speed = ad_SPEED_MONSG + skill * ad_SPEED_MONSGMULT;
	speed = G->ad_DEF_GRAVITY + (G->skill * G->MIN_CHARMER_DISTANCE_);
	// makevectors(vectoangles(dir));
	bi::makevectors (bi::vectoangles (dir));
	// ad_Launch_Bullet(src, dir, ad_CT_PROJ_TRACE, speed);
	qc::ad_Launch_Bullet (self, src, dir, G->ad_CT_PROJ_TRACE, speed);
	// while(shotcount > 0)
	for (;;)
	{
		frame.loop ();
		if (!(shotcount > 0.0f))
			break;
		// vector d = dir + crandom() * spread_x * v_right + crandom() * spread_y * v_up;
		t0 = qc::crandom () * spread.x;
		v0 = dir + (t0 * G->v_right);
		t0 = qc::crandom () * spread.y;
		d = v0 + (t0 * G->v_up);
		// ad_Launch_Bullet(src, d, ad_CT_PROJ_SG, speed + crandom() * 10);
		t0 = qc::crandom () * 10.0f;
		qc::ad_Launch_Bullet (self, src, d, G->ad_CT_PROJ_SG, speed + t0);
		// shotcount = shotcount - 1;
		shotcount = shotcount - 1.0f;
	}
	// }
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:973
float AD_WeaponUpgraded (Ent, Ent xInst, float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WeaponUpgraded);
	float t0;
	// return xInst != world && (xInst.wi_adup & xBit) && VR_AD_FeatureScope(AD_UpgradeScope());
	t0 = xInst != G->world && (float)((int)E (xInst)->wi_adup & (int)xBit);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ());
	}
	return t0 && F (OFS_RETURN);
}

// vr_ad_bridge.qc:996
float AD_UpgradeRow (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeRow);
	float i;
	bool t0;
	// for(float i = 0; i < AD_UPGRADES_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// if(AD_UPGRADES[i].wid == xWid) return i;
		t0 = (qc::ArrayGet_AD_UPGRADES (i * 7.0f), F (OFS_RETURN)) == xWid;
		if (t0)
		{
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_ad_bridge.qc:1005
float AD_UpgradeWid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeWid);
	// float(float i) AD_UpgradeWid = { return AD_UPGRADES[i].wid; };
	return (qc::ArrayGet_AD_UPGRADES (i * 7.0f), F (OFS_RETURN));
}

// vr_ad_bridge.qc:1006
Str AD_UpgradeMapClass (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeMapClass);
	// string(float i) AD_UpgradeMapClass = { return AD_UPGRADES[i].mapclass; };
	return Str ((qc::ArrayGet_AD_UPGRADES ((i * 7.0f) + 6.0f), I (OFS_RETURN)));
}

// vr_ad_bridge.qc:1007
Str AD_UpgradeVRModel (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeVRModel);
	// string(float i) AD_UpgradeVRModel = { return AD_UPGRADES[i].vrmodel; };
	return Str ((qc::ArrayGet_AD_UPGRADES ((i * 7.0f) + 2.0f), I (OFS_RETURN)));
}

// vr_ad_bridge.qc:1011
float AD_UpgradeFor (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeFor);
	float i, ternary;
	// float i = AD_UpgradeRow(xWid);
	i = qc::AD_UpgradeRow (xWid);
	// return i < 0 ? 0 : AD_UPGRADES[i].upgrade;
	if (i < 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = (qc::ArrayGet_AD_UPGRADES ((i * 7.0f) + 1.0f), F (OFS_RETURN));
	return ternary;
}

// vr_ad_bridge.qc:1022
Str AD_VRModelName (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_VRModelName);
	float i;
	int ternary;
	// float i = AD_UpgradeRow(xWid);
	i = qc::AD_UpgradeRow (xWid);
	// return i < 0 ? "" : AD_UPGRADES[i].vrmodel;
	if (i < 0.0f)
	{
		ternary = qstr::empty.id ();
		return Str (ternary);
	}
	ternary = (qc::ArrayGet_AD_UPGRADES ((i * 7.0f) + 2.0f), I (OFS_RETURN));
	return Str (ternary);
}

// vr_ad_bridge.qc:1031
void AD_EnsureVRModel (Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EnsureVRModel);
	float bit, i, t0;
	int e;
	// float bit = 0;
	bit = 0.0f;
	// for(float i = 0; i < AD_UPGRADES_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// if(xModel == AD_UPGRADES[i].vrmodel) bit = pow(2, i);
		t0 = QCPP_SEQ (xModel, (qc::ArrayGet_AD_UPGRADES ((i * 7.0f) + 2.0f), I (OFS_RETURN)));
		if (QI (t0))
		{
			bit = bi::pow (2.0f, i);
		}
		// }
		i = i + 1.0f;
	}
	// if(!bit || (ad_vrmodels_made & bit))
	if ((!bit) || (float)((int)G->ad_vrmodels_made & (int)bit))
	{
		// return;
		return;
	}
	// ad_vrmodels_made = ad_vrmodels_made | bit;
	G->ad_vrmodels_made = (float)((int)G->ad_vrmodels_made | (int)bit);
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// setmodel(e, xModel);
	bi::setmodel (Ent (e), xModel);
	// remove(e);
	bi::remove (Ent (e));
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// AD_WeaponsOnDemand();
		qc::AD_WeaponsOnDemand ();
	}
	// };
}

// vr_ad_bridge.qc:1057
Str AD_WeaponModel (float xWid, float xFlags, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WeaponModel);
	float t5 = F (86532); // (read before written on a path: the VM's slot)
	float up, t0;
	int dw, ternary, m;
	// string dw = VRHasBit(VR_Pack_WeaponFlags(xWid, xFlags), QVR_WPNFLAG_USE_SECONDARY_AMMO) ? "" : DW_WeaponModel(xWid, xInst);
	t0 = qc::VR_Pack_WeaponFlags (xWid, xFlags);
	if (!((!(float)((int)t0 & (int)1.0f)) != 0.0f))
	{
		ternary = qstr::empty.id ();
	}
	else
	{
		ternary = qc::DW_WeaponModel (xWid, xInst).id ();
	}
	dw = ternary;
	// if(dw != "")
	if (QI (QCPP_SNE (dw, qstr::empty)))
	{
		// return dw;
		return Str (dw);
	}
	// float up = AD_UpgradeFor(xWid);
	up = qc::AD_UpgradeFor (xWid);
	// if(up && vr_ad_data && AD_WeaponUpgraded(world, xInst, up) &&
	t0 = (up && G->vr_ad_data) && qc::AD_WeaponUpgraded (G->world, xInst, up);
	if (QI (t0))
	{
		// !VRHasBit(VR_Pack_WeaponFlags(xWid, xFlags), QVR_WPNFLAG_USE_SECONDARY_AMMO))
		t5 = qc::VR_Pack_WeaponFlags (xWid, xFlags);
		t5 = !(!(!(float)((int)t5 & (int)1.0f)));
	}
	if (t0 && t5)
	{
		// string m = AD_VRModelName(xWid);
		m = qc::AD_VRModelName (xWid).id ();
		// AD_EnsureVRModel(m);
		qc::AD_EnsureVRModel (Str (m));
		// return m;
		return Str (m);
	}
	// return WeaponIdToModel(xWid, xFlags);
	return qc::WeaponIdToModel (xWid, xFlags);
}

// vr_ad_bridge.qc:1078
Str AD_SyncModel (float xWid, float xFlags, Ent xInst, Str xNow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SyncModel);
	float t1, t2;
	int dw, vr, want;
	bool t0;
	// string dw = DW_VRModelOf(xWid); // (Dwell support: its weapons' models too)
	dw = qc::DW_VRModelOf (xWid).id ();
	// if(!AD_UpgradeFor(xWid) && dw == "")
	t0 = !qc::AD_UpgradeFor (xWid);
	if (t0 && QCPP_SEQ (dw, qstr::empty))
	{
		// return xNow;
		return xNow;
	}
	// string vr = AD_VRModelName(xWid);
	vr = qc::AD_VRModelName (xWid).id ();
	// if(xNow == vr && vr != "")
	t1 = QCPP_SNE (vr, qstr::empty);
	if (QCPP_SEQ (xNow, vr) && t1)
	{
		// AD_EnsureVRModel(vr); // (a loaded game's)
		qc::AD_EnsureVRModel (Str (vr));
	}
	// string want = AD_WeaponModel(xWid, xFlags, xInst); // (a Dwell weapon's: its model precached again, a loaded game's)
	want = qc::AD_WeaponModel (xWid, xFlags, xInst).id ();
	// if(xNow == want || (xNow != vr && xNow != dw && xNow != WeaponIdToModel(xWid, xFlags)))
	t0 = QCPP_SEQ (xNow, want);
	if (!t0)
	{
		t2 = QCPP_SNE (xNow, dw);
		t1 = (QCPP_SNE (xNow, vr) && t2) && QCPP_SNE (xNow, qc::WeaponIdToModel (xWid, xFlags));
	}
	if (t0 || t1)
	{
		// return xNow;
		return xNow;
	}
	// return want;
	return Str (want);
}

// vr_ad_bridge.qc:1100
void AD_SyncWeaponModels (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SyncWeaponModels);
	// p.weaponmodel = AD_SyncModel(p.weapon, p.weaponflags, p.weaponinst, p.weaponmodel);
	p.set (&qfields::weaponmodel,
	       qc::AD_SyncModel (E (p)->weapon, E (p)->weaponflags, E (p)->weaponinst, E (p)->weaponmodel));
	// p.weaponmodel2 = AD_SyncModel(p.weapon2, p.weaponflags2, p.weaponinst2, p.weaponmodel2);
	p.set (&qfields::weaponmodel2,
	       qc::AD_SyncModel (E (p)->weapon2, E (p)->weaponflags2, E (p)->weaponinst2, E (p)->weaponmodel2));
	// p.holsterweaponmodel0 = AD_SyncModel(p.holsterweapon0, p.holsterweaponflags0, p.holsterweaponinst0, p.holsterweaponmodel0);
	p.set (&qfields::holsterweaponmodel0,
	       qc::AD_SyncModel (E (p)->holsterweapon0,
	                         E (p)->holsterweaponflags0,
	                         E (p)->holsterweaponinst0,
	                         E (p)->holsterweaponmodel0));
	// p.holsterweaponmodel1 = AD_SyncModel(p.holsterweapon1, p.holsterweaponflags1, p.holsterweaponinst1, p.holsterweaponmodel1);
	p.set (&qfields::holsterweaponmodel1,
	       qc::AD_SyncModel (E (p)->holsterweapon1,
	                         E (p)->holsterweaponflags1,
	                         E (p)->holsterweaponinst1,
	                         E (p)->holsterweaponmodel1));
	// p.holsterweaponmodel2 = AD_SyncModel(p.holsterweapon2, p.holsterweaponflags2, p.holsterweaponinst2, p.holsterweaponmodel2);
	p.set (&qfields::holsterweaponmodel2,
	       qc::AD_SyncModel (E (p)->holsterweapon2,
	                         E (p)->holsterweaponflags2,
	                         E (p)->holsterweaponinst2,
	                         E (p)->holsterweaponmodel2));
	// p.holsterweaponmodel3 = AD_SyncModel(p.holsterweapon3, p.holsterweaponflags3, p.holsterweaponinst3, p.holsterweaponmodel3);
	p.set (&qfields::holsterweaponmodel3,
	       qc::AD_SyncModel (E (p)->holsterweapon3,
	                         E (p)->holsterweaponflags3,
	                         E (p)->holsterweaponinst3,
	                         E (p)->holsterweaponmodel3));
	// p.holsterweaponmodel4 = AD_SyncModel(p.holsterweapon4, p.holsterweaponflags4, p.holsterweaponinst4, p.holsterweaponmodel4);
	p.set (&qfields::holsterweaponmodel4,
	       qc::AD_SyncModel (E (p)->holsterweapon4,
	                         E (p)->holsterweaponflags4,
	                         E (p)->holsterweaponinst4,
	                         E (p)->holsterweaponmodel4));
	// p.holsterweaponmodel5 = AD_SyncModel(p.holsterweapon5, p.holsterweaponflags5, p.holsterweaponinst5, p.holsterweaponmodel5);
	p.set (&qfields::holsterweaponmodel5,
	       qc::AD_SyncModel (E (p)->holsterweapon5,
	                         E (p)->holsterweaponflags5,
	                         E (p)->holsterweaponinst5,
	                         E (p)->holsterweaponmodel5));
	// };
}

// vr_ad_bridge.qc:1113
void AD_UpgradeGiven (Ent self, Ent xPickup, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeGiven);
	float over, t0, t8, t12;
	int inst;
	// entity inst = VRGetEntWeaponInst(p, xHand);
	inst = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	// if(!xPickup.vr_ad_upgrade || inst == world)
	if ((!E (xPickup)->vr_ad_upgrade) || (inst == G->world.ofs ()))
	{
		// return;
		return;
	}
	// inst.wi_adup = inst.wi_adup | xPickup.vr_ad_upgrade;
	t0 = (float)((int)E (inst)->wi_adup | (int)E (xPickup)->vr_ad_upgrade);
	Ent (inst).set (&qfields::wi_adup, t0);
	// inst.wi_dwvar = 0; // (an AD upgrade, no longer Dwell's weapon: one or the other)
	Ent (inst).set (&qfields::wi_dwvar, 0.0f);
	// WeaponInst_Disown(p, VRGetEntWeapon(p, xHand)); // (nor the variant he owned of its kind: the newest wins)
	qc::WeaponInst_Disown (p, (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand)));
	qc::WeaponInst_IdentChanged (p.ofs (), inst); // (weaponident: an explicit event, the upgrade onto the weapon in hand)
	qc::WeaponInst_Remember (p.ofs (),
	                         (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand)),
	                         inst);
	// if(VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && AD_Widowmaker(inst) && p.ishuman &&
	t8 = ((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f;
	if (QI (t8))
	{
		F (OFS_RETURN) = qc::AD_Widowmaker (self, Ent (inst));
	}
	t8 = (t8 && F (OFS_RETURN)) && E (p)->ishuman;
	if (QI (t8))
	{
		// VRIsWeaponReloadingEnabledForInst(p, WID_SUPER_SHOTGUN, inst))
		F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForInst (p, 5.0f, Ent (inst));
	}
	if (t8 && F (OFS_RETURN))
	{
		// VRSetEntWeaponClip(p, xHand, VR_ClipSizeOf(WID_SUPER_SHOTGUN, inst));
		qc::VRSetEntWeaponClip (p, xHand, qc::VR_ClipSizeOf (self, 5.0f, Ent (inst)));
	}
	// float over = VRGetEntWeaponClip(p, xHand) - VR_ClipSizeIn(p, xHand);
	t8 = qc::VRGetEntWeaponClip (p, xHand);
	over = t8 - qc::VR_ClipSizeIn (p, xHand);
	// if(VRGetEntWeapon(p, xHand) == WID_LIGHTNING && over > 0)
	t12 = ((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) == 11.0f;
	if (t12 && (over > 0.0f))
	{
		// VRSetEntWeaponClip(p, xHand, VRGetEntWeaponClip(p, xHand) - over);
		t12 = qc::VRGetEntWeaponClip (p, xHand) - over;
		qc::VRSetEntWeaponClip (p, xHand, t12);
		// VR_AmmoUtil_AddAmmoCountByAmmoId(p, AID_CELLS, over);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId (p, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, over);
	}
	// dprint(sprintf("VR: %s: the %s in hand %g (weapon %g) is upgraded\n", xPickup.netname, WeaponIdToWeaponName(VRGetEntWeapon(p, xHand)),
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (
	                     (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand)))
	                     .id ();
	// xHand, inst.wi_uid));
	bi::dprint (
	    bi::sprintf (qstr::vr_s_the_s_in_hand, E (xPickup)->netname.bits (), F (OFS_RETURN), xHand, E (inst)->wi_uid));
	// };
}

// vr_ad_bridge.qc:1143
float AD_UpgradeCode (Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeCode);
	float ternary, ternary_77501, ternary_77502, t0;
	// if(xInst == world) return 0;
	if (xInst == G->world)
	{
		return 0.0f;
	}
	// return ((xInst.wi_adup & ad_IT_UPGRADE_AXE) ? 1 : 0) + ((xInst.wi_adup & ad_IT_UPGRADE_SSG) ? 2 : 0) +
	if ((float)((int)E (xInst)->wi_adup & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	if ((float)((int)E (xInst)->wi_adup & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		ternary_77501 = 0.0f;
	}
	t0 = ternary + ternary_77501;
	// ((xInst.wi_adup & ad_IT_UPGRADE_LG) ? 4 : 0);
	if ((float)((int)E (xInst)->wi_adup & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		ternary_77502 = 4.0f;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	return t0 + ternary_77502;
}

// vr_ad_bridge.qc:1149
void AD_UpgradeDecode (Ent xInst, float xCode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeDecode);
	float ternary, ternary_77502, ternary_77503, t0;
	// if(xInst == world) return;
	if (xInst == G->world)
	{
		return;
	}
	// xInst.wi_adup = ((xCode & 1) ? ad_IT_UPGRADE_AXE : 0) | ((xCode & 2) ? ad_IT_UPGRADE_SSG : 0) | ((xCode & 4) ? ad_IT_UPGRADE_LG : 0);
	if ((float)((int)xCode & (int)1.0f) != 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = 0.0f;
	}
	if ((float)((int)xCode & (int)2.0f) != 0.0f)
	{
		ternary_77502 = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	t0 = (float)((int)ternary | (int)ternary_77502);
	if ((float)((int)xCode & (int)4.0f) != 0.0f)
	{
		ternary_77503 = G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	xInst.set (&qfields::wi_adup, (float)((int)t0 | (int)ternary_77503));
	// };
}

// vr_ad_bridge.qc:1156
Ent AD_CarriedInst (Ent p, float i)
{
	const FnFrame frame (fnum::AD_CarriedInst);
	// if(i == 0) return p.weaponinst;
	if (i == 0.0f)
	{
		return E (p)->weaponinst;
	}
	// if(i == 1) return p.weaponinst2;
	if (i == 1.0f)
	{
		return E (p)->weaponinst2;
	}
	// if(i == 2) return p.holsterweaponinst0;
	if (i == 2.0f)
	{
		return E (p)->holsterweaponinst0;
	}
	// if(i == 3) return p.holsterweaponinst1;
	if (i == 3.0f)
	{
		return E (p)->holsterweaponinst1;
	}
	// if(i == 4) return p.holsterweaponinst2;
	if (i == 4.0f)
	{
		return E (p)->holsterweaponinst2;
	}
	// if(i == 5) return p.holsterweaponinst3;
	if (i == 5.0f)
	{
		return E (p)->holsterweaponinst3;
	}
	// if(i == 6) return p.holsterweaponinst4;
	if (i == 6.0f)
	{
		return E (p)->holsterweaponinst4;
	}
	// return p.holsterweaponinst5;
	return E (p)->holsterweaponinst5;
}

// vr_ad_bridge.qc:1169
float AD_PackWeaponUpgrades (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PackWeaponUpgrades);
	float packed, k, i, t0;
	// float packed = 0, k = 1;
	packed = 0.0f;
	k = 1.0f;
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// packed = packed + AD_UpgradeCode(AD_CarriedInst(p, i)) * k;
		t0 = qc::AD_UpgradeCode (Ent (QI (qc::AD_CarriedInst (p, i).bits ()))) * k;
		packed = packed + t0;
		// k = k * 8;
		k = k * 8.0f;
		// }
		i = i + 1.0f;
	}
	// return packed;
	return packed;
}

// vr_ad_bridge.qc:1181
void AD_UnpackWeaponUpgrades (Ent p0, float p1)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	QCCpp_EnterFn (vm, 19434);
	constexpr int l_wids = 77501;
	constexpr int l_p = 77499;
	constexpr int l_i = 77509;
	constexpr int l_locked_8685 = 77512;
	constexpr int l_xPacked = 77500;
	constexpr int l_return = 1;
	constexpr int l_code = 77510;
	constexpr int l_inst = 77511;
	// wids[0] = p.weapon; wids[1] = p.weapon2; wids[2] = p.holsterweapon0; wids[3] = p.holsterweapon1;
	I (l_wids) = QCPP_LOAD (I (l_p), fld::weapon);
	I (l_wids + 1) = QCPP_LOAD (I (l_p), fld::weapon2);
	I (l_wids + 2) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
	I (l_wids + 3) = QCPP_LOAD (I (l_p), fld::holsterweapon1);
	// wids[4] = p.holsterweapon2; wids[5] = p.holsterweapon3; wids[6] = p.holsterweapon4; wids[7] = p.holsterweapon5;
	I (l_wids + 4) = QCPP_LOAD (I (l_p), fld::holsterweapon2);
	I (l_wids + 5) = QCPP_LOAD (I (l_p), fld::holsterweapon3);
	I (l_wids + 6) = QCPP_LOAD (I (l_p), fld::holsterweapon4);
	I (l_wids + 7) = QCPP_LOAD (I (l_p), fld::holsterweapon5);
	// for(float i = 0; i < 8; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8685) = F (l_i) < 8.0f;
		if (!I (l_locked_8685))
			break;
		// float code = xPacked - floor(xPacked / 8) * 8;
		F (g::parm0) = F (l_xPacked) / 8.0f;
		QCPP_BUILTIN (617881, 1, 33); // floor
		F (l_locked_8685) = F (l_return) * 8.0f;
		F (l_code) = F (l_xPacked) - F (l_locked_8685);
		// xPacked = floor(xPacked / 8);
		F (g::parm0) = F (l_xPacked) / 8.0f;
		QCPP_BUILTIN (617885, 1, 33); // floor
		I (l_xPacked) = I (l_return);
		// entity inst = AD_CarriedInst(p, i);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_i);
		QCPP_CALL (617889, 2, qct::AD_CarriedInst);
		I (l_inst) = I (l_return);
		// AD_UpgradeDecode(inst, code);
		I (g::parm0) = I (l_inst);
		I (g::parm1) = I (l_code);
		QCPP_CALL (617893, 2, qct::AD_UpgradeDecode);
		// if(inst != world)
		F (l_locked_8685) = I (l_inst) != I (g::world);
		if (I (l_locked_8685))
		{
			// inst.wi_adup = inst.wi_adup & AD_UpgradeFor(wids[i]);
			I (l_locked_8685) = QCPP_LOAD (I (l_inst), fld::wi_adup);
			I (g::parm0) = I (l_i);
			QCPP_CALL (617898, 1, qct::ArrayGet_wids_24997);
			I (g::parm0) = I (l_return);
			QCPP_CALL (617900, 1, qct::AD_UpgradeFor);
			F (l_locked_8685) = (float)((int)F (l_locked_8685) & (int)F (l_return));
			I (86550) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 617902);
			QCPP_STOREP (I (86550), I (l_locked_8685));
		}
		// }
		F (l_i) = F (l_i) + 1.0f;
	}
	// };
	QCPP_RETURN (0, 617906);
	return;
}

// vr_ad_bridge.qc:1201
void AD_UpgradesToWeapons (Ent p0)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	QCCpp_EnterFn (vm, 19435);
	constexpr int l_locked_8685 = 77511;
	constexpr int l_p = 77499;
	constexpr int l_mine = 77500;
	constexpr int l_wids = 77501;
	constexpr int l_i = 77509;
	constexpr int l_inst = 77510;
	constexpr int l_return = 1;
	// float mine = p.ad_moditems & (ad_IT_UPGRADE_AXE | ad_IT_UPGRADE_SSG | ad_IT_UPGRADE_LG);
	I (l_locked_8685) = QCPP_LOAD (I (l_p), fld::ad_moditems);
	F (l_mine) = (float)((int)F (l_locked_8685) & (int)F (70377));
	// if(!mine)
	if (!I (l_mine))
	{
		// return;
		QCPP_RETURN (0, 617910);
		return;
	}
	// wids[0] = p.weapon; wids[1] = p.weapon2; wids[2] = p.holsterweapon0; wids[3] = p.holsterweapon1;
	I (l_wids) = QCPP_LOAD (I (l_p), fld::weapon);
	I (l_wids + 1) = QCPP_LOAD (I (l_p), fld::weapon2);
	I (l_wids + 2) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
	I (l_wids + 3) = QCPP_LOAD (I (l_p), fld::holsterweapon1);
	// wids[4] = p.holsterweapon2; wids[5] = p.holsterweapon3; wids[6] = p.holsterweapon4; wids[7] = p.holsterweapon5;
	I (l_wids + 4) = QCPP_LOAD (I (l_p), fld::holsterweapon2);
	I (l_wids + 5) = QCPP_LOAD (I (l_p), fld::holsterweapon3);
	I (l_wids + 6) = QCPP_LOAD (I (l_p), fld::holsterweapon4);
	I (l_wids + 7) = QCPP_LOAD (I (l_p), fld::holsterweapon5);
	// for(float i = 0; i < 8; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8685) = F (l_i) < 8.0f;
		if (!I (l_locked_8685))
			break;
		// entity inst = AD_CarriedInst(p, i);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_i);
		QCPP_CALL (617924, 2, qct::AD_CarriedInst);
		I (l_inst) = I (l_return);
		// if(inst != world)
		F (l_locked_8685) = I (l_inst) != I (g::world);
		if (I (l_locked_8685))
		{
			// inst.wi_adup = inst.wi_adup | (mine & AD_UpgradeFor(wids[i]));
			I (l_locked_8685) = QCPP_LOAD (I (l_inst), fld::wi_adup);
			I (g::parm0) = I (l_i);
			QCPP_CALL (617930, 1, qct::ArrayGet_wids_24998);
			I (g::parm0) = I (l_return);
			QCPP_CALL (617932, 1, qct::AD_UpgradeFor);
			F (86550) = (float)((int)F (l_mine) & (int)F (l_return));
			F (l_locked_8685) = (float)((int)F (l_locked_8685) | (int)F (86550));
			I (86550) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 617935);
			QCPP_STOREP (I (86550), I (l_locked_8685));
		}
		// }
		F (l_i) = F (l_i) + 1.0f;
	}
	// p.ad_moditems = p.ad_moditems - mine;
	I (l_locked_8685) = QCPP_LOAD (I (l_p), fld::ad_moditems);
	F (l_locked_8685) = F (l_locked_8685) - F (l_mine);
	I (86550) = QCPP_ADDRESS (I (l_p), fld::ad_moditems, 617941);
	QCPP_STOREP (I (86550), I (l_locked_8685));
	// dprint(sprintf("VR: AD's upgrades %g (the player's, an older game's) put on his weapons of their kinds\n", mine));
	I (g::parm0) = PR_SetEngineString (
	    "VR: AD's upgrades %g (the player's, an older game's) put on his weapons of their kinds\n");
	I (g::parm1) = I (l_mine);
	QCPP_BUILTIN (617945, 2, 65); // sprintf
	I (g::parm0) = I (l_return);
	QCPP_BUILTIN (617947, 1, 22); // dprint
	// (weaponident: an explicit migration, the player's AD upgrades onto his carried records: the guard takes them as they are)
	qc::WeaponInst_OwnedSync (Ent (I (l_p)), 0.0f);
	// };
	QCPP_RETURN (0, 617948);
	return;
}

// vr_ad_bridge.qc:1224
float AD_HandUpgraded (Ent self, float xHand, float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HandUpgraded);
	// return AD_WeaponUpgraded(self, VRGetEntWeaponInst(self, xHand), xBit);
	I (OFS_RETURN) = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	return qc::AD_WeaponUpgraded (self, Ent (QI (F (OFS_RETURN))), xBit);
}

// vr_ad_bridge.qc:1230
float AD_ShadowAxeIn (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeIn);
	float t0;
	// return AD_HandUpgraded(xHand, ad_IT_UPGRADE_AXE) || AD_Evil();
	t0 = qc::AD_HandUpgraded (self, xHand, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::AD_Evil ();
	}
	return t0 || F (OFS_RETURN);
}

// vr_ad_bridge.qc:1237
float AD_AxeScale (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AxeScale);
	float ternary, t0;
	// return AD_ShadowAxeIn(xHand) ? max(0, cvar_hget(cvarh_vr_dmg_ad_shadowaxe)) / max(1, cvar_hget(cvarh_vr_dmg_axe)) : 1;
	t0 = qc::AD_ShadowAxeIn (game::self (), xHand) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_shadowaxe));
		ternary = t0 / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dmg_axe));
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_ad_bridge.qc:1246
void AD_AxeMark (float xHand, Ent xVictim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AxeMark);
	float ternary, t0;
	// xVictim.ad_axhitme = AD_ShadowAxeIn(xHand) ? 2 : 1;
	t0 = qc::AD_ShadowAxeIn (game::self (), xHand) != 0.0f;
	if (QI (t0))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	xVictim.set (&qfields::ad_axhitme, ternary);
	// };
}

// vr_ad_bridge.qc:1253
float VR_AD_ShadowAxeHit (Ent self)
{
	const FnFrame frame (fnum::VR_AD_ShadowAxeHit);
	// return self.ad_axhitme == 2;
	return self->ad_axhitme == 2.0f;
}

// vr_ad_bridge.qc:1260
float AD_CarriesUpgrade (Ent p, float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_CarriesUpgrade);
	float i;
	int inst;
	// if(p.ad_moditems & xBit)
	if ((float)((int)E (p)->ad_moditems & (int)xBit) != 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!(p.flags & FL_CLIENT))
	if (!QI ((float)((int)E (p)->flags & (int)G->FL_CLIENT_)))
	{
		// return FALSE;
		return 0.0f;
	}
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// entity inst = AD_CarriedInst(p, i);
		inst = qc::AD_CarriedInst (p, i).ofs ();
		// if(inst != world && (inst.wi_adup & xBit))
		if (inst != G->world.ofs () && (float)((int)E (inst)->wi_adup & (int)xBit))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// }
		i = i + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_ad_bridge.qc:1281
float VR_AD_HasUpgrade (Ent p, float xBit)
{
	const FnFrame frame (fnum::VR_AD_HasUpgrade);
	// return AD_CarriesUpgrade(p, xBit);
	return qc::AD_CarriesUpgrade (p, xBit);
}

// vr_ad_bridge.qc:1290
void AD_ShadowAxeChop (float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeChop);
	const Ent self = game::self ();
	float hit, i, t4, t5;
	int body, next;
	glm::vec3 lo, hi, v0, v1;
	// if(VRGetWeapon(xHand) != WID_AXE || !AD_ShadowAxeIn(xHand) || b.mh_n <= 0)
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	t4 = ((self->weapon * (xHand != G->cVR_OffHand)) + t5) != 2.0f;
	if (!QI (t4))
	{
		t5 = !qc::AD_ShadowAxeIn (self, xHand);
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		t5 = E (b)->mh_n <= 0.0f;
	}
	if (t4 || t5)
	{
		// return;
		return;
	}
	// entity body = find(world, ad_bodyonflr, ad_MON_ONFLR);
	body = bi::find (G->world, fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
	// while(body)
	for (;;)
	{
		frame.loop ();
		if (!body)
			break;
		// entity next = find(body, ad_bodyonflr, ad_MON_ONFLR);
		next = bi::find (Ent (body), fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
		// vector lo = body.origin + body.mins - '12 12 28';
		lo = (E (body)->origin + E (body)->mins) - glm::vec3 (12.0f, 12.0f, 28.0f);
		// vector hi = body.origin + body.maxs + '12 12 12';
		hi = (E (body)->origin + E (body)->maxs) + glm::vec3 (12.0f, 12.0f, 12.0f);
		// float hit = FALSE;
		hit = 0.0f;
		// for(float i = 0; i < b.mh_n && !hit; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!((i < E (b)->mh_n) && (!hit)))
				break;
			// hit = VR_SegmentBox(b.mh_pp[i], b.mh_cp[i], lo, hi) >= 0;
			t4 = i * 3.0f;
			v0.x = (qc::ArrayGet_mh_pp (t4), F (OFS_RETURN));
			v0.y = (qc::ArrayGet_mh_pp (t4 + 1.0f), F (OFS_RETURN));
			v0.z = (qc::ArrayGet_mh_pp (t4 + 2.0f), F (OFS_RETURN));
			t4 = i * 3.0f;
			v1.x = (qc::ArrayGet_mh_cp (t4), F (OFS_RETURN));
			v1.y = (qc::ArrayGet_mh_cp (t4 + 1.0f), F (OFS_RETURN));
			v1.z = (qc::ArrayGet_mh_cp (t4 + 2.0f), F (OFS_RETURN));
			hit = qc::VR_SegmentBox (QCPP_LOADV3 (b, QI (v0.x)), QCPP_LOADV3 (b, QI (v1.x)), lo, hi) >= 0.0f;
			// }
			i = i + 1.0f;
		}
		// if(hit)
		if (hit != 0.0f)
		{
			// dprint(sprintf("VR: the Shadow Axe chops %s's body\n", body.classname));
			bi::dprint (bi::sprintf (qstr::vr_the_shadow_axe_chops_s, E (body)->classname.bits ()));
			// body.origin = body.origin - '0 0 16'; // (AD's: closer to the floor)
			Ent (body).set (&qfields::origin, E (body)->origin - glm::vec3 (0.0f, 0.0f, 16.0f));
			// ad_monster_flrbody_gib(body, ad_DAMAGE_PLAYAXE2);
			qc::ad_monster_flrbody_gib (Ent (body), G->ad_RND_OFFSET);
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (self, xHand);
		}
		// body = next;
		body = next;
	}
	// }
	// };
}

// vr_ad_bridge.qc:1323
void AD_FireWidowmaker (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_FireWidowmaker);
	float t2, t3, t4;
	// sound(self, VRGetGunChannel(xHand), "vr/widowmaker_shot.wav", max(0, min(4, cvar_hget(cvarh_vr_ad_widowmaker_shot_volume))), ATTN_NORM);
	t3 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_shot_volume);
	F (OFS_RETURN) = qbi::min_ (4.0f, F (OFS_RETURN));
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	qc::sound (G->self, t3, qstr::vr_widowmaker_shot_wav, F (OFS_RETURN), G->TRUE_);
	// self.punchangle_x = -3;
	QSETF (G->self, fld::punchangle_x, 618138, -3.0f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_SHELLS, 1);
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->TRUE_, 1.0f);
	// vr_pellet_damage = max(0, cvar_hget(cvarh_vr_dmg_ad_widowmaker));
	G->vr_pellet_damage = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_widowmaker));
	// vr_decap_weapon = QVR_DECAP_SSG; // (head pops)
	G->vr_decap_weapon = G->AID_LAVA_NAILS_;
	// FireBullets(xHand, max(1, rint(cvar_hget(cvarh_vr_ad_widowmaker_shot_pellets))), VRGetWeaponFireRotFwd(xHand),
	F (OFS_RETURN) = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_shot_pellets));
	F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
	t2 = F (OFS_RETURN);
	// '0.045 0.03 0');
	qc::FireBullets (xHand, t2, qc::VRGetWeaponFireRotFwd (game::self (), xHand), glm::vec3 (0.0450000018f, 0.0299999993f, 0.0f));
	// vr_decap_weapon = 0;
	G->vr_decap_weapon = 0.0f;
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// VR_WeaponFired(xHand); // (its drawn kick and muzzle flash: vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	// VRGunHaptic(xHand, 0.4, 75, 0.9);
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 75.0f, 0.899999976f);
	// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, 1, 0.12, 0);
	bi::ejectcasings (xHand, G->cVR_OffHand, 1.0f, 0.119999997f, 0.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               1.0f);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t3 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t3))
	{
		// dprint(sprintf("widowmaker: hand %g fired from %s, %g in its tube\n", xHand, vtos(VRGetMuzzlePos(xHand)),
		// VRGetEntWeaponClip(self, xHand)));
		t4 = bi::vtos ((E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
		               (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand)))
		         .bits ();
		bi::dprint (bi::sprintf (qstr::widowmaker_hand_g_fired_from_s, xHand, t4, qc::VRGetEntWeaponClip (G->self, xHand)));
	}
	// };
}

// vr_ad_bridge.qc:1350
float AD_Widowmaker (Ent self, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Widowmaker);
	// if(xInst != world && xInst.wi_dwvar == DW_VAR_ROTARY) { return TRUE; }
	if (xInst != G->world && E (xInst)->wi_dwvar == G->TRUE_)
	{
		return G->TRUE_;
	}
	// return AD_WeaponUpgraded(self, xInst, ad_IT_UPGRADE_SSG);
	return qc::AD_WeaponUpgraded (self, xInst, G->VR_ATT_DAGGER_);
}

// vr_ad_bridge.qc:1366
float AD_WidowmakerSpin (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerSpin);
	float ternary;
	// return xHand == cVR_OffHand ? self.vr_ad_wspin1 : self.vr_ad_wspin0;
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_ad_wspin1;
		return ternary;
	}
	ternary = self->vr_ad_wspin0;
	return ternary;
}

// vr_ad_bridge.qc:1371
float AD_WidowmakerSpunUp (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerSpunUp);
	float t1 = F (86567); // (read before written on a path: the VM's slot)
	float t0;
	// return cvar_hget(cvarh_vr_ad_widowmaker_spin) <= 0 || AD_WidowmakerSpin(xHand) >= 1;
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_spin) <= 0.0f;
	if (!QI (t0))
	{
		t1 = qc::AD_WidowmakerSpin (self, xHand) >= 1.0f;
	}
	return t0 || t1;
}

// vr_ad_bridge.qc:1376
void AD_WidowmakerSpinFrame (Ent self, float xHand, float xTrigger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerSpinFrame);
	float last, ternary, spin, dt, t0;
	// float last = xHand == cVR_OffHand ? self.vr_ad_wspin_t1 : self.vr_ad_wspin_t0;
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_ad_wspin_t1;
	}
	else
	{
		ternary = self->vr_ad_wspin_t0;
	}
	last = ternary;
	// float spin = AD_WidowmakerSpin(xHand);
	spin = qc::AD_WidowmakerSpin (self, xHand);
	// float dt = min(0.1, max(0, time - last));
	dt = qbi::min_ (0.100000001f, qbi::max_ (0.0f, G->time - last));
	// if(AD_WidowmakerIn(self, xHand))
	t0 = qc::AD_WidowmakerIn (self, self, xHand) != 0.0f;
	if (QI (t0))
	{
		// if(xTrigger)
		if (xTrigger != 0.0f)
		{
			// spin = min(1, spin + dt / max(0.01, cvar_hget(cvarh_vr_ad_widowmaker_spinup)));
			t0 = dt / qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_spinup));
			spin = qbi::min_ (1.0f, spin + t0);
			// else
			// spin = max(0, spin - dt / max(0.05, cvar_hget(cvarh_vr_ad_widowmaker_spindown)));
		}
		else
		{
			t0 = dt / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_spindown));
			spin = qbi::max_ (0.0f, spin - t0);
			// else
			// spin = 0;
		}
	}
	else
	{
		spin = 0.0f;
		// if(xHand == cVR_OffHand)
	}
	if (xHand == G->cVR_OffHand)
	{
		// self.vr_ad_wspin1 = spin;
		self.set (&qfields::vr_ad_wspin1, spin);
		// self.vr_ad_wspin_t1 = time;
		self.set (&qfields::vr_ad_wspin_t1, G->time);
		// };
		return;
	}
	// self.vr_ad_wspin0 = spin;
	self.set (&qfields::vr_ad_wspin0, spin);
	// self.vr_ad_wspin_t0 = time;
	self.set (&qfields::vr_ad_wspin_t0, G->time);
	// };
}

// vr_ad_bridge.qc:1409
void AD_WidowmakerSpinHook (Ent self, float xHand, float xTrigger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerSpinHook);
	// if(!vr_ad_wspin_test)
	if (!QI (G->vr_ad_wspin_test))
	{
		// AD_WidowmakerSpinFrame(xHand, xTrigger);
		qc::AD_WidowmakerSpinFrame (self, xHand, xTrigger);
	}
	// };
}

// vr_ad_bridge.qc:1418
float AD_WidowmakerIn (Ent self, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerIn);
	float t4;
	// return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && AD_Widowmaker(VRGetEntWeaponInst(p, xHand));
	t4 = ((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) == 5.0f;
	if (QI (t4))
	{
		F (OFS_RETURN) = qc::AD_Widowmaker (self, Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ())));
	}
	return t4 && F (OFS_RETURN);
}

// vr_ad_bridge.qc:1424
float AD_PlasmaGunInst (Ent self, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaGunInst);
	// return AD_WeaponUpgraded(self, xInst, ad_IT_UPGRADE_LG);
	return qc::AD_WeaponUpgraded (self, xInst, G->QVR_VRBITS0_OFFHAND_RELOADING_);
}

// vr_ad_bridge.qc:1430
float AD_PlasmaGun (Ent self, float xHand, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaGun);
	float t0, t1;
	// return AD_HandUpgraded(xHand, ad_IT_UPGRADE_LG) && !(xFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO);
	t0 = qc::AD_HandUpgraded (self, xHand, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)xFlags & (int)G->TRUE_);
	}
	return t0 && t1;
}

// vr_ad_bridge.qc:1437
Str AD_PlasmaFireSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaFireSound);
	int ternary;
	bool t0;
	// return cvar_hget(cvarh_vr_ad_mounted) ? ad_SOUND_PLASMA_FIRE : "vr/derived/plasma_fire.wav";
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
	if (t0)
	{
		ternary = G->ad_SOUND_PLASMA_FIRE;
		return Str (ternary);
	}
	ternary = qstr::vr_derived_plasma_fire_wav.id ();
	return Str (ternary);
}

// vr_ad_bridge.qc:1444
void AD_FirePlasma (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_FirePlasma);
	float t0, t4, t5;
	glm::vec3 v3, v4, v6, v7;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (self, xHand) < 1.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(self.waterlevel > 1)
	if (self->waterlevel > 1.0f)
	{
		// sound(self, VRGetGunChannel(xHand), ad_SOUND_MISFIRE, 1, ATTN_NORM);
		qc::sound (self,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           Str (G->ad_SOUND_MISFIRE),
		           1.0f,
		           G->TRUE_);
		// return;
		return;
	}
	// sound(self, VRGetGunChannel(xHand), AD_PlasmaFireSound(), 1, ATTN_NORM);
	t5 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
	I (OFS_RETURN) = qc::AD_PlasmaFireSound ().id ();
	qc::sound (self, t5, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 618378, -2.0f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
	// if(ad_CheckZeroVector(world.ad_plasmagun_dmg)) // (Weapon Damage's, unless the map sets its own: AD's worldspawn key)
	t4 = qc::ad_CheckZeroVector (E (G->world)->ad_plasmagun_dmg) != 0.0f;
	if (QI (t4))
	{
		// ad_map_plasmagundmg_x = max(0, cvar_hget(cvarh_vr_dmg_ad_plasmagun));
		G->ad_map_plasmagundmg.x = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_plasmagun));
		// ad_map_plasmagundmg_y = 0;
		G->ad_map_plasmagundmg.y = 0.0f;
		// ad_map_plasmagundmg_z = max(0, cvar_hget(cvarh_vr_dmg_ad_plasmagun_splash));
		G->ad_map_plasmagundmg.z = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_plasmagun_splash));
	}
	// ad_launch_plasma(VRGetMuzzlePos(xHand), VRGetWeaponFireRotFwd(xHand), ad_CT_PLAYER, max(100, cvar_hget(cvarh_vr_ad_plasmagun_speed)));
	v4 = (self->muzzlepos * float (xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
	v3 = qc::VRGetWeaponFireRotFwd (self, xHand);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_plasmagun_speed);
	F (OFS_RETURN) = qbi::max_ (100.0f, F (OFS_RETURN));
	qc::ad_launch_plasma (self, v4, v3, G->AID_PLASMA_, F (OFS_RETURN));
	// VR_DamageCredit_FromHand(ad_newmis, self, xHand);
	qc::VR_DamageCredit_FromHand (G->ad_newmis, self, xHand);
	// ad_plasma_shots++;
	G->ad_plasma_shots = G->ad_plasma_shots + 1.0f;
	// particle2(VRGetMuzzlePos(xHand), VRGetWeaponFireRotFwd(xHand) * 40, QVR_PARTICLE_PRESET_CONTACTSPARKS, 5);
	v7 = (self->muzzlepos * float (xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
	v6 = qc::VRGetWeaponFireRotFwd (self, xHand) * 40.0f;
	bi::particle2 (v7, v6, G->QVR_PARTICLE_PRESET_CONTACTSPARKS_, 5.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 ((self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               1.0f);
	// VR_WeaponFired(xHand);
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.3, 60, 0.7);
	qc::VRGunHaptic (self, xHand, 0.300000012f, 60.0f, 0.699999988f);
	// };
}

// vr_ad_bridge.qc:1476
float VR_AD_WeaponTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_WeaponTouch);
	// if(other.flags & FL_CLIENT)
	if ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// dprint(sprintf("VR: AD's own %s pickup is not taken by a Quake VR player\n", self.classname));
		bi::dprint (bi::sprintf (qstr::vr_ad_s_own_s_pickup, self->classname.bits ()));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_ad_bridge.qc:1489
float AD_UpgradeGate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeGate);
	float t0;
	// if(!VR_AD_FeatureScope(AD_UpgradeScope()))
	t0 = qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ());
	if (!QI (t0))
	{
		// remove(self);
		bi::remove (self);
		// return FALSE;
		return 0.0f;
	}
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// AD_WeaponsOnDemand();
		qc::AD_WeaponsOnDemand ();
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_bridge.qc:1505
void AD_UpgradeItem (Ent self, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeItem);
	float wid, t0;
	// if(!AD_UpgradeGate())
	t0 = qc::AD_UpgradeGate (self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float wid = AD_UPGRADES[xRow].wid;
	wid = (qc::ArrayGet_AD_UPGRADES (xRow * 7.0f), F (OFS_RETURN));
	// self.classname = AD_UPGRADES[xRow].classname; // (weapon_touch reads the weapon from it)
	qc::ArrayGet_AD_UPGRADES ((xRow * 7.0f) + 4.0f);
	self.set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// impl_weapon_item(AD_UPGRADES[xRow].pickup, wid);
	qc::impl_weapon_item (self, Str (QI ((qc::ArrayGet_AD_UPGRADES ((xRow * 7.0f) + 3.0f), F (OFS_RETURN)))), wid);
	// self.vr_ad_upgrade = AD_UPGRADES[xRow].upgrade;
	qc::ArrayGet_AD_UPGRADES ((xRow * 7.0f) + 1.0f);
	self.set (&qfields::vr_ad_upgrade, F (OFS_RETURN));
	// self.netname = AD_UPGRADES[xRow].name;
	qc::ArrayGet_AD_UPGRADES ((xRow * 7.0f) + 5.0f);
	self.set (&qfields::netname, game::Str (I (OFS_RETURN)));
	// if(self.vr_pickup_spin && vr_ad_data) // (drawn as the weapon: vr_pickup_prop_models) the upgraded weapon's own model
	t0 = self->vr_pickup_spin;
	if (t0 && G->vr_ad_data)
	{
		// setmodel(self, AD_UPGRADES[xRow].vrmodel);
		qc::ArrayGet_AD_UPGRADES ((xRow * 7.0f) + 2.0f);
		bi::setmodel (self, Str (QI (F (OFS_RETURN))));
		// VR_WeaponPickup_Centre();
		qc::VR_WeaponPickup_Centre (self);
	}
	// };
}

/*QUAKED weapon_upgrade_axe (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' Shadow Axe, in its maps (vr_ad_bridge.qc): the axe, and every axe you hold hits as AD's (35 for 20).
*/
// vr_ad_bridge.qc:1527
void weapon_upgrade_axe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_upgrade_axe);
	// AD_UpgradeItem(AD_UpgradeRow(WID_AXE));
	qc::AD_UpgradeItem (self, qc::AD_UpgradeRow (2.0f));
	// if(!self.vr_pickup_spin)
	if (!QI (self->vr_pickup_spin))
	{
		// self.skin = 4; // (AD's Shadow Axe skin, of its pickup model)
		self.set (&qfields::skin, 4.0f);
	}
	// };
}

/*QUAKED weapon_hammer (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' name for its Shadow Axe (weapon_upgrade_axe), in its maps.
*/
// vr_ad_bridge.qc:1539
void weapon_hammer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_hammer);
	// weapon_upgrade_axe();
	qc::weapon_upgrade_axe (self);
	// };
}

/*QUAKED weapon_upgrade_ssg (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' Widowmaker, in its maps (vr_ad_bridge.qc): the super shotgun, and every one you hold fires AD's
21 pellets for 3 shells; reloaded at the hip.
*/
// vr_ad_bridge.qc:1548
void weapon_upgrade_ssg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_upgrade_ssg);
	// AD_UpgradeItem(AD_UpgradeRow(WID_SUPER_SHOTGUN));
	qc::AD_UpgradeItem (self, qc::AD_UpgradeRow (5.0f));
	// };
}

/*QUAKED weapon_upgrade_lg (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' Plasma Gun, in its maps (vr_ad_bridge.qc): the lightning gun, and every one you hold fires AD's
plasma bolts.
*/
// vr_ad_bridge.qc:1557
void weapon_upgrade_lg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_upgrade_lg);
	// AD_UpgradeItem(AD_UpgradeRow(WID_LIGHTNING));
	qc::AD_UpgradeItem (self, qc::AD_UpgradeRow (11.0f));
	// };
}

/*QUAKED weapon_plasmagun (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' name for its Plasma Gun (weapon_upgrade_lg), in its maps.
*/
// vr_ad_bridge.qc:1565
void weapon_plasmagun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_plasmagun);
	// weapon_upgrade_lg();
	qc::weapon_upgrade_lg (game::self ());
	// };
}

// vr_ad_bridge.qc:1572
void AD_UpgradeProp (Ent self, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeProp);
	float t0;
	// if(!AD_UpgradeGate())
	t0 = qc::AD_UpgradeGate (self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// self.classname = "func_weapon_grabbable";
	self.set (&qfields::classname, qstr::func_weapon_grabbable);
	// self.weapon = xWid;
	self.set (&qfields::weapon, xWid);
	// vr_grab_adup = AD_UpgradeFor(xWid);
	G->vr_grab_adup = qc::AD_UpgradeFor (xWid);
	// func_weapon_grabbable();
	qc::func_weapon_grabbable (self);
	// vr_grab_adup = 0;
	G->vr_grab_adup = 0.0f;
	// };
}

// vr_ad_bridge.qc:1585
void toolgun_upgrade_axe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_upgrade_axe);
	// void() toolgun_upgrade_axe = { AD_UpgradeProp(WID_AXE); };
	qc::AD_UpgradeProp (self, 2.0f);
}

// vr_ad_bridge.qc:1586
void toolgun_upgrade_ssg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_upgrade_ssg);
	// void() toolgun_upgrade_ssg = { AD_UpgradeProp(WID_SUPER_SHOTGUN); };
	qc::AD_UpgradeProp (self, 5.0f);
}

// vr_ad_bridge.qc:1587
void toolgun_upgrade_lg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_upgrade_lg);
	// void() toolgun_upgrade_lg = { AD_UpgradeProp(WID_LIGHTNING); };
	qc::AD_UpgradeProp (self, 11.0f);
}

/*QUAKED weapon_upgrade_ghook (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' grappling hook: Quake VR's is the player's own (Movement > Grappling Hook); nothing to pick up.
*/
// vr_ad_bridge.qc:1593
void weapon_upgrade_ghook (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_upgrade_ghook);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_ad_bridge.qc:1601
void VR_AD_PelletPrepare (Ent pellet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PelletPrepare);
	// pellet.vr_ad_impactdir = normalize(pellet.velocity);
	pellet.set (&qfields::vr_ad_impactdir, qbi::normalize (E (pellet)->velocity));
	// };
}

// vr_ad_bridge.qc:1606
void VR_AD_PelletLaunch (Ent pellet)
{
	const FnFrame frame (fnum::VR_AD_PelletLaunch);
	// pellet.vr_ad_launchfrom = pellet.origin;
	pellet.set (&qfields::vr_ad_launchfrom, E (pellet)->origin);
	// };
}

// AD's flying pellet `pellet`, touching `hit`, against the weapons held in armed ones' hands (agbrain, his words 2026-12-25: "my
// bullets go right through"): as id's hitscan ones are (VR_AGS_Shot: stopped with a spark, counted towards a disarm), over its
// whole way. Asked where it ends, not as it flies: at 116 units a frame it passes a weapon and its holder between two looks.
// Its tracer is stopped as well, uncounted. True: stopped.
bool VR_AD_PelletOnWeapon (Ent pellet, Ent hit)
{
	QCPP_VM ();
	const glm::vec3 at = E (pellet)->origin, dir = E (pellet)->vr_ad_impactdir;
	glm::vec3 from = E (pellet)->vr_ad_launchfrom;
	const float flown = qdot (at - from, dir);
	if (flown < 0.0f || qbi::vlen (at - (from + dir * flown)) > 4.0f)
	{
		from = at - dir * 64.0f; // (turned on its way: through a gate)
	}
	const Ent te = G->trace_ent;
	const glm::vec3 tp = G->trace_endpos, tn = G->trace_plane_normal;
	const float tf = G->trace_fraction;
	glm::vec3 to = at;
	if (E (hit)->vr_ag != 0.0f)
	{
		// (it touches the holder's box: the weapon may lie within it, before the body)
		constexpr float within = 48.0f;
		qc::VR_TouchTrace (pellet, at - dir * qbi::min_ (32.0f, qbi::max_ (flown, 0.0f)), at + dir * within);
		to = G->trace_ent == hit ? G->trace_endpos : at + dir * within;
	}
	bool stopped;
	if (E (pellet)->ad_classtype == G->ad_CT_PROJ_TRACE || E (pellet)->ad_classtype == G->ad_CT_PROJ_TRACEPART)
	{
		stopped = qc::VR_AGS_Blocks (G->world, from, to, hit, -1.0f) != 0.0f;
	}
	else
	{
		constexpr float basicShare = 4.0f / 5.0f; // (FireBulletsImpl's, for the shotgun)
		const bool basic = E (pellet)->vr_ad_shotweapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_; // (QVR_DECAP_SHOTGUN)
		const float damage = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ * qc::VR_AD_PelletDamage (pellet) *
		                     (basic ? basicShare : 1.0f);
		G->trace_ent = hit;
		G->trace_fraction = 0.5f; // (it ends on `hit`)
		stopped = qc::VR_AGS_Shot (E (pellet)->owner, from, to, dir, damage, G->cVR_OffHand) != 0.0f; // (QVR_AGS_PELLET)
	}
	G->trace_ent = te;
	G->trace_endpos = tp;
	G->trace_plane_normal = tn;
	G->trace_fraction = tf;
	return stopped;
}

// vr_ad_bridge.qc:1623
float VR_AD_Cuts (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Cuts);
	float limbs, ternary, ternary_77502;
	// float limbs = ragdolllimbs(e, 2);
	limbs = bi::ragdolllimbs (e, 2.0f);
	// return (e.vr_headless ? 4096 : 0) + (limbs > 0 ? (limbs & 2047) : 0);
	if (E (e)->vr_headless != 0.0f)
	{
		ternary = 4096.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	if (limbs > 0.0f)
	{
		ternary_77502 = (float)((int)limbs & (int)2047.0f);
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	return ternary + ternary_77502;
}

// vr_ad_bridge.qc:1630
float VR_AD_PopTopUp (Ent victim, float serial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PopTopUp);
	float scale, ternary, now, before, ternary_77505, q, ternary_77507, ternary_77508, t0;
	// float scale = max(0, cvar_hget(vr_decap_limb >= 0 ? cvarh_vr_limbs_chance_scale : cvarh_vr_decap_chance_scale));
	if (G->vr_decap_limb >= 0.0f)
	{
		ternary = G->cvarh_vr_limbs_chance_scale;
	}
	else
	{
		ternary = G->cvarh_vr_decap_chance_scale;
	}
	scale = qbi::max_ (0.0f, qbi::cvar_hget (ternary));
	// float now = min(1, vr_decap_chance * scale);
	now = qbi::min_ (1.0f, G->vr_decap_chance * scale);
	// float before = victim.vr_ad_popserial == serial ? victim.vr_ad_popchance : 0;
	if (E (victim)->vr_ad_popserial == serial)
	{
		ternary_77505 = E (victim)->vr_ad_popchance;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	before = ternary_77505;
	// float q = before >= 1 ? 0 : max(0, (now - before) / (1 - before));
	if (before >= 1.0f)
	{
		ternary_77507 = 0.0f;
	}
	else
	{
		ternary_77507 = qbi::max_ (0.0f, (now - before) / (1.0f - before));
	}
	q = ternary_77507;
	// vr_decap_chance = scale > 0 ? q / scale : 0;
	if (scale > 0.0f)
	{
		ternary_77508 = q / scale;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	G->vr_decap_chance = ternary_77508;
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// bprint(sprintf("adshots: pop blast %g chance %.3f before %.3f roll %.3f\n", serial, now, before, q));
		bi::bprint (bi::sprintf (qstr::adshots_pop_blast_g_chance_3f, serial, now, before, q));
	}
	// return now;
	return now;
}

// vr_ad_bridge.qc:1648
void VR_AD_PelletHit (Ent victim, Ent pellet, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PelletHit);
	float t1 = F (86605); // (read before written on a path: the VM's slot)
	float back, part, serial, weapon, pellets, blast, pop, popnow, ternary_77523, cuts, ternary_77525, justdied, ours,
	    rolled, same, ternary_77530, t0;
	int os;
	glm::vec3 dir, at, ternary, src, v0;
	// entity os = self;
	os = G->self.ofs ();
	// vector dir = pellet.vr_ad_impactdir;
	dir = E (pellet)->vr_ad_impactdir;
	// float back = min(32, vlen(pellet.origin - pellet.vr_ad_launchfrom));
	back = qbi::min_ (32.0f, qbi::vlen (E (pellet)->origin - E (pellet)->vr_ad_launchfrom));
	// VR_TouchTrace(pellet.origin - dir * back, pellet.origin + dir * 32);
	v0 = E (pellet)->origin - (dir * back);
	qc::VR_TouchTrace (game::self (), v0, E (pellet)->origin + (dir * 32.0f));
	// vector at = trace_ent == victim ? trace_endpos : pellet.origin;
	if (G->trace_ent == victim)
	{
		ternary = G->trace_endpos;
	}
	else
	{
		ternary = E (pellet)->origin;
	}
	at = ternary;
	// float part = PositionalDamage(victim, at, dir);
	part = qc::PositionalDamage (game::self (), victim, at, dir);
	// damage = damage * PositionalDamageFactor(part);
	damage = damage * qc::PositionalDamageFactor (part);
	// damage = VR_PelletHeavy(victim, damage, pellet.vr_ad_heavymult, pellet.vr_ad_heavyhealth);
	damage = qc::VR_PelletHeavy (victim, damage, E (pellet)->vr_ad_heavymult, E (pellet)->vr_ad_heavyhealth);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, pellet.vr_ad_shothand, at, dir);
	qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, E (pellet)->vr_ad_shothand, at, dir);
	// float serial = vr_sgib_blastserial;
	serial = G->vr_sgib_blastserial;
	// float weapon = vr_decap_weapon;
	weapon = G->vr_decap_weapon;
	// float pellets = vr_decap_pellets;
	pellets = G->vr_decap_pellets;
	// vector src = vr_decap_src;
	src = G->vr_decap_src;
	// if(pellet.vr_ad_shotserial)
	if (E (pellet)->vr_ad_shotserial != 0.0f)
	{
		// vr_sgib_blast = TRUE;
		G->vr_sgib_blast = G->TRUE_;
		// vr_sgib_blastserial = pellet.vr_ad_shotserial;
		G->vr_sgib_blastserial = E (pellet)->vr_ad_shotserial;
		// vr_decap_weapon = pellet.vr_ad_shotweapon;
		G->vr_decap_weapon = E (pellet)->vr_ad_shotweapon;
		// vr_decap_pellets = pellet.vr_ad_shotpellets;
		G->vr_decap_pellets = E (pellet)->vr_ad_shotpellets;
		// vr_decap_src = pellet.vr_ad_shotfrom;
		G->vr_decap_src = E (pellet)->vr_ad_shotfrom;
		// VR_Decap_Pellet(victim, damage, at, dir);
		qc::VR_Decap_Pellet (victim, damage, at, dir);
	}
	// self = pellet.owner;
	G->self = E (pellet)->owner;
	// float blast = pellet.vr_ad_shotserial;
	blast = E (pellet)->vr_ad_shotserial;
	// float pop = (blast && VR_Decap_BlastArm(victim));
	if (blast != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_BlastArm (game::self (), victim);
	}
	pop = blast && F (OFS_RETURN);
	// float popnow = pop ? VR_AD_PopTopUp(victim, blast) : 0;
	if (pop != 0.0f)
	{
		t0 = qc::VR_AD_PopTopUp (victim, blast);
		ternary_77523 = t0;
	}
	else
	{
		ternary_77523 = 0.0f;
	}
	popnow = ternary_77523;
	// float cuts = pop ? VR_AD_Cuts(victim) : 0;
	if (pop != 0.0f)
	{
		t0 = qc::VR_AD_Cuts (victim);
		ternary_77525 = t0;
	}
	else
	{
		ternary_77525 = 0.0f;
	}
	cuts = ternary_77525;
	// float justdied = ((victim.health <= 0) && (victim.vr_corpse != 2) && !victim.vr_corpse_dying &&
	t0 = E (victim)->health <= 0.0f;
	if (QI (t0))
	{
		t1 = E (victim)->vr_corpse != 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (victim)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (time - victim.vr_decap_died < VR_DECAP_DIED_LATE));
		t1 = (G->time - E (victim)->vr_decap_died) < G->VR_BLADE_FROM_CLUB_;
	}
	justdied = t0 && t1;
	// vr_sgib_blast = FALSE;
	G->vr_sgib_blast = G->cVR_OffHand;
	// self = os;
	G->self = Ent (os);
	// float ours = vr_ad_ourdamage;
	ours = G->vr_ad_ourdamage;
	// vr_ad_ourdamage = TRUE; // AD's touch already applied shell resistance; shared settings/hooks run once.
	G->vr_ad_ourdamage = G->TRUE_;
	// T_Damage(victim, pellet, pellet.owner, damage);
	qc::T_Damage (victim, pellet, E (pellet)->owner, damage);
	// vr_ad_ourdamage = ours;
	G->vr_ad_ourdamage = ours;
	// float rolled = (pop && (vr_decap_ent != victim));
	rolled = pop && (G->vr_decap_ent != victim);
	// if(pop && !rolled && justdied && (victim.vr_ad_popserial == blast))
	t0 = (pop && (!rolled)) && justdied;
	if (QI (t0))
	{
		t1 = E (victim)->vr_ad_popserial == blast;
	}
	if (t0 && t1)
	{
		// rolled = TRUE;
		rolled = G->TRUE_;
		// vr_decap_ent = world;
		G->vr_decap_ent = G->world;
		// if(VR_Decap_Roll(victim))
		t0 = qc::VR_Decap_Roll (victim) != 0.0f;
		if (QI (t0))
		{
			// if(vr_decap_limb >= 0) VR_Limb_Cut(victim, vr_decap_by, vr_decap_vel, vr_decap_how, vr_decap_limb, TRUE);
			if (G->vr_decap_limb >= 0.0f)
			{
				qc::VR_Limb_Cut (victim, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, G->TRUE_);
				// else VR_Decap_Cut(victim, vr_decap_by, vr_decap_vel, vr_decap_how);
			}
			else
			{
				qc::VR_Decap_Cut (victim, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how);
				// if(rolled)
			}
		}
	}
	if (rolled != 0.0f)
	{
		// float same = victim.vr_ad_popserial == blast;
		same = E (victim)->vr_ad_popserial == blast;
		// victim.vr_ad_popchance = max(popnow, same ? victim.vr_ad_popchance : 0);
		if (same != 0.0f)
		{
			ternary_77530 = E (victim)->vr_ad_popchance;
		}
		else
		{
			ternary_77530 = 0.0f;
		}
		victim.set (&qfields::vr_ad_popchance, qbi::max_ (popnow, ternary_77530));
		// victim.vr_ad_popped = ((same && victim.vr_ad_popped) || (VR_AD_Cuts(victim) != cuts));
		t0 = (same && E (victim)->vr_ad_popped) || qc::VR_AD_Cuts (victim) != cuts;
		victim.set (&qfields::vr_ad_popped, t0);
		// victim.vr_ad_popserial = blast;
		victim.set (&qfields::vr_ad_popserial, blast);
	}
	// if(pop) VR_Decap_After(victim);
	if (pop != 0.0f)
	{
		qc::VR_Decap_After (victim);
	}
	// if(blast && (victim.vr_ad_popserial == blast) && victim.vr_ad_popped && (victim.health < -1))
	t0 = blast != 0.0f;
	if (QI (t0))
	{
		t0 = E (victim)->vr_ad_popserial == blast;
	}
	t1 = E (victim)->vr_ad_popped;
	if (((blast && t0) && t1) && E (victim)->health < -1.0f)
	{
		// victim.health = -1;
		victim.set (&qfields::health, -1.0f);
	}
	// if(cvar_hget(cvarh_vr_debug_shots)) bprint(sprintf("adshots: pellet %s part %g damage %g pop %g at %v\n", victim.classname, part, damage, pop, at));
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		bi::bprint (
		    bi::sprintf (qstr::adshots_pellet_s_part_g_damage, E (victim)->classname.bits (), part, damage, pop, at));
	}
	// vr_sgib_blastserial = serial;
	G->vr_sgib_blastserial = serial;
	// vr_decap_weapon = weapon;
	G->vr_decap_weapon = weapon;
	// vr_decap_pellets = pellets;
	G->vr_decap_pellets = pellets;
	// vr_decap_src = src;
	G->vr_decap_src = src;
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// };
}

// vr_ad_bridge.qc:1721
void VR_AD_RocketBoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_RocketBoom);
	int oo;
	// VR_GrenShot_Spent(self);
	qc::VR_GrenShot_Spent (G->self);
	// entity oo = other;
	oo = G->other.ofs ();
	// other = world;
	G->other = G->world;
	// ad_Touch_Missile();
	qc::ad_Touch_Missile ();
	// other = oo;
	G->other = Ent (oo);
	// };
}

// vr_ad_bridge.qc:1729
void VR_AD_Ordnance (Ent missile)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Ordnance);
	glm::vec3 boxlo, boxhi;
	// if(missile.ad_classtype == ad_CT_PROJ_GLMON || missile.ad_classtype == ad_CT_PROJ_GL)
	if (E (missile)->ad_classtype == G->ad_CT_PROJ_GLMON || E (missile)->ad_classtype == G->VR_EF_HEALTH_)
	{
		// vector boxlo = missile.mins, boxhi = missile.maxs;
		boxlo = E (missile)->mins;
		boxhi = E (missile)->maxs;
		// setmodel(missile, "progs/grenade.mdl");
		bi::setmodel (missile, qstr::progs_grenade_mdl);
		// setsize(missile, boxlo, boxhi);
		bi::setsize (missile, boxlo, boxhi);
		// VR_Grenade_Make(missile, ad_Explode_Grenade, max(0, missile.nextthink - time),
		// (missile.owner.flags & FL_CLIENT) != 0);
		qc::VR_Grenade_Make (missile,
		                     G->ad_Explode_Grenade,
		                     qbi::max_ (0.0f, E (missile)->nextthink - G->time),
		                     float ((float)((int)E (E (missile)->owner)->flags & (int)G->FL_CLIENT_) != 0.0f));
		// };
		return;
	}
	// else if(missile.ad_classtype == ad_CT_PROJ_ARMY || missile.ad_classtype == ad_CT_PROJ_ROCKET)
	if (E (missile)->ad_classtype == G->ad_CT_PROJ_ARMY || E (missile)->ad_classtype == G->ad_CT_PROJ_ROCKET)
	{
		// missile.vr_ammo_boom = VR_AD_RocketBoom;
		missile.set (&qfields::vr_ammo_boom, G->VR_AD_RocketBoom);
		// VR_GrenShot_Make(missile);
		qc::VR_GrenShot_Make (missile);
	}
	// };
}

// vr_ad_bridge.qc:1751
float VR_AD_PelletSpeed (Ent shooter, float speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PelletSpeed);
	float ternary, t0;
	// Scale pellets and their tracers together, including speed variation, after either firing path.
	speed *= qc::projectile::pelletScale;
	// return speed * ((shooter.flags & FL_MONSTER) ? max(0.1, cvar_hget(cvarh_vr_ad_enemy_pellet_speed)) : 1);
	if ((float)((int)E (shooter)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		t0 = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_enemy_pellet_speed));
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	return speed * ternary;
}

// vr_ad_bridge.qc:1758
Str AD_AmmoModel (float ammo, float big, Str fallback)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AmmoModel);
	float t0;
	int chosen, ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507;
	// if(!VR_AD_FeatureScope(cvar_hget(cvarh_vr_ad_ammo_models))) return fallback;
	t0 = qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_ammo_models));
	if (!QI (t0))
	{
		return fallback;
	}
	// string chosen = fallback;
	chosen = fallback.id ();
	// if(ammo == AID_SHELLS) chosen = big ? "progs/ammo_shells1.mdl" : "progs/ammo_shells0.mdl";
	if (ammo == G->TRUE_)
	{
		if (big != 0.0f)
		{
			ternary = qstr::progs_ammo_shells1_mdl.id ();
		}
		else
		{
			ternary = qstr::progs_ammo_shells0_mdl.id ();
		}
		chosen = ternary;
		// else if(ammo == AID_NAILS) chosen = big ? "progs/ammo_nails1.mdl" : "progs/ammo_nails0.mdl";
	}
	else if (ammo == G->VR_ATT_DAGGER_)
	{
		if (big != 0.0f)
		{
			ternary_77504 = qstr::progs_ammo_nails1_mdl.id ();
		}
		else
		{
			ternary_77504 = qstr::progs_ammo_nails0_mdl.id ();
		}
		chosen = ternary_77504;
		// else if(ammo == AID_ROCKETS) chosen = big ? "progs/ammo_rockets1.mdl" : "progs/ammo_rockets0.mdl";
	}
	else if (ammo == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		if (big != 0.0f)
		{
			ternary_77505 = qstr::progs_ammo_rockets1_mdl.id ();
		}
		else
		{
			ternary_77505 = qstr::progs_ammo_rockets0_mdl.id ();
		}
		chosen = ternary_77505;
		// else if(ammo == AID_CELLS) chosen = big ? "progs/ammo_cells1.mdl" : "progs/ammo_cells0.mdl";
	}
	else if (ammo == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		if (big != 0.0f)
		{
			ternary_77506 = qstr::progs_ammo_cells1_mdl.id ();
		}
		else
		{
			ternary_77506 = qstr::progs_ammo_cells0_mdl.id ();
		}
		chosen = ternary_77506;
	}
	// return fileexists(chosen) ? chosen : fallback;
	t0 = bi::fileexists (Str (chosen)) != 0.0f;
	if (QI (t0))
	{
		ternary_77507 = chosen;
		return Str (ternary_77507);
	}
	ternary_77507 = fallback.id ();
	return Str (ternary_77507);
}

// vr_ad_bridge.qc:1772
void AD_AmmoBoxFit (Ent self, glm::vec3 xSize)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AmmoBoxFit);
	float t1 = F (86605); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 lo, hi;
	// if(self.model == "" || substring(self.model, 0, 11) != "progs/ammo_")
	t0 = QI (QCPP_SEQ (self->model, qstr::empty));
	if (!t0)
	{
		t1 = QCPP_SNE (bi::substring (self->model, 0.0f, 11.0f).id (), qstr::progs_ammo);
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// vector lo = modelbounds(self, FALSE); // (vector builtin results kept apart)
	lo = bi::modelbounds (self, G->cVR_OffHand);
	// vector hi = modelbounds(self, TRUE);
	hi = bi::modelbounds (self, G->TRUE_);
	// setsize(self, lo, hi);
	bi::setsize (self, lo, hi);
	// if(!AD_Rules())
	t0 = QI (qc::AD_Rules ());
	if (!t0)
	{
		// setorigin(self, self.origin + xSize * 0.5);
		bi::setorigin (self, self->origin + (xSize * 0.5f));
	}
	// if(self.ad_frame_box == -1) self.frame = rint(1 + random() * 6);
	if (self->ad_frame_box == -1.0f)
	{
		t0 = QI (qbi::random () * 6.0f);
		self.set (&qfields::frame, qbi::rint (1.0f + QF (t0)));
		// };
		return;
	}
	// else if(self.ad_frame_box > 7) self.frame = 1;
	if (self->ad_frame_box > 7.0f)
	{
		self.set (&qfields::frame, 1.0f);
		// };
		return;
	}
	// else self.frame = max(0, self.ad_frame_box);
	self.set (&qfields::frame, qbi::max_ (0.0f, self->ad_frame_box));
	// };
}

// vr_ad_bridge.qc:1792
void VR_AD_ShaftBlocked (Ent xBlocker)
{
	const FnFrame frame (fnum::VR_AD_ShaftBlocked);
	// VR_Shaft_Blocked(xBlocker);
	qc::VR_Shaft_Blocked (xBlocker);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_AD_KEY_WIDS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_AD_KEY_WIDS (F (OFS_PARM0));
}
void ArrayGet_AD_KEY_BITS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_AD_KEY_BITS (F (OFS_PARM0));
}
void ArrayGet_order ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_order (F (OFS_PARM0));
}
void ArrayGet_AD_UPGRADES ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_AD_UPGRADES (F (OFS_PARM0));
}
void ArrayGet_wids_24997 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_wids_24997 (F (OFS_PARM0));
}
void ArrayGet_wids_24998 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_wids_24998 (F (OFS_PARM0));
}
void VR_AD_Extensions ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_Extensions ();
}
void VR_AD_WaterAlpha ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_WaterAlpha (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AD_Fog ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_Fog (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_AD_RemoveAttachments ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_RemoveAttachments (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_BreakKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_BreakKind (Ent (I (OFS_PARM0)));
}
void AD_Run ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Run (Ent (I (OFS_PARM0)));
}
void VR_AD_DamageOurs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_DamageOurs (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_AD_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AD_SetCurrentAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_SetCurrentAmmo (Ent (I (OFS_PARM0)));
}
void VR_AD_PelletDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_PelletDamage (Ent (I (OFS_PARM0)));
}
void AD_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void AD_WorldSpawn ()
{
	float* const qg = qcvm->globals;
	qc::AD_WorldSpawn (game::self ());
	QCPP_DONEG ();
}
void AD_SendSkybox ()
{
	float* const qg = qcvm->globals;
	qc::AD_SendSkybox ();
	QCPP_DONEG ();
}
void VR_AD_Skybox ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_Skybox (Ent (I (OFS_PARM0)));
}
void VR_AD_SkyFog ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_SkyFog (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void AD_Frame ()
{
	float* const qg = qcvm->globals;
	qc::AD_Frame ();
	QCPP_DONEG ();
}
void AD_SelectSpawnPoint ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_SelectSpawnPoint ().ofs ();
}
void AD_PlayerSpawned ()
{
	float* const qg = qcvm->globals;
	qc::AD_PlayerSpawned (game::self ());
	QCPP_DONEG ();
}
void AD_PlayerPreThink ()
{
	float* const qg = qcvm->globals;
	qc::AD_PlayerPreThink (game::self ());
	QCPP_DONEG ();
}
void AD_PlayerPostThink ()
{
	float* const qg = qcvm->globals;
	qc::AD_PlayerPostThink ();
	QCPP_DONEG ();
}
void AD_PlayerLanded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_PlayerLanded ();
}
void AD_ItemAppear ()
{
	float* const qg = qcvm->globals;
	qc::AD_ItemAppear (game::self ());
	QCPP_DONEG ();
}
void AD_ItemStartOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_ItemStartOff (game::self ());
}
void AD_ItemRespawnUse ()
{
	float* const qg = qcvm->globals;
	qc::AD_ItemRespawnUse (game::self ());
	QCPP_DONEG ();
}
void AD_ItemTaken ()
{
	float* const qg = qcvm->globals;
	qc::AD_ItemTaken (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_MegaRot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_MegaRot (Ent (I (OFS_PARM0)));
}
void AD_SetChangeParms ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_SetChangeParms ();
}
void AD_ParmWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_ParmWid (F (OFS_PARM0));
}
void AD_ParmSet ()
{
	float* const qg = qcvm->globals;
	qc::AD_ParmSet (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void AD_WorldWeaponKeysWith ()
{
	float* const qg = qcvm->globals;
	qc::AD_WorldWeaponKeysWith (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void AD_WorldWeaponKeys ()
{
	float* const qg = qcvm->globals;
	qc::AD_WorldWeaponKeys ();
	QCPP_DONEG ();
}
void AD_DecodeLevelParms ()
{
	float* const qg = qcvm->globals;
	qc::AD_DecodeLevelParms ();
	QCPP_DONEG ();
}
void AD_ChangelevelSpawn ()
{
	float* const qg = qcvm->globals;
	qc::AD_ChangelevelSpawn (game::self ());
	QCPP_DONEG ();
}
void AD_ChangelevelUse ()
{
	float* const qg = qcvm->globals;
	qc::AD_ChangelevelUse (game::self ());
	QCPP_DONEG ();
}
void AD_ChangelevelTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_ChangelevelTouch (game::self ());
}
void AD_SyncActivator ()
{
	float* const qg = qcvm->globals;
	qc::AD_SyncActivator ();
	QCPP_DONEG ();
}
void AD_ShareActivator ()
{
	float* const qg = qcvm->globals;
	qc::AD_ShareActivator ();
	QCPP_DONEG ();
}
void AD_ForgetKindKeys ()
{
	float* const qg = qcvm->globals;
	qc::AD_ForgetKindKeys (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_ForgetDeathTarget ()
{
	float* const qg = qcvm->globals;
	qc::AD_ForgetDeathTarget (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_MonsterKilled ()
{
	float* const qg = qcvm->globals;
	qc::AD_MonsterKilled (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_ProjectileRules ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_ProjectileRules ();
}
void AD_Pellets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Pellets (Ent (I (OFS_PARM0)));
}
void AD_MonsterSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_MonsterSpeed (F (OFS_PARM0), F (OFS_PARM1));
}
void AD_FirePellets ()
{
	float* const qg = qcvm->globals;
	qc::AD_FirePellets (game::self (), F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void AD_EnemyPellets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_EnemyPellets (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void AD_WeaponUpgraded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_WeaponUpgraded (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void AD_UpgradeRow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_UpgradeRow (F (OFS_PARM0));
}
void AD_UpgradeWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_UpgradeWid (F (OFS_PARM0));
}
void AD_UpgradeMapClass ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_UpgradeMapClass (F (OFS_PARM0)).id ();
}
void AD_UpgradeVRModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_UpgradeVRModel (F (OFS_PARM0)).id ();
}
void AD_UpgradeFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_UpgradeFor (F (OFS_PARM0));
}
void AD_VRModelName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_VRModelName (F (OFS_PARM0)).id ();
}
void AD_EnsureVRModel ()
{
	float* const qg = qcvm->globals;
	qc::AD_EnsureVRModel (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_WeaponModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_WeaponModel (F (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2))).id ();
}
void AD_SyncModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_SyncModel (F (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)), Str (I (OFS_PARM3))).id ();
}
void AD_SyncWeaponModels ()
{
	float* const qg = qcvm->globals;
	qc::AD_SyncWeaponModels (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_UpgradeGiven ()
{
	float* const qg = qcvm->globals;
	qc::AD_UpgradeGiven (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void AD_UpgradeCode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_UpgradeCode (Ent (I (OFS_PARM0)));
}
void AD_UpgradeDecode ()
{
	float* const qg = qcvm->globals;
	qc::AD_UpgradeDecode (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void AD_CarriedInst ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_CarriedInst (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void AD_PackWeaponUpgrades ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_PackWeaponUpgrades (Ent (I (OFS_PARM0)));
}
void AD_UnpackWeaponUpgrades ()
{
	float* const qg = qcvm->globals;
	qc::AD_UnpackWeaponUpgrades (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void AD_UpgradesToWeapons ()
{
	float* const qg = qcvm->globals;
	qc::AD_UpgradesToWeapons (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_HandUpgraded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_HandUpgraded (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void AD_ShadowAxeIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_ShadowAxeIn (game::self (), F (OFS_PARM0));
}
void AD_AxeScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_AxeScale (F (OFS_PARM0));
}
void AD_AxeMark ()
{
	float* const qg = qcvm->globals;
	qc::AD_AxeMark (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AD_ShadowAxeHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_ShadowAxeHit (game::self ());
}
void AD_CarriesUpgrade ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_CarriesUpgrade (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AD_HasUpgrade ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_HasUpgrade (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void AD_ShadowAxeChop ()
{
	float* const qg = qcvm->globals;
	qc::AD_ShadowAxeChop (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_FireWidowmaker ()
{
	float* const qg = qcvm->globals;
	qc::AD_FireWidowmaker (F (OFS_PARM0));
	QCPP_DONEG ();
}
void AD_Widowmaker ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Widowmaker (game::self (), Ent (I (OFS_PARM0)));
}
void AD_WidowmakerSpin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_WidowmakerSpin (game::self (), F (OFS_PARM0));
}
void AD_WidowmakerSpunUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_WidowmakerSpunUp (game::self (), F (OFS_PARM0));
}
void AD_WidowmakerSpinFrame ()
{
	float* const qg = qcvm->globals;
	qc::AD_WidowmakerSpinFrame (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void AD_WidowmakerSpinHook ()
{
	float* const qg = qcvm->globals;
	qc::AD_WidowmakerSpinHook (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void AD_WidowmakerIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_WidowmakerIn (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void AD_PlasmaGunInst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_PlasmaGunInst (game::self (), Ent (I (OFS_PARM0)));
}
void AD_PlasmaGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_PlasmaGun (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void AD_PlasmaFireSound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_PlasmaFireSound ().id ();
}
void AD_FirePlasma ()
{
	float* const qg = qcvm->globals;
	qc::AD_FirePlasma (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AD_WeaponTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_WeaponTouch (game::self ());
}
void AD_UpgradeGate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_UpgradeGate (game::self ());
}
void AD_UpgradeItem ()
{
	float* const qg = qcvm->globals;
	qc::AD_UpgradeItem (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void weapon_upgrade_axe ()
{
	float* const qg = qcvm->globals;
	qc::weapon_upgrade_axe (game::self ());
	QCPP_DONEG ();
}
void weapon_hammer ()
{
	float* const qg = qcvm->globals;
	qc::weapon_hammer (game::self ());
	QCPP_DONEG ();
}
void weapon_upgrade_ssg ()
{
	float* const qg = qcvm->globals;
	qc::weapon_upgrade_ssg (game::self ());
	QCPP_DONEG ();
}
void weapon_upgrade_lg ()
{
	float* const qg = qcvm->globals;
	qc::weapon_upgrade_lg (game::self ());
	QCPP_DONEG ();
}
void weapon_plasmagun ()
{
	float* const qg = qcvm->globals;
	qc::weapon_plasmagun ();
	QCPP_DONEG ();
}
void AD_UpgradeProp ()
{
	float* const qg = qcvm->globals;
	qc::AD_UpgradeProp (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void toolgun_upgrade_axe ()
{
	float* const qg = qcvm->globals;
	qc::toolgun_upgrade_axe (game::self ());
	QCPP_DONEG ();
}
void toolgun_upgrade_ssg ()
{
	float* const qg = qcvm->globals;
	qc::toolgun_upgrade_ssg (game::self ());
	QCPP_DONEG ();
}
void toolgun_upgrade_lg ()
{
	float* const qg = qcvm->globals;
	qc::toolgun_upgrade_lg (game::self ());
	QCPP_DONEG ();
}
void weapon_upgrade_ghook ()
{
	float* const qg = qcvm->globals;
	qc::weapon_upgrade_ghook (game::self ());
	QCPP_DONEG ();
}
void VR_AD_PelletPrepare ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_PelletPrepare (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AD_PelletLaunch ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_PelletLaunch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AD_Cuts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_Cuts (Ent (I (OFS_PARM0)));
}
void VR_AD_PopTopUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_PopTopUp (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AD_PelletHit ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_PelletHit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AD_RocketBoom ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_RocketBoom ();
	QCPP_DONEG ();
}
void VR_AD_Ordnance ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_Ordnance (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AD_PelletSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_PelletSpeed (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void AD_AmmoModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_AmmoModel (F (OFS_PARM0), F (OFS_PARM1), Str (I (OFS_PARM2))).id ();
}
void AD_AmmoBoxFit ()
{
	float* const qg = qcvm->globals;
	qc::AD_AmmoBoxFit (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AD_ShaftBlocked ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_ShaftBlocked (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
