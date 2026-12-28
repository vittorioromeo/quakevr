// vr_arena.cpp -- the game code of QuakeC's vr_arena.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "vr/vr_ownvolume_wire.hpp" // (the sounds each player has a volume of his own for)
#include "decls/vr_arena.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "vr_armedkinds.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_arena.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "../vr/tunables/vr_tunables_misc_a.hpp"

namespace
{
namespace g
{
constexpr int VR_WAVE_KINDS_ = 38256;
constexpr int AR_RING_DIRS_ = 39077;
constexpr int AR_ASIDE_DIRS_ = 39102;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ar_slot = 4240;
constexpr int ar_tier = 4242;
constexpr int ar_drop = 4246;
constexpr int ar_expiring = 4249;
constexpr int ar_expire = 4250;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WaveKind_ByName = 20525;
constexpr int VR_ARENA_On = 20526;
constexpr int VR_ARENA_Mod = 20527;
constexpr int VR_ARENA_SkillLevel = 20528;
constexpr int VR_ARENA_Skill = 20529;
constexpr int VR_ARENA_SkillName = 20530;
constexpr int VR_ARENA_Opt_MaxAlive = 20531;
constexpr int VR_ARENA_Opt_WaveSize = 20532;
constexpr int VR_ARENA_Opt_AliveMax = 20533;
constexpr int VR_ARENA_Opt_AliveGrow = 20534;
constexpr int VR_ARENA_Opt_Burst = 20535;
constexpr int VR_ARENA_Opt_Gap = 20536;
constexpr int VR_ARENA_Opt_Rest = 20537;
constexpr int VR_ARENA_Opt_Countdown = 20538;
constexpr int VR_ARENA_Opt_BossEvery = 20539;
constexpr int VR_ARENA_Opt_BossHealth = 20540;
constexpr int VR_ARENA_Opt_Medkits = 20541;
constexpr int VR_ARENA_Opt_ArmorEvery = 20542;
constexpr int VR_ARENA_Opt_ScoreKill = 20543;
constexpr int VR_ARENA_SkillCount = 20544;
constexpr int VR_ARENA_FieldCap = 20545;
constexpr int VR_ARENA_WaveCount = 20546;
constexpr int VR_ARENA_Pool = 20547;
constexpr int VR_ARENA_SpawnGap = 20548;
constexpr int VR_ARENA_SkillTime = 20549;
constexpr int VR_ARENA_SkillWhole = 20550;
constexpr int VR_ARENA_SkillSupply = 20551;
constexpr int VR_ARENA_SkillGap = 20552;
constexpr int VR_ARENA_SkillWorth = 20553;
constexpr int VR_ARENA_WaveAdj = 20554;
constexpr int VR_ARENA_EarlyUnarmed = 20555;
constexpr int VR_ARENA_BossEvery = 20556;
constexpr int VR_ARENA_BossTwice = 20557;
constexpr int VR_ARENA_BossHealth = 20558;
constexpr int VR_ARENA_TierOf = 20559;
constexpr int VR_ARENA_KillScore = 20560;
constexpr int VR_ARENA_WaveBonus = 20561;
constexpr int VR_ARENA_MedkitCount = 20562;
constexpr int VR_ARENA_ArmourKind = 20563;
constexpr int VR_ARENA_SeedWaves = 20564;
constexpr int VR_ARENA_Rand = 20565;
constexpr int VR_ARENA_WeaponTier = 20566;
constexpr int VR_ARENA_PickTierGun = 20567;
constexpr int VR_ARENA_PickBossGun = 20568;
constexpr int VR_ARENA_GunRowIs = 20569;
constexpr int VR_ARENA_GunRowSet = 20570;
constexpr int VR_ARENA_GunWid = 20571;
constexpr int VR_ARENA_GunFrom = 20572;
constexpr int VR_ARENA_GunTier = 20573;
constexpr int VR_ARENA_GunShare = 20574;
constexpr int VR_ARENA_GunName = 20575;
constexpr int VR_ARENA_GunRow = 20576;
constexpr int VR_ARENA_GunOk = 20577;
constexpr int VR_ARENA_GunDeal = 20578;
constexpr int VR_ARENA_GunEligible = 20579;
constexpr int VR_ARENA_GunPoolFrom = 20580;
constexpr int VR_ARENA_GunCarriers = 20581;
constexpr int VR_ARENA_GunWeight = 20582;
constexpr int VR_ARENA_PickGun = 20583;
constexpr int VR_ARENA_PickEarlyGun = 20584;
constexpr int VR_ARENA_IsBossWave = 20585;
constexpr int VR_ARENA_BossKind = 20586;
constexpr int VR_ARENA_ClassicKind = 20587;
constexpr int VR_ARENA_PlanAdd = 20588;
constexpr int VR_ARENA_ArmourSeed = 20589;
constexpr int VR_ARENA_Opt_ArmourScale = 20590;
constexpr int VR_ARENA_Opt_ArmourFrom = 20591;
constexpr int VR_ARENA_Opt_FoeArmour = 20592;
constexpr int VR_ARENA_ArmourFrom = 20593;
constexpr int VR_ARENA_ArmourChance = 20594;
constexpr int VR_ARENA_ArmourBest = 20595;
constexpr int VR_ARENA_ArmourPieces = 20596;
constexpr int VR_ARENA_ArmourRoll = 20597;
constexpr int VR_ARENA_PlanArmour = 20598;
constexpr int VR_ARENA_ArmourWorth = 20599;
constexpr int VR_ARENA_PlanFoes = 20600;
constexpr int VR_ARENA_PlanTrickle = 20601;
constexpr int VR_ARENA_Plan = 20602;
constexpr int VR_ARENA_ArmedRow = 20603;
constexpr int VR_ARENA_KindCount = 20604;
constexpr int VR_ARENA_KindName = 20605;
constexpr int VR_ARENA_PresetWave = 20606;
constexpr int VR_ARENA_WeaponCode = 20607;
constexpr int VR_ARENA_PresetEntry = 20608;
constexpr int VR_ARENA_PresetIsBossWave = 20609;
constexpr int VR_ARENA_PresetBossName = 20610;
constexpr int VR_ARENA_PresetCheck = 20611;
constexpr int VR_ARENA_PresetPlan = 20612;
constexpr int VR_ARENA_AnyPlayerUp = 20613;
constexpr int VR_ARENA_Show = 20614;
constexpr int VR_ARENA_ShowAll = 20615;
constexpr int VR_ARENA_PrintAll = 20616;
constexpr int VR_ARENA_MapSpot = 20617;
constexpr int VR_ARENA_SpotCount = 20618;
constexpr int VR_ARENA_SpawnSpot = 20619;
constexpr int VR_ARENA_RingDir = 20620;
constexpr int VR_ARENA_Aside = 20621;
constexpr int VR_ARENA_Tfog = 20622;
constexpr int VR_ARENA_Blocks = 20623;
constexpr int VR_ARENA_BoxBlocker = 20624;
constexpr int VR_ARENA_FoeBoxClear = 20625;
constexpr int VR_ARENA_ScanSpawn = 20626;
constexpr int VR_ARENA_PlaceTaken = 20627;
constexpr int VR_ARENA_ItemSpot = 20628;
constexpr int VR_ARENA_HasFloor = 20629;
constexpr int VR_ARENA_PlaceSeen = 20630;
constexpr int VR_ARENA_SpawnPlace = 20631;
constexpr int VR_ARENA_DropAside = 20632;
constexpr int VR_ARENA_FreeNear = 20633;
constexpr int VR_ARENA_DropPlace = 20634;
constexpr int VR_ARENA_ClassName = 20635;
constexpr int VR_ARENA_CallSpawn = 20636;
constexpr int VR_ARENA_ArmsHumanoid = 20637;
constexpr int VR_ARENA_SpawnMonster = 20638;
constexpr int VR_ARENA_PlainShard = 20639;
constexpr int VR_ARENA_SpawnDrop = 20640;
constexpr int VR_ARENA_Drops = 20641;
constexpr int VR_ARENA_CountAlive = 20642;
constexpr int VR_ARENA_XrayMark = 20643;
constexpr int VR_ARENA_HuntPlayer = 20644;
constexpr int VR_ARENA_MonsterDie = 20645;
constexpr int VR_ARENA_ClearField = 20646;
constexpr int VR_ARENA_Held = 20647;
constexpr int VR_ARENA_Spared = 20648;
constexpr int VR_ARENA_FadeNow = 20649;
constexpr int VR_ARENA_BodyLies = 20650;
constexpr int VR_ARENA_BodyRoom = 20651;
constexpr int VR_ARENA_BodyDown = 20652;
constexpr int VR_ARENA_DropsExpire = 20653;
constexpr int VR_ARENA_GunMost = 20654;
constexpr int VR_ARENA_Leftovers = 20655;
constexpr int VR_ARENA_BossMidway = 20656;
constexpr int VR_ARENA_EliteAt = 20657;
constexpr int VR_ARENA_SpawnNext = 20658;
constexpr int VR_ARENA_NextIsBoss = 20659;
constexpr int VR_ARENA_NextDue = 20660;
constexpr int VR_ARENA_WaveStart = 20661;
constexpr int VR_ARENA_RestTime = 20662;
constexpr int VR_ARENA_RestBegin = 20663;
constexpr int VR_ARENA_WaveClear = 20664;
constexpr int VR_ARENA_CountSound = 20665;
constexpr int VR_ARENA_BossName = 20666;
constexpr int VR_ARENA_CountThink = 20667;
constexpr int VR_ARENA_Between = 20668;
constexpr int VR_ARENA_CountStart = 20669;
constexpr int VR_ARENA_ManagerThink = 20670;
constexpr int VR_ARENA_RestartThink = 20671;
constexpr int VR_ARENA_StripPlayers = 20672;
constexpr int VR_ARENA_WorldSpawn = 20673;
constexpr int VR_ARENA_Frame = 20674;
constexpr int VR_ARENA_FastForward = 20675;
constexpr int info_arena_spawn = 20676;
constexpr int info_arena_item = 20677;
constexpr int FoundTarget = 629;
constexpr int SUB_Null = 879;
constexpr int play_teleport = 2650;
constexpr int MG3_armor_shard_touch = 2747;
constexpr int VR_ARK_HoldThink = 20714;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_boss_is_coming_nl_nl {72341}; // "A BOSS IS COMING\n\n%s\n"
constexpr game::StrImm a_death_knight {72332}; // "a death knight"
constexpr game::StrImm ad_knights_swords {72236}; // "AD knights' swords"
constexpr game::StrImm an_enforcer {72330}; // "an enforcer"
constexpr game::StrImm an_ogre {72331}; // "an ogre"
constexpr game::StrImm arena_armour_type_g_pieces_g {72298}; // "arena: armour type %g pieces %g on kind %g%s\n"
constexpr game::StrImm arena_boss_kind_g_health_g {72300}; // "arena: boss kind %g health %g tier %g plan %g\n"
constexpr game::StrImm arena_cleared_nl_nl_g_waves {72336}; // "ARENA CLEARED\n\n%g waves\nscore %g\n"
constexpr game::StrImm arena_countdown_sound_s_at_g {72325}; // "arena: countdown sound %s at %g%% (%g left)\n"
constexpr game::StrImm arena_countdown_wave_g_g_at {72335}; // "arena: countdown wave %g %g at %g\n"
constexpr game::StrImm arena_fell_wave_g_score_g {72340}; // "arena: fell wave %g score %g\n"
constexpr game::StrImm arena_foe_kind_g_gun_g {72301}; // "arena: foe kind %g gun %g tier %g at %g %g %g\n"
constexpr game::StrImm arena_no_free_place_for_a {72303}; // "arena: no free place for a medkit\n"
constexpr game::StrImm arena_no_free_place_for_an {72304}; // "arena: no free place for an armour\n"
constexpr game::StrImm arena_no_free_place_for_an_2 {72305}; // "arena: no free place for an armour shard\n"
constexpr game::StrImm arena_no_free_place_for_kind {72297}; // "arena: no free place for kind %g, waiting\n"
constexpr game::StrImm arena_overlap_s_at_s_s {72276}; // "arena: overlap %s at %s (%s..%s) with %s"
constexpr game::StrImm arena_pool_g_at_wave_1 {72345}; // "arena: pool %g at wave 1, wave size %g\n"
constexpr game::StrImm arena_preset_g_waves_g_foes {72267}; // "arena preset: %g waves, %g foes, %g entries skipped\n"
constexpr game::StrImm arena_preset_over_after_wave_g {72337}; // "arena: preset over after wave %g score %g\n"
constexpr game::StrImm arena_preset_wave_g_entry_g {72264}; // "arena preset: wave %g entry %g: %s: skipped\n"
constexpr game::StrImm arena_preset_wave_g_has_no {72266}; // "arena preset: wave %g has no foes to bring: it clears at ..."
constexpr game::StrImm arena_preset_wave_g_holds_g {72265}; // "arena preset: wave %g holds %g foes: only the first %g co..."
constexpr game::StrImm arena_rest_over_wave_g_after {72338}; // "arena: rest over wave %g after %g\n"
constexpr game::StrImm arena_s {72272}; // "ARENA> %s"
constexpr game::StrImm arena_s_on_skill_g_s {72344}; // "arena: %s on (skill %g %s, impact %g, max alive %g, boss ..."
constexpr game::StrImm arena_supplies_wave_g_g_medkits {72306}; // "arena: supplies wave %g: %g medkits, armour %g, %g shards..."
constexpr game::StrImm arena_wave_g_clear_kills_g {72324}; // "arena: wave %g clear kills %g medkits %g armour %g shards..."
constexpr game::StrImm arena_wave_g_score_g_alive {72321}; // "arena: wave %g score %g alive %g pool %g armoured %g tric..."
constexpr game::StrImm arena_wave_g_stalled_alive_g {72342}; // "arena: wave %g stalled alive %g\n"
constexpr game::StrImm at_s_s_s_solid_g {72277}; // " at %s (%s..%s, solid %g, health %g)\n"
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm boss {72299}; // " (boss)"
constexpr game::StrImm boss_wave_g_in_g_nl {72333}; // "BOSS WAVE %g in %g...\n\n%s\n%s"
constexpr game::StrImm burst_rifle {72226}; // "burst rifle"
constexpr game::StrImm centurion_s_plasma_gun {72241}; // "centurion's plasma gun"
constexpr game::StrImm chainsaw {55232}; // "chainsaw"
constexpr game::StrImm crossbow {53564}; // "crossbow"
constexpr game::StrImm crowbar {57739}; // "crowbar"
constexpr game::StrImm death_knight_s_sword {72233}; // "death knight's sword"
constexpr game::StrImm defender_s_shotgun {72229}; // "defender's shotgun"
constexpr game::StrImm drop {54173}; // "drop"
constexpr game::StrImm easy {72219}; // "Easy"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_s_laser_rifle {72228}; // "enforcer's laser rifle"
constexpr game::StrImm flamethrower {72238}; // "flamethrower"
constexpr game::StrImm foe {72302}; // "foe"
constexpr game::StrImm g_foes {72315}; // "%g foes"
constexpr game::StrImm g_foes_g_in_armour {72316}; // "%g foes, %g in armour"
constexpr game::StrImm grenade_launcher {72227}; // "grenade launcher"
constexpr game::StrImm grenade_soldier_s_launcher {72234}; // "grenade soldier's launcher"
constexpr game::StrImm hammer_and_mace {72240}; // "hammer and mace"
constexpr game::StrImm hard {59001}; // "Hard"
constexpr game::StrImm heavy_revolver {72224}; // "heavy revolver"
constexpr game::StrImm info_arena_item {72278}; // "info_arena_item"
constexpr game::StrImm info_arena_spawn {72273}; // "info_arena_spawn"
constexpr game::StrImm item_armor1 {51088}; // "item_armor1"
constexpr game::StrImm item_armor2 {51089}; // "item_armor2"
constexpr game::StrImm item_armor_shard {53901}; // "item_armor_shard"
constexpr game::StrImm item_armorinv {51090}; // "item_armorInv"
constexpr game::StrImm item_artifact_invisibility {53998}; // "item_artifact_invisibility"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm knight_s_sword {59826}; // "knight's sword"
constexpr game::StrImm laser_cannon {71100}; // "laser cannon"
constexpr game::StrImm lightning_gun {72232}; // "lightning gun"
constexpr game::StrImm mjolnir {54091}; // "Mjolnir"
constexpr game::StrImm monster_swords {72239}; // "monster swords"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nail_pistol {72223}; // "nail pistol"
constexpr game::StrImm nailgun {58998}; // "nailgun"
constexpr game::StrImm nightmare {59002}; // "Nightmare"
constexpr game::StrImm nl_s_nl {72323}; // "\n%s\n"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm normal {59000}; // "Normal"
constexpr game::StrImm owned_mg3_progs_armorshard_mdl {56927}; // "owned/mg3/progs/armorshard.mdl"
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm plasma_soldier_s_rifle {72235}; // "plasma soldier's rifle"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm poison_sprayer {72242}; // "poison sprayer"
constexpr game::StrImm progs_armor_mdl {53922}; // "progs/armor.mdl"
constexpr game::StrImm progs_armorshard_mdl {56926}; // "progs/armorshard.mdl"
constexpr game::StrImm proximity_gun {72230}; // "proximity gun"
constexpr game::StrImm random {72259}; // "random"
constexpr game::StrImm restart_fresh_nl {55730}; // "restart fresh\n"
constexpr game::StrImm rocket_launcher {72231}; // "rocket launcher"
constexpr game::StrImm rocket_soldier_s_launcher {72237}; // "rocket soldier's launcher"
constexpr game::StrImm s_doesn_t_pair_with_the {72262}; // "\"%s\" doesn't pair with the main hand's weapon"
constexpr game::StrImm s_nl {70758}; // "%s\n"
constexpr game::StrImm s_nl_nl_s_nl_score {72320}; // "%s\n\n%s\nscore %g\n"
constexpr game::StrImm s_nl_s {72319}; // "%s\n%s"
constexpr game::StrImm s_twice {72326}; // "%s, twice"
constexpr game::StrImm shadow_axe {68115}; // "Shadow Axe"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm star {55122}; // "*"
constexpr game::StrImm super_axe {54137}; // "Super Axe"
constexpr game::StrImm super_nailgun {72225}; // "super nailgun"
constexpr game::StrImm super_shotgun {58865}; // "super shotgun"
constexpr game::StrImm survival_arena_nl_nl_s_you {72346}; // "SURVIVAL ARENA\n\n%s: you start unarmed\nwave 1 is coming\n"
constexpr game::StrImm two_death_knights {72329}; // "two death knights"
constexpr game::StrImm two_enforcers {72327}; // "two enforcers"
constexpr game::StrImm two_ogres {72328}; // "two ogres"
constexpr game::StrImm unknown_infection_s {72263}; // "unknown infection \"%s\""
constexpr game::StrImm unknown_kind_s {72258}; // "unknown kind \"%s\""
constexpr game::StrImm unknown_off_hand_weapon_s_for {72261}; // "unknown off hand weapon \"%s\" for %s"
constexpr game::StrImm unknown_weapon_s_for_s {72260}; // "unknown weapon \"%s\" for %s"
constexpr game::StrImm vr_arena_goto {51572}; // "vr_arena_goto"
constexpr game::StrImm vr_arena_manager {72343}; // "vr_arena_manager"
constexpr game::StrImm wave_g {72318}; // "WAVE %g"
constexpr game::StrImm wave_g_boss_wave {72317}; // "WAVE %g - BOSS WAVE"
constexpr game::StrImm wave_g_clear_nl_nl_g {72322}; // "WAVE %g CLEAR\n\n%g foes down\nscore %g\n%s%s"
constexpr game::StrImm wave_g_in_g_nl_nl {72334}; // "Wave %g in %g...\n\n%s"
constexpr game::StrImm widowmaker {70372}; // "Widowmaker"
constexpr game::StrImm you_fell_at_wave_g_nl {72339}; // "YOU FELL AT WAVE %g\n\nscore %g\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_arena.qc:132
float VR_WaveKind_ByName (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaveKind_ByName);
	// for(float i = 0; i < VR_WAVE_KINDS_N; i++)
	float i = 0.0f;
	while (frame.turn () && (i < 15.0f))
	{
		// if(VR_WAVE_KINDS[i].name == xName) { return i; }
		if (QCPP_SEQ (I (g::VR_WAVE_KINDS_ + game::arrayIndex (i * 4.0f, 60)), xName))
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_arena.qc:291
float VR_ARENA_On ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_On);
	if (bi::isarenamap (G->mapname) != 0.0f)
	{
		return 1.0f;
	}
	if (!QI (G->ar_listed_asked))
	{
		G->ar_listed_asked = 1.0f;
		// (a preset assigned to this map: an arena map, by its name)
		G->ar_listed = bi::stof (bi::arenawavesfield (-2.0f, 0.0f, 0.0f));
	}
	return G->ar_listed || float ((G->ar_listed != 0.0f) || (qbi::cvar_hget (G->cvarh_vr_arena) != 0.0f));
}

// vr_arena.qc:302
float VR_ARENA_Mod (float x, float xMod)
{
	const FnFrame frame (fnum::VR_ARENA_Mod);
	float r = x - (xMod * qbi::floor (x / xMod));
	if (r < 0.0f)
	{
		r = r + xMod;
	}
	if (r >= xMod)
	{
		r = r - xMod;
	}
	return r;
}

// vr_arena.qc:313
float VR_ARENA_SkillLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SkillLevel);
	float ternary;
	// float() VR_ARENA_SkillLevel = { return skill > 0 ? skill : cvar_hget(cvarh_skill); }
	if (G->skill > 0.0f)
	{
		ternary = G->skill;
		return ternary;
	}
	ternary = qbi::cvar_hget (G->cvarh_skill);
	return ternary;
}

