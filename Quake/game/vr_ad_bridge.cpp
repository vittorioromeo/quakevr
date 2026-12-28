// vr_ad_bridge.cpp -- the game code of QuakeC's vr_ad_bridge.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int mh_cp = 6534;
constexpr int mh_pp = 6507;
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
constexpr int PlaceItem = 803;
constexpr int VR_PickupObj_Regen = 820;
constexpr int SUB_Null = 879;
constexpr int VR_Gib_Die = 1100;
constexpr int ad_Explode_Grenade = 10249;
constexpr int ad_BackpackTouch = 10578;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_tears {70369}; // "ad_tears"
constexpr game::StrImm adshots_pellet_s_part_g_damage {70390}; // "adshots: pellet %s part %g damage %g pop %g at %v\n"
constexpr game::StrImm adshots_pop_blast_g_chance_3f {70389}; // "adshots: pop blast %g chance %.3f before %.3f roll %.3f\n"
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


// vr_ad_bridge.qc:19
float VR_AD_Extensions ()
{
	const FnFrame frame (fnum::VR_AD_Extensions);
	return 0.0f;
}

// vr_ad_bridge.qc:26
void VR_AD_WaterAlpha (float)
{
	const FnFrame frame (fnum::VR_AD_WaterAlpha);
}

// vr_ad_bridge.qc:31
float VR_AD_Fog (Ent client, float density, glm::vec3 colour)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Fog);
	if ((float)((int)E (client)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		qc::VR_Fog_Set (client, density, colour, 0.0f);
	}
	return 1.0f;
}

// vr_ad_bridge.qc:43
void VR_AD_RemoveAttachments (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_RemoveAttachments);
	if (!QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER)))
	{
		return;
	}
	int a = E (e)->ad_attachment.ofs ();
	int b = E (e)->ad_attachment2.ofs ();
	int c = E (e)->ad_attachment3.ofs ();
	e.set (&qfields::ad_attachment3, G->world);
	e.set (&qfields::ad_attachment2, G->world);
	e.set (&qfields::ad_attachment, G->world);
	float i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		int x = i == 0.0f ? a : (i == 1.0f ? b : c);
		// if(x != world && x != e && !(x.flags & (FL_CLIENT | FL_MONSTER)))
		if ((x != G->world.ofs ()) && (x != e.ofs ()) && !(float)((int)E (x)->flags & (int)40.0f))
		{
			bi::remove (Ent (x));
		}
		i = i + 1.0f;
	}
}

// vr_ad_bridge.qc:63
float AD_BreakKind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BreakKind);
	if (E (e)->ad_classgroup != qk::ad_CG_BREAKABLE ||
	    (E (e)->ad_classtype != qk::ad_CT_FUNCBREAK && E (e)->ad_classtype != qk::ad_CT_FUNCBREAKMDL))
	{
		return qk::VR_PROPK_NONE;
	}
	float s = E (e)->style;
	if ((s == qk::ad_BTYPE_GLASS) || (s == qk::ad_BTYPE_CERAMIC))
	{
		return qk::VR_PROPK_GLASS;
	}
	if (s == qk::ad_BTYPE_METAL)
	{
		return qk::VR_PROPK_METAL;
	}
	if ((s == qk::ad_BTYPE_WOOD) || (s == qk::ad_BTYPE_FLESH) || (s == qk::ad_BTYPE_CUSTOM))
	{
		return qk::VR_PROPK_WOOD;
	}
	// (rock, brick)
	return qk::VR_PROPK_STONE;
}

// vr_ad_bridge.qc:89
float AD_Run (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Run);
	return !(float)((int)E (e)->flags & (int)qk::FL_CLIENT) &&
	       (E (e)->ad_classtype || E (e)->ad_th_die.bits () || E (e)->ad_th_pain.bits ()) &&
	       (E (e)->vr_corpse != 2.0f) && !E (e)->vr_corpse_dying && !E (e)->vr_shootnade && !E (e)->vr_gib &&
	       (E (e)->th_die != game::Fn (fnum::VR_Gib_Die));
}

// vr_ad_bridge.qc:98
float VR_AD_DamageOurs (Ent targ, Ent inflictor, Ent attacker, float damage, float checkarmor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_DamageOurs);
	if (qc::AD_Run (targ) != 0.0f)
	{
		return 0.0f;
	}
	if ((!E (targ)->takedamage) || (damage <= 0.0f))
	{
		return 1.0f;
	}
	float type = E (targ)->armortype;
	if (checkarmor == qk::ad_NOARMOR)
	{
		targ.set (&qfields::armortype, 0.0f);
	}
	float oldOurs = G->vr_ad_ourdamage;
	// (AD's code applied its ammo resistance already: AD_Resist)
	G->vr_ad_ourdamage = 1.0f;
	qc::T_Damage (targ, inflictor, attacker, damage);
	G->vr_ad_ourdamage = oldOurs;
	if (checkarmor == qk::ad_NOARMOR && E (targ)->armortype == 0.0f)
	{
		targ.set (&qfields::armortype, type);
	}
	return 1.0f;
}

// vr_ad_bridge.qc:128
void VR_AD_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Hit);
	// (sysdmg: the hooks are the one post-hit's, VR_PostHit (combat.cpp), Copper's too; AD keeps its knockdown's save)
	if (qc::VR_PostHit (targ, inflictor, attacker, take, G->vr_ad_melee, true) != 0.0f)
	{
		qc::VR_AD_KdSave (targ, inflictor);
	}
}

// vr_ad_bridge.qc:158
float VR_AD_SetCurrentAmmo (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_SetCurrentAmmo);
	if (!QI ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT)))
	{
		return 0.0f;
	}
	{
		const SelfScope selfScope (targ);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
	}
	return 1.0f;
}

// vr_ad_bridge.qc:170
float VR_AD_PelletDamage (Ent pellet)
{
	const FnFrame frame (fnum::VR_AD_PelletDamage);
	float ternary;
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
	if (!QI (E (targ)->takedamage))
	{
		return 0.0f;
	}
	float t0 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 && t1)
	{
		t0 = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_enemies);
		damage = t0 * qc::VR_Stealth_SneakMult (targ, attacker);
	}
	qc::VR_Motion_Hit (targ, attacker, damage, isVRMelee);
	float alive = E (targ)->health > 0.0f;
	float before = E (targ)->health;
	float oldMelee = G->vr_ad_melee;
	G->vr_ad_melee = isVRMelee;
	qc::ad_T_Damage (targ, inflictor, attacker, damage, qk::ad_DAMARMOR);
	G->vr_ad_melee = oldMelee;
	// (enemies only)
	if (isVRMelee && alive && (float)((int)E (targ)->flags & (int)qk::FL_MONSTER) &&
	    (qc::getVRMeleeBloodlust () == qk::QVR_MELEEBLOODLUST_ENABLED))
	{
		float take = before - E (targ)->health;
		if (E (targ)->health <= 0.0f)
		{
			qc::T_Heal (attacker,
			            (qbi::ceil (1.0f + (take / 12.0f)) * qbi::cvar_hget (G->cvarh_vr_melee_bloodlust_mult)) * 0.75f,
			            1.0f);
			return 1.0f;
		}
		if (take > 0.0f)
		{
			qc::T_Heal (attacker, qbi::ceil (take / 12.0f), 1.0f);
		}
	}
	return 1.0f;
}

// vr_ad_bridge.qc:217
void AD_WorldSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WorldSpawn);
	G->vr_ad_data = qc::VR_Pack_AD () && (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f);
	// (the Widowmaker's shot: AD_FireWidowmaker; its stand-in model too)
	bi::precache_sound (qstr::vr_widowmaker_shot_wav);
	// (the Plasma Gun's shot without AD's data: AD_PlasmaFireSound)
	bi::precache_sound (qstr::vr_derived_plasma_fire_wav);
	if (G->vr_ad_data != 0.0f)
	{
		// (AD's burning lights our fire: vr_ad_player.qc)
		bi::precache_sound (qstr::vr_torch_light_wav);
		// (AD's Evil skill: the choice for this level; AD's flag agreeing; vr_ad_player.qc)
		qc::AD_EvilStart ();
	}
	if (!QI (qc::AD_Rules ()))
	{
		if (G->vr_ad_data != 0.0f)
		{
			// (outside AD maps: AD's defaults for its artifacts, pickups and debuffs; vr_ad_items.qc)
			qc::AD_WorldDefaults ();
		}
		return;
	}
	qc::ad_worldspawn (self);
}

// vr_ad_bridge.qc:247
void AD_SendSkybox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SendSkybox);
	if (QCPP_SEQ (G->ad_trig_skybox, qstr::empty))
	{
		return;
	}
	qc::WriteByte (to::everyone (), qk::SVC_SKYBOX);
	qc::WriteString (to::everyone (), G->ad_trig_skybox);
	G->vr_ad_skysent = 1.0f;
	bi::dprint (bi::sprintf (qstr::vr_ad_s_sky_s_sent, G->ad_trig_skybox));
}

// vr_ad_bridge.qc:259
float VR_AD_Skybox (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Skybox);
	qc::AD_SendSkybox ();
	return 1.0f;
}

// vr_ad_bridge.qc:265
float VR_AD_SkyFog (Ent client, float density)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_SkyFog);
	if ((float)((int)E (client)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		client.set (&qfields::vr_ad_skyfog, 1.0f + qbi::max_ (0.0f, qbi::min_ (1.0f, density)));
	}
	return 1.0f;
}

// vr_ad_bridge.qc:274
void AD_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Frame);
	float request;
	bool t0;
	if (!QI (G->vr_ad_data))
	{
		return;
	}
	t0 = (!G->vr_ad_skysent) && QCPP_SNE (G->ad_trig_skybox, qstr::empty);
	t0 = t0 && (G->time > 0.300000012f);
	if (t0)
	{
		bi::find (G->world, fld::classname, qstr::player);
	}
	if (t0 && F (OFS_RETURN))
	{
		// (a loaded game's: the clients have the map's own sky again)
		qc::AD_SendSkybox ();
	}
	t0 = qc::AD_Rules () != 0.0f;
	if (t0)
	{
		qc::ad_StartFrame ();
		// (AD's entities outside AD maps: vr_ad_items.qc)
	}
	else
	{
		G->ad_skill = G->skill;
		G->ad_framecount = G->ad_framecount + 1.0f;
		// (AD's Evil skill: AD's skill 4 for its code; a loaded game's choice; vr_ad_player.qc)
	}
	qc::AD_EvilFrame ();
	request = qbi::cvar_hget (G->cvarh_vr_ad_test);
	if (request != 0.0f)
	{
		bi::cvar_set (qstr::vr_ad_test, qstr::n0);
#ifdef QVR_TESTS
		qc::AD_Test (request);
#endif
	}
}

