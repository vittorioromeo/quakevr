// vr_arena.cpp -- the game code of QuakeC's vr_arena.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int ar_gw = 38820;
constexpr int ar_plan_kind = 38329;
constexpr int ar_plan_boss = 38449;
constexpr int ar_plan_dealt = 38879;
constexpr int ar_pe_used = 38995;
constexpr int ar_pe_delays = 38931;
constexpr int AR_RING_DIRS_ = 39077;
constexpr int AR_ASIDE_DIRS_ = 39102;
constexpr int ar_plan_gun = 38369;
constexpr int ar_plan_tier = 38409;
constexpr int ar_plan_armour = 38489;
constexpr int ar_plan_amask = 38529;
constexpr int ar_plan_gun2 = 38569;
constexpr int ar_plan_infect = 38609;
constexpr int ar_plan_at = 38649;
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
namespace qb
{
} // namespace qb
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// vr_arena.qc:111
void ArrayGet_VR_WAVE_KINDS (float __indexg)
{
	QCPP_ENTERF (24837);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 31.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 8.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::VR_WAVE_KINDS_);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::VR_WAVE_KINDS_ + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::VR_WAVE_KINDS_ + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 6);
						return;
					}
				}
				if (__indexg < 12.0f)
				{
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 10);
						return;
					}
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 11);
					return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 14);
					return;
				}
			}
			if (__indexg < 23.0f)
			{
				if (__indexg < 19.0f)
				{
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 15);
						return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 16);
						return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 17);
						return;
					}
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 20);
					return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 21);
					return;
				}
			}
			if (__indexg < 27.0f)
			{
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 25);
					return;
				}
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 29);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 38.0f)
			{
				if (__indexg < 34.0f)
				{
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 30);
						return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 31);
						return;
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG (g::VR_WAVE_KINDS_ + 32);
						return;
					}
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 33);
					return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 34);
					return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 35);
					return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 36);
					return;
				}
			}
			if (__indexg < 42.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 39);
					return;
				}
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 40);
					return;
				}
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 44);
				return;
			}
		}
		if (__indexg < 53.0f)
		{
			if (__indexg < 49.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 45);
					return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 46);
					return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::VR_WAVE_KINDS_ + 47);
					return;
				}
			}
			if (__indexg < 49.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 48);
				return;
			}
			if (__indexg < 50.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 49);
				return;
			}
			if (__indexg < 51.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 50);
				return;
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 51);
				return;
			}
		}
		if (__indexg < 57.0f)
		{
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 53);
				return;
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 54);
				return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG (g::VR_WAVE_KINDS_ + 55);
				return;
			}
		}
		if (__indexg < 57.0f)
		{
			QCPP_RETURNG (g::VR_WAVE_KINDS_ + 56);
			return;
		}
		if (__indexg < 58.0f)
		{
			QCPP_RETURNG (g::VR_WAVE_KINDS_ + 57);
			return;
		}
		if (__indexg < 59.0f)
		{
			QCPP_RETURNG (g::VR_WAVE_KINDS_ + 58);
			return;
		}
		if (__indexg < 60.0f)
		{
			QCPP_RETURNG (g::VR_WAVE_KINDS_ + 59);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 60.0f));
	QCPP_RETURNG (g::VR_WAVE_KINDS_ + 59);
	return;
}


// vr_arena.qc:811
void ArraySet_ar_gw (float indexs___, float value___)
{
	QCPP_ENTERF (25020);
	// float ar_gw[34];        // (AR_GUN_N)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 34.0f))
		{
			if (indexs___ < 18.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->ar_gw[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->ar_gw[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->ar_gw[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_gw[3] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->ar_gw[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->ar_gw[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->ar_gw[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->ar_gw[7] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->ar_gw[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_gw[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->ar_gw[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->ar_gw[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->ar_gw[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_gw[13] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 15.0f)
				{
					G->ar_gw[14] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 16.0f)
				{
					G->ar_gw[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->ar_gw[16] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 18.0f)
					{
						G->ar_gw[17] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 19.0f)
					{
						G->ar_gw[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->ar_gw[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->ar_gw[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->ar_gw[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->ar_gw[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->ar_gw[23] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					G->ar_gw[24] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 30.0f)
			{
				if (indexs___ < 26.0f)
				{
					G->ar_gw[25] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 27.0f)
				{
					G->ar_gw[26] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 28.0f)
				{
					G->ar_gw[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_gw[28] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				if (indexs___ < 30.0f)
				{
					G->ar_gw[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->ar_gw[30] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 32.0f)
			{
				G->ar_gw[31] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 33.0f)
			{
				G->ar_gw[32] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 34.0f)
			{
				G->ar_gw[33] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:811
void ArrayGet_ar_gw (float __indexg)
{
	QCPP_ENTERF (25021);
	// float ar_gw[34];        // (AR_GUN_N)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 18.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::ar_gw);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::ar_gw + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_gw + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_gw + 3);
						return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::ar_gw + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::ar_gw + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::ar_gw + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_gw + 7);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_gw + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_gw + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::ar_gw + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::ar_gw + 11);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_gw + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_gw + 13);
					return;
				}
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::ar_gw + 14);
				return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::ar_gw + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::ar_gw + 16);
				return;
			}
		}
		if (__indexg < 26.0f)
		{
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::ar_gw + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::ar_gw + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::ar_gw + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::ar_gw + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::ar_gw + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::ar_gw + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::ar_gw + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::ar_gw + 24);
				return;
			}
		}
		if (__indexg < 30.0f)
		{
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::ar_gw + 25);
				return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::ar_gw + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_gw + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_gw + 28);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_gw + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::ar_gw + 30);
				return;
			}
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG (g::ar_gw + 31);
			return;
		}
		if (__indexg < 33.0f)
		{
			QCPP_RETURNG (g::ar_gw + 32);
			return;
		}
		if (__indexg < 34.0f)
		{
			QCPP_RETURNG (g::ar_gw + 33);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 34.0f));
	QCPP_RETURNG (g::ar_gw + 33);
	return;
}

// vr_arena.qc:197
void ArraySet_ar_plan_kind (float indexs___, float value___)
{
	QCPP_ENTERF (25022);
	// float ar_plan_kind[AR_PLAN_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_kind[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_kind[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_kind[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_kind[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_kind[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_kind[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_kind[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_kind[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_kind[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_kind[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_kind[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_kind[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_kind[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_kind[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_kind[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_kind[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_kind[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_kind[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_kind[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_kind[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_kind[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_kind[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_kind[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_kind[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_kind[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_kind[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_kind[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_kind[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_kind[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_kind[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_kind[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_kind[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_kind[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_kind[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_kind[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_kind[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_kind[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_kind[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_kind[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_kind[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:198
void ArraySet_ar_plan_gun (float indexs___, float value___)
{
	QCPP_ENTERF (25023);
	// float ar_plan_gun[AR_PLAN_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_gun[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_gun[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_gun[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_gun[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_gun[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_gun[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_gun[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_gun[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_gun[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_gun[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_gun[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_gun[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_gun[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_gun[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_gun[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_gun[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_gun[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_gun[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_gun[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_gun[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_gun[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_gun[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_gun[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_gun[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_gun[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_gun[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_gun[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_gun[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_gun[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_gun[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_gun[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_gun[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_gun[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_gun[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_gun[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_gun[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_gun[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_gun[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_gun[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_gun[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:200
void ArraySet_ar_plan_boss (float indexs___, float value___)
{
	QCPP_ENTERF (25024);
	// float ar_plan_boss[AR_PLAN_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_boss[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_boss[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_boss[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_boss[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_boss[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_boss[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_boss[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_boss[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_boss[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_boss[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_boss[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_boss[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_boss[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_boss[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_boss[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_boss[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_boss[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_boss[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_boss[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_boss[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_boss[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_boss[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_boss[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_boss[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_boss[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_boss[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_boss[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_boss[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_boss[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_boss[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_boss[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_boss[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_boss[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_boss[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_boss[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_boss[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_boss[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_boss[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_boss[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_boss[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:199
void ArraySet_ar_plan_tier (float indexs___, float value___)
{
	QCPP_ENTERF (25025);
	// float ar_plan_tier[AR_PLAN_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_tier[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_tier[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_tier[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_tier[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_tier[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_tier[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_tier[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_tier[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_tier[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_tier[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_tier[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_tier[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_tier[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_tier[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_tier[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_tier[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_tier[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_tier[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_tier[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_tier[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_tier[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_tier[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_tier[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_tier[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_tier[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_tier[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_tier[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_tier[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_tier[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_tier[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_tier[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_tier[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_tier[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_tier[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_tier[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_tier[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_tier[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_tier[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_tier[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_tier[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:201
void ArraySet_ar_plan_armour (float indexs___, float value___)
{
	QCPP_ENTERF (25026);
	// float ar_plan_armour[AR_PLAN_MAX]; // its armour's type (0 none; vr_agarmor.qc's 1 green, 2 yellow, 3 red)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_armour[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_armour[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_armour[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_armour[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_armour[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_armour[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_armour[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_armour[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_armour[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_armour[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_armour[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_armour[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_armour[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_armour[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_armour[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_armour[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_armour[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_armour[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_armour[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_armour[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_armour[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_armour[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_armour[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_armour[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_armour[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_armour[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_armour[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_armour[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_armour[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_armour[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_armour[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_armour[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_armour[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_armour[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_armour[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_armour[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_armour[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_armour[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_armour[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_armour[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:202
void ArraySet_ar_plan_amask (float indexs___, float value___)
{
	QCPP_ENTERF (25027);
	// float ar_plan_amask[AR_PLAN_MAX];  // and its plates (vr_agarmor.qc's piece bits)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_amask[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_amask[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_amask[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_amask[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_amask[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_amask[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_amask[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_amask[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_amask[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_amask[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_amask[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_amask[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_amask[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_amask[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_amask[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_amask[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_amask[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_amask[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_amask[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_amask[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_amask[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_amask[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_amask[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_amask[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_amask[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_amask[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_amask[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_amask[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_amask[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_amask[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_amask[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_amask[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_amask[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_amask[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_amask[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_amask[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_amask[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_amask[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_amask[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_amask[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:203
void ArraySet_ar_plan_gun2 (float indexs___, float value___)
{
	QCPP_ENTERF (25028);
	// float ar_plan_gun2[AR_PLAN_MAX];   // a preset's: its left hand's weapon (0 none; vr_arena's own waves never plan one)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_gun2[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_gun2[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_gun2[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_gun2[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_gun2[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_gun2[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_gun2[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_gun2[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_gun2[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_gun2[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_gun2[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_gun2[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_gun2[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_gun2[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_gun2[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_gun2[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_gun2[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_gun2[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_gun2[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_gun2[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_gun2[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_gun2[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_gun2[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_gun2[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_gun2[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_gun2[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_gun2[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_gun2[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_gun2[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_gun2[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_gun2[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_gun2[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_gun2[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_gun2[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_gun2[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_gun2[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_gun2[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_gun2[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_gun2[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_gun2[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:204
void ArraySet_ar_plan_infect (float indexs___, float value___)
{
	QCPP_ENTERF (25029);
	// float ar_plan_infect[AR_PLAN_MAX]; // ... what it is infected with (VR_INFECT_ROWS' row, 0 none)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_infect[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_infect[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_infect[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_infect[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_infect[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_infect[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_infect[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_infect[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_infect[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_infect[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_infect[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_infect[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_infect[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_infect[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_infect[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_infect[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_infect[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_infect[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_infect[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_infect[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_infect[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_infect[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_infect[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_infect[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_infect[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_infect[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_infect[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_infect[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_infect[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_infect[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_infect[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_infect[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_infect[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_infect[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_infect[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_infect[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_infect[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_infect[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_infect[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_infect[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:205
void ArraySet_ar_plan_at (float indexs___, float value___)
{
	QCPP_ENTERF (25030);
	// float ar_plan_at[AR_PLAN_MAX];     // ... seconds into the wave it may come in at the earliest
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_at[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_at[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_at[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_at[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_at[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_at[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_at[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_at[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_at[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_at[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_at[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_at[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_at[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_at[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_at[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_at[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_at[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_at[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_at[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_at[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_at[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_at[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_at[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_at[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_at[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_at[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_at[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_at[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_at[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_at[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_at[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_at[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_at[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_at[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_at[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_at[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_at[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_at[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_at[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_at[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:197
void ArrayGet_ar_plan_kind (float __indexg)
{
	QCPP_ENTERF (25031);
	// float ar_plan_kind[AR_PLAN_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_kind);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_kind + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_kind + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_kind + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_kind + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_kind + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_kind + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_kind + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_kind + 39);
	return;
}

// vr_arena.qc:200
void ArrayGet_ar_plan_boss (float __indexg)
{
	QCPP_ENTERF (25032);
	// float ar_plan_boss[AR_PLAN_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_boss);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_boss + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_boss + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_boss + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_boss + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_boss + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_boss + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_boss + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_boss + 39);
	return;
}

// vr_arena.qc:1183
void ArraySet_ar_plan_dealt (float indexs___, float value___)
{
	QCPP_ENTERF (25033);
	// float ar_plan_dealt[AR_PLAN_MAX]; // 1: its gun is the trickle's
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
		{
			if (indexs___ < 21.0f)
			{
				if (indexs___ < 11.0f)
				{
					if (indexs___ < 6.0f)
					{
						if (indexs___ < 3.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_plan_dealt[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_plan_dealt[1] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->ar_plan_dealt[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->ar_plan_dealt[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->ar_plan_dealt[4] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->ar_plan_dealt[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_plan_dealt[6] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->ar_plan_dealt[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ar_plan_dealt[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->ar_plan_dealt[9] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->ar_plan_dealt[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_plan_dealt[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_plan_dealt[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_plan_dealt[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_plan_dealt[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->ar_plan_dealt[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->ar_plan_dealt[16] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->ar_plan_dealt[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ar_plan_dealt[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ar_plan_dealt[19] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 31.0f)
			{
				if (indexs___ < 26.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 21.0f)
						{
							G->ar_plan_dealt[20] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 22.0f)
						{
							G->ar_plan_dealt[21] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->ar_plan_dealt[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_plan_dealt[23] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 25.0f)
					{
						G->ar_plan_dealt[24] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->ar_plan_dealt[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_plan_dealt[26] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->ar_plan_dealt[27] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 29.0f)
				{
					G->ar_plan_dealt[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_plan_dealt[29] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->ar_plan_dealt[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->ar_plan_dealt[31] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->ar_plan_dealt[32] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 34.0f)
				{
					G->ar_plan_dealt[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->ar_plan_dealt[34] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->ar_plan_dealt[35] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					G->ar_plan_dealt[36] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->ar_plan_dealt[37] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 39.0f)
			{
				G->ar_plan_dealt[38] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 40.0f)
			{
				G->ar_plan_dealt[39] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:1183
void ArrayGet_ar_plan_dealt (float __indexg)
{
	QCPP_ENTERF (25034);
	// float ar_plan_dealt[AR_PLAN_MAX]; // 1: its gun is the trickle's
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_dealt);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_dealt + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_dealt + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_dealt + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_dealt + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_dealt + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_dealt + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_dealt + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_dealt + 39);
	return;
}

// vr_arena.qc:1275
void ArraySet_ar_pe_delays (float indexs___, float value___)
{
	QCPP_ENTERF (25035);
	// float ar_pe_delays[AR_ENTRY_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 64.0f))
		{
			if (indexs___ < 33.0f)
			{
				if (indexs___ < 17.0f)
				{
					if (indexs___ < 9.0f)
					{
						if (indexs___ < 5.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_pe_delays[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_pe_delays[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->ar_pe_delays[2] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 4.0f)
							{
								G->ar_pe_delays[3] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 5.0f)
						{
							G->ar_pe_delays[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->ar_pe_delays[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_pe_delays[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->ar_pe_delays[7] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 9.0f)
						{
							G->ar_pe_delays[8] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 10.0f)
						{
							G->ar_pe_delays[9] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 11.0f)
						{
							G->ar_pe_delays[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_pe_delays[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_pe_delays[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_pe_delays[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_pe_delays[14] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 16.0f)
					{
						G->ar_pe_delays[15] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 25.0f)
				{
					if (indexs___ < 21.0f)
					{
						if (indexs___ < 17.0f)
						{
							G->ar_pe_delays[16] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 18.0f)
						{
							G->ar_pe_delays[17] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 19.0f)
						{
							G->ar_pe_delays[18] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 20.0f)
						{
							G->ar_pe_delays[19] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 21.0f)
					{
						G->ar_pe_delays[20] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 22.0f)
					{
						G->ar_pe_delays[21] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 23.0f)
					{
						G->ar_pe_delays[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_pe_delays[23] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 29.0f)
				{
					if (indexs___ < 25.0f)
					{
						G->ar_pe_delays[24] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 26.0f)
					{
						G->ar_pe_delays[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_pe_delays[26] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 28.0f)
					{
						G->ar_pe_delays[27] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 29.0f)
				{
					G->ar_pe_delays[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_pe_delays[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->ar_pe_delays[30] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 32.0f)
				{
					G->ar_pe_delays[31] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 49.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 37.0f)
					{
						if (indexs___ < 33.0f)
						{
							G->ar_pe_delays[32] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 34.0f)
						{
							G->ar_pe_delays[33] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 35.0f)
						{
							G->ar_pe_delays[34] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 36.0f)
						{
							G->ar_pe_delays[35] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 37.0f)
					{
						G->ar_pe_delays[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->ar_pe_delays[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->ar_pe_delays[38] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						G->ar_pe_delays[39] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 45.0f)
				{
					if (indexs___ < 41.0f)
					{
						G->ar_pe_delays[40] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 42.0f)
					{
						G->ar_pe_delays[41] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 43.0f)
					{
						G->ar_pe_delays[42] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 44.0f)
					{
						G->ar_pe_delays[43] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 45.0f)
				{
					G->ar_pe_delays[44] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					G->ar_pe_delays[45] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 47.0f)
				{
					G->ar_pe_delays[46] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 48.0f)
				{
					G->ar_pe_delays[47] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 57.0f)
			{
				if (indexs___ < 53.0f)
				{
					if (indexs___ < 49.0f)
					{
						G->ar_pe_delays[48] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 50.0f)
					{
						G->ar_pe_delays[49] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 51.0f)
					{
						G->ar_pe_delays[50] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 52.0f)
					{
						G->ar_pe_delays[51] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 53.0f)
				{
					G->ar_pe_delays[52] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 54.0f)
				{
					G->ar_pe_delays[53] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 55.0f)
				{
					G->ar_pe_delays[54] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 56.0f)
				{
					G->ar_pe_delays[55] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 61.0f)
			{
				if (indexs___ < 57.0f)
				{
					G->ar_pe_delays[56] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 58.0f)
				{
					G->ar_pe_delays[57] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 59.0f)
				{
					G->ar_pe_delays[58] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 60.0f)
				{
					G->ar_pe_delays[59] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 61.0f)
			{
				G->ar_pe_delays[60] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 62.0f)
			{
				G->ar_pe_delays[61] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 63.0f)
			{
				G->ar_pe_delays[62] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 64.0f)
			{
				G->ar_pe_delays[63] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:1276
void ArraySet_ar_pe_used (float indexs___, float value___)
{
	QCPP_ENTERF (25036);
	// float ar_pe_used[AR_ENTRY_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 64.0f))
		{
			if (indexs___ < 33.0f)
			{
				if (indexs___ < 17.0f)
				{
					if (indexs___ < 9.0f)
					{
						if (indexs___ < 5.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ar_pe_used[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ar_pe_used[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->ar_pe_used[2] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 4.0f)
							{
								G->ar_pe_used[3] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 5.0f)
						{
							G->ar_pe_used[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->ar_pe_used[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ar_pe_used[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->ar_pe_used[7] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 9.0f)
						{
							G->ar_pe_used[8] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 10.0f)
						{
							G->ar_pe_used[9] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 11.0f)
						{
							G->ar_pe_used[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ar_pe_used[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ar_pe_used[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ar_pe_used[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ar_pe_used[14] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 16.0f)
					{
						G->ar_pe_used[15] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 25.0f)
				{
					if (indexs___ < 21.0f)
					{
						if (indexs___ < 17.0f)
						{
							G->ar_pe_used[16] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 18.0f)
						{
							G->ar_pe_used[17] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 19.0f)
						{
							G->ar_pe_used[18] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 20.0f)
						{
							G->ar_pe_used[19] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 21.0f)
					{
						G->ar_pe_used[20] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 22.0f)
					{
						G->ar_pe_used[21] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 23.0f)
					{
						G->ar_pe_used[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ar_pe_used[23] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 29.0f)
				{
					if (indexs___ < 25.0f)
					{
						G->ar_pe_used[24] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 26.0f)
					{
						G->ar_pe_used[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ar_pe_used[26] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 28.0f)
					{
						G->ar_pe_used[27] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 29.0f)
				{
					G->ar_pe_used[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ar_pe_used[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->ar_pe_used[30] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 32.0f)
				{
					G->ar_pe_used[31] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 49.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 37.0f)
					{
						if (indexs___ < 33.0f)
						{
							G->ar_pe_used[32] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 34.0f)
						{
							G->ar_pe_used[33] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 35.0f)
						{
							G->ar_pe_used[34] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 36.0f)
						{
							G->ar_pe_used[35] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 37.0f)
					{
						G->ar_pe_used[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->ar_pe_used[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->ar_pe_used[38] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						G->ar_pe_used[39] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 45.0f)
				{
					if (indexs___ < 41.0f)
					{
						G->ar_pe_used[40] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 42.0f)
					{
						G->ar_pe_used[41] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 43.0f)
					{
						G->ar_pe_used[42] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 44.0f)
					{
						G->ar_pe_used[43] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 45.0f)
				{
					G->ar_pe_used[44] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					G->ar_pe_used[45] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 47.0f)
				{
					G->ar_pe_used[46] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 48.0f)
				{
					G->ar_pe_used[47] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 57.0f)
			{
				if (indexs___ < 53.0f)
				{
					if (indexs___ < 49.0f)
					{
						G->ar_pe_used[48] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 50.0f)
					{
						G->ar_pe_used[49] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 51.0f)
					{
						G->ar_pe_used[50] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 52.0f)
					{
						G->ar_pe_used[51] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 53.0f)
				{
					G->ar_pe_used[52] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 54.0f)
				{
					G->ar_pe_used[53] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 55.0f)
				{
					G->ar_pe_used[54] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 56.0f)
				{
					G->ar_pe_used[55] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 61.0f)
			{
				if (indexs___ < 57.0f)
				{
					G->ar_pe_used[56] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 58.0f)
				{
					G->ar_pe_used[57] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 59.0f)
				{
					G->ar_pe_used[58] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 60.0f)
				{
					G->ar_pe_used[59] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 61.0f)
			{
				G->ar_pe_used[60] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 62.0f)
			{
				G->ar_pe_used[61] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 63.0f)
			{
				G->ar_pe_used[62] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 64.0f)
			{
				G->ar_pe_used[63] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena.qc:1276
void ArrayGet_ar_pe_used (float __indexg)
{
	QCPP_ENTERF (25037);
	// float ar_pe_used[AR_ENTRY_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 33.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 9.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_pe_used);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_pe_used + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::ar_pe_used + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::ar_pe_used + 3);
							return;
						}
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 7);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 14);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 15);
					return;
				}
			}
			if (__indexg < 25.0f)
			{
				if (__indexg < 21.0f)
				{
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 16);
						return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 17);
						return;
					}
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 19);
						return;
					}
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 20);
					return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 21);
					return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 23);
					return;
				}
			}
			if (__indexg < 29.0f)
			{
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 26);
					return;
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 27);
					return;
				}
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 30);
				return;
			}
			if (__indexg < 32.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 31);
				return;
			}
		}
		if (__indexg < 49.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 37.0f)
				{
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 32);
						return;
					}
					if (__indexg < 34.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 33);
						return;
					}
					if (__indexg < 35.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 34);
						return;
					}
					if (__indexg < 36.0f)
					{
						QCPP_RETURNG (g::ar_pe_used + 35);
						return;
					}
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 39);
					return;
				}
			}
			if (__indexg < 45.0f)
			{
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 40);
					return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 41);
					return;
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 43);
					return;
				}
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 45);
				return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 46);
				return;
			}
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 47);
				return;
			}
		}
		if (__indexg < 57.0f)
		{
			if (__indexg < 53.0f)
			{
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 48);
					return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 50);
					return;
				}
				if (__indexg < 52.0f)
				{
					QCPP_RETURNG (g::ar_pe_used + 51);
					return;
				}
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 53);
				return;
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 54);
				return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 55);
				return;
			}
		}
		if (__indexg < 61.0f)
		{
			if (__indexg < 57.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 56);
				return;
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 57);
				return;
			}
			if (__indexg < 59.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 58);
				return;
			}
			if (__indexg < 60.0f)
			{
				QCPP_RETURNG (g::ar_pe_used + 59);
				return;
			}
		}
		if (__indexg < 61.0f)
		{
			QCPP_RETURNG (g::ar_pe_used + 60);
			return;
		}
		if (__indexg < 62.0f)
		{
			QCPP_RETURNG (g::ar_pe_used + 61);
			return;
		}
		if (__indexg < 63.0f)
		{
			QCPP_RETURNG (g::ar_pe_used + 62);
			return;
		}
		if (__indexg < 64.0f)
		{
			QCPP_RETURNG (g::ar_pe_used + 63);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 64.0f));
	QCPP_RETURNG (g::ar_pe_used + 63);
	return;
}

// vr_arena.qc:1275
void ArrayGet_ar_pe_delays (float __indexg)
{
	QCPP_ENTERF (25038);
	// float ar_pe_delays[AR_ENTRY_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 33.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 9.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_pe_delays);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_pe_delays + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::ar_pe_delays + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::ar_pe_delays + 3);
							return;
						}
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 7);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 14);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 15);
					return;
				}
			}
			if (__indexg < 25.0f)
			{
				if (__indexg < 21.0f)
				{
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 16);
						return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 17);
						return;
					}
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 19);
						return;
					}
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 20);
					return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 21);
					return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 23);
					return;
				}
			}
			if (__indexg < 29.0f)
			{
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 26);
					return;
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 27);
					return;
				}
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 30);
				return;
			}
			if (__indexg < 32.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 31);
				return;
			}
		}
		if (__indexg < 49.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 37.0f)
				{
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 32);
						return;
					}
					if (__indexg < 34.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 33);
						return;
					}
					if (__indexg < 35.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 34);
						return;
					}
					if (__indexg < 36.0f)
					{
						QCPP_RETURNG (g::ar_pe_delays + 35);
						return;
					}
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 39);
					return;
				}
			}
			if (__indexg < 45.0f)
			{
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 40);
					return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 41);
					return;
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 43);
					return;
				}
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 45);
				return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 46);
				return;
			}
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 47);
				return;
			}
		}
		if (__indexg < 57.0f)
		{
			if (__indexg < 53.0f)
			{
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 48);
					return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 50);
					return;
				}
				if (__indexg < 52.0f)
				{
					QCPP_RETURNG (g::ar_pe_delays + 51);
					return;
				}
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 53);
				return;
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 54);
				return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 55);
				return;
			}
		}
		if (__indexg < 61.0f)
		{
			if (__indexg < 57.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 56);
				return;
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 57);
				return;
			}
			if (__indexg < 59.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 58);
				return;
			}
			if (__indexg < 60.0f)
			{
				QCPP_RETURNG (g::ar_pe_delays + 59);
				return;
			}
		}
		if (__indexg < 61.0f)
		{
			QCPP_RETURNG (g::ar_pe_delays + 60);
			return;
		}
		if (__indexg < 62.0f)
		{
			QCPP_RETURNG (g::ar_pe_delays + 61);
			return;
		}
		if (__indexg < 63.0f)
		{
			QCPP_RETURNG (g::ar_pe_delays + 62);
			return;
		}
		if (__indexg < 64.0f)
		{
			QCPP_RETURNG (g::ar_pe_delays + 63);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 64.0f));
	QCPP_RETURNG (g::ar_pe_delays + 63);
	return;
}

// vr_arena.qc:1561
void ArrayGet_AR_RING_DIRS (float __indexg)
{
	QCPP_ENTERF (25039);
	// vector AR_RING_DIRS[8] = { '1 0 0', '-0.5 0.87 0', '-1 0 0', '-0.5 -0.87 0', '0.5 -0.87 0', '0.5 0.87 0', '0.7 0.7 0',
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::AR_RING_DIRS_);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::AR_RING_DIRS_ + 3);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::AR_RING_DIRS_ + 6);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::AR_RING_DIRS_ + 9);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::AR_RING_DIRS_ + 12);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::AR_RING_DIRS_ + 15);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::AR_RING_DIRS_ + 18);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::AR_RING_DIRS_ + 21);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::AR_RING_DIRS_ + 21);
	return;
}

// vr_arena.qc:1568
void ArrayGet_AR_ASIDE_DIRS (float __indexg)
{
	QCPP_ENTERF (25040);
	// vector AR_ASIDE_DIRS[5] = { '0 0 0', '1 1 0', '-1 1 0', '1 -1 0', '-1 -1 0' };
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::AR_ASIDE_DIRS_);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::AR_ASIDE_DIRS_ + 3);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::AR_ASIDE_DIRS_ + 6);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::AR_ASIDE_DIRS_ + 9);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::AR_ASIDE_DIRS_ + 12);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (g::AR_ASIDE_DIRS_ + 12);
	return;
}

// vr_arena.qc:198
void ArrayGet_ar_plan_gun (float __indexg)
{
	QCPP_ENTERF (25041);
	// float ar_plan_gun[AR_PLAN_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_gun);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_gun + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_gun + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_gun + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_gun + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_gun + 39);
	return;
}

// vr_arena.qc:199
void ArrayGet_ar_plan_tier (float __indexg)
{
	QCPP_ENTERF (25042);
	// float ar_plan_tier[AR_PLAN_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_tier);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_tier + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_tier + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_tier + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_tier + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_tier + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_tier + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_tier + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_tier + 39);
	return;
}

// vr_arena.qc:201
void ArrayGet_ar_plan_armour (float __indexg)
{
	QCPP_ENTERF (25043);
	// float ar_plan_armour[AR_PLAN_MAX]; // its armour's type (0 none; vr_agarmor.qc's 1 green, 2 yellow, 3 red)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_armour);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_armour + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_armour + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_armour + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_armour + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_armour + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_armour + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_armour + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_armour + 39);
	return;
}

// vr_arena.qc:202
void ArrayGet_ar_plan_amask (float __indexg)
{
	QCPP_ENTERF (25044);
	// float ar_plan_amask[AR_PLAN_MAX];  // and its plates (vr_agarmor.qc's piece bits)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_amask);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_amask + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_amask + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_amask + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_amask + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_amask + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_amask + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_amask + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_amask + 39);
	return;
}

// vr_arena.qc:203
void ArrayGet_ar_plan_gun2 (float __indexg)
{
	QCPP_ENTERF (25045);
	// float ar_plan_gun2[AR_PLAN_MAX];   // a preset's: its left hand's weapon (0 none; vr_arena's own waves never plan one)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_gun2);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_gun2 + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_gun2 + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_gun2 + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_gun2 + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_gun2 + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_gun2 + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_gun2 + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_gun2 + 39);
	return;
}

// vr_arena.qc:204
void ArrayGet_ar_plan_infect (float __indexg)
{
	QCPP_ENTERF (25046);
	// float ar_plan_infect[AR_PLAN_MAX]; // ... what it is infected with (VR_INFECT_ROWS' row, 0 none)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_infect);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_infect + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_infect + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_infect + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_infect + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_infect + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_infect + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_infect + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_infect + 39);
	return;
}

// vr_arena.qc:205
void ArrayGet_ar_plan_at (float __indexg)
{
	QCPP_ENTERF (25047);
	// float ar_plan_at[AR_PLAN_MAX];     // ... seconds into the wave it may come in at the earliest
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 21.0f)
		{
			if (__indexg < 11.0f)
			{
				if (__indexg < 6.0f)
				{
					if (__indexg < 3.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::ar_plan_at);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ar_plan_at + 1);
							return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 4);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 6);
						return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 9);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 14);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 16);
					return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 17);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 19);
				return;
			}
		}
		if (__indexg < 31.0f)
		{
			if (__indexg < 26.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::ar_plan_at + 21);
						return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 24);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 29);
				return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::ar_plan_at + 31);
					return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 32);
				return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 34);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (g::ar_plan_at + 36);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG (g::ar_plan_at + 37);
			return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG (g::ar_plan_at + 38);
			return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG (g::ar_plan_at + 39);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 40.0f));
	QCPP_RETURNG (g::ar_plan_at + 39);
	return;
}


// vr_arena.qc:132
float VR_WaveKind_ByName (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaveKind_ByName);
	float i;
	bool t0;
	// for(float i = 0; i < VR_WAVE_KINDS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 15.0f))
			break;
		// if(VR_WAVE_KINDS[i].name == xName) { return i; }
		t0 = QCPP_SEQ ((qc::ArrayGet_VR_WAVE_KINDS (i * 4.0f), I (OFS_RETURN)), xName);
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

// vr_arena.qc:291
float VR_ARENA_On ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_On);
	float t0;
	// if(isarenamap(mapname)) { return TRUE; }
	t0 = bi::isarenamap (G->mapname) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// if(!ar_listed_asked)
	if (!QI (G->ar_listed_asked))
	{
		// ar_listed_asked = 1;
		G->ar_listed_asked = 1.0f;
		// ar_listed = stof(arenawavesfield(-2, 0, 0)); // (a preset assigned to this map: an arena map, by its name)
		G->ar_listed = bi::stof (bi::arenawavesfield (-2.0f, 0.0f, 0.0f));
	}
	// return ar_listed || cvar_hget(cvarh_vr_arena) != 0;
	t0 = G->ar_listed != 0.0f;
	if (!QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_arena) != 0.0f;
	}
	return G->ar_listed || t0;
}

// vr_arena.qc:302
float VR_ARENA_Mod (float x, float xMod)
{
	const FnFrame frame (fnum::VR_ARENA_Mod);
	float r, t0;
	// float r = x - xMod * floor(x / xMod);
	t0 = xMod * qbi::floor (x / xMod);
	r = x - t0;
	// if(r < 0)  { r = r + xMod; }
	if (r < 0.0f)
	{
		r = r + xMod;
	}
	// if(r >= xMod) { r = r - xMod; }
	if (r >= xMod)
	{
		r = r - xMod;
	}
	// return r;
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
	float s, m, ternary, ternary_77505, ternary_77506;
	// float s = VR_ARENA_SkillLevel();
	s = qc::VR_ARENA_SkillLevel ();
	// float m = s < 1 ? easy : s < 2 ? 1 : s < 3 ? hard : nightmare;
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
	m = ternary;
	// return max(0, 1 + cvar_hget(cvarh_vr_arena_skill_impact) * (m - 1));
	return qbi::max_ (0.0f, 1.0f + (qbi::cvar_hget (G->cvarh_vr_arena_skill_impact) * (m - 1.0f)));
}

// vr_arena.qc:334
Str VR_ARENA_SkillName (float xSkill)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SkillName);
	int ternary, ternary_77501, ternary_77502;
	// return xSkill < 1 ? "Easy" : xSkill < 2 ? "Normal" : xSkill < 3 ? "Hard" : "Nightmare";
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
	return qc::clamp (F (OFS_RETURN), G->cVR_Forcegrab_AfterFoe, 10.0f);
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
	return qc::clamp (F (OFS_RETURN), 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// vr_arena.qc:349
float VR_ARENA_Opt_ArmorEvery ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Opt_ArmorEvery);
	// float() VR_ARENA_Opt_ArmorEvery { return clamp(cvar_hget(cvarh_vr_arena_armor_every), 0, AR_ARMOR_MAX); }
	F (OFS_PARM0) = G->cvarh_vr_arena_armor_every;
	QCPP_BUILTIN (690126, 1, 241); // cvar_hget
	return qc::clamp (F (OFS_RETURN), 0.0f, G->IID_EMPATHY_SHIELDS_);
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
	float grow, n, ternary, t0, t1;
	// float grow = VR_ARENA_Opt_AliveGrow();
	grow = qc::VR_ARENA_Opt_AliveGrow ();
	// float n = VR_ARENA_Opt_AliveMax() + (grow > 0 ? floor(max(0, xWave - 1) / grow) : 0);
	t1 = qc::VR_ARENA_Opt_AliveMax ();
	if (grow > 0.0f)
	{
		t0 = qbi::floor (qbi::max_ (0.0f, xWave - 1.0f) / grow);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	n = t1 + ternary;
	// return clamp(VR_ARENA_SkillCount(n), 1, VR_ARENA_FieldCap());
	t0 = qc::VR_ARENA_SkillWhole (qc::VR_ARENA_SkillCount (n) * qc::VR_ARENA_Crowd (qvr::vr_arena_coop_foes.value));
	return qc::clamp (t0, 1.0f, qc::VR_ARENA_FieldCap ());
}

// vr_arena.qc:376
float VR_ARENA_SpawnGap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnGap);
	float lo, t0;
	// float lo = VR_ARENA_SkillTime(VR_ARENA_Opt_Gap(), AR_TICK);
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Gap ();
	F (OFS_PARM1) = G->cVR_Forcegrab_AfterFoe;
	QCPP_CALL (690192, 2, qct::VR_ARENA_SkillTime);
	lo = F (OFS_RETURN);
	// return lo + lo * VR_ARENA_Rand();
	t0 = lo * qc::VR_ARENA_Rand ();
	return lo + t0;
}

// vr_arena.qc:385
float VR_ARENA_SkillTime (float xSec, float xMin)
{
	const FnFrame frame (fnum::VR_ARENA_SkillTime);
	float f;
	// float f = VR_ARENA_Skill(0.75, 1.25, 1.5);
	f = qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	// if(f <= 0) { return xSec; }
	if (f <= 0.0f)
	{
		return xSec;
	}
	// return max(xMin, xSec / f);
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
	float f;
	// float f = VR_ARENA_Skill(0.75, 1.25, 1.5);
	f = qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	// if(xN <= 0) { return 0; }
	if (xN <= 0.0f)
	{
		return 0.0f;
	}
	// if(f <= 0) { return xN; }
	if (f <= 0.0f)
	{
		return xN;
	}
	// return clamp(VR_ARENA_SkillWhole(xN / f), xMin, xMax);
	return qc::clamp (qc::VR_ARENA_SkillWhole (xN / f), xMin, xMax);
}

// vr_arena.qc:411
float VR_ARENA_SkillGap (float xN, float xMax)
{
	const FnFrame frame (fnum::VR_ARENA_SkillGap);
	// if(xN <= 0) { return 0; }
	if (xN <= 0.0f)
	{
		return 0.0f;
	}
	// return clamp(VR_ARENA_SkillWhole(xN * VR_ARENA_Skill(0.75, 1.25, 1.5)), 1, xMax);
	return qc::clamp (qc::VR_ARENA_SkillWhole (xN * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f)), 1.0f, xMax);
}

// vr_arena.qc:419
float VR_ARENA_SkillWorth (float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SkillWorth);
	// return max(1, VR_ARENA_SkillWhole(xValue * VR_ARENA_Skill(0.75, 1.25, 1.5)));
	return qbi::max_ (1.0f, qc::VR_ARENA_SkillWhole (xValue * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f)));
}

// vr_arena.qc:428
float VR_ARENA_WaveAdj (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveAdj);
	float s, d, ternary, ternary_77503, ternary_77504, t0;
	// float s = VR_ARENA_SkillLevel();
	s = qc::VR_ARENA_SkillLevel ();
	// float d = s < 1 ? 3 : s < 2 ? 0 : s < 3 ? -2 : -4;
	if (s < 1.0f)
	{
		ternary = 3.0f;
	}
	else
	{
		if (s < 2.0f)
		{
			ternary_77503 = 0.0f;
		}
		else
		{
			if (s < 3.0f)
			{
				ternary_77504 = -2.0f;
			}
			else
			{
				ternary_77504 = -4.0f;
			}
			ternary_77503 = ternary_77504;
		}
		ternary = ternary_77503;
	}
	d = ternary;
	// return max(2, xWave + d * cvar_hget(cvarh_vr_arena_skill_impact));
	t0 = d * qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
	return qbi::max_ (2.0f, xWave + t0);
}

// vr_arena.qc:438
float VR_ARENA_EarlyUnarmed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_EarlyUnarmed);
	float s, m, ternary, ternary_77502, ternary_77503;
	// float s = VR_ARENA_SkillLevel();
	s = qc::VR_ARENA_SkillLevel ();
	// float m = s < 1 ? 0.30 : s < 2 ? 0.20 : s < 3 ? 0.15 : 0.10;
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
	m = ternary;
	// return clamp(0.20 + cvar_hget(cvarh_vr_arena_skill_impact) * (m - 0.20), 0, 0.5);
	return qc::clamp (0.200000003f + (qbi::cvar_hget (G->cvarh_vr_arena_skill_impact) * (m - 0.200000003f)), 0.0f, 0.5f);
}

// vr_arena.qc:448
float VR_ARENA_BossEvery ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossEvery);
	float every, t0;
	// float every = VR_ARENA_Opt_BossEvery();
	every = qc::VR_ARENA_Opt_BossEvery ();
	// if(every <= 0) { return 0; }
	if (every <= 0.0f)
	{
		return 0.0f;
	}
	// if(VR_ARENA_SkillLevel() >= 1) { return every; }
	t0 = qc::VR_ARENA_SkillLevel () >= 1.0f;
	if (QI (t0))
	{
		return every;
	}
	// return every + cvar_hget(cvarh_vr_arena_skill_impact);
	t0 = every + qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
	return t0;
}

// vr_arena.qc:457
float VR_ARENA_BossTwice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossTwice);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	// float() VR_ARENA_BossTwice = { return VR_ARENA_SkillLevel() >= 3 && cvar_hget(cvarh_vr_arena_skill_impact) > 0; }
	t0 = qc::VR_ARENA_SkillLevel () >= 3.0f;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_arena_skill_impact) > 0.0f;
	}
	return t0 && t1;
}

// vr_arena.qc:463
float VR_ARENA_BossHealth (float xHealth, float xPlanBoss)
{
	const FnFrame frame (fnum::VR_ARENA_BossHealth);
	float h, t0;
	// float h = xHealth * VR_ARENA_Opt_BossHealth() * VR_ARENA_Skill(0.75, 1.25, 1.5);
	t0 = xHealth * qc::VR_ARENA_Opt_BossHealth ();
	h = t0 * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	// if(xPlanBoss >= 2) { h = h / 2; }
	if (xPlanBoss >= 2.0f)
	{
		h = h / 2.0f;
	}
	// return max(1, floor(h) + 1);
	t0 = qbi::floor (h) + 1.0f;
	return qbi::max_ (1.0f, t0);
}

// vr_arena.qc:472
float VR_ARENA_TierOf (float xTier)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_TierOf);
	// if(xTier >= AR_BOSS_MARK) { return xTier - AR_BOSS_MARK; }
	if (xTier >= G->FL_CLIENT_)
	{
		return xTier - G->FL_CLIENT_;
	}
	// return xTier;
	return xTier;
}

// vr_arena.qc:480
float VR_ARENA_KillScore (float xTier, float xBoss)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_KillScore);
	float t, per;
	// float t = clamp(xTier, 1, 3);
	t = qc::clamp (xTier, 1.0f, 3.0f);
	// float per = VR_ARENA_Opt_ScoreKill() * t;
	per = qc::VR_ARENA_Opt_ScoreKill () * t;
	// if(xBoss) { per = per * AR_KILL_BOSS; }
	if (xBoss != 0.0f)
	{
		per = per * G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return VR_ARENA_SkillWorth(per);
	return qc::VR_ARENA_SkillWorth (per);
}

// vr_arena.qc:488
float VR_ARENA_WaveBonus (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveBonus);
	// float(float xWave) VR_ARENA_WaveBonus = { return VR_ARENA_SkillWorth(AR_WAVE_BONUS * xWave); }
	return qc::VR_ARENA_SkillWorth (G->VR_THROW_MISSILE_SPEED_ * xWave);
}