// vr_arena.qc:326
float VR_ARENA_Skill (float easy, float hard, float nightmare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Skill);
	float ternary, ternary_77505, ternary_77506;
	float s = qc::VR_ARENA_SkillLevel ();
	if (s < 1.0f)
	{
		ternary = easy;
	}
	else
	{
		if (s < 2.0f)
		{
			ternary_77505 = 1.0f;
		}
		else
		{
			if (s < 3.0f)
			{
				ternary_77506 = hard;
			}
			else
			{
				ternary_77506 = nightmare;
			}
			ternary_77505 = ternary_77506;
		}
		ternary = ternary_77505;
	}
	float m = ternary;
	return qbi::max_ (0.0f, 1.0f + (qbi::cvar_hget (G->cvarh_vr_arena_skill_impact) * (m - 1.0f)));
}

// vr_arena.qc:334
Str VR_ARENA_SkillName (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SkillName);
	int ternary, ternary_77501, ternary_77502;
	if (xSkill < 1.0f)
	{
		ternary = qstr::easy.id ();
		return Str (ternary);
	}
	if (xSkill < 2.0f)
	{
		ternary_77501 = qstr::normal.id ();
	}
	else
	{
		if (xSkill < 3.0f)
		{
			ternary_77502 = qstr::hard.id ();
		}
		else
		{
			ternary_77502 = qstr::nightmare.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_arena.qc:338
float VR_ARENA_Opt_MaxAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_MaxAlive);
	// float() VR_ARENA_Opt_MaxAlive   { return clamp(cvar_hget(cvarh_vr_arena_max_alive), 1, AR_FIELD_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_max_alive;
	QCPP_BUILTIN (690047, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 1.0f, 16.0f);
}

// vr_arena.qc:339
float VR_ARENA_Opt_WaveSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_WaveSize);
	// float() VR_ARENA_Opt_WaveSize   { return clamp(cvar_hget(cvarh_vr_arena_wave_size), 0.25, 4); }
	F (OFS_PARM0) = G->cvarh_vr_arena_wave_size;
	QCPP_BUILTIN (690054, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 0.25f, 4.0f);
}

// vr_arena.qc:340
float VR_ARENA_Opt_AliveMax ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_AliveMax);
	// float() VR_ARENA_Opt_AliveMax   { return clamp(cvar_hget(cvarh_vr_arena_alive_max), 1, AR_FIELD_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_alive_max;
	QCPP_BUILTIN (690061, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 1.0f, 16.0f);
}

// vr_arena.qc:341
float VR_ARENA_Opt_AliveGrow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_AliveGrow);
	// float() VR_ARENA_Opt_AliveGrow  { return clamp(cvar_hget(cvarh_vr_arena_alive_grow), 0, 20); }
	F (OFS_PARM0) = G->cvarh_vr_arena_alive_grow;
	QCPP_BUILTIN (690068, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 0.0f, 20.0f);
}

// vr_arena.qc:342
float VR_ARENA_Opt_Burst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_Burst);
	// float() VR_ARENA_Opt_Burst      { return clamp(cvar_hget(cvarh_vr_arena_burst), 1, AR_FIELD_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_burst;
	QCPP_BUILTIN (690075, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 1.0f, 16.0f);
}

// vr_arena.qc:343
float VR_ARENA_Opt_Gap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_Gap);
	// float() VR_ARENA_Opt_Gap        { return clamp(cvar_hget(cvarh_vr_arena_spawn_gap), AR_TICK, 10); }
	F (OFS_PARM0) = G->cvarh_vr_arena_spawn_gap;
	QCPP_BUILTIN (690082, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), qk::AR_TICK, 10.0f);
}

// vr_arena.qc:344
float VR_ARENA_Opt_Rest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_Rest);
	// float() VR_ARENA_Opt_Rest       { return clamp(cvar_hget(cvarh_vr_arena_wave_rest), 1, 60); }
	F (OFS_PARM0) = G->cvarh_vr_arena_wave_rest;
	QCPP_BUILTIN (690089, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 1.0f, 60.0f);
}

// vr_arena.qc:345
float VR_ARENA_Opt_Countdown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_Countdown);
	// float() VR_ARENA_Opt_Countdown  { return clamp(floor(cvar_hget(cvarh_vr_arena_countdown)), 0, 10); }
	F (OFS_PARM0) = G->cvarh_vr_arena_countdown;
	QCPP_BUILTIN (690096, 1, 241); // cvar_hget
	F (OFS_PARM0) = F (OFS_RETURN);
	QCPP_BUILTIN (690098, 1, 33); // floor
	return qc::clamp (F (OFS_RETURN), 0.0f, 10.0f);
}

// vr_arena.qc:346
float VR_ARENA_Opt_BossEvery ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_BossEvery);
	// float() VR_ARENA_Opt_BossEvery  { return clamp(cvar_hget(cvarh_vr_arena_boss_every), 0, 20); }
	F (OFS_PARM0) = G->cvarh_vr_arena_boss_every;
	QCPP_BUILTIN (690105, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 0.0f, 20.0f);
}

// vr_arena.qc:347
float VR_ARENA_Opt_BossHealth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_BossHealth);
	// float() VR_ARENA_Opt_BossHealth { return clamp(cvar_hget(cvarh_vr_arena_boss_health), 1, 8); }
	F (OFS_PARM0) = G->cvarh_vr_arena_boss_health;
	QCPP_BUILTIN (690112, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 1.0f, 8.0f);
}

// vr_arena.qc:348
float VR_ARENA_Opt_Medkits ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_Medkits);
	// float() VR_ARENA_Opt_Medkits    { return clamp(cvar_hget(cvarh_vr_arena_medkits_after), 0, AR_KIT_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_medkits_after;
	QCPP_BUILTIN (690119, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 0.0f, qk::AR_KIT_MAX);
}

// vr_arena.qc:349
float VR_ARENA_Opt_ArmorEvery ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_ArmorEvery);
	// float() VR_ARENA_Opt_ArmorEvery { return clamp(cvar_hget(cvarh_vr_arena_armor_every), 0, AR_ARMOR_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_armor_every;
	QCPP_BUILTIN (690126, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 0.0f, qk::AR_ARMOR_MAX);
}

// vr_arena.qc:350
float VR_ARENA_Opt_ScoreKill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_ScoreKill);
	// float() VR_ARENA_Opt_ScoreKill  { return clamp(cvar_hget(cvarh_vr_arena_score_kill), 1, 10000); }
	F (OFS_PARM0) = G->cvarh_vr_arena_score_kill;
	QCPP_BUILTIN (690133, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 1.0f, 10000.0f);
}

// vr_arena.qc:354
float VR_ARENA_SkillCount (float xN)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SkillCount);
	// float(float xN) VR_ARENA_SkillCount = { return max(1, floor(VR_ARENA_Skill(0.75, 1.25, 1.5) * xN)); }
	return qbi::max_ (1.0f, qbi::floor (qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f) * xN));
}

// vr_arena.qc:358
float VR_ARENA_FieldCap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FieldCap);
	// float() VR_ARENA_FieldCap = { return clamp(VR_ARENA_SkillCount(VR_ARENA_Opt_MaxAlive()), 1, AR_FIELD_MAX); }
	// (each further player: more of them -- vr_arena_coop.cpp)
	const float crowd = qc::VR_ARENA_Crowd (qvr::vr_arena_coop_foes.value);
	return qc::clamp (qc::VR_ARENA_SkillWhole (qc::VR_ARENA_SkillCount (qc::VR_ARENA_Opt_MaxAlive ()) * crowd), 1.0f, 16.0f);
}

// vr_arena.qc:362
float VR_ARENA_WaveCount (float xN)
{
	const FnFrame frame (fnum::VR_ARENA_WaveCount);
	// float(float xN) VR_ARENA_WaveCount = { return VR_ARENA_SkillCount(VR_ARENA_SkillWhole(xN * VR_ARENA_Opt_WaveSize())); }
	const float crowd = qc::VR_ARENA_Crowd (qvr::vr_arena_coop_foes.value);
	return qc::VR_ARENA_SkillCount (qc::VR_ARENA_SkillWhole ((xN * qc::VR_ARENA_Opt_WaveSize ()) * crowd));
}

// vr_arena.qc:367
float VR_ARENA_Pool (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Pool);
	float grow = qc::VR_ARENA_Opt_AliveGrow ();
	float t1 = qc::VR_ARENA_Opt_AliveMax ();
	float n = t1 + (grow > 0.0f ? qbi::floor (qbi::max_ (0.0f, xWave - 1.0f) / grow) : 0.0f);
	float t0 = qc::VR_ARENA_SkillWhole (qc::VR_ARENA_SkillCount (n) * qc::VR_ARENA_Crowd (qvr::vr_arena_coop_foes.value));
	return qc::clamp (t0, 1.0f, qc::VR_ARENA_FieldCap ());
}

// vr_arena.qc:376
float VR_ARENA_SpawnGap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnGap);
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
	F (OFS_PARM1) = qk::AR_TICK;
	QCPP_CALL (690192, 2, game::entry<qc::VR_ARENA_SkillTime>);
	float lo = F (OFS_RETURN);
	return lo + (lo * qc::VR_ARENA_Rand ());
}

// vr_arena.qc:385
float VR_ARENA_SkillTime (float xSec, float xMin)
{
	const FnFrame frame (fnum::VR_ARENA_SkillTime);
	float f = qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	if (f <= 0.0f)
	{
		return xSec;
	}
	return qbi::max_ (xMin, xSec / f);
}

// vr_arena.qc:393
float VR_ARENA_SkillWhole (float x)
{
	const FnFrame frame (fnum::VR_ARENA_SkillWhole);
	// float(float x) VR_ARENA_SkillWhole = { return floor(x + 0.5); }
	return qbi::floor (x + 0.5f);
}

// vr_arena.qc:400
float VR_ARENA_SkillSupply (float xN, float xMin, float xMax)
{
	const FnFrame frame (fnum::VR_ARENA_SkillSupply);
	float f = qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	if (xN <= 0.0f)
	{
		return 0.0f;
	}
	if (f <= 0.0f)
	{
		return xN;
	}
	return qc::clamp (qc::VR_ARENA_SkillWhole (xN / f), xMin, xMax);
}

// vr_arena.qc:411
float VR_ARENA_SkillGap (float xN, float xMax)
{
	const FnFrame frame (fnum::VR_ARENA_SkillGap);
	if (xN <= 0.0f)
	{
		return 0.0f;
	}
	return qc::clamp (qc::VR_ARENA_SkillWhole (xN * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f)), 1.0f, xMax);
}

// vr_arena.qc:419
float VR_ARENA_SkillWorth (float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SkillWorth);
	return qbi::max_ (1.0f, qc::VR_ARENA_SkillWhole (xValue * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f)));
}

// vr_arena.qc:428
float VR_ARENA_WaveAdj (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveAdj);
	float s = qc::VR_ARENA_SkillLevel ();
	float d = s < 1.0f ? 3.0f : (s < 2.0f ? 0.0f : (s < 3.0f ? -2.0f : -4.0f));
	return qbi::max_ (2.0f, xWave + (d * qbi::cvar_hget (G->cvarh_vr_arena_skill_impact)));
}

// vr_arena.qc:438
float VR_ARENA_EarlyUnarmed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_EarlyUnarmed);
	float ternary, ternary_77502, ternary_77503;
	float s = qc::VR_ARENA_SkillLevel ();
	if (s < 1.0f)
	{
		ternary = 0.300000012f;
	}
	else
	{
		if (s < 2.0f)
		{
			ternary_77502 = 0.200000003f;
		}
		else
		{
			if (s < 3.0f)
			{
				ternary_77503 = 0.150000006f;
			}
			else
			{
				ternary_77503 = 0.100000001f;
			}
			ternary_77502 = ternary_77503;
		}
		ternary = ternary_77502;
	}
	float m = ternary;
	return qc::clamp (0.200000003f + (qbi::cvar_hget (G->cvarh_vr_arena_skill_impact) * (m - 0.200000003f)), 0.0f, 0.5f);
}

// vr_arena.qc:448
float VR_ARENA_BossEvery ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossEvery);
	float every = qc::VR_ARENA_Opt_BossEvery ();
	if (every <= 0.0f)
	{
		return 0.0f;
	}
	if (qc::VR_ARENA_SkillLevel () >= 1.0f)
	{
		return every;
	}
	return every + qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
}

// vr_arena.qc:457
float VR_ARENA_BossTwice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossTwice);
	// float() VR_ARENA_BossTwice = { return VR_ARENA_SkillLevel() >= 3 && cvar_hget(cvarh_vr_arena_skill_impact) > 0; }
	return (qc::VR_ARENA_SkillLevel () >= 3.0f) && (qbi::cvar_hget (G->cvarh_vr_arena_skill_impact) > 0.0f);
}

// vr_arena.qc:463
float VR_ARENA_BossHealth (float xHealth, float xPlanBoss)
{
	const FnFrame frame (fnum::VR_ARENA_BossHealth);
	float t0 = xHealth * qc::VR_ARENA_Opt_BossHealth ();
	float h = t0 * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	if (xPlanBoss >= 2.0f)
	{
		h = h / 2.0f;
	}
	return qbi::max_ (1.0f, qbi::floor (h) + 1.0f);
}

// vr_arena.qc:472
float VR_ARENA_TierOf (float xTier)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_TierOf);
	if (xTier >= qk::AR_BOSS_MARK)
	{
		return xTier - qk::AR_BOSS_MARK;
	}
	return xTier;
}

// vr_arena.qc:480
float VR_ARENA_KillScore (float xTier, float xBoss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_KillScore);
	float t = qc::clamp (xTier, 1.0f, 3.0f);
	float per = qc::VR_ARENA_Opt_ScoreKill () * t;
	if (xBoss != 0.0f)
	{
		per = per * qk::AR_KILL_BOSS;
	}
	return qc::VR_ARENA_SkillWorth (per);
}

// vr_arena.qc:488
float VR_ARENA_WaveBonus (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveBonus);
	// float(float xWave) VR_ARENA_WaveBonus = { return VR_ARENA_SkillWorth(AR_WAVE_BONUS * xWave); }
	return qc::VR_ARENA_SkillWorth (qk::AR_WAVE_BONUS * xWave);
}

// vr_arena.qc:496
float VR_ARENA_MedkitCount (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_MedkitCount);
	// float(float xWave) VR_ARENA_MedkitCount = { return VR_ARENA_SkillSupply(VR_ARENA_Opt_Medkits(), 1, AR_KIT_MAX); }
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Medkits ();
	F (OFS_PARM1) = 1.0f;
	F (OFS_PARM2) = qk::AR_KIT_MAX;
	QCPP_CALL (690372, 3, game::entry<qc::VR_ARENA_SkillSupply>);
	return F (OFS_RETURN);
}

// vr_arena.qc:498
float VR_ARENA_ArmourKind (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourKind);
	float ternary;
	F (OFS_PARM0) = qc::VR_ARENA_Opt_ArmorEvery ();
	F (OFS_PARM1) = qk::AR_ARMOR_MAX;
	QCPP_CALL (690377, 2, game::entry<qc::VR_ARENA_SkillGap>);
	float every = F (OFS_RETURN);
	if (every <= 0.0f)
	{
		return 0.0f;
	}
	if (qc::VR_ARENA_Mod (xWave, every) != 0.0f)
	{
		return 0.0f;
	}
	if (xWave < qk::AR_W_FIEND)
	{
		return 1.0f;
	}
	if (qc::VR_ARENA_Mod (xWave / every, 2.0f) == 1.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_arena.qc:512
void VR_ARENA_SeedWaves (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SeedWaves);
	float base = qc::VR_ARENA_Mod (qbi::cvar_hget (G->cvarh_vr_arena_seed), 30000.0f);
	// (an unseeded run: its own ladder)
	if (qbi::cvar_hget (G->cvarh_vr_arena_seed) <= 0.0f)
	{
		base = 1.0f + qbi::floor (29998.0f * qbi::random ());
	}
	base = base + (7919.0f * xWave);
	G->ar_s1 = 1.0f + qc::VR_ARENA_Mod (base, 30268.0f);
	G->ar_s2 = 1.0f + qc::VR_ARENA_Mod ((3.0f * base) + 17.0f, 30306.0f);
	G->ar_s3 = 1.0f + qc::VR_ARENA_Mod ((7.0f * base) + 29.0f, 30322.0f);
}

// vr_arena.qc:523
float VR_ARENA_Rand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Rand);
	G->ar_s1 = qc::VR_ARENA_Mod (171.0f * G->ar_s1, 30269.0f);
	G->ar_s2 = qc::VR_ARENA_Mod (172.0f * G->ar_s2, 30307.0f);
	G->ar_s3 = qc::VR_ARENA_Mod (170.0f * G->ar_s3, 30323.0f);
	float r = ((G->ar_s1 / 30269.0f) + (G->ar_s2 / 30307.0f)) + (G->ar_s3 / 30323.0f);
	return r - qbi::floor (r);
}

// vr_arena.qc:546
float VR_ARENA_WeaponTier (float xKind, float xGun)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WeaponTier);
	if ((xKind == qk::AR_SP_OGRE) || (xKind == qk::AR_SP_FIEND))
	{
		return 2.0f;
	}
	if (xKind == qk::AR_SP_HKNIGHT)
	{
		return 3.0f;
	}
	float i = qc::VR_ARENA_GunRow (xGun);
	if (i >= 0.0f)
	{
		return qc::VR_ARENA_GunTier (i);
	}
	return 1.0f;
}

// vr_arena.qc:556
float VR_ARENA_PickTierGun (float xTier, float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickTierGun);
	float t90;
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	bool t0;
	float sum = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::AR_GUN_N))
	{
		t0 = qc::VR_ARENA_GunTier (i) == xTier;
		if (t0)
		{
			t1 = xWave >= qc::VR_ARENA_GunEligible (i);
		}
		t0 = t0 && t1;
		if (t0)
		{
			t90 = qc::VR_ARENA_GunOk (i);
		}
		if (t0 && t90)
		{
			sum = sum + qc::VR_ARENA_GunShare (i);
		}
		i = i + 1.0f;
	}
	float r = qc::VR_ARENA_Rand () * sum;
	i = 0.0f;
	while (frame.turn () && (i < qk::AR_GUN_N))
	{
		t0 = qc::VR_ARENA_GunTier (i) != xTier;
		if (!t0)
		{
			t1 = xWave < qc::VR_ARENA_GunEligible (i);
		}
		t0 = t0 || t1;
		if (!t0)
		{
			t1 = !qc::VR_ARENA_GunOk (i);
		}
		if (t0 || t1)
		{
		}
		else
		{
			float w = qc::VR_ARENA_GunShare (i);
			if (r < w)
			{
				return qc::VR_ARENA_GunDeal (i);
			}
			r = r - w;
		}
		i = i + 1.0f;
	}
	return WID_SHOTGUN;
}

// vr_arena.qc:577
float VR_ARENA_PickBossGun (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickBossGun);
	float r = qc::VR_ARENA_Rand ();
	if ((xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_TIER3)) && (r < 0.25f))
	{
		return qc::VR_ARENA_PickTierGun (3.0f, xWave);
	}
	if ((xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_TIER2)) && (r < 0.600000024f))
	{
		return qc::VR_ARENA_PickTierGun (2.0f, xWave);
	}
	return qc::VR_ARENA_PickTierGun (1.0f, xWave);
}

// vr_arena.qc:657
void VR_ARENA_GunRowIs (float c, float from, float tier, float share, float peak, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunRowIs);
	G->ar_gr_lo = c;
	G->ar_gr_hi = c;
	G->ar_gr_from = from;
	G->ar_gr_tier = tier;
	G->ar_gr_share = share;
	G->ar_gr_peak = peak;
	G->ar_gr_name = name;
}