// vr_ad_bridge.qc:313
Ent AD_SelectSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SelectSpawnPoint);
	G->vr_ad_spot = G->world;
	if ((!qc::AD_Rules () || G->coop) || G->deathmatch)
	{
		return G->world;
	}
	G->vr_ad_spot = qc::ad_SelectSpawnPoint ();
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
	int ternary;
	if (!QI (qc::AD_Rules ()))
	{
		return;
	}
	G->vr_ad_firstframe = (float)((int)G->vr_ad_firstframe & ~adToldBit (self)); // (the sky and the fog told again)
	G->ad_client_ent = self;
	self.set (&qfields::ad_classtype, qk::ad_CT_PLAYER);
	self.set (&qfields::ad_classgroup, qk::ad_CG_PLAYERS);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::ad_gibhealth, -40.0f);
	self.set (&qfields::ad_gibbed, 0.0f);
	self.set (&qfields::ad_bbmins, self->mins);
	self.set (&qfields::ad_bbmaxs, self->maxs);
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPEMEDIUM);
	G->ad_cinematic_running = 0.0f;
	G->ad_intermission_running = 0.0f;
	if (E (G->world)->ad_ckeyhint == 1.0f)
	{
		self.set (&qfields::ad_ckeyhint, 1.0f);
	}
	// (AD's own powerups; Quake VR's are ours)
	qc::ad_ResetPowerSystem (self, 0.0f, 1.0f);
	qc::ad_ResetDebuffSystem (self);
	if (G->vr_ad_spot)
	{
		ternary = E (G->vr_ad_spot)->target.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	self.set (&qfields::ad_target2, game::Str (ternary));
}

// vr_ad_bridge.qc:350
void AD_PlayerPreThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlayerPreThink);
	float ternary;
	if ((!G->vr_ad_data) || self->deadflag)
	{
		return;
	}
	if (qc::VR_AD_LadderManual (self) != 0.0f)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		self.set (&qfields::ad_onladder, 0.0f);
		if (self->vr_ad_laddergravity != 0.0f)
		{
			self.set (&qfields::gravity, self->vr_ad_laddergravity);
		}
		self.set (&qfields::vr_ad_laddergravity, 0.0f);
		return;
	}
	if (self->ad_onladder == qk::ad_LADDER_JUMP)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		self.set (&qfields::ad_onladder, 0.0f);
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
		if (self->button2 != 0.0f)
		{
			self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (self, fld::velocity_z, 616287, E (self->ad_entladder)->speed);
			self.set (&qfields::gravity, 1.00000001e-07f);
			if (!(self->ad_timeladder < G->time))
			{
				return;
			}
			self.set (&qfields::ad_timeladder, G->time + E (self->ad_entladder)->waitmin);
			qc::ad_Client_LadderSounds (self);
			return;
		}
		self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_JUMPRELEASED));
		self.set (&qfields::velocity, 0.899999976f * self->velocity);
		QSETF (self, fld::velocity_z, 616310, 0.0f);
		self.set (&qfields::gravity, 1.00000001e-07f);
		return;
	}
	if (self->ad_onladder == qk::ad_LADDER_VEL)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		self.set (&qfields::ad_onladder, 0.0f);
	}
	if (self->vr_ad_laddergravity != 0.0f)
	{
		self.set (&qfields::gravity, self->vr_ad_laddergravity);
		self.set (&qfields::vr_ad_laddergravity, 0.0f);
	}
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
	if (!QI (G->vr_ad_data))
	{
		return;
	}
	if (E (G->self)->ad_mega_health <= 0.0f)
	{
		float t90 = qc::VR_MegaHealthCap (G->self);
		game::self ().set (&qfields::ad_mega_health, t90);
	}
	// (any map: AD's artifacts' time, the HUD's readings; vr_ad_items.qc)
	qc::AD_ArtifactsTick (game::self ());
	// (any map: the upgraded weapons' models)
	qc::AD_SyncWeaponModels (G->self);
	if (!QI (qc::AD_Rules ()))
	{
		// (any map: AD's poison and bleeding; vr_ad_player.qc)
		qc::AD_DebuffsTick ();
		return;
	}
	const bool mapsFirst = G->vr_ad_firstframe == 0.0f;
	if (!QI (G->vr_ad_firstframe))
	{
		G->vr_ad_firstframe = 1.0f;
		G->ad_prethink = 1.0f;
		G->ad_postthink = 1.0f;
		G->ad_mapvar_cvar = 1.0f;
		qc::ad_sync_configflag ();
		G->ad_liquid_alpha = E (G->world)->ad_water_alpha != 0.0f ? E (G->world)->ad_water_alpha
		                                                          : qbi::cvar_hget (G->cvarh_r_wateralpha);
		if (G->ad_fog_active != 0.0f)
		{
			qc::ad_change_fog (G->self);
		}
		else
		{
			qc::ad_setup_fog_controller (game::self ());
		}
	}
	if (const int told = adToldBit (G->self); ((int)G->vr_ad_firstframe & told) == 0)
	{
		G->vr_ad_firstframe = (float)((int)G->vr_ad_firstframe | told);
		adTellSkyAndFog (G->self, !mapsFirst); // (the map's first frame gave him the fog, just above)
	}
	if (E (G->self)->deadflag || (G->ad_cinematic_running > 0.0f))
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		int fire = E (G->self)->ad_target2.id ();
		game::self ().set (&qfields::ad_target2, qstr::empty);
		qc::ad_trigger_strs (Str (fire), G->self);
	}
	qc::AD_DebuffsTick ();
}

// vr_ad_bridge.qc:449
float AD_PlayerLanded ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlayerLanded);
	if (!QI (qc::AD_Rules ()))
	{
		return 0.0f;
	}
	if ((E (G->self)->jump_flag < G->ad_map_fallspeedlow) && (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) &&
	    (E (G->self)->health > 0.0f))
	{
		if (E (G->self)->watertype == qk::CONTENT_WATER)
		{
			qc::sound (G->self, qk::CHAN_BODY, qstr::player_h2ojump_wav, 1.0f, qk::ATTN_NORM);
			if (G->ad_map_falldmgwater > 0.0f)
			{
				game::self ().set (&qfields::deathtype, qstr::falling);
				qc::T_Damage (G->self, G->world, G->world, G->ad_map_falldmgwater);
				qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land_wav, 1.0f, qk::ATTN_NORM);
			}
		}
		else
		{
			if ((E (G->self)->jump_flag < G->ad_map_fallspeedhigh) && (G->ad_map_falldmg > 0.0f))
			{
				game::self ().set (&qfields::deathtype, qstr::falling);
				qc::T_Damage (G->self, G->world, G->world, G->ad_map_falldmg);
				qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land2_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land_wav, 1.0f, qk::ATTN_NORM);
			}
		}
		if (E (G->self)->watertype != qk::CONTENT_WATER && (G->time - E (G->self)->stl_climb_time) > 0.5f)
		{
			qc::VR_Stealth_Noise (E (G->self)->origin,
			                      qbi::min_ (500.0f, (0.0f - E (G->self)->jump_flag) * 0.600000024f),
			                      G->self,
			                      qk::STL_N_STEP);
		}
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	return 1.0f;
}

// vr_ad_bridge.qc:489
void AD_ItemAppear (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemAppear);
	if (QCPP_SEQ (self->vr_ad_offmodel, qstr::empty))
	{
		return;
	}
	bi::setmodel (self, self->vr_ad_offmodel);
	bi::setsize (self, self->vr_ad_offmins, self->vr_ad_offmaxs);
	self.set (&qfields::vr_ad_offmodel, qstr::empty);
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::PlaceItem));
}

// vr_ad_bridge.qc:505
float AD_ItemStartOff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemStartOff);
	if (!qc::VR_SF_Has (self, qk::VR_SF_STARTOFF) || QCPP_SEQ (self->targetname, qstr::empty) ||
	    QCPP_SEQ (self->model, qstr::empty))
	{
		return 0.0f;
	}
	self.set (&qfields::vr_ad_offmodel, self->model);
	self.set (&qfields::vr_ad_offmins, self->mins);
	self.set (&qfields::vr_ad_offmaxs, self->maxs);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::use, game::Fn (fnum::AD_ItemAppear));
	return 1.0f;
}

// vr_ad_bridge.qc:521
void AD_ItemRespawnUse (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemRespawnUse);
	if (QI (QCPP_SNE (self->model, G->string_null)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
	qc::VR_PickupObj_Regen (self);
}

// vr_ad_bridge.qc:533
void AD_ItemTaken (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ItemTaken);
	// AD support: AD-owned bags keep their own respawn state
	if (E (xItem)->ad_touch2 == game::Fn (fnum::ad_BackpackTouch))
	{
		return;
	}
	if (!qc::VR_SF_Has (xItem, qk::VR_SF_ITEM_RESPAWN) || QCPP_SNE (E (xItem)->model, G->string_null))
	{
		return;
	}
	if (E (xItem)->ad_respawn_count > 0.0f)
	{
		xItem.set (&qfields::ad_respawn_count, E (xItem)->ad_respawn_count - 1.0f);
		if (E (xItem)->ad_respawn_count == 0.0f)
		{
			int t0 = QI (E (xItem)->spawnflags);
			t0 = QI (QF (t0) - qc::VR_SF_Bit (qk::VR_RULES_AD, qk::VR_SF_ITEM_RESPAWN));
			xItem.set (&qfields::spawnflags, QF (t0));
		}
	}
	if (E (xItem)->ad_respawn_trig || (E (xItem)->ad_respawn_time < 0.0f))
	{
		xItem.set (&qfields::use, game::Fn (fnum::AD_ItemRespawnUse));
		return;
	}
	xItem.set (&qfields::think2, game::Fn (fnum::VR_PickupObj_Regen));
	xItem.set (&qfields::nextthink2,
	           G->time + (E (xItem)->ad_respawn_time > 0.0f ? qbi::max_ (1.0f, E (xItem)->ad_respawn_time) : 30.0f));
}

// vr_ad_bridge.qc:558
float AD_MegaRot (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MegaRot);
	if (!QI (qc::AD_Rules ()))
	{
		return 0.0f;
	}
	qc::ad_RotDeBuff (p, 0.0f);
	qc::VR_ItemUtil_EntAddItem (p, qk::IID_SUPERHEALTH);
	return 1.0f;
}

// vr_ad_bridge.qc:578
float AD_SetChangeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SetChangeParms);
	if (!QI (qc::AD_Rules ()))
	{
		return 0.0f;
	}
	G->parm57 = G->ad_mapvar[0];
	G->parm58 = G->ad_mapvar[1];
	G->parm59 = G->ad_mapvar[2];
	G->parm60 = G->ad_mapvar[3];
	G->parm61 = G->ad_mapvar[4];
	G->parm62 = G->ad_mapvar[5];
	G->parm63 = 0.0f;
	if ((E (G->self)->health > 0.0f) && (!G->vr_ad_resetinv))
	{
		G->parm63 = E (G->self)->ad_moditems - (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_MODRESET);
	}
	if (G->vr_ad_resetinv != 0.0f)
	{
		G->vr_ad_resetinv = 0.0f;
		qc::SetNewParms ();
		return 1.0f;
	}
	return 0.0f;
}

// vr_ad_bridge.qc:611
float AD_ParmWid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ParmWid);
	if (i == 0.0f)
	{
		return G->parm8;
	}
	if (i == 1.0f)
	{
		return G->parm10;
	}
	if (i == 2.0f)
	{
		return G->parm11;
	}
	if (i == 3.0f)
	{
		return G->parm12;
	}
	if (i == 4.0f)
	{
		return G->parm13;
	}
	if (i == 5.0f)
	{
		return G->parm14;
	}
	if (i == 6.0f)
	{
		return G->parm15;
	}
	return G->parm16;
}