// vr_arena.qc:496
float VR_ARENA_MedkitCount (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_MedkitCount);
	// float(float xWave) VR_ARENA_MedkitCount = { return VR_ARENA_SkillSupply(VR_ARENA_Opt_Medkits(), 1, AR_KIT_MAX); }
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Medkits ();
	F (OFS_PARM1) = 1.0f;
	F (OFS_PARM2) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QCPP_CALL (690372, 3, qct::VR_ARENA_SkillSupply);
	return F (OFS_RETURN);
}

// vr_arena.qc:498
float VR_ARENA_ArmourKind (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourKind);
	float every, ternary;
	bool t0;
	// float every = VR_ARENA_SkillGap(VR_ARENA_Opt_ArmorEvery(), AR_ARMOR_MAX);
	F (OFS_PARM0) = qc::VR_ARENA_Opt_ArmorEvery ();
	F (OFS_PARM1) = G->IID_EMPATHY_SHIELDS_;
	QCPP_CALL (690377, 2, qct::VR_ARENA_SkillGap);
	every = F (OFS_RETURN);
	// if(every <= 0) { return 0; }
	if (every <= 0.0f)
	{
		return 0.0f;
	}
	// if(VR_ARENA_Mod(xWave, every) != 0) { return 0; }
	t0 = qc::VR_ARENA_Mod (xWave, every) != 0.0f;
	if (t0)
	{
		return 0.0f;
	}
	// if(xWave < AR_W_FIEND) { return 1; }
	if (xWave < G->IID_EMPATHY_SHIELDS_)
	{
		return 1.0f;
	}
	// return VR_ARENA_Mod(xWave / every, 2) == 1 ? 2 : 1;
	t0 = qc::VR_ARENA_Mod (xWave / every, 2.0f) == 1.0f;
	if (t0)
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
	float base, t0;
	// float base = VR_ARENA_Mod(cvar_hget(cvarh_vr_arena_seed), 30000);
	base = qc::VR_ARENA_Mod (qbi::cvar_hget (G->cvarh_vr_arena_seed), 30000.0f);
	// if(cvar_hget(cvarh_vr_arena_seed) <= 0) { base = 1 + floor(29998 * random()); } // (an unseeded run: its own ladder)
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_seed) <= 0.0f;
	if (QI (t0))
	{
		base = 1.0f + qbi::floor (29998.0f * qbi::random ());
	}
	// base = base + 7919 * xWave;
	base = base + (7919.0f * xWave);
	// ar_s1 = 1 + VR_ARENA_Mod(base, 30268);
	G->ar_s1 = 1.0f + qc::VR_ARENA_Mod (base, 30268.0f);
	// ar_s2 = 1 + VR_ARENA_Mod(3 * base + 17, 30306);
	G->ar_s2 = 1.0f + qc::VR_ARENA_Mod ((3.0f * base) + 17.0f, 30306.0f);
	// ar_s3 = 1 + VR_ARENA_Mod(7 * base + 29, 30322);
	G->ar_s3 = 1.0f + qc::VR_ARENA_Mod ((7.0f * base) + 29.0f, 30322.0f);
	// }
}

// vr_arena.qc:523
float VR_ARENA_Rand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Rand);
	float r, t0;
	// ar_s1 = VR_ARENA_Mod(171 * ar_s1, 30269);
	G->ar_s1 = qc::VR_ARENA_Mod (171.0f * G->ar_s1, 30269.0f);
	// ar_s2 = VR_ARENA_Mod(172 * ar_s2, 30307);
	G->ar_s2 = qc::VR_ARENA_Mod (172.0f * G->ar_s2, 30307.0f);
	// ar_s3 = VR_ARENA_Mod(170 * ar_s3, 30323);
	G->ar_s3 = qc::VR_ARENA_Mod (170.0f * G->ar_s3, 30323.0f);
	// float r = ar_s1 / 30269 + ar_s2 / 30307 + ar_s3 / 30323;
	t0 = (G->ar_s1 / 30269.0f) + (G->ar_s2 / 30307.0f);
	r = t0 + (G->ar_s3 / 30323.0f);
	// return r - floor(r);
	t0 = r - qbi::floor (r);
	return t0;
}

// vr_arena.qc:546
float VR_ARENA_WeaponTier (float xKind, float xGun)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WeaponTier);
	float i, ternary, t0;
	// if(xKind == AR_SP_OGRE || xKind == AR_SP_FIEND)    { return 2; }
	if ((xKind == G->AID_LAVA_NAILS_) || (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		return 2.0f;
	}
	// if(xKind == AR_SP_HKNIGHT)                         { return 3; }
	if (xKind == G->AID_PLASMA_)
	{
		return 3.0f;
	}
	// float i = VR_ARENA_GunRow(xGun);
	i = qc::VR_ARENA_GunRow (xGun);
	// return i >= 0 ? VR_ARENA_GunTier(i) : 1;
	if (i >= 0.0f)
	{
		t0 = qc::VR_ARENA_GunTier (i);
		ternary = t0;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_arena.qc:556
float VR_ARENA_PickTierGun (float xTier, float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickTierGun);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float i, sum, r, w;
	bool t0;
	// float sum = 0;
	sum = 0.0f;
	// for(i = 0; i < AR_GUN_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_PLASMA_GUN_))
			break;
		// if(VR_ARENA_GunTier(i) == xTier && xWave >= VR_ARENA_GunEligible(i) && VR_ARENA_GunOk(i)) { sum = sum + VR_ARENA_GunShare(i); }
		t0 = qc::VR_ARENA_GunTier (i) == xTier;
		if (t0)
		{
			t1 = xWave >= qc::VR_ARENA_GunEligible (i);
		}
		t0 = t0 && t1;
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_ARENA_GunOk (i);
		}
		if (t0 && F (OFS_RETURN))
		{
			sum = sum + qc::VR_ARENA_GunShare (i);
		}
		// }
		i = i + 1.0f;
	}
	// float r = VR_ARENA_Rand() * sum;
	r = qc::VR_ARENA_Rand () * sum;
	// for(i = 0; i < AR_GUN_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_PLASMA_GUN_))
			break;
		// if(VR_ARENA_GunTier(i) != xTier || xWave < VR_ARENA_GunEligible(i) || !VR_ARENA_GunOk(i)) { continue; }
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
			// float w = VR_ARENA_GunShare(i);
		}
		else
		{
			w = qc::VR_ARENA_GunShare (i);
			// if(r < w) { return VR_ARENA_GunDeal(i); }
			if (r < w)
			{
				return qc::VR_ARENA_GunDeal (i);
			}
			// r = r - w;
			r = r - w;
			// }
		}
		i = i + 1.0f;
	}
	// return WID_SHOTGUN;
	return 4.0f;
}

// vr_arena.qc:577
float VR_ARENA_PickBossGun (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickBossGun);
	float r;
	bool t0;
	// float r = VR_ARENA_Rand();
	r = qc::VR_ARENA_Rand ();
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_TIER3) && r < 0.25) { return VR_ARENA_PickTierGun(3, xWave); }
	t0 = xWave >= qc::VR_ARENA_WaveAdj (G->QVR_PARTICLE_PRESET_BATTERYSMOKE_);
	if (t0 && (r < 0.25f))
	{
		return qc::VR_ARENA_PickTierGun (3.0f, xWave);
	}
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_TIER2) && r < 0.60) { return VR_ARENA_PickTierGun(2, xWave); }
	t0 = xWave >= qc::VR_ARENA_WaveAdj (G->MOVETYPE_BOUNCE_);
	if (t0 && (r < 0.600000024f))
	{
		return qc::VR_ARENA_PickTierGun (2.0f, xWave);
	}
	// return VR_ARENA_PickTierGun(1, xWave);
	return qc::VR_ARENA_PickTierGun (1.0f, xWave);
}

// vr_arena.qc:657
void VR_ARENA_GunRowIs (float c, float from, float tier, float share, float peak, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunRowIs);
	// ar_gr_lo = c;
	G->ar_gr_lo = c;
	// ar_gr_hi = c;
	G->ar_gr_hi = c;
	// ar_gr_from = from;
	G->ar_gr_from = from;
	// ar_gr_tier = tier;
	G->ar_gr_tier = tier;
	// ar_gr_share = share;
	G->ar_gr_share = share;
	// ar_gr_peak = peak;
	G->ar_gr_peak = peak;
	// ar_gr_name = name;
	G->ar_gr_name = name;
	// }
}

// vr_arena.qc:668
void VR_ARENA_GunRowSet (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunRowSet);
	// if(i == 0)       { VR_ARENA_GunRowIs(WID_SHOTGUN, 0, 1, 0.6, 2, "shotgun"); }
	if (i == 0.0f)
	{
		qc::VR_ARENA_GunRowIs (4.0f, 0.0f, 1.0f, 0.600000024f, 2.0f, qstr::shotgun);
		// }
		return;
	}
	// else if(i == 1)  { VR_ARENA_GunRowIs(WID_NAILPISTOL, 0, 1, 0.3, 2, "nail pistol"); }
	if (i == 1.0f)
	{
		qc::VR_ARENA_GunRowIs (29.0f, 0.0f, 1.0f, 0.300000012f, 2.0f, qstr::nail_pistol);
		// }
		return;
	}
	// else if(i == 2)  { VR_ARENA_GunRowIs(WID_AXE, 0, 1, 0.1, 2, "axe"); }
	if (i == 2.0f)
	{
		qc::VR_ARENA_GunRowIs (2.0f, 0.0f, 1.0f, 0.100000001f, 2.0f, qstr::axe);
		// }
		return;
	}
	// else if(i == 3)  { VR_ARENA_GunRowIs(WID_CROWBAR, 0, 1, 0.1, 2, "crowbar"); }
	if (i == 3.0f)
	{
		qc::VR_ARENA_GunRowIs (17.0f, 0.0f, 1.0f, 0.100000001f, 2.0f, qstr::crowbar);
		// }
		return;
	}
	// else if(i == 4)  { VR_ARENA_GunRowIs(WID_SUPER_SHOTGUN, 3, 2, 0.5, 2, "super shotgun"); }
	if (i == 4.0f)
	{
		qc::VR_ARENA_GunRowIs (5.0f, 3.0f, 2.0f, 0.5f, 2.0f, qstr::super_shotgun);
		// }
		return;
	}
	// else if(i == 5)  { VR_ARENA_GunRowIs(WID_NAILGUN, 5, 2, 0.5, 2, "nailgun"); }
	if (i == 5.0f)
	{
		qc::VR_ARENA_GunRowIs (6.0f, 5.0f, 2.0f, 0.5f, 2.0f, qstr::nailgun);
		// }
		return;
	}
	// else if(i == 6)  { VR_ARENA_GunRowIs(WID_REVOLVER, 6, 2, 0.5, 0, "heavy revolver"); }
	if (i == 6.0f)
	{
		qc::VR_ARENA_GunRowIs (31.0f, 6.0f, 2.0f, 0.5f, 0.0f, qstr::heavy_revolver);
		// }
		return;
	}
	// else if(i == 7)  { VR_ARENA_GunRowIs(WID_SUPER_NAILGUN, 7, 2, 1, 2, "super nailgun"); }
	if (i == 7.0f)
	{
		qc::VR_ARENA_GunRowIs (7.0f, 7.0f, 2.0f, 1.0f, 2.0f, qstr::super_nailgun);
		// }
		return;
	}
	// else if(i == 8)  { VR_ARENA_GunRowIs(WID_GRUNTGUN, 8, 2, 0.6, 0, "burst rifle"); }
	if (i == 8.0f)
	{
		qc::VR_ARENA_GunRowIs (15.0f, 8.0f, 2.0f, 0.600000024f, 0.0f, qstr::burst_rifle);
		// }
		return;
	}
	// else if(i == 9)  { VR_ARENA_GunRowIs(WID_SWORD, 9, 1, 0.3, 0, "knight's sword"); }
	if (i == 9.0f)
	{
		qc::VR_ARENA_GunRowIs (13.0f, 9.0f, 1.0f, 0.300000012f, 0.0f, qstr::knight_s_sword);
		// }
		return;
	}
	// else if(i == 10) { VR_ARENA_GunRowIs(WID_GRENADE_LAUNCHER, 10, 3, 1, 2, "grenade launcher"); }
	if (i == 10.0f)
	{
		qc::VR_ARENA_GunRowIs (8.0f, 10.0f, 3.0f, 1.0f, 2.0f, qstr::grenade_launcher);
		// }
		return;
	}
	// else if(i == 11) { VR_ARENA_GunRowIs(WID_ENFRIFLE, 11, 2, 0.6, 0, "enforcer's laser rifle"); }
	if (i == 11.0f)
	{
		qc::VR_ARENA_GunRowIs (16.0f, 11.0f, 2.0f, 0.600000024f, 0.0f, qstr::enforcer_s_laser_rifle);
		// }
		return;
	}
	// else if(i == 12) { VR_ARENA_GunRowIs(WID_ADDEFENDER, 11, 2, 0.5, 0, "defender's shotgun"); }
	if (i == 12.0f)
	{
		qc::VR_ARENA_GunRowIs (23.0f, 11.0f, 2.0f, 0.5f, 0.0f, qstr::defender_s_shotgun);
		// }
		return;
	}
	// else if(i == 13) { VR_ARENA_GunRowIs(WID_PROXIMITY_GUN, 12, 3, 0.5, 2, "proximity gun"); }
	if (i == 13.0f)
	{
		qc::VR_ARENA_GunRowIs (9.0f, 12.0f, 3.0f, 0.5f, 2.0f, qstr::proximity_gun);
		// }
		return;
	}
	// else if(i == 14) { VR_ARENA_GunRowIs(WID_ROCKET_LAUNCHER, 13, 3, 1, 2, "rocket launcher"); }
	if (i == 14.0f)
	{
		qc::VR_ARENA_GunRowIs (10.0f, 13.0f, 3.0f, 1.0f, 2.0f, qstr::rocket_launcher);
		// }
		return;
	}
	// else if(i == 15) { VR_ARENA_GunRowIs(WID_ADCROSSBOW, 13, 2, 0.5, 0, "crossbow"); }
	if (i == 15.0f)
	{
		qc::VR_ARENA_GunRowIs (28.0f, 13.0f, 2.0f, 0.5f, 0.0f, qstr::crossbow);
		// }
		return;
	}
	// else if(i == 16) { VR_ARENA_GunRowIs(WID_LIGHTNING, 16, 3, 1, 2, "lightning gun"); }
	if (i == 16.0f)
	{
		qc::VR_ARENA_GunRowIs (11.0f, 16.0f, 3.0f, 1.0f, 2.0f, qstr::lightning_gun);
		// }
		return;
	}
	// else if(i == 17) { VR_ARENA_GunRowIs(WID_CHAINSAW, 16, 2, 0.3, 0, "chainsaw"); }
	if (i == 17.0f)
	{
		qc::VR_ARENA_GunRowIs (14.0f, 16.0f, 2.0f, 0.300000012f, 0.0f, qstr::chainsaw);
		// }
		return;
	}
	// else if(i == 18) { VR_ARENA_GunRowIs(VR_AG_CODE_HKSWORD, 16, 2, 0.3, 0, "death knight's sword"); }
	if (i == 18.0f)
	{
		qc::VR_ARENA_GunRowIs (G->VR_AG_CODE_HKSWORD_, 16.0f, 2.0f, 0.300000012f, 0.0f, qstr::death_knight_s_sword);
		// }
		return;
	}
	// else if(i == 19) { VR_ARENA_GunRowIs(VR_AG_CODE_SHADOWAXE, 17, 2, 0.3, 0, "Shadow Axe"); }
	if (i == 19.0f)
	{
		qc::VR_ARENA_GunRowIs (G->VR_AG_CODE_SHADOWAXE_, 17.0f, 2.0f, 0.300000012f, 0.0f, qstr::shadow_axe);
		// }
		return;
	}
	// else if(i == 20) { VR_ARENA_GunRowIs(VR_AG_CODE_WIDOWMAKER, 17, 2, 0.5, 0, "Widowmaker"); }
	if (i == 20.0f)
	{
		qc::VR_ARENA_GunRowIs (G->VR_AG_CODE_WIDOWMAKER_, 17.0f, 2.0f, 0.5f, 0.0f, qstr::widowmaker);
		// }
		return;
	}
	// else if(i == 21) { VR_ARENA_GunRowIs(WID_ADGRENADE, 17, 3, 0.5, 0, "grenade soldier's launcher"); }
	if (i == 21.0f)
	{
		qc::VR_ARENA_GunRowIs (21.0f, 17.0f, 3.0f, 0.5f, 0.0f, qstr::grenade_soldier_s_launcher);
		// }
		return;
	}
	// else if(i == 22) { VR_ARENA_GunRowIs(WID_ADPLASMA, 18, 3, 0.5, 0, "plasma soldier's rifle"); }
	if (i == 22.0f)
	{
		qc::VR_ARENA_GunRowIs (22.0f, 18.0f, 3.0f, 0.5f, 0.0f, qstr::plasma_soldier_s_rifle);
		// }
		return;
	}
	// else if(i == 23) { VR_ARENA_GunRowIs(WID_LASER_CANNON, 19, 3, 1, 2, "laser cannon"); }
	if (i == 23.0f)
	{
		qc::VR_ARENA_GunRowIs (12.0f, 19.0f, 3.0f, 1.0f, 2.0f, qstr::laser_cannon);
		// }
		return;
	}
	// else if(i == 24) { VR_ARENA_GunRowIs(WID_MJOLNIR, 19, 2, 0.3, 0, "Mjolnir"); }
	if (i == 24.0f)
	{
		qc::VR_ARENA_GunRowIs (3.0f, 19.0f, 2.0f, 0.300000012f, 0.0f, qstr::mjolnir);
		// }
		return;
	}
	// else if(i == 25)
	if (i == 25.0f)
	{
		// VR_ARENA_GunRowIs(VR_AG_CODE_ADMELEE + VR_ADMELEE_FURY, 19, 2, 0.3, 0, "AD knights' swords");
		qc::VR_ARENA_GunRowIs (111.0f, 19.0f, 2.0f, 0.300000012f, 0.0f, qstr::ad_knights_swords);
		// ar_gr_hi = VR_AG_CODE_ADMELEE + VR_ADMELEE_DGUARD;
		G->ar_gr_hi = 114.0f;
		// }
		return;
	}
	// else if(i == 26) { VR_ARENA_GunRowIs(WID_SUPERAXE, 20, 2, 0.3, 0, "Super Axe"); }
	if (i == 26.0f)
	{
		qc::VR_ARENA_GunRowIs (18.0f, 20.0f, 2.0f, 0.300000012f, 0.0f, qstr::super_axe);
		// }
		return;
	}
	// else if(i == 27) { VR_ARENA_GunRowIs(WID_ADROCKET, 20, 3, 0.5, 0, "rocket soldier's launcher"); }
	if (i == 27.0f)
	{
		qc::VR_ARENA_GunRowIs (20.0f, 20.0f, 3.0f, 0.5f, 0.0f, qstr::rocket_soldier_s_launcher);
		// }
		return;
	}
	// else if(i == 28) { VR_ARENA_GunRowIs(WID_ADPYRO, 21, 3, 0.5, 0, "flamethrower"); }
	if (i == 28.0f)
	{
		qc::VR_ARENA_GunRowIs (26.0f, 21.0f, 3.0f, 0.5f, 0.0f, qstr::flamethrower);
		// }
		return;
	}
	// else if(i == 29)
	if (i == 29.0f)
	{
		// VR_ARENA_GunRowIs(VR_AG_CODE_ADMELEE + VR_ADMELEE_PHANTOM, 23, 3, 0.2, 0, "monster swords");
		qc::VR_ARENA_GunRowIs (117.0f, 23.0f, 3.0f, 0.200000003f, 0.0f, qstr::monster_swords);
		// ar_gr_hi = VR_AG_CODE_ADMELEE + VR_ADMELEE_JUDGE;
		G->ar_gr_hi = 120.0f;
		// }
		return;
	}
	// else if(i == 30)
	if (i == 30.0f)
	{
		// VR_ARENA_GunRowIs(VR_AG_CODE_ADMELEE + VR_ADMELEE_HAMMER, 24, 3, 0.3, 0, "hammer and mace");
		qc::VR_ARENA_GunRowIs (115.0f, 24.0f, 3.0f, 0.300000012f, 0.0f, qstr::hammer_and_mace);
		// ar_gr_hi = VR_AG_CODE_ADMELEE + VR_ADMELEE_MACE;
		G->ar_gr_hi = 116.0f;
		// }
		return;
	}
	// else if(i == 31) { VR_ARENA_GunRowIs(WID_ADCENTURION, 24, 3, 0.5, 0, "centurion's plasma gun"); }
	if (i == 31.0f)
	{
		qc::VR_ARENA_GunRowIs (25.0f, 24.0f, 3.0f, 0.5f, 0.0f, qstr::centurion_s_plasma_gun);
		// }
		return;
	}
	// else if(i == 32) { VR_ARENA_GunRowIs(WID_ADFUMIGATOR, 25, 3, 0.5, 0, "poison sprayer"); }
	if (i == 32.0f)
	{
		qc::VR_ARENA_GunRowIs (27.0f, 25.0f, 3.0f, 0.5f, 0.0f, qstr::poison_sprayer);
		// }
		return;
	}
	// else             { VR_ARENA_GunRowIs(VR_AG_CODE_PLASMAGUN, 26, 3, 0.5, 0, "Plasma Gun"); }
	qc::VR_ARENA_GunRowIs (G->VR_AG_CODE_PLASMAGUN_, 26.0f, 3.0f, 0.5f, 0.0f, qstr::plasma_gun);
	// }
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
	float i;
	// for(float i = 0; i < AR_GUN_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_PLASMA_GUN_))
			break;
		// VR_ARENA_GunRowSet(i);
		qc::VR_ARENA_GunRowSet (i);
		// if(xCode >= ar_gr_lo && xCode <= ar_gr_hi) { return i; }
		if ((xCode >= G->ar_gr_lo) && (xCode <= G->ar_gr_hi))
		{
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_arena.qc:738
float VR_ARENA_GunOk (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunOk);
	float hi, c;
	bool t0;
	// VR_ARENA_GunRowSet(i);
	qc::VR_ARENA_GunRowSet (i);
	// float hi = ar_gr_hi;
	hi = G->ar_gr_hi;
	// for(float c = ar_gr_lo; c <= hi; c++)
	c = G->ar_gr_lo;
	for (;;)
	{
		frame.loop ();
		if (!(c <= hi))
			break;
		// if(VR_AG_Decode(c)) { return TRUE; }
		t0 = qc::VR_AG_Decode (c) != 0.0f;
		if (t0)
		{
			return G->TRUE_;
		}
		// }
		c = c + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_arena.qc:750
float VR_ARENA_GunDeal (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunDeal);
	float lo, hi, n, c, k, t0;
	// VR_ARENA_GunRowSet(i);
	qc::VR_ARENA_GunRowSet (i);
	// float lo = ar_gr_lo;
	lo = G->ar_gr_lo;
	// float hi = ar_gr_hi;
	hi = G->ar_gr_hi;
	// if(lo == hi) { return lo; }
	if (lo == hi)
	{
		return lo;
	}
	// float n = 0;
	n = 0.0f;
	// for(c = lo; c <= hi; c++) { if(VR_AG_Decode(c)) { n = n + 1; } }
	c = lo;
	for (;;)
	{
		frame.loop ();
		if (!(c <= hi))
			break;
		t0 = qc::VR_AG_Decode (c) != 0.0f;
		if (QI (t0))
		{
			n = n + 1.0f;
		}
		c = c + 1.0f;
	}
	// float k = min(n - 1, floor(VR_ARENA_Rand() * n));
	t0 = n - 1.0f;
	k = qbi::min_ (t0, qbi::floor (qc::VR_ARENA_Rand () * n));
	// for(c = lo; c <= hi; c++)
	c = lo;
	for (;;)
	{
		frame.loop ();
		if (!(c <= hi))
			break;
		// if(!VR_AG_Decode(c)) { continue; }
		t0 = qc::VR_AG_Decode (c);
		if (!QI (t0))
		{
			// if(k <= 0) { return c; }
		}
		else
		{
			if (k <= 0.0f)
			{
				return c;
			}
			// k = k - 1;
			k = k - 1.0f;
			// }
		}
		c = c + 1.0f;
	}
	// return lo;
	return lo;
}

// vr_arena.qc:770
float VR_ARENA_GunEligible (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunEligible);
	float from;
	// float from = VR_ARENA_GunFrom(i);
	from = qc::VR_ARENA_GunFrom (i);
	// if(from <= 0) { return AR_GUN_FIRST; }
	if (from <= 0.0f)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return max(AR_GUN_FIRST, VR_ARENA_WaveAdj(from));
	F (OFS_RETURN) = qc::VR_ARENA_WaveAdj (from);
	return qbi::max_ (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, F (OFS_RETURN));
}