// vr_arena.qc:668
void VR_ARENA_GunRowSet (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunRowSet);
	if (i == 0.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_SHOTGUN, 0.0f, 1.0f, 0.600000024f, 2.0f, qstr::shotgun);
		return;
	}
	if (i == 1.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_NAILPISTOL, 0.0f, 1.0f, 0.300000012f, 2.0f, qstr::nail_pistol);
		return;
	}
	// else if(i == 2)  { VR_ARENA_GunRowIs(WID_AXE, 0, 1, 0.1, 2, "axe"); }
	if (i == 2.0f)
	{
		qc::VR_ARENA_GunRowIs (2.0f, 0.0f, 1.0f, 0.100000001f, 2.0f, qstr::axe);
		return;
	}
	if (i == 3.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_CROWBAR, 0.0f, 1.0f, 0.100000001f, 2.0f, qstr::crowbar);
		return;
	}
	if (i == 4.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_SUPER_SHOTGUN, 3.0f, 2.0f, 0.5f, 2.0f, qstr::super_shotgun);
		return;
	}
	if (i == 5.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_NAILGUN, 5.0f, 2.0f, 0.5f, 2.0f, qstr::nailgun);
		return;
	}
	if (i == 6.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_REVOLVER, 6.0f, 2.0f, 0.5f, 0.0f, qstr::heavy_revolver);
		return;
	}
	// else if(i == 7)  { VR_ARENA_GunRowIs(WID_SUPER_NAILGUN, 7, 2, 1, 2, "super nailgun"); }
	if (i == 7.0f)
	{
		qc::VR_ARENA_GunRowIs (7.0f, 7.0f, 2.0f, 1.0f, 2.0f, qstr::super_nailgun);
		return;
	}
	if (i == 8.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_GRUNTGUN, 8.0f, 2.0f, 0.600000024f, 0.0f, qstr::burst_rifle);
		return;
	}
	if (i == 9.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_SWORD, 9.0f, 1.0f, 0.300000012f, 0.0f, qstr::knight_s_sword);
		return;
	}
	if (i == 10.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_GRENADE_LAUNCHER, 10.0f, 3.0f, 1.0f, 2.0f, qstr::grenade_launcher);
		return;
	}
	if (i == 11.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ENFRIFLE, 11.0f, 2.0f, 0.600000024f, 0.0f, qstr::enforcer_s_laser_rifle);
		return;
	}
	if (i == 12.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ADDEFENDER, 11.0f, 2.0f, 0.5f, 0.0f, qstr::defender_s_shotgun);
		return;
	}
	if (i == 13.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_PROXIMITY_GUN, 12.0f, 3.0f, 0.5f, 2.0f, qstr::proximity_gun);
		return;
	}
	if (i == 14.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ROCKET_LAUNCHER, 13.0f, 3.0f, 1.0f, 2.0f, qstr::rocket_launcher);
		return;
	}
	if (i == 15.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ADCROSSBOW, 13.0f, 2.0f, 0.5f, 0.0f, qstr::crossbow);
		return;
	}
	if (i == 16.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_LIGHTNING, 16.0f, 3.0f, 1.0f, 2.0f, qstr::lightning_gun);
		return;
	}
	if (i == 17.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_CHAINSAW, 16.0f, 2.0f, 0.300000012f, 0.0f, qstr::chainsaw);
		return;
	}
	if (i == 18.0f)
	{
		qc::VR_ARENA_GunRowIs (qk::VR_AG_CODE_HKSWORD, 16.0f, 2.0f, 0.300000012f, 0.0f, qstr::death_knight_s_sword);
		return;
	}
	if (i == 19.0f)
	{
		qc::VR_ARENA_GunRowIs (qk::VR_AG_CODE_SHADOWAXE, 17.0f, 2.0f, 0.300000012f, 0.0f, qstr::shadow_axe);
		return;
	}
	if (i == 20.0f)
	{
		qc::VR_ARENA_GunRowIs (qk::VR_AG_CODE_WIDOWMAKER, 17.0f, 2.0f, 0.5f, 0.0f, qstr::widowmaker);
		return;
	}
	if (i == 21.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ADGRENADE, 17.0f, 3.0f, 0.5f, 0.0f, qstr::grenade_soldier_s_launcher);
		return;
	}
	if (i == 22.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ADPLASMA, 18.0f, 3.0f, 0.5f, 0.0f, qstr::plasma_soldier_s_rifle);
		return;
	}
	if (i == 23.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_LASER_CANNON, 19.0f, 3.0f, 1.0f, 2.0f, qstr::laser_cannon);
		return;
	}
	if (i == 24.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_MJOLNIR, 19.0f, 2.0f, 0.300000012f, 0.0f, qstr::mjolnir);
		return;
	}
	if (i == 25.0f)
	{
		// VR_ARENA_GunRowIs(VR_AG_CODE_ADMELEE + VR_ADMELEE_FURY, 19, 2, 0.3, 0, "AD knights' swords");
		qc::VR_ARENA_GunRowIs (111.0f, 19.0f, 2.0f, 0.300000012f, 0.0f, qstr::ad_knights_swords);
		// ar_gr_hi = VR_AG_CODE_ADMELEE + VR_ADMELEE_DGUARD;
		G->ar_gr_hi = 114.0f;
		return;
	}
	// else if(i == 26) { VR_ARENA_GunRowIs(WID_SUPERAXE, 20, 2, 0.3, 0, "Super Axe"); }
	if (i == 26.0f)
	{
		qc::VR_ARENA_GunRowIs (18.0f, 20.0f, 2.0f, 0.300000012f, 0.0f, qstr::super_axe);
		return;
	}
	// else if(i == 27) { VR_ARENA_GunRowIs(WID_ADROCKET, 20, 3, 0.5, 0, "rocket soldier's launcher"); }
	if (i == 27.0f)
	{
		qc::VR_ARENA_GunRowIs (20.0f, 20.0f, 3.0f, 0.5f, 0.0f, qstr::rocket_soldier_s_launcher);
		return;
	}
	if (i == 28.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ADPYRO, 21.0f, 3.0f, 0.5f, 0.0f, qstr::flamethrower);
		return;
	}
	if (i == 29.0f)
	{
		// VR_ARENA_GunRowIs(VR_AG_CODE_ADMELEE + VR_ADMELEE_PHANTOM, 23, 3, 0.2, 0, "monster swords");
		qc::VR_ARENA_GunRowIs (117.0f, 23.0f, 3.0f, 0.200000003f, 0.0f, qstr::monster_swords);
		// ar_gr_hi = VR_AG_CODE_ADMELEE + VR_ADMELEE_JUDGE;
		G->ar_gr_hi = 120.0f;
		return;
	}
	if (i == 30.0f)
	{
		// VR_ARENA_GunRowIs(VR_AG_CODE_ADMELEE + VR_ADMELEE_HAMMER, 24, 3, 0.3, 0, "hammer and mace");
		qc::VR_ARENA_GunRowIs (115.0f, 24.0f, 3.0f, 0.300000012f, 0.0f, qstr::hammer_and_mace);
		// ar_gr_hi = VR_AG_CODE_ADMELEE + VR_ADMELEE_MACE;
		G->ar_gr_hi = 116.0f;
		return;
	}
	if (i == 31.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ADCENTURION, 24.0f, 3.0f, 0.5f, 0.0f, qstr::centurion_s_plasma_gun);
		return;
	}
	if (i == 32.0f)
	{
		qc::VR_ARENA_GunRowIs (WID_ADFUMIGATOR, 25.0f, 3.0f, 0.5f, 0.0f, qstr::poison_sprayer);
		return;
	}
	qc::VR_ARENA_GunRowIs (qk::VR_AG_CODE_PLASMAGUN, 26.0f, 3.0f, 0.5f, 0.0f, qstr::plasma_gun);
}

// vr_arena.qc:718
float VR_ARENA_GunWid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunWid);
	// float(float i) VR_ARENA_GunWid = { VR_ARENA_GunRowSet(i); return ar_gr_lo; }
	qc::VR_ARENA_GunRowSet (i);
	return G->ar_gr_lo;
}

// vr_arena.qc:719
float VR_ARENA_GunFrom (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunFrom);
	// float(float i) VR_ARENA_GunFrom = { VR_ARENA_GunRowSet(i); return ar_gr_from; }
	qc::VR_ARENA_GunRowSet (i);
	return G->ar_gr_from;
}

// vr_arena.qc:720
float VR_ARENA_GunTier (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunTier);
	// float(float i) VR_ARENA_GunTier = { VR_ARENA_GunRowSet(i); return ar_gr_tier; }
	qc::VR_ARENA_GunRowSet (i);
	return G->ar_gr_tier;
}

// vr_arena.qc:721
float VR_ARENA_GunShare (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunShare);
	// float(float i) VR_ARENA_GunShare = { VR_ARENA_GunRowSet(i); return ar_gr_share; }
	qc::VR_ARENA_GunRowSet (i);
	return G->ar_gr_share;
}

// vr_arena.qc:722
Str VR_ARENA_GunName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunName);
	// string(float i) VR_ARENA_GunName = { VR_ARENA_GunRowSet(i); return ar_gr_name; }
	qc::VR_ARENA_GunRowSet (i);
	return G->ar_gr_name;
}

// vr_arena.qc:726
float VR_ARENA_GunRow (float xCode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunRow);
	float i = 0.0f;
	while (frame.turn () && (i < qk::AR_GUN_N))
	{
		qc::VR_ARENA_GunRowSet (i);
		if ((xCode >= G->ar_gr_lo) && (xCode <= G->ar_gr_hi))
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_arena.qc:738
float VR_ARENA_GunOk (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunOk);
	qc::VR_ARENA_GunRowSet (i);
	float hi = G->ar_gr_hi;
	float c = G->ar_gr_lo;
	while (frame.turn () && (c <= hi))
	{
		if (qc::VR_AG_Decode (c) != 0.0f)
		{
			return 1.0f;
		}
		c = c + 1.0f;
	}
	return 0.0f;
}

// vr_arena.qc:750
float VR_ARENA_GunDeal (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunDeal);
	qc::VR_ARENA_GunRowSet (i);
	float lo = G->ar_gr_lo;
	float hi = G->ar_gr_hi;
	if (lo == hi)
	{
		return lo;
	}
	float n = 0.0f;
	float c = lo;
	while (frame.turn () && (c <= hi))
	{
		if (qc::VR_AG_Decode (c) != 0.0f)
		{
			n = n + 1.0f;
		}
		c = c + 1.0f;
	}
	float t0 = n - 1.0f;
	float k = qbi::min_ (t0, qbi::floor (qc::VR_ARENA_Rand () * n));
	c = lo;
	while (frame.turn () && (c <= hi))
	{
		if (!QI (qc::VR_AG_Decode (c)))
		{
		}
		else
		{
			if (k <= 0.0f)
			{
				return c;
			}
			k = k - 1.0f;
		}
		c = c + 1.0f;
	}
	return lo;
}

// vr_arena.qc:770
float VR_ARENA_GunEligible (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunEligible);
	float from = qc::VR_ARENA_GunFrom (i);
	if (from <= 0.0f)
	{
		return qk::AR_GUN_FIRST;
	}
	return qbi::max_ (qk::AR_GUN_FIRST, qc::VR_ARENA_WaveAdj (from));
}

// vr_arena.qc:778
float VR_ARENA_GunPoolFrom (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunPoolFrom);
	if (qc::VR_ARENA_GunFrom (i) <= 0.0f)
	{
		return qk::AR_GUN_FIRST;
	}
	qc::VR_ARENA_GunRowSet (i);
	float t1 = qc::VR_ARENA_GunEligible (i);
	return t1 + ((G->ar_gr_peak > 0.0f ? 2.0f : 1.0f) * qk::AR_GUN_STEP);
}

// vr_arena.qc:786
float VR_ARENA_GunCarriers (float i, float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunCarriers);
	bool t0 = qc::VR_ARENA_GunFrom (i) <= 0.0f;
	bool t1 = xWave < qk::AR_GUN_FIRST;
	if ((t0 || t1) || !qc::VR_ARENA_GunOk (i))
	{
		return 0.0f;
	}
	float d = xWave - qc::VR_ARENA_GunEligible (i);
	if (d < 0.0f)
	{
		return 0.0f;
	}
	if (d < qk::AR_GUN_STEP)
	{
		return 1.0f;
	}
	// if(d < 2 * AR_GUN_STEP) { VR_ARENA_GunRowSet(i); return ar_gr_peak; }
	if (d < 4.0f)
	{
		qc::VR_ARENA_GunRowSet (i);
		return G->ar_gr_peak;
	}
	return 0.0f;
}

// vr_arena.qc:797
float VR_ARENA_GunWeight (float i, float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunWeight);
	if (!QI (qc::VR_ARENA_GunOk (i)))
	{
		return 0.0f;
	}
	float from = qc::VR_ARENA_GunPoolFrom (i);
	if (xWave < from)
	{
		return 0.0f;
	}
	float a = xWave - from;
	float ramp = 1.0f;
	// if(VR_ARENA_GunFrom(i) > 0) { ramp = min(1, AR_GUN_RAMP0 + (1 - AR_GUN_RAMP0) * a / (2 * AR_GUN_STEP)); }
	if (qc::VR_ARENA_GunFrom (i) > 0.0f)
	{
		ramp = qbi::min_ (1.0f, qk::AR_GUN_RAMP0 + ((0.649999976f * a) / 4.0f));
	}
	// float fade = max(AR_GUN_FLOOR, 1 - AR_GUN_FADE * max(0, a - AR_GUN_PRIME));
	float fade = qbi::max_ (qk::AR_GUN_FLOOR, 1.0f - (0.0799999982f * qbi::max_ (0.0f, a - qk::AR_GUN_PRIME)));
	return (qc::VR_ARENA_GunShare (i) * ramp) * fade;
}

// vr_arena.qc:818
float VR_ARENA_PickGun (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickGun);
	float i, ternary;
	if ((!G->ar_gw_planning) || (G->ar_gw_wave != xWave))
	{
		G->ar_gw_sum = 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < qk::AR_GUN_N))
		{
			F (OFS_RETURN) = qc::VR_ARENA_GunWeight (i, xWave);
			game::ref (G->ar_gw, i) = F (OFS_RETURN);
			G->ar_gw_sum = G->ar_gw_sum + game::at (G->ar_gw, i);
			i = i + 1.0f;
		}
		if (G->ar_gw_planning != 0.0f)
		{
			ternary = xWave;
		}
		else
		{
			ternary = -1.0f;
		}
		G->ar_gw_wave = ternary;
	}
	float sum = G->ar_gw_sum;
	float r = qc::VR_ARENA_Rand () * sum;
	i = 0.0f;
	while (frame.turn () && (i < qk::AR_GUN_N))
	{
		float w = game::at (G->ar_gw, i);
		if ((w > 0.0f) && (r < w))
		{
			return qc::VR_ARENA_GunDeal (i);
		}
		r = r - w;
		i = i + 1.0f;
	}
	// (the sum's own rounding)
	return WID_SHOTGUN;
}

// vr_arena.qc:845
float VR_ARENA_PickEarlyGun (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickEarlyGun);
	float r = qc::VR_ARENA_Rand ();
	if (xWave <= qc::VR_ARENA_WaveAdj (4.0f) && r < qc::VR_ARENA_EarlyUnarmed ())
	{
		return qk::AR_FIST;
	}
	return qc::VR_ARENA_PickGun (xWave);
}

// vr_arena.qc:854
float VR_ARENA_IsBossWave (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_IsBossWave);
	if (G->ar_preset_n > 0.0f)
	{
		return qc::VR_ARENA_PresetIsBossWave (xWave);
	}
	// (vr_arena_boss_every, a wave longer at Easy)
	float every = qc::VR_ARENA_BossEvery ();
	if (every <= 0.0f)
	{
		return 0.0f;
	}
	return float (qc::VR_ARENA_Mod (xWave, every) == 0.0f);
}

// vr_arena.qc:862
float VR_ARENA_BossKind (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossKind);
	// (a boss with a gun of its own before the classic bosses)
	if (xWave < qc::VR_ARENA_WaveAdj (qk::AR_W_TIER2))
	{
		return qk::AR_SP_ENFORCER;
	}
	if (xWave < qc::VR_ARENA_WaveAdj (qk::AR_W_HKNIGHT))
	{
		return qk::AR_SP_OGRE;
	}
	return qk::AR_SP_HKNIGHT;
}

// vr_arena.qc:871
float VR_ARENA_ClassicKind (float xWave, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ClassicKind);
	float ternary;
	float k = qc::VR_ARENA_Mod (i, 4.0f);
	if (k == 0.0f)
	{
		return qk::AR_SP_ZOMBIE;
	}
	if (k == 1.0f)
	{
		if (xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_DOG))
		{
			ternary = qk::AR_SP_DOG;
			return ternary;
		}
		ternary = qk::AR_SP_ZOMBIE;
		return ternary;
	}
	if (k == 2.0f)
	{
		if (xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_OGRE))
		{
			return qk::AR_SP_OGRE;
		}
		if (xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_KNIGHT))
		{
			return qk::AR_SP_KNIGHT;
		}
		return qk::AR_SP_ZOMBIE;
	}
	if (xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_HKNIGHT))
	{
		return qk::AR_SP_HKNIGHT;
	}
	if (xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_FIEND))
	{
		return qk::AR_SP_FIEND;
	}
	if (xWave >= qc::VR_ARENA_WaveAdj (qk::AR_W_KNIGHT))
	{
		return qk::AR_SP_KNIGHT;
	}
	return qk::AR_SP_ZOMBIE;
}

// vr_arena.qc:888
void VR_ARENA_PlanAdd (float xKind, float xGun, float xBoss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlanAdd);
	// if(ar_plan_n >= AR_PLAN_MAX) { return; } // (a wave is planned no thicker than this)
	if (G->ar_plan_n >= 40.0f)
	{
		return;
	}
	game::ref (G->ar_plan_kind, G->ar_plan_n) = xKind;
	game::ref (G->ar_plan_gun, G->ar_plan_n) = xGun;
	game::ref (G->ar_plan_boss, G->ar_plan_n) = xBoss;
	F (OFS_RETURN) = qc::VR_ARENA_WeaponTier (xKind, xGun);
	game::ref (G->ar_plan_tier, G->ar_plan_n) = F (OFS_RETURN);
	// (VR_ARENA_PlanArmour dresses the humanoids once the plan is written)
	game::ref (G->ar_plan_armour, G->ar_plan_n) = 0.0f;
	game::ref (G->ar_plan_amask, G->ar_plan_n) = 0.0f;
	game::ref (G->ar_plan_gun2, G->ar_plan_n) = 0.0f;
	game::ref (G->ar_plan_infect, G->ar_plan_n) = 0.0f;
	game::ref (G->ar_plan_at, G->ar_plan_n) = 0.0f;
	G->ar_plan_n = G->ar_plan_n + 1.0f;
}

// vr_arena.qc:925
void VR_ARENA_ArmourSeed (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourSeed);
	qc::VR_ARENA_SeedWaves (xWave + qk::AR_ARM_SALT);
	G->ar_arm_off = qc::VR_ARENA_Rand ();
	G->ar_arm_seq = 0.0f;
}

// vr_arena.qc:931
float VR_ARENA_Opt_ArmourScale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_ArmourScale);
	// float() VR_ARENA_Opt_ArmourScale { return clamp(cvar_hget(cvarh_vr_arena_foe_armor_scale), 0, 4); }
	F (OFS_PARM0) = G->cvarh_vr_arena_foe_armor_scale;
	QCPP_BUILTIN (691255, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 0.0f, 4.0f);
}

// vr_arena.qc:932
float VR_ARENA_Opt_ArmourFrom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_ArmourFrom);
	// float() VR_ARENA_Opt_ArmourFrom  { return clamp(cvar_hget(cvarh_vr_arena_foe_armor_from), 2, 60); }
	F (OFS_PARM0) = G->cvarh_vr_arena_foe_armor_from;
	QCPP_BUILTIN (691262, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 2.0f, 60.0f);
}

// vr_arena.qc:933
float VR_ARENA_Opt_FoeArmour ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_FoeArmour);
	// float() VR_ARENA_Opt_FoeArmour   { return cvar_hget(cvarh_vr_arena_foe_armor) != 0 && VR_ARENA_Opt_ArmourScale() > 0; }
	return (qbi::cvar_hget (G->cvarh_vr_arena_foe_armor) != 0.0f) && (qc::VR_ARENA_Opt_ArmourScale () > 0.0f);
}

// vr_arena.qc:936
float VR_ARENA_ArmourFrom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourFrom);
	// float() VR_ARENA_ArmourFrom = { return VR_ARENA_WaveAdj(VR_ARENA_Opt_ArmourFrom()); }
	return qc::VR_ARENA_WaveAdj (qc::VR_ARENA_Opt_ArmourFrom ());
}

// vr_arena.qc:940
float VR_ARENA_ArmourChance (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourChance);
	if (!QI (qc::VR_ARENA_Opt_FoeArmour ()))
	{
		return 0.0f;
	}
	float from = qc::VR_ARENA_ArmourFrom ();
	if (xWave < from)
	{
		return 0.0f;
	}
	// float c = (AR_ARM_BASE + AR_ARM_STEP * (xWave - from)) * VR_ARENA_Skill(0.75, 1.25, 1.5) * VR_ARENA_Opt_ArmourScale();
	float t0 = qk::AR_ARM_BASE + (0.0299999993f * (xWave - from));
	t0 = t0 * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	float c = t0 * qc::VR_ARENA_Opt_ArmourScale ();
	return qc::clamp (c, 0.0f, qk::AR_ARM_CAP);
}