// vr_ad_bridge.qc:624
void AD_ParmSet (float i, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ParmSet);
	switch (qcpp_case (i))
	{
		case 0:
			G->parm8 = xWid;
			G->parm23 = 0.0f;
			G->parm31 = 0.0f;
			G->parm41 = 0.0f;
			break;
		case 1:
			G->parm10 = xWid;
			G->parm24 = 0.0f;
			G->parm32 = 0.0f;
			G->parm42 = 0.0f;
			break;
		case 2:
			G->parm11 = xWid;
			G->parm25 = 0.0f;
			G->parm33 = 0.0f;
			G->parm43 = 0.0f;
			break;
		case 3:
			G->parm12 = xWid;
			G->parm26 = 0.0f;
			G->parm34 = 0.0f;
			G->parm44 = 0.0f;
			break;
		case 4:
			G->parm13 = xWid;
			G->parm27 = 0.0f;
			G->parm35 = 0.0f;
			G->parm45 = 0.0f;
			break;
		case 5:
			G->parm14 = xWid;
			G->parm28 = 0.0f;
			G->parm36 = 0.0f;
			G->parm46 = 0.0f;
			break;
		case 6:
			G->parm15 = xWid;
			G->parm29 = 0.0f;
			G->parm37 = 0.0f;
			G->parm47 = 0.0f;
			break;
		default:
			G->parm16 = xWid;
			G->parm30 = 0.0f;
			G->parm38 = 0.0f;
			G->parm48 = 0.0f;
			break;
	}
	float k = bi::pow (8.0f, i);
	F (OFS_RETURN) = qbi::floor (G->parm64 / k);
	F (OFS_PARM0) = G->parm64 / (k * 8.0f);
	float t0 = F (OFS_RETURN);
	QCPP_BUILTIN (616709, 1, 33); // floor
	float code = t0 - (F (OFS_RETURN) * 8.0f);
	G->parm64 = G->parm64 - (code * k);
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
	F (86473) = F (l_xNone) != 0.0f;
	if (I (86473))
	{
		QCPP_CALL (616717, 0, game::entry<qc::AD_Evil>);
		F (86473) = !F (l_return);
	}
	F (86473) = F (l_xNone) && F (86473);
	if (I (86473))
	{
		F (l_i) = 0.0f;
		for (;;)
		{
			F (86473) = F (l_i) < 8.0f;
			if (!I (86473))
				break;
			I (g::parm0) = I (l_i);
			F (g::parm1) = WID_FIST;
			QCPP_CALL (616726, 2, game::entry<qc::AD_ParmSet>);
			F (l_i) = F (l_i) + 1.0f;
		}
		// IT_ROCKET_LAUNCHER | IT_LIGHTNING));
		F (86473) = (float)((int)F (g::parm1_43) & (int)F (47848));
		F (g::parm1_43) = F (g::parm1_43) - F (86473);
		F (g::parm64) = 0.0f;
		I (g::parm0) = PR_SetEngineString ("VR: AD's no_axestart: the level starts with no weapon\n");
		QCPP_BUILTIN (616733, 1, 22); // dprint
		QCPP_RETURN (0, 616734);
		return;
	}
	F (l_n) = 0.0f;
	for (;;)
	{
		F (86473) = F (l_n) < 7.0f;
		if (!I (86473))
			break;
		// float wid = AD_KEY_WIDS[n];
		I (g::parm0) = I (l_n);
		I (OFS_RETURN) = I (g::AD_KEY_WIDS_ + game::arrayIndex (F (OFS_PARM0), 7));
		I (l_wid) = I (l_return);
		// float bit = AD_KEY_BITS[n];
		I (g::parm0) = I (l_n);
		I (OFS_RETURN) = I (g::AD_KEY_BITS_ + game::arrayIndex (F (OFS_PARM0), 7));
		I (l_bit) = I (l_return);
		F (86473) = (float)((int)F (l_xTake) & (int)F (l_bit));
		F (86473) = F (86473) != 0.0f;
		if (I (86473))
		{
			F (l_i) = 0.0f;
			for (;;)
			{
				F (86473) = F (l_i) < 8.0f;
				if (!I (86473))
					break;
				I (g::parm0) = I (l_i);
				QCPP_CALL (616751, 1, game::entry<qc::AD_ParmWid>);
				F (86473) = F (l_return) == F (l_wid);
				if (I (86473))
				{
					I (g::parm0) = I (l_i);
					F (g::parm1) = WID_FIST;
					QCPP_CALL (616756, 2, game::entry<qc::AD_ParmSet>);
				}
				F (l_i) = F (l_i) + 1.0f;
			}
			F (86473) = (float)((int)F (g::parm1_43) & (int)F (l_bit));
			F (g::parm1_43) = F (g::parm1_43) - F (86473);
			I (g::parm0) = I (l_wid);
			QCPP_CALL (616762, 1, game::entry<qc::WeaponIdToWeaponName>);
			I (g::parm0) = PR_SetEngineString ("VR: AD's take_weapons: the %s taken\n");
			I (g::parm1) = I (l_return);
			QCPP_BUILTIN (616765, 2, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (616767, 1, 22); // dprint
		}
		F (86473) = (float)((int)F (l_xGive) & (int)F (l_bit));
		F (86473) = F (86473) != 0.0f;
		if (I (86473))
		{
			F (l_carried) = 0.0f;
			F (l_i) = 0.0f;
			for (;;)
			{
				F (86473) = F (l_i) < 8.0f;
				if (!I (86473))
					break;
				F (86473) = F (l_carried) != 0.0f;
				if (!I (86473))
				{
					I (g::parm0) = I (l_i);
					QCPP_CALL (616778, 1, game::entry<qc::AD_ParmWid>);
					F (86473) = F (l_return) == F (l_wid);
				}
				F (l_carried) = F (l_carried) || F (86473);
				F (l_i) = F (l_i) + 1.0f;
			}
			F (g::parm1_43) = (float)((int)F (g::parm1_43) | (int)F (l_bit));
			F (86473) = F (l_carried) != 0.0f;
			if (I (86473))
			{
			}
			else
			{
				F (l_slot) = -1.0f;
				F (l_order) = 4.0f;
				F (l_order + 1) = 5.0f;
				F (l_order + 2) = 6.0f;
				F (l_order + 3) = 7.0f;
				F (l_order + 4) = 2.0f;
				F (l_order + 5) = 3.0f;
				F (l_order + 6) = 0.0f;
				F (l_order + 7) = 1.0f;
				F (l_i) = 0.0f;
				for (;;)
				{
					F (86473) = F (l_i) < 8.0f;
					F (86474) = F (l_slot) < 0.0f;
					F (86473) = F (86473) && F (86474);
					if (!I (86473))
						break;
					I (g::parm0) = I (l_i);
					I (OFS_RETURN) = I (l_order + game::arrayIndex (F (OFS_PARM0), 8));
					I (g::parm0) = I (l_return);
					QCPP_CALL (616804, 1, game::entry<qc::AD_ParmWid>);
					F (86473) = F (l_return) == WID_FIST;
					if (I (86473))
					{
						I (g::parm0) = I (l_i);
						I (OFS_RETURN) = I (l_order + game::arrayIndex (F (OFS_PARM0), 8));
						I (l_slot) = I (l_return);
					}
					F (l_i) = F (l_i) + 1.0f;
				}
				F (86473) = F (l_slot) >= 0.0f;
				if (I (86473))
				{
					I (g::parm0) = I (l_slot);
					I (g::parm1) = I (l_wid);
					QCPP_CALL (616816, 2, game::entry<qc::AD_ParmSet>);
				}
				I (g::parm0) = I (l_wid);
				QCPP_CALL (616818, 1, game::entry<qc::WeaponIdToWeaponName>);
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
			}
		}
		F (l_n) = F (l_n) + 1.0f;
	}
	QCPP_RETURN (0, 616833);
	return;
}

// vr_ad_bridge.qc:711
void AD_WorldWeaponKeys ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WorldWeaponKeys);
	qc::AD_WorldWeaponKeysWith (E (G->world)->ad_give_weapons, E (G->world)->ad_take_weapons, E (G->world)->ad_no_axestart);
}

// vr_ad_bridge.qc:719
void AD_DecodeLevelParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_DecodeLevelParms);
	if (!QI (qc::AD_Rules ()))
	{
		return;
	}
	G->ad_mapvar_cvar = 1.0f;
	if ((float)((int)G->serverflags & (int)qk::ad_SVR_RUNE_ALL) && QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp))
	{
		// (AD: every rune found, back to the hub: a new episode)
		qc::SetNewParms ();
	}
	qc::ad_sync_serverflags ();
	if (E (G->world)->ad_reset_health > 0.0f && E (G->world)->ad_reset_health <= qk::ad_HEAL_PLAYMAX)
	{
		G->parm2 = E (G->world)->ad_reset_health;
	}
	else
	{
		if (E (G->world)->max_health > 0.0f && G->parm2 < E (G->world)->max_health)
		{
			G->parm2 = E (G->world)->max_health;
		}
	}
	if (E (G->world)->ammo_shells || (E (G->world)->currentammo && (G->parm4 > 0.0f)))
	{
		G->parm4 = E (G->world)->currentammo != 0.0f ? E (G->world)->ammo_shells
		                                             : qbi::max_ (G->parm4, E (G->world)->ammo_shells);
	}
	if (E (G->world)->ammo_nails || (E (G->world)->currentammo && (G->parm5 > 0.0f)))
	{
		G->parm5 = E (G->world)->currentammo != 0.0f ? E (G->world)->ammo_nails
		                                             : qbi::max_ (G->parm5, E (G->world)->ammo_nails);
	}
	if (E (G->world)->ammo_rockets || (E (G->world)->currentammo && (G->parm6 > 0.0f)))
	{
		G->parm6 = E (G->world)->currentammo != 0.0f ? E (G->world)->ammo_rockets
		                                             : qbi::max_ (G->parm6, E (G->world)->ammo_rockets);
	}
	float t0 = E (G->world)->ammo_cells;
	if (t0 || (t0 != 0.0f) || (E (G->world)->currentammo && (G->parm7 > 0.0f)))
	{
		G->parm7 = E (G->world)->currentammo != 0.0f ? E (G->world)->ammo_cells
		                                             : qbi::max_ (G->parm7, E (G->world)->ammo_cells);
	}
	G->parm4 = qc::clamp (G->parm4, 0.0f, qk::ad_AMMO_MAXSHELLS);
	G->parm5 = qc::clamp (G->parm5, 0.0f, qk::ad_AMMO_MAXNAILS);
	G->parm6 = qc::clamp (G->parm6, 0.0f, qk::ad_AMMO_MAXROCKETS);
	G->parm7 = qc::clamp (G->parm7, 0.0f, qk::ad_AMMO_MAXROCKETS);
	if ((E (G->world)->armortype >= 1.0f) && (E (G->world)->armortype <= 3.0f))
	{
		// parm1 = parm1 - (parm1 & (IT_ARMOR1 | IT_ARMOR2 | IT_ARMOR3));
		G->parm1 = G->parm1 - (float)((int)G->parm1 & (int)57344.0f);
		float value = E (G->world)->armortype == 1.0f
		                  ? qk::ad_ARMOR_GRN_VALUE
		                  : (E (G->world)->armortype == 2.0f ? qk::ad_ARMOR_YEL_VALUE : qk::ad_ARMOR_RED_VALUE);
		G->parm1 = (float)((int)G->parm1 | (int)(E (G->world)->armortype == 1.0f
		                                             ? qk::IT_ARMOR1
		                                             : (E (G->world)->armortype == 2.0f ? qk::IT_ARMOR2 : qk::IT_ARMOR3)));
		G->parm9 = (E (G->world)->armortype == 1.0f
		                ? qk::ad_ARMOR_GRN_TYPE
		                : (E (G->world)->armortype == 2.0f ? qk::ad_ARMOR_YEL_TYPE : qk::ad_ARMOR_RED_TYPE)) *
		           100.0f;
		G->parm3 = E (G->world)->armorvalue > 0.0f ? qbi::min_ (E (G->world)->armorvalue, value) : value;
	}
	G->ad_mapvar[0] = G->parm57;
	G->ad_mapvar[1] = G->parm58;
	G->ad_mapvar[2] = G->parm59;
	G->ad_mapvar[3] = G->parm60;
	G->ad_mapvar[4] = G->parm61;
	G->ad_mapvar[5] = G->parm62;
	game::self ().set (&qfields::ad_moditems, G->parm63);
	// (give_weapons, take_weapons, no_axestart: on our hands and holsters)
	qc::AD_WorldWeaponKeys ();
}