// vr_arena.qc:778
float VR_ARENA_GunPoolFrom (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunPoolFrom);
	float ternary, t0, t1;
	// if(VR_ARENA_GunFrom(i) <= 0) { return AR_GUN_FIRST; }
	t0 = qc::VR_ARENA_GunFrom (i) <= 0.0f;
	if (QI (t0))
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// VR_ARENA_GunRowSet(i);
	qc::VR_ARENA_GunRowSet (i);
	// return VR_ARENA_GunEligible(i) + (ar_gr_peak > 0 ? 2 : 1) * AR_GUN_STEP;
	t1 = qc::VR_ARENA_GunEligible (i);
	if (G->ar_gr_peak > 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	return t1 + (ternary * G->VR_ATT_DAGGER_);
}

// vr_arena.qc:786
float VR_ARENA_GunCarriers (float i, float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunCarriers);
	float d;
	bool t0, t1;
	// if(VR_ARENA_GunFrom(i) <= 0 || xWave < AR_GUN_FIRST || !VR_ARENA_GunOk(i)) { return 0; }
	t0 = qc::VR_ARENA_GunFrom (i) <= 0.0f;
	t1 = xWave < G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if ((t0 || t1) || !qc::VR_ARENA_GunOk (i))
	{
		return 0.0f;
	}
	// float d = xWave - VR_ARENA_GunEligible(i);
	d = xWave - qc::VR_ARENA_GunEligible (i);
	// if(d < 0) { return 0; }
	if (d < 0.0f)
	{
		return 0.0f;
	}
	// if(d < AR_GUN_STEP) { return 1; }
	if (d < G->VR_ATT_DAGGER_)
	{
		return 1.0f;
	}
	// if(d < 2 * AR_GUN_STEP) { VR_ARENA_GunRowSet(i); return ar_gr_peak; }
	if (d < 4.0f)
	{
		qc::VR_ARENA_GunRowSet (i);
		return G->ar_gr_peak;
	}
	// return 0;
	return 0.0f;
}

// vr_arena.qc:797
float VR_ARENA_GunWeight (float i, float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunWeight);
	float from, a, ramp, fade, t0;
	// if(!VR_ARENA_GunOk(i)) { return 0; }
	t0 = qc::VR_ARENA_GunOk (i);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// float from = VR_ARENA_GunPoolFrom(i);
	from = qc::VR_ARENA_GunPoolFrom (i);
	// if(xWave < from) { return 0; }
	if (xWave < from)
	{
		return 0.0f;
	}
	// float a = xWave - from;
	a = xWave - from;
	// float ramp = 1;
	ramp = 1.0f;
	// if(VR_ARENA_GunFrom(i) > 0) { ramp = min(1, AR_GUN_RAMP0 + (1 - AR_GUN_RAMP0) * a / (2 * AR_GUN_STEP)); }
	t0 = qc::VR_ARENA_GunFrom (i) > 0.0f;
	if (QI (t0))
	{
		ramp = qbi::min_ (1.0f, G->VR_MELEE_POMMEL_RUN_ + ((0.649999976f * a) / 4.0f));
	}
	// float fade = max(AR_GUN_FLOOR, 1 - AR_GUN_FADE * max(0, a - AR_GUN_PRIME));
	fade = qbi::max_ (G->VR_CARRY_GRIP_WINDOW_,
	                  1.0f - (G->VR_BASH_GAP_ * qbi::max_ (0.0f, a - G->QVR_HS_RIGHT_HIP_HOLSTER_)));
	// return VR_ARENA_GunShare(i) * ramp * fade;
	t0 = qc::VR_ARENA_GunShare (i) * ramp;
	return t0 * fade;
}

// vr_arena.qc:818
float VR_ARENA_PickGun (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickGun);
	float i, ternary, sum, r, w;
	// if(!ar_gw_planning || ar_gw_wave != xWave)
	if ((!G->ar_gw_planning) || (G->ar_gw_wave != xWave))
	{
		// ar_gw_sum = 0;
		G->ar_gw_sum = 0.0f;
		// for(i = 0; i < AR_GUN_N; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->IID_PLASMA_GUN_))
				break;
			// ar_gw[i] = VR_ARENA_GunWeight(i, xWave);
			F (OFS_RETURN) = qc::VR_ARENA_GunWeight (i, xWave);
			qc::ArraySet_ar_gw (i, F (OFS_RETURN));
			// ar_gw_sum = ar_gw_sum + ar_gw[i];
			qc::ArrayGet_ar_gw (i);
			G->ar_gw_sum = G->ar_gw_sum + F (OFS_RETURN);
			// }
			i = i + 1.0f;
		}
		// ar_gw_wave = ar_gw_planning ? xWave : -1;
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
	// float sum = ar_gw_sum;
	sum = G->ar_gw_sum;
	// float r = VR_ARENA_Rand() * sum;
	r = qc::VR_ARENA_Rand () * sum;
	// for(i = 0; i < AR_GUN_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_PLASMA_GUN_))
			break;
		// float w = ar_gw[i];
		w = (qc::ArrayGet_ar_gw (i), F (OFS_RETURN));
		// if(w > 0 && r < w) { return VR_ARENA_GunDeal(i); }
		if ((w > 0.0f) && (r < w))
		{
			return qc::VR_ARENA_GunDeal (i);
		}
		// r = r - w;
		r = r - w;
		// }
		i = i + 1.0f;
	}
	// return WID_SHOTGUN; // (the sum's own rounding)
	return 4.0f;
}

// vr_arena.qc:845
float VR_ARENA_PickEarlyGun (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PickEarlyGun);
	float r;
	// float r = VR_ARENA_Rand();
	r = qc::VR_ARENA_Rand ();
	// if(xWave <= VR_ARENA_WaveAdj(4) && r < VR_ARENA_EarlyUnarmed()) { return AR_FIST; }
	if (xWave <= qc::VR_ARENA_WaveAdj (4.0f) && r < qc::VR_ARENA_EarlyUnarmed ())
	{
		return G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	// return VR_ARENA_PickGun(xWave);
	return qc::VR_ARENA_PickGun (xWave);
}

// vr_arena.qc:854
float VR_ARENA_IsBossWave (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_IsBossWave);
	float every, t0;
	// if(ar_preset_n > 0) { return VR_ARENA_PresetIsBossWave(xWave); }
	if (G->ar_preset_n > 0.0f)
	{
		return qc::VR_ARENA_PresetIsBossWave (xWave);
	}
	// float every = VR_ARENA_BossEvery(); // (vr_arena_boss_every, a wave longer at Easy)
	every = qc::VR_ARENA_BossEvery ();
	// if(every <= 0) { return FALSE; }
	if (every <= 0.0f)
	{
		return 0.0f;
	}
	// return VR_ARENA_Mod(xWave, every) == 0;
	t0 = qc::VR_ARENA_Mod (xWave, every) == 0.0f;
	return t0;
}

// vr_arena.qc:862
float VR_ARENA_BossKind (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossKind);
	bool t0;
	// if(xWave < VR_ARENA_WaveAdj(AR_W_TIER2)) { return AR_SP_ENFORCER; } // (a boss with a gun of its own before the classic bosses)
	t0 = xWave < qc::VR_ARENA_WaveAdj (G->MOVETYPE_BOUNCE_);
	if (t0)
	{
		return G->TRUE_;
	}
	// if(xWave < VR_ARENA_WaveAdj(AR_W_HKNIGHT)) { return AR_SP_OGRE; }
	t0 = xWave < qc::VR_ARENA_WaveAdj (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	if (t0)
	{
		return G->AID_LAVA_NAILS_;
	}
	// return AR_SP_HKNIGHT;
	return G->AID_PLASMA_;
}

// vr_arena.qc:871
float VR_ARENA_ClassicKind (float xWave, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ClassicKind);
	float k, ternary;
	bool t0;
	// float k = VR_ARENA_Mod(i, 4);
	k = qc::VR_ARENA_Mod (i, 4.0f);
	// if(k == 0) { return AR_SP_ZOMBIE; }
	if (k == 0.0f)
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(k == 1) { return xWave >= VR_ARENA_WaveAdj(AR_W_DOG) ? AR_SP_DOG : AR_SP_ZOMBIE; }
	if (k == 1.0f)
	{
		t0 = xWave >= qc::VR_ARENA_WaveAdj (G->QVR_HS_RIGHT_HIP_HOLSTER_);
		if (t0)
		{
			ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			return ternary;
		}
		ternary = G->VR_ATT_DAGGER_;
		return ternary;
	}
	// if(k == 2)
	if (k == 2.0f)
	{
		// if(xWave >= VR_ARENA_WaveAdj(AR_W_OGRE))   { return AR_SP_OGRE; }
		t0 = xWave >= qc::VR_ARENA_WaveAdj (G->FL_CLIENT_);
		if (t0)
		{
			return G->AID_LAVA_NAILS_;
		}
		// if(xWave >= VR_ARENA_WaveAdj(AR_W_KNIGHT)) { return AR_SP_KNIGHT; }
		t0 = xWave >= qc::VR_ARENA_WaveAdj (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (t0)
		{
			return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		// return AR_SP_ZOMBIE;
		return G->VR_ATT_DAGGER_;
	}
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_HKNIGHT)) { return AR_SP_HKNIGHT; }
	t0 = xWave >= qc::VR_ARENA_WaveAdj (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	if (t0)
	{
		return G->AID_PLASMA_;
	}
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_FIEND))   { return AR_SP_FIEND; }
	t0 = xWave >= qc::VR_ARENA_WaveAdj (G->IID_EMPATHY_SHIELDS_);
	if (t0)
	{
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_KNIGHT))  { return AR_SP_KNIGHT; }
	t0 = xWave >= qc::VR_ARENA_WaveAdj (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (t0)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return AR_SP_ZOMBIE;
	return G->VR_ATT_DAGGER_;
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
	// ar_plan_kind[ar_plan_n] = xKind;
	qc::ArraySet_ar_plan_kind (G->ar_plan_n, xKind);
	// ar_plan_gun[ar_plan_n]   = xGun;
	qc::ArraySet_ar_plan_gun (G->ar_plan_n, xGun);
	// ar_plan_boss[ar_plan_n]  = xBoss;
	qc::ArraySet_ar_plan_boss (G->ar_plan_n, xBoss);
	// ar_plan_tier[ar_plan_n]  = VR_ARENA_WeaponTier(xKind, xGun);
	F (OFS_RETURN) = qc::VR_ARENA_WeaponTier (xKind, xGun);
	qc::ArraySet_ar_plan_tier (G->ar_plan_n, F (OFS_RETURN));
	// ar_plan_armour[ar_plan_n] = 0; // (VR_ARENA_PlanArmour dresses the humanoids once the plan is written)
	qc::ArraySet_ar_plan_armour (G->ar_plan_n, 0.0f);
	// ar_plan_amask[ar_plan_n]  = 0;
	qc::ArraySet_ar_plan_amask (G->ar_plan_n, 0.0f);
	// ar_plan_gun2[ar_plan_n]   = 0;
	qc::ArraySet_ar_plan_gun2 (G->ar_plan_n, 0.0f);
	// ar_plan_infect[ar_plan_n] = 0;
	qc::ArraySet_ar_plan_infect (G->ar_plan_n, 0.0f);
	// ar_plan_at[ar_plan_n]     = 0;
	qc::ArraySet_ar_plan_at (G->ar_plan_n, 0.0f);
	// ar_plan_n = ar_plan_n + 1;
	G->ar_plan_n = G->ar_plan_n + 1.0f;
	// }
}

// vr_arena.qc:925
void VR_ARENA_ArmourSeed (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourSeed);
	// VR_ARENA_SeedWaves(xWave + AR_ARM_SALT);
	qc::VR_ARENA_SeedWaves (xWave + G->VR_DUMMY_HEALTH_);
	// ar_arm_off = VR_ARENA_Rand();
	G->ar_arm_off = qc::VR_ARENA_Rand ();
	// ar_arm_seq = 0;
	G->ar_arm_seq = 0.0f;
	// }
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
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	// float() VR_ARENA_Opt_FoeArmour   { return cvar_hget(cvarh_vr_arena_foe_armor) != 0 && VR_ARENA_Opt_ArmourScale() > 0; }
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_foe_armor) != 0.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ARENA_Opt_ArmourScale () > 0.0f;
	}
	return t0 && t1;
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
	float from, c, t0;
	// if(!VR_ARENA_Opt_FoeArmour()) { return 0; }
	t0 = qc::VR_ARENA_Opt_FoeArmour ();
	if (!QI (t0))
	{
		return 0.0f;
	}
	// float from = VR_ARENA_ArmourFrom();
	from = qc::VR_ARENA_ArmourFrom ();
	// if(xWave < from) { return 0; }
	if (xWave < from)
	{
		return 0.0f;
	}
	// float c = (AR_ARM_BASE + AR_ARM_STEP * (xWave - from)) * VR_ARENA_Skill(0.75, 1.25, 1.5) * VR_ARENA_Opt_ArmourScale();
	t0 = G->VR_MELEE_RELOAD_FROM_ + (G->ad_CINECAM_ANGLEBLEND * (xWave - from));
	t0 = t0 * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	c = t0 * qc::VR_ARENA_Opt_ArmourScale ();
	// return clamp(c, 0, AR_ARM_CAP);
	return qc::clamp (c, 0.0f, G->VR_SKEWER_HILT_);
}

// vr_arena.qc:950
float VR_ARENA_ArmourBest (float xWave)
{
	const FnFrame frame (fnum::VR_ARENA_ArmourBest);
	bool t0;
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_TIER3 + 4)) { return 3; }
	t0 = xWave >= qc::VR_ARENA_WaveAdj (22.0f);
	if (t0)
	{
		return 3.0f;
	}
	// if(xWave >= VR_ARENA_WaveAdj(AR_W_TIER2 + 2)) { return 2; }
	t0 = xWave >= qc::VR_ARENA_WaveAdj (12.0f);
	if (t0)
	{
		return 2.0f;
	}
	// return 1;
	return 1.0f;
}

// vr_arena.qc:959
float VR_ARENA_ArmourPieces (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourPieces);
	float past, t0;
	// float past = max(0, xWave - VR_ARENA_ArmourFrom());
	t0 = xWave - qc::VR_ARENA_ArmourFrom ();
	past = qbi::max_ (0.0f, t0);
	// return clamp(2 + floor(past * VR_ARENA_Skill(0.75, 1.25, 1.5) / AR_ARM_PIECE_W), 2, 10);
	t0 = past * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f);
	return qc::clamp (2.0f + qbi::floor (t0 / G->QVR_HS_LEFT_SHOULDER_HOLSTER_), 2.0f, 10.0f);
}

// vr_arena.qc:967
void VR_ARENA_ArmourRoll (float xWave, float xBoss, float xBossWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourRoll);
	float c, best, n, i, r, rt, need, t0, t1;
	// float c = VR_ARENA_ArmourChance(xWave);
	c = qc::VR_ARENA_ArmourChance (xWave);
	// float best = VR_ARENA_ArmourBest(xWave);
	best = qc::VR_ARENA_ArmourBest (xWave);
	// float n = VR_ARENA_ArmourPieces(xWave);
	n = qc::VR_ARENA_ArmourPieces (xWave);
	// ar_arm_type = 0;
	G->ar_arm_type = 0.0f;
	// ar_arm_mask = 0;
	G->ar_arm_mask = 0.0f;
	// if(c <= 0) { return; }
	if (c <= 0.0f)
	{
		return;
	}
	// if(xBoss)
	if (xBoss != 0.0f)
	{
		// ar_arm_type = min(3, best + 1);
		G->ar_arm_type = qbi::min_ (3.0f, best + 1.0f);
		// n = min(10, n + AR_ARM_BOSS_PCS);
		n = qbi::min_ (10.0f, n + G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else
		// if(xBossWave) { c = clamp(c + AR_ARM_GUARD * VR_ARENA_Opt_ArmourScale(), 0, AR_ARM_CAP); }
	}
	else
	{
		if (xBossWave != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_ARENA_Opt_ArmourScale ();
			c = qc::clamp (c + (G->VR_PARRY_ROCK_ * F (OFS_RETURN)), 0.0f, G->VR_SKEWER_HILT_);
		}
		// ar_arm_seq = ar_arm_seq + 1;
		G->ar_arm_seq = G->ar_arm_seq + 1.0f;
		// float r = ar_arm_off + ar_arm_seq * 0.7548776662;
		r = G->ar_arm_off + (G->ar_arm_seq * 0.754877687f);
		// float rt = ar_arm_off + ar_arm_seq * 0.5698402910;
		rt = G->ar_arm_off + (G->ar_arm_seq * 0.569840312f);
		// if(r - floor(r) >= c) { return; }
		t0 = r - qbi::floor (r);
		if (t0 >= c)
		{
			return;
		}
		// ar_arm_type = 1 + min(best - 1, floor((rt - floor(rt)) * best));
		t0 = best - 1.0f;
		t1 = rt - qbi::floor (rt);
		G->ar_arm_type = 1.0f + qbi::min_ (t0, qbi::floor (t1 * best));
		// ar_arm_mask = 3;
	}
	G->ar_arm_mask = 3.0f;
	// float need = n - 2;
	need = n - 2.0f;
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
			// ar_arm_mask = ar_arm_mask | VR_AgArmor_Bit(i);
			F (OFS_RETURN) = qc::VR_AgArmor_Bit (i);
			G->ar_arm_mask = (float)((int)G->ar_arm_mask | (int)F (OFS_RETURN));
			// need = need - 1;
			need = need - 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// }
}

// vr_arena.qc:1008
void VR_ARENA_PlanArmour (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlanArmour);
	float s1, s2, s3, bw, i, t0;
	// float s1 = ar_s1;
	s1 = G->ar_s1;
	// float s2 = ar_s2;
	s2 = G->ar_s2;
	// float s3 = ar_s3;
	s3 = G->ar_s3;
	// float bw = VR_ARENA_IsBossWave(xWave);
	bw = qc::VR_ARENA_IsBossWave (xWave);
	// if(VR_ARENA_ArmourChance(xWave) <= 0) { return; }
	t0 = qc::VR_ARENA_ArmourChance (xWave) <= 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_ARENA_ArmourSeed(xWave);
	qc::VR_ARENA_ArmourSeed (xWave);
	// for(i = 0; i < ar_plan_n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		// if(!VR_ARENA_ArmsHumanoid(ar_plan_kind[i])) { continue; }
		t0 = qc::VR_ARENA_ClassicArms ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
		if (!QI (t0))
		{
			// VR_ARENA_ArmourRoll(xWave, ar_plan_boss[i] > 0, bw);
		}
		else
		{
			t0 = (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f;
			qc::VR_ARENA_ArmourRoll (xWave, t0, bw);
			// ar_plan_armour[i] = ar_arm_type;
			qc::ArraySet_ar_plan_armour (i, G->ar_arm_type);
			// ar_plan_amask[i]  = ar_arm_mask;
			qc::ArraySet_ar_plan_amask (i, G->ar_arm_mask);
			// }
		}
		i = i + 1.0f;
	}
	// ar_s1 = s1;
	G->ar_s1 = s1;
	// ar_s2 = s2;
	G->ar_s2 = s2;
	// ar_s3 = s3;
	G->ar_s3 = s3;
	// }
}

// vr_arena.qc:1031
float VR_ARENA_ArmourWorth (float xScore, float xType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmourWorth);
	// return VR_ARENA_SkillWhole(xScore * (1 + AR_ARM_PAY * clamp(xType, 0, 3)));
	F (OFS_RETURN) = qc::clamp (xType, 0.0f, 3.0f);
	return qc::VR_ARENA_SkillWhole (xScore * (1.0f + (G->VR_COUNTER_PULSE_EVERY_ * F (OFS_RETURN))));
}