// vr_arena.qc:950
float VR_ARENA_ArmourBest (float xWave)
{
	const FnFrame frame (fnum::VR_ARENA_ArmourBest);
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_TIER3 + 4)) { return 3; }
	if (xWave >= qc::VR_ARENA_WaveAdj (22.0f))
	{
		return 3.0f;
	}
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_TIER2 + 2)) { return 2; }
	if (xWave >= qc::VR_ARENA_WaveAdj (12.0f))
	{
		return 2.0f;
	}
	return 1.0f;
}

// vr_arena.qc:959
float VR_ARENA_ArmourPieces (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourPieces);
	float past = qbi::max_ (0.0f, xWave - qc::VR_ARENA_ArmourFrom ());
	return qc::clamp (2.0f + qbi::floor ((past * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f)) / qk::AR_ARM_PIECE_W), 2.0f, 10.0f);
}

// vr_arena.qc:967
void VR_ARENA_ArmourRoll (float xWave, float xBoss, float xBossWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourRoll);
	float c = qc::VR_ARENA_ArmourChance (xWave);
	float best = qc::VR_ARENA_ArmourBest (xWave);
	float n = qc::VR_ARENA_ArmourPieces (xWave);
	G->ar_arm_type = 0.0f;
	G->ar_arm_mask = 0.0f;
	if (c <= 0.0f)
	{
		return;
	}
	if (xBoss != 0.0f)
	{
		G->ar_arm_type = qbi::min_ (3.0f, best + 1.0f);
		n = qbi::min_ (10.0f, n + qk::AR_ARM_BOSS_PCS);
	}
	else
	{
		if (xBossWave != 0.0f)
		{
			c = qc::clamp (c + (qk::AR_ARM_GUARD * qc::VR_ARENA_Opt_ArmourScale ()), 0.0f, qk::AR_ARM_CAP);
		}
		G->ar_arm_seq = G->ar_arm_seq + 1.0f;
		float r = G->ar_arm_off + (G->ar_arm_seq * 0.754877687f);
		float rt = G->ar_arm_off + (G->ar_arm_seq * 0.569840312f);
		if ((r - qbi::floor (r)) >= c)
		{
			return;
		}
		G->ar_arm_type = 1.0f + qbi::min_ (best - 1.0f, qbi::floor ((rt - qbi::floor (rt)) * best));
	}
	G->ar_arm_mask = 3.0f;
	float need = n - 2.0f;
	float i = 2.0f;
	while (frame.turn () && (i < 10.0f) && (need > 0.0f))
	{
		if ((qc::VR_ARENA_Rand () * (10.0f - i)) < need)
		{
			float t91 = qc::VR_AgArmor_Bit (i);
			G->ar_arm_mask = (float)((int)G->ar_arm_mask | (int)t91);
			need = need - 1.0f;
		}
		i = i + 1.0f;
	}
}

// vr_arena.qc:1008
void VR_ARENA_PlanArmour (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlanArmour);
	float s1 = G->ar_s1;
	float s2 = G->ar_s2;
	float s3 = G->ar_s3;
	float bw = qc::VR_ARENA_IsBossWave (xWave);
	if (qc::VR_ARENA_ArmourChance (xWave) <= 0.0f)
	{
		return;
	}
	qc::VR_ARENA_ArmourSeed (xWave);
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (!qc::VR_ARENA_ClassicArms (game::at (G->ar_plan_kind, i)))
		{
		}
		else
		{
			qc::VR_ARENA_ArmourRoll (xWave, game::at (G->ar_plan_boss, i) > 0.0f, bw);
			game::ref (G->ar_plan_armour, i) = G->ar_arm_type;
			game::ref (G->ar_plan_amask, i) = G->ar_arm_mask;
		}
		i = i + 1.0f;
	}
	G->ar_s1 = s1;
	G->ar_s2 = s2;
	G->ar_s3 = s3;
}

// vr_arena.qc:1031
float VR_ARENA_ArmourWorth (float xScore, float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourWorth);
	return qc::VR_ARENA_SkillWhole (xScore * (1.0f + (qk::AR_ARM_PAY * qc::clamp (xType, 0.0f, 3.0f))));
}

// vr_arena.qc:1041
void VR_ARENA_PlanFoes (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlanFoes);
	float n, i;
	float boss = qc::VR_ARENA_IsBossWave (xWave);
	// (a boss wave's marked big ones: one, two at Nightmare)
	float nb = 1.0f;
	G->ar_plan_n = 0.0f;
	qc::VR_ARENA_SeedWaves (xWave);
	if (boss != 0.0f)
	{
		float bk = qc::VR_ARENA_BossKind (xWave);
		nb = qc::VR_ARENA_BossTwice () != 0.0f ? 2.0f : 1.0f;
		i = 0.0f;
		while (frame.turn () && (i < nb))
		{
			qc::VR_ARENA_PlanAdd (bk, bk == qk::AR_SP_ENFORCER ? qc::VR_ARENA_PickBossGun (xWave) : 0.0f, 1.0f + i);
			i = i + 1.0f;
		}
	}
	if (xWave == 1.0f)
	{
		// (one or two grunts, all of them unarmed)
		n = qc::VR_ARENA_WaveCount (1.0f + float (qc::VR_ARENA_Rand () < 0.5f));
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, AR_FIST, 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qk::AR_FIST, 0.0f);
			i = i + 1.0f;
		}
		return;
	}
	if (xWave == 2.0f)
	{
		n = qc::VR_ARENA_WaveCount (2.0f);
		if (n < 2.0f)
		{
			qc::VR_ARENA_PlanAdd (qk::AR_SP_GRUNT, WID_NAILPISTOL, 0.0f);
			return;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_GRUNT, qk::AR_FIST, 0.0f);
		i = 1.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (qk::AR_SP_GRUNT, WID_NAILPISTOL, 0.0f);
			i = i + 1.0f;
		}
		return;
	}
	if (xWave == 3.0f)
	{
		n = qc::VR_ARENA_WaveCount (3.0f + float (qc::VR_ARENA_Rand () < 0.5f));
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickEarlyGun(3), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickEarlyGun (3.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ZOMBIE, 0.0f, 0.0f);
		return;
	}
	if (xWave == 4.0f)
	{
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickEarlyGun(4), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickEarlyGun (4.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_KNIGHT, 0.0f, 0.0f);
		return;
	}
	// (its boss, an enforcer with a gun, was planned above)
	if (xWave == 5.0f)
	{
		n = qc::VR_ARENA_WaveCount (3.0f + float (qc::VR_ARENA_Rand () < 0.5f));
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(5), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (5.0f), 0.0f);
			i = i + 1.0f;
		}
		return;
	}
	if (xWave == 6.0f)
	{
		n = qc::VR_ARENA_WaveCount (3.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(6), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (6.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ENFORCER, qc::VR_ARENA_PickGun (6.0f), 0.0f);
		qc::VR_ARENA_PlanAdd (qk::AR_SP_DOG, 0.0f, 0.0f);
		return;
	}
	if (xWave == 7.0f)
	{
		n = qc::VR_ARENA_WaveCount (3.0f + float (qc::VR_ARENA_Rand () < 0.400000006f));
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(7), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (7.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ENFORCER, qc::VR_ARENA_PickGun (7.0f), 0.0f);
		qc::VR_ARENA_PlanAdd (qk::AR_SP_DOG, 0.0f, 0.0f);
		return;
	}
	if (xWave == 8.0f)
	{
		n = qc::VR_ARENA_WaveCount (3.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(8), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (8.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ENFORCER, qc::VR_ARENA_PickGun (8.0f), 0.0f);
		qc::VR_ARENA_PlanAdd (qk::AR_SP_KNIGHT, 0.0f, 0.0f);
		qc::VR_ARENA_PlanAdd (qk::AR_SP_OGRE, 0.0f, 0.0f);
		return;
	}
	if (xWave == 9.0f)
	{
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(9), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (9.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ZOMBIE, 0.0f, 0.0f);
		qc::VR_ARENA_PlanAdd (qk::AR_SP_OGRE, 0.0f, 0.0f);
		return;
	}
	// (its boss, an ogre, was planned above)
	if (xWave == 10.0f)
	{
		n = qc::VR_ARENA_WaveCount (2.0f);
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (qk::AR_SP_ENFORCER, qc::VR_ARENA_PickGun (10.0f), 0.0f);
			i = i + 1.0f;
		}
		n = qc::VR_ARENA_WaveCount (2.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(10), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (10.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_DOG, 0.0f, 0.0f);
		return;
	}
	if (xWave == 11.0f)
	{
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(11), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (11.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ENFORCER, qc::VR_ARENA_PickGun (11.0f), 0.0f);
		n = qc::VR_ARENA_WaveCount (2.0f);
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (qk::AR_SP_OGRE, 0.0f, 0.0f);
			i = i + 1.0f;
		}
		return;
	}
	if (xWave == 12.0f)
	{
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(12), 0); }
		i = 0.0f;
		while (frame.turn () && (i < n))
		{
			qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (12.0f), 0.0f);
			i = i + 1.0f;
		}
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ENFORCER, qc::VR_ARENA_PickGun (12.0f), 0.0f);
		qc::VR_ARENA_PlanAdd (qk::AR_SP_FIEND, 0.0f, 0.0f);
		qc::VR_ARENA_PlanAdd (qk::AR_SP_KNIGHT, 0.0f, 0.0f);
		return;
	}
	n = qc::VR_ARENA_WaveCount (qc::clamp (4.0f + qbi::floor ((xWave - 13.0f) / 4.0f), 1.0f, 7.0f));
	// (its boss or bosses take a place)
	if (boss != 0.0f)
	{
		n = qbi::max_ (1.0f, n - nb);
	}
	// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(xWave), 0); }
	i = 0.0f;
	while (frame.turn () && (i < n))
	{
		qc::VR_ARENA_PlanAdd (0.0f, qc::VR_ARENA_PickGun (xWave), 0.0f);
		i = i + 1.0f;
	}
	float nenf = qc::VR_ARENA_WaveCount (qc::clamp (1.0f + qbi::floor ((xWave - 13.0f) / 8.0f), 1.0f, 3.0f));
	i = 0.0f;
	while (frame.turn () && (i < nenf))
	{
		qc::VR_ARENA_PlanAdd (qk::AR_SP_ENFORCER, qc::VR_ARENA_PickGun (xWave), 0.0f);
		i = i + 1.0f;
	}
	float nclass = qc::VR_ARENA_WaveCount (qc::clamp (1.0f + qbi::floor ((xWave - 13.0f) / 8.0f), 1.0f, 3.0f));
	i = 0.0f;
	while (frame.turn () && (i < nclass))
	{
		qc::VR_ARENA_PlanAdd (qc::VR_ARENA_ClassicKind (xWave, i), 0.0f, 0.0f);
		i = i + 1.0f;
	}
}

// vr_arena.qc:1187
void VR_ARENA_PlanTrickle (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlanTrickle);
	float free = 0.0f;
	float j = 0.0f;
	while (frame.turn () && (j < G->ar_plan_n))
	{
		game::ref (G->ar_plan_dealt, j) = 0.0f;
		if (qc::VR_ARENA_ClassicArms (game::at (G->ar_plan_kind, j)) && !game::at (G->ar_plan_boss, j))
		{
			free = free + 1.0f;
		}
		j = j + 1.0f;
	}
	G->ar_trickle_n = 0.0f;
	// for(i = AR_GUN_N - 1; i >= 0 && free > 0; i--)
	float i = 33.0f;
	while (frame.turn () && (i >= 0.0f) && (free > 0.0f))
	{
		float c = qc::VR_ARENA_GunCarriers (i, xWave);
		while (frame.turn () && (c > 0.0f) && (free > 0.0f))
		{
			// (the pick'th humanoid still free)
			float t0 = free - 1.0f;
			F (OFS_RETURN) = qbi::floor (qc::VR_ARENA_Rand () * free);
			float pick = qbi::min_ (t0, F (OFS_RETURN));
			j = 0.0f;
			while (frame.turn () && (j < G->ar_plan_n))
			{
				t0 = !qc::VR_ARENA_ClassicArms ((F (OFS_RETURN) = game::at (G->ar_plan_kind, j)));
				if (!QI (t0))
				{
					F (OFS_RETURN) = game::at (G->ar_plan_boss, j);
				}
				t0 = t0 || F (OFS_RETURN);
				if (!QI (t0))
				{
					F (OFS_RETURN) = game::at (G->ar_plan_dealt, j);
				}
				if (t0 || F (OFS_RETURN))
				{
				}
				else
				{
					if (pick <= 0.0f)
					{
						break;
					}
					pick = pick - 1.0f;
				}
				j = j + 1.0f;
			}
			// (a run's row: one of its codes)
			float wid = qc::VR_ARENA_GunDeal (i);
			game::ref (G->ar_plan_gun, j) = wid;
			F (OFS_RETURN) = qc::VR_ARENA_WeaponTier (game::at (G->ar_plan_kind, j), wid);
			game::ref (G->ar_plan_tier, j) = F (OFS_RETURN);
			game::ref (G->ar_plan_dealt, j) = 1.0f;
			free = free - 1.0f;
			c = c - 1.0f;
			G->ar_trickle_n = G->ar_trickle_n + 1.0f;
		}
		i = i + -1.0f;
	}
}

// vr_arena.qc:1224
void VR_ARENA_Plan (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Plan);
	if (G->ar_preset_n > 0.0f)
	{
		qc::VR_ARENA_PresetPlan (xWave);
		qc::VR_ARENA_PlanOgres (xWave);
		return;
	}
	if (qc::VR_ARENA_DirOn () != 0.0f)
	{
		// (the budget director's: vr_arena_director.qc)
		qc::VR_ARENA_DirPlan (xWave);
		qc::VR_ARENA_PlanOgres (xWave);
		return;
	}
	// (the pool's weights worked out afresh for this plan: VR_ARENA_PickGun)
	G->ar_gw_wave = -1.0f;
	G->ar_gw_planning = 1.0f;
	qc::VR_ARENA_PlanFoes (xWave);
	qc::VR_ARENA_PlanTrickle (xWave);
	qc::VR_ARENA_PlanArmour (xWave);
	qc::VR_ARENA_PlanOgres (xWave);
	G->ar_gw_planning = 0.0f;
}

// vr_arena.qc:1286
float VR_ARENA_ArmedRow (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmedRow);
	if (xKind == qk::AR_SP_GRUNT)
	{
		return 0.0f;
	}
	if (xKind == qk::AR_SP_ENFORCER)
	{
		return 1.0f;
	}
	if (xKind == qk::AR_SP_AKNIGHT)
	{
		return 2.0f;
	}
	if (xKind == qk::AR_SP_ADKNIGHT)
	{
		return 3.0f;
	}
	if (xKind == VR_ARENA_KIND_OGRE)
	{
		return armed::ogre;
	}
	return -1.0f;
}

// vr_arena.qc:1295
float VR_ARENA_KindCount ()
{
	const FnFrame frame (fnum::VR_ARENA_KindCount);
	// float() VR_ARENA_KindCount = { return VR_WAVE_KINDS_N; }
	return 15.0f;
}

// vr_arena.qc:1296
Str VR_ARENA_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_KindName);
	// string(float xKind) VR_ARENA_KindName = { return VR_WAVE_KINDS[max(0, min(VR_WAVE_KINDS_N - 1, xKind))].name; }
	return Str (I (g::VR_WAVE_KINDS_ + game::arrayIndex (qbi::max_ (0.0f, qbi::min_ (14.0f, xKind)) * 4.0f, 60)));
}

// vr_arena.qc:1300
float VR_ARENA_PresetWave (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetWave);
	float w = qbi::max_ (xWave, 1.0f) - 1.0f;
	if (w < G->ar_preset_n)
	{
		return w;
	}
	if (G->ar_preset_after == qk::AR_AFTER_LOOP)
	{
		return qc::VR_ARENA_Mod (w, G->ar_preset_n);
	}
	return G->ar_preset_n - 1.0f;
}

// vr_arena.qc:1309
float VR_ARENA_WeaponCode (Str xName, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WeaponCode);
	float code = 1.0f;
	while (frame.turn () && (code < 128.0f))
	{
		if (qc::VR_AM_UiWeapon (xRow, code) && QCPP_SEQ (qc::VR_AM_UiWeaponName (code), xName))
		{
			return code;
		}
		code = code + 1.0f;
	}
	return 0.0f;
}

// vr_arena.qc:1320
float VR_ARENA_PresetEntry (float w, float e, float xReport)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetEntry);
	int why = bi::arenawavesfield (w, e, qk::AR_F_BAD).id ();
	int kindName = bi::arenawavesfield (w, e, qk::AR_F_KIND).id ();
	G->ar_pe_kind = qc::VR_WaveKind_ByName (Str (kindName));
	if (QCPP_SEQ (why, qstr::empty) && (G->ar_pe_kind < 0.0f))
	{
		why = bi::sprintf (qstr::unknown_kind_s, kindName).id ();
	}
	G->ar_pe_gun = qk::AR_FIST;
	G->ar_pe_gun2 = 0.0f;
	G->ar_pe_armour = 0.0f;
	G->ar_pe_pieces = 0.0f;
	if (QCPP_SEQ (why, qstr::empty))
	{
		float row = qc::VR_ARENA_ArmedRow (G->ar_pe_kind);
		if (row >= 0.0f)
		{
			int gunName = bi::arenawavesfield (w, e, qk::AR_F_MAIN).id ();
			if (QCPP_SEQ (gunName, qstr::random))
			{
				G->ar_pe_gun = 0.0f;
			}
			else if (QI (QCPP_SNE (gunName, qstr::none)))
			{
				G->ar_pe_gun = qc::VR_ARENA_WeaponCode (Str (gunName), row);
				if (!QI (G->ar_pe_gun))
				{
					why = bi::sprintf (qstr::unknown_weapon_s_for_s, gunName, kindName).id ();
				}
			}
			gunName = bi::arenawavesfield (w, e, qk::AR_F_OFF).id ();
			float t1 = QCPP_SNE (gunName, qstr::none);
			if (QCPP_SEQ (why, qstr::empty) && t1)
			{
				G->ar_pe_gun2 = qc::VR_ARENA_WeaponCode (Str (gunName), row);
				if (!QI (G->ar_pe_gun2))
				{
					why = bi::sprintf (qstr::unknown_off_hand_weapon_s_for, gunName, kindName).id ();
				}
				else
				{
					float t0 = G->ar_pe_gun <= 0.0f;
					if (!QI (t0))
					{
						t1 = qc::VR_AM_UiWeapon (row, G->ar_pe_gun);
						t1 = !qc::VR_AM_UiPairs (t1, qc::VR_AM_UiWeapon (row, G->ar_pe_gun2));
					}
					if ((t0 || t1) && !(row == armed::ogre && qc::VR_ARENA_OgrePairs (G->ar_pe_gun, G->ar_pe_gun2)))
					{
						why = bi::sprintf (qstr::s_doesn_t_pair_with_the, gunName).id ();
					}
					// ar_pe_armour = stof(arenawavesfield(w, e, AR_F_ARMOUR));
				}
			}
			if (row == armed::ogre)
			{
				if (G->ar_pe_gun < 0.0f)
				{
					G->ar_pe_gun = armed::chainsaw; // (none said: its own two)
					G->ar_pe_gun2 = armed::grenadeLauncher;
				}
				else if (G->ar_pe_gun2 == armed::chainsaw || G->ar_pe_gun2 == VR_ARENA_DRILL)
				{
					// (its saw in its right hand, whichever hand the preset says)
					const float gun = G->ar_pe_gun;
					G->ar_pe_gun = G->ar_pe_gun2;
					G->ar_pe_gun2 = gun;
				}
			}
			G->ar_pe_armour = bi::stof (bi::arenawavesfield (w, e, 3.0f));
			G->ar_pe_pieces = bi::stof (bi::arenawavesfield (w, e, qk::AR_F_PIECES));
		}
	}
	int infectName = bi::arenawavesfield (w, e, qk::AR_F_INFECTED).id ();
	G->ar_pe_infect = qc::VR_Infect_ByName (Str (infectName));
	if (QCPP_SEQ (why, qstr::empty) && (G->ar_pe_infect < 0.0f))
	{
		why = bi::sprintf (qstr::unknown_infection_s, infectName).id ();
	}
	G->ar_pe_count = qbi::max_ (0.0f, bi::stof (bi::arenawavesfield (w, e, qk::AR_F_COUNT)));
	G->ar_pe_boss = bi::stof (bi::arenawavesfield (w, e, qk::AR_F_BOSS)) != 0.0f;
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		if (xReport != 0.0f)
		{
			bi::arenawavesreport (bi::sprintf (qstr::arena_preset_wave_g_entry_g, w + 1.0f, e + 1.0f, why));
		}
		return 0.0f;
	}
	return 1.0f;
}