// vr_ad_bridge.qc:757
void AD_ChangelevelSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ChangelevelSpawn);
	float ternary;
	if (!QI (qc::AD_Rules ()))
	{
		return;
	}
	if (QCPP_SNOT (self->map))
	{
		self.set (&qfields::map, G->mapname);
	}
	if (QCPP_SEQ (G->mapname, qstr::ad_tears))
	{
		self.set (&qfields::map, qstr::start);
	}
	if (qc::VR_SF_Has (self, qk::VR_SF_STARTOFF) != 0.0f)
	{
		ternary = qk::ad_ESTATE_OFF;
	}
	else
	{
		ternary = qk::ad_ESTATE_ON;
	}
	self.set (&qfields::ad_estate, ternary);
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::AD_ChangelevelUse));
	}
}

// vr_ad_bridge.qc:770
void AD_ChangelevelUse (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ChangelevelUse);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
}

// vr_ad_bridge.qc:777
float AD_ChangelevelTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ChangelevelTouch);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	if (!QI (qc::AD_Rules ()))
	{
		return 1.0f;
	}
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return 0.0f;
	}
	qc::ad_ResetPowerSystem (G->other, 0.0f, 1.0f);
	qc::ad_ResetDebuffSystem (G->other);
	if (qvne (self->ad_mapvar_update, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::ad_mapvar_range (self->ad_mapvar_update);
	}
	if (self->ad_startspawn2 >= 1.0f && self->ad_startspawn2 <= 7.0f)
	{
		ternary = self->ad_startspawn2;
	}
	else
	{
		ternary = 0.0f;
	}
	float n = ternary;
	if ((float)((int)n & (int)1.0f) != 0.0f)
	{
		ternary_77501 = 1.0f;
	}
	else
	{
		ternary_77501 = 0.0f;
	}
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT1, ternary_77501);
	if ((float)((int)n & (int)2.0f) != 0.0f)
	{
		ternary_77502 = 1.0f;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT2, ternary_77502);
	if ((float)((int)n & (int)4.0f) != 0.0f)
	{
		ternary_77503 = 1.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT3, ternary_77503);
	G->vr_ad_resetinv = qc::VR_SF_Has (self, qk::VR_SF_EXIT_RESETINV);
	return 1.0f;
}

// vr_ad_bridge.qc:804
void AD_SyncActivator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SyncActivator);
	float t0 = (G->vr_ad_data != 0.0f) && !(float)((int)E (G->activator)->flags & (int)qk::FL_CLIENT);
	if ((G->vr_ad_data && t0) && (float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT))
	{
		G->activator = G->ad_activator;
	}
}

// vr_ad_bridge.qc:813
void AD_ShareActivator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShareActivator);
	float t0 = G->vr_ad_data != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (G->activator)->flags & (int)qk::FL_CLIENT);
	}
	if (G->vr_ad_data && t0)
	{
		G->ad_activator = G->activator;
	}
}

// vr_ad_bridge.qc:823
void AD_ForgetKindKeys (Ent e)
{
	const FnFrame frame (fnum::AD_ForgetKindKeys);
	e.set (&qfields::ad_bboxtype, 0.0f);
	e.set (&qfields::ad_exactskin, 0.0f);
	e.set (&qfields::ad_randomskin, 0.0f);
}

// vr_ad_bridge.qc:831
void AD_ForgetDeathTarget (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ForgetDeathTarget);
	e.set (&qfields::ad_deathtarget, qstr::empty);
}

// vr_ad_bridge.qc:837
void AD_MonsterKilled (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MonsterKilled);
	if ((!qc::AD_Rules () || !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER)) || qc::AD_Run (targ))
	{
		return;
	}
	if (QI (QCPP_SNE (E (targ)->ad_deathtarget, qstr::empty)))
	{
		qc::ad_trigger_strs (E (targ)->ad_deathtarget, attacker);
	}
}

// vr_ad_bridge.qc:854
float AD_ProjectileRules ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ProjectileRules);
	float mode = qbi::cvar_hget (G->cvarh_vr_ad_projectiles);
	if (mode == 1.0f || !qbi::cvar_hget (G->cvarh_vr_ad_mounted))
	{
		return 0.0f;
	}
	return (mode == 2.0f) || qc::AD_Rules ();
}

// vr_ad_bridge.qc:864
float AD_Pellets (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Pellets);
	if (qc::AD_Rules () && (E (G->world)->ad_no_sgprojectile > 0.0f))
	{
		return 0.0f;
	}
	return qc::AD_ProjectileRules ();
}

// vr_ad_bridge.qc:875
float AD_MonsterSpeed (float idSpeed, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_MonsterSpeed);
	if (!QI (qc::AD_ProjectileRules ()))
	{
		return idSpeed;
	}
	float s = G->skill;
	if (kind == qk::AD_PROJ_HKNIGHT)
	{
		return qk::ad_SPEED_HKSPIKE + (s * qk::ad_SPEED_HKSKILL);
	}
	if (kind == qk::AD_PROJ_WIZARD)
	{
		return qk::ad_SPEED_WIZSPIKE + (s * qk::ad_SPEED_WIZSKILL);
	}
	if (kind == qk::AD_PROJ_OGRE)
	{
		return qk::ad_SPEED_MONGRENADE + (s * qk::ad_SPEED_MONGLSKILL);
	}
	if (kind == qk::AD_PROJ_ZOMBIE)
	{
		return qk::ad_SPEED_ZOMBFLESH + (s * qk::ad_SPEED_ZOMBIESKILL);
	}
	return idSpeed;
}

// vr_ad_bridge.qc:892
void AD_FirePellets (Ent self, float xHand, float shotcount, glm::vec3 dir, glm::vec3 spread, glm::vec3 muzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_FirePellets);
	float t90;
	float t7 = F (77545); // (read before written on a path: the VM's slot)
	// (a super shotgun's pair of barrels; one barrel fires as the shotgun, as ours)
	float ssg = shotcount > 6.0f;
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float t4 = (wid == WID_SHOTGUN) || (wid == WID_SUPER_SHOTGUN);
	float t5 = wid == WID_GRUNTGUN;
	float shotgun = t4 || t5;
	t4 = wid == WID_GRUNTGUN;
	if (QI (t4))
	{
		t5 = (float)((int)self->flags & (int)qk::FL_CLIENT);
		if (!(t5 != 0.0f))
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_grunt_burst);
		}
		t5 = t5 || F (OFS_RETURN);
	}
	if (t4 && t5)
	{
		shotgun = 0.0f;
	}
	glm::vec3 pattern = shotgun != 0.0f ? qc::AD_SharpSpread (self, ssg != 0.0f ? qk::ad_SPREAD_SSG : qk::ad_SPREAD_SG)
	                                    : spread;
	pattern = pattern * qbi::cvar_hget (G->cvarh_vr_ad_pellet_spread);
	float speed = (ssg != 0.0f ? qk::ad_SPEED_PLAYERSSG : qk::ad_SPEED_PLAYERSG) *
	              qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_pellet_speed));
	t5 = qbi::cvar_hget (G->cvarh_vr_ad_pellet_damage);
	float scale = (t5 * (G->vr_pellet_damage != 0.0f ? G->vr_pellet_damage : qk::ad_DAMAGE_PSHELL)) / qk::ad_DAMAGE_PSHELL;
	if (shotgun != 0.0f)
	{
		t7 = !(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
	}
	if (shotgun && t7)
	{
		pattern = pattern * qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction);
	}
	if (shotgun != 0.0f)
	{
		// (an armed monster's dual-wielded gun: vr_armedgrunt.qc)
		pattern = pattern * (1.0f + G->vr_fire_spread_extra);
	}
	float pellets = shotcount;
	G->vr_sgib_blastserial = G->vr_sgib_blastserial + 1.0f;
	float serial = G->vr_sgib_blastserial;
	bi::makevectors (bi::vectoangles (dir));
	qc::ad_Launch_Bullet (self, muzzle, dir, qk::ad_CT_PROJ_TRACE, speed);
	while (frame.turn () && (shotcount > 0.0f))
	{
		glm::vec3 v0 = dir + ((qc::crandom () * pattern.x) * G->v_right);
		glm::vec3 d = v0 + ((qc::crandom () * pattern.y) * G->v_up);
		qc::ad_Launch_Bullet (self,
		                      muzzle,
		                      d,
		                      ssg != 0.0f ? qk::ad_CT_PROJ_SSG : qk::ad_CT_PROJ_SG,
		                      speed + (qc::crandom () * 10.0f));
		qc::VR_DamageCredit_FromHand (G->ad_newmis, self, xHand);
		t7 = wid == WID_SUPER_SHOTGUN;
		if (QI (t7))
		{
			t90 = qc::AD_HandUpgraded (self, xHand, qk::ad_IT_UPGRADE_SSG);
		}
		if (t7 && t90)
		{
			// (AD's: the Widowmaker's pellets kill zombies; it asked the player's upgrade)
			G->ad_newmis.set (&qfields::weapon, 1.0f);
		}
		G->ad_newmis.set (&qfields::vr_ad_pelletscale, scale);
		G->ad_newmis.set (&qfields::vr_ad_shotserial, serial);
		G->ad_newmis.set (&qfields::vr_ad_shotweapon,
		                  G->vr_decap_weapon != 0.0f
		                      ? G->vr_decap_weapon
		                      : (shotgun != 0.0f ? (ssg != 0.0f ? qk::QVR_DECAP_SSG : qk::QVR_DECAP_SHOTGUN) : 0.0f));
		G->ad_newmis.set (&qfields::vr_ad_heavymult, G->vr_pellet_heavy_mult);
		G->ad_newmis.set (&qfields::vr_ad_heavyhealth, G->vr_pellet_heavy_health);
		G->ad_newmis.set (&qfields::vr_ad_shotpellets, pellets);
		G->ad_newmis.set (&qfields::vr_ad_shotfrom, muzzle);
		G->ad_newmis.set (&qfields::vr_ad_shothand, xHand);
		shotcount = shotcount - 1.0f;
	}
}