// vr_arena.qc:1041
void VR_ARENA_PlanFoes (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlanFoes);
	float boss, n, i, bk, nb, ternary, ternary_77506, nenf, nclass, t0;
	// float boss = VR_ARENA_IsBossWave(xWave);
	boss = qc::VR_ARENA_IsBossWave (xWave);
	// float nb = 1; // (a boss wave's marked big ones: one, two at Nightmare)
	nb = 1.0f;
	// ar_plan_n = 0;
	G->ar_plan_n = 0.0f;
	// VR_ARENA_SeedWaves(xWave);
	qc::VR_ARENA_SeedWaves (xWave);
	// if(boss)
	if (boss != 0.0f)
	{
		// bk = VR_ARENA_BossKind(xWave);
		bk = qc::VR_ARENA_BossKind (xWave);
		// nb = VR_ARENA_BossTwice() ? 2 : 1;
		t0 = qc::VR_ARENA_BossTwice () != 0.0f;
		if (QI (t0))
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		nb = ternary;
		// for(i = 0; i < nb; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < nb))
				break;
			// VR_ARENA_PlanAdd(bk, bk == AR_SP_ENFORCER ? VR_ARENA_PickBossGun(xWave) : 0, 1 + i);
			if (bk == G->TRUE_)
			{
				t0 = qc::VR_ARENA_PickBossGun (xWave);
				ternary_77506 = t0;
			}
			else
			{
				ternary_77506 = 0.0f;
			}
			qc::VR_ARENA_PlanAdd (bk, ternary_77506, 1.0f + i);
			// }
			i = i + 1.0f;
		}
	}
	// if(xWave == 1)
	if (xWave == 1.0f)
	{
		// n = VR_ARENA_WaveCount(1 + (VR_ARENA_Rand() < 0.5)); // (one or two grunts, all of them unarmed)
		t0 = qc::VR_ARENA_Rand () < 0.5f;
		n = qc::VR_ARENA_WaveCount (1.0f + t0);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, AR_FIST, 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, G->MGH_HORDE_SQUAD_CAT_ERROR_, 0.0f);
			i = i + 1.0f;
		}
		// return;
		return;
	}
	// if(xWave == 2)
	if (xWave == 2.0f)
	{
		// n = VR_ARENA_WaveCount(2);
		n = qc::VR_ARENA_WaveCount (2.0f);
		// if(n < 2)
		if (n < 2.0f)
		{
			// VR_ARENA_PlanAdd(AR_SP_GRUNT, WID_NAILPISTOL, 0);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, 29.0f, 0.0f);
			// return;
			return;
		}
		// VR_ARENA_PlanAdd(AR_SP_GRUNT, AR_FIST, 0);
		qc::VR_ARENA_PlanAdd (G->cVR_OffHand, G->MGH_HORDE_SQUAD_CAT_ERROR_, 0.0f);
		// for(i = 1; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, WID_NAILPISTOL, 0); }
		i = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, 29.0f, 0.0f);
			i = i + 1.0f;
		}
		// return;
		return;
	}
	// if(xWave == 3)
	if (xWave == 3.0f)
	{
		// n = VR_ARENA_WaveCount(3 + (VR_ARENA_Rand() < 0.5));
		t0 = qc::VR_ARENA_Rand () < 0.5f;
		n = qc::VR_ARENA_WaveCount (3.0f + t0);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickEarlyGun(3), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickEarlyGun (3.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_ZOMBIE, 0, 0);
		qc::VR_ARENA_PlanAdd (G->VR_ATT_DAGGER_, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(xWave == 4)
	if (xWave == 4.0f)
	{
		// n = VR_ARENA_WaveCount(4);
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickEarlyGun(4), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickEarlyGun (4.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_KNIGHT, 0, 0);
		qc::VR_ARENA_PlanAdd (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(xWave == 5) // (its boss, an enforcer with a gun, was planned above)
	if (xWave == 5.0f)
	{
		// n = VR_ARENA_WaveCount(3 + (VR_ARENA_Rand() < 0.5));
		t0 = qc::VR_ARENA_Rand () < 0.5f;
		n = qc::VR_ARENA_WaveCount (3.0f + t0);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(5), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (5.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// return;
		return;
	}
	// if(xWave == 6)
	if (xWave == 6.0f)
	{
		// n = VR_ARENA_WaveCount(3);
		n = qc::VR_ARENA_WaveCount (3.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(6), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (6.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_ENFORCER, VR_ARENA_PickGun(6), 0);
		F (OFS_RETURN) = qc::VR_ARENA_PickGun (6.0f);
		qc::VR_ARENA_PlanAdd (G->TRUE_, F (OFS_RETURN), 0.0f);
		// VR_ARENA_PlanAdd(AR_SP_DOG, 0, 0);
		qc::VR_ARENA_PlanAdd (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(xWave == 7)
	if (xWave == 7.0f)
	{
		// n = VR_ARENA_WaveCount(3 + (VR_ARENA_Rand() < 0.4));
		t0 = qc::VR_ARENA_Rand () < 0.400000006f;
		n = qc::VR_ARENA_WaveCount (3.0f + t0);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(7), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (7.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_ENFORCER, VR_ARENA_PickGun(7), 0);
		F (OFS_RETURN) = qc::VR_ARENA_PickGun (7.0f);
		qc::VR_ARENA_PlanAdd (G->TRUE_, F (OFS_RETURN), 0.0f);
		// VR_ARENA_PlanAdd(AR_SP_DOG, 0, 0);
		qc::VR_ARENA_PlanAdd (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(xWave == 8)
	if (xWave == 8.0f)
	{
		// n = VR_ARENA_WaveCount(3);
		n = qc::VR_ARENA_WaveCount (3.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(8), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (8.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_ENFORCER, VR_ARENA_PickGun(8), 0);
		F (OFS_RETURN) = qc::VR_ARENA_PickGun (8.0f);
		qc::VR_ARENA_PlanAdd (G->TRUE_, F (OFS_RETURN), 0.0f);
		// VR_ARENA_PlanAdd(AR_SP_KNIGHT, 0, 0);
		qc::VR_ARENA_PlanAdd (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 0.0f);
		// VR_ARENA_PlanAdd(AR_SP_OGRE, 0, 0);
		qc::VR_ARENA_PlanAdd (G->AID_LAVA_NAILS_, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(xWave == 9)
	if (xWave == 9.0f)
	{
		// n = VR_ARENA_WaveCount(4);
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(9), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (9.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_ZOMBIE, 0, 0);
		qc::VR_ARENA_PlanAdd (G->VR_ATT_DAGGER_, 0.0f, 0.0f);
		// VR_ARENA_PlanAdd(AR_SP_OGRE, 0, 0);
		qc::VR_ARENA_PlanAdd (G->AID_LAVA_NAILS_, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(xWave == 10) // (its boss, an ogre, was planned above)
	if (xWave == 10.0f)
	{
		// n = VR_ARENA_WaveCount(2);
		n = qc::VR_ARENA_WaveCount (2.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_ENFORCER, VR_ARENA_PickGun(10), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (10.0f);
			qc::VR_ARENA_PlanAdd (G->TRUE_, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// n = VR_ARENA_WaveCount(2);
		n = qc::VR_ARENA_WaveCount (2.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(10), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (10.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_DOG, 0, 0);
		qc::VR_ARENA_PlanAdd (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(xWave == 11)
	if (xWave == 11.0f)
	{
		// n = VR_ARENA_WaveCount(4);
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(11), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (11.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_ENFORCER, VR_ARENA_PickGun(11), 0);
		F (OFS_RETURN) = qc::VR_ARENA_PickGun (11.0f);
		qc::VR_ARENA_PlanAdd (G->TRUE_, F (OFS_RETURN), 0.0f);
		// n = VR_ARENA_WaveCount(2);
		n = qc::VR_ARENA_WaveCount (2.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_OGRE, 0, 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			qc::VR_ARENA_PlanAdd (G->AID_LAVA_NAILS_, 0.0f, 0.0f);
			i = i + 1.0f;
		}
		// return;
		return;
	}
	// if(xWave == 12)
	if (xWave == 12.0f)
	{
		// n = VR_ARENA_WaveCount(4);
		n = qc::VR_ARENA_WaveCount (4.0f);
		// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(12), 0); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < n))
				break;
			F (OFS_RETURN) = qc::VR_ARENA_PickGun (12.0f);
			qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
			i = i + 1.0f;
		}
		// VR_ARENA_PlanAdd(AR_SP_ENFORCER, VR_ARENA_PickGun(12), 0);
		F (OFS_RETURN) = qc::VR_ARENA_PickGun (12.0f);
		qc::VR_ARENA_PlanAdd (G->TRUE_, F (OFS_RETURN), 0.0f);
		// VR_ARENA_PlanAdd(AR_SP_FIEND, 0, 0);
		qc::VR_ARENA_PlanAdd (G->QVR_HS_RIGHT_HIP_HOLSTER_, 0.0f, 0.0f);
		// VR_ARENA_PlanAdd(AR_SP_KNIGHT, 0, 0);
		qc::VR_ARENA_PlanAdd (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, 0.0f);
		// return;
		return;
	}
	// n = VR_ARENA_WaveCount(clamp(4 + floor((xWave - 13) / 4), 1, 7));
	n = qc::VR_ARENA_WaveCount (qc::clamp (4.0f + qbi::floor ((xWave - 13.0f) / 4.0f), 1.0f, 7.0f));
	// if(boss) { n = max(1, n - nb); } // (its boss or bosses take a place)
	if (boss != 0.0f)
	{
		n = qbi::max_ (1.0f, n - nb);
	}
	// for(i = 0; i < n; i++) { VR_ARENA_PlanAdd(AR_SP_GRUNT, VR_ARENA_PickGun(xWave), 0); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		F (OFS_RETURN) = qc::VR_ARENA_PickGun (xWave);
		qc::VR_ARENA_PlanAdd (G->cVR_OffHand, F (OFS_RETURN), 0.0f);
		i = i + 1.0f;
	}
	// float nenf = VR_ARENA_WaveCount(clamp(1 + floor((xWave - 13) / 8), 1, 3));
	nenf = qc::VR_ARENA_WaveCount (qc::clamp (1.0f + qbi::floor ((xWave - 13.0f) / 8.0f), 1.0f, 3.0f));
	// for(i = 0; i < nenf; i++) { VR_ARENA_PlanAdd(AR_SP_ENFORCER, VR_ARENA_PickGun(xWave), 0); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < nenf))
			break;
		F (OFS_RETURN) = qc::VR_ARENA_PickGun (xWave);
		qc::VR_ARENA_PlanAdd (G->TRUE_, F (OFS_RETURN), 0.0f);
		i = i + 1.0f;
	}
	// float nclass = VR_ARENA_WaveCount(clamp(1 + floor((xWave - 13) / 8), 1, 3));
	nclass = qc::VR_ARENA_WaveCount (qc::clamp (1.0f + qbi::floor ((xWave - 13.0f) / 8.0f), 1.0f, 3.0f));
	// for(i = 0; i < nclass; i++) { VR_ARENA_PlanAdd(VR_ARENA_ClassicKind(xWave, i), 0, 0); }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < nclass))
			break;
		qc::VR_ARENA_PlanAdd (qc::VR_ARENA_ClassicKind (xWave, i), 0.0f, 0.0f);
		i = i + 1.0f;
	}
	// }
}

// vr_arena.qc:1187
void VR_ARENA_PlanTrickle (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlanTrickle);
	float i, j, free, c, pick, wid, t0;
	bool t1;
	// float free = 0;
	free = 0.0f;
	// for(j = 0; j < ar_plan_n; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < G->ar_plan_n))
			break;
		// ar_plan_dealt[j] = 0;
		qc::ArraySet_ar_plan_dealt (j, 0.0f);
		// if(VR_ARENA_ArmsHumanoid(ar_plan_kind[j]) && !ar_plan_boss[j]) { free = free + 1; }
		t0 = qc::VR_ARENA_ClassicArms ((qc::ArrayGet_ar_plan_kind (j), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !(qc::ArrayGet_ar_plan_boss (j), F (OFS_RETURN));
		}
		if (t0 && t1)
		{
			free = free + 1.0f;
		}
		// }
		j = j + 1.0f;
	}
	// ar_trickle_n = 0;
	G->ar_trickle_n = 0.0f;
	// for(i = AR_GUN_N - 1; i >= 0 && free > 0; i--)
	i = 33.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i >= 0.0f) && (free > 0.0f)))
			break;
		// float c = VR_ARENA_GunCarriers(i, xWave);
		c = qc::VR_ARENA_GunCarriers (i, xWave);
		// while(c > 0 && free > 0)
		for (;;)
		{
			frame.loop ();
			if (!((c > 0.0f) && (free > 0.0f)))
				break;
			// float pick = min(free - 1, floor(VR_ARENA_Rand() * free)); // (the pick'th humanoid still free)
			t0 = free - 1.0f;
			F (OFS_RETURN) = qbi::floor (qc::VR_ARENA_Rand () * free);
			pick = qbi::min_ (t0, F (OFS_RETURN));
			// for(j = 0; j < ar_plan_n; j++)
			j = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(j < G->ar_plan_n))
					break;
				// if(!VR_ARENA_ArmsHumanoid(ar_plan_kind[j]) || ar_plan_boss[j] || ar_plan_dealt[j]) { continue; }
				t0 = !qc::VR_ARENA_ClassicArms ((qc::ArrayGet_ar_plan_kind (j), F (OFS_RETURN)));
				if (!QI (t0))
				{
					qc::ArrayGet_ar_plan_boss (j);
				}
				t0 = t0 || F (OFS_RETURN);
				if (!QI (t0))
				{
					qc::ArrayGet_ar_plan_dealt (j);
				}
				if (t0 || F (OFS_RETURN))
				{
					// if(pick <= 0) { break; }
				}
				else
				{
					if (pick <= 0.0f)
					{
						break;
					}
					// pick = pick - 1;
					pick = pick - 1.0f;
					// }
				}
				j = j + 1.0f;
			}
			// float wid = VR_ARENA_GunDeal(i); // (a run's row: one of its codes)
			wid = qc::VR_ARENA_GunDeal (i);
			// ar_plan_gun[j] = wid;
			qc::ArraySet_ar_plan_gun (j, wid);
			// ar_plan_tier[j] = VR_ARENA_WeaponTier(ar_plan_kind[j], wid);
			F (OFS_RETURN) = qc::VR_ARENA_WeaponTier ((qc::ArrayGet_ar_plan_kind (j), F (OFS_RETURN)), wid);
			qc::ArraySet_ar_plan_tier (j, F (OFS_RETURN));
			// ar_plan_dealt[j] = 1;
			qc::ArraySet_ar_plan_dealt (j, 1.0f);
			// free = free - 1;
			free = free - 1.0f;
			// c = c - 1;
			c = c - 1.0f;
			// ar_trickle_n = ar_trickle_n + 1;
			G->ar_trickle_n = G->ar_trickle_n + 1.0f;
		}
		// }
		// }
		i = i + -1.0f;
	}
	// }
}

// vr_arena.qc:1224
void VR_ARENA_Plan (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Plan);
	bool t0;
	// if(ar_preset_n > 0)
	if (G->ar_preset_n > 0.0f)
	{
		// VR_ARENA_PresetPlan(xWave);
		qc::VR_ARENA_PresetPlan (xWave);
		qc::VR_ARENA_PlanOgres (xWave);
		// return;
		return;
	}
	// if(VR_ARENA_DirOn())
	t0 = qc::VR_ARENA_DirOn () != 0.0f;
	if (t0)
	{
		// VR_ARENA_DirPlan(xWave); // (the budget director's: vr_arena_director.qc)
		qc::VR_ARENA_DirPlan (xWave);
		qc::VR_ARENA_PlanOgres (xWave);
		// return;
		return;
	}
	// ar_gw_wave = -1; // (the pool's weights worked out afresh for this plan: VR_ARENA_PickGun)
	G->ar_gw_wave = -1.0f;
	// ar_gw_planning = TRUE;
	G->ar_gw_planning = G->TRUE_;
	// VR_ARENA_PlanFoes(xWave);
	qc::VR_ARENA_PlanFoes (xWave);
	// VR_ARENA_PlanTrickle(xWave);
	qc::VR_ARENA_PlanTrickle (xWave);
	// VR_ARENA_PlanArmour(xWave);
	qc::VR_ARENA_PlanArmour (xWave);
	qc::VR_ARENA_PlanOgres (xWave);
	// ar_gw_planning = FALSE;
	G->ar_gw_planning = G->cVR_OffHand;
	// }
}

// vr_arena.qc:1286
float VR_ARENA_ArmedRow (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmedRow);
	// if(xKind == AR_SP_GRUNT) { return 0; }
	if (xKind == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if(xKind == AR_SP_ENFORCER) { return 1; }
	if (xKind == G->TRUE_)
	{
		return 1.0f;
	}
	// if(xKind == AR_SP_AKNIGHT) { return 2; }
	if (xKind == G->IID_WETSUIT_)
	{
		return 2.0f;
	}
	// if(xKind == AR_SP_ADKNIGHT) { return 3; }
	if (xKind == G->IID_EMPATHY_SHIELDS_)
	{
		return 3.0f;
	}
	if (xKind == VR_ARENA_KIND_OGRE)
	{
		return armed::ogre;
	}
	// return -1;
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
	F (OFS_RETURN) = qbi::min_ (14.0f, xKind);
	return Str ((qc::ArrayGet_VR_WAVE_KINDS (qbi::max_ (0.0f, F (OFS_RETURN)) * 4.0f), I (OFS_RETURN)));
}

// vr_arena.qc:1300
float VR_ARENA_PresetWave (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetWave);
	float w;
	// float w = max(xWave, 1) - 1;
	w = qbi::max_ (xWave, 1.0f) - 1.0f;
	// if(w < ar_preset_n) { return w; }
	if (w < G->ar_preset_n)
	{
		return w;
	}
	// if(ar_preset_after == AR_AFTER_LOOP) { return VR_ARENA_Mod(w, ar_preset_n); }
	if (G->ar_preset_after == G->VR_ATT_DAGGER_)
	{
		return qc::VR_ARENA_Mod (w, G->ar_preset_n);
	}
	// return ar_preset_n - 1;
	return G->ar_preset_n - 1.0f;
}

// vr_arena.qc:1309
float VR_ARENA_WeaponCode (Str xName, float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WeaponCode);
	float code, t0;
	bool t1;
	// for(code = 1; code < 128; code++)
	code = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(code < 128.0f))
			break;
		// if(VR_AM_UiWeapon(xRow, code) && VR_AM_UiWeaponName(code) == xName) { return code; }
		t0 = qc::VR_AM_UiWeapon (xRow, code);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = QCPP_SEQ (qc::VR_AM_UiWeaponName (code), xName);
		}
		if (t0 && t1)
		{
			return code;
		}
		// }
		code = code + 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_arena.qc:1320
float VR_ARENA_PresetEntry (float w, float e, float xReport)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetEntry);
	float row, t0, t1;
	int why, kindName, gunName, infectName;
	// string why = arenawavesfield(w, e, AR_F_BAD);
	why = bi::arenawavesfield (w, e, G->QVR_HS_RIGHT_UPPER_HOLSTER_).id ();
	// string kindName = arenawavesfield(w, e, AR_F_KIND);
	kindName = bi::arenawavesfield (w, e, G->cVR_OffHand).id ();
	// ar_pe_kind = VR_WaveKind_ByName(kindName);
	G->ar_pe_kind = qc::VR_WaveKind_ByName (Str (kindName));
	// if(why == "" && ar_pe_kind < 0) { why = sprintf("unknown kind \"%s\"", kindName); }
	if (QCPP_SEQ (why, qstr::empty) && (G->ar_pe_kind < 0.0f))
	{
		why = bi::sprintf (qstr::unknown_kind_s, kindName).id ();
	}
	// ar_pe_gun = AR_FIST;
	G->ar_pe_gun = G->MGH_HORDE_SQUAD_CAT_ERROR_;
	// ar_pe_gun2 = 0;
	G->ar_pe_gun2 = 0.0f;
	// ar_pe_armour = 0;
	G->ar_pe_armour = 0.0f;
	// ar_pe_pieces = 0;
	G->ar_pe_pieces = 0.0f;
	// if(why == "")
	if (QCPP_SEQ (why, qstr::empty))
	{
		// float row = VR_ARENA_ArmedRow(ar_pe_kind);
		row = qc::VR_ARENA_ArmedRow (G->ar_pe_kind);
		// if(row >= 0)
		if (row >= 0.0f)
		{
			// string gunName = arenawavesfield(w, e, AR_F_MAIN);
			gunName = bi::arenawavesfield (w, e, G->TRUE_).id ();
			// if(gunName == "random") { ar_pe_gun = 0; }
			if (QCPP_SEQ (gunName, qstr::random))
			{
				G->ar_pe_gun = 0.0f;
				// else if(gunName != "none")
			}
			else if (QI (QCPP_SNE (gunName, qstr::none)))
			{
				// ar_pe_gun = VR_ARENA_WeaponCode(gunName, row);
				G->ar_pe_gun = qc::VR_ARENA_WeaponCode (Str (gunName), row);
				// if(!ar_pe_gun) { why = sprintf("unknown weapon \"%s\" for %s", gunName, kindName); }
				if (!QI (G->ar_pe_gun))
				{
					why = bi::sprintf (qstr::unknown_weapon_s_for_s, gunName, kindName).id ();
				}
				// gunName = arenawavesfield(w, e, AR_F_OFF);
			}
			gunName = bi::arenawavesfield (w, e, G->VR_ATT_DAGGER_).id ();
			// if(why == "" && gunName != "none")
			t1 = QCPP_SNE (gunName, qstr::none);
			if (QCPP_SEQ (why, qstr::empty) && t1)
			{
				// ar_pe_gun2 = VR_ARENA_WeaponCode(gunName, row);
				G->ar_pe_gun2 = qc::VR_ARENA_WeaponCode (Str (gunName), row);
				// if(!ar_pe_gun2) { why = sprintf("unknown off hand weapon \"%s\" for %s", gunName, kindName); }
				if (!QI (G->ar_pe_gun2))
				{
					why = bi::sprintf (qstr::unknown_off_hand_weapon_s_for, gunName, kindName).id ();
					// else if(ar_pe_gun <= 0 || !VR_AM_UiPairs(VR_AM_UiWeapon(row, ar_pe_gun), VR_AM_UiWeapon(row, ar_pe_gun2)))
				}
				else
				{
					t0 = G->ar_pe_gun <= 0.0f;
					if (!QI (t0))
					{
						t1 = qc::VR_AM_UiWeapon (row, G->ar_pe_gun);
						F (OFS_RETURN) = qc::VR_AM_UiWeapon (row, G->ar_pe_gun2);
						t1 = !qc::VR_AM_UiPairs (t1, F (OFS_RETURN));
					}
					if ((t0 || t1) && !(row == armed::ogre && qc::VR_ARENA_OgrePairs (G->ar_pe_gun, G->ar_pe_gun2)))
					{
						// why = sprintf("\"%s\" doesn't pair with the main hand's weapon", gunName);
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
			G->ar_pe_armour = bi::stof (bi::arenawavesfield (w, e, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
			// ar_pe_pieces = stof(arenawavesfield(w, e, AR_F_PIECES));
			G->ar_pe_pieces = bi::stof (bi::arenawavesfield (w, e, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		}
		// string infectName = arenawavesfield(w, e, AR_F_INFECTED);
	}
	infectName = bi::arenawavesfield (w, e, G->AID_PLASMA_).id ();
	// ar_pe_infect = VR_Infect_ByName(infectName);
	G->ar_pe_infect = qc::VR_Infect_ByName (Str (infectName));
	// if(why == "" && ar_pe_infect < 0) { why = sprintf("unknown infection \"%s\"", infectName); }
	if (QCPP_SEQ (why, qstr::empty) && (G->ar_pe_infect < 0.0f))
	{
		why = bi::sprintf (qstr::unknown_infection_s, infectName).id ();
	}
	// ar_pe_count = max(0, stof(arenawavesfield(w, e, AR_F_COUNT)));
	G->ar_pe_count = qbi::max_ (0.0f, bi::stof (bi::arenawavesfield (w, e, G->AID_LAVA_NAILS_)));
	// ar_pe_boss = stof(arenawavesfield(w, e, AR_F_BOSS)) != 0;
	G->ar_pe_boss = bi::stof (bi::arenawavesfield (w, e, G->FL_CLIENT_)) != 0.0f;
	// if(why != "")
	if (QI (QCPP_SNE (why, qstr::empty)))
	{
		// if(xReport) { arenawavesreport(sprintf("arena preset: wave %g entry %g: %s: skipped\n", w + 1, e + 1, why)); }
		if (xReport != 0.0f)
		{
			bi::arenawavesreport (bi::sprintf (qstr::arena_preset_wave_g_entry_g, w + 1.0f, e + 1.0f, why));
		}
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_arena.qc:1369
float VR_ARENA_PresetIsBossWave (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetIsBossWave);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float w, n, e;
	bool t0;
	// float w = VR_ARENA_PresetWave(xWave);
	w = qc::VR_ARENA_PresetWave (xWave);
	// float n = stof(arenawavesfield(w, -1, 0));
	n = bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f));
	// for(e = 0; e < n; e++)
	e = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(e < n))
			break;
		// if(stof(arenawavesfield(w, e, AR_F_BOSS)) != 0 && stof(arenawavesfield(w, e, AR_F_COUNT)) > 0 && arenawavesfield(w, e, AR_F_BAD) == "") { return TRUE; }
		t0 = bi::stof (bi::arenawavesfield (w, e, G->FL_CLIENT_)) != 0.0f;
		if (t0)
		{
			t1 = bi::stof (bi::arenawavesfield (w, e, G->AID_LAVA_NAILS_)) > 0.0f;
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = QCPP_SEQ (bi::arenawavesfield (w, e, G->QVR_HS_RIGHT_UPPER_HOLSTER_).id (), qstr::empty);
		}
		if (t0 && t1)
		{
			return G->TRUE_;
		}
		// }
		e = e + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_arena.qc:1382
Str VR_ARENA_PresetBossName (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetBossName);
	float w, n, e;
	bool t0;
	// float w = VR_ARENA_PresetWave(xWave);
	w = qc::VR_ARENA_PresetWave (xWave);
	// float n = stof(arenawavesfield(w, -1, 0));
	n = bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f));
	// for(e = 0; e < n; e++)
	e = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(e < n))
			break;
		// if(stof(arenawavesfield(w, e, AR_F_BOSS)) != 0) { return arenawavesfield(w, e, AR_F_KIND); }
		t0 = bi::stof (bi::arenawavesfield (w, e, G->FL_CLIENT_)) != 0.0f;
		if (t0)
		{
			return bi::arenawavesfield (w, e, G->cVR_OffHand);
		}
		// }
		e = e + 1.0f;
	}
	// return "";
	return qstr::empty;
}

// vr_arena.qc:1396
void VR_ARENA_PresetCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetCheck);
	float w, e, n, foes, row, t0;
	// ar_preset_after = stof(arenawavesfield(-1, -1, 0));
	G->ar_preset_after = bi::stof (bi::arenawavesfield (-1.0f, -1.0f, 0.0f));
	// vr_ar_preset_skipped = 0;
	G->vr_ar_preset_skipped = 0.0f;
	// vr_ar_preset_foes = 0;
	G->vr_ar_preset_foes = 0.0f;
	// for(w = 0; w < ar_preset_n; w++)
	w = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(w < G->ar_preset_n))
			break;
		// float n = stof(arenawavesfield(w, -1, 0));
		n = bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f));
		// float foes = 0;
		foes = 0.0f;
		// for(e = 0; e < n; e++)
		e = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(e < n))
				break;
			// if(!VR_ARENA_PresetEntry(w, e, TRUE))
			t0 = qc::VR_ARENA_PresetEntry (w, e, G->TRUE_);
			if (!QI (t0))
			{
				// vr_ar_preset_skipped = vr_ar_preset_skipped + 1;
				G->vr_ar_preset_skipped = G->vr_ar_preset_skipped + 1.0f;
				// continue;
				// foes = foes + ar_pe_count;
			}
			else
			{
				foes = foes + G->ar_pe_count;
				// VR_Infect_Precache(ar_pe_infect);
				qc::VR_Infect_Precache (G->ar_pe_infect);
				// float row = VR_ARENA_ArmedRow(ar_pe_kind);
				row = qc::VR_ARENA_ArmedRow (G->ar_pe_kind);
				// if(row >= 0)
				if (row >= 0.0f)
				{
					// VR_AM_Row(row);
					qc::VR_AM_Row (row);
					// precache_model(vr_am_model);
					bi::precache_model (G->vr_am_model);
					// (adhead: an armed AD knight's own head)
					if (QCPP_SNE (qc::VR_AM_RowHead (G->vr_am_kind), qstr::empty))
					{
						bi::precache_model (qc::VR_AM_RowHead (G->vr_am_kind));
					}
				}
				// }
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
		// if(foes <= 0) { arenawavesreport(sprintf("arena preset: wave %g has no foes to bring: it clears at once\n", w + 1)); }
		if (foes <= 0.0f)
		{
			bi::arenawavesreport (bi::sprintf (qstr::arena_preset_wave_g_has_no, w + 1.0f));
		}
		// vr_ar_preset_foes = vr_ar_preset_foes + foes;
		G->vr_ar_preset_foes = G->vr_ar_preset_foes + foes;
		// }
		w = w + 1.0f;
	}
	// arenawavesreport(sprintf("arena preset: %g waves, %g foes, %g entries skipped\n", ar_preset_n, vr_ar_preset_foes, vr_ar_preset_skipped));
	bi::arenawavesreport (
	    bi::sprintf (qstr::arena_preset_g_waves_g_foes, G->ar_preset_n, G->vr_ar_preset_foes, G->vr_ar_preset_skipped));
	// }
}

// vr_arena.qc:1435
void VR_ARENA_PresetPlan (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PresetPlan);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t2 = F (77512); // (read before written on a path: the VM's slot)
	float w, n, e, pick, best, c, i, ternary, mask, b, t0;
	// VR_ARENA_SeedWaves(xWave); // (a preset's random armour: this wave's rolls)
	qc::VR_ARENA_SeedWaves (xWave);
	// ar_plan_n = 0;
	G->ar_plan_n = 0.0f;
	// ar_trickle_n = 0;
	G->ar_trickle_n = 0.0f;
	// float w = VR_ARENA_PresetWave(xWave);
	w = qc::VR_ARENA_PresetWave (xWave);
	// float n = min(stof(arenawavesfield(w, -1, 0)), AR_ENTRY_MAX);
	n = qbi::min_ (bi::stof (bi::arenawavesfield (w, -1.0f, 0.0f)), 64.0f);
	// for(e = 0; e < n; e++)
	e = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(e < n))
			break;
		// ar_pe_delays[e] = max(0, stof(arenawavesfield(w, e, AR_F_DELAY)));
		bi::stof (bi::arenawavesfield (w, e, G->QVR_HS_RIGHT_HIP_HOLSTER_));
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		qc::ArraySet_ar_pe_delays (e, F (OFS_RETURN));
		// ar_pe_used[e] = 0;
		qc::ArraySet_ar_pe_used (e, 0.0f);
		// }
		e = e + 1.0f;
	}
	// for(pick = 0; pick < n; pick++)
	pick = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(pick < n))
			break;
		// float best = -1;
		best = -1.0f;
		// for(e = 0; e < n; e++)
		e = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(e < n))
				break;
			// if(!ar_pe_used[e] && (best < 0 || ar_pe_delays[e] < ar_pe_delays[best])) { best = e; }
			t0 = !(qc::ArrayGet_ar_pe_used (e), F (OFS_RETURN));
			if (QI (t0))
			{
				t1 = best < 0.0f;
				if (!QI (t1))
				{
					qc::ArrayGet_ar_pe_delays (e);
					t2 = F (OFS_RETURN);
					t2 = t2 < (qc::ArrayGet_ar_pe_delays (best), F (OFS_RETURN));
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				best = e;
			}
			// }
			e = e + 1.0f;
		}
		// ar_pe_used[best] = 1;
		qc::ArraySet_ar_pe_used (best, 1.0f);
		// if(!VR_ARENA_PresetEntry(w, best, FALSE)) { continue; }
		t0 = qc::VR_ARENA_PresetEntry (w, best, G->cVR_OffHand);
		if (!QI (t0))
		{
			// for(c = 0; c < ar_pe_count && ar_plan_n < AR_PLAN_MAX; c++)
		}
		else
		{
			c = 0.0f;
			for (;;)
			{
				frame.loop ();
				t1 = G->ar_plan_n < 40.0f;
				if (!((c < G->ar_pe_count) && t1))
					break;
				// float i = ar_plan_n;
				i = G->ar_plan_n;
				// VR_ARENA_PlanAdd(ar_pe_kind, ar_pe_gun, ar_pe_boss);
				qc::VR_ARENA_PlanAdd (G->ar_pe_kind, G->ar_pe_gun, G->ar_pe_boss);
				// ar_plan_gun2[i] = ar_pe_gun2;
				qc::ArraySet_ar_plan_gun2 (i, G->ar_pe_gun2);
				// ar_plan_infect[i] = ar_pe_infect;
				qc::ArraySet_ar_plan_infect (i, G->ar_pe_infect);
				// ar_plan_at[i] = ar_pe_delays[best];
				qc::ArrayGet_ar_pe_delays (best);
				qc::ArraySet_ar_plan_at (i, F (OFS_RETURN));
				// if(ar_pe_armour > 0 && VR_ARENA_ArmsHumanoid(ar_pe_kind))
				t0 = G->ar_pe_armour > 0.0f;
				if (QI (t0))
				{
					F (OFS_RETURN) = qc::VR_ARENA_ArmsHumanoid (G->ar_pe_kind);
				}
				if (t0 && F (OFS_RETURN))
				{
					// ar_plan_armour[i] = ar_pe_armour >= 4 ? 1 + floor(VR_ARENA_Rand() * 2.999) : ar_pe_armour;
					if (G->ar_pe_armour >= 4.0f)
					{
						ternary = 1.0f + qbi::floor (qc::VR_ARENA_Rand () * 2.99900007f);
					}
					else
					{
						ternary = G->ar_pe_armour;
					}
					qc::ArraySet_ar_plan_armour (i, ternary);
					// float mask = ar_pe_pieces;
					mask = G->ar_pe_pieces;
					// if(mask < 0) // (random: the cuirass, the helmet and any of the rest, as the toolgun's)
					if (mask < 0.0f)
					{
						// mask = 3;
						mask = 3.0f;
						// for(b = 2; b < VR_AR_PIECES; b++)
						b = 2.0f;
						for (;;)
						{
							frame.loop ();
							if (!(b < G->MOVETYPE_BOUNCE_))
								break;
							// if(VR_ARENA_Rand() < 0.5) { mask = mask | VR_AgArmor_Bit(b); }
							t0 = qc::VR_ARENA_Rand () < 0.5f;
							if (QI (t0))
							{
								mask = (float)((int)mask | (int)qc::VR_AgArmor_Bit (b));
							}
							// }
							b = b + 1.0f;
						}
					}
					// ar_plan_amask[i] = mask;
					qc::ArraySet_ar_plan_amask (i, mask);
				}
				// }
				c = c + 1.0f;
			}
			// }
		}
		pick = pick + 1.0f;
	}
	// }
}

// vr_arena.qc:1488
float VR_ARENA_AnyPlayerUp ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_AnyPlayerUp);
	// float() VR_ARENA_AnyPlayerUp = { return VR_PlayerAlive() != world; }
	I (OFS_RETURN) = qc::VR_PlayerAlive ().ofs ();
	return I (OFS_RETURN) != G->world.ofs ();
}

// vr_arena.qc:1499
void VR_ARENA_Show (Ent xPlayer, Str xText, float xSecs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Show);
	// viewmessage(xPlayer, xText, xSecs, AR_MSG_KIND);
	bi::viewmessage (xPlayer, xText, xSecs, G->TRUE_);
	// ar_said_n = ar_said_n + 1;
	G->ar_said_n = G->ar_said_n + 1.0f;
	// dprint(sprintf("ARENA> %s", xText));
	bi::dprint (bi::sprintf (qstr::arena_s, xText));
	// }
}

// vr_arena.qc:1506
void VR_ARENA_ShowAll (Str xText, float xSecs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ShowAll);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p) { viewmessage(p, xText, xSecs, AR_MSG_KIND); ar_said_n = ar_said_n + 1; p = VR_NextPlayer(p); }
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		bi::viewmessage (Ent (p), xText, xSecs, G->TRUE_);
		G->ar_said_n = G->ar_said_n + 1.0f;
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// dprint(sprintf("ARENA> %s", xText));
	bi::dprint (bi::sprintf (qstr::arena_s, xText));
	// }
}