// vr_arena.qc:1369
float VR_ARENA_PresetIsBossWave (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetIsBossWave);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float w = qc::VR_ARENA_PresetWave (xWave);
	float n = bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f));
	float e = 0.0f;
	while (frame.turn () && (e < n))
	{
		bool t0 = bi::stof (bi::arenawavesfield (w, e, qk::AR_F_BOSS)) != 0.0f;
		if (t0)
		{
			t1 = bi::stof (bi::arenawavesfield (w, e, qk::AR_F_COUNT)) > 0.0f;
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = QCPP_SEQ (bi::arenawavesfield (w, e, qk::AR_F_BAD).id (), qstr::empty);
		}
		if (t0 && t1)
		{
			return 1.0f;
		}
		e = e + 1.0f;
	}
	return 0.0f;
}

// vr_arena.qc:1382
Str VR_ARENA_PresetBossName (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetBossName);
	float w = qc::VR_ARENA_PresetWave (xWave);
	float n = bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f));
	float e = 0.0f;
	while (frame.turn () && (e < n))
	{
		if (bi::stof (bi::arenawavesfield (w, e, qk::AR_F_BOSS)) != 0.0f)
		{
			return bi::arenawavesfield (w, e, qk::AR_F_KIND);
		}
		e = e + 1.0f;
	}
	return qstr::empty;
}

// vr_arena.qc:1396
void VR_ARENA_PresetCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetCheck);
	G->ar_preset_after = bi::stof (bi::arenawavesfield (-1.0f, -1.0f, 0.0f));
	G->vr_ar_preset_skipped = 0.0f;
	G->vr_ar_preset_foes = 0.0f;
	float w = 0.0f;
	while (frame.turn () && (w < G->ar_preset_n))
	{
		float n = bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f));
		float foes = 0.0f;
		float e = 0.0f;
		while (frame.turn () && (e < n))
		{
			if (!QI (qc::VR_ARENA_PresetEntry (w, e, 1.0f)))
			{
				G->vr_ar_preset_skipped = G->vr_ar_preset_skipped + 1.0f;
			}
			else
			{
				foes = foes + G->ar_pe_count;
				qc::VR_Infect_Precache (G->ar_pe_infect);
				float row = qc::VR_ARENA_ArmedRow (G->ar_pe_kind);
				if (row >= 0.0f)
				{
					qc::VR_AM_Row (row);
					bi::precache_model (G->vr_am_model);
					// (adhead: an armed AD knight's own head)
					if (QCPP_SNE (qc::VR_AM_RowHead (G->vr_am_kind), qstr::empty))
					{
						bi::precache_model (qc::VR_AM_RowHead (G->vr_am_kind));
					}
				}
			}
			e = e + 1.0f;
		}
		// if(foes > AR_PLAN_MAX)
		if (foes > 40.0f)
		{
			// arenawavesreport(sprintf("arena preset: wave %g holds %g foes: only the first %g come\n", w + 1, foes, AR_PLAN_MAX));
			bi::arenawavesreport (bi::sprintf (qstr::arena_preset_wave_g_holds_g, w + 1.0f, foes, 40.0f));
			// foes = AR_PLAN_MAX;
			foes = 40.0f;
		}
		if (foes <= 0.0f)
		{
			bi::arenawavesreport (bi::sprintf (qstr::arena_preset_wave_g_has_no, w + 1.0f));
		}
		G->vr_ar_preset_foes = G->vr_ar_preset_foes + foes;
		w = w + 1.0f;
	}
	bi::arenawavesreport (
	    bi::sprintf (qstr::arena_preset_g_waves_g_foes, G->ar_preset_n, G->vr_ar_preset_foes, G->vr_ar_preset_skipped));
}

// vr_arena.qc:1435
void VR_ARENA_PresetPlan (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetPlan);
	float t90;
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t2 = F (77512); // (read before written on a path: the VM's slot)
	float t0;
	// (a preset's random armour: this wave's rolls)
	qc::VR_ARENA_SeedWaves (xWave);
	G->ar_plan_n = 0.0f;
	G->ar_trickle_n = 0.0f;
	float w = qc::VR_ARENA_PresetWave (xWave);
	// float n = min(stof(arenawavesfield(w, -1, 0)), AR_ENTRY_MAX);
	float n = qbi::min_ (bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f)), 64.0f);
	float e = 0.0f;
	while (frame.turn () && (e < n))
	{
		bi::stof (bi::arenawavesfield (w, e, qk::AR_F_DELAY));
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		game::ref (G->ar_pe_delays, e) = F (OFS_RETURN);
		game::ref (G->ar_pe_used, e) = 0.0f;
		e = e + 1.0f;
	}
	float pick = 0.0f;
	while (frame.turn () && (pick < n))
	{
		float best = -1.0f;
		e = 0.0f;
		while (frame.turn () && (e < n))
		{
			t0 = !game::at (G->ar_pe_used, e);
			if (QI (t0))
			{
				t1 = best < 0.0f;
				if (!QI (t1))
				{
					t2 = game::at (G->ar_pe_delays, e);
					t2 = t2 < game::at (G->ar_pe_delays, best);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				best = e;
			}
			e = e + 1.0f;
		}
		game::ref (G->ar_pe_used, best) = 1.0f;
		if (!QI (qc::VR_ARENA_PresetEntry (w, best, 0.0f)))
		{
			// for(c = 0; c < ar_pe_count && ar_plan_n < AR_PLAN_MAX; c++)
		}
		else
		{
			float c = 0.0f;
			while (frame.turn ())
			{
				t1 = G->ar_plan_n < 40.0f;
				if (!((c < G->ar_pe_count) && t1))
					break;
				float i = G->ar_plan_n;
				qc::VR_ARENA_PlanAdd (G->ar_pe_kind, G->ar_pe_gun, G->ar_pe_boss);
				game::ref (G->ar_plan_gun2, i) = G->ar_pe_gun2;
				game::ref (G->ar_plan_infect, i) = G->ar_pe_infect;
				F (OFS_RETURN) = game::at (G->ar_pe_delays, best);
				game::ref (G->ar_plan_at, i) = F (OFS_RETURN);
				t0 = G->ar_pe_armour > 0.0f;
				if (QI (t0))
				{
					t90 = qc::VR_ARENA_ArmsHumanoid (G->ar_pe_kind);
				}
				if (t0 && t90)
				{
					float ternary = G->ar_pe_armour >= 4.0f ? 1.0f + qbi::floor (qc::VR_ARENA_Rand () * 2.99900007f)
					                                        : G->ar_pe_armour;
					game::ref (G->ar_plan_armour, i) = ternary;
					float mask = G->ar_pe_pieces;
					// (random: the cuirass, the helmet and any of the rest, as the toolgun's)
					if (mask < 0.0f)
					{
						mask = 3.0f;
						float b = 2.0f;
						while (frame.turn () && (b < qk::VR_AR_PIECES))
						{
							if (qc::VR_ARENA_Rand () < 0.5f)
							{
								mask = (float)((int)mask | (int)qc::VR_AgArmor_Bit (b));
							}
							b = b + 1.0f;
						}
					}
					game::ref (G->ar_plan_amask, i) = mask;
				}
				c = c + 1.0f;
			}
		}
		pick = pick + 1.0f;
	}
}

// vr_arena.qc:1488
float VR_ARENA_AnyPlayerUp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_AnyPlayerUp);
	// float() VR_ARENA_AnyPlayerUp = { return VR_PlayerAlive() != world; }
	int t90 = qc::VR_PlayerAlive ().ofs ();
	return t90 != G->world.ofs ();
}

// vr_arena.qc:1499
void VR_ARENA_Show (Ent xPlayer, Str xText, float xSecs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Show);
	bi::viewmessage (xPlayer, xText, xSecs, qk::AR_MSG_KIND);
	G->ar_said_n = G->ar_said_n + 1.0f;
	bi::dprint (bi::sprintf (qstr::arena_s, xText));
}

// vr_arena.qc:1506
void VR_ARENA_ShowAll (Str xText, float xSecs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ShowAll);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		bi::viewmessage (Ent (p), xText, xSecs, qk::AR_MSG_KIND);
		G->ar_said_n = G->ar_said_n + 1.0f;
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	bi::dprint (bi::sprintf (qstr::arena_s, xText));
}

// vr_arena.qc:1512
void VR_ARENA_PrintAll (Str xText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PrintAll);
	// void(string xText) VR_ARENA_PrintAll = { VR_ARENA_ShowAll(xText, AR_SAY); }
	qc::VR_ARENA_ShowAll (xText, qk::AR_SAY);
}

// vr_arena.qc:1516
Ent VR_ARENA_MapSpot (Str xClassname, float xIndex)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_MapSpot);
	int e = bi::find (G->world, fld::classname, xClassname).ofs ();
	float total = 0.0f;
	while (frame.turn () && e)
	{
		total = total + 1.0f;
		e = bi::find (Ent (e), fld::classname, xClassname).ofs ();
	}
	if (!QI (total))
	{
		return G->world;
	}
	float want = qc::VR_ARENA_Mod (xIndex, total);
	e = bi::find (G->world, fld::classname, xClassname).ofs ();
	while (frame.turn () && (want > 0.0f))
	{
		e = bi::find (Ent (e), fld::classname, xClassname).ofs ();
		want = want - 1.0f;
	}
	return Ent (e);
}

// vr_arena.qc:1530
float VR_ARENA_SpotCount (float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpotCount);
	float total = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::info_arena_spawn).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->kind == xWant)
		{
			total = total + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::info_arena_spawn).ofs ();
	}
	return total;
}

// vr_arena.qc:1543
Ent VR_ARENA_SpawnSpot (float xWant, float xIndex)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnSpot);
	float total = qc::VR_ARENA_SpotCount (xWant);
	if ((!total) || (xIndex >= total))
	{
		return G->world;
	}
	int e = bi::find (G->world, fld::classname, qstr::info_arena_spawn).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->kind == xWant)
		{
			if (xIndex <= 0.0f)
			{
				return Ent (e);
			}
			xIndex = xIndex - 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::info_arena_spawn).ofs ();
	}
	return G->world;
}

// vr_arena.qc:1564
glm::vec3 VR_ARENA_RingDir (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_RingDir);
	// vector(float i) VR_ARENA_RingDir = { return AR_RING_DIRS[VR_ARENA_Mod(i, AR_RING_MAX)]; }
	float t0 = qc::VR_ARENA_Mod (i, 8.0f) * 3.0f;
	return QV (g::AR_RING_DIRS_ + game::arrayIndex (t0 / 3.0f, 8) * 3);
}

// vr_arena.qc:1570
glm::vec3 VR_ARENA_Aside (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Aside);
	// vector(float i) VR_ARENA_Aside = { return AR_ASIDE_STEP * AR_ASIDE_DIRS[VR_ARENA_Mod(i, AR_ASIDE_MAX)]; }
	float t0 = qc::VR_ARENA_Mod (i, 5.0f) * 3.0f;
	return 48.0f * QV (g::AR_ASIDE_DIRS_ + game::arrayIndex (t0 / 3.0f, 5) * 3);
}

// vr_arena.qc:1591
void VR_ARENA_Tfog (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Tfog);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteVec3 (to::everyoneLossy (), xAt);
	int s = bi::spawn ().ofs ();
	bi::setorigin (Ent (s), xAt);
	// (its sound, then it goes)
	Ent (s).set (&qfields::think, game::Fn (fnum::play_teleport));
	Ent (s).set (&qfields::nextthink, G->time + 0.00999999978f);
}

// vr_arena.qc:1603
float VR_ARENA_Blocks (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Blocks);
	return E (e)->modelindex && (E (e)->solid != qk::SOLID_BSP) &&
	       QCPP_SNE (bi::substring (E (e)->model, 0.0f, 1.0f).id (), qstr::star);
}

// vr_arena.qc:1609
Ent VR_ARENA_BoxBlocker (glm::vec3 xLo, glm::vec3 xHi, Ent xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BoxBlocker);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	RadiusList inRange (0.5f * (xLo + xHi), qk::AR_CLEAR_R + (0.5f * qbi::vlen (xHi - xLo)));
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t0 = e != xSkip.ofs ();
		if (QI (t0))
		{
			t1 = QCPP_ENOT (xSkip) || ((E (e)->owner != xSkip) && (e != E (xSkip)->vr_ag_prop.ofs ()));
		}
		t0 = (t0 && t1) && qc::VR_ARENA_Blocks (Ent (e));
		if (QI (t0))
		{
			t1 = E (e)->absmin.x < xHi.x;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->absmax.x > xLo.x;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->absmin.y < xHi.y;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->absmax.y > xLo.y;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->absmin.z < xHi.z;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->absmax.z > xLo.z;
		}
		if (t0 && t1)
		{
			return Ent (e);
		}
		e = inRange.next ();
	}
	return G->world;
}

// vr_arena.qc:1627
float VR_ARENA_FoeBoxClear (glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FoeBoxClear);
	glm::vec3 at = o + glm::vec3 (0.0f, 0.0f, 32.0f);
	// vector lo = at + (ar_place_big ? '-32 -32 -24' : '-16 -16 -24') - AR_CLEAR_PAD * '1 1 1' - ar_place_drop * '0 0 1';
	glm::vec3 lo = ((at +
	                 (G->ar_place_big != 0.0f ? glm::vec3 (-32.0f, -32.0f, -24.0f) : glm::vec3 (-16.0f, -16.0f, -24.0f))) -
	                glm::vec3 (8.0f, 8.0f, 8.0f)) -
	               (G->ar_place_drop * glm::vec3 (0.0f, 0.0f, 1.0f));
	// vector hi = at + (ar_place_big ? '32 32 64' : '16 16 40') + AR_CLEAR_PAD * '1 1 1';
	glm::vec3 hi = (at + (G->ar_place_big != 0.0f ? glm::vec3 (32.0f, 32.0f, 64.0f) : glm::vec3 (16.0f, 16.0f, 40.0f))) +
	               glm::vec3 (8.0f, 8.0f, 8.0f);
	int t90 = qc::VR_ARENA_BoxBlocker (lo, hi, G->world).ofs ();
	return t90 == G->world.ofs ();
}

// vr_arena.qc:1637
void VR_ARENA_ScanSpawn (Ent xNew, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ScanSpawn);
	G->ar_spawn_scans = G->ar_spawn_scans + 1.0f;
	// (the engine links boxes 1 wider every way: these are the true ones)
	int b = qc::VR_ARENA_BoxBlocker (E (xNew)->absmin + glm::vec3 (2.0f, 2.0f, 2.0f),
	                                 E (xNew)->absmax - glm::vec3 (2.0f, 2.0f, 2.0f),
	                                 xNew)
	            .ofs ();
	if (b == G->world.ofs ())
	{
		return;
	}
	G->ar_overlaps = G->ar_overlaps + 1.0f;
	float t0 = bi::vtos (E (xNew)->origin).bits ();
	float t1 = bi::vtos (E (xNew)->absmin).bits ();
	bi::vtos (E (xNew)->absmax);
	bi::dprint (bi::sprintf (qstr::arena_overlap_s_at_s_s, xWhat, t0, t1, F (OFS_RETURN), E (b)->classname.bits ()));
	t0 = bi::vtos (E (b)->origin).bits ();
	t1 = bi::vtos (E (b)->absmin).bits ();
	bi::vtos (E (b)->absmax);
	bi::dprint (bi::sprintf (qstr::at_s_s_s_solid_g, t0, t1, F (OFS_RETURN), E (b)->solid, E (b)->health));
}

// vr_arena.qc:1649
float VR_ARENA_PlaceTaken (glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlaceTaken);
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->health > 0.0f)
		{
			glm::vec3 d = E (e)->origin - o;
			// (apart on the ground it stands on: a foe on the floor below is not in this place)
			d.z = 0.0f;
			// if(vlen(d) < AR_PLACE_GAP) { return 1; }
			if (qbi::vlen (d) < 48.0f)
			{
				return 1.0f;
			}
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// (anything else standing there: a foe of an earlier wave, the player, a gun)
	return float (!qc::VR_ARENA_FoeBoxClear (o));
}

// vr_arena.qc:1664
Ent VR_ARENA_ItemSpot (float xIndex)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ItemSpot);
	// entity(float xIndex) VR_ARENA_ItemSpot { return VR_ARENA_MapSpot("info_arena_item", xIndex); }
	return qc::VR_ARENA_MapSpot (qstr::info_arena_item, xIndex);
}

// vr_arena.qc:1670
float VR_ARENA_HasFloor (glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_HasFloor);
	bi::traceline (o + glm::vec3 (0.0f, 0.0f, 4.0f), o + glm::vec3 (0.0f, 0.0f, -600.0f), 1.0f, G->world);
	return (!G->trace_allsolid) && (!G->trace_startsolid) && (G->trace_fraction < 1.0f);
}

// vr_arena.qc:1678 (one player's; VR_ARENA_PlaceSeen below asks for each)
float VR_ARENA_PlaceSeenBy (glm::vec3 o, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlaceSeen);
	float ternary;
	int p = xBy.ofs ();
	glm::vec3 eye = E (p)->origin + E (p)->view_ofs;
	// (about a foe's chest)
	glm::vec3 at = o + glm::vec3 (0.0f, 0.0f, 24.0f);
	glm::vec3 d = at - eye;
	if (qbi::vlen (d) < qk::AR_NEAR)
	{
		return 2.0f;
	}
	bi::makevectors (E (p)->v_angle);
	if (qdot (qbi::normalize (d), G->v_forward) < qk::AR_VIEW_COS)
	{
		return 0.0f;
	}
	bi::traceline (eye, at, 1.0f, Ent (p));
	if (G->trace_fraction < 1.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// A place as the players see it, the worst for any living one: 2 too near, 1 in sight, 0 neither.
float VR_ARENA_PlaceSeen (glm::vec3 o)
{
	QCPP_VM ();
	float worst = 0.0f;
	for (Ent p = qc::VR_Player (); p && worst < 2.0f; p = qc::VR_NextPlayer (p))
	{
		if (p->health > 0.0f && !p->deadflag)
		{
			worst = qbi::max_ (worst, qc::VR_ARENA_PlaceSeenBy (o, p));
		}
	}
	return worst;
}

// vr_arena.qc:1700
glm::vec3 VR_ARENA_SpawnPlace (float xHigh)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnPlace);
	float used;
	glm::vec3 ternary_77528;
	bool t2;
	float want = xHigh != 0.0f ? 2.0f : 1.0f;
	float total = qc::VR_ARENA_SpotCount (want);
	if (xHigh != 0.0f)
	{
		used = G->ar_used_high;
		G->ar_used_high = G->ar_used_high + 1.0f;
	}
	else
	{
		used = G->ar_used_ground;
		G->ar_used_ground = G->ar_used_ground + 1.0f;
	}
	float pass = 0.0f;
	while (frame.turn () && (pass < 3.0f))
	{
		float k = 0.0f;
		while (frame.turn () && (k < total))
		{
			int e = qc::VR_ARENA_SpawnSpot (want, qc::VR_ARENA_Mod ((used + G->ar_wave) + k, total)).ofs ();
			// (out of this kind of place: the ring below)
			if (!e)
			{
				break;
			}
			glm::vec3 here = E (e)->origin;
			G->ar_place_drop = 0.0f;
			// (over a high place: it drops onto the ledge it belongs to)
			if (xHigh && (E (e)->kind == 2.0f))
			{
				here.z = here.z + 96.0f;
				G->ar_place_drop = 96.0f;
			}
			if (qc::VR_ARENA_PlaceTaken (here) != 0.0f)
			{
			}
			else
			{
				float seen = qc::VR_ARENA_PlaceSeen (here);
				t2 = seen != 0.0f;
				if (((pass == 0.0f) && t2) || ((pass == 1.0f) && (seen == 2.0f)))
				{
					// (a surge's spread round the player)
				}
				else
				{
					if ((pass == 0.0f) && !qc::VR_ARENA_DirSector (here))
					{
					}
					else
					{
						G->ar_spot_next = G->ar_spot_next + 1.0f;
						G->ar_place_ok = 1.0f;
						return here;
					}
				}
			}
			k = k + 1.0f;
		}
		pass = pass + 1.0f;
	}
	if (xHigh && (qc::VR_ARENA_SpotCount (1.0f) > 0.0f))
	{
		return qc::VR_ARENA_SpawnPlace (0.0f);
	}
	// (round each living player in turn)
	int p = qc::VR_ARENA_PlayerTurn (G->ar_spot_next).ofs ();
	glm::vec3 base = E (G->ar_mgr)->origin;
	if (p != G->world.ofs ())
	{
		base = E (p)->origin;
	}
	QSETV (OFS_RETURN, qc::VR_ARENA_RingDir (G->ar_spot_next));
	glm::vec3 ring = base + (qk::AR_RING_R * QV (OFS_RETURN));
	glm::vec3 o = ring;
	G->ar_place_drop = 0.0f;
	// (any place with ground under it: the last resort)
	float ground = 0.0f;
	// (a place with ground under it and no foe of this wave on it)
	float free = 0.0f;
	float pass2 = 0.0f;
	while (frame.turn () && (pass2 < 2.0f) && (!free))
	{
		// for(k2 = 0; k2 < AR_RING_MAX && !free; k2++)
		float k2 = 0.0f;
		while (frame.turn ())
		{
			t2 = !free;
			if (!((k2 < 8.0f) && t2))
				break;
			if (k2 == 0.0f)
			{
				ternary_77528 = ring;
			}
			else
			{
				QSETV (OFS_RETURN, qc::VR_ARENA_RingDir (G->ar_spot_next + k2));
				ternary_77528 = base + (qk::AR_RING_R * QV (OFS_RETURN));
			}
			glm::vec3 r = ternary_77528;
			// for(t = 0; t < AR_ASIDE_MAX; t++)
			float t = 0.0f;
			while (frame.turn () && (t < 5.0f))
			{
				glm::vec3 c = r + qc::VR_ARENA_Aside (t);
				if (!QI (qc::VR_ARENA_HasFloor (c)))
				{
				}
				else
				{
					if (!QI (ground))
					{
						ground = 1.0f;
						o = c;
					}
					if (qc::VR_ARENA_PlaceTaken (c) != 0.0f)
					{
					}
					else
					{
						float t0 = pass2 == 0.0f;
						if (QI (t0))
						{
							t2 = qc::VR_ARENA_PlaceSeen (c) != 0.0f;
						}
						if (t0 && t2)
						{
						}
						else
						{
							o = c;
							free = 1.0f;
							break;
						}
					}
				}
				t = t + 1.0f;
			}
			k2 = k2 + 1.0f;
		}
		pass2 = pass2 + 1.0f;
	}
	G->ar_spot_next = G->ar_spot_next + 1.0f;
	// (no free place anywhere: the foe waits for a later beat rather than come in on another)
	G->ar_place_ok = free;
	return o;
}