// vr_ad_bridge.qc:942
float AD_EnemyPellets (Ent self, float shotcount, glm::vec3 dir, glm::vec3 spread, glm::vec3 src)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EnemyPellets);
	if (!QI (qc::AD_Pellets (self)))
	{
		return 0.0f;
	}
	float speed = qk::ad_SPEED_MONSG + (G->skill * qk::ad_SPEED_MONSGMULT);
	bi::makevectors (bi::vectoangles (dir));
	qc::ad_Launch_Bullet (self, src, dir, qk::ad_CT_PROJ_TRACE, speed);
	while (frame.turn () && (shotcount > 0.0f))
	{
		glm::vec3 v0 = dir + ((qc::crandom () * spread.x) * G->v_right);
		glm::vec3 d = v0 + ((qc::crandom () * spread.y) * G->v_up);
		qc::ad_Launch_Bullet (self, src, d, qk::ad_CT_PROJ_SG, speed + (qc::crandom () * 10.0f));
		shotcount = shotcount - 1.0f;
	}
	return 1.0f;
}

// vr_ad_bridge.qc:973
float AD_WeaponUpgraded (Ent, Ent xInst, float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WeaponUpgraded);
	return xInst != G->world && (float)((int)E (xInst)->wi_adup & (int)xBit) &&
	       qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ());
}

// vr_ad_bridge.qc:996
float AD_UpgradeRow (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeRow);
	// for(float i = 0; i < AD_UPGRADES_N; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		// if(AD_UPGRADES[i].wid == xWid) return i;
		if (F (g::AD_UPGRADES_ + game::arrayIndex (i * 7.0f, 21)) == xWid)
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_ad_bridge.qc:1005
float AD_UpgradeWid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeWid);
	// float(float i) AD_UpgradeWid = { return AD_UPGRADES[i].wid; };
	return F (g::AD_UPGRADES_ + game::arrayIndex (i * 7.0f, 21));
}

// vr_ad_bridge.qc:1006
Str AD_UpgradeMapClass (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeMapClass);
	// string(float i) AD_UpgradeMapClass = { return AD_UPGRADES[i].mapclass; };
	return Str (I (g::AD_UPGRADES_ + game::arrayIndex ((i * 7.0f) + 6.0f, 21)));
}

// vr_ad_bridge.qc:1007
Str AD_UpgradeVRModel (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeVRModel);
	// string(float i) AD_UpgradeVRModel = { return AD_UPGRADES[i].vrmodel; };
	return Str (I (g::AD_UPGRADES_ + game::arrayIndex ((i * 7.0f) + 2.0f, 21)));
}

// vr_ad_bridge.qc:1011
float AD_UpgradeFor (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeFor);
	float ternary;
	float i = qc::AD_UpgradeRow (xWid);
	// return i < 0 ? 0 : AD_UPGRADES[i].upgrade;
	if (i < 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = F (g::AD_UPGRADES_ + game::arrayIndex ((i * 7.0f) + 1.0f, 21));
	return ternary;
}

// vr_ad_bridge.qc:1022
Str AD_VRModelName (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_VRModelName);
	int ternary;
	float i = qc::AD_UpgradeRow (xWid);
	// return i < 0 ? "" : AD_UPGRADES[i].vrmodel;
	if (i < 0.0f)
	{
		ternary = qstr::empty.id ();
		return Str (ternary);
	}
	ternary = I (g::AD_UPGRADES_ + game::arrayIndex ((i * 7.0f) + 2.0f, 21));
	return Str (ternary);
}

// vr_ad_bridge.qc:1031
void AD_EnsureVRModel (Str xModel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EnsureVRModel);
	float bit = 0.0f;
	// for(float i = 0; i < AD_UPGRADES_N; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		// if(xModel == AD_UPGRADES[i].vrmodel) bit = pow(2, i);
		if (QCPP_SEQ (xModel, I (g::AD_UPGRADES_ + game::arrayIndex ((i * 7.0f) + 2.0f, 21))))
		{
			bit = bi::pow (2.0f, i);
		}
		i = i + 1.0f;
	}
	if ((!bit) || (float)((int)G->ad_vrmodels_made & (int)bit))
	{
		return;
	}
	G->ad_vrmodels_made = (float)((int)G->ad_vrmodels_made | (int)bit);
	int e = bi::spawn ().ofs ();
	bi::setmodel (Ent (e), xModel);
	bi::remove (Ent (e));
	if (!QI (qc::AD_Rules ()))
	{
		qc::AD_WeaponsOnDemand ();
	}
}

// vr_ad_bridge.qc:1057
Str AD_WeaponModel (float xWid, float xFlags, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WeaponModel);
	float t5 = F (86532); // (read before written on a path: the VM's slot)
	// string dw = VRHasBit(VR_Pack_WeaponFlags(xWid, xFlags), QVR_WPNFLAG_USE_SECONDARY_AMMO) ? "" : DW_WeaponModel(xWid, xInst);
	float t0 = qc::VR_Pack_WeaponFlags (xWid, xFlags);
	int dw = !((!(float)((int)t0 & (int)1.0f)) != 0.0f) ? qstr::empty.id () : qc::DW_WeaponModel (xWid, xInst).id ();
	if (QI (QCPP_SNE (dw, qstr::empty)))
	{
		return Str (dw);
	}
	float up = qc::AD_UpgradeFor (xWid);
	t0 = (up && G->vr_ad_data) && qc::AD_WeaponUpgraded (G->world, xInst, up);
	if (QI (t0))
	{
		// !VRHasBit(VR_Pack_WeaponFlags(xWid, xFlags), QVR_WPNFLAG_USE_SECONDARY_AMMO))
		t5 = qc::VR_Pack_WeaponFlags (xWid, xFlags);
		t5 = !(!(!(float)((int)t5 & (int)1.0f)));
	}
	if (t0 && t5)
	{
		int m = qc::AD_VRModelName (xWid).id ();
		qc::AD_EnsureVRModel (Str (m));
		return Str (m);
	}
	return qc::WeaponIdToModel (xWid, xFlags);
}

// vr_ad_bridge.qc:1078
Str AD_SyncModel (float xWid, float xFlags, Ent xInst, Str xNow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SyncModel);
	// (Dwell support: its weapons' models too)
	int dw = qc::DW_VRModelOf (xWid).id ();
	if (!qc::AD_UpgradeFor (xWid) && QCPP_SEQ (dw, qstr::empty))
	{
		return xNow;
	}
	int vr = qc::AD_VRModelName (xWid).id ();
	float t1 = QCPP_SNE (vr, qstr::empty);
	if (QCPP_SEQ (xNow, vr) && t1)
	{
		// (a loaded game's)
		qc::AD_EnsureVRModel (Str (vr));
	}
	// (a Dwell weapon's: its model precached again, a loaded game's)
	int want = qc::AD_WeaponModel (xWid, xFlags, xInst).id ();
	bool t0 = QCPP_SEQ (xNow, want);
	if (!t0)
	{
		float t2 = QCPP_SNE (xNow, dw);
		t1 = (QCPP_SNE (xNow, vr) && t2) && QCPP_SNE (xNow, qc::WeaponIdToModel (xWid, xFlags));
	}
	if (t0 || t1)
	{
		return xNow;
	}
	return Str (want);
}

// vr_ad_bridge.qc:1100
void AD_SyncWeaponModels (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SyncWeaponModels);
	p.set (&qfields::weaponmodel,
	       qc::AD_SyncModel (E (p)->weapon, E (p)->weaponflags, E (p)->weaponinst, E (p)->weaponmodel));
	p.set (&qfields::weaponmodel2,
	       qc::AD_SyncModel (E (p)->weapon2, E (p)->weaponflags2, E (p)->weaponinst2, E (p)->weaponmodel2));
	p.set (&qfields::holsterweaponmodel0,
	       qc::AD_SyncModel (E (p)->holsterweapon0,
	                         E (p)->holsterweaponflags0,
	                         E (p)->holsterweaponinst0,
	                         E (p)->holsterweaponmodel0));
	p.set (&qfields::holsterweaponmodel1,
	       qc::AD_SyncModel (E (p)->holsterweapon1,
	                         E (p)->holsterweaponflags1,
	                         E (p)->holsterweaponinst1,
	                         E (p)->holsterweaponmodel1));
	p.set (&qfields::holsterweaponmodel2,
	       qc::AD_SyncModel (E (p)->holsterweapon2,
	                         E (p)->holsterweaponflags2,
	                         E (p)->holsterweaponinst2,
	                         E (p)->holsterweaponmodel2));
	p.set (&qfields::holsterweaponmodel3,
	       qc::AD_SyncModel (E (p)->holsterweapon3,
	                         E (p)->holsterweaponflags3,
	                         E (p)->holsterweaponinst3,
	                         E (p)->holsterweaponmodel3));
	p.set (&qfields::holsterweaponmodel4,
	       qc::AD_SyncModel (E (p)->holsterweapon4,
	                         E (p)->holsterweaponflags4,
	                         E (p)->holsterweaponinst4,
	                         E (p)->holsterweaponmodel4));
	p.set (&qfields::holsterweaponmodel5,
	       qc::AD_SyncModel (E (p)->holsterweapon5,
	                         E (p)->holsterweaponflags5,
	                         E (p)->holsterweaponinst5,
	                         E (p)->holsterweaponmodel5));
}