// vr_arena.qc:1512
void VR_ARENA_PrintAll (Str xText)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PrintAll);
	// void(string xText) VR_ARENA_PrintAll = { VR_ARENA_ShowAll(xText, AR_SAY); }
	qc::VR_ARENA_ShowAll (xText, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// vr_arena.qc:1516
Ent VR_ARENA_MapSpot (Str xClassname, float xIndex)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_MapSpot);
	float total, want;
	int e;
	// entity e = find(world, classname, xClassname);
	e = bi::find (G->world, fld::classname, xClassname).ofs ();
	// float total = 0;
	total = 0.0f;
	// while(e) { total = total + 1; e = find(e, classname, xClassname); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		total = total + 1.0f;
		e = bi::find (Ent (e), fld::classname, xClassname).ofs ();
	}
	// if(!total) { return world; }
	if (!QI (total))
	{
		return G->world;
	}
	// float want = VR_ARENA_Mod(xIndex, total);
	want = qc::VR_ARENA_Mod (xIndex, total);
	// e = find(world, classname, xClassname);
	e = bi::find (G->world, fld::classname, xClassname).ofs ();
	// while(want > 0) { e = find(e, classname, xClassname); want = want - 1; }
	for (;;)
	{
		frame.loop ();
		if (!(want > 0.0f))
			break;
		e = bi::find (Ent (e), fld::classname, xClassname).ofs ();
		want = want - 1.0f;
	}
	// return e;
	return Ent (e);
}

// vr_arena.qc:1530
float VR_ARENA_SpotCount (float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpotCount);
	float total;
	int e;
	// float total = 0;
	total = 0.0f;
	// entity e = find(world, classname, "info_arena_spawn");
	e = bi::find (G->world, fld::classname, qstr::info_arena_spawn).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.kind == xWant) { total = total + 1; }
		if (E (e)->kind == xWant)
		{
			total = total + 1.0f;
		}
		// e = find(e, classname, "info_arena_spawn");
		e = bi::find (Ent (e), fld::classname, qstr::info_arena_spawn).ofs ();
	}
	// }
	// return total;
	return total;
}

// vr_arena.qc:1543
Ent VR_ARENA_SpawnSpot (float xWant, float xIndex)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnSpot);
	float total;
	int e;
	// float total = VR_ARENA_SpotCount(xWant);
	total = qc::VR_ARENA_SpotCount (xWant);
	// if(!total || xIndex >= total) { return world; }
	if ((!total) || (xIndex >= total))
	{
		return G->world;
	}
	// entity e = find(world, classname, "info_arena_spawn");
	e = bi::find (G->world, fld::classname, qstr::info_arena_spawn).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.kind == xWant)
		if (E (e)->kind == xWant)
		{
			// if(xIndex <= 0) { return e; }
			if (xIndex <= 0.0f)
			{
				return Ent (e);
			}
			// xIndex = xIndex - 1;
			xIndex = xIndex - 1.0f;
		}
		// e = find(e, classname, "info_arena_spawn");
		e = bi::find (Ent (e), fld::classname, qstr::info_arena_spawn).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_arena.qc:1564
glm::vec3 VR_ARENA_RingDir (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_RingDir);
	float t0;
	// vector(float i) VR_ARENA_RingDir = { return AR_RING_DIRS[VR_ARENA_Mod(i, AR_RING_MAX)]; }
	t0 = qc::VR_ARENA_Mod (i, 8.0f) * 3.0f;
	return (qc::ArrayGet_AR_RING_DIRS (t0 / 3.0f), QV (OFS_RETURN));
}

// vr_arena.qc:1570
glm::vec3 VR_ARENA_Aside (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Aside);
	float t0;
	glm::vec3 v0;
	// vector(float i) VR_ARENA_Aside = { return AR_ASIDE_STEP * AR_ASIDE_DIRS[VR_ARENA_Mod(i, AR_ASIDE_MAX)]; }
	t0 = qc::VR_ARENA_Mod (i, 5.0f) * 3.0f;
	v0 = 48.0f * (qc::ArrayGet_AR_ASIDE_DIRS (t0 / 3.0f), QV (OFS_RETURN));
	return v0;
}

// vr_arena.qc:1591
void VR_ARENA_Tfog (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Tfog);
	int s;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), G->IID_WETSUIT_);
	// WriteVec3(MSG_BROADCAST, xAt);
	qc::WriteVec3 (to::everyoneLossy (), xAt);
	// entity s = spawn();
	s = bi::spawn ().ofs ();
	// setorigin(s, xAt);
	bi::setorigin (Ent (s), xAt);
	// s.think = play_teleport; // (its sound, then it goes)
	Ent (s).set (&qfields::think, G->play_teleport);
	// s.nextthink = time + 0.01;
	Ent (s).set (&qfields::nextthink, G->time + 0.00999999978f);
	// }
}

// vr_arena.qc:1603
float VR_ARENA_Blocks (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Blocks);
	float t0, t1;
	// return e.modelindex && e.solid != SOLID_BSP && substring(e.model, 0, 1) != "*";
	t0 = E (e)->modelindex;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (e)->solid != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SNE (bi::substring (E (e)->model, 0.0f, 1.0f).id (), qstr::star);
	}
	return t0 && t1;
}

// vr_arena.qc:1609
Ent VR_ARENA_BoxBlocker (glm::vec3 xLo, glm::vec3 xHi, Ent xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BoxBlocker);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	int t2 = I (87679); // (read before written on a path: the VM's slot)
	int t3 = I (87680); // (read before written on a path: the VM's slot)
	int e;
	glm::vec3 v0;
	// entity e = findradius(0.5 * (xLo + xHi), AR_CLEAR_R + 0.5 * vlen(xHi - xLo));
	v0 = 0.5f * (xLo + xHi);
	t0 = 0.5f * qbi::vlen (xHi - xLo);
	RadiusList inRange (v0, G->ad_SPEED_ROCSTEERDIS + t0);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e != xSkip && (!xSkip || (e.owner != xSkip && e != xSkip.vr_ag_prop)) && VR_ARENA_Blocks(e) &&
		t0 = e != xSkip.ofs ();
		if (QI (t0))
		{
			t1 = QCPP_ENOT (xSkip);
			if (!QI (t1))
			{
				t2 = QI (E (e)->owner != xSkip);
				if (t2)
				{
					t3 = QI (e != E (xSkip)->vr_ag_prop.ofs ());
				}
				t2 = QI (QF (t2) && QF (t3));
			}
			t1 = t1 || QF (t2);
		}
		t0 = (t0 && t1) && qc::VR_ARENA_Blocks (Ent (e));
		if (QI (t0))
		{
			// e.absmin_x < xHi_x && e.absmax_x > xLo_x && e.absmin_y < xHi_y && e.absmax_y > xLo_y &&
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
			// e.absmin_z < xHi_z && e.absmax_z > xLo_z)
			t1 = E (e)->absmin.z < xHi.z;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->absmax.z > xLo.z;
		}
		if (t0 && t1)
		{
			// return e;
			return Ent (e);
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// return world;
	return G->world;
}

// vr_arena.qc:1627
float VR_ARENA_FoeBoxClear (glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FoeBoxClear);
	glm::vec3 at, lo, ternary, hi, ternary_77514;
	// vector at = o + '0 0 32';
	at = o + glm::vec3 (0.0f, 0.0f, 32.0f);
	// vector lo = at + (ar_place_big ? '-32 -32 -24' : '-16 -16 -24') - AR_CLEAR_PAD * '1 1 1' - ar_place_drop * '0 0 1';
	if (G->ar_place_big != 0.0f)
	{
		ternary = glm::vec3 (-32.0f, -32.0f, -24.0f);
	}
	else
	{
		ternary = glm::vec3 (-16.0f, -16.0f, -24.0f);
	}
	lo = ((at + ternary) - glm::vec3 (8.0f, 8.0f, 8.0f)) - (G->ar_place_drop * glm::vec3 (0.0f, 0.0f, 1.0f));
	// vector hi = at + (ar_place_big ? '32 32 64' : '16 16 40') + AR_CLEAR_PAD * '1 1 1';
	if (G->ar_place_big != 0.0f)
	{
		ternary_77514 = glm::vec3 (32.0f, 32.0f, 64.0f);
	}
	else
	{
		ternary_77514 = glm::vec3 (16.0f, 16.0f, 40.0f);
	}
	hi = (at + ternary_77514) + glm::vec3 (8.0f, 8.0f, 8.0f);
	// return VR_ARENA_BoxBlocker(lo, hi, world) == world;
	I (OFS_RETURN) = qc::VR_ARENA_BoxBlocker (lo, hi, G->world).ofs ();
	return I (OFS_RETURN) == G->world.ofs ();
}

// vr_arena.qc:1637
void VR_ARENA_ScanSpawn (Ent xNew, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ScanSpawn);
	float t0, t1;
	int b;
	// ar_spawn_scans = ar_spawn_scans + 1;
	G->ar_spawn_scans = G->ar_spawn_scans + 1.0f;
	// entity b = VR_ARENA_BoxBlocker(xNew.absmin + '2 2 2', xNew.absmax - '2 2 2', xNew); // (the engine links boxes 1 wider every way: these are the true ones)
	b = qc::VR_ARENA_BoxBlocker (E (xNew)->absmin + glm::vec3 (2.0f, 2.0f, 2.0f),
	                             E (xNew)->absmax - glm::vec3 (2.0f, 2.0f, 2.0f),
	                             xNew)
	        .ofs ();
	// if(b == world) { return; }
	if (b == G->world.ofs ())
	{
		return;
	}
	// ar_overlaps = ar_overlaps + 1;
	G->ar_overlaps = G->ar_overlaps + 1.0f;
	// dprint(sprintf("arena: overlap %s at %s (%s..%s) with %s", xWhat, vtos(xNew.origin), vtos(xNew.absmin),
	t0 = bi::vtos (E (xNew)->origin).bits ();
	// vtos(xNew.absmax), b.classname));
	t1 = bi::vtos (E (xNew)->absmin).bits ();
	bi::vtos (E (xNew)->absmax);
	bi::dprint (bi::sprintf (qstr::arena_overlap_s_at_s_s, xWhat, t0, t1, F (OFS_RETURN), E (b)->classname.bits ()));
	// dprint(sprintf(" at %s (%s..%s, solid %g, health %g)\n", vtos(b.origin), vtos(b.absmin), vtos(b.absmax), b.solid,
	t0 = bi::vtos (E (b)->origin).bits ();
	t1 = bi::vtos (E (b)->absmin).bits ();
	bi::vtos (E (b)->absmax);
	// b.health));
	bi::dprint (bi::sprintf (qstr::at_s_s_s_solid_g, t0, t1, F (OFS_RETURN), E (b)->solid, E (b)->health));
	// }
}

// vr_arena.qc:1649
float VR_ARENA_PlaceTaken (glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlaceTaken);
	float t1;
	int e;
	glm::vec3 d;
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0)
		if (E (e)->health > 0.0f)
		{
			// vector d = e.origin - o;
			d = E (e)->origin - o;
			// d_z = 0; // (apart on the ground it stands on: a foe on the floor below is not in this place)
			d.z = 0.0f;
			// if(vlen(d) < AR_PLACE_GAP) { return 1; }
			t1 = qbi::vlen (d) < 48.0f;
			if (QI (t1))
			{
				return 1.0f;
			}
			// e = findflags(e, ar_slot, ar_wave);
		}
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// }
	// return !VR_ARENA_FoeBoxClear(o); // (anything else standing there: a foe of an earlier wave, the player, a gun)
	t1 = !qc::VR_ARENA_FoeBoxClear (o);
	return t1;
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
	float t0;
	// traceline(o + '0 0 4', o + '0 0 -600', TRUE, world);
	bi::traceline (o + glm::vec3 (0.0f, 0.0f, 4.0f), o + glm::vec3 (0.0f, 0.0f, -600.0f), G->TRUE_, G->world);
	// return !trace_allsolid && !trace_startsolid && trace_fraction < 1;
	t0 = (!G->trace_allsolid) && (!G->trace_startsolid);
	return t0 && (G->trace_fraction < 1.0f);
}

// vr_arena.qc:1678 (one player's; VR_ARENA_PlaceSeen below asks for each)
float VR_ARENA_PlaceSeenBy (glm::vec3 o, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlaceSeen);
	float ternary;
	int p;
	glm::vec3 eye, at, d;
	p = xBy.ofs ();
	// vector eye = p.origin + p.view_ofs;
	eye = E (p)->origin + E (p)->view_ofs;
	// vector at = o + '0 0 24'; // (about a foe's chest)
	at = o + glm::vec3 (0.0f, 0.0f, 24.0f);
	// vector d = at - eye;
	d = at - eye;
	// if(vlen(d) < AR_NEAR) { return 2; }
	if (qbi::vlen (d) < G->VR_WZ_REACH_)
	{
		return 2.0f;
	}
	// makevectors(p.v_angle);
	bi::makevectors (E (p)->v_angle);
	// if(normalize(d) * v_forward < AR_VIEW_COS) { return 0; }
	if (qdot (qbi::normalize (d), G->v_forward) < G->cVR_Forcegrab_AfterFoe)
	{
		return 0.0f;
	}
	// traceline(eye, at, TRUE, p);
	bi::traceline (eye, at, G->TRUE_, Ent (p));
	// return trace_fraction < 1 ? 0 : 1;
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
	float want, ternary, total, used, k, pass, seen, k2, ground, free, pass2, t, t0;
	int e, p;
	glm::vec3 here, base, ring, o, r, ternary_77528, c;
	bool t2;
	// float want = xHigh ? 2 : 1;
	if (xHigh != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	want = ternary;
	// float total = VR_ARENA_SpotCount(want);
	total = qc::VR_ARENA_SpotCount (want);
	// if(xHigh) { used = ar_used_high; ar_used_high = ar_used_high + 1; }
	if (xHigh != 0.0f)
	{
		used = G->ar_used_high;
		G->ar_used_high = G->ar_used_high + 1.0f;
		// else { used = ar_used_ground; ar_used_ground = ar_used_ground + 1; }
	}
	else
	{
		used = G->ar_used_ground;
		G->ar_used_ground = G->ar_used_ground + 1.0f;
		// for(pass = 0; pass < 3; pass++)
	}
	pass = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(pass < 3.0f))
			break;
		// for(k = 0; k < total; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < total))
				break;
			// entity e = VR_ARENA_SpawnSpot(want, VR_ARENA_Mod(used + ar_wave + k, total));
			e = qc::VR_ARENA_SpawnSpot (want, qc::VR_ARENA_Mod ((used + G->ar_wave) + k, total)).ofs ();
			// if(!e) { break; } // (out of this kind of place: the ring below)
			if (!e)
			{
				break;
			}
			// vector here = e.origin;
			here = E (e)->origin;
			// ar_place_drop = 0;
			G->ar_place_drop = 0.0f;
			// if(xHigh && e.kind == 2) { here_z = here_z + 96; ar_place_drop = 96; } // (over a high place: it drops onto the ledge it belongs to)
			t0 = xHigh != 0.0f;
			if (QI (t0))
			{
				t0 = E (e)->kind == 2.0f;
			}
			if (xHigh && t0)
			{
				here.z = here.z + 96.0f;
				G->ar_place_drop = 96.0f;
			}
			// if(VR_ARENA_PlaceTaken(here)) { continue; }
			t0 = qc::VR_ARENA_PlaceTaken (here) != 0.0f;
			if (QI (t0))
			{
				// float seen = VR_ARENA_PlaceSeen(here);
			}
			else
			{
				seen = qc::VR_ARENA_PlaceSeen (here);
				// if((pass == 0 && seen != 0) || (pass == 1 && seen == 2)) { continue; }
				t2 = seen != 0.0f;
				t0 = (pass == 0.0f) && t2;
				if (!QI (t0))
				{
					t2 = (pass == 1.0f) && (seen == 2.0f);
				}
				if (t0 || t2)
				{
					// if(pass == 0 && !VR_ARENA_DirSector(here)) { continue; } // (a surge's spread round the player)
				}
				else
				{
					t0 = pass == 0.0f;
					if (QI (t0))
					{
						t2 = !qc::VR_ARENA_DirSector (here);
					}
					if (t0 && t2)
					{
						// ar_spot_next = ar_spot_next + 1;
					}
					else
					{
						G->ar_spot_next = G->ar_spot_next + 1.0f;
						// ar_place_ok = TRUE;
						G->ar_place_ok = G->TRUE_;
						// return here;
						return here;
						// }
					}
				}
			}
			k = k + 1.0f;
		}
		// }
		pass = pass + 1.0f;
	}
	// if(xHigh && VR_ARENA_SpotCount(1) > 0) { return VR_ARENA_SpawnPlace(0); }
	t0 = xHigh != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_ARENA_SpotCount (1.0f) > 0.0f;
	}
	if (xHigh && t0)
	{
		return qc::VR_ARENA_SpawnPlace (0.0f);
	}
	// (round each living player in turn)
	p = qc::VR_ARENA_PlayerTurn (G->ar_spot_next).ofs ();
	// vector base = ar_mgr.origin;
	base = E (G->ar_mgr)->origin;
	// if(p != world) { base = p.origin; }
	if (p != G->world.ofs ())
	{
		base = E (p)->origin;
	}
	// vector ring = base + AR_RING_R * VR_ARENA_RingDir(ar_spot_next);
	QSETV (OFS_RETURN, qc::VR_ARENA_RingDir (G->ar_spot_next));
	ring = base + (G->GH_HOLD_SPEED_ * QV (OFS_RETURN));
	// vector o = ring;
	o = ring;
	// ar_place_drop = 0;
	G->ar_place_drop = 0.0f;
	// float ground = FALSE; // (any place with ground under it: the last resort)
	ground = 0.0f;
	// float free = FALSE;   // (a place with ground under it and no foe of this wave on it)
	free = 0.0f;
	// for(pass2 = 0; pass2 < 2 && !free; pass2++)
	pass2 = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((pass2 < 2.0f) && (!free)))
			break;
		// for(k2 = 0; k2 < AR_RING_MAX && !free; k2++)
		k2 = 0.0f;
		for (;;)
		{
			frame.loop ();
			t2 = !free;
			if (!((k2 < 8.0f) && t2))
				break;
			// vector r = (k2 == 0) ? ring : base + AR_RING_R * VR_ARENA_RingDir(ar_spot_next + k2);
			if (k2 == 0.0f)
			{
				ternary_77528 = ring;
			}
			else
			{
				QSETV (OFS_RETURN, qc::VR_ARENA_RingDir (G->ar_spot_next + k2));
				ternary_77528 = base + (G->GH_HOLD_SPEED_ * QV (OFS_RETURN));
			}
			r = ternary_77528;
			// for(t = 0; t < AR_ASIDE_MAX; t++)
			t = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(t < 5.0f))
					break;
				// vector c = r + VR_ARENA_Aside(t);
				c = r + qc::VR_ARENA_Aside (t);
				// if(!VR_ARENA_HasFloor(c)) { continue; }
				t0 = qc::VR_ARENA_HasFloor (c);
				if (!QI (t0))
				{
					// if(!ground) { ground = TRUE; o = c; }
				}
				else
				{
					if (!QI (ground))
					{
						ground = G->TRUE_;
						o = c;
					}
					// if(VR_ARENA_PlaceTaken(c)) { continue; }
					t0 = qc::VR_ARENA_PlaceTaken (c) != 0.0f;
					if (QI (t0))
					{
						// if(pass2 == 0 && VR_ARENA_PlaceSeen(c) != 0) { continue; }
					}
					else
					{
						t0 = pass2 == 0.0f;
						if (QI (t0))
						{
							t2 = qc::VR_ARENA_PlaceSeen (c) != 0.0f;
						}
						if (t0 && t2)
						{
							// o = c; free = TRUE; break;
						}
						else
						{
							o = c;
							free = G->TRUE_;
							break;
							// }
						}
					}
				}
				t = t + 1.0f;
			}
			// }
			k2 = k2 + 1.0f;
		}
		// }
		pass2 = pass2 + 1.0f;
	}
	// ar_spot_next = ar_spot_next + 1;
	G->ar_spot_next = G->ar_spot_next + 1.0f;
	// ar_place_ok = free; // (no free place anywhere: the foe waits for a later beat rather than come in on another)
	G->ar_place_ok = free;
	// return o;
	return o;
}

// vr_arena.qc:1776
glm::vec3 VR_ARENA_DropAside (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropAside);
	float r, ternary, j;
	glm::vec3 d;
	// if(k <= 0) { return '0 0 0'; }
	if (k <= 0.0f)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// float r = k <= 8 ? AR_DROP_STEP : 2 * AR_DROP_STEP;
	if (k <= 8.0f)
	{
		ternary = G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	else
	{
		ternary = 128.0f;
	}
	r = ternary;
	// float j = VR_ARENA_Mod(k - 1, 8);
	j = qc::VR_ARENA_Mod (k - 1.0f, 8.0f);
	// vector d = '1 0 0';
	d = glm::vec3 (1.0f, 0.0f, 0.0f);
	// if(j == 1) { d = '0 1 0'; }
	if (j == 1.0f)
	{
		d = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	// if(j == 2) { d = '-1 0 0'; }
	if (j == 2.0f)
	{
		d = glm::vec3 (-1.0f, 0.0f, 0.0f);
	}
	// if(j == 3) { d = '0 -1 0'; }
	if (j == 3.0f)
	{
		d = glm::vec3 (0.0f, -1.0f, 0.0f);
	}
	// if(j == 4) { d = '0.7071 0.7071 0'; }
	if (j == 4.0f)
	{
		d = glm::vec3 (0.707099974f, 0.707099974f, 0.0f);
	}
	// if(j == 5) { d = '-0.7071 0.7071 0'; }
	if (j == 5.0f)
	{
		d = glm::vec3 (-0.707099974f, 0.707099974f, 0.0f);
	}
	// if(j == 6) { d = '-0.7071 -0.7071 0'; }
	if (j == 6.0f)
	{
		d = glm::vec3 (-0.707099974f, -0.707099974f, 0.0f);
	}
	// if(j == 7) { d = '0.7071 -0.7071 0'; }
	if (j == 7.0f)
	{
		d = glm::vec3 (0.707099974f, -0.707099974f, 0.0f);
	}
	// return r * d;
	return r * d;
}

// vr_arena.qc:1792
glm::vec3 VR_ARENA_FreeNear (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FreeNear);
	float k;
	glm::vec3 c, lo, hi;
	// for(k = 0; k < AR_DROP_TRIES; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < G->QVR_PARTICLE_PRESET_CONTACTSPARKS_))
			break;
		// vector c = xAt + VR_ARENA_DropAside(k);
		c = xAt + qc::VR_ARENA_DropAside (k);
		// if(k > 0 && !VR_ARENA_HasFloor(c)) { continue; }
		if (k > 0.0f && !qc::VR_ARENA_HasFloor (c))
		{
			// vector lo = c + '-16 -16 8' - AR_CLEAR_PAD * '1 1 1';
		}
		else
		{
			lo = (c + glm::vec3 (-16.0f, -16.0f, 8.0f)) - glm::vec3 (8.0f, 8.0f, 8.0f);
			// vector hi = c + '32 32 64' + AR_CLEAR_PAD * '1 1 1';
			hi = (c + glm::vec3 (32.0f, 32.0f, 64.0f)) + glm::vec3 (8.0f, 8.0f, 8.0f);
			// if(VR_ARENA_BoxBlocker(lo, hi, world) != world) { continue; }
			I (OFS_RETURN) = qc::VR_ARENA_BoxBlocker (lo, hi, G->world).ofs ();
			if (I (OFS_RETURN) != G->world.ofs ())
			{
				// ar_place_ok = TRUE;
			}
			else
			{
				G->ar_place_ok = G->TRUE_;
				// return c;
				return c;
				// }
			}
		}
		k = k + 1.0f;
	}
	// ar_place_ok = FALSE;
	G->ar_place_ok = G->cVR_OffHand;
	// return xAt;
	return xAt;
}

// vr_arena.qc:1811
glm::vec3 VR_ARENA_DropPlace (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropPlace);
	float total, t;
	int e, s, p;
	glm::vec3 o, base;
	// vector o = VR_ARENA_ScatterPlace();
	o = qc::VR_ARENA_ScatterPlace ();
	// if(ar_place_ok) { return o; }
	if (G->ar_place_ok != 0.0f)
	{
		return o;
	}
	// entity e = VR_ARENA_ItemSpot(ar_item_next);
	e = qc::VR_ARENA_ItemSpot (G->ar_item_next).ofs ();
	// if(e)
	if (e)
	{
		// float total = 0;
		total = 0.0f;
		// entity s = find(world, classname, "info_arena_item");
		s = bi::find (G->world, fld::classname, qstr::info_arena_item).ofs ();
		// while(s) { total = total + 1; s = find(s, classname, "info_arena_item"); }
		for (;;)
		{
			frame.loop ();
			if (!s)
				break;
			total = total + 1.0f;
			s = bi::find (Ent (s), fld::classname, qstr::info_arena_item).ofs ();
		}
		// for(t = 0; t < total; t++)
		t = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(t < total))
				break;
			// o = VR_ARENA_FreeNear(VR_ARENA_ItemSpot(ar_item_next + t).origin);
			o = qc::VR_ARENA_FreeNear (E (qc::VR_ARENA_ItemSpot (G->ar_item_next + t))->origin);
			// if(ar_place_ok) { break; }
			if (G->ar_place_ok != 0.0f)
			{
				break;
			}
			// }
			t = t + 1.0f;
		}
		// ar_item_next = ar_item_next + 1;
		G->ar_item_next = G->ar_item_next + 1.0f;
		// return o;
		return o;
	}
	// (round each living player in turn)
	p = qc::VR_ARENA_PlayerTurn (i).ofs ();
	// vector base = ar_mgr.origin;
	base = E (G->ar_mgr)->origin;
	// if(p != world) { base = p.origin; }
	if (p != G->world.ofs ())
	{
		base = E (p)->origin;
	}
	// o = VR_ARENA_FreeNear(base + AR_DROP_R * VR_ARENA_RingDir(i));
	QSETV (OFS_RETURN, qc::VR_ARENA_RingDir (i));
	o = qc::VR_ARENA_FreeNear (base + (G->ad_PARTICLE_STYLE_SRING * QV (OFS_RETURN)));
	// ar_item_next = ar_item_next + 1;
	G->ar_item_next = G->ar_item_next + 1.0f;
	// return o;
	return o;
}

// vr_arena.qc:1849
Str VR_ARENA_ClassName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ClassName);
	// string(float xKind) VR_ARENA_ClassName = { return VR_WAVE_KINDS[xKind].classname; }
	return Str ((qc::ArrayGet_VR_WAVE_KINDS ((xKind * 4.0f) + 1.0f), I (OFS_RETURN)));
}

// vr_arena.qc:1852
void VR_ARENA_CallSpawn (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CallSpawn);
	int kindSpawn;
	if (xKind == VR_ARENA_KIND_OGRE)
	{
		qc::monster_vr_ogre (); // (an armed one, whatever vr_agogre says)
		return;
	}
	// void() kindSpawn = VR_WAVE_KINDS[xKind].arenaSpawn;
	kindSpawn = (qc::ArrayGet_VR_WAVE_KINDS ((xKind * 4.0f) + 3.0f), I (OFS_RETURN));
	// kindSpawn();
	QCALLD (kindSpawn);
	// }
}

// vr_arena.qc:1858
float VR_ARENA_ArmsHumanoid (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ArmsHumanoid);
	float t0;
	// return xKind == AR_SP_GRUNT || xKind == AR_SP_ENFORCER || xKind == AR_SP_AKNIGHT || xKind == AR_SP_ADKNIGHT;
	t0 = (xKind == G->cVR_OffHand) || (xKind == G->TRUE_);
	t0 = t0 || (xKind == G->IID_WETSUIT_);
	return t0 || (xKind == G->IID_EMPATHY_SHIELDS_) || xKind == VR_ARENA_KIND_OGRE;
}