// vr_arena.qc:1776
glm::vec3 VR_ARENA_DropAside (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropAside);
	float ternary;
	if (k <= 0.0f)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	if (k <= 8.0f)
	{
		ternary = qk::AR_DROP_STEP;
	}
	else
	{
		ternary = 128.0f;
	}
	float r = ternary;
	float j = qc::VR_ARENA_Mod (k - 1.0f, 8.0f);
	glm::vec3 d = glm::vec3 (1.0f, 0.0f, 0.0f);
	if (j == 1.0f)
	{
		d = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	if (j == 2.0f)
	{
		d = glm::vec3 (-1.0f, 0.0f, 0.0f);
	}
	if (j == 3.0f)
	{
		d = glm::vec3 (0.0f, -1.0f, 0.0f);
	}
	if (j == 4.0f)
	{
		d = glm::vec3 (0.707099974f, 0.707099974f, 0.0f);
	}
	if (j == 5.0f)
	{
		d = glm::vec3 (-0.707099974f, 0.707099974f, 0.0f);
	}
	if (j == 6.0f)
	{
		d = glm::vec3 (-0.707099974f, -0.707099974f, 0.0f);
	}
	if (j == 7.0f)
	{
		d = glm::vec3 (0.707099974f, -0.707099974f, 0.0f);
	}
	return r * d;
}

// vr_arena.qc:1792
glm::vec3 VR_ARENA_FreeNear (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FreeNear);
	float k = 0.0f;
	while (frame.turn () && (k < qk::AR_DROP_TRIES))
	{
		glm::vec3 c = xAt + qc::VR_ARENA_DropAside (k);
		if (k > 0.0f && !qc::VR_ARENA_HasFloor (c))
		{
			// vector lo = c + '-16 -16 8' - AR_CLEAR_PAD * '1 1 1';
		}
		else
		{
			glm::vec3 lo = (c + glm::vec3 (-16.0f, -16.0f, 8.0f)) - glm::vec3 (8.0f, 8.0f, 8.0f);
			// vector hi = c + '32 32 64' + AR_CLEAR_PAD * '1 1 1';
			glm::vec3 hi = (c + glm::vec3 (32.0f, 32.0f, 64.0f)) + glm::vec3 (8.0f, 8.0f, 8.0f);
			int t90 = qc::VR_ARENA_BoxBlocker (lo, hi, G->world).ofs ();
			if (t90 != G->world.ofs ())
			{
			}
			else
			{
				G->ar_place_ok = 1.0f;
				return c;
			}
		}
		k = k + 1.0f;
	}
	G->ar_place_ok = 0.0f;
	return xAt;
}

// vr_arena.qc:1811
glm::vec3 VR_ARENA_DropPlace (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropPlace);
	glm::vec3 o = qc::VR_ARENA_ScatterPlace ();
	if (G->ar_place_ok != 0.0f)
	{
		return o;
	}
	int e = qc::VR_ARENA_ItemSpot (G->ar_item_next).ofs ();
	if (e)
	{
		float total = 0.0f;
		int s = bi::find (G->world, fld::classname, qstr::info_arena_item).ofs ();
		while (frame.turn () && s)
		{
			total = total + 1.0f;
			s = bi::find (Ent (s), fld::classname, qstr::info_arena_item).ofs ();
		}
		float t = 0.0f;
		while (frame.turn () && (t < total))
		{
			o = qc::VR_ARENA_FreeNear (E (qc::VR_ARENA_ItemSpot (G->ar_item_next + t))->origin);
			if (G->ar_place_ok != 0.0f)
			{
				break;
			}
			t = t + 1.0f;
		}
		G->ar_item_next = G->ar_item_next + 1.0f;
		return o;
	}
	// (round each living player in turn)
	int p = qc::VR_ARENA_PlayerTurn (i).ofs ();
	glm::vec3 base = E (G->ar_mgr)->origin;
	if (p != G->world.ofs ())
	{
		base = E (p)->origin;
	}
	QSETV (OFS_RETURN, qc::VR_ARENA_RingDir (i));
	o = qc::VR_ARENA_FreeNear (base + (qk::AR_DROP_R * QV (OFS_RETURN)));
	G->ar_item_next = G->ar_item_next + 1.0f;
	return o;
}

// vr_arena.qc:1849
Str VR_ARENA_ClassName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ClassName);
	// string(float xKind) VR_ARENA_ClassName = { return VR_WAVE_KINDS[xKind].classname; }
	return Str (I (g::VR_WAVE_KINDS_ + game::arrayIndex ((xKind * 4.0f) + 1.0f, 60)));
}

// vr_arena.qc:1852
void VR_ARENA_CallSpawn (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CallSpawn);
	if (xKind == VR_ARENA_KIND_OGRE)
	{
		qc::monster_vr_ogre (); // (an armed one, whatever vr_agogre says)
		return;
	}
	// void() kindSpawn = VR_WAVE_KINDS[xKind].arenaSpawn;
	int kindSpawn = I (g::VR_WAVE_KINDS_ + game::arrayIndex ((xKind * 4.0f) + 3.0f, 60));
	QCALLD (kindSpawn);
}

// vr_arena.qc:1858
float VR_ARENA_ArmsHumanoid (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmsHumanoid);
	return (xKind == qk::AR_SP_GRUNT) || (xKind == qk::AR_SP_ENFORCER) || (xKind == qk::AR_SP_AKNIGHT) ||
	       (xKind == qk::AR_SP_ADKNIGHT) || xKind == VR_ARENA_KIND_OGRE;
}

// vr_arena.qc:1866
Ent VR_ARENA_SpawnMonster (float xKind, float xGun, float xTier, float xBoss, float xArmour, float xMask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnMonster);
	int manager = G->self.ofs ();
	int m = bi::spawn ().ofs ();
	G->ar_place_big = (xKind == qk::AR_SP_OGRE) || (xKind == qk::AR_SP_FIEND) || (xKind == qk::AR_SP_HKNIGHT) ||
	                  (xKind == qk::AR_SP_DOG) || (xKind == qk::AR_SP_SHAMBLER) || (xKind == qk::AR_SP_SHALRATH) ||
	                  (xKind == qk::AR_SP_ADKNIGHT);
	glm::vec3 o = qc::VR_ARENA_SpawnPlace (
	    float ((xKind == qk::AR_SP_FIEND) || (xKind == qk::AR_SP_ENFORCER) || (xKind == qk::AR_SP_WIZARD)));
	G->ar_place_big = 0.0f;
	G->ar_place_drop = 0.0f;
	if (!QI (G->ar_place_ok))
	{
		bi::dprint (bi::sprintf (qstr::arena_no_free_place_for_kind, xKind));
		bi::remove (Ent (m));
		return G->world;
	}
	G->self = Ent (m);
	Ent (m).set (&qfields::classname, qc::VR_ARENA_ClassName (xKind));
	Ent (m).set (&qfields::ar_slot, G->ar_wave);
	QSETF (m, fld::ar_tier, 693213, xTier + (xBoss != 0.0f ? qk::AR_BOSS_MARK : 0.0f));
	Ent (m).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (qc::VR_ARENA_ArmsHumanoid (xKind) != 0.0f)
	{
		// (monster_vr_grunt's "weapon": a WID_*, -1 its fists; its own spawn clears it)
		Ent (m).set (&qfields::weapon, xGun);
		Ent (m).set (&qfields::weapon2, G->ar_spawn_gun2);
		Ent (m).set (&qfields::weaponflags, 0.0f);
		Ent (m).set (&qfields::weaponflags2, 0.0f);
	}
	// (the nearest living player)
	int p = qc::VR_ARENA_PlayerNear (o).ofs ();
	if (p != G->world.ofs ())
	{
		Ent (m).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - o));
	}
	bi::setorigin (Ent (m), o + glm::vec3 (0.0f, 0.0f, 32.0f));
	Ent (m).set (&qfields::vr_mg3_infected, G->ar_spawn_infect);
	G->vr_ar_hold_roll = 1.0f;
	if (G->ar_preset_n > 0.0f)
	{
		G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	}
	qc::VR_ARENA_CallSpawn (xKind);
	if (G->ar_preset_n > 0.0f)
	{
		G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	}
	G->vr_ar_hold_roll = 0.0f;
	if (!E (G->self)->modelindex && !E (G->self)->MG_deferred)
	{
		bi::remove (G->self);
		G->self = Ent (manager);
		return G->world;
	}
	if (xKind == VR_ARENA_KIND_OGRE)
	{
		qc::VR_AM_OgreOwn (G->self); // (a grenade launcher is id's ogre's)
	}
	if (qc::VR_ARENA_ArmsHumanoid (xKind) && (xArmour > 0.0f))
	{
		qc::VR_AgArmor_Give (G->self, xArmour, xMask);
		game::self ().set (&qfields::ar_armour, E (G->self)->vr_ar_type);
		bi::dprint (bi::sprintf (qstr::arena_armour_type_g_pieces_g,
		                         xArmour,
		                         xMask,
		                         xKind,
		                         xBoss != 0.0f ? qstr::boss.id () : qstr::empty.id ()));
	}
	if (xBoss != 0.0f)
	{
		float t90 = qc::VR_ARENA_BossHealth (E (G->self)->health, xBoss);
		game::self ().set (&qfields::health, t90);
		bi::dprint (bi::sprintf (qstr::arena_boss_kind_g_health_g, xKind, E (G->self)->health, xTier, xBoss));
	}
	bi::dprint (bi::sprintf (qstr::arena_foe_kind_g_gun_g, xKind, xGun, xTier, o.x, o.y, o.z));
	// (its arrival seen and heard where it comes in)
	qc::VR_ARENA_Tfog (o + glm::vec3 (0.0f, 0.0f, 32.0f));
	if (E (G->self)->modelindex != 0.0f)
	{
		qc::VR_ARENA_ScanSpawn (G->self, qstr::foe);
	}
	G->self = Ent (manager);
	return Ent (m);
}

// vr_arena.qc:1950
void VR_ARENA_PlainShard (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlainShard);
	bi::setmodel (self, qstr::progs_armor_mdl);
	self.set (&qfields::skin, 0.0f);
	self.set (&qfields::handtouch, game::Fn (fnum::MG3_armor_shard_touch));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_ARMOUR);
}

// vr_arena.qc:1963
Ent VR_ARENA_SpawnDrop (float xWhat, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnDrop);
	float ternary, ternary_77506, ternary_77507, ternary_77508, ternary_77509;
	int manager = G->self.ofs ();
	int it = bi::spawn ().ofs ();
	G->self = Ent (it);
	if ((xWhat == 1.0f) || (xWhat == 5.0f) || (xWhat == 6.0f))
	{
		Ent (it).set (&qfields::classname, qstr::item_health);
		// (items.qc's: 15, 25 or 100 health)
		if (xWhat == 5.0f)
		{
			ternary = qk::H_ROTTEN;
		}
		else
		{
			if (xWhat == 6.0f)
			{
				ternary_77506 = qk::H_MEGA;
			}
			else
			{
				ternary_77506 = 0.0f;
			}
			ternary = ternary_77506;
		}
		Ent (it).set (&qfields::spawnflags, ternary);
		// (its box's corner is its origin: centred on the place)
		bi::setorigin (Ent (it), xAt + glm::vec3 (-16.0f, -16.0f, 8.0f));
		qc::item_health (game::self ());
	}
	else if (xWhat >= 8.0f)
	{
		bi::setorigin (Ent (it), xAt + glm::vec3 (-16.0f, -16.0f, 8.0f));
		switch (qcpp_case (xWhat))
		{
			case 8:
				Ent (it).set (&qfields::classname, qstr::item_shells);
				qc::item_shells (game::self ());
				break;
			case 9:
				Ent (it).set (&qfields::classname, qstr::item_artifact_super_damage);
				qc::item_artifact_super_damage (game::self ());
				break;
			case 10:
				Ent (it).set (&qfields::classname, qstr::item_artifact_invisibility);
				qc::item_artifact_invisibility (game::self ());
				break;
			default:
				Ent (it).set (&qfields::classname, qstr::item_artifact_invulnerability);
				qc::item_artifact_invulnerability (game::self ());
				break;
		}
	}
	else if (xWhat == 7.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_armorinv);
		bi::setorigin (Ent (it), xAt + glm::vec3 (0.0f, 0.0f, 8.0f));
		qc::item_armorInv (game::self ());
		game::self ().set (&qfields::armortype, 0.800000012f);
		game::self ().set (&qfields::armorvalue, 200.0f);
	}
	else if (xWhat == 4.0f)
	{
		Ent (it).set (&qfields::classname, qstr::item_armor_shard);
		bi::setorigin (Ent (it), xAt + glm::vec3 (0.0f, 0.0f, 8.0f));
		if (G->ar_shard_mg3 != 0.0f)
		{
			qc::item_armor_shard (game::self ());
		}
		else
		{
			qc::VR_ARENA_PlainShard (game::self ());
		}
	}
	else
	{
		if (xWhat == 3.0f)
		{
			Ent (it).set (&qfields::classname, qstr::item_armor2);
		}
		else
		{
			Ent (it).set (&qfields::classname, qstr::item_armor1);
		}
		bi::setorigin (Ent (it), xAt + glm::vec3 (0.0f, 0.0f, 8.0f));
		if (xWhat == 3.0f)
		{
			qc::item_armor2 (game::self ());
		}
		else
		{
			qc::item_armor1 (game::self ());
			// (its touch's own values: the map's keys, for a made item)
		}
		if (xWhat == 3.0f)
		{
			ternary_77507 = 0.600000024f;
		}
		else
		{
			ternary_77507 = 0.300000012f;
		}
		game::self ().set (&qfields::armortype, ternary_77507);
		if (xWhat == 3.0f)
		{
			ternary_77508 = 150.0f;
		}
		else
		{
			ternary_77508 = 100.0f;
		}
		game::self ().set (&qfields::armorvalue, ternary_77508);
	}
	if (!QI (E (G->self)->modelindex))
	{
		bi::remove (G->self);
		G->self = Ent (manager);
		return G->world;
	}
	if (xWhat == 1.0f)
	{
		ternary_77509 = 1.0f;
	}
	else
	{
		ternary_77509 = 2.0f;
	}
	Ent (it).set (&qfields::ar_drop, ternary_77509);
	Ent (it).set (&qfields::ar_drop_wave, G->ar_wave);
	qc::VR_ARENA_Tfog (xAt + glm::vec3 (0.0f, 0.0f, 24.0f));
	qc::VR_ARENA_ScanSpawn (Ent (it), qstr::drop);
	G->self = Ent (manager);
	return Ent (it);
}

// vr_arena.qc:2023
void VR_ARENA_Drops (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Drops);
	glm::vec3 at;
	if (qc::VR_ARENA_DirOn () != 0.0f)
	{
		// (the budget director's supply budget)
		qc::VR_ARENA_DirDrops (xWave);
		return;
	}
	// (each further player: more of them -- vr_arena_coop.cpp)
	const float crowd = qc::VR_ARENA_Crowd (qvr::vr_arena_coop_supplies.value);
	float n = qc::VR_ARENA_SkillWhole (qc::VR_ARENA_MedkitCount (xWave) * crowd);
	float armour = qc::VR_ARENA_ArmourKind (xWave);
	G->ar_drop_health = 0.0f;
	G->ar_drop_armour = 0.0f;
	G->ar_drop_armour_kind = 0.0f;
	G->ar_drop_shards = 0.0f;
	// (the supplies' own rolls, and the map's walkable places ready)
	qc::VR_ARENA_ScatterBegin (xWave);
	float shards = qc::VR_ARENA_SkillWhole (qc::VR_ARENA_ShardCount () * crowd);
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		at = qc::VR_ARENA_DropPlace (i);
		if (!QI (G->ar_place_ok))
		{
			bi::dprint (qstr::arena_no_free_place_for_a);
		}
		else
		{
			if (QI (qc::VR_ARENA_SpawnDrop (1.0f, at).bits ()))
			{
				G->ar_drop_health = G->ar_drop_health + 1.0f;
			}
		}
		i = i + 1.0f;
	}
	if (armour != 0.0f)
	{
		at = qc::VR_ARENA_DropPlace (n + 1.0f);
		if (!QI (G->ar_place_ok))
		{
			bi::dprint (qstr::arena_no_free_place_for_an);
		}
		else
		{
			if (QI (qc::VR_ARENA_SpawnDrop (armour + 1.0f, at).bits ()))
			{
				G->ar_drop_armour = 1.0f;
				G->ar_drop_armour_kind = armour + 1.0f;
			}
		}
	}
	i = 0.0f;
	while (frame.turn () && (i < shards))
	{
		at = qc::VR_ARENA_DropPlace ((n + 2.0f) + i);
		if (!QI (G->ar_place_ok))
		{
			bi::dprint (qstr::arena_no_free_place_for_an_2);
		}
		else
		{
			if (QI (qc::VR_ARENA_SpawnDrop (4.0f, at).bits ()))
			{
				G->ar_drop_shards = G->ar_drop_shards + 1.0f;
			}
		}
		i = i + 1.0f;
	}
	// (the further players' armours, once the wave has one)
	const float armours = armour != 0.0f ? qc::VR_ARENA_SkillWhole (crowd) : 0.0f;
	for (float k = 1.0f; k < armours; k = k + 1.0f)
	{
		at = qc::VR_ARENA_DropPlace (((n + 1.0f) + shards) + k);
		if (G->ar_place_ok != 0.0f)
		{
			qc::VR_ARENA_SpawnDrop (armour + 1.0f, at);
		}
	}
	bi::dprint (bi::sprintf (qstr::arena_supplies_wave_g_g_medkits,
	                         xWave,
	                         G->ar_drop_health,
	                         G->ar_drop_armour_kind,
	                         G->ar_drop_shards,
	                         G->ar_sc_n,
	                         G->ar_sc_high));
}

// vr_arena.qc:2068
float VR_ARENA_CountAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountAlive);
	if (G->ar_wave <= 0.0f)
	{
		return 0.0f;
	}
	float n = 0.0f;
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->health > 0.0f)
		{
			n = n + 1.0f;
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	return n;
}

// vr_arena.qc:2087
void VR_ARENA_XrayMark (float xAlive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_XrayMark);
	float left = G->ar_plan_left + xAlive;
	float on = (qbi::cvar_hget (G->cvarh_vr_arena_xray) != 0.0f) && (left > 0.0f) &&
	           (left <= qbi::max_ (qbi::cvar_hget (G->cvarh_vr_arena_xray_left), 0.0f));
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		Ent (e).set (&qfields::vr_xray, on && (on != 0.0f) && (E (e)->health > 0.0f));
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
}

// vr_arena.qc:2102
void VR_ARENA_HuntPlayer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_HuntPlayer);
	if (G->ar_wave <= 0.0f)
	{
		return;
	}
	// if(VR_PlayerAlive() == world) { return; }
	if (!qc::VR_PlayerAlive ())
	{
		return;
	}
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->health > 0.0f) && E (e)->takedamage && (E (e)->enemy == G->world) && E (e)->th_run.bits ())
		{
			// e.enemy = p; (the nearest living player)
			int p = qc::VR_ARENA_PlayerNear (E (e)->origin).ofs ();
			Ent (e).set (&qfields::enemy, Ent (p));
			Ent (e).set (&qfields::think, game::Fn (fnum::FoundTarget));
			float t0 = G->time + 0.100000001f;
			Ent (e).set (&qfields::nextthink, t0 + (0.100000001f * qc::VR_ARENA_Rand ()));
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
}