// vr_ad_bridge.qc:1113
void AD_UpgradeGiven (Ent self, Ent xPickup, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeGiven);
	int inst = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	if ((!E (xPickup)->vr_ad_upgrade) || (inst == G->world.ofs ()))
	{
		return;
	}
	Ent (inst).set (&qfields::wi_adup, (float)((int)E (inst)->wi_adup | (int)E (xPickup)->vr_ad_upgrade));
	// (an AD upgrade, no longer Dwell's weapon: one or the other)
	Ent (inst).set (&qfields::wi_dwvar, 0.0f);
	// (nor the variant he owned of its kind: the newest wins)
	qc::WeaponInst_Disown (p, (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand)));
	qc::WeaponInst_IdentChanged (p.ofs (), inst); // (weaponident: an explicit event, the upgrade onto the weapon in hand)
	qc::WeaponInst_Remember (p.ofs (),
	                         (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand)),
	                         inst);
	if (((((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == WID_SUPER_SHOTGUN) &&
	     qc::AD_Widowmaker (self, Ent (inst))) &&
	    E (p)->ishuman && qc::VRIsWeaponReloadingEnabledForInst (p, WID_SUPER_SHOTGUN, Ent (inst)))
	{
		qc::VRSetEntWeaponClip (p, xHand, qc::VR_ClipSizeOf (self, WID_SUPER_SHOTGUN, Ent (inst)));
	}
	float t8 = qc::VRGetEntWeaponClip (p, xHand);
	float over = t8 - qc::VR_ClipSizeIn (p, xHand);
	if ((((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == WID_LIGHTNING) &&
	    (over > 0.0f))
	{
		qc::VRSetEntWeaponClip (p, xHand, qc::VRGetEntWeaponClip (p, xHand) - over);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId (p, qk::AID_CELLS, over);
	}
	int t92 = qc::WeaponIdToWeaponName (
	              (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand)))
	              .id ();
	bi::dprint (bi::sprintf (qstr::vr_s_the_s_in_hand, E (xPickup)->netname.bits (), QF (t92), xHand, E (inst)->wi_uid));
}

// vr_ad_bridge.qc:1143
float AD_UpgradeCode (Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeCode);
	if (xInst == G->world)
	{
		return 0.0f;
	}
	float t0 = ((float)((int)E (xInst)->wi_adup & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f ? 1.0f : 0.0f) +
	           ((float)((int)E (xInst)->wi_adup & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f ? 2.0f : 0.0f);
	return t0 + ((float)((int)E (xInst)->wi_adup & (int)qk::ad_IT_UPGRADE_LG) != 0.0f ? 4.0f : 0.0f);
}

// vr_ad_bridge.qc:1149
void AD_UpgradeDecode (Ent xInst, float xCode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeDecode);
	if (xInst == G->world)
	{
		return;
	}
	float t0 = (float)((int)((float)((int)xCode & (int)1.0f) != 0.0f ? qk::ad_IT_UPGRADE_AXE : 0.0f) |
	                   (int)((float)((int)xCode & (int)2.0f) != 0.0f ? qk::ad_IT_UPGRADE_SSG : 0.0f));
	xInst.set (&qfields::wi_adup,
	           (float)((int)t0 | (int)((float)((int)xCode & (int)4.0f) != 0.0f ? qk::ad_IT_UPGRADE_LG : 0.0f)));
}

// vr_ad_bridge.qc:1156
Ent AD_CarriedInst (Ent p, float i)
{
	const FnFrame frame (fnum::AD_CarriedInst);
	if (i == 0.0f)
	{
		return E (p)->weaponinst;
	}
	if (i == 1.0f)
	{
		return E (p)->weaponinst2;
	}
	if (i == 2.0f)
	{
		return E (p)->holsterweaponinst0;
	}
	if (i == 3.0f)
	{
		return E (p)->holsterweaponinst1;
	}
	if (i == 4.0f)
	{
		return E (p)->holsterweaponinst2;
	}
	if (i == 5.0f)
	{
		return E (p)->holsterweaponinst3;
	}
	if (i == 6.0f)
	{
		return E (p)->holsterweaponinst4;
	}
	return E (p)->holsterweaponinst5;
}

// vr_ad_bridge.qc:1169
float AD_PackWeaponUpgrades (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PackWeaponUpgrades);
	float packed = 0.0f;
	float k = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		packed = packed + (qc::AD_UpgradeCode (Ent (QI (qc::AD_CarriedInst (p, i).bits ()))) * k);
		k = k * 8.0f;
		i = i + 1.0f;
	}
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
	I (l_wids) = QCPP_LOAD (I (l_p), fld::weapon);
	I (l_wids + 1) = QCPP_LOAD (I (l_p), fld::weapon2);
	I (l_wids + 2) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
	I (l_wids + 3) = QCPP_LOAD (I (l_p), fld::holsterweapon1);
	I (l_wids + 4) = QCPP_LOAD (I (l_p), fld::holsterweapon2);
	I (l_wids + 5) = QCPP_LOAD (I (l_p), fld::holsterweapon3);
	I (l_wids + 6) = QCPP_LOAD (I (l_p), fld::holsterweapon4);
	I (l_wids + 7) = QCPP_LOAD (I (l_p), fld::holsterweapon5);
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8685) = F (l_i) < 8.0f;
		if (!I (l_locked_8685))
			break;
		F (g::parm0) = F (l_xPacked) / 8.0f;
		QCPP_BUILTIN (617881, 1, 33); // floor
		F (l_locked_8685) = F (l_return) * 8.0f;
		F (l_code) = F (l_xPacked) - F (l_locked_8685);
		F (g::parm0) = F (l_xPacked) / 8.0f;
		QCPP_BUILTIN (617885, 1, 33); // floor
		I (l_xPacked) = I (l_return);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_i);
		QCPP_CALL (617889, 2, game::entry<qc::AD_CarriedInst>);
		I (l_inst) = I (l_return);
		I (g::parm0) = I (l_inst);
		I (g::parm1) = I (l_code);
		QCPP_CALL (617893, 2, game::entry<qc::AD_UpgradeDecode>);
		F (l_locked_8685) = I (l_inst) != I (g::world);
		if (I (l_locked_8685))
		{
			I (l_locked_8685) = QCPP_LOAD (I (l_inst), fld::wi_adup);
			I (g::parm0) = I (l_i);
			I (OFS_RETURN) = I (l_wids + game::arrayIndex (F (OFS_PARM0), 8));
			I (g::parm0) = I (l_return);
			QCPP_CALL (617900, 1, game::entry<qc::AD_UpgradeFor>);
			F (l_locked_8685) = (float)((int)F (l_locked_8685) & (int)F (l_return));
			I (86550) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 617902);
			QCPP_STOREP (I (86550), I (l_locked_8685));
		}
		F (l_i) = F (l_i) + 1.0f;
	}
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
	if (!I (l_mine))
	{
		QCPP_RETURN (0, 617910);
		return;
	}
	I (l_wids) = QCPP_LOAD (I (l_p), fld::weapon);
	I (l_wids + 1) = QCPP_LOAD (I (l_p), fld::weapon2);
	I (l_wids + 2) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
	I (l_wids + 3) = QCPP_LOAD (I (l_p), fld::holsterweapon1);
	I (l_wids + 4) = QCPP_LOAD (I (l_p), fld::holsterweapon2);
	I (l_wids + 5) = QCPP_LOAD (I (l_p), fld::holsterweapon3);
	I (l_wids + 6) = QCPP_LOAD (I (l_p), fld::holsterweapon4);
	I (l_wids + 7) = QCPP_LOAD (I (l_p), fld::holsterweapon5);
	F (l_i) = 0.0f;
	for (;;)
	{
		F (l_locked_8685) = F (l_i) < 8.0f;
		if (!I (l_locked_8685))
			break;
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_i);
		QCPP_CALL (617924, 2, game::entry<qc::AD_CarriedInst>);
		I (l_inst) = I (l_return);
		F (l_locked_8685) = I (l_inst) != I (g::world);
		if (I (l_locked_8685))
		{
			I (l_locked_8685) = QCPP_LOAD (I (l_inst), fld::wi_adup);
			I (g::parm0) = I (l_i);
			I (OFS_RETURN) = I (l_wids + game::arrayIndex (F (OFS_PARM0), 8));
			I (g::parm0) = I (l_return);
			QCPP_CALL (617932, 1, game::entry<qc::AD_UpgradeFor>);
			F (86550) = (float)((int)F (l_mine) & (int)F (l_return));
			F (l_locked_8685) = (float)((int)F (l_locked_8685) | (int)F (86550));
			I (86550) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 617935);
			QCPP_STOREP (I (86550), I (l_locked_8685));
		}
		F (l_i) = F (l_i) + 1.0f;
	}
	I (l_locked_8685) = QCPP_LOAD (I (l_p), fld::ad_moditems);
	F (l_locked_8685) = F (l_locked_8685) - F (l_mine);
	I (86550) = QCPP_ADDRESS (I (l_p), fld::ad_moditems, 617941);
	QCPP_STOREP (I (86550), I (l_locked_8685));
	I (g::parm0) = PR_SetEngineString (
	    "VR: AD's upgrades %g (the player's, an older game's) put on his weapons of their kinds\n");
	I (g::parm1) = I (l_mine);
	QCPP_BUILTIN (617945, 2, 65); // sprintf
	I (g::parm0) = I (l_return);
	QCPP_BUILTIN (617947, 1, 22); // dprint
	// (weaponident: an explicit migration, the player's AD upgrades onto his carried records: the guard takes them as they are)
	qc::WeaponInst_OwnedSync (Ent (I (l_p)), 0.0f);
	QCPP_RETURN (0, 617948);
	return;
}

// vr_ad_bridge.qc:1224
float AD_HandUpgraded (Ent self, float xHand, float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HandUpgraded);
	return qc::AD_WeaponUpgraded (self, qc::VRGetEntWeaponInst (self, xHand), xBit);
}

// vr_ad_bridge.qc:1230
float AD_ShadowAxeIn (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeIn);
	float t0 = qc::AD_HandUpgraded (self, xHand, qk::ad_IT_UPGRADE_AXE);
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
	if (qc::AD_ShadowAxeIn (game::self (), xHand) != 0.0f)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_shadowaxe)) /
		       qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dmg_axe));
	}
	return 1.0f;
}

// vr_ad_bridge.qc:1246
void AD_AxeMark (float xHand, Ent xVictim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AxeMark);
	float ternary;
	if (qc::AD_ShadowAxeIn (game::self (), xHand) != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	xVictim.set (&qfields::ad_axhitme, ternary);
}

// vr_ad_bridge.qc:1253
float VR_AD_ShadowAxeHit (Ent self)
{
	const FnFrame frame (fnum::VR_AD_ShadowAxeHit);
	return self->ad_axhitme == 2.0f;
}

// vr_ad_bridge.qc:1260
float AD_CarriesUpgrade (Ent p, float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_CarriesUpgrade);
	if ((float)((int)E (p)->ad_moditems & (int)xBit) != 0.0f)
	{
		return 1.0f;
	}
	if (!QI ((float)((int)E (p)->flags & (int)qk::FL_CLIENT)))
	{
		return 0.0f;
	}
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		int inst = qc::AD_CarriedInst (p, i).ofs ();
		if (inst != G->world.ofs () && (float)((int)E (inst)->wi_adup & (int)xBit))
		{
			return 1.0f;
		}
		i = i + 1.0f;
	}
	return 0.0f;
}

// vr_ad_bridge.qc:1281
float VR_AD_HasUpgrade (Ent p, float xBit)
{
	const FnFrame frame (fnum::VR_AD_HasUpgrade);
	return qc::AD_CarriesUpgrade (p, xBit);
}

// vr_ad_bridge.qc:1290
void AD_ShadowAxeChop (float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeChop);
	const Ent self = game::self ();
	glm::vec3 v0, v1;
	float t5 = self->weapon2 * (xHand == qk::cVR_OffHand);
	if ((((self->weapon * (xHand != qk::cVR_OffHand)) + t5) != WID_AXE) || !qc::AD_ShadowAxeIn (self, xHand) ||
	    (E (b)->mh_n <= 0.0f))
	{
		return;
	}
	int body = bi::find (G->world, fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
	while (frame.turn () && body)
	{
		int next = bi::find (Ent (body), fld::ad_bodyonflr, Str (G->ad_MON_ONFLR)).ofs ();
		glm::vec3 lo = (E (body)->origin + E (body)->mins) - glm::vec3 (12.0f, 12.0f, 28.0f);
		glm::vec3 hi = (E (body)->origin + E (body)->maxs) + glm::vec3 (12.0f, 12.0f, 12.0f);
		float hit = 0.0f;
		float i = 0.0f;
		while (frame.turn () && (i < E (b)->mh_n) && (!hit))
		{
			float t4 = i * 3.0f;
			v0.x = F (g::mh_pp + game::arrayIndex (t4, 27));
			v0.y = F (g::mh_pp + game::arrayIndex (t4 + 1.0f, 27));
			v0.z = F (g::mh_pp + game::arrayIndex (t4 + 2.0f, 27));
			t4 = i * 3.0f;
			v1.x = F (g::mh_cp + game::arrayIndex (t4, 27));
			v1.y = F (g::mh_cp + game::arrayIndex (t4 + 1.0f, 27));
			v1.z = F (g::mh_cp + game::arrayIndex (t4 + 2.0f, 27));
			hit = qc::VR_SegmentBox (QCPP_LOADV3 (b, QI (v0.x)), QCPP_LOADV3 (b, QI (v1.x)), lo, hi) >= 0.0f;
			i = i + 1.0f;
		}
		if (hit != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::vr_the_shadow_axe_chops_s, E (body)->classname.bits ()));
			// (AD's: closer to the floor)
			Ent (body).set (&qfields::origin, E (body)->origin - glm::vec3 (0.0f, 0.0f, 16.0f));
			qc::ad_monster_flrbody_gib (Ent (body), qk::ad_DAMAGE_PLAYAXE2);
			qc::VRMeleeHapticByHand (self, xHand);
		}
		body = next;
	}
}