// vr_arena.qc:1866
Ent VR_ARENA_SpawnMonster (float xKind, float xGun, float xTier, float xBoss, float xArmour, float xMask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnMonster);
	float ternary, t3, t4;
	int manager, m, p, ternary_77512;
	glm::vec3 o, v0;
	// entity manager = self;
	manager = G->self.ofs ();
	// entity m = spawn();
	m = bi::spawn ().ofs ();
	// ar_place_big = (xKind == AR_SP_OGRE || xKind == AR_SP_FIEND || xKind == AR_SP_HKNIGHT || xKind == AR_SP_DOG ||
	t3 = (xKind == G->AID_LAVA_NAILS_) || (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t3 = t3 || (xKind == G->AID_PLASMA_);
	t3 = t3 || (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// xKind == AR_SP_SHAMBLER || xKind == AR_SP_SHALRATH || xKind == AR_SP_ADKNIGHT);
	t3 = t3 || (xKind == G->FL_CLIENT_);
	t3 = t3 || (xKind == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	G->ar_place_big = t3 || (xKind == G->IID_EMPATHY_SHIELDS_);
	// vector o = VR_ARENA_SpawnPlace(xKind == AR_SP_FIEND || xKind == AR_SP_ENFORCER || xKind == AR_SP_WIZARD);
	t3 = (xKind == G->QVR_HS_RIGHT_HIP_HOLSTER_) || (xKind == G->TRUE_);
	o = qc::VR_ARENA_SpawnPlace (float (t3 || float (xKind == G->MOVETYPE_BOUNCE_)));
	// ar_place_big = 0;
	G->ar_place_big = 0.0f;
	// ar_place_drop = 0;
	G->ar_place_drop = 0.0f;
	// if(!ar_place_ok)
	if (!QI (G->ar_place_ok))
	{
		// dprint(sprintf("arena: no free place for kind %g, waiting\n", xKind));
		bi::dprint (bi::sprintf (qstr::arena_no_free_place_for_kind, xKind));
		// remove(m);
		bi::remove (Ent (m));
		// return world;
		return G->world;
	}
	// self = m;
	G->self = Ent (m);
	// m.classname = VR_ARENA_ClassName(xKind);
	Ent (m).set (&qfields::classname, qc::VR_ARENA_ClassName (xKind));
	// m.ar_slot = ar_wave;
	Ent (m).set (&qfields::ar_slot, G->ar_wave);
	// m.ar_tier = xTier + (xBoss ? AR_BOSS_MARK : 0);
	if (xBoss != 0.0f)
	{
		ternary = G->FL_CLIENT_;
	}
	else
	{
		ternary = 0.0f;
	}
	t4 = QF (QCPP_ADDRESS (m, fld::ar_tier, 693213));
	QCPP_STOREP (QI (t4), QI (xTier + ternary));
	// m.angles = '0 0 0';
	Ent (m).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(VR_ARENA_ArmsHumanoid(xKind))
	t3 = qc::VR_ARENA_ArmsHumanoid (xKind) != 0.0f;
	if (QI (t3))
	{
		// m.weapon = xGun; // (monster_vr_grunt's "weapon": a WID_*, -1 its fists; its own spawn clears it)
		Ent (m).set (&qfields::weapon, xGun);
		// m.weapon2 = ar_spawn_gun2;
		Ent (m).set (&qfields::weapon2, G->ar_spawn_gun2);
		// m.weaponflags = 0;
		Ent (m).set (&qfields::weaponflags, 0.0f);
		// m.weaponflags2 = 0;
		Ent (m).set (&qfields::weaponflags2, 0.0f);
	}
	// (the nearest living player)
	p = qc::VR_ARENA_PlayerNear (o).ofs ();
	// if(p != world) { m.angles = [0, vectoyaw(p.origin - o), 0]; }
	if (p != G->world.ofs ())
	{
		v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (E (p)->origin - o);
		Ent (m).set (&qfields::angles, v0);
	}
	// setorigin(m, o + '0 0 32');
	bi::setorigin (Ent (m), o + glm::vec3 (0.0f, 0.0f, 32.0f));
	// m.vr_mg3_infected = ar_spawn_infect;
	Ent (m).set (&qfields::vr_mg3_infected, G->ar_spawn_infect);
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// if(ar_preset_n > 0) { vr_agr_hold = vr_agr_hold + 1; }
	if (G->ar_preset_n > 0.0f)
	{
		G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	}
	// VR_ARENA_CallSpawn(xKind);
	qc::VR_ARENA_CallSpawn (xKind);
	// if(ar_preset_n > 0) { vr_agr_hold = vr_agr_hold - 1; }
	if (G->ar_preset_n > 0.0f)
	{
		G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	}
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// if(!self.modelindex && !self.MG_deferred)
	if (!E (G->self)->modelindex && !E (G->self)->MG_deferred)
	{
		// remove(self);
		bi::remove (G->self);
		// self = manager;
		G->self = Ent (manager);
		// return world;
		return G->world;
	}
	if (xKind == VR_ARENA_KIND_OGRE)
	{
		qc::VR_AM_OgreOwn (G->self); // (a grenade launcher is id's ogre's)
	}
	// if(VR_ARENA_ArmsHumanoid(xKind) && xArmour > 0)
	t3 = qc::VR_ARENA_ArmsHumanoid (xKind);
	if (t3 && (xArmour > 0.0f))
	{
		// VR_AgArmor_Give(self, xArmour, xMask);
		qc::VR_AgArmor_Give (G->self, xArmour, xMask);
		// self.ar_armour = self.vr_ar_type;
		game::self ().set (&qfields::ar_armour, E (G->self)->vr_ar_type);
		// dprint(sprintf("arena: armour type %g pieces %g on kind %g%s\n", xArmour, xMask, xKind, xBoss ? " (boss)" : ""));
		if (xBoss != 0.0f)
		{
			ternary_77512 = qstr::boss.id ();
		}
		else
		{
			ternary_77512 = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::arena_armour_type_g_pieces_g, xArmour, xMask, xKind, ternary_77512));
	}
	// if(xBoss)
	if (xBoss != 0.0f)
	{
		// self.health = VR_ARENA_BossHealth(self.health, xBoss);
		F (OFS_RETURN) = qc::VR_ARENA_BossHealth (E (G->self)->health, xBoss);
		game::self ().set (&qfields::health, F (OFS_RETURN));
		// dprint(sprintf("arena: boss kind %g health %g tier %g plan %g\n", xKind, self.health, xTier, xBoss));
		bi::dprint (bi::sprintf (qstr::arena_boss_kind_g_health_g, xKind, E (G->self)->health, xTier, xBoss));
	}
	// dprint(sprintf("arena: foe kind %g gun %g tier %g at %g %g %g\n", xKind, xGun, xTier, o_x, o_y, o_z));
	bi::dprint (bi::sprintf (qstr::arena_foe_kind_g_gun_g, xKind, xGun, xTier, o.x, o.y, o.z));
	// VR_ARENA_Tfog(o + '0 0 32'); // (its arrival seen and heard where it comes in)
	qc::VR_ARENA_Tfog (o + glm::vec3 (0.0f, 0.0f, 32.0f));
	// if(self.modelindex) { VR_ARENA_ScanSpawn(self, "foe"); }
	if (E (G->self)->modelindex != 0.0f)
	{
		qc::VR_ARENA_ScanSpawn (G->self, qstr::foe);
	}
	// self = manager;
	G->self = Ent (manager);
	// return m;
	return Ent (m);
}

// vr_arena.qc:1950
void VR_ARENA_PlainShard (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_PlainShard);
	// setmodel(self, "progs/armor.mdl");
	bi::setmodel (self, qstr::progs_armor_mdl);
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// self.handtouch = MG3_armor_shard_touch;
	self.set (&qfields::handtouch, G->MG3_armor_shard_touch);
	// setsize(self, '-16 -16 0', '16 16 56');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	// StartItem();
	qc::StartItem (self);
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_ARMOUR);
	qc::VR_PickupObj_Mark (self, G->TRUE_);
	// }
}

// vr_arena.qc:1963
Ent VR_ARENA_SpawnDrop (float xWhat, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnDrop);
	float ternary, ternary_77506, ternary_77507, ternary_77508, ternary_77509, t0;
	int manager, it;
	// entity manager = self;
	manager = G->self.ofs ();
	// entity it = spawn();
	it = bi::spawn ().ofs ();
	// self = it;
	G->self = Ent (it);
	// if(xWhat == 1 || xWhat == 5 || xWhat == 6)
	t0 = (xWhat == 1.0f) || (xWhat == 5.0f);
	if (t0 || (xWhat == 6.0f))
	{
		// it.classname = "item_health";
		Ent (it).set (&qfields::classname, qstr::item_health);
		// it.spawnflags = xWhat == 5 ? H_ROTTEN : xWhat == 6 ? H_MEGA : 0; // (items.qc's: 15, 25 or 100 health)
		if (xWhat == 5.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			if (xWhat == 6.0f)
			{
				ternary_77506 = G->VR_ATT_DAGGER_;
			}
			else
			{
				ternary_77506 = 0.0f;
			}
			ternary = ternary_77506;
		}
		Ent (it).set (&qfields::spawnflags, ternary);
		// setorigin(it, xAt + '-16 -16 8'); // (its box's corner is its origin: centred on the place)
		bi::setorigin (Ent (it), xAt + glm::vec3 (-16.0f, -16.0f, 8.0f));
		// item_health();
		qc::item_health (game::self ());
		// else if(xWhat >= 8)
	}
	else if (xWhat >= 8.0f)
	{
		// setorigin(it, xAt + '-16 -16 8');
		bi::setorigin (Ent (it), xAt + glm::vec3 (-16.0f, -16.0f, 8.0f));
		// if(xWhat == 8) { it.classname = "item_shells"; item_shells(); }
		switch (qcpp_case (xWhat))
		{
			case 8:
				Ent (it).set (&qfields::classname, qstr::item_shells);
				qc::item_shells (game::self ());
				// else if(xWhat == 9) { it.classname = "item_artifact_super_damage"; item_artifact_super_damage(); }
				break;
			case 9:
				Ent (it).set (&qfields::classname, qstr::item_artifact_super_damage);
				qc::item_artifact_super_damage (game::self ());
				// else if(xWhat == 10) { it.classname = "item_artifact_invisibility"; item_artifact_invisibility(); }
				break;
			case 10:
				Ent (it).set (&qfields::classname, qstr::item_artifact_invisibility);
				qc::item_artifact_invisibility (game::self ());
				// else { it.classname = "item_artifact_invulnerability"; item_artifact_invulnerability(); }
				break;
			default:
				Ent (it).set (&qfields::classname, qstr::item_artifact_invulnerability);
				qc::item_artifact_invulnerability (game::self ());
				// else if(xWhat == 7)
				break;
		}
	}
	else if (xWhat == 7.0f)
	{
		// it.classname = "item_armorInv";
		Ent (it).set (&qfields::classname, qstr::item_armorinv);
		// setorigin(it, xAt + '0 0 8');
		bi::setorigin (Ent (it), xAt + glm::vec3 (0.0f, 0.0f, 8.0f));
		// item_armorInv();
		qc::item_armorInv (game::self ());
		// self.armortype = 0.8;
		game::self ().set (&qfields::armortype, 0.800000012f);
		// self.armorvalue = 200;
		game::self ().set (&qfields::armorvalue, 200.0f);
		// else if(xWhat == 4)
	}
	else if (xWhat == 4.0f)
	{
		// it.classname = "item_armor_shard";
		Ent (it).set (&qfields::classname, qstr::item_armor_shard);
		// setorigin(it, xAt + '0 0 8');
		bi::setorigin (Ent (it), xAt + glm::vec3 (0.0f, 0.0f, 8.0f));
		// if(ar_shard_mg3) { item_armor_shard(); } else { VR_ARENA_PlainShard(); }
		if (G->ar_shard_mg3 != 0.0f)
		{
			qc::item_armor_shard (game::self ());
		}
		else
		{
			qc::VR_ARENA_PlainShard (game::self ());
			// else
			// if(xWhat == 3) { it.classname = "item_armor2"; }
		}
	}
	else
	{
		if (xWhat == 3.0f)
		{
			Ent (it).set (&qfields::classname, qstr::item_armor2);
			// else { it.classname = "item_armor1"; }
		}
		else
		{
			Ent (it).set (&qfields::classname, qstr::item_armor1);
			// setorigin(it, xAt + '0 0 8');
		}
		bi::setorigin (Ent (it), xAt + glm::vec3 (0.0f, 0.0f, 8.0f));
		// if(xWhat == 3) { item_armor2(); } else { item_armor1(); }
		if (xWhat == 3.0f)
		{
			qc::item_armor2 (game::self ());
		}
		else
		{
			qc::item_armor1 (game::self ());
			// self.armortype  = xWhat == 3 ? 0.6 : 0.3; // (its touch's own values: the map's keys, for a made item)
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
		// self.armorvalue = xWhat == 3 ? 150 : 100;
		if (xWhat == 3.0f)
		{
			ternary_77508 = 150.0f;
		}
		else
		{
			ternary_77508 = 100.0f;
		}
		game::self ().set (&qfields::armorvalue, ternary_77508);
		// if(!self.modelindex)
	}
	if (!QI (E (G->self)->modelindex))
	{
		// remove(self);
		bi::remove (G->self);
		// self = manager;
		G->self = Ent (manager);
		// return world;
		return G->world;
	}
	// it.ar_drop = xWhat == 1 ? 1 : 2;
	if (xWhat == 1.0f)
	{
		ternary_77509 = 1.0f;
	}
	else
	{
		ternary_77509 = 2.0f;
	}
	Ent (it).set (&qfields::ar_drop, ternary_77509);
	// it.ar_drop_wave = ar_wave;
	Ent (it).set (&qfields::ar_drop_wave, G->ar_wave);
	// VR_ARENA_Tfog(xAt + '0 0 24');
	qc::VR_ARENA_Tfog (xAt + glm::vec3 (0.0f, 0.0f, 24.0f));
	// VR_ARENA_ScanSpawn(it, "drop");
	qc::VR_ARENA_ScanSpawn (Ent (it), qstr::drop);
	// self = manager;
	G->self = Ent (manager);
	// return it;
	return Ent (it);
}

// vr_arena.qc:2023
void VR_ARENA_Drops (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Drops);
	float n, armour, i, shards, t0;
	glm::vec3 at;
	// if(VR_ARENA_DirOn())
	t0 = qc::VR_ARENA_DirOn () != 0.0f;
	if (QI (t0))
	{
		// VR_ARENA_DirDrops(xWave); // (the budget director's supply budget)
		qc::VR_ARENA_DirDrops (xWave);
		// return;
		return;
	}
	// float n = VR_ARENA_MedkitCount(xWave);
	// (each further player: more of them -- vr_arena_coop.cpp)
	const float crowd = qc::VR_ARENA_Crowd (qvr::vr_arena_coop_supplies.value);
	n = qc::VR_ARENA_SkillWhole (qc::VR_ARENA_MedkitCount (xWave) * crowd);
	// float armour = VR_ARENA_ArmourKind(xWave);
	armour = qc::VR_ARENA_ArmourKind (xWave);
	// ar_drop_health = 0;
	G->ar_drop_health = 0.0f;
	// ar_drop_armour = 0;
	G->ar_drop_armour = 0.0f;
	// ar_drop_armour_kind = 0;
	G->ar_drop_armour_kind = 0.0f;
	// ar_drop_shards = 0;
	G->ar_drop_shards = 0.0f;
	// VR_ARENA_ScatterBegin(xWave); // (the supplies' own rolls, and the map's walkable places ready)
	qc::VR_ARENA_ScatterBegin (xWave);
	// float shards = VR_ARENA_ShardCount();
	shards = qc::VR_ARENA_SkillWhole (qc::VR_ARENA_ShardCount () * crowd);
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// at = VR_ARENA_DropPlace(i);
		at = qc::VR_ARENA_DropPlace (i);
		// if(!ar_place_ok) { dprint("arena: no free place for a medkit\n"); continue; }
		if (!QI (G->ar_place_ok))
		{
			bi::dprint (qstr::arena_no_free_place_for_a);
			// if(VR_ARENA_SpawnDrop(1, at)) { ar_drop_health = ar_drop_health + 1; }
		}
		else
		{
			t0 = qc::VR_ARENA_SpawnDrop (1.0f, at).bits ();
			if (QI (t0))
			{
				G->ar_drop_health = G->ar_drop_health + 1.0f;
			}
			// }
		}
		i = i + 1.0f;
	}
	// if(armour)
	if (armour != 0.0f)
	{
		// at = VR_ARENA_DropPlace(n + 1);
		at = qc::VR_ARENA_DropPlace (n + 1.0f);
		// if(!ar_place_ok) { dprint("arena: no free place for an armour\n"); }
		if (!QI (G->ar_place_ok))
		{
			bi::dprint (qstr::arena_no_free_place_for_an);
			// else if(VR_ARENA_SpawnDrop(armour + 1, at)) { ar_drop_armour = 1; ar_drop_armour_kind = armour + 1; }
		}
		else
		{
			t0 = qc::VR_ARENA_SpawnDrop (armour + 1.0f, at).bits ();
			if (QI (t0))
			{
				G->ar_drop_armour = 1.0f;
				G->ar_drop_armour_kind = armour + 1.0f;
			}
			// for(i = 0; i < shards; i++)
		}
	}
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < shards))
			break;
		// at = VR_ARENA_DropPlace(n + 2 + i);
		at = qc::VR_ARENA_DropPlace ((n + 2.0f) + i);
		// if(!ar_place_ok) { dprint("arena: no free place for an armour shard\n"); continue; }
		if (!QI (G->ar_place_ok))
		{
			bi::dprint (qstr::arena_no_free_place_for_an_2);
			// if(VR_ARENA_SpawnDrop(4, at)) { ar_drop_shards = ar_drop_shards + 1; }
		}
		else
		{
			t0 = qc::VR_ARENA_SpawnDrop (4.0f, at).bits ();
			if (QI (t0))
			{
				G->ar_drop_shards = G->ar_drop_shards + 1.0f;
			}
			// }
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
	// ar_drop_health, ar_drop_armour_kind, ar_drop_shards, ar_sc_n, ar_sc_high));
	bi::dprint (bi::sprintf (qstr::arena_supplies_wave_g_g_medkits,
	                         xWave,
	                         G->ar_drop_health,
	                         G->ar_drop_armour_kind,
	                         G->ar_drop_shards,
	                         G->ar_sc_n,
	                         G->ar_sc_high));
	// }
}

// vr_arena.qc:2068
float VR_ARENA_CountAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountAlive);
	float n;
	int e;
	// if(ar_wave <= 0) { return 0; }
	if (G->ar_wave <= 0.0f)
	{
		return 0.0f;
	}
	// float n = 0;
	n = 0.0f;
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0) { n = n + 1; }
		if (E (e)->health > 0.0f)
		{
			n = n + 1.0f;
		}
		// e = findflags(e, ar_slot, ar_wave);
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_arena.qc:2087
void VR_ARENA_XrayMark (float xAlive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_XrayMark);
	float left, on, t0, t1;
	int e;
	// float left = ar_plan_left + xAlive;
	left = G->ar_plan_left + xAlive;
	// float on = (cvar_hget(cvarh_vr_arena_xray) != 0 && left > 0 && left <= max(cvar_hget(cvarh_vr_arena_xray_left), 0));
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_xray) != 0.0f;
	t1 = left > 0.0f;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = left <= qbi::max_ (qbi::cvar_hget (G->cvarh_vr_arena_xray_left), 0.0f);
	}
	on = t0 && t1;
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// e.vr_xray = (on && e.health > 0);
		t0 = on != 0.0f;
		if (QI (t0))
		{
			t0 = E (e)->health > 0.0f;
		}
		Ent (e).set (&qfields::vr_xray, on && t0);
		// e = findflags(e, ar_slot, ar_wave);
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// }
	// }
}

// vr_arena.qc:2102
void VR_ARENA_HuntPlayer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_HuntPlayer);
	float t0, t1;
	int p, e;
	// if(ar_wave <= 0) { return; }
	if (G->ar_wave <= 0.0f)
	{
		return;
	}
	// if(VR_PlayerAlive() == world) { return; }
	if (!qc::VR_PlayerAlive ())
	{
		return;
	}
	// entity e = findflags(world, ar_slot, ar_wave);
	e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0 && e.takedamage && e.enemy == world && e.th_run)
		t1 = E (e)->takedamage;
		t0 = (E (e)->health > 0.0f) && t1;
		if (QI (t0))
		{
			t1 = E (e)->enemy == G->world;
		}
		t0 = t0 && t1;
		if (t0 && E (e)->th_run.bits ())
		{
			// e.enemy = p; (the nearest living player)
			p = qc::VR_ARENA_PlayerNear (E (e)->origin).ofs ();
			Ent (e).set (&qfields::enemy, Ent (p));
			// e.think = FoundTarget;
			Ent (e).set (&qfields::think, G->FoundTarget);
			// e.nextthink = time + 0.1 + 0.1 * VR_ARENA_Rand();
			t0 = G->time + 0.100000001f;
			t1 = 0.100000001f * qc::VR_ARENA_Rand ();
			t0 = t0 + t1;
			Ent (e).set (&qfields::nextthink, t0);
		}
		// e = findflags(e, ar_slot, ar_wave);
		e = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
	}
	// }
	// }
}

// vr_arena.qc:2123
void VR_ARENA_MonsterDie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_MonsterDie);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float worth, t0;
	// if(!ar_mgr) { return; }
	if (!G->ar_mgr)
	{
		return;
	}
	// if(ar_wave <= 0 || self.ar_slot != ar_wave) { return; }
	if (G->ar_wave <= 0.0f || self->ar_slot != G->ar_wave)
	{
		return;
	}
	// self.ar_slot = -ar_wave;
	self.set (&qfields::ar_slot, 0.0f - G->ar_wave);
	// ar_kills = ar_kills + 1;
	G->ar_kills = G->ar_kills + 1.0f;
	// ar_wave_kills = ar_wave_kills + 1;
	G->ar_wave_kills = G->ar_wave_kills + 1.0f;
	// if(VR_ARENA_DirOn() && self.ar_cost > 0) { worth = VR_ARENA_DirWorth(self); } // (by its cost: armour, boss in it)
	t0 = qc::VR_ARENA_DirOn ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->ar_cost > 0.0f;
	}
	if (t0 && t1)
	{
		worth = qc::VR_ARENA_DirWorth (self);
		// else
		// worth = VR_ARENA_KillScore(VR_ARENA_TierOf(self.ar_tier), self.ar_tier >= AR_BOSS_MARK);
	}
	else
	{
		F (OFS_RETURN) = qc::VR_ARENA_TierOf (self->ar_tier);
		worth = qc::VR_ARENA_KillScore (F (OFS_RETURN), float (self->ar_tier >= G->FL_CLIENT_));
		// if(self.ar_armour > 0) { worth = VR_ARENA_ArmourWorth(worth, self.ar_armour); } // (an armoured foe pays more)
		if (self->ar_armour > 0.0f)
		{
			worth = qc::VR_ARENA_ArmourWorth (worth, self->ar_armour);
		}
		// ar_score = ar_score + worth;
	}
	G->ar_score = G->ar_score + worth;
	// VR_ARENA_BodyDown(self); // (its body's time: the cleanup)
	qc::VR_ARENA_BodyDown (self);
	// if(ar_mgr.think == VR_ARENA_ManagerThink && ar_mgr.nextthink > time + 0.05) { ar_mgr.nextthink = time + 0.05; }
	if (E (G->ar_mgr)->think == G->VR_ARENA_ManagerThink && E (G->ar_mgr)->nextthink > (G->time + 0.0500000007f))
	{
		G->ar_mgr.set (&qfields::nextthink, G->time + 0.0500000007f);
	}
	// }
}

// vr_arena.qc:2148
void VR_ARENA_ClearField (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ClearField);
	int e, next;
	// if(xWave <= 0) { return; }
	if (xWave <= 0.0f)
	{
		return;
	}
	// entity e = findflags(world, ar_slot, xWave);
	e = bi::findflags (G->world, fld::ar_slot, xWave).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, ar_slot, xWave);
		next = bi::findflags (Ent (e), fld::ar_slot, xWave).ofs ();
		// if(e.ar_slot == xWave)
		if (E (e)->ar_slot == xWave)
		{
			// VR_Carry_Forget(e);
			qc::VR_Carry_Forget (Ent (e));
			// remove(e);
			bi::remove (Ent (e));
		}
		// e = next;
		e = next;
	}
	// }
	// }
}

// vr_arena.qc:2173
float VR_ARENA_Held (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Held);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	int p, t0;
	// if(e.carry_player != world || e.fg_state != 0) { return TRUE; }
	t0 = QI (E (e)->carry_player != G->world);
	if (!t0)
	{
		t1 = E (e)->fg_state != 0.0f;
	}
	if (QF (t0) || t1)
	{
		return G->TRUE_;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.mainhand_held == e || p.offhand_held == e) { return TRUE; }
		t0 = QI (E (p)->mainhand_held == e);
		if (!t0)
		{
			t1 = E (p)->offhand_held == e;
		}
		if (QF (t0) || t1)
		{
			return G->TRUE_;
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_arena.qc:2187
float VR_ARENA_Spared (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Spared);
	float t0, t1;
	// if(VR_ARENA_Held(e)) { return TRUE; }
	t0 = qc::VR_ARENA_Held (e) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// return (e.vr_corpse == 1 || e.vr_corpse_dying) && time < e.ar_expire + AR_DYING_MAX;
	t1 = E (e)->vr_corpse_dying;
	t0 = (E (e)->vr_corpse == 1.0f) || t1;
	if (QI (t0))
	{
		t1 = G->time < (E (e)->ar_expire + G->MOVETYPE_BOUNCE_);
	}
	return t0 && t1;
}

// vr_arena.qc:2194
void VR_ARENA_FadeNow (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FadeNow);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	int t0;
	// e.ar_expiring = 1;
	e.set (&qfields::ar_expiring, 1.0f);
	// if(e.ar_expire <= 0 || e.ar_expire > time + AR_FADE) { e.ar_expire = time + AR_FADE; }
	t0 = QI (E (e)->ar_expire <= 0.0f);
	if (!t0)
	{
		t1 = E (e)->ar_expire > (G->time + G->TRUE_);
	}
	if (QF (t0) || t1)
	{
		e.set (&qfields::ar_expire, G->time + G->TRUE_);
	}
	// }
}

// vr_arena.qc:2200
float VR_ARENA_BodyLies (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BodyLies);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	// float(entity e) VR_ARENA_BodyLies = { return e.ar_fell > 0 && (e.ar_expire <= 0 || e.ar_expire > time + AR_FADE); }
	t0 = E (e)->ar_fell > 0.0f;
	if (QI (t0))
	{
		t1 = E (e)->ar_expire <= 0.0f || E (e)->ar_expire > (G->time + G->TRUE_);
	}
	return t0 && t1;
}

// vr_arena.qc:2204
void VR_ARENA_BodyRoom ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BodyRoom);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float most, guard, n;
	int oldest, e;
	bool t0;
	// float most = cvar_hget(cvarh_vr_arena_corpse_max);
	most = qbi::cvar_hget (G->cvarh_vr_arena_corpse_max);
	// if(most <= 0) { return; }
	if (most <= 0.0f)
	{
		return;
	}
	// for(guard = 0; guard < 64; guard++)
	guard = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(guard < 64.0f))
			break;
		// float n = 0;
		n = 0.0f;
		// entity oldest = world;
		oldest = G->world.ofs ();
		// entity e = findflags(world, ar_expiring, 1);
		e = bi::findflags (G->world, fld::ar_expiring, 1.0f).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(VR_ARENA_BodyLies(e))
			t0 = qc::VR_ARENA_BodyLies (Ent (e)) != 0.0f;
			if (t0)
			{
				// n = n + 1;
				n = n + 1.0f;
				// if(!VR_ARENA_Spared(e) && (oldest == world || e.ar_fell < oldest.ar_fell)) { oldest = e; }
				t0 = !qc::VR_ARENA_Spared (Ent (e));
				if (t0)
				{
					t1 = oldest == G->world.ofs () || E (e)->ar_fell < E (oldest)->ar_fell;
				}
				if (t0 && t1)
				{
					oldest = e;
				}
				// e = findflags(e, ar_expiring, 1);
			}
			e = bi::findflags (Ent (e), fld::ar_expiring, 1.0f).ofs ();
		}
		// }
		// if(n <= most || oldest == world) { return; }
		t1 = oldest == G->world.ofs ();
		if ((n <= most) || t1)
		{
			return;
		}
		// VR_ARENA_FadeNow(oldest);
		qc::VR_ARENA_FadeNow (Ent (oldest));
		// }
		guard = guard + 1.0f;
	}
	// }
}

// vr_arena.qc:2230
void VR_ARENA_BodyDown (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BodyDown);
	float lie;
	int t0;
	// ar_fell_n = ar_fell_n + 1;
	G->ar_fell_n = G->ar_fell_n + 1.0f;
	// e.ar_fell = ar_fell_n;
	e.set (&qfields::ar_fell, G->ar_fell_n);
	// e.ar_expiring = 1;
	e.set (&qfields::ar_expiring, 1.0f);
	// e.ar_expire = 0;
	e.set (&qfields::ar_expire, 0.0f);
	// float lie = cvar_hget(cvarh_vr_arena_corpse_fade);
	lie = qbi::cvar_hget (G->cvarh_vr_arena_corpse_fade);
	// if(lie > 0)
	if (lie > 0.0f)
	{
		// e.ar_expire = time + max(AR_FADE, lie + crandom() * min(AR_FADE_JITTER, lie * 0.25));
		F (OFS_RETURN) = qc::crandom ();
		F (OFS_PARM0) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		F (OFS_PARM1) = lie * 0.25f;
		t0 = QI (F (OFS_RETURN));
		QCPP_BUILTIN (693880, 2, 57); // min
		F (OFS_RETURN) = qbi::max_ (G->TRUE_, lie + (QF (t0) * F (OFS_RETURN)));
		e.set (&qfields::ar_expire, G->time + F (OFS_RETURN));
	}
	// VR_ARENA_BodyRoom();
	qc::VR_ARENA_BodyRoom ();
	// }
}

// vr_arena.qc:2246
void VR_ARENA_DropsExpire (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_DropsExpire);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float waves;
	int e, next, t0;
	// float waves = cvar_hget(cvarh_vr_arena_item_waves);
	waves = qbi::cvar_hget (G->cvarh_vr_arena_item_waves);
	// entity e = findflags(world, ar_drop, 3);
	e = bi::findflags (G->world, fld::ar_drop, 3.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, ar_drop, 3);
		next = bi::findflags (Ent (e), fld::ar_drop, 3.0f).ofs ();
		// if(e.model == "" && !VR_ARENA_Held(e))
		t0 = QI (QCPP_SEQ (E (e)->model, qstr::empty));
		if (t0)
		{
			t1 = !qc::VR_ARENA_Held (Ent (e));
		}
		if (QF (t0) && t1)
		{
			// VR_Carry_Forget(e);
			qc::VR_Carry_Forget (Ent (e));
			// remove(e);
			bi::remove (Ent (e));
			// else if(waves > 0 && e.ar_drop_wave <= xWave - waves)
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
				// VR_ARENA_FadeNow(e);
				qc::VR_ARENA_FadeNow (Ent (e));
			}
			// e = next;
		}
		e = next;
	}
	// }
	// }
}

// vr_arena.qc:2268
float VR_ARENA_GunMost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_GunMost);
	float most;
	bool t0;
	// if(!ar_mgr) { return -1; }
	if (!G->ar_mgr)
	{
		return -1.0f;
	}
	// float most = max(0, floor(cvar_hget(cvarh_vr_arena_gun_max)));
	most = qbi::max_ (0.0f, qbi::floor (qbi::cvar_hget (G->cvarh_vr_arena_gun_max)));
	// if(VR_ARK_Kept()) { most = most * AR_SPOILS_GUNS; }
	t0 = qc::VR_ARK_Kept () != 0.0f;
	if (t0)
	{
		most = most * G->VR_ATT_DAGGER_;
	}
	// return most;
	return most;
}

// vr_arena.qc:2279
void VR_ARENA_Leftovers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Leftovers);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	int e, next;
	// if(time >= ar_mend_next || ar_mend_next > time + 1)
	t0 = G->time >= G->ar_mend_next;
	if (!QI (t0))
	{
		t1 = G->ar_mend_next > (G->time + 1.0f);
	}
	if (t0 || t1)
	{
		// ar_mend_next = time + 0.5;
		G->ar_mend_next = G->time + 0.5f;
		// VR_EnemyWeapons_MendFades(); // (the gun cap's fades: none left half done)
		qc::VR_EnemyWeapons_MendFades ();
	}
	// entity e = findflags(world, ar_expiring, 1);
	e = bi::findflags (G->world, fld::ar_expiring, 1.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, ar_expiring, 1);
		next = bi::findflags (Ent (e), fld::ar_expiring, 1.0f).ofs ();
		// if(e.ar_fell > 0 && e.health > 0) // (up again: no body)
		t0 = E (e)->ar_fell > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// e.ar_expiring = 0;
			Ent (e).set (&qfields::ar_expiring, 0.0f);
			// e.ar_expire = 0;
			Ent (e).set (&qfields::ar_expire, 0.0f);
			// e.alpha = 0;
			Ent (e).set (&qfields::alpha, 0.0f);
			// else if(e.ar_expire > 0 && time > e.ar_expire - AR_FADE)
		}
		else
		{
			t0 = E (e)->ar_expire > 0.0f;
			if (QI (t0))
			{
				t1 = G->time > (E (e)->ar_expire - G->TRUE_);
			}
			if (t0 && t1)
			{
				// if(VR_ARENA_Spared(e))
				t0 = qc::VR_ARENA_Spared (Ent (e)) != 0.0f;
				if (QI (t0))
				{
					// if(VR_ARENA_Held(e)) { e.ar_expire = time + AR_HELD_GRACE; }
					t0 = qc::VR_ARENA_Held (Ent (e)) != 0.0f;
					if (QI (t0))
					{
						t1 = QF (QCPP_ADDRESS (e, fld::ar_expire, 693995));
						QCPP_STOREP (QI (t1), QI (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
					}
					// e.alpha = 0;
					Ent (e).set (&qfields::alpha, 0.0f);
					// else if(time >= e.ar_expire)
				}
				else if (G->time >= E (e)->ar_expire)
				{
					// VR_Carry_Forget(e);
					qc::VR_Carry_Forget (Ent (e));
					// VR_Head_StopFlies(e);
					qc::VR_Head_StopFlies (Ent (e));
					// remove(e);
					bi::remove (Ent (e));
					// else
					// e.alpha = max(0.01, e.ar_expire - time);
				}
				else
				{
					Ent (e).set (&qfields::alpha, qbi::max_ (0.00999999978f, E (e)->ar_expire - G->time));
					// e = next;
				}
			}
		}
		e = next;
	}
	// }
	// }
}