// vr_arena.qc:2123
void VR_ARENA_MonsterDie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_MonsterDie);
	float worth;
	if (!G->ar_mgr)
	{
		return;
	}
	if (G->ar_wave <= 0.0f || self->ar_slot != G->ar_wave)
	{
		return;
	}
	self.set (&qfields::ar_slot, 0.0f - G->ar_wave);
	G->ar_kills = G->ar_kills + 1.0f;
	G->ar_wave_kills = G->ar_wave_kills + 1.0f;
	// (by its cost: armour, boss in it)
	if (qc::VR_ARENA_DirOn () && (self->ar_cost > 0.0f))
	{
		worth = qc::VR_ARENA_DirWorth (self);
	}
	else
	{
		float t90 = qc::VR_ARENA_TierOf (self->ar_tier);
		worth = qc::VR_ARENA_KillScore (t90, float (self->ar_tier >= qk::AR_BOSS_MARK));
		// (an armoured foe pays more)
		if (self->ar_armour > 0.0f)
		{
			worth = qc::VR_ARENA_ArmourWorth (worth, self->ar_armour);
		}
	}
	G->ar_score = G->ar_score + worth;
	// (its body's time: the cleanup)
	qc::VR_ARENA_BodyDown (self);
	if (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARENA_ManagerThink) &&
	    E (G->ar_mgr)->nextthink > (G->time + 0.0500000007f))
	{
		G->ar_mgr.set (&qfields::nextthink, G->time + 0.0500000007f);
	}
}

// vr_arena.qc:2148
void VR_ARENA_ClearField (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ClearField);
	if (xWave <= 0.0f)
	{
		return;
	}
	int e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		if (E (e)->ar_slot == xWave)
		{
			qc::VR_Carry_Forget (Ent (e));
			bi::remove (Ent (e));
		}
		e = next;
	}
}

// vr_arena.qc:2173
float VR_ARENA_Held (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Held);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	int t0 = QI (E (e)->carry_player != G->world);
	if (!t0)
	{
		t1 = E (e)->fg_state != 0.0f;
	}
	if (QF (t0) || t1)
	{
		return 1.0f;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		t0 = QI (E (p)->mainhand_held == e);
		if (!t0)
		{
			t1 = E (p)->offhand_held == e;
		}
		if (QF (t0) || t1)
		{
			return 1.0f;
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	return 0.0f;
}

// vr_arena.qc:2187
float VR_ARENA_Spared (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Spared);
	if (qc::VR_ARENA_Held (e) != 0.0f)
	{
		return 1.0f;
	}
	return ((E (e)->vr_corpse == 1.0f) || E (e)->vr_corpse_dying) && (G->time < (E (e)->ar_expire + qk::AR_DYING_MAX));
}

// vr_arena.qc:2194
void VR_ARENA_FadeNow (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FadeNow);
	e.set (&qfields::ar_expiring, 1.0f);
	if ((E (e)->ar_expire <= 0.0f) || (E (e)->ar_expire > (G->time + qk::AR_FADE)))
	{
		e.set (&qfields::ar_expire, G->time + qk::AR_FADE);
	}
}

// vr_arena.qc:2200
float VR_ARENA_BodyLies (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BodyLies);
	// float(entity e) VR_ARENA_BodyLies = { return e.ar_fell > 0 && (e.ar_expire <= 0 || e.ar_expire > time + AR_FADE); }
	return (E (e)->ar_fell > 0.0f) && (E (e)->ar_expire <= 0.0f || E (e)->ar_expire > (G->time + qk::AR_FADE));
}

// vr_arena.qc:2204
void VR_ARENA_BodyRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BodyRoom);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float most = qbi::cvar_hget (G->cvarh_vr_arena_corpse_max);
	if (most <= 0.0f)
	{
		return;
	}
	float guard = 0.0f;
	while (frame.turn () && (guard < 64.0f))
	{
		float n = 0.0f;
		int oldest = G->world.ofs ();
		int e = bi::findflags (G->world, fld::ar_expiring, 1.0f).ofs ();
		while (frame.turn () && e)
		{
			if (qc::VR_ARENA_BodyLies (Ent (e)) != 0.0f)
			{
				n = n + 1.0f;
				bool t0 = !qc::VR_ARENA_Spared (Ent (e));
				if (t0)
				{
					t1 = oldest == G->world.ofs () || E (e)->ar_fell < E (oldest)->ar_fell;
				}
				if (t0 && t1)
				{
					oldest = e;
				}
			}
			e = bi::findflags (Ent (e), fld::ar_expiring, 1.0f).ofs ();
		}
		t1 = oldest == G->world.ofs ();
		if ((n <= most) || t1)
		{
			return;
		}
		qc::VR_ARENA_FadeNow (Ent (oldest));
		guard = guard + 1.0f;
	}
}

// vr_arena.qc:2230
void VR_ARENA_BodyDown (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BodyDown);
	G->ar_fell_n = G->ar_fell_n + 1.0f;
	e.set (&qfields::ar_fell, G->ar_fell_n);
	e.set (&qfields::ar_expiring, 1.0f);
	e.set (&qfields::ar_expire, 0.0f);
	float lie = qbi::cvar_hget (G->cvarh_vr_arena_corpse_fade);
	if (lie > 0.0f)
	{
		F (OFS_RETURN) = qc::crandom ();
		F (OFS_PARM0) = qk::AR_FADE_JITTER;
		F (OFS_PARM1) = lie * 0.25f;
		int t0 = QI (F (OFS_RETURN));
		QCPP_BUILTIN (693880, 2, 57); // min
		e.set (&qfields::ar_expire, G->time + qbi::max_ (qk::AR_FADE, lie + (QF (t0) * F (OFS_RETURN))));
	}
	qc::VR_ARENA_BodyRoom ();
}

// vr_arena.qc:2246
void VR_ARENA_DropsExpire (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropsExpire);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float waves = qbi::cvar_hget (G->cvarh_vr_arena_item_waves);
	int e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
		int t0 = QI (QCPP_SEQ (E (e)->model, qstr::empty));
		if (t0)
		{
			t1 = !qc::VR_ARENA_Held (Ent (e));
		}
		if (QF (t0) && t1)
		{
			qc::VR_Carry_Forget (Ent (e));
			bi::remove (Ent (e));
		}
		else
		{
			t0 = QI (waves > 0.0f);
			if (t0)
			{
				t1 = E (e)->ar_drop_wave <= (xWave - waves);
			}
			if (QF (t0) && t1)
			{
				qc::VR_ARENA_FadeNow (Ent (e));
			}
		}
		e = next;
	}
}

// vr_arena.qc:2268
float VR_ARENA_GunMost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunMost);
	if (!G->ar_mgr)
	{
		return -1.0f;
	}
	float most = qbi::max_ (0.0f, qbi::floor (qbi::cvar_hget (G->cvarh_vr_arena_gun_max)));
	if (qc::VR_ARK_Kept () != 0.0f)
	{
		most = most * qk::AR_SPOILS_GUNS;
	}
	return most;
}

// vr_arena.qc:2279
void VR_ARENA_Leftovers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Leftovers);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0 = G->time >= G->ar_mend_next;
	if (!QI (t0))
	{
		t1 = G->ar_mend_next > (G->time + 1.0f);
	}
	if (t0 || t1)
	{
		G->ar_mend_next = G->time + 0.5f;
		// (the gun cap's fades: none left half done)
		qc::VR_EnemyWeapons_MendFades ();
	}
	int e = bi::findflags (G->world, fld::ar_expiring, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_expiring, 1.0f).ofs ();
		// (up again: no body)
		t0 = E (e)->ar_fell > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			Ent (e).set (&qfields::ar_expiring, 0.0f);
			Ent (e).set (&qfields::ar_expire, 0.0f);
			Ent (e).set (&qfields::alpha, 0.0f);
		}
		else
		{
			t0 = E (e)->ar_expire > 0.0f;
			if (QI (t0))
			{
				t1 = G->time > (E (e)->ar_expire - qk::AR_FADE);
			}
			if (t0 && t1)
			{
				if (qc::VR_ARENA_Spared (Ent (e)) != 0.0f)
				{
					if (qc::VR_ARENA_Held (Ent (e)) != 0.0f)
					{
						t1 = QF (QCPP_ADDRESS (e, fld::ar_expire, 693995));
						QCPP_STOREP (QI (t1), QI (G->time + qk::AR_HELD_GRACE));
					}
					Ent (e).set (&qfields::alpha, 0.0f);
				}
				else if (G->time >= E (e)->ar_expire)
				{
					qc::VR_Carry_Forget (Ent (e));
					qc::VR_Head_StopFlies (Ent (e));
					bi::remove (Ent (e));
				}
				else
				{
					Ent (e).set (&qfields::alpha, qbi::max_ (0.00999999978f, E (e)->ar_expire - G->time));
				}
			}
		}
		e = next;
	}
}

// vr_arena.qc:2324
void VR_ARENA_BossMidway ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossMidway);
	float nb = 0.0f;
	while (frame.turn ())
	{
		float t0_77510 = nb < G->ar_plan_n;
		if (QI (t0_77510))
		{
			F (OFS_RETURN) = game::at (G->ar_plan_boss, nb);
		}
		if (!(t0_77510 && F (OFS_RETURN)))
			break;
		nb = nb + 1.0f;
	}
	if ((nb <= 0.0f) || (nb >= G->ar_plan_n))
	{
		return;
	}
	// (where the first of them goes)
	F (OFS_PARM0) = qbi::floor (G->ar_plan_n / 2.0f);
	F (OFS_PARM1) = G->ar_burst_left;
	QCPP_BUILTIN (694038, 2, 58); // max
	float mid = qbi::min_ (F (OFS_RETURN), G->ar_plan_n - nb);
	float len = mid + nb;
	// (the head [0, len) turned left by one, nb times: the bosses end at [mid, len))
	float r = 0.0f;
	while (frame.turn () && (r < nb))
	{
		float k0 = G->ar_plan_kind[0];
		float g0 = G->ar_plan_gun[0];
		float t0 = G->ar_plan_tier[0];
		float b0 = G->ar_plan_boss[0];
		float a0 = G->ar_plan_armour[0];
		float m0 = G->ar_plan_amask[0];
		float j = 0.0f;
		while (frame.turn () && ((j + 1.0f) < len))
		{
			F (OFS_RETURN) = game::at (G->ar_plan_kind, j + 1.0f);
			game::ref (G->ar_plan_kind, j) = F (OFS_RETURN);
			F (OFS_RETURN) = game::at (G->ar_plan_gun, j + 1.0f);
			game::ref (G->ar_plan_gun, j) = F (OFS_RETURN);
			F (OFS_RETURN) = game::at (G->ar_plan_tier, j + 1.0f);
			game::ref (G->ar_plan_tier, j) = F (OFS_RETURN);
			F (OFS_RETURN) = game::at (G->ar_plan_boss, j + 1.0f);
			game::ref (G->ar_plan_boss, j) = F (OFS_RETURN);
			// (its armour goes with it)
			F (OFS_RETURN) = game::at (G->ar_plan_armour, j + 1.0f);
			game::ref (G->ar_plan_armour, j) = F (OFS_RETURN);
			F (OFS_RETURN) = game::at (G->ar_plan_amask, j + 1.0f);
			game::ref (G->ar_plan_amask, j) = F (OFS_RETURN);
			j = j + 1.0f;
		}
		game::ref (G->ar_plan_kind, len - 1.0f) = k0;
		game::ref (G->ar_plan_gun, len - 1.0f) = g0;
		game::ref (G->ar_plan_tier, len - 1.0f) = t0;
		game::ref (G->ar_plan_boss, len - 1.0f) = b0;
		game::ref (G->ar_plan_armour, len - 1.0f) = a0;
		game::ref (G->ar_plan_amask, len - 1.0f) = m0;
		r = r + 1.0f;
	}
}

// vr_arena.qc:2363
float VR_ARENA_EliteAt (float xWave, float xIndex, float xChance, float xFrom)
{
	const FnFrame frame (fnum::VR_ARENA_EliteAt);
	if ((xFrom <= 0.0f) || (xWave < xFrom) || (xChance <= 0.0f))
	{
		return 0.0f;
	}
	float h = qc::VR_ARENA_Mod (((xWave * 977.0f) + (xIndex * 131.0f)) + 17.0f, 30269.0f);
	h = qc::VR_ARENA_Mod ((171.0f * h) + 7.0f, 30269.0f);
	h = qc::VR_ARENA_Mod ((171.0f * h) + 7.0f, 30269.0f);
	h = qc::VR_ARENA_Mod ((171.0f * h) + 7.0f, 30269.0f);
	return (h / 30269.0f) < xChance;
}

// vr_arena.qc:2374
float VR_ARENA_SpawnNext ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnNext);
	float i = G->ar_plan_n - G->ar_plan_left;
	G->ar_spawn_gun2 = game::at (G->ar_plan_gun2, i);
	G->ar_spawn_infect = game::at (G->ar_plan_infect, i);
	float t0 = game::at (G->ar_plan_kind, i);
	float t1 = game::at (G->ar_plan_gun, i);
	float t2 = game::at (G->ar_plan_tier, i);
	float t3 = game::at (G->ar_plan_boss, i);
	float t4 = game::at (G->ar_plan_armour, i);
	F (OFS_RETURN) = game::at (G->ar_plan_amask, i);
	int m = qc::VR_ARENA_SpawnMonster (t0, t1, t2, t3, t4, F (OFS_RETURN)).ofs ();
	G->ar_spawn_gun2 = 0.0f;
	G->ar_spawn_infect = 0.0f;
	if (!m)
	{
		return 0.0f;
	}
	if (qc::VR_ARENA_ArmsHumanoid ((F (OFS_RETURN) = game::at (G->ar_plan_kind, i))) && E (m)->vr_ag &&
	    qc::VR_ARENA_EliteAt (G->ar_wave,
	                          i,
	                          qbi::cvar_hget (G->cvarh_vr_elite_arena_chance),
	                          qbi::cvar_hget (G->cvarh_vr_elite_arena_wave)))
	{
		// (the later waves' elites: vr_attrs.qc)
		qc::VR_Attr_Set (Ent (m), qk::VR_ATTR_ELITE, 1.0f);
	}
	Ent (m).set (&qfields::ar_born, G->time);
	// (its cost: its score; the threat up)
	if (qc::VR_ARENA_DirOn () != 0.0f)
	{
		Ent (m).set (&qfields::ar_cost, bi::arenadirget (0.0f, i, 8.0f));
	}
	G->ar_plan_left = G->ar_plan_left - 1.0f;
	G->ar_plan_live = G->ar_plan_live + 1.0f;
	G->ar_last_spawn = G->time;
	return 1.0f;
}

// vr_arena.qc:2397
float VR_ARENA_NextIsBoss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NextIsBoss);
	// float() VR_ARENA_NextIsBoss = { return ar_plan_left > 0 && ar_plan_boss[ar_plan_n - ar_plan_left] > 0; }
	return (G->ar_plan_left > 0.0f) && (game::at (G->ar_plan_boss, G->ar_plan_n - G->ar_plan_left) > 0.0f);
}

// vr_arena.qc:2400
float VR_ARENA_NextDue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NextDue);
	// float() VR_ARENA_NextDue = { return ar_plan_left <= 0 || time >= ar_wave_at + ar_plan_at[ar_plan_n - ar_plan_left]; }
	return (G->ar_plan_left <= 0.0f) ||
	       (G->time >= (G->ar_wave_at + game::at (G->ar_plan_at, G->ar_plan_n - G->ar_plan_left)));
}

// vr_arena.qc:2403
void VR_ARENA_WaveStart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveStart);
	int ternary;
	qc::VR_ARENA_BringBack (); // (co-op: who fell since the last wave's clear)
	G->ar_wave = G->ar_wave + 1.0f;
	qc::VR_ARENA_Plan (G->ar_wave);
	G->ar_foes_left = G->ar_plan_n;
	if (G->ar_run_at <= 0.0f)
	{
		G->ar_run_at = G->time;
	}
	G->ar_plan_left = G->ar_plan_n;
	G->ar_plan_live = 0.0f;
	G->ar_wave_kills = 0.0f;
	G->ar_next_spawn = 0.0f;
	G->ar_wave_at = G->time;
	G->ar_used_ground = 0.0f;
	G->ar_used_high = 0.0f;
	// ar_spot_next = ar_spot_next + AR_ASIDE_MAX; // (a wave begins at another place on the map's spots)
	G->ar_spot_next = G->ar_spot_next + 5.0f;
	G->ar_pool = qc::VR_ARENA_Pool (G->ar_wave);
	if (G->ar_preset_n > 0.0f)
	{
		// (a preset's wave's own, 0: as above)
		float presetPool = bi::stof (bi::arenawavesfield (qc::VR_ARENA_PresetWave (G->ar_wave), -1.0f, 1.0f));
		// if(presetPool > 0) { ar_pool = min(presetPool, AR_PLAN_MAX); }
		if (presetPool > 0.0f)
		{
			G->ar_pool = qbi::min_ (presetPool, 40.0f);
		}
	}
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Burst ();
	F (OFS_PARM1) = G->ar_pool;
	QCPP_BUILTIN (694278, 2, 57); // min
	G->ar_burst_left = F (OFS_RETURN);
	G->ar_gap_from = 0.0f;
	G->ar_last_spawn = G->time;
	G->ar_wave_peak = 0.0f;
	G->ar_gap_lo = 0.0f;
	G->ar_gap_hi = 0.0f;
	G->ar_gap_n = 0.0f;
	// (its own order and cadence: vr_arena_director.qc)
	if (qc::VR_ARENA_DirOn () != 0.0f)
	{
		qc::VR_ARENA_DirWaveStart ();
		// (a preset's come in the order it has them)
	}
	else if (G->ar_preset_n <= 0.0f)
	{
		qc::VR_ARENA_BossMidway ();
	}
	float armoured = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->ar_plan_n))
	{
		if (game::at (G->ar_plan_armour, i) > 0.0f)
		{
			armoured = armoured + 1.0f;
		}
		i = i + 1.0f;
	}
	int foes = bi::sprintf (qstr::g_foes, G->ar_plan_n).id ();
	if (armoured > 0.0f)
	{
		foes = bi::sprintf (qstr::g_foes_g_in_armour, G->ar_plan_n, armoured).id ();
	}
	if (qc::VR_ARENA_IsBossWave (G->ar_wave) != 0.0f)
	{
		float t0 = bi::sprintf (qstr::wave_g_boss_wave, G->ar_wave).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = bi::sprintf (qstr::wave_g, G->ar_wave).id ();
	}
	int head = ternary;
	int theme = qc::VR_ARENA_DirTheme (G->ar_wave).id ();
	if (QI (QCPP_SNE (theme, qstr::empty)))
	{
		head = bi::sprintf (qstr::s_nl_s, head, theme).id ();
	}
	qc::VR_ARENA_PrintAll (Str (QI (bi::sprintf (qstr::s_nl_nl_s_nl_score, head, foes, G->ar_score).bits ())));
	bi::dprint (
	    bi::sprintf (qstr::arena_wave_g_score_g_alive, G->ar_wave, G->ar_score, G->ar_plan_n, G->ar_pool, armoured, G->ar_trickle_n));
	G->ar_count_at = 0.0f;
	self.set (&qfields::think, game::Fn (fnum::VR_ARENA_ManagerThink));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// vr_arena.qc:2454
float VR_ARENA_RestTime ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_RestTime);
	// float() VR_ARENA_RestTime = { return VR_ARENA_SkillTime(VR_ARENA_Opt_Rest(), 1); }
	return qc::VR_ARENA_SkillTime (qc::VR_ARENA_Opt_Rest (), 1.0f);
}

// vr_arena.qc:2458
void VR_ARENA_RestBegin (Ent self, float xRest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_RestBegin);
	G->ar_rest_at = G->time;
	G->ar_count_at = 0.0f;
	self.set (&qfields::think, game::Fn (fnum::VR_ARENA_CountStart));
	self.set (&qfields::nextthink, G->time + xRest);
}

// vr_arena.qc:2466
void VR_ARENA_WaveClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveClear);
	int ternary;
	float w = G->ar_wave;
	float t90 = qc::VR_ARENA_WaveBonus (w);
	G->ar_score = G->ar_score + t90;
	// (the earlier clears' drops still lying there: vr_arena_item_waves)
	qc::VR_ARENA_DropsExpire (w);
	qc::VR_ARENA_Drops (w);
	float rest = qc::VR_ARENA_RestTime ();
	// (what the clear dropped: "" nothing)
	int supplies = qc::VR_ARENA_SupplyLine ().id ();
	I (OFS_RETURN) = qc::VR_ARENA_DirClearLine ().id ();
	float t1 = F (OFS_RETURN);
	if (QI (QCPP_SNE (supplies, qstr::empty)))
	{
		float t0 = bi::sprintf (qstr::nl_s_nl, supplies).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::sprintf (qstr::wave_g_clear_nl_nl_g, w, G->ar_wave_kills, G->ar_score, t1, ternary);
	qc::VR_ARENA_ShowAll (Str (QI (F (OFS_RETURN))), qbi::max_ (qk::AR_SAY, rest));
	bi::dprint (bi::sprintf (qstr::arena_wave_g_clear_kills_g,
	                         w,
	                         G->ar_wave_kills,
	                         G->ar_drop_health,
	                         G->ar_drop_armour,
	                         G->ar_drop_shards,
	                         G->ar_score));
	qc::VR_ARENA_RestBegin (game::self (), rest);
	qc::VR_ARK_WaveDone (w);
	// (2: to look whether the cards came up over it)
	G->ar_supply_say = QI (QCPP_SNE (supplies, qstr::empty)) ? 2.0f : 0.0f;
	qc::VR_ARENA_BringBack (); // (co-op: who fell in this wave)
}