// vr_ad_bridge.qc:1323
void AD_FireWidowmaker (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_FireWidowmaker);
	float t3 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	float t92 = qbi::max_ (0.0f, qbi::min_ (4.0f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_shot_volume)));
	qc::sound (G->self, t3, qstr::vr_widowmaker_shot_wav, t92, qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 618138, -3.0f);
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_SHELLS, 1.0f);
	G->vr_pellet_damage = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_widowmaker));
	// (head pops)
	G->vr_decap_weapon = qk::QVR_DECAP_SSG;
	float t2 = qbi::max_ (1.0f, qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_shot_pellets)));
	qc::FireBullets (xHand, t2, qc::VRGetWeaponFireRotFwd (game::self (), xHand), glm::vec3 (0.0450000018f, 0.0299999993f, 0.0f));
	G->vr_decap_weapon = 0.0f;
	G->vr_pellet_damage = 0.0f;
	// (its drawn kick and muzzle flash: vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 75.0f, 0.899999976f);
	bi::ejectcasings (xHand, qk::QVR_CASING_SHOTGUNSHELL, 1.0f, 0.119999997f, 0.0f);
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		float t4 = bi::vtos ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		                     (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)))
		               .bits ();
		bi::dprint (bi::sprintf (qstr::widowmaker_hand_g_fired_from_s, xHand, t4, qc::VRGetEntWeaponClip (G->self, xHand)));
	}
}

// vr_ad_bridge.qc:1350
float AD_Widowmaker (Ent self, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Widowmaker);
	if (xInst != G->world && E (xInst)->wi_dwvar == qk::DW_VAR_ROTARY)
	{
		return 1.0f;
	}
	return qc::AD_WeaponUpgraded (self, xInst, qk::ad_IT_UPGRADE_SSG);
}

// vr_ad_bridge.qc:1366
float AD_WidowmakerSpin (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerSpin);
	float ternary;
	if (xHand == qk::cVR_OffHand)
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
	return (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_spin) <= 0.0f) || (qc::AD_WidowmakerSpin (self, xHand) >= 1.0f);
}

// vr_ad_bridge.qc:1376
void AD_WidowmakerSpinFrame (Ent self, float xHand, float xTrigger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerSpinFrame);
	float last = xHand == qk::cVR_OffHand ? self->vr_ad_wspin_t1 : self->vr_ad_wspin_t0;
	float spin = qc::AD_WidowmakerSpin (self, xHand);
	float dt = qbi::min_ (0.100000001f, qbi::max_ (0.0f, G->time - last));
	if (qc::AD_WidowmakerIn (self, self, xHand) != 0.0f)
	{
		if (xTrigger != 0.0f)
		{
			spin = qbi::min_ (1.0f,
			                  spin + (dt / qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_spinup))));
		}
		else
		{
			spin = qbi::max_ (0.0f,
			                  spin - (dt / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_spindown))));
		}
	}
	else
	{
		spin = 0.0f;
	}
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::vr_ad_wspin1, spin);
		self.set (&qfields::vr_ad_wspin_t1, G->time);
		return;
	}
	self.set (&qfields::vr_ad_wspin0, spin);
	self.set (&qfields::vr_ad_wspin_t0, G->time);
}

// vr_ad_bridge.qc:1409
void AD_WidowmakerSpinHook (Ent self, float xHand, float xTrigger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerSpinHook);
	if (!QI (G->vr_ad_wspin_test))
	{
		qc::AD_WidowmakerSpinFrame (self, xHand, xTrigger);
	}
}

// vr_ad_bridge.qc:1418
float AD_WidowmakerIn (Ent self, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowmakerIn);
	// return VRGetEntWeapon(p, xHand) == WID_SUPER_SHOTGUN && AD_Widowmaker(VRGetEntWeaponInst(p, xHand));
	return (((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 5.0f) &&
	       qc::AD_Widowmaker (self, Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ())));
}

// vr_ad_bridge.qc:1424
float AD_PlasmaGunInst (Ent self, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaGunInst);
	return qc::AD_WeaponUpgraded (self, xInst, qk::ad_IT_UPGRADE_LG);
}

// vr_ad_bridge.qc:1430
float AD_PlasmaGun (Ent self, float xHand, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaGun);
	return qc::AD_HandUpgraded (self, xHand, qk::ad_IT_UPGRADE_LG) &&
	       !(float)((int)xFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
}

// vr_ad_bridge.qc:1437
Str AD_PlasmaFireSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaFireSound);
	int ternary;
	if (qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f)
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
	if (qc::getCurrentAmmoOrClip (self, xHand) < 1.0f)
	{
		return;
	}
	if (self->waterlevel > 1.0f)
	{
		qc::sound (self,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           Str (G->ad_SOUND_MISFIRE),
		           1.0f,
		           qk::ATTN_NORM);
		return;
	}
	float t5 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
	qc::sound (self, t5, qc::AD_PlasmaFireSound (), 1.0f, qk::ATTN_NORM);
	QSETF (self, fld::punchangle_x, 618378, -2.0f);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_CELLS, 1.0f);
	// (Weapon Damage's, unless the map sets its own: AD's worldspawn key)
	if (qc::ad_CheckZeroVector (E (G->world)->ad_plasmagun_dmg) != 0.0f)
	{
		G->ad_map_plasmagundmg.x = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_plasmagun));
		G->ad_map_plasmagundmg.y = 0.0f;
		G->ad_map_plasmagundmg.z = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dmg_ad_plasmagun_splash));
	}
	glm::vec3 v4 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	glm::vec3 v3 = qc::VRGetWeaponFireRotFwd (self, xHand);
	qc::ad_launch_plasma (self, v4, v3, qk::ad_CT_PLAYER, qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_ad_plasmagun_speed)));
	qc::VR_DamageCredit_FromHand (G->ad_newmis, self, xHand);
	G->ad_plasma_shots = G->ad_plasma_shots + 1.0f;
	glm::vec3 v7 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	bi::particle2 (v7, qc::VRGetWeaponFireRotFwd (self, xHand) * 40.0f, qk::QVR_PARTICLE_PRESET_CONTACTSPARKS, 5.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.300000012f, 60.0f, 0.699999988f);
}

// vr_ad_bridge.qc:1476
float VR_AD_WeaponTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_WeaponTouch);
	if ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::vr_ad_s_own_s_pickup, self->classname.bits ()));
		return 1.0f;
	}
	return 0.0f;
}

// vr_ad_bridge.qc:1489
float AD_UpgradeGate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeGate);
	if (!QI (qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ())))
	{
		bi::remove (self);
		return 0.0f;
	}
	if (!QI (qc::AD_Rules ()))
	{
		qc::AD_WeaponsOnDemand ();
	}
	return 1.0f;
}

// vr_ad_bridge.qc:1505
void AD_UpgradeItem (Ent self, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeItem);
	if (!QI (qc::AD_UpgradeGate (self)))
	{
		return;
	}
	// float wid = AD_UPGRADES[xRow].wid;
	float wid = F (g::AD_UPGRADES_ + game::arrayIndex (xRow * 7.0f, 21));
	// self.classname = AD_UPGRADES[xRow].classname; // (weapon_touch reads the weapon from it)
	self.set (&qfields::classname, game::Str (I (g::AD_UPGRADES_ + game::arrayIndex ((xRow * 7.0f) + 4.0f, 21))));
	// impl_weapon_item(AD_UPGRADES[xRow].pickup, wid);
	qc::impl_weapon_item (self, Str (QI (F (g::AD_UPGRADES_ + game::arrayIndex ((xRow * 7.0f) + 3.0f, 21)))), wid);
	// self.vr_ad_upgrade = AD_UPGRADES[xRow].upgrade;
	int t90 = I (g::AD_UPGRADES_ + game::arrayIndex ((xRow * 7.0f) + 1.0f, 21));
	self.set (&qfields::vr_ad_upgrade, QF (t90));
	// self.netname = AD_UPGRADES[xRow].name;
	self.set (&qfields::netname, game::Str (I (g::AD_UPGRADES_ + game::arrayIndex ((xRow * 7.0f) + 5.0f, 21))));
	// (drawn as the weapon: vr_pickup_prop_models) the upgraded weapon's own model
	if (self->vr_pickup_spin && G->vr_ad_data)
	{
		// setmodel(self, AD_UPGRADES[xRow].vrmodel);
		bi::setmodel (self, Str (I (g::AD_UPGRADES_ + game::arrayIndex ((xRow * 7.0f) + 2.0f, 21))));
		qc::VR_WeaponPickup_Centre (self);
	}
}

/*QUAKED weapon_upgrade_axe (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' Shadow Axe, in its maps (vr_ad_bridge.qc): the axe, and every axe you hold hits as AD's (35 for 20).
*/
// vr_ad_bridge.qc:1527
void weapon_upgrade_axe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_upgrade_axe);
	qc::AD_UpgradeItem (self, qc::AD_UpgradeRow (WID_AXE));
	if (!QI (self->vr_pickup_spin))
	{
		// (AD's Shadow Axe skin, of its pickup model)
		self.set (&qfields::skin, 4.0f);
	}
}

/*QUAKED weapon_hammer (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' name for its Shadow Axe (weapon_upgrade_axe), in its maps.
*/
// vr_ad_bridge.qc:1539
void weapon_hammer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_hammer);
	qc::weapon_upgrade_axe (self);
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
	qc::AD_UpgradeItem (self, qc::AD_UpgradeRow (WID_SUPER_SHOTGUN));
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
	qc::AD_UpgradeItem (self, qc::AD_UpgradeRow (WID_LIGHTNING));
}

/*QUAKED weapon_plasmagun (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' name for its Plasma Gun (weapon_upgrade_lg), in its maps.
*/
// vr_ad_bridge.qc:1565
void weapon_plasmagun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_plasmagun);
	qc::weapon_upgrade_lg (game::self ());
}

// vr_ad_bridge.qc:1572
void AD_UpgradeProp (Ent self, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradeProp);
	if (!QI (qc::AD_UpgradeGate (self)))
	{
		return;
	}
	self.set (&qfields::classname, qstr::func_weapon_grabbable);
	self.set (&qfields::weapon, xWid);
	G->vr_grab_adup = qc::AD_UpgradeFor (xWid);
	qc::func_weapon_grabbable (self);
	G->vr_grab_adup = 0.0f;
}

// vr_ad_bridge.qc:1585
void toolgun_upgrade_axe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_upgrade_axe);
	qc::AD_UpgradeProp (self, WID_AXE);
}

// vr_ad_bridge.qc:1586
void toolgun_upgrade_ssg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_upgrade_ssg);
	qc::AD_UpgradeProp (self, WID_SUPER_SHOTGUN);
}