// vr_arena.qc:2324
void VR_ARENA_BossMidway ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossMidway);
	float nb, mid, len, r, j, k0, g0, t0, b0, a0, m0, t0_77510;
	// float nb = 0;
	nb = 0.0f;
	// while(nb < ar_plan_n && ar_plan_boss[nb]) { nb = nb + 1; }
	for (;;)
	{
		frame.loop ();
		t0_77510 = nb < G->ar_plan_n;
		if (QI (t0_77510))
		{
			qc::ArrayGet_ar_plan_boss (nb);
		}
		if (!(t0_77510 && F (OFS_RETURN)))
			break;
		nb = nb + 1.0f;
	}
	// if(nb <= 0 || nb >= ar_plan_n) { return; }
	if ((nb <= 0.0f) || (nb >= G->ar_plan_n))
	{
		return;
	}
	// float mid = min(max(floor(ar_plan_n / 2), ar_burst_left), ar_plan_n - nb); // (where the first of them goes)
	F (OFS_PARM0) = qbi::floor (G->ar_plan_n / 2.0f);
	F (OFS_PARM1) = G->ar_burst_left;
	QCPP_BUILTIN (694038, 2, 58); // max
	mid = qbi::min_ (F (OFS_RETURN), G->ar_plan_n - nb);
	// float len = mid + nb;
	len = mid + nb;
	// for(r = 0; r < nb; r++) // (the head [0, len) turned left by one, nb times: the bosses end at [mid, len))
	r = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r < nb))
			break;
		// float k0 = ar_plan_kind[0];
		k0 = G->ar_plan_kind[0];
		// float g0 = ar_plan_gun[0];
		g0 = G->ar_plan_gun[0];
		// float t0 = ar_plan_tier[0];
		t0 = G->ar_plan_tier[0];
		// float b0 = ar_plan_boss[0];
		b0 = G->ar_plan_boss[0];
		// float a0 = ar_plan_armour[0];
		a0 = G->ar_plan_armour[0];
		// float m0 = ar_plan_amask[0];
		m0 = G->ar_plan_amask[0];
		// for(j = 0; j + 1 < len; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!((j + 1.0f) < len))
				break;
			// ar_plan_kind[j] = ar_plan_kind[j + 1];
			qc::ArrayGet_ar_plan_kind (j + 1.0f);
			qc::ArraySet_ar_plan_kind (j, F (OFS_RETURN));
			// ar_plan_gun[j]  = ar_plan_gun[j + 1];
			qc::ArrayGet_ar_plan_gun (j + 1.0f);
			qc::ArraySet_ar_plan_gun (j, F (OFS_RETURN));
			// ar_plan_tier[j] = ar_plan_tier[j + 1];
			qc::ArrayGet_ar_plan_tier (j + 1.0f);
			qc::ArraySet_ar_plan_tier (j, F (OFS_RETURN));
			// ar_plan_boss[j] = ar_plan_boss[j + 1];
			qc::ArrayGet_ar_plan_boss (j + 1.0f);
			qc::ArraySet_ar_plan_boss (j, F (OFS_RETURN));
			// ar_plan_armour[j] = ar_plan_armour[j + 1]; // (its armour goes with it)
			qc::ArrayGet_ar_plan_armour (j + 1.0f);
			qc::ArraySet_ar_plan_armour (j, F (OFS_RETURN));
			// ar_plan_amask[j]  = ar_plan_amask[j + 1];
			qc::ArrayGet_ar_plan_amask (j + 1.0f);
			qc::ArraySet_ar_plan_amask (j, F (OFS_RETURN));
			// }
			j = j + 1.0f;
		}
		// ar_plan_kind[len - 1] = k0;
		qc::ArraySet_ar_plan_kind (len - 1.0f, k0);
		// ar_plan_gun[len - 1]  = g0;
		qc::ArraySet_ar_plan_gun (len - 1.0f, g0);
		// ar_plan_tier[len - 1] = t0;
		qc::ArraySet_ar_plan_tier (len - 1.0f, t0);
		// ar_plan_boss[len - 1] = b0;
		qc::ArraySet_ar_plan_boss (len - 1.0f, b0);
		// ar_plan_armour[len - 1] = a0;
		qc::ArraySet_ar_plan_armour (len - 1.0f, a0);
		// ar_plan_amask[len - 1]  = m0;
		qc::ArraySet_ar_plan_amask (len - 1.0f, m0);
		// }
		r = r + 1.0f;
	}
	// }
}

// vr_arena.qc:2363
float VR_ARENA_EliteAt (float xWave, float xIndex, float xChance, float xFrom)
{
	const FnFrame frame (fnum::VR_ARENA_EliteAt);
	float h, t0;
	// if(xFrom <= 0 || xWave < xFrom || xChance <= 0) { return FALSE; }
	t0 = (xFrom <= 0.0f) || (xWave < xFrom);
	if (t0 || (xChance <= 0.0f))
	{
		return 0.0f;
	}
	// float h = VR_ARENA_Mod(xWave * 977 + xIndex * 131 + 17, 30269);
	h = qc::VR_ARENA_Mod (((xWave * 977.0f) + (xIndex * 131.0f)) + 17.0f, 30269.0f);
	// h = VR_ARENA_Mod(171 * h + 7, 30269);
	h = qc::VR_ARENA_Mod ((171.0f * h) + 7.0f, 30269.0f);
	// h = VR_ARENA_Mod(171 * h + 7, 30269);
	h = qc::VR_ARENA_Mod ((171.0f * h) + 7.0f, 30269.0f);
	// h = VR_ARENA_Mod(171 * h + 7, 30269);
	h = qc::VR_ARENA_Mod ((171.0f * h) + 7.0f, 30269.0f);
	// return h / 30269 < xChance;
	return (h / 30269.0f) < xChance;
}

// vr_arena.qc:2374
float VR_ARENA_SpawnNext ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_SpawnNext);
	float i, t0, t1, t2, t3, t4;
	int m;
	// float i = ar_plan_n - ar_plan_left;
	i = G->ar_plan_n - G->ar_plan_left;
	// ar_spawn_gun2 = ar_plan_gun2[i];
	G->ar_spawn_gun2 = (qc::ArrayGet_ar_plan_gun2 (i), F (OFS_RETURN));
	// ar_spawn_infect = ar_plan_infect[i];
	G->ar_spawn_infect = (qc::ArrayGet_ar_plan_infect (i), F (OFS_RETURN));
	// entity m = VR_ARENA_SpawnMonster(ar_plan_kind[i], ar_plan_gun[i], ar_plan_tier[i], ar_plan_boss[i],
	qc::ArrayGet_ar_plan_kind (i);
	t0 = F (OFS_RETURN);
	qc::ArrayGet_ar_plan_gun (i);
	t1 = F (OFS_RETURN);
	qc::ArrayGet_ar_plan_tier (i);
	t2 = F (OFS_RETURN);
	qc::ArrayGet_ar_plan_boss (i);
	// ar_plan_armour[i], ar_plan_amask[i]);
	t3 = F (OFS_RETURN);
	qc::ArrayGet_ar_plan_armour (i);
	t4 = F (OFS_RETURN);
	qc::ArrayGet_ar_plan_amask (i);
	m = qc::VR_ARENA_SpawnMonster (t0, t1, t2, t3, t4, F (OFS_RETURN)).ofs ();
	// ar_spawn_gun2 = 0;
	G->ar_spawn_gun2 = 0.0f;
	// ar_spawn_infect = 0;
	G->ar_spawn_infect = 0.0f;
	// if(!m) { return FALSE; }
	if (!m)
	{
		return 0.0f;
	}
	// if(VR_ARENA_ArmsHumanoid(ar_plan_kind[i]) && m.vr_ag &&
	t0 = qc::VR_ARENA_ArmsHumanoid ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)));
	t0 = t0 && E (m)->vr_ag;
	if (QI (t0))
	{
		// VR_ARENA_EliteAt(ar_wave, i, cvar_hget(cvarh_vr_elite_arena_chance), cvar_hget(cvarh_vr_elite_arena_wave)))
		t1 = qbi::cvar_hget (G->cvarh_vr_elite_arena_chance);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_elite_arena_wave);
		F (OFS_RETURN) = qc::VR_ARENA_EliteAt (G->ar_wave, i, t1, F (OFS_RETURN));
	}
	if (t0 && F (OFS_RETURN))
	{
		// VR_Attr_Set(m, VR_ATTR_ELITE, TRUE); // (the later waves' elites: vr_attrs.qc)
		qc::VR_Attr_Set (Ent (m), G->VR_ATT_DAGGER_, G->TRUE_);
	}
	// m.ar_born = time;
	Ent (m).set (&qfields::ar_born, G->time);
	// if(VR_ARENA_DirOn()) { m.ar_cost = arenadirget(0, i, 8); } // (its cost: its score; the threat up)
	t0 = qc::VR_ARENA_DirOn () != 0.0f;
	if (QI (t0))
	{
		Ent (m).set (&qfields::ar_cost, bi::arenadirget (0.0f, i, 8.0f));
	}
	// ar_plan_left = ar_plan_left - 1;
	G->ar_plan_left = G->ar_plan_left - 1.0f;
	// ar_plan_live = ar_plan_live + 1;
	G->ar_plan_live = G->ar_plan_live + 1.0f;
	// ar_last_spawn = time;
	G->ar_last_spawn = G->time;
	// return TRUE;
	return G->TRUE_;
}

// vr_arena.qc:2397
float VR_ARENA_NextIsBoss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NextIsBoss);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	// float() VR_ARENA_NextIsBoss = { return ar_plan_left > 0 && ar_plan_boss[ar_plan_n - ar_plan_left] > 0; }
	t0 = G->ar_plan_left > 0.0f;
	if (QI (t0))
	{
		t1 = (qc::ArrayGet_ar_plan_boss (G->ar_plan_n - G->ar_plan_left), F (OFS_RETURN)) > 0.0f;
	}
	return t0 && t1;
}

// vr_arena.qc:2400
float VR_ARENA_NextDue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NextDue);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t0;
	// float() VR_ARENA_NextDue = { return ar_plan_left <= 0 || time >= ar_wave_at + ar_plan_at[ar_plan_n - ar_plan_left]; }
	t0 = G->ar_plan_left <= 0.0f;
	if (!QI (t0))
	{
		qc::ArrayGet_ar_plan_at (G->ar_plan_n - G->ar_plan_left);
		t1 = G->time >= (G->ar_wave_at + F (OFS_RETURN));
	}
	return t0 || t1;
}

// vr_arena.qc:2403
void VR_ARENA_WaveStart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveStart);
	float presetPool, armoured, i, t0;
	int foes, head, ternary, theme;
	qc::VR_ARENA_BringBack (); // (co-op: who fell since the last wave's clear)
	// ar_wave = ar_wave + 1;
	G->ar_wave = G->ar_wave + 1.0f;
	// VR_ARENA_Plan(ar_wave);
	qc::VR_ARENA_Plan (G->ar_wave);
	// ar_foes_left = ar_plan_n;
	G->ar_foes_left = G->ar_plan_n;
	// if(ar_run_at <= 0) { ar_run_at = time; }
	if (G->ar_run_at <= 0.0f)
	{
		G->ar_run_at = G->time;
	}
	// ar_plan_left = ar_plan_n;
	G->ar_plan_left = G->ar_plan_n;
	// ar_plan_live = 0;
	G->ar_plan_live = 0.0f;
	// ar_wave_kills = 0;
	G->ar_wave_kills = 0.0f;
	// ar_next_spawn = 0;
	G->ar_next_spawn = 0.0f;
	// ar_wave_at = time;
	G->ar_wave_at = G->time;
	// ar_used_ground = 0;
	G->ar_used_ground = 0.0f;
	// ar_used_high = 0;
	G->ar_used_high = 0.0f;
	// ar_spot_next = ar_spot_next + AR_ASIDE_MAX; // (a wave begins at another place on the map's spots)
	G->ar_spot_next = G->ar_spot_next + 5.0f;
	// ar_pool = VR_ARENA_Pool(ar_wave);
	G->ar_pool = qc::VR_ARENA_Pool (G->ar_wave);
	// if(ar_preset_n > 0)
	if (G->ar_preset_n > 0.0f)
	{
		// float presetPool = stof(arenawavesfield(VR_ARENA_PresetWave(ar_wave), -1, 1)); // (a preset's wave's own, 0: as above)
		presetPool = bi::stof (bi::arenawavesfield (qc::VR_ARENA_PresetWave (G->ar_wave), -1.0f, 1.0f));
		// if(presetPool > 0) { ar_pool = min(presetPool, AR_PLAN_MAX); }
		if (presetPool > 0.0f)
		{
			G->ar_pool = qbi::min_ (presetPool, 40.0f);
		}
		// ar_burst_left = min(VR_ARENA_Opt_Burst(), ar_pool);
	}
	F (OFS_PARM0) = qc::VR_ARENA_Opt_Burst ();
	F (OFS_PARM1) = G->ar_pool;
	QCPP_BUILTIN (694278, 2, 57); // min
	G->ar_burst_left = F (OFS_RETURN);
	// ar_gap_from = 0;
	G->ar_gap_from = 0.0f;
	// ar_last_spawn = time;
	G->ar_last_spawn = G->time;
	// ar_wave_peak = 0;
	G->ar_wave_peak = 0.0f;
	// ar_gap_lo = 0;
	G->ar_gap_lo = 0.0f;
	// ar_gap_hi = 0;
	G->ar_gap_hi = 0.0f;
	// ar_gap_n = 0;
	G->ar_gap_n = 0.0f;
	// if(VR_ARENA_DirOn()) { VR_ARENA_DirWaveStart(); } // (its own order and cadence: vr_arena_director.qc)
	t0 = qc::VR_ARENA_DirOn () != 0.0f;
	if (QI (t0))
	{
		qc::VR_ARENA_DirWaveStart ();
		// else if(ar_preset_n <= 0) { VR_ARENA_BossMidway(); } // (a preset's come in the order it has them)
	}
	else if (G->ar_preset_n <= 0.0f)
	{
		qc::VR_ARENA_BossMidway ();
	}
	// float armoured = 0;
	armoured = 0.0f;
	// for(i = 0; i < ar_plan_n; i++) { if(ar_plan_armour[i] > 0) { armoured = armoured + 1; } }
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->ar_plan_n))
			break;
		t0 = (qc::ArrayGet_ar_plan_armour (i), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			armoured = armoured + 1.0f;
		}
		i = i + 1.0f;
	}
	// string foes = sprintf("%g foes", ar_plan_n);
	foes = bi::sprintf (qstr::g_foes, G->ar_plan_n).id ();
	// if(armoured > 0) { foes = sprintf("%g foes, %g in armour", ar_plan_n, armoured); }
	if (armoured > 0.0f)
	{
		foes = bi::sprintf (qstr::g_foes_g_in_armour, G->ar_plan_n, armoured).id ();
	}
	// string head = VR_ARENA_IsBossWave(ar_wave) ? sprintf("WAVE %g - BOSS WAVE", ar_wave) : sprintf("WAVE %g", ar_wave);
	t0 = qc::VR_ARENA_IsBossWave (G->ar_wave) != 0.0f;
	if (QI (t0))
	{
		t0 = bi::sprintf (qstr::wave_g_boss_wave, G->ar_wave).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = bi::sprintf (qstr::wave_g, G->ar_wave).id ();
	}
	head = ternary;
	// string theme = VR_ARENA_DirTheme(ar_wave);
	theme = qc::VR_ARENA_DirTheme (G->ar_wave).id ();
	// if(theme != "") { head = sprintf("%s\n%s", head, theme); }
	if (QI (QCPP_SNE (theme, qstr::empty)))
	{
		head = bi::sprintf (qstr::s_nl_s, head, theme).id ();
	}
	// VR_ARENA_PrintAll(sprintf("%s\n\n%s\nscore %g\n", head, foes, ar_score));
	qc::VR_ARENA_PrintAll (Str (QI (bi::sprintf (qstr::s_nl_nl_s_nl_score, head, foes, G->ar_score).bits ())));
	// ar_pool, armoured, ar_trickle_n));
	bi::dprint (
	    bi::sprintf (qstr::arena_wave_g_score_g_alive, G->ar_wave, G->ar_score, G->ar_plan_n, G->ar_pool, armoured, G->ar_trickle_n));
	// ar_count_at = 0;
	G->ar_count_at = 0.0f;
	// self.think = VR_ARENA_ManagerThink;
	self.set (&qfields::think, G->VR_ARENA_ManagerThink);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// }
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
	// ar_rest_at = time;
	G->ar_rest_at = G->time;
	// ar_count_at = 0;
	G->ar_count_at = 0.0f;
	// self.think = VR_ARENA_CountStart;
	self.set (&qfields::think, G->VR_ARENA_CountStart);
	// self.nextthink = time + xRest;
	self.set (&qfields::nextthink, G->time + xRest);
	// }
}

// vr_arena.qc:2466
void VR_ARENA_WaveClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_WaveClear);
	float w, rest, ternary_77503, t0, t1;
	int supplies, ternary;
	// float w = ar_wave;
	w = G->ar_wave;
	// ar_score = ar_score + VR_ARENA_WaveBonus(w);
	F (OFS_RETURN) = qc::VR_ARENA_WaveBonus (w);
	G->ar_score = G->ar_score + F (OFS_RETURN);
	// VR_ARENA_DropsExpire(w); // (the earlier clears' drops still lying there: vr_arena_item_waves)
	qc::VR_ARENA_DropsExpire (w);
	// VR_ARENA_Drops(w);
	qc::VR_ARENA_Drops (w);
	// float rest = VR_ARENA_RestTime();
	rest = qc::VR_ARENA_RestTime ();
	// string supplies = VR_ARENA_SupplyLine(); // (what the clear dropped: "" nothing)
	supplies = qc::VR_ARENA_SupplyLine ().id ();
	// VR_ARENA_DirClearLine(), supplies != "" ? sprintf("\n%s\n", supplies) : ""), max(AR_SAY, rest));
	I (OFS_RETURN) = qc::VR_ARENA_DirClearLine ().id ();
	t1 = F (OFS_RETURN);
	if (QI (QCPP_SNE (supplies, qstr::empty)))
	{
		t0 = bi::sprintf (qstr::nl_s_nl, supplies).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::sprintf (qstr::wave_g_clear_nl_nl_g, w, G->ar_wave_kills, G->ar_score, t1, ternary);
	t0 = F (OFS_RETURN);
	qc::VR_ARENA_ShowAll (Str (QI (t0)), qbi::max_ (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, rest));
	// ar_drop_health, ar_drop_armour, ar_drop_shards, ar_score));
	bi::dprint (bi::sprintf (qstr::arena_wave_g_clear_kills_g,
	                         w,
	                         G->ar_wave_kills,
	                         G->ar_drop_health,
	                         G->ar_drop_armour,
	                         G->ar_drop_shards,
	                         G->ar_score));
	// VR_ARENA_RestBegin(rest);
	qc::VR_ARENA_RestBegin (game::self (), rest);
	// VR_ARK_WaveDone(w);
	qc::VR_ARK_WaveDone (w);
	// ar_supply_say = supplies != "" ? 2 : 0; // (2: to look whether the cards came up over it)
	if (QI (QCPP_SNE (supplies, qstr::empty)))
	{
		ternary_77503 = 2.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	G->ar_supply_say = ternary_77503;
	qc::VR_ARENA_BringBack (); // (co-op: who fell in this wave)
	// }
}

// vr_arena.qc:2496
void VR_ARENA_CountSound (float xLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountSound);
	float pitch;
	int s, p;
	// string s = AR_BEEP_TICK;
	s = G->AR_BEEP_TICK_;
	// float pitch = 100;
	pitch = 100.0f;
	// if(xLeft <= 0) { s = AR_BEEP_GO; pitch = 80; }
	if (xLeft <= 0.0f)
	{
		s = G->AR_BEEP_GO_;
		pitch = 80.0f;
		// else if(xLeft <= 3) { pitch = 150 - 10 * xLeft; } // (3 2 1: 120 130 140)
	}
	else if (xLeft <= 3.0f)
	{
		pitch = 150.0f - (10.0f * xLeft);
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p) { sound_pitch(p, CHAN_AUTO, s, ..., ATTN_NONE, pitch); p = VR_NextPlayer(p); }
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		qc::sound_pitch (Ent (p),
		                 G->cVR_OffHand,
		                 Str (s),
		                 qvr::ownvolume::countdownSent,
		                 G->cVR_OffHand + qvr::ownvolume::mark,
		                 pitch);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// ar_count_sounds = ar_count_sounds + 1;
	G->ar_count_sounds = G->ar_count_sounds + 1.0f;
	// dprint(sprintf("arena: countdown sound %s at %g%% (%g left)\n", s, pitch, xLeft));
	bi::dprint (bi::sprintf (qstr::arena_countdown_sound_s_at_g, s, pitch, xLeft));
	// }
}

// vr_arena.qc:2511
Str VR_ARENA_BossName (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_BossName);
	float k, t0;
	int bn, ternary;
	// if(!VR_ARENA_IsBossWave(xWave)) { return ""; }
	t0 = qc::VR_ARENA_IsBossWave (xWave);
	if (!QI (t0))
	{
		return qstr::empty;
	}
	// if(ar_preset_n > 0) { return VR_ARENA_PresetBossName(xWave); }
	if (G->ar_preset_n > 0.0f)
	{
		return qc::VR_ARENA_PresetBossName (xWave);
	}
	// if(VR_ARENA_DirOn())
	t0 = qc::VR_ARENA_DirOn () != 0.0f;
	if (QI (t0))
	{
		// arenadirplan(xWave);
		qc::VR_ARENA_DirAsk (xWave);
		// string bn = arenadirname(1, 0);
		bn = bi::arenadirname (1.0f, 0.0f).id ();
		// return VR_ARENA_BossTwice() ? sprintf("%s, twice", bn) : bn;
		t0 = qc::VR_ARENA_BossTwice () != 0.0f;
		if (QI (t0))
		{
			t0 = bi::sprintf (qstr::s_twice, bn).bits ();
			ternary = QI (t0);
			return Str (ternary);
		}
		ternary = bn;
		return Str (ternary);
	}
	// float k = VR_ARENA_BossKind(xWave);
	k = qc::VR_ARENA_BossKind (xWave);
	// if(VR_ARENA_BossTwice())
	t0 = qc::VR_ARENA_BossTwice () != 0.0f;
	if (QI (t0))
	{
		// if(k == AR_SP_ENFORCER) { return "two enforcers"; }
		if (k == G->TRUE_)
		{
			return qstr::two_enforcers;
		}
		// if(k == AR_SP_OGRE) { return "two ogres"; }
		if (k == G->AID_LAVA_NAILS_)
		{
			return qstr::two_ogres;
		}
		// return "two death knights";
		return qstr::two_death_knights;
	}
	// if(k == AR_SP_ENFORCER) { return "an enforcer"; }
	if (k == G->TRUE_)
	{
		return qstr::an_enforcer;
	}
	// if(k == AR_SP_OGRE) { return "an ogre"; }
	if (k == G->AID_LAVA_NAILS_)
	{
		return qstr::an_ogre;
	}
	// return "a death knight";
	return qstr::a_death_knight;
}

// vr_arena.qc:2534
void VR_ARENA_CountThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountThink);
	float w, t0;
	int boss, theme;
	// if(ar_count <= 0)
	if (G->ar_count <= 0.0f)
	{
		// if(VR_ARENA_Opt_Countdown() > 0) { VR_ARENA_CountSound(0); }
		t0 = qc::VR_ARENA_Opt_Countdown () > 0.0f;
		if (QI (t0))
		{
			qc::VR_ARENA_CountSound (0.0f);
		}
		// VR_ARENA_WaveStart();
		qc::VR_ARENA_WaveStart (self);
		// return;
		return;
	}
	// float w = ar_wave + 1;
	w = G->ar_wave + 1.0f;
	// string boss = VR_ARENA_BossName(w);
	boss = qc::VR_ARENA_BossName (w).id ();
	// string theme = VR_ARENA_DirTheme(w); // (the budget director's theme word: "" none)
	theme = qc::VR_ARENA_DirTheme (w).id ();
	// if(theme != "") { theme = sprintf("%s\n", theme); }
	if (QI (QCPP_SNE (theme, qstr::empty)))
	{
		theme = bi::sprintf (qstr::s_nl, theme).id ();
	}
	// if(boss != "") { VR_ARENA_ShowAll(sprintf("BOSS WAVE %g in %g...\n\n%s\n%s", w, ar_count, boss, theme), 1.2); }
	if (QI (QCPP_SNE (boss, qstr::empty)))
	{
		qc::VR_ARENA_ShowAll (Str (QI (bi::sprintf (qstr::boss_wave_g_in_g_nl, w, G->ar_count, boss, theme).bits ())),
		                      1.20000005f);
		// else { VR_ARENA_ShowAll(sprintf("Wave %g in %g...\n\n%s", w, ar_count, theme), 1.2); }
	}
	else
	{
		qc::VR_ARENA_ShowAll (Str (QI (bi::sprintf (qstr::wave_g_in_g_nl_nl, w, G->ar_count, theme).bits ())), 1.20000005f);
		// dprint(sprintf("arena: countdown wave %g %g at %g\n", w, ar_count, time - ar_count_at));
	}
	bi::dprint (bi::sprintf (qstr::arena_countdown_wave_g_g_at, w, G->ar_count, G->time - G->ar_count_at));
	// VR_ARENA_CountSound(ar_count);
	qc::VR_ARENA_CountSound (G->ar_count);
	// ar_count = ar_count - 1;
	G->ar_count = G->ar_count - 1.0f;
	// ar_count_said = ar_count_said + 1;
	G->ar_count_said = G->ar_count_said + 1.0f;
	// self.think = VR_ARENA_CountThink;
	self.set (&qfields::think, G->VR_ARENA_CountThink);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// }
}

// vr_arena.qc:2560
float VR_ARENA_Between ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Between);
	int t1 = I (87669); // (read before written on a path: the VM's slot)
	int t0;
	// return ar_mgr.think == VR_ARENA_CountStart || ar_mgr.think == VR_ARENA_CountThink ||
	t0 = QI (E (G->ar_mgr)->think == G->VR_ARENA_CountStart);
	if (!t0)
	{
		t1 = QI (E (G->ar_mgr)->think == G->VR_ARENA_CountThink);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// ar_mgr.think == VR_ARENA_WaveStart || ar_mgr.think == VR_ARK_HoldThink;
		t1 = QI (E (G->ar_mgr)->think == G->VR_ARENA_WaveStart);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (G->ar_mgr)->think == G->VR_ARK_HoldThink);
	}
	return QF (t0) || QF (t1);
}

// vr_arena.qc:2566
void VR_ARENA_CountStart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_CountStart);
	float t0;
	// if(ar_preset_n > 0 && ar_preset_after == AR_AFTER_END && ar_wave >= ar_preset_n)
	t0 = (G->ar_preset_n > 0.0f) && (G->ar_preset_after == G->cVR_OffHand);
	if (t0 && (G->ar_wave >= G->ar_preset_n))
	{
		// ar_preset_over = 1;
		G->ar_preset_over = 1.0f;
		// VR_ARENA_ShowAll(sprintf("ARENA CLEARED\n\n%g waves\nscore %g\n", ar_wave, ar_score), 12);
		qc::VR_ARENA_ShowAll (Str (QI (bi::sprintf (qstr::arena_cleared_nl_nl_g_waves, G->ar_wave, G->ar_score).bits ())),
		                      12.0f);
		// dprint(sprintf("arena: preset over after wave %g score %g\n", ar_wave, ar_score));
		bi::dprint (bi::sprintf (qstr::arena_preset_over_after_wave_g, G->ar_wave, G->ar_score));
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
		// self.nextthink = 0;
		self.set (&qfields::nextthink, 0.0f);
		// return;
		return;
	}
	// ar_count = VR_ARENA_Opt_Countdown();
	G->ar_count = qc::VR_ARENA_Opt_Countdown ();
	// ar_count_said = 0;
	G->ar_count_said = 0.0f;
	// ar_count_at = time;
	G->ar_count_at = G->time;
	// dprint(sprintf("arena: rest over wave %g after %g\n", ar_wave + 1, time - ar_rest_at));
	bi::dprint (bi::sprintf (qstr::arena_rest_over_wave_g_after, G->ar_wave + 1.0f, G->time - G->ar_rest_at));
	// VR_ARENA_CountThink();
	qc::VR_ARENA_CountThink (self);
	// }
}