// vr_arena.qc:2496
void VR_ARENA_CountSound (float xLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountSound);
	// string s = AR_BEEP_TICK;
	int s = G->AR_BEEP_TICK_;
	float pitch = 100.0f;
	// if(xLeft <= 0) { s = AR_BEEP_GO; pitch = 80; }
	if (xLeft <= 0.0f)
	{
		s = G->AR_BEEP_GO_;
		pitch = 80.0f;
		// (3 2 1: 120 130 140)
	}
	else if (xLeft <= 3.0f)
	{
		pitch = 150.0f - (10.0f * xLeft);
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p) { sound_pitch(p, CHAN_AUTO, s, ..., ATTN_NONE, pitch); p = VR_NextPlayer(p); }
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	while (frame.turn () && p)
	{
		qc::sound_pitch (Ent (p), qk::CHAN_AUTO, Str (s), qvr::ownvolume::countdownSent, qk::ATTN_NONE + qvr::ownvolume::mark, pitch);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	G->ar_count_sounds = G->ar_count_sounds + 1.0f;
	bi::dprint (bi::sprintf (qstr::arena_countdown_sound_s_at_g, s, pitch, xLeft));
}

// vr_arena.qc:2511
Str VR_ARENA_BossName (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossName);
	if (!QI (qc::VR_ARENA_IsBossWave (xWave)))
	{
		return qstr::empty;
	}
	if (G->ar_preset_n > 0.0f)
	{
		return qc::VR_ARENA_PresetBossName (xWave);
	}
	if (qc::VR_ARENA_DirOn () != 0.0f)
	{
		qc::VR_ARENA_DirAsk (xWave);
		int bn = bi::arenadirname (1.0f, 0.0f).id ();
		if (qc::VR_ARENA_BossTwice () != 0.0f)
		{
			float t0 = bi::sprintf (qstr::s_twice, bn).bits ();
			return Str (QI (t0));
		}
		return Str (bn);
	}
	float k = qc::VR_ARENA_BossKind (xWave);
	if (qc::VR_ARENA_BossTwice () != 0.0f)
	{
		if (k == qk::AR_SP_ENFORCER)
		{
			return qstr::two_enforcers;
		}
		if (k == qk::AR_SP_OGRE)
		{
			return qstr::two_ogres;
		}
		return qstr::two_death_knights;
	}
	if (k == qk::AR_SP_ENFORCER)
	{
		return qstr::an_enforcer;
	}
	if (k == qk::AR_SP_OGRE)
	{
		return qstr::an_ogre;
	}
	return qstr::a_death_knight;
}

// vr_arena.qc:2534
void VR_ARENA_CountThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountThink);
	if (G->ar_count <= 0.0f)
	{
		if (qc::VR_ARENA_Opt_Countdown () > 0.0f)
		{
			qc::VR_ARENA_CountSound (0.0f);
		}
		qc::VR_ARENA_WaveStart (self);
		return;
	}
	float w = G->ar_wave + 1.0f;
	int boss = qc::VR_ARENA_BossName (w).id ();
	// (the budget director's theme word: "" none)
	int theme = qc::VR_ARENA_DirTheme (w).id ();
	if (QI (QCPP_SNE (theme, qstr::empty)))
	{
		theme = bi::sprintf (qstr::s_nl, theme).id ();
	}
	if (QI (QCPP_SNE (boss, qstr::empty)))
	{
		qc::VR_ARENA_ShowAll (Str (QI (bi::sprintf (qstr::boss_wave_g_in_g_nl, w, G->ar_count, boss, theme).bits ())),
		                      1.20000005f);
	}
	else
	{
		qc::VR_ARENA_ShowAll (Str (QI (bi::sprintf (qstr::wave_g_in_g_nl_nl, w, G->ar_count, theme).bits ())), 1.20000005f);
	}
	bi::dprint (bi::sprintf (qstr::arena_countdown_wave_g_g_at, w, G->ar_count, G->time - G->ar_count_at));
	qc::VR_ARENA_CountSound (G->ar_count);
	G->ar_count = G->ar_count - 1.0f;
	G->ar_count_said = G->ar_count_said + 1.0f;
	self.set (&qfields::think, game::Fn (fnum::VR_ARENA_CountThink));
	self.set (&qfields::nextthink, G->time + 1.0f);
}

// vr_arena.qc:2560
float VR_ARENA_Between ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Between);
	return (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARENA_CountStart)) ||
	       (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARENA_CountThink)) ||
	       (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARENA_WaveStart)) ||
	       (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARK_HoldThink));
}

// vr_arena.qc:2566
void VR_ARENA_CountStart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountStart);
	if ((G->ar_preset_n > 0.0f) && (G->ar_preset_after == qk::AR_AFTER_END) && (G->ar_wave >= G->ar_preset_n))
	{
		G->ar_preset_over = 1.0f;
		qc::VR_ARENA_ShowAll (Str (QI (bi::sprintf (qstr::arena_cleared_nl_nl_g_waves, G->ar_wave, G->ar_score).bits ())),
		                      12.0f);
		bi::dprint (bi::sprintf (qstr::arena_preset_over_after_wave_g, G->ar_wave, G->ar_score));
		self.set (&qfields::think, game::Fn (fnum::SUB_Null));
		self.set (&qfields::nextthink, 0.0f);
		return;
	}
	G->ar_count = qc::VR_ARENA_Opt_Countdown ();
	G->ar_count_said = 0.0f;
	G->ar_count_at = G->time;
	bi::dprint (bi::sprintf (qstr::arena_rest_over_wave_g_after, G->ar_wave + 1.0f, G->time - G->ar_rest_at));
	qc::VR_ARENA_CountThink (self);
}

// vr_arena.qc:2585
void VR_ARENA_ManagerThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ManagerThink);
	float t90;
	float t0;
	int t1;
	float alive = qc::VR_ARENA_CountAlive ();
	G->ar_foes_left = G->ar_plan_left + alive;
	if (alive > G->ar_alive_peak)
	{
		G->ar_alive_peak = alive;
	}
	if (!QI (qc::VR_ARENA_AnyPlayerUp ()))
	{
		G->ar_down = 1.0f;
		G->ar_fallen = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(ar_fallen) { VR_ARENA_ShowAll(sprintf("YOU FELL AT WAVE %g\n\nscore %g\n", ar_wave, ar_score), 9); }
		if (G->ar_fallen)
		{
			bi::sprintf (qstr::you_fell_at_wave_g_nl, G->ar_wave, G->ar_score);
			qc::VR_ARENA_ShowAll (Str (QI (F (OFS_RETURN))), 9.0f);
		}
		bi::dprint (bi::sprintf (qstr::arena_fell_wave_g_score_g, G->ar_wave, G->ar_score));
		game::self ().set (&qfields::think, game::Fn (fnum::VR_ARENA_RestartThink));
		game::self ().set (&qfields::nextthink, G->time + 10.0f);
		return;
	}
	if (qc::VR_ARENA_DirOn () != 0.0f)
	{
		alive = qc::VR_ARENA_DirCadence (alive);
	}
	else
	{
		while (frame.turn ())
		{
			t0 = (G->ar_burst_left > 0.0f) && (G->ar_plan_left > 0.0f);
			t1 = QI (alive < G->ar_pool);
			t0 = t0 && QF (t1) && !qc::VR_ARENA_NextIsBoss ();
			if (QI (t0))
			{
				t90 = qc::VR_ARENA_NextDue ();
			}
			if (!(t0 && t90))
				break;
			// (held back: the next beat tries again)
			t0 = qc::VR_ARENA_SpawnNext ();
			if (!QI (t0))
			{
				break;
			}
			G->ar_burst_left = G->ar_burst_left - 1.0f;
			alive = alive + 1.0f;
		}
		// (a thin wave: its boss ends the burst)
		if (G->ar_burst_left > 0.0f && qc::VR_ARENA_NextIsBoss ())
		{
			G->ar_burst_left = 0.0f;
		}
		t0 = (G->ar_burst_left <= 0.0f) && (G->ar_plan_left > 0.0f);
		t1 = QI (alive < G->ar_pool);
		if (t0 && QF (t1) && qc::VR_ARENA_NextDue ())
		{
			if (G->ar_gap_from <= 0.0f)
			{
				G->ar_gap_from = G->time;
				if (qc::VR_ARENA_NextIsBoss () != 0.0f)
				{
					G->ar_next_spawn = G->time + qk::AR_BOSS_WARN;
					int t92 = qc::VR_ARENA_BossName (G->ar_wave).id ();
					F (OFS_PARM0) = bi::sprintf (qstr::a_boss_is_coming_nl_nl, QF (t92)).bits ();
					F (OFS_PARM1) = qk::AR_BOSS_WARN;
					QCPP_CALL (694741, 2, game::entry<qc::VR_ARENA_ShowAll>);
				}
				else
				{
					float t93 = qc::VR_ARENA_SpawnGap ();
					G->ar_next_spawn = G->time + t93;
				}
			}
			else if (G->time >= G->ar_next_spawn)
			{
				float boss = qc::VR_ARENA_NextIsBoss ();
				if (qc::VR_ARENA_SpawnNext () != 0.0f)
				{
					alive = alive + 1.0f;
					if (!QI (boss))
					{
						float gap = G->time - G->ar_gap_from;
						if ((G->ar_gap_n == 0.0f) || (gap < G->ar_gap_lo))
						{
							G->ar_gap_lo = gap;
						}
						if ((G->ar_gap_n == 0.0f) || (gap > G->ar_gap_hi))
						{
							G->ar_gap_hi = gap;
						}
						G->ar_gap_n = G->ar_gap_n + 1.0f;
					}
					G->ar_gap_from = 0.0f;
					// (held back: tried again a beat later, the gap still running)
				}
				else
				{
					G->ar_next_spawn = G->time + qk::AR_TICK;
				}
			}
		}
	}
	if (alive > G->ar_wave_peak)
	{
		G->ar_wave_peak = alive;
	}
	if (alive > G->ar_alive_peak)
	{
		G->ar_alive_peak = alive;
	}
	if ((G->ar_plan_left == 0.0f) && (qc::VR_ARENA_CountAlive () == 0.0f))
	{
		qc::VR_ARENA_WaveClear ();
		return;
	}
	// (a wave foe that has come to and has not spotted anyone: it comes at you)
	qc::VR_ARENA_HuntPlayer ();
	// (the wave's last few: seen through walls)
	qc::VR_ARENA_XrayMark (alive);
	if ((G->time - qbi::max_ (G->ar_wave_at, G->ar_last_spawn)) > qk::AR_STALL)
	{
		float t94 = qc::VR_ARENA_CountAlive ();
		bi::dprint (bi::sprintf (qstr::arena_wave_g_stalled_alive_g, G->ar_wave, t94));
		qc::VR_ARENA_ClearField (G->ar_wave);
		qc::VR_ARENA_WaveClear ();
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + qk::AR_TICK);
	if ((G->ar_gap_from > 0.0f) && (G->ar_next_spawn > G->time) && (G->ar_next_spawn < E (G->self)->nextthink))
	{
		game::self ().set (&qfields::nextthink, G->ar_next_spawn);
	}
}

// vr_arena.qc:2679
void VR_ARENA_RestartThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_RestartThink);
	G->ar_down = 0.0f;
	G->serverflags = G->ar_serverflags0;
	bi::localcmd (qstr::restart_fresh_nl);
}

// vr_arena.qc:2690 (one player's: their weapons and ammo)
void VR_ARENA_StripPlayer (Ent p)
{
	QCPP_VM ();
	// for(wid = WID_FIST + 1; wid <= WID_LAST; wid++)
	float wid = 1.0f;
	for (;;)
	{
		if (!(wid <= WID_LAST))
			break;
		qc::VR_Trailer_TakeWeapon (p, wid);
		wid = wid + 1.0f;
	}
	p.set (&qfields::ammo_shells, 0.0f);
	p.set (&qfields::ammo_nails, 0.0f);
	p.set (&qfields::ammo_rockets, 0.0f);
	p.set (&qfields::ammo_cells, 0.0f);
	p.set (&qfields::ammo_lava_nails, 0.0f);
	p.set (&qfields::ammo_multi_rockets, 0.0f);
	p.set (&qfields::ammo_plasma, 0.0f);
	p.set (&qfields::currentammo, 0.0f);
}

void VR_ARENA_StripPlayers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_StripPlayers);
	for (Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		frame.loop ();
		qc::VR_ARENA_StripPlayer (p);
	}
}

// vr_arena.qc:2716
void VR_ARENA_WorldSpawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WorldSpawn);
	if (!QI (qc::VR_ARENA_On ()))
	{
		return;
	}
	// (the arena is one player's run up the ladder)
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	G->ar_mgr = Ent (bi::spawn ().ofs ());
	G->ar_mgr.set (&qfields::classname, qstr::vr_arena_manager);
	G->ar_mgr.set (&qfields::origin, E (G->world)->origin);
	G->ar_serverflags0 = G->serverflags;
	G->ar_wave = 0.0f;
	G->ar_foes_left = 0.0f;
	G->ar_run_at = 0.0f;
	G->ar_run_end = 0.0f;
	G->ar_score = 0.0f;
	G->ar_kills = 0.0f;
	G->ar_wave_kills = 0.0f;
	G->ar_plan_n = 0.0f;
	G->ar_plan_left = 0.0f;
	G->ar_plan_live = 0.0f;
	G->ar_alive_peak = 0.0f;
	G->ar_drop_health = 0.0f;
	G->ar_drop_armour = 0.0f;
	G->ar_spot_next = 0.0f;
	G->ar_item_next = 0.0f;
	G->ar_used_ground = 0.0f;
	G->ar_used_high = 0.0f;
	G->ar_stripped = 0.0f;
	G->ar_down = 0.0f;
	G->ar_fell_n = 0.0f;
	G->ar_pool = 0.0f;
	G->ar_burst_left = 0.0f;
	G->ar_gap_from = 0.0f;
	G->ar_last_spawn = 0.0f;
	G->ar_wave_peak = 0.0f;
	// (vr_mg_horde.qc: the models and sounds of the monsters the waves bring)
	qc::MGH_PrecacheMonsters ();
	qc::VR_AM_Row (armed::ogre);
	bi::precache_model (G->vr_am_model); // (the waves' ogres are armed ones)
	G->ar_preset_over = 0.0f;
	G->ar_preset_n = bi::arenawavesload (qc::VR_ARENA_SkillLevel ());
	if (G->ar_preset_n > 0.0f)
	{
		qc::VR_ARENA_PresetCheck ();
	}
	// (vr_arena_director 1, no preset: the budget director's waves)
	qc::VR_ARENA_DirStart ();
	float t0 = qc::VR_Has (qstr::progs_armorshard_mdl);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Has (qstr::owned_mg3_progs_armorshard_mdl);
	}
	G->ar_shard_mg3 = t0 || F (OFS_RETURN);
	if (qc::VR_Has (qstr::progs_armorshard_mdl) != 0.0f)
	{
		bi::precache_model (qstr::progs_armorshard_mdl);
	}
	else if (G->ar_shard_mg3 != 0.0f)
	{
		bi::precache_model (qstr::owned_mg3_progs_armorshard_mdl);
	}
	bi::precache_model (qstr::progs_armor_mdl);
	bi::precache_sound (qstr::items_armor1_wav);
	// precache_sound(AR_BEEP_TICK);
	bi::precache_sound (Str (G->AR_BEEP_TICK_));
	// precache_sound(AR_BEEP_GO);
	bi::precache_sound (Str (G->AR_BEEP_GO_));
	G->ar_drop_shards = 0.0f;
	G->ar_drop_armour_kind = 0.0f;
	G->ar_supply_say = 0.0f;
	G->ar_count_sounds = 0.0f;
	qc::VR_ARENA_SupplyReset ();
	G->ar_count = 0.0f;
	G->ar_count_at = 0.0f;
	{
		const SelfScope selfScope (G->ar_mgr);
		qc::VR_ARENA_RestBegin (game::self (), qbi::max_ (1.0f, qc::VR_ARENA_RestTime ()));
	}
	t0 = qc::VR_ARENA_SkillLevel ();
	float t1 = qc::VR_ARENA_SkillName (qc::VR_ARENA_SkillLevel ()).bits ();
	float t2 = qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
	float t3 = qc::VR_ARENA_FieldCap ();
	float t4 = qc::VR_ARENA_BossEvery ();
	bi::dprint (
	    bi::sprintf (qstr::arena_s_on_skill_g_s, G->mapname, t0, t1, t2, t3, t4, qbi::cvar_hget (G->cvarh_vr_arena_seed)));
	t0 = qc::VR_ARENA_Pool (1.0f);
	bi::dprint (bi::sprintf (qstr::arena_pool_g_at_wave_1, t0, qc::VR_ARENA_Opt_WaveSize ()));
}

// vr_arena.qc:2792
void VR_ARENA_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Frame);
	if (!G->ar_mgr)
	{
		return;
	}
	// (Debug > Automation: a wave jumped to; the benchmarks' arena mid-wave)
	if (qbi::cvar_hget (G->cvarh_vr_arena_goto) >= 1.0f)
	{
		qc::VR_ARENA_FastForward (qbi::floor (qbi::cvar_hget (G->cvarh_vr_arena_goto)));
		bi::cvar_set (qstr::vr_arena_goto, qstr::n0);
	}
	if (!QI (G->ar_stripped))
	{
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// (its clients are not in yet)
		if (!p)
		{
			return;
		}
		G->ar_stripped = 1.0f;
		qc::VR_ARENA_StripPlayers ();
		I (OFS_RETURN) = qc::VR_ARENA_SkillName (qc::VR_ARENA_SkillLevel ()).id ();
		bi::sprintf (qstr::survival_arena_nl_nl_s_you, F (OFS_RETURN));
		F (OFS_PARM0) = qk::AR_SAY;
		F (OFS_PARM1) = E (G->ar_mgr)->nextthink - G->time;
		float t0 = F (OFS_RETURN);
		QCPP_BUILTIN (695026, 2, 58); // max
		qc::VR_ARENA_ShowAll (Str (QI (t0)), F (OFS_RETURN));
	}
	// QVR: the perks that have to keep their word (vr_arena_perks.qc)
	qc::VR_ARK_Frame ();
	// QVR: the map's walkable places found; a supplies line said again after the perk cards
	qc::VR_ARENA_SupplyFrame ();
	// (the cleanup: bodies and drops whose time has come fade out)
	qc::VR_ARENA_Leftovers ();
	// (the map's boards: vr_arena_banners.qc)
	qc::VR_ARENA_BannerFrame ();
}

// vr_arena.qc:2819
void VR_ARENA_FastForward (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FastForward);
	if (!G->ar_mgr)
	{
		return;
	}
	qc::VR_ARENA_ClearField (G->ar_wave);
	G->ar_plan_left = 0.0f;
	// (the last it has)
	if ((G->ar_preset_n > 0.0f) && (G->ar_preset_after == qk::AR_AFTER_END))
	{
		xWave = qbi::min_ (xWave, G->ar_preset_n);
	}
	G->ar_preset_over = 0.0f;
	G->ar_wave = xWave - 1.0f;
	// (a jump: no rest or countdown first)
	G->ar_count = 0.0f;
	G->ar_count_at = 0.0f;
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::VR_ARENA_WaveStart));
	G->ar_mgr.set (&qfields::nextthink, G->time + 0.5f);
}

/*QUAKED info_arena_spawn (0 .5 .8) (-16 -16 -16) (16 16 16)
A wave's foe comes in here. "kind": 1 (or unset) a ground point, 2 a high one: a wave's ranged and flying foes
come in above the floor there. The waves use these round robin; a point used twice in a wave is stepped aside.
With none in the map, its foes come in a ring 400 units off the player instead.
*/
// vr_arena.qc:2842
void info_arena_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_arena_spawn);
	if (!QI (self->kind))
	{
		self.set (&qfields::kind, 1.0f);
	}
}

/*QUAKED info_arena_item (0 .8 .5) (-16 -16 0) (16 16 32)
Where a wave clear's medkit or armour lands, round robin over the map's item points.
With none in the map, the drops land in a ring 220 units off the player instead.
*/
// vr_arena.qc:2851
void info_arena_item ()
{
	const FnFrame frame (fnum::info_arena_item);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