// vr_ad_bridge.qc:1587
void toolgun_upgrade_lg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_upgrade_lg);
	qc::AD_UpgradeProp (self, WID_LIGHTNING);
}

/*QUAKED weapon_upgrade_ghook (0 .5 .8) (-16 -16 0) (16 16 56)
Arcane Dimensions' grappling hook: Quake VR's is the player's own (Movement > Grappling Hook); nothing to pick up.
*/
// vr_ad_bridge.qc:1593
void weapon_upgrade_ghook (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_upgrade_ghook);
	bi::remove (self);
}

// vr_ad_bridge.qc:1601
void VR_AD_PelletPrepare (Ent pellet)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PelletPrepare);
	pellet.set (&qfields::vr_ad_impactdir, qbi::normalize (E (pellet)->velocity));
}

// vr_ad_bridge.qc:1606
void VR_AD_PelletLaunch (Ent pellet)
{
	const FnFrame frame (fnum::VR_AD_PelletLaunch);
	pellet.set (&qfields::vr_ad_launchfrom, E (pellet)->origin);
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
	if (E (pellet)->ad_classtype == 4000.0f || E (pellet)->ad_classtype == 4010.0f)
	{
		stopped = qc::VR_AGS_Blocks (G->world, from, to, hit, -1.0f) != 0.0f;
	}
	else
	{
		constexpr float basicShare = 4.0f / 5.0f; // (FireBulletsImpl's, for the shotgun)
		const bool basic = E (pellet)->vr_ad_shotweapon == 4.0f; // (QVR_DECAP_SHOTGUN)
		const float damage = 4.0f * qc::VR_AD_PelletDamage (pellet) * (basic ? basicShare : 1.0f);
		G->trace_ent = hit;
		G->trace_fraction = 0.5f; // (it ends on `hit`)
		stopped = qc::VR_AGS_Shot (E (pellet)->owner, from, to, dir, damage, 0.0f) != 0.0f; // (QVR_AGS_PELLET)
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
	float ternary, ternary_77502;
	float limbs = bi::ragdolllimbs (e, 2.0f);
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
	float ternary, ternary_77505, ternary_77507, ternary_77508;
	if (G->vr_decap_limb >= 0.0f)
	{
		ternary = G->cvarh_vr_limbs_chance_scale;
	}
	else
	{
		ternary = G->cvarh_vr_decap_chance_scale;
	}
	float scale = qbi::max_ (0.0f, qbi::cvar_hget (ternary));
	float now = qbi::min_ (1.0f, G->vr_decap_chance * scale);
	if (E (victim)->vr_ad_popserial == serial)
	{
		ternary_77505 = E (victim)->vr_ad_popchance;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	float before = ternary_77505;
	if (before >= 1.0f)
	{
		ternary_77507 = 0.0f;
	}
	else
	{
		ternary_77507 = qbi::max_ (0.0f, (now - before) / (1.0f - before));
	}
	float q = ternary_77507;
	if (scale > 0.0f)
	{
		ternary_77508 = q / scale;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	G->vr_decap_chance = ternary_77508;
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::adshots_pop_blast_g_chance_3f, serial, now, before, q));
	}
	return now;
}

// vr_ad_bridge.qc:1648
void VR_AD_PelletHit (Ent victim, Ent pellet, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PelletHit);
	int os = G->self.ofs ();
	glm::vec3 dir = E (pellet)->vr_ad_impactdir;
	float back = qbi::min_ (32.0f, qbi::vlen (E (pellet)->origin - E (pellet)->vr_ad_launchfrom));
	qc::VR_TouchTrace (game::self (), E (pellet)->origin - (dir * back), E (pellet)->origin + (dir * 32.0f));
	glm::vec3 at = G->trace_ent == victim ? G->trace_endpos : E (pellet)->origin;
	float part = qc::PositionalDamage (game::self (), victim, at, dir);
	damage = damage * qc::PositionalDamageFactor (part);
	damage = qc::VR_PelletHeavy (victim, damage, E (pellet)->vr_ad_heavymult, E (pellet)->vr_ad_heavyhealth);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, E (pellet)->vr_ad_shothand, at, dir);
	float serial = G->vr_sgib_blastserial;
	float weapon = G->vr_decap_weapon;
	float pellets = G->vr_decap_pellets;
	glm::vec3 src = G->vr_decap_src;
	if (E (pellet)->vr_ad_shotserial != 0.0f)
	{
		G->vr_sgib_blast = 1.0f;
		G->vr_sgib_blastserial = E (pellet)->vr_ad_shotserial;
		G->vr_decap_weapon = E (pellet)->vr_ad_shotweapon;
		G->vr_decap_pellets = E (pellet)->vr_ad_shotpellets;
		G->vr_decap_src = E (pellet)->vr_ad_shotfrom;
		qc::VR_Decap_Pellet (victim, damage, at, dir);
	}
	G->self = E (pellet)->owner;
	float blast = E (pellet)->vr_ad_shotserial;
	if (blast != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Decap_BlastArm (game::self (), victim);
	}
	float pop = blast && F (OFS_RETURN);
	float popnow = pop != 0.0f ? qc::VR_AD_PopTopUp (victim, blast) : 0.0f;
	float cuts = pop != 0.0f ? qc::VR_AD_Cuts (victim) : 0.0f;
	float justdied = (E (victim)->health <= 0.0f) && (E (victim)->vr_corpse != 2.0f) && !E (victim)->vr_corpse_dying &&
	                 ((G->time - E (victim)->vr_decap_died) < qk::VR_DECAP_DIED_LATE);
	G->vr_sgib_blast = 0.0f;
	G->self = Ent (os);
	float ours = G->vr_ad_ourdamage;
	// AD's touch already applied shell resistance; shared settings/hooks run once.
	G->vr_ad_ourdamage = 1.0f;
	qc::T_Damage (victim, pellet, E (pellet)->owner, damage);
	G->vr_ad_ourdamage = ours;
	float rolled = pop && (G->vr_decap_ent != victim);
	if ((pop && (!rolled)) && justdied && (E (victim)->vr_ad_popserial == blast))
	{
		rolled = 1.0f;
		G->vr_decap_ent = G->world;
		if (qc::VR_Decap_Roll (victim) != 0.0f)
		{
			if (G->vr_decap_limb >= 0.0f)
			{
				qc::VR_Limb_Cut (victim, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, 1.0f);
			}
			else
			{
				qc::VR_Decap_Cut (victim, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how);
			}
		}
	}
	if (rolled != 0.0f)
	{
		float same = E (victim)->vr_ad_popserial == blast;
		victim.set (&qfields::vr_ad_popchance, qbi::max_ (popnow, same != 0.0f ? E (victim)->vr_ad_popchance : 0.0f));
		victim.set (&qfields::vr_ad_popped, float ((same && E (victim)->vr_ad_popped) || qc::VR_AD_Cuts (victim) != cuts));
		victim.set (&qfields::vr_ad_popserial, blast);
	}
	if (pop != 0.0f)
	{
		qc::VR_Decap_After (victim);
	}
	if (((blast && (E (victim)->vr_ad_popserial == blast)) && E (victim)->vr_ad_popped) && E (victim)->health < -1.0f)
	{
		victim.set (&qfields::health, -1.0f);
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::bprint (
		    bi::sprintf (qstr::adshots_pellet_s_part_g_damage, E (victim)->classname.bits (), part, damage, pop, at));
	}
	G->vr_sgib_blastserial = serial;
	G->vr_decap_weapon = weapon;
	G->vr_decap_pellets = pellets;
	G->vr_decap_src = src;
	qc::VR_Hit_End ();
}

// vr_ad_bridge.qc:1721
void VR_AD_RocketBoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_RocketBoom);
	qc::VR_GrenShot_Spent (G->self);
	int oo = G->other.ofs ();
	G->other = G->world;
	qc::ad_Touch_Missile ();
	G->other = Ent (oo);
}

// vr_ad_bridge.qc:1729
void VR_AD_Ordnance (Ent missile)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Ordnance);
	if (E (missile)->ad_classtype == qk::ad_CT_PROJ_GLMON || E (missile)->ad_classtype == qk::ad_CT_PROJ_GL)
	{
		glm::vec3 boxlo = E (missile)->mins;
		glm::vec3 boxhi = E (missile)->maxs;
		bi::setmodel (missile, qstr::progs_grenade_mdl);
		bi::setsize (missile, boxlo, boxhi);
		qc::VR_Grenade_Make (missile,
		                     game::Fn (fnum::ad_Explode_Grenade),
		                     qbi::max_ (0.0f, E (missile)->nextthink - G->time),
		                     float ((float)((int)E (E (missile)->owner)->flags & (int)qk::FL_CLIENT) != 0.0f));
		return;
	}
	if (E (missile)->ad_classtype == qk::ad_CT_PROJ_ARMY || E (missile)->ad_classtype == qk::ad_CT_PROJ_ROCKET)
	{
		missile.set (&qfields::vr_ammo_boom, game::Fn (fnum::VR_AD_RocketBoom));
		qc::VR_GrenShot_Make (missile);
	}
}

// vr_ad_bridge.qc:1751
float VR_AD_PelletSpeed (Ent shooter, float speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_PelletSpeed);
	// Scale pellets and their tracers together, including speed variation, after either firing path.
	speed *= qc::projectile::pelletScale;
	return speed * ((float)((int)E (shooter)->flags & (int)qk::FL_MONSTER) != 0.0f
	                    ? qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_enemy_pellet_speed))
	                    : 1.0f);
}

// vr_ad_bridge.qc:1758
Str AD_AmmoModel (float ammo, float big, Str fallback)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AmmoModel);
	int ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507;
	if (!QI (qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_ammo_models))))
	{
		return fallback;
	}
	int chosen = fallback.id ();
	if (ammo == qk::AID_SHELLS)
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
	}
	else if (ammo == qk::AID_NAILS)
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
	}
	else if (ammo == qk::AID_ROCKETS)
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
	}
	else if (ammo == qk::AID_CELLS)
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
	if (bi::fileexists (Str (chosen)) != 0.0f)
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
	if (QCPP_SEQ (self->model, qstr::empty) || QCPP_SNE (bi::substring (self->model, 0.0f, 11.0f).id (), qstr::progs_ammo))
	{
		return;
	}
	// (vector builtin results kept apart)
	glm::vec3 lo = bi::modelbounds (self, 0.0f);
	glm::vec3 hi = bi::modelbounds (self, 1.0f);
	bi::setsize (self, lo, hi);
	if (!QI (qc::AD_Rules ()))
	{
		bi::setorigin (self, self->origin + (xSize * 0.5f));
	}
	if (self->ad_frame_box == -1.0f)
	{
		self.set (&qfields::frame, qbi::rint (1.0f + (qbi::random () * 6.0f)));
		return;
	}
	if (self->ad_frame_box > 7.0f)
	{
		self.set (&qfields::frame, 1.0f);
		return;
	}
	self.set (&qfields::frame, qbi::max_ (0.0f, self->ad_frame_box));
}

// vr_ad_bridge.qc:1792
void VR_AD_ShaftBlocked (Ent xBlocker)
{
	const FnFrame frame (fnum::VR_AD_ShaftBlocked);
	qc::VR_Shaft_Blocked (xBlocker);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