// vr_arena.qc:2585
void VR_ARENA_ManagerThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_ManagerThink);
	float alive, boss, gap, t0;
	int t1 = I (87669); // (read before written on a path: the VM's slot)
	// float alive = VR_ARENA_CountAlive();
	alive = qc::VR_ARENA_CountAlive ();
	// ar_foes_left = ar_plan_left + alive;
	G->ar_foes_left = G->ar_plan_left + alive;
	// if(alive > ar_alive_peak) { ar_alive_peak = alive; }
	if (alive > G->ar_alive_peak)
	{
		G->ar_alive_peak = alive;
	}
	// if(!VR_ARENA_AnyPlayerUp())
	t0 = qc::VR_ARENA_AnyPlayerUp ();
	if (!QI (t0))
	{
		// ar_down = 1;
		G->ar_down = 1.0f;
		// ar_fallen = VR_Player();
		G->ar_fallen = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(ar_fallen) { VR_ARENA_ShowAll(sprintf("YOU FELL AT WAVE %g\n\nscore %g\n", ar_wave, ar_score), 9); }
		if (G->ar_fallen)
		{
			bi::sprintf (qstr::you_fell_at_wave_g_nl, G->ar_wave, G->ar_score);
			qc::VR_ARENA_ShowAll (Str (QI (F (OFS_RETURN))), 9.0f);
		}
		// dprint(sprintf("arena: fell wave %g score %g\n", ar_wave, ar_score));
		bi::dprint (bi::sprintf (qstr::arena_fell_wave_g_score_g, G->ar_wave, G->ar_score));
		// self.think = VR_ARENA_RestartThink;
		game::self ().set (&qfields::think, G->VR_ARENA_RestartThink);
		// self.nextthink = time + 10;
		game::self ().set (&qfields::nextthink, G->time + 10.0f);
		// return;
		return;
	}
	// if(VR_ARENA_DirOn()) { alive = VR_ARENA_DirCadence(alive); }
	t0 = qc::VR_ARENA_DirOn () != 0.0f;
	if (QI (t0))
	{
		alive = qc::VR_ARENA_DirCadence (alive);
		// else {
		// while(ar_burst_left > 0 && ar_plan_left > 0 && alive < ar_pool && !VR_ARENA_NextIsBoss() && VR_ARENA_NextDue())
	}
	else
	{
		for (;;)
		{
			frame.loop ();
			t0 = (G->ar_burst_left > 0.0f) && (G->ar_plan_left > 0.0f);
			t1 = QI (alive < G->ar_pool);
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (!qc::VR_ARENA_NextIsBoss ());
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_ARENA_NextDue ();
			}
			if (!(t0 && F (OFS_RETURN)))
				break;
			// if(!VR_ARENA_SpawnNext()) { break; } // (held back: the next beat tries again)
			t0 = qc::VR_ARENA_SpawnNext ();
			if (!QI (t0))
			{
				break;
			}
			// ar_burst_left = ar_burst_left - 1;
			G->ar_burst_left = G->ar_burst_left - 1.0f;
			// alive = alive + 1;
			alive = alive + 1.0f;
		}
		// }
		// if(ar_burst_left > 0 && VR_ARENA_NextIsBoss()) { ar_burst_left = 0; } // (a thin wave: its boss ends the burst)
		if (G->ar_burst_left > 0.0f && qc::VR_ARENA_NextIsBoss ())
		{
			G->ar_burst_left = 0.0f;
		}
		// if(ar_burst_left <= 0 && ar_plan_left > 0 && alive < ar_pool && VR_ARENA_NextDue())
		t0 = (G->ar_burst_left <= 0.0f) && (G->ar_plan_left > 0.0f);
		t1 = QI (alive < G->ar_pool);
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_ARENA_NextDue ();
		}
		if (t0 && F (OFS_RETURN))
		{
			// if(ar_gap_from <= 0)
			if (G->ar_gap_from <= 0.0f)
			{
				// ar_gap_from = time;
				G->ar_gap_from = G->time;
				// if(VR_ARENA_NextIsBoss())
				t0 = qc::VR_ARENA_NextIsBoss () != 0.0f;
				if (QI (t0))
				{
					// ar_next_spawn = time + AR_BOSS_WARN;
					G->ar_next_spawn = G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
					// VR_ARENA_ShowAll(sprintf("A BOSS IS COMING\n\n%s\n", VR_ARENA_BossName(ar_wave)), AR_BOSS_WARN);
					I (OFS_RETURN) = qc::VR_ARENA_BossName (G->ar_wave).id ();
					F (OFS_PARM0) = bi::sprintf (qstr::a_boss_is_coming_nl_nl, F (OFS_RETURN)).bits ();
					F (OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
					QCPP_CALL (694741, 2, qct::VR_ARENA_ShowAll);
					// else
					// ar_next_spawn = time + VR_ARENA_SpawnGap();
				}
				else
				{
					F (OFS_RETURN) = qc::VR_ARENA_SpawnGap ();
					G->ar_next_spawn = G->time + F (OFS_RETURN);
					// else if(time >= ar_next_spawn)
				}
			}
			else if (G->time >= G->ar_next_spawn)
			{
				// float boss = VR_ARENA_NextIsBoss();
				boss = qc::VR_ARENA_NextIsBoss ();
				// if(VR_ARENA_SpawnNext())
				t0 = qc::VR_ARENA_SpawnNext () != 0.0f;
				if (QI (t0))
				{
					// alive = alive + 1;
					alive = alive + 1.0f;
					// if(!boss)
					if (!QI (boss))
					{
						// float gap = time - ar_gap_from;
						gap = G->time - G->ar_gap_from;
						// if(ar_gap_n == 0 || gap < ar_gap_lo) { ar_gap_lo = gap; }
						if ((G->ar_gap_n == 0.0f) || (gap < G->ar_gap_lo))
						{
							G->ar_gap_lo = gap;
						}
						// if(ar_gap_n == 0 || gap > ar_gap_hi) { ar_gap_hi = gap; }
						t1 = QI (gap > G->ar_gap_hi);
						if ((G->ar_gap_n == 0.0f) || QF (t1))
						{
							G->ar_gap_hi = gap;
						}
						// ar_gap_n = ar_gap_n + 1;
						G->ar_gap_n = G->ar_gap_n + 1.0f;
					}
					// ar_gap_from = 0;
					G->ar_gap_from = 0.0f;
					// else
					// ar_next_spawn = time + AR_TICK; // (held back: tried again a beat later, the gap still running)
				}
				else
				{
					G->ar_next_spawn = G->time + G->cVR_Forcegrab_AfterFoe;
					// if(alive > ar_wave_peak) { ar_wave_peak = alive; }
				}
			}
		}
	}
	if (alive > G->ar_wave_peak)
	{
		G->ar_wave_peak = alive;
	}
	// if(alive > ar_alive_peak) { ar_alive_peak = alive; }
	if (alive > G->ar_alive_peak)
	{
		G->ar_alive_peak = alive;
	}
	// if(ar_plan_left == 0 && VR_ARENA_CountAlive() == 0)
	t0 = G->ar_plan_left == 0.0f;
	if (QI (t0))
	{
		t1 = QI (qc::VR_ARENA_CountAlive () == 0.0f);
	}
	if (t0 && QF (t1))
	{
		// VR_ARENA_WaveClear();
		qc::VR_ARENA_WaveClear ();
		// return;
		return;
	}
	// VR_ARENA_HuntPlayer(); // (a wave foe that has come to and has not spotted anyone: it comes at you)
	qc::VR_ARENA_HuntPlayer ();
	// VR_ARENA_XrayMark(alive); // (the wave's last few: seen through walls)
	qc::VR_ARENA_XrayMark (alive);
	// if(time - max(ar_wave_at, ar_last_spawn) > AR_STALL)
	if ((G->time - qbi::max_ (G->ar_wave_at, G->ar_last_spawn)) > G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// dprint(sprintf("arena: wave %g stalled alive %g\n", ar_wave, VR_ARENA_CountAlive()));
		F (OFS_RETURN) = qc::VR_ARENA_CountAlive ();
		bi::dprint (bi::sprintf (qstr::arena_wave_g_stalled_alive_g, G->ar_wave, F (OFS_RETURN)));
		// VR_ARENA_ClearField(ar_wave);
		qc::VR_ARENA_ClearField (G->ar_wave);
		// VR_ARENA_WaveClear();
		qc::VR_ARENA_WaveClear ();
		// return;
		return;
	}
	// self.nextthink = time + AR_TICK;
	game::self ().set (&qfields::nextthink, G->time + G->cVR_Forcegrab_AfterFoe);
	// if(ar_gap_from > 0 && ar_next_spawn > time && ar_next_spawn < self.nextthink) { self.nextthink = ar_next_spawn; }
	t1 = QI (G->ar_next_spawn > G->time);
	t0 = (G->ar_gap_from > 0.0f) && QF (t1);
	if (QI (t0))
	{
		t1 = QI (G->ar_next_spawn < E (G->self)->nextthink);
	}
	if (t0 && QF (t1))
	{
		game::self ().set (&qfields::nextthink, G->ar_next_spawn);
	}
	// }
}

// vr_arena.qc:2679
void VR_ARENA_RestartThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_RestartThink);
	// ar_down = 0;
	G->ar_down = 0.0f;
	// serverflags = ar_serverflags0;
	G->serverflags = G->ar_serverflags0;
	// localcmd("restart fresh\n");
	bi::localcmd (qstr::restart_fresh_nl);
	// }
}

// vr_arena.qc:2690 (one player's: their weapons and ammo)
void VR_ARENA_StripPlayer (Ent p)
{
	QCPP_VM ();
	float wid;
	// for(wid = WID_FIST + 1; wid <= WID_LAST; wid++)
	wid = 1.0f;
	for (;;)
	{
		if (!(wid <= 31.0f))
			break;
		// VR_Trailer_TakeWeapon(p, wid);
		qc::VR_Trailer_TakeWeapon (p, wid);
		// }
		wid = wid + 1.0f;
	}
	// p.ammo_shells = 0;
	p.set (&qfields::ammo_shells, 0.0f);
	// p.ammo_nails = 0;
	p.set (&qfields::ammo_nails, 0.0f);
	// p.ammo_rockets = 0;
	p.set (&qfields::ammo_rockets, 0.0f);
	// p.ammo_cells = 0;
	p.set (&qfields::ammo_cells, 0.0f);
	// p.ammo_lava_nails = 0;
	p.set (&qfields::ammo_lava_nails, 0.0f);
	// p.ammo_multi_rockets = 0;
	p.set (&qfields::ammo_multi_rockets, 0.0f);
	// p.ammo_plasma = 0;
	p.set (&qfields::ammo_plasma, 0.0f);
	// p.currentammo = 0;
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
	float t0, t1, t2, t3, t4;
	// if(!VR_ARENA_On()) { return; }
	t0 = qc::VR_ARENA_On ();
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch) { return; } // (the arena is one player's run up the ladder)
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	// ar_mgr = spawn();
	G->ar_mgr = Ent (bi::spawn ().ofs ());
	// ar_mgr.classname = "vr_arena_manager";
	G->ar_mgr.set (&qfields::classname, qstr::vr_arena_manager);
	// ar_mgr.origin = world.origin;
	G->ar_mgr.set (&qfields::origin, E (G->world)->origin);
	// ar_serverflags0 = serverflags;
	G->ar_serverflags0 = G->serverflags;
	// ar_wave = 0;
	G->ar_wave = 0.0f;
	// ar_foes_left = 0;
	G->ar_foes_left = 0.0f;
	// ar_run_at = 0;
	G->ar_run_at = 0.0f;
	// ar_run_end = 0;
	G->ar_run_end = 0.0f;
	// ar_score = 0;
	G->ar_score = 0.0f;
	// ar_kills = 0;
	G->ar_kills = 0.0f;
	// ar_wave_kills = 0;
	G->ar_wave_kills = 0.0f;
	// ar_plan_n = 0;
	G->ar_plan_n = 0.0f;
	// ar_plan_left = 0;
	G->ar_plan_left = 0.0f;
	// ar_plan_live = 0;
	G->ar_plan_live = 0.0f;
	// ar_alive_peak = 0;
	G->ar_alive_peak = 0.0f;
	// ar_drop_health = 0;
	G->ar_drop_health = 0.0f;
	// ar_drop_armour = 0;
	G->ar_drop_armour = 0.0f;
	// ar_spot_next = 0;
	G->ar_spot_next = 0.0f;
	// ar_item_next = 0;
	G->ar_item_next = 0.0f;
	// ar_used_ground = 0;
	G->ar_used_ground = 0.0f;
	// ar_used_high = 0;
	G->ar_used_high = 0.0f;
	// ar_stripped = 0;
	G->ar_stripped = 0.0f;
	// ar_down = 0;
	G->ar_down = 0.0f;
	// ar_fell_n = 0;
	G->ar_fell_n = 0.0f;
	// ar_pool = 0;
	G->ar_pool = 0.0f;
	// ar_burst_left = 0;
	G->ar_burst_left = 0.0f;
	// ar_gap_from = 0;
	G->ar_gap_from = 0.0f;
	// ar_last_spawn = 0;
	G->ar_last_spawn = 0.0f;
	// ar_wave_peak = 0;
	G->ar_wave_peak = 0.0f;
	// MGH_PrecacheMonsters(); // (vr_mg_horde.qc: the models and sounds of the monsters the waves bring)
	qc::MGH_PrecacheMonsters ();
	qc::VR_AM_Row (armed::ogre);
	bi::precache_model (G->vr_am_model); // (the waves' ogres are armed ones)
	// ar_preset_over = 0;
	G->ar_preset_over = 0.0f;
	// ar_preset_n = arenawavesload(VR_ARENA_SkillLevel());
	G->ar_preset_n = bi::arenawavesload (qc::VR_ARENA_SkillLevel ());
	// if(ar_preset_n > 0) { VR_ARENA_PresetCheck(); }
	if (G->ar_preset_n > 0.0f)
	{
		qc::VR_ARENA_PresetCheck ();
	}
	// VR_ARENA_DirStart(); // (vr_arena_director 1, no preset: the budget director's waves)
	qc::VR_ARENA_DirStart ();
	// ar_shard_mg3 = (VR_Has("progs/armorshard.mdl") || VR_Has("owned/mg3/progs/armorshard.mdl"));
	t0 = qc::VR_Has (qstr::progs_armorshard_mdl);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Has (qstr::owned_mg3_progs_armorshard_mdl);
	}
	G->ar_shard_mg3 = t0 || F (OFS_RETURN);
	// if(VR_Has("progs/armorshard.mdl")) { precache_model("progs/armorshard.mdl"); }
	t0 = qc::VR_Has (qstr::progs_armorshard_mdl) != 0.0f;
	if (QI (t0))
	{
		bi::precache_model (qstr::progs_armorshard_mdl);
		// else if(ar_shard_mg3) { precache_model("owned/mg3/progs/armorshard.mdl"); }
	}
	else if (G->ar_shard_mg3 != 0.0f)
	{
		bi::precache_model (qstr::owned_mg3_progs_armorshard_mdl);
	}
	// precache_model("progs/armor.mdl");
	bi::precache_model (qstr::progs_armor_mdl);
	// precache_sound("items/armor1.wav");
	bi::precache_sound (qstr::items_armor1_wav);
	// precache_sound(AR_BEEP_TICK);
	bi::precache_sound (Str (G->AR_BEEP_TICK_));
	// precache_sound(AR_BEEP_GO);
	bi::precache_sound (Str (G->AR_BEEP_GO_));
	// ar_drop_shards = 0;
	G->ar_drop_shards = 0.0f;
	// ar_drop_armour_kind = 0;
	G->ar_drop_armour_kind = 0.0f;
	// ar_supply_say = 0;
	G->ar_supply_say = 0.0f;
	// ar_count_sounds = 0;
	G->ar_count_sounds = 0.0f;
	// VR_ARENA_SupplyReset();
	qc::VR_ARENA_SupplyReset ();
	// ar_count = 0;
	G->ar_count = 0.0f;
	// ar_count_at = 0;
	G->ar_count_at = 0.0f;
	// entity oself = self;
	// self = ar_mgr;
	{
		const SelfScope selfScope (G->ar_mgr);
		// VR_ARENA_RestBegin(max(1, VR_ARENA_RestTime()));
		qc::VR_ARENA_RestBegin (game::self (), qbi::max_ (1.0f, qc::VR_ARENA_RestTime ()));
		// self = oself;
	}
	// VR_ARENA_SkillLevel(), VR_ARENA_SkillName(VR_ARENA_SkillLevel()), cvar_hget(cvarh_vr_arena_skill_impact),
	t0 = qc::VR_ARENA_SkillLevel ();
	t1 = qc::VR_ARENA_SkillName (qc::VR_ARENA_SkillLevel ()).bits ();
	// VR_ARENA_FieldCap(), VR_ARENA_BossEvery(), cvar_hget(cvarh_vr_arena_seed)));
	t2 = qbi::cvar_hget (G->cvarh_vr_arena_skill_impact);
	t3 = qc::VR_ARENA_FieldCap ();
	t4 = qc::VR_ARENA_BossEvery ();
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_seed);
	bi::dprint (bi::sprintf (qstr::arena_s_on_skill_g_s, G->mapname, t0, t1, t2, t3, t4, F (OFS_RETURN)));
	// dprint(sprintf("arena: pool %g at wave 1, wave size %g\n", VR_ARENA_Pool(1), VR_ARENA_Opt_WaveSize()));
	t0 = qc::VR_ARENA_Pool (1.0f);
	bi::dprint (bi::sprintf (qstr::arena_pool_g_at_wave_1, t0, qc::VR_ARENA_Opt_WaveSize ()));
	// }
}

// vr_arena.qc:2792
void VR_ARENA_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_Frame);
	float t0;
	int p;
	// if(!ar_mgr) { return; }
	if (!G->ar_mgr)
	{
		return;
	}
	// if(cvar_hget(cvarh_vr_arena_goto) >= 1) // (Debug > Automation: a wave jumped to; the benchmarks' arena mid-wave)
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_goto) >= 1.0f;
	if (QI (t0))
	{
		// VR_ARENA_FastForward(floor(cvar_hget(cvarh_vr_arena_goto)));
		qc::VR_ARENA_FastForward (qbi::floor (qbi::cvar_hget (G->cvarh_vr_arena_goto)));
		// cvar_set("vr_arena_goto", "0");
		bi::cvar_set (qstr::vr_arena_goto, qstr::n0);
	}
	// if(!ar_stripped)
	if (!QI (G->ar_stripped))
	{
		// entity p = VR_Player();
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// if(!p) { return; } // (its clients are not in yet)
		if (!p)
		{
			return;
		}
		// ar_stripped = 1;
		G->ar_stripped = 1.0f;
		// VR_ARENA_StripPlayers();
		qc::VR_ARENA_StripPlayers ();
		// VR_ARENA_SkillName(VR_ARENA_SkillLevel())), max(AR_SAY, ar_mgr.nextthink - time));
		I (OFS_RETURN) = qc::VR_ARENA_SkillName (qc::VR_ARENA_SkillLevel ()).id ();
		bi::sprintf (qstr::survival_arena_nl_nl_s_you, F (OFS_RETURN));
		F (OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		F (OFS_PARM1) = E (G->ar_mgr)->nextthink - G->time;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (695026, 2, 58); // max
		qc::VR_ARENA_ShowAll (Str (QI (t0)), F (OFS_RETURN));
	}
	// VR_ARK_Frame(); // QVR: the perks that have to keep their word (vr_arena_perks.qc)
	qc::VR_ARK_Frame ();
	// VR_ARENA_SupplyFrame(); // QVR: the map's walkable places found; a supplies line said again after the perk cards
	qc::VR_ARENA_SupplyFrame ();
	// VR_ARENA_Leftovers(); // (the cleanup: bodies and drops whose time has come fade out)
	qc::VR_ARENA_Leftovers ();
	// VR_ARENA_BannerFrame(); // (the map's boards: vr_arena_banners.qc)
	qc::VR_ARENA_BannerFrame ();
	// }
}

// vr_arena.qc:2819
void VR_ARENA_FastForward (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_FastForward);
	// if(!ar_mgr) { return; }
	if (!G->ar_mgr)
	{
		return;
	}
	// VR_ARENA_ClearField(ar_wave);
	qc::VR_ARENA_ClearField (G->ar_wave);
	// ar_plan_left = 0;
	G->ar_plan_left = 0.0f;
	// if(ar_preset_n > 0 && ar_preset_after == AR_AFTER_END) { xWave = min(xWave, ar_preset_n); } // (the last it has)
	if ((G->ar_preset_n > 0.0f) && (G->ar_preset_after == G->cVR_OffHand))
	{
		xWave = qbi::min_ (xWave, G->ar_preset_n);
	}
	// ar_preset_over = 0;
	G->ar_preset_over = 0.0f;
	// ar_wave = xWave - 1;
	G->ar_wave = xWave - 1.0f;
	// ar_count = 0; // (a jump: no rest or countdown first)
	G->ar_count = 0.0f;
	// ar_count_at = 0;
	G->ar_count_at = 0.0f;
	// ar_mgr.think = VR_ARENA_WaveStart;
	G->ar_mgr.set (&qfields::think, G->VR_ARENA_WaveStart);
	// ar_mgr.nextthink = time + 0.5;
	G->ar_mgr.set (&qfields::nextthink, G->time + 0.5f);
	// }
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
	// if(!self.kind) { self.kind = 1; }
	if (!QI (self->kind))
	{
		self.set (&qfields::kind, 1.0f);
	}
	// }
}

/*QUAKED info_arena_item (0 .8 .5) (-16 -16 0) (16 16 32)
Where a wave clear's medkit or armour lands, round robin over the map's item points.
With none in the map, the drops land in a ring 220 units off the player instead.
*/
// vr_arena.qc:2851
void info_arena_item ()
{
	const FnFrame frame (fnum::info_arena_item);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_WAVE_KINDS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_WAVE_KINDS (F (OFS_PARM0));
}
void ArraySet_ar_gw ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_gw (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ar_gw ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_gw (F (OFS_PARM0));
}
void ArraySet_ar_plan_kind ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_kind (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_gun ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_gun (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_boss ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_boss (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_tier ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_tier (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_armour ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_armour (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_amask ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_amask (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_gun2 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_gun2 (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_infect ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_infect (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_plan_at ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_at (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ar_plan_kind ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_kind (F (OFS_PARM0));
}
void ArrayGet_ar_plan_boss ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_boss (F (OFS_PARM0));
}
void ArraySet_ar_plan_dealt ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_plan_dealt (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ar_plan_dealt ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_dealt (F (OFS_PARM0));
}
void ArraySet_ar_pe_delays ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_pe_delays (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ar_pe_used ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ar_pe_used (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ar_pe_used ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_pe_used (F (OFS_PARM0));
}
void ArrayGet_ar_pe_delays ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_pe_delays (F (OFS_PARM0));
}
void ArrayGet_AR_RING_DIRS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_AR_RING_DIRS (F (OFS_PARM0));
}
void ArrayGet_AR_ASIDE_DIRS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_AR_ASIDE_DIRS (F (OFS_PARM0));
}
void ArrayGet_ar_plan_gun ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_gun (F (OFS_PARM0));
}
void ArrayGet_ar_plan_tier ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_tier (F (OFS_PARM0));
}
void ArrayGet_ar_plan_armour ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_armour (F (OFS_PARM0));
}
void ArrayGet_ar_plan_amask ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_amask (F (OFS_PARM0));
}
void ArrayGet_ar_plan_gun2 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_gun2 (F (OFS_PARM0));
}
void ArrayGet_ar_plan_infect ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_infect (F (OFS_PARM0));
}
void ArrayGet_ar_plan_at ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ar_plan_at (F (OFS_PARM0));
}
void VR_WaveKind_ByName ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WaveKind_ByName (Str (I (OFS_PARM0)));
}
void VR_ARENA_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_On ();
}
void VR_ARENA_Mod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Mod (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_SkillLevel ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SkillLevel ();
}
void VR_ARENA_Skill ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Skill (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_ARENA_SkillName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_SkillName (F (OFS_PARM0)).id ();
}
void VR_ARENA_Opt_MaxAlive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_MaxAlive ();
}
void VR_ARENA_Opt_WaveSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_WaveSize ();
}
void VR_ARENA_Opt_AliveMax ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_AliveMax ();
}
void VR_ARENA_Opt_AliveGrow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_AliveGrow ();
}
void VR_ARENA_Opt_Burst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_Burst ();
}
void VR_ARENA_Opt_Gap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_Gap ();
}
void VR_ARENA_Opt_Rest ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_Rest ();
}
void VR_ARENA_Opt_Countdown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_Countdown ();
}
void VR_ARENA_Opt_BossEvery ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_BossEvery ();
}
void VR_ARENA_Opt_BossHealth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_BossHealth ();
}
void VR_ARENA_Opt_Medkits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_Medkits ();
}
void VR_ARENA_Opt_ArmorEvery ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_ArmorEvery ();
}
void VR_ARENA_Opt_ScoreKill ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_ScoreKill ();
}
void VR_ARENA_SkillCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SkillCount (F (OFS_PARM0));
}
void VR_ARENA_FieldCap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_FieldCap ();
}
void VR_ARENA_WaveCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_WaveCount (F (OFS_PARM0));
}
void VR_ARENA_Pool ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Pool (F (OFS_PARM0));
}
void VR_ARENA_SpawnGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SpawnGap ();
}
void VR_ARENA_SkillTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SkillTime (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_SkillWhole ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SkillWhole (F (OFS_PARM0));
}
void VR_ARENA_SkillSupply ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SkillSupply (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_ARENA_SkillGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SkillGap (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_SkillWorth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SkillWorth (F (OFS_PARM0));
}
void VR_ARENA_WaveAdj ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_WaveAdj (F (OFS_PARM0));
}
void VR_ARENA_EarlyUnarmed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_EarlyUnarmed ();
}
void VR_ARENA_BossEvery ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_BossEvery ();
}
void VR_ARENA_BossTwice ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_BossTwice ();
}
void VR_ARENA_BossHealth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_BossHealth (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_TierOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_TierOf (F (OFS_PARM0));
}
void VR_ARENA_KillScore ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_KillScore (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_WaveBonus ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_WaveBonus (F (OFS_PARM0));
}
void VR_ARENA_MedkitCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_MedkitCount (F (OFS_PARM0));
}
void VR_ARENA_ArmourKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmourKind (F (OFS_PARM0));
}
void VR_ARENA_SeedWaves ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_SeedWaves (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_Rand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Rand ();
}
void VR_ARENA_WeaponTier ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_WeaponTier (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_PickTierGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PickTierGun (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_PickBossGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PickBossGun (F (OFS_PARM0));
}
void VR_ARENA_GunRowIs ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_GunRowIs (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), Str (I (OFS_PARM5)));
	QCPP_DONEG ();
}
void VR_ARENA_GunRowSet ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_GunRowSet (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_GunWid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunWid (F (OFS_PARM0));
}
void VR_ARENA_GunFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunFrom (F (OFS_PARM0));
}
void VR_ARENA_GunTier ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunTier (F (OFS_PARM0));
}
void VR_ARENA_GunShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunShare (F (OFS_PARM0));
}
void VR_ARENA_GunName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_GunName (F (OFS_PARM0)).id ();
}
void VR_ARENA_GunRow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunRow (F (OFS_PARM0));
}
void VR_ARENA_GunOk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunOk (F (OFS_PARM0));
}
void VR_ARENA_GunDeal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunDeal (F (OFS_PARM0));
}
void VR_ARENA_GunEligible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunEligible (F (OFS_PARM0));
}
void VR_ARENA_GunPoolFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunPoolFrom (F (OFS_PARM0));
}
void VR_ARENA_GunCarriers ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunCarriers (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_GunWeight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunWeight (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_PickGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PickGun (F (OFS_PARM0));
}
void VR_ARENA_PickEarlyGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PickEarlyGun (F (OFS_PARM0));
}
void VR_ARENA_IsBossWave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_IsBossWave (F (OFS_PARM0));
}
void VR_ARENA_BossKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_BossKind (F (OFS_PARM0));
}
void VR_ARENA_ClassicKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ClassicKind (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_PlanAdd ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PlanAdd (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ARENA_ArmourSeed ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_ArmourSeed (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_Opt_ArmourScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_ArmourScale ();
}
void VR_ARENA_Opt_ArmourFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_ArmourFrom ();
}
void VR_ARENA_Opt_FoeArmour ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Opt_FoeArmour ();
}
void VR_ARENA_ArmourFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmourFrom ();
}
void VR_ARENA_ArmourChance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmourChance (F (OFS_PARM0));
}
void VR_ARENA_ArmourBest ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmourBest (F (OFS_PARM0));
}
void VR_ARENA_ArmourPieces ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmourPieces (F (OFS_PARM0));
}
void VR_ARENA_ArmourRoll ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_ArmourRoll (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ARENA_PlanArmour ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PlanArmour (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_ArmourWorth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmourWorth (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_ARENA_PlanFoes ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PlanFoes (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_PlanTrickle ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PlanTrickle (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_Plan ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_Plan (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_ArmedRow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmedRow (F (OFS_PARM0));
}
void VR_ARENA_KindCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_KindCount ();
}
void VR_ARENA_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_KindName (F (OFS_PARM0)).id ();
}
void VR_ARENA_PresetWave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PresetWave (F (OFS_PARM0));
}
void VR_ARENA_WeaponCode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_WeaponCode (Str (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ARENA_PresetEntry ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PresetEntry (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_ARENA_PresetIsBossWave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PresetIsBossWave (F (OFS_PARM0));
}
void VR_ARENA_PresetBossName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_PresetBossName (F (OFS_PARM0)).id ();
}
void VR_ARENA_PresetCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PresetCheck ();
	QCPP_DONEG ();
}
void VR_ARENA_PresetPlan ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PresetPlan (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_AnyPlayerUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_AnyPlayerUp ();
}
void VR_ARENA_Show ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_Show (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ARENA_ShowAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_ShowAll (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ARENA_PrintAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PrintAll (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ARENA_MapSpot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_MapSpot (Str (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_ARENA_SpotCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SpotCount (F (OFS_PARM0));
}
void VR_ARENA_SpawnSpot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_SpawnSpot (F (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_ARENA_RingDir ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARENA_RingDir (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_ARENA_Aside ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARENA_Aside (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_ARENA_Tfog ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_Tfog (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_Blocks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Blocks (Ent (I (OFS_PARM0)));
}
void VR_ARENA_BoxBlocker ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_BoxBlocker (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2))).ofs ();
}
void VR_ARENA_FoeBoxClear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_FoeBoxClear (QV (OFS_PARM0));
}
void VR_ARENA_ScanSpawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_ScanSpawn (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ARENA_PlaceTaken ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PlaceTaken (QV (OFS_PARM0));
}
void VR_ARENA_ItemSpot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_ItemSpot (F (OFS_PARM0)).ofs ();
}
void VR_ARENA_HasFloor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_HasFloor (QV (OFS_PARM0));
}
void VR_ARENA_PlaceSeen ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_PlaceSeen (QV (OFS_PARM0));
}
void VR_ARENA_SpawnPlace ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARENA_SpawnPlace (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_ARENA_DropAside ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARENA_DropAside (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_ARENA_FreeNear ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARENA_FreeNear (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_ARENA_DropPlace ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARENA_DropPlace (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_ARENA_ClassName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (F (OFS_PARM0)).id ();
}
void VR_ARENA_CallSpawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_CallSpawn (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_ArmsHumanoid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_ArmsHumanoid (F (OFS_PARM0));
}
void VR_ARENA_SpawnMonster ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_SpawnMonster (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5))
	                     .ofs ();
}
void VR_ARENA_PlainShard ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_PlainShard (game::self ());
	QCPP_DONEG ();
}
void VR_ARENA_SpawnDrop ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_SpawnDrop (F (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_ARENA_Drops ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_Drops (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_CountAlive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_CountAlive ();
}
void VR_ARENA_XrayMark ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_XrayMark (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_HuntPlayer ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_HuntPlayer ();
	QCPP_DONEG ();
}
void VR_ARENA_MonsterDie ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_MonsterDie (game::self ());
	QCPP_DONEG ();
}
void VR_ARENA_ClearField ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_ClearField (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_Held ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Held (Ent (I (OFS_PARM0)));
}
void VR_ARENA_Spared ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Spared (Ent (I (OFS_PARM0)));
}
void VR_ARENA_FadeNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_FadeNow (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ARENA_BodyLies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_BodyLies (Ent (I (OFS_PARM0)));
}
void VR_ARENA_BodyRoom ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_BodyRoom ();
	QCPP_DONEG ();
}
void VR_ARENA_BodyDown ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_BodyDown (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ARENA_DropsExpire ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_DropsExpire (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_GunMost ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_GunMost ();
}
void VR_ARENA_Leftovers ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_Leftovers ();
	QCPP_DONEG ();
}
void VR_ARENA_BossMidway ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_BossMidway ();
	QCPP_DONEG ();
}
void VR_ARENA_EliteAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_EliteAt (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_ARENA_SpawnNext ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_SpawnNext ();
}
void VR_ARENA_NextIsBoss ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_NextIsBoss ();
}
void VR_ARENA_NextDue ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_NextDue ();
}
void VR_ARENA_WaveStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_WaveStart (game::self ());
	QCPP_DONEG ();
}
void VR_ARENA_RestTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_RestTime ();
}
void VR_ARENA_RestBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_RestBegin (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_WaveClear ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_WaveClear ();
	QCPP_DONEG ();
}
void VR_ARENA_CountSound ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_CountSound (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARENA_BossName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_BossName (F (OFS_PARM0)).id ();
}
void VR_ARENA_CountThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_CountThink (game::self ());
	QCPP_DONEG ();
}
void VR_ARENA_Between ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_Between ();
}
void VR_ARENA_CountStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_CountStart (game::self ());
	QCPP_DONEG ();
}
void VR_ARENA_ManagerThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_ManagerThink ();
	QCPP_DONEG ();
}
void VR_ARENA_RestartThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_RestartThink ();
	QCPP_DONEG ();
}
void VR_ARENA_StripPlayers ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_StripPlayers ();
	QCPP_DONEG ();
}
void VR_ARENA_WorldSpawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_WorldSpawn ();
	QCPP_DONEG ();
}
void VR_ARENA_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_Frame ();
	QCPP_DONEG ();
}
void VR_ARENA_FastForward ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_FastForward (F (OFS_PARM0));
	QCPP_DONEG ();
}
void info_arena_spawn ()
{
	float* const qg = qcvm->globals;
	qc::info_arena_spawn (game::self ());
	QCPP_DONEG ();
}
void info_arena_item ()
{
	float* const qg = qcvm->globals;
	qc::info_arena_item ();
	QCPP_DONEG ();
}
} // namespace qct
