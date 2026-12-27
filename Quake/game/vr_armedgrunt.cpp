// vr_armedgrunt.cpp -- the game code of QuakeC's vr_armedgrunt.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr_armedkinds.h"
#include "vr_ogrevariants.h"
#include "vr/tunables/vr_tunables_agrunt.hpp"
#include "vr/vr_agonesaw.hpp"
#include "vr/vr_shared_world.hpp"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "vr/vr_hitreact.hpp" // (drawnWeaponVel: the grab)
#include "vr/vr_agshotmeasure.hpp" // (agshotmeasure: a measurement of the shots, VR_AG_SetHand)
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/orig_mon_soldier.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "decls/combat.h"
#include "vr_dmgflags.h"
#include "../vr/tunables/vr_tunables_elite.hpp"

namespace
{
namespace g
{
constexpr int vr_ag_xshots = 36849;
} // namespace g
namespace fld
{
constexpr int vr_ag_rthreat_until = 4011;
constexpr int vr_ag_aim = 4003;
constexpr int vr_ag_seek_next = 872;
constexpr int attack_finished = 475;
constexpr int vr_ag_hk = 4016;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int modelvertex = 19895;
constexpr int weaponmuzzle = 19896;
constexpr int VR_AG_Log = 19897;
constexpr int VR_AG_Class = 19898;
constexpr int VR_AG_Stream = 19899;
constexpr int VR_AG_Usable = 19900;
constexpr int VR_AG_ClipSize = 19901;
constexpr int VR_AG_ClipOf = 19902;
constexpr int VR_AG_SingleUse = 19903;
constexpr int VR_AG_SpareClips = 19904;
constexpr int VR_AG_ReloadTime = 19905;
constexpr int VR_AG_SpawnReserve = 19906;
constexpr int VR_AG_MinRange = 19907;
constexpr int VR_AG_Chance = 19908;
constexpr int VR_AG_HasRanges = 19909;
constexpr int VR_AG_RangeOf = 19910;
constexpr int VR_AG_Threat = 19911;
constexpr int VR_AG_Ranges = 19912;
constexpr int VR_AG_RangeStep = 19913;
constexpr int VR_AG_MeleeLen = 19914;
constexpr int VR_AG_MeleeStandoff = 19915;
constexpr int VR_AG_MeleeStart = 19916;
constexpr int VR_AG_BlowBase = 19917;
constexpr int VR_AG_BlowLands = 19918;
constexpr int VR_AG_MeleeSpaceMove = 19919;
constexpr int VR_AG_RangeMove = 19920;
constexpr int VR_AG_ShoveClose = 19921;
constexpr int VR_AG_ShoveCloseIn = 19922;
constexpr int VR_AG_WalkFire = 19923;
constexpr int VR_AG_Decode = 19924;
constexpr int VR_AG_NameOf = 19925;
constexpr int VR_AG_PoolAdd = 19926;
constexpr int VR_AG_PickWeapon = 19927;
constexpr int VR_AG_Rotate = 19928;
constexpr int VR_AG_PlaceProp = 19929;
constexpr int VR_AG_PropSize = 19930;
constexpr int VR_AG_PropWas = 19931;
constexpr int VR_AG_PropThink = 19932;
constexpr int VR_AG_OneHanded = 19933;
constexpr int VR_AG_Big = 19934;
constexpr int VR_AG_DualGun = 19935;
constexpr int VR_AG_Pairable = 19936;
constexpr int VR_AG_Pairs = 19937;
constexpr int VR_AG_DualGuns = 19938;
constexpr int VR_AG_PairsFor = 19939;
constexpr int VR_AG_Swap = 19940;
constexpr int VR_AG_Settle = 19941;
constexpr int VR_AG_Arm = 19942;
constexpr int VR_AG_ArmLeft = 19943;
constexpr int VR_AG_MakeProp = 19944;
constexpr int VR_AG_PocketClear = 19945;
constexpr int VR_AG_Pocket = 19946;
constexpr int VR_AG_Unpocket = 19947;
constexpr int VR_AG_DropHeld = 19948;
constexpr int VR_AG_DisarmBy = 19949;
constexpr int VR_AG_Disarm = 19950;
constexpr int VR_AG_Yank = 19951;
constexpr int VR_AG_GripNow = 19952;
constexpr int VR_AG_HandGrab = 19953;
constexpr int VR_AG_PropHandTouch = 19954;
constexpr int VR_AG_RagWeaponGrab = 19955;
constexpr int VR_AG_DualPenalty = 19956;
constexpr int VR_AG_KickLeft = 19957;
constexpr int VR_AG_Angles = 19958;
constexpr int VR_AG_Lobs = 19959;
constexpr int VR_AG_XOn = 19960;
constexpr int VR_AG_XPoint = 19961;
constexpr int VR_AG_XFrom = 19962;
constexpr int VR_AG_XReach = 19963;
constexpr int VR_AG_Expose = 19964;
constexpr int VR_AG_AimPoint = 19965;
constexpr int VR_AG_AimDir = 19966;
constexpr int VR_AG_MissRight = 19967;
constexpr int VR_AG_DrawnMuzzle = 19968;
constexpr int VR_AG_SetHand = 19969;
constexpr int VR_AG_FriendSpread = 19970;
constexpr int VR_AI_IsFriend = 19971;
constexpr int VR_AG_FriendInLine = 19972;
constexpr int VR_AI_FriendCare = 19973;
constexpr int VR_AG_FriendHold = 19974;
constexpr int VR_AG_BlastPoint = 19975;
constexpr int VR_AG_ArcBurst = 19976;
constexpr int VR_AG_SafeDist = 19977;
constexpr int VR_AG_BlastSafe = 19978;
constexpr int VR_AG_NearMine = 19979;
constexpr int VR_AG_ShootProp = 19980;
constexpr int VR_AG_Shoot = 19981;
constexpr int VR_AG_Strike = 19982;
constexpr int vr_ag_run1 = 19983;
constexpr int vr_ag_run2 = 19984;
constexpr int vr_ag_run3 = 19985;
constexpr int vr_ag_run4 = 19986;
constexpr int vr_ag_run5 = 19987;
constexpr int vr_ag_run6 = 19988;
constexpr int vr_ag_run7 = 19989;
constexpr int vr_ag_run8 = 19990;
constexpr int VR_AG_SeqEvent = 19991;
constexpr int vr_ag_taunt_wait = 19992;
constexpr int vr_ag_hunt = 19993;
constexpr int VR_AG_AfterAttack = 19994;
constexpr int VR_AG_FireInterval = 19995;
constexpr int VR_AG_RefireReady = 19996;
constexpr int VR_AG_AtkFrame = 19997;
constexpr int VR_AG_Spent = 19998;
constexpr int VR_AG_StreamOn = 19999;
constexpr int vr_ag_atk1 = 20000;
constexpr int vr_ag_atk2 = 20001;
constexpr int vr_ag_atk3 = 20002;
constexpr int vr_ag_atk4 = 20003;
constexpr int vr_ag_atk5 = 20004;
constexpr int vr_ag_atk6 = 20005;
constexpr int vr_ag_atk7 = 20006;
constexpr int vr_ag_atk8 = 20007;
constexpr int vr_ag_atk9 = 20008;
constexpr int vr_ag_swing1 = 20009;
constexpr int vr_ag_swing2 = 20010;
constexpr int vr_ag_swing3 = 20011;
constexpr int vr_ag_swing4 = 20012;
constexpr int vr_ag_swing5 = 20013;
constexpr int vr_ag_swing6 = 20014;
constexpr int VR_AG_ReloadFrame = 20015;
constexpr int vr_ag_reload1 = 20016;
constexpr int vr_ag_reload2 = 20017;
constexpr int vr_ag_reload3 = 20018;
constexpr int vr_ag_reload4 = 20019;
constexpr int vr_ag_reload5 = 20020;
constexpr int vr_ag_reload6 = 20021;
constexpr int vr_ag_reload7 = 20022;
constexpr int vr_ag_reload8 = 20023;
constexpr int vr_ag_reload9 = 20024;
constexpr int vr_ag_reload10 = 20025;
constexpr int vr_ag_reload11 = 20026;
constexpr int VR_AG_TakeBegin = 20027;
constexpr int VR_AG_TakeGrab = 20028;
constexpr int vr_ag_takestep = 20029;
constexpr int vr_ag_take1 = 20030;
constexpr int vr_ag_take2 = 20031;
constexpr int vr_ag_take3 = 20032;
constexpr int vr_ag_take4 = 20033;
constexpr int vr_ag_take5 = 20034;
constexpr int vr_ag_take6 = 20035;
constexpr int VR_AG_Taking = 20036;
constexpr int VR_AG_SecondOk = 20037;
constexpr int VR_AG_FindWeapon = 20038;
constexpr int VR_AG_WantsSecond = 20039;
constexpr int VR_AG_Seeking = 20040;
constexpr int VR_AG_Run = 20041;
constexpr int VR_AG_Idle = 20042;
constexpr int VR_AM_SpellTry = 20043;
constexpr int VR_AM_GunCasts = 20044;
constexpr int VR_AG_CheckAttack = 20045;
constexpr int VR_AG_Missile = 20046;
constexpr int VR_AG_Melee = 20047;
constexpr int VR_AG_DamageScale = 20048;
constexpr int VR_AG_Hit = 20049;
constexpr int VR_AG_MaybeFlareGun = 20050;
constexpr int VR_AG_DrawMain = 20051;
constexpr int VR_AG_DropMain = 20052;
constexpr int VR_AG_SoldierDrop = 20053;
constexpr int VR_AG_Dying = 20054;
constexpr int VR_AG_Die = 20055;
constexpr int monster_vr_grunt = 20056;
constexpr int monster_vr_enforcer = 20057;
constexpr int monster_vr_knight = 20058;
constexpr int monster_vr_dguard = 20059;
constexpr int monster_vr_dcrossbow = 20060;
constexpr int monster_vr_hknight = 20061;
constexpr int monster_vr_ogre = 25227;
constexpr int VR_AM_Spawn = 20062;
constexpr int VR_AM_ArmAll = 20063;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_of_g_on_its {71525}; // "a blow of %g on its gun hand"
constexpr game::StrImm a_flare_gun_first_its_s {71527}; // "a flare gun first, its %s stowed"
constexpr game::StrImm a_hand_g_on_its_ragdoll {71495}; // "a hand (%g) on its ragdoll's weapon or weapon arm: the we..."
constexpr game::StrImm a_hand_g_on_its_weapon {71492}; // "a hand (%g) on its weapon: empty %g, grabbing %g"
constexpr game::StrImm a_hand_g_takes_hold_of {71493}; // "a hand (%g) takes hold of its weapon at %.2f m/s, %.1f un..."
constexpr game::StrImm a_hand_g_through_its_weapon {71494}; // "a hand (%g) through its weapon at %.1f m/s: too fast to t..."
constexpr game::StrImm agrunt_s_nl {71482}; // "agrunt: %s\n"
constexpr game::StrImm and_in_its_left_hand {71534}; // " and in its left hand "
constexpr game::StrImm armed_monster_weapon2_g_with_weapon {71532}; // "armed monster: weapon2 %g with weapon %g: not a pair (VR_..."
constexpr game::StrImm armed_monster_weapon_g_can_t {71531}; // "armed monster: weapon %g can't be held here: its fists\n"
constexpr game::StrImm blow_g_1f_from_its_grip {71526}; // "blow %g, %.1f from its grip (part %g)"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm disarmed_otherwise {71487}; // "disarmed otherwise"
constexpr game::StrImm disarmed_s {71490}; // "disarmed (%s)"
constexpr game::StrImm dual_s_hand_aim_2f_deg {71503}; // "  dual: %s hand, aim %.2f deg off, kicked up %.2f (now %...."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm end {71508}; // "end"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm fist {57738}; // "fist"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm friendly_hit_s_s_s_on {71523}; // "friendly hit: %s's %s on %s, %g damage, %.0f from it (hel..."
constexpr game::StrImm gave_up_on_s_not_worth {71520}; // "gave up on %s (not worth the trip)"
constexpr game::StrImm going_for_s_0f_away {71521}; // "going for %s, %.0f away"
constexpr game::StrImm hit_g_at_1f_from_its {71524}; // "hit %g at %.1f from its gun hand (part %g)"
constexpr game::StrImm holds_its_s_in_the_way {71500}; // "holds: its %s in the way, %.0f off its line; stepping %s"
constexpr game::StrImm in_its_left_hand {71519}; // " in its left hand"
constexpr game::StrImm its_fists {71505}; // "its fists"
constexpr game::StrImm its_flare_gun_gone_takes_its {71528}; // "its flare gun gone: takes its %s (%g in reserve)"
constexpr game::StrImm its_reach_for_a_weapon_cut {71485}; // "its reach for a weapon cut short: it stays on the floor"
constexpr game::StrImm its_s_in_the_way_1f {71499}; // "its %s in the way %.1f s: fires anyway"
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm its_second_gun_spent_thrown_away {71511}; // "its second gun spent: thrown away"
constexpr game::StrImm its_stowed_s_dropped {71529}; // "its stowed %s dropped"
constexpr game::StrImm its_weapon_gone {71486}; // "its weapon gone"
constexpr game::StrImm its_weapon_spent_thrown_away {71512}; // "its weapon spent: thrown away"
constexpr game::StrImm killed_by_its_own_s {71530}; // "killed by its own %s"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm left {60612}; // "left"
constexpr game::StrImm meleearc_s_s_blow_at_0f {71484}; // "meleearc: %s (%s) blow at %.0f units: reach %.0f (arm %.0..."
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm not_clear_to_fire_it_would {71522}; // "not clear to fire: it would burst %.0f from it (%s at %v)"
constexpr game::StrImm picked_up_s_g_in_its {71518}; // "picked up %s (%g in its clip)%s"
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_sword_mdl {53587}; // "progs/sword.mdl"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm range {70657}; // "range"
constexpr game::StrImm reaching_down_for_s {71517}; // "reaching down for %s"
constexpr game::StrImm reloaded_g_in_the_clip_g {71514}; // "reloaded: %g in the clip, %g in reserve"
constexpr game::StrImm reloaded_its_second_g_in_the {71515}; // "reloaded its second: %g in the clip, %g in reserve"
constexpr game::StrImm reloading {71513}; // "reloading"
constexpr game::StrImm right {60611}; // "right"
constexpr game::StrImm running {71489}; // ", running"
constexpr game::StrImm s_dropped_g_in_its_clip {71488}; // "%s dropped (%g in its clip, %g in reserve)%s"
constexpr game::StrImm s_fired_at_s_g_left {71502}; // "%s fired at %s (%g left in the clip), muzzle %v"
constexpr game::StrImm s_held_back_it_would_burst {71501}; // "%s held back: it would burst %.0f from it"
constexpr game::StrImm shadow_axe {68115}; // "Shadow Axe"
constexpr game::StrImm shout {71507}; // "shout"
constexpr game::StrImm soldier_sight1_wav {53652}; // "soldier/sight1.wav"
constexpr game::StrImm spawned_with_s_s_s_g {71533}; // "spawned with %s%s%s (%g in reserve)"
constexpr game::StrImm stopped {57694}; // "stopped"
constexpr game::StrImm struck_at_s_with_s {71506}; // "struck at %s with %s"
constexpr game::StrImm struck_at_s_with_s_outside {71504}; // "struck at %s with %s: outside its arc or reach, missed"
constexpr game::StrImm take_of_s_called_off_s {71516}; // "take of %s called off (%s, %.0f away)"
constexpr game::StrImm taunt {71509}; // "taunt"
constexpr game::StrImm taunting {71510}; // "taunting"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm vr_fueltank_worn {55117}; // "vr_fueltank_worn"
constexpr game::StrImm weapon {54574}; // "weapon"
constexpr game::StrImm weapon_inst {53470}; // "weapon_inst"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm widowmaker {70372}; // "Widowmaker"
constexpr game::StrImm yanked_out_of_its_hand_by {71491}; // "yanked out of its hand by %s (hand %g)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt.qc:1549
void ArrayGet_vr_ag_xshots (float __indexg)
{
	QCPP_ENTERF (25008);
	// float vr_ag_xshots[14];     // shots measured (VR_AG_SetHand) by the part aimed at (0 none: its last)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_ag_xshots);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_ag_xshots + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_ag_xshots + 2);
					return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::vr_ag_xshots + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_ag_xshots + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_ag_xshots + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_ag_xshots + 6);
				return;
			}
		}
		if (__indexg < 11.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_ag_xshots + 7);
				return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_ag_xshots + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_ag_xshots + 9);
				return;
			}
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG (g::vr_ag_xshots + 10);
			return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG (g::vr_ag_xshots + 11);
			return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_ag_xshots + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_ag_xshots + 13);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 14.0f));
	QCPP_RETURNG (g::vr_ag_xshots + 13);
	return;
}

// vr_armedgrunt.qc:1549
void ArraySet_vr_ag_xshots (float indexs___, float value___)
{
	QCPP_ENTERF (25009);
	// float vr_ag_xshots[14];     // shots measured (VR_AG_SetHand) by the part aimed at (0 none: its last)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 14.0f))
		{
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 4.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->vr_ag_xshots[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_ag_xshots[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_ag_xshots[2] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 4.0f)
				{
					G->vr_ag_xshots[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->vr_ag_xshots[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_ag_xshots[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_ag_xshots[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 11.0f)
			{
				if (indexs___ < 8.0f)
				{
					G->vr_ag_xshots[7] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 9.0f)
				{
					G->vr_ag_xshots[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_ag_xshots[9] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 11.0f)
			{
				G->vr_ag_xshots[10] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 12.0f)
			{
				G->vr_ag_xshots[11] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 13.0f)
			{
				G->vr_ag_xshots[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_ag_xshots[13] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_armedgrunt.qc:53
glm::vec3 modelvertex (Ent e, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::modelvertex);
	glm::vec3 a;
	// vector a = '0 0 0';
	a = glm::vec3 (0.0f, 0.0f, 0.0f);
	// a_x = -2 - v;
	a.x = -2.0f - v;
	// return modelanchorpoint(e, a);
	return bi::modelanchorpoint (e, a);
}

// vr_armedgrunt.qc:58
glm::vec3 weaponmuzzle (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weaponmuzzle);
	// vector(entity e) weaponmuzzle = { return weapondrawnpose(e, 0, 6); };
	return bi::weapondrawnpose (e, 0.0f, 6.0f);
}

// vr_armedgrunt.qc:75
void VR_AG_Log (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Log);
	bool t0;
	// if(cvar_hget(cvarh_vr_agrunt_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) != 0.0f;
	if (t0)
	{
		// dprint(sprintf("agrunt: %s\n", s));
		bi::dprint (bi::sprintf (qstr::agrunt_s_nl, s));
	}
	// };
}

// vr_armedgrunt.qc:83
float VR_AG_Class (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Class);
	bool t0;
	// if(wid < 0 || wid == WID_FIST) { return VR_AG_CLASS_FISTS; }
	if ((wid < 0.0f) || (wid == 0.0f))
	{
		return 0.0f;
	}
	// if(wid == WID_AXE || wid == WID_SWORD || wid == WID_CROWBAR || wid == WID_CHAINSAW || wid == WID_MJOLNIR ||
	t0 = (wid == 2.0f) || (wid == 13.0f);
	t0 = t0 || (wid == 17.0f);
	t0 = t0 || (wid == 14.0f);
	t0 = t0 || (wid == 3.0f);
	// wid == WID_SUPERAXE)
	if (t0 || (wid == 18.0f))
	{
		// return VR_AG_CLASS_MELEE;
		return 1.0f;
	}
	// if(wid == WID_GRENADE_LAUNCHER || wid == WID_ROCKET_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADROCKET ||
	t0 = (wid == 8.0f) || (wid == 10.0f);
	t0 = t0 || (wid == 9.0f);
	t0 = t0 || (wid == 20.0f);
	// wid == WID_ADGRENADE)
	if (t0 || (wid == 21.0f))
	{
		// return VR_AG_CLASS_EXPLOSIVE;
		return 3.0f;
	}
	// if(wid == WID_NAILGUN || wid == WID_SUPER_NAILGUN || wid == WID_LIGHTNING || wid == WID_LASER_CANNON ||
	t0 = (wid == 6.0f) || (wid == 7.0f);
	t0 = t0 || (wid == 11.0f);
	t0 = t0 || (wid == 12.0f);
	// wid == WID_ADPYRO || wid == WID_ADFUMIGATOR)
	t0 = t0 || (wid == 26.0f);
	if (t0 || (wid == 27.0f))
	{
		// return VR_AG_CLASS_AUTO;
		return 4.0f;
	}
	// if((wid == WID_GRUNTGUN && cvar_hget(cvarh_vr_grunt_burst)) || wid == WID_ADPLASMA || wid == WID_ADCENTURION)
	t0 = wid == 15.0f;
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_grunt_burst);
	}
	t0 = (t0 && F (OFS_RETURN)) || (wid == 22.0f);
	if (t0 || (wid == 25.0f))
	{
		// return VR_AG_CLASS_BURST; // (AD's plasma guns: three bolts an attack)
		return 5.0f;
	}
	// return VR_AG_CLASS_GUN;
	return 2.0f;
}

// vr_armedgrunt.qc:108
float VR_AG_Stream (float wid)
{
	const FnFrame frame (fnum::VR_AG_Stream);
	// float(float wid) VR_AG_Stream = { return wid == WID_ADPYRO || wid == WID_ADFUMIGATOR; };
	return (wid == 26.0f) || (wid == 27.0f);
}

// vr_armedgrunt.qc:113
float VR_AG_Usable (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Usable);
	float t0;
	// if(wid == WID_FIST) { return TRUE; }
	if (wid == 0.0f)
	{
		return G->TRUE_;
	}
	// if(VR_IsADGun(wid)) { return wid != WID_ADELIMINATOR && VR_ADGun_Available(); }
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		t0 = wid != 24.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_ADGun_Available ();
		}
		return t0 && F (OFS_RETURN);
	}
	// if(wid == WID_NAILPISTOL) { return TRUE; } // (Quake VR's own: every campaign)
	if (wid == 29.0f)
	{
		return G->TRUE_;
	}
	// if(wid == WID_FLAREGUN) { return TRUE; }   // (Quake VR's own: every campaign)
	if (wid == 30.0f)
	{
		return G->TRUE_;
	}
	// if(wid == WID_NAILPISTOL || wid == WID_REVOLVER) { return TRUE; } // (Quake VR's own: every campaign)
	if ((wid == 29.0f) || (wid == 31.0f))
	{
		return G->TRUE_;
	}
	// if(wid < WID_AXE || wid > WID_SUPERAXE || wid == WID_TOOLGUN) { return FALSE; }
	t0 = (wid < 2.0f) || (wid > 18.0f);
	if (t0 || (wid == 19.0f))
	{
		return 0.0f;
	}
	// return VR_Pack_WeaponAvailable(wid);
	return qc::VR_Pack_WeaponAvailable (wid);
}

// vr_armedgrunt.qc:125
float VR_AG_ClipSize (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ClipSize);
	float c, ternary;
	bool t0;
	// if(wid == WID_CHAINSAW) { return VR_CHAINSAW_TANK; } // (its fuel: a full tank; its reserve's tanks refuel it)
	if (wid == 14.0f)
	{
		return G->VR_SHOVE_MINSPEED_;
	}
	// if(VR_AG_Class(wid) == VR_AG_CLASS_MELEE || VR_AG_Class(wid) == VR_AG_CLASS_FISTS) { return 0; }
	if (qc::VR_AG_Class (wid) == 1.0f || qc::VR_AG_Class (wid) == 0.0f)
	{
		return 0.0f;
	}
	// if(VR_IsADGun(wid)) { return VR_ADGun_ClipSize(wid); }
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (t0)
	{
		return qc::VR_ADGun_ClipSize (wid);
	}
	// float c = WeaponIdToBaseClipSize(wid);
	c = qc::WeaponIdToBaseClipSize (wid);
	// return c > 0 ? c : 20;
	if (c > 0.0f)
	{
		ternary = c;
		return ternary;
	}
	ternary = 20.0f;
	return ternary;
}

// vr_armedgrunt.qc:135
float VR_AG_ClipOf (Ent self, float wid, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ClipOf);
	float t0 = F (77501); // (read before written on a path: the VM's slot)
	// if(inst && ((wid == WID_SUPER_SHOTGUN && AD_Widowmaker(inst)) || (wid == WID_LIGHTNING && AD_PlasmaGunInst(inst))))
	if (inst)
	{
		t0 = (wid == 5.0f && qc::AD_Widowmaker (self, inst)) || (wid == 11.0f && qc::AD_PlasmaGunInst (self, inst));
	}
	if (inst.bits () && t0)
	{
		// return VR_ClipSizeOf(wid, inst);
		return qc::VR_ClipSizeOf (self, wid, inst);
	}
	// return VR_AG_ClipSize(wid);
	return qc::VR_AG_ClipSize (wid);
}

// vr_armedgrunt.qc:145
float VR_AG_SingleUse (float wid)
{
	const FnFrame frame (fnum::VR_AG_SingleUse);
	float t0;
	// float(float wid) VR_AG_SingleUse = { return VR_IsEnemyGun(wid) || wid == WID_FLAREGUN; }; // (the flare gun: its two flares)
	t0 = qc::VR_IsEnemyGun (wid);
	return t0 || (wid == 30.0f);
}

// vr_armedgrunt.qc:153
float VR_AG_SpareClips (float wid, Ent inst)
{
	const FnFrame frame (fnum::VR_AG_SpareClips);
	// if(wid == WID_SUPER_SHOTGUN && VR_AG_ClipOf(wid, inst) <= 2) { return 8; } // (not AD's Widowmaker: its tube's 16)
	if (wid == 5.0f && qc::VR_AG_ClipOf (game::self (), wid, inst) <= 2.0f)
	{
		return 8.0f;
	}
	// if(wid == WID_FLAREGUN) { return 4; }
	if (wid == 30.0f)
	{
		return 4.0f;
	}
	// if(wid == WID_SUPER_NAILGUN) { return 3; }
	if (wid == 7.0f)
	{
		return 3.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_armedgrunt.qc:163
float VR_AG_ReloadTime (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ReloadTime);
	float t;
	int t1 = I (86981); // (read before written on a path: the VM's slot)
	int t0;
	// float t = max(0.02, cvar_hget(cvarh_vr_agrunt_reload_time));
	t = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_agrunt_reload_time));
	// elitereload (2026-12-05): an elite reloads vr_elite_reload (1.5) times quicker, every gun and kind: the frames'
	// pace (VR_AG_ReloadFrame), the pose's progress and the lying reload all read this (the engine's agReloadTime too).
	const float elite = ((int)E (g_)->vr_attrs & (int)G->VR_ATT_DAGGER_) ? qbi::max_ (0.1f, qvr::vr_elite_reload.value) : 1.0f;
	// syshands2 (2026-12-04; part A Armed 9): the weapon's own, weapons.txt's ag_reload (seconds at the shipped
	// vr_agrunt_reload_time, 1.5; scaled with it), read by the prop's model as the reload pose does (vr_builtins_agpose.inc
	// agReloadTime); 0, every weapon's for now: the uniform time below.
	if (E (g_)->vr_ag_prop.ofs ())
	{
		const float own = bi::weaponvalue (E (E (g_)->vr_ag_prop)->model, game::Str::engine ("ag_reload"));
		if (own > 0.0f)
		{
			return qbi::max_ (0.0199999996f, own * t / 1.5f) / elite;
		}
	}
	// if(g.vr_ag_prop && g.vr_ag_prop.weapon == WID_SUPER_SHOTGUN)
	t0 = E (g_)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop)->weapon == 5.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// t = t * max(0.05, cvar_hget(cvarh_vr_agrunt_reload_ssg));
		t = t * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_agrunt_reload_ssg));
	}
	// return t;
	return t / elite;
}

// vr_armedgrunt.qc:176
float VR_AG_SpawnReserve (float wid, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SpawnReserve);
	float clip, t0;
	// float clip = VR_AG_ClipOf(wid, inst);
	clip = qc::VR_AG_ClipOf (game::self (), wid, inst);
	// if(wid < 0 || clip <= 0)
	if ((wid < 0.0f) || (clip <= 0.0f))
	{
		// return 0;
		return 0.0f;
	}
	// return rint(clip * VR_AG_SpareClips(wid, inst) * max(0, cvar_hget(cvarh_vr_agrunt_reserve)) / 2);
	t0 = clip * qc::VR_AG_SpareClips (wid, inst);
	t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_reserve));
	return qbi::rint (t0 / 2.0f);
}

// vr_armedgrunt.qc:187
float VR_AG_MinRange (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_MinRange);
	float ternary;
	bool t0;
	// if(wid == WID_ROCKET_LAUNCHER || wid == WID_ADROCKET) { return 190; }
	if ((wid == 10.0f) || (wid == 20.0f))
	{
		return 190.0f;
	}
	// if(wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADGRENADE)
	t0 = (wid == 8.0f) || (wid == 9.0f);
	if (t0 || (wid == 21.0f))
	{
		// return cvar_hget(cvarh_vr_agrunt_blast_safe) ? 210 : 160;
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_blast_safe) != 0.0f;
		if (t0)
		{
			ternary = 210.0f;
			return ternary;
		}
		ternary = 160.0f;
		return ternary;
	}
	// return 0;
	return 0.0f;
}

// vr_armedgrunt.qc:199
float VR_AG_Chance (float wid, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Chance);
	float c, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509, ternary_77510, ternary_77511, ternary_77512, ternary_77513;
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class (wid);
	// if(c == VR_AG_CLASS_EXPLOSIVE)
	if (c == 3.0f)
	{
		// if(r == RANGE_NEAR) { return 0.35; }
		if (r == G->TRUE_)
		{
			return 0.349999994f;
		}
		// if(r == RANGE_MID) { return 0.25; }
		if (r == G->VR_ATT_DAGGER_)
		{
			return 0.25f;
		}
		// return (wid == WID_ROCKET_LAUNCHER && r == RANGE_FAR) ? 0.05 : 0;
		if ((wid == 10.0f) && (r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
		{
			ternary = 0.0500000007f;
			return ternary;
		}
		ternary = 0.0f;
		return ternary;
	}
	// if(wid == WID_LIGHTNING || VR_AG_Stream(wid))
	if (wid == 11.0f || qc::VR_AG_Stream (wid))
	{
		// return r == RANGE_MELEE ? 0.9 : r == RANGE_NEAR ? 0.5 : 0;
		if (r == G->cVR_OffHand)
		{
			ternary_77503 = 0.899999976f;
			return ternary_77503;
		}
		if (r == G->TRUE_)
		{
			ternary_77504 = 0.5f;
		}
		else
		{
			ternary_77504 = 0.0f;
		}
		ternary_77503 = ternary_77504;
		return ternary_77503;
	}
	// if(wid == WID_SUPER_SHOTGUN)
	if (wid == 5.0f)
	{
		// return r == RANGE_MELEE ? 0.9 : r == RANGE_NEAR ? 0.5 : r == RANGE_MID ? 0.03 : 0;
		if (r == G->cVR_OffHand)
		{
			ternary_77505 = 0.899999976f;
			return ternary_77505;
		}
		if (r == G->TRUE_)
		{
			ternary_77506 = 0.5f;
		}
		else
		{
			if (r == G->VR_ATT_DAGGER_)
			{
				ternary_77507 = 0.0299999993f;
			}
			else
			{
				ternary_77507 = 0.0f;
			}
			ternary_77506 = ternary_77507;
		}
		ternary_77505 = ternary_77506;
		return ternary_77505;
	}
	// if(c == VR_AG_CLASS_AUTO)
	if (c == 4.0f)
	{
		// return r == RANGE_MELEE ? 0.9 : r == RANGE_NEAR ? 0.45 : r == RANGE_MID ? 0.15 : 0;
		if (r == G->cVR_OffHand)
		{
			ternary_77508 = 0.899999976f;
			return ternary_77508;
		}
		if (r == G->TRUE_)
		{
			ternary_77509 = 0.449999988f;
		}
		else
		{
			if (r == G->VR_ATT_DAGGER_)
			{
				ternary_77510 = 0.150000006f;
			}
			else
			{
				ternary_77510 = 0.0f;
			}
			ternary_77509 = ternary_77510;
		}
		ternary_77508 = ternary_77509;
		return ternary_77508;
	}
	// return r == RANGE_MELEE ? 0.9 : r == RANGE_NEAR ? 0.4 : r == RANGE_MID ? 0.08 : 0; // (the grunt's own)
	if (r == G->cVR_OffHand)
	{
		ternary_77511 = 0.899999976f;
		return ternary_77511;
	}
	if (r == G->TRUE_)
	{
		ternary_77512 = 0.400000006f;
	}
	else
	{
		if (r == G->VR_ATT_DAGGER_)
		{
			ternary_77513 = 0.0799999982f;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		ternary_77512 = ternary_77513;
	}
	ternary_77511 = ternary_77512;
	return ternary_77511;
}

// vr_armedgrunt.qc:246
float VR_AG_HasRanges (float wid)
{
	const FnFrame frame (fnum::VR_AG_HasRanges);
	float c;
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class (wid);
	// return c != VR_AG_CLASS_FISTS && c != VR_AG_CLASS_MELEE;
	return (c != 0.0f) && (c != 1.0f);
}

// vr_armedgrunt.qc:253
float VR_AG_RangeOf (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RangeOf);
	float c, reach, m, t0;
	// if(!VR_AG_HasRanges(wid)) { return FALSE; }
	t0 = qc::VR_AG_HasRanges (wid);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// float c = VR_AG_Class(wid);
	c = qc::VR_AG_Class (wid);
	// vr_ag_rmin = 128; vr_ag_rpref = 220; vr_ag_rmax = 380; // (a shotgun, the grunt's gun, a pistol: near)
	G->vr_ag_rmin = 128.0f;
	G->vr_ag_rpref = 220.0f;
	G->vr_ag_rmax = 380.0f;
	// if(wid == WID_SUPER_SHOTGUN) { vr_ag_rmin = 96; vr_ag_rpref = 150; vr_ag_rmax = 260; } // (close, out of reach)
	if (wid == 5.0f)
	{
		G->vr_ag_rmin = 96.0f;
		G->vr_ag_rpref = 150.0f;
		G->vr_ag_rmax = 260.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(VR_AG_Stream(wid))
	t0 = qc::VR_AG_Stream (wid) != 0.0f;
	if (QI (t0))
	{
		// float reach = VR_ADGun_Value(wid, "range"); // (a flamethrower: well inside its stream's reach)
		reach = qc::VR_ADGun_Value (wid, qstr::range);
		// vr_ag_rmin = 80; vr_ag_rpref = max(110, reach * 0.45); vr_ag_rmax = max(160, reach * 0.75);
		G->vr_ag_rmin = 80.0f;
		G->vr_ag_rpref = qbi::max_ (110.0f, reach * 0.449999988f);
		G->vr_ag_rmax = qbi::max_ (160.0f, reach * 0.75f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(wid == WID_LIGHTNING) { vr_ag_rmin = 140; vr_ag_rpref = 240; vr_ag_rmax = 400; } // (its beam's 600)
	if (wid == 11.0f)
	{
		G->vr_ag_rmin = 140.0f;
		G->vr_ag_rpref = 240.0f;
		G->vr_ag_rmax = 400.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(c == VR_AG_CLASS_EXPLOSIVE)
	if (c == 3.0f)
	{
		// float m = VR_AG_MinRange(wid); // (its blast's: VR_AG_Run backs off nearer still)
		m = qc::VR_AG_MinRange (wid);
		// vr_ag_rmin = m + 40; vr_ag_rpref = m + 190; vr_ag_rmax = m + 440;
		G->vr_ag_rmin = m + 40.0f;
		G->vr_ag_rpref = m + 190.0f;
		G->vr_ag_rmax = m + 440.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(c == VR_AG_CLASS_AUTO) { vr_ag_rmin = 224; vr_ag_rpref = 380; vr_ag_rmax = 600; } // (nail guns: far)
	if (c == 4.0f)
	{
		G->vr_ag_rmin = 224.0f;
		G->vr_ag_rpref = 380.0f;
		G->vr_ag_rmax = 600.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(c == VR_AG_CLASS_BURST) { vr_ag_rmin = 160; vr_ag_rpref = 300; vr_ag_rmax = 480; }
	if (c == 5.0f)
	{
		G->vr_ag_rmin = 160.0f;
		G->vr_ag_rpref = 300.0f;
		G->vr_ag_rmax = 480.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(wid == WID_ENFRIFLE || wid == WID_ADCROSSBOW) { vr_ag_rmin = 192; vr_ag_rpref = 340; vr_ag_rmax = 560; }
	if ((wid == 16.0f) || (wid == 28.0f))
	{
		G->vr_ag_rmin = 192.0f;
		G->vr_ag_rpref = 340.0f;
		G->vr_ag_rmax = 560.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:277
float VR_AG_Threat (Ent g_, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Threat);
	float t3 = F (86981); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 to, v;
	// if(!(e.flags & FL_CLIENT))
	if (!QI ((float)((int)E (e)->flags & (int)qk::FL_CLIENT)))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector to = g.origin - e.origin;
	to = E (g_)->origin - E (e)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// vector v = e.velocity;
	v = E (e)->velocity;
	// v_z = 0;
	v.z = 0.0f;
	// if(vlen(to) > 1 && v * normalize(to) > 180)
	t0 = qbi::vlen (to) > 1.0f;
	if (QI (t0))
	{
		t3 = qdot (v, qbi::normalize (to));
		t3 = t3 > 180.0f;
	}
	if (t0 && t3)
	{
		// g.vr_ag_rthreat_until = time + 1.5;
		t3 = QF (QCPP_ADDRESS (g_, fld::vr_ag_rthreat_until, 650440));
		QCPP_STOREP (QI (t3), QI (G->time + 1.5f));
	}
	// return VR_AG_Class(e.weapon) == VR_AG_CLASS_MELEE || VR_AG_Class(e.weapon2) == VR_AG_CLASS_MELEE ||
	t0 = qc::VR_AG_Class (E (e)->weapon) == 1.0f;
	if (!QI (t0))
	{
		t3 = qc::VR_AG_Class (E (e)->weapon2) == 1.0f;
	}
	t0 = t0 || t3;
	if (!QI (t0))
	{
		// time < g.vr_ag_rthreat_until;
		t3 = G->time < E (g_)->vr_ag_rthreat_until;
	}
	return t0 || t3;
}

// How near an enemy may be for humanoid `g_` to fire `wid` at it, 0 but for a launcher (ogrepress, his words 2026-12-24: "even
// if the Armed Ogre will get a little bit of splash damage, they should still shoot"): nearer than out of its own blast
// (VR_AG_MinRange) as long as that costs it a small share of the health it has left.
float VR_AG_FireMin (Ent g_, float wid)
{
	QCPP_VM ();
	const float clear = qc::VR_AG_MinRange (wid);
	const float share = qbi::min_ (0.5f, qvr::vr_agrunt_splash_share.value * qc::VR_AM_Stand (g_->vr_ag_kind));
	if (clear <= 0.0f || share <= 0.0f)
		return clear;
	constexpr float splash = 120.0f,
	                nearest = 100.0f; // (T_RadiusDamage: its points less half the distance, halved for its owner)
	const float d = 2.0f * (splash - 2.0f * share * g_->health);
	return qbi::max_ (qbi::min_ (d, clear), nearest);
}

// Out of patience, `g_` goes for its enemy up close (VR_AG_Patience).
bool VR_AG_Rushing (Ent g_)
{
	QCPP_VM ();
	return G->time < g_->vr_ag_rush_till;
}

// How far off its enemy must be for humanoid `g_`, charging it out of patience, to give that up (agbrain, his words
// 2026-12-25: "he should almost immediately give up the melee chase if the player creates distance again, and quickly go back
// to shooting"): its gun safe to fire again, and clearly further than the nearest it has come (no going to and fro at the
// distance a charge starts from; not where it began: one from 300 units, its shot blocked, would have to be outrun past that);
// with a blade in the other hand, where it puts the blade away.
static float VR_AG_GiveUpFrom (Ent g_)
{
	QCPP_VM ();
	constexpr float past = 10.0f; // (VR_AG_Ranges' least is as far past it)
	const Ent a = g_->vr_ag_prop, b = g_->vr_ag_prop2;
	const float fire = qbi::max_ (a ? qc::VR_AG_FireMin (g_, E (a)->weapon) : 0.0f,
	                              b ? qc::VR_AG_FireMin (g_, E (b)->weapon) : 0.0f);
	const float from = qbi::max_ (fire + past, g_->vr_ag_rush_from + qvr::vr_agrunt_patience_giveup.value);
	return g_->vr_ag_gunaxe && b ? qbi::max_ (from, qc::VR_AGR_GunFrom (g_)) : from;
}

// Its shove has pushed its enemy off (launchershove, his words 2026-12-26: "after a successful shove the grunt should try hard
// to get in ranged attack range, and only if the player gets close again then he should step up and perform another shove"):
// from now till it fires it makes for its gun's distance (VR_AG_GetAway) and shoves only an enemy really in its reach.
void VR_AG_ShoveLanded (Ent g_)
{
	QCPP_VM ();
	if (g_->vr_ag == 0.0f || !g_->vr_ag_prop || qc::VR_AG_HasRanges (g_->vr_ag_wid) == 0.0f)
	{
		return;
	}
	g_.set (&qfields::vr_ag_away, G->time);
	g_.set (&qfields::vr_ag_away_far, 0.0f);
	g_.set (&qfields::vr_ag_away_grew, G->time);
	g_.set (&qfields::vr_ag_rush_till, 0.0f);
	g_.set (&qfields::vr_ag_idle_at, G->time);
	g_.set (&qfields::attack_finished, qbi::min_ (g_->attack_finished, G->time)); // (its gun: at once, far enough off)
}

// Called each step of its run while it gets away. True: it can't (no further from its enemy for vr_agrunt_away_patience
// seconds and too near for its gun still); there, but with no shot for long, its ordinary patience goes on.
static bool VR_AG_AwayOver (Ent g_)
{
	QCPP_VM ();
	constexpr float further = 8.0f, longest = 6.0f;
	const float now = G->time;
	if (qc::VR_AG_Ranges (g_, g_) == 0.0f || now > g_->vr_ag_away + longest)
	{
		g_.set (&qfields::vr_ag_away, 0.0f);
		g_.set (&qfields::vr_ag_idle_at, now);
		return false;
	}
	const float d = qbi::vlen (E (g_->enemy)->origin - g_->origin);
	if (d > g_->vr_ag_away_far + further || d >= G->vr_ag_rmin || qc::visible (g_, g_->enemy) == 0.0f)
	{
		g_.set (&qfields::vr_ag_away_far, qbi::max_ (d, g_->vr_ag_away_far));
		g_.set (&qfields::vr_ag_away_grew, now);
	}
	if (now <= g_->vr_ag_away_grew + qvr::vr_agrunt_away_patience.value)
	{
		return false;
	}
	g_.set (&qfields::vr_ag_away, 0.0f);
	return true;
}

// A launcher's holder getting away: `step` (its run's) and more from its enemy, turned round where it has far to go, else
// backwards with its gun on it, round what stands behind it. False: far enough, it may fire.
static bool VR_AG_GetAway (Ent self, float step)
{
	QCPP_VM ();
	constexpr float past = 10.0f, facing = 48.0f; // (VR_AG_Ranges' least is as far past it; its shove wants you ahead)
	const glm::vec3 from = self->origin - E (self->enemy)->origin;
	const float need = qc::VR_AG_MinRange (self->vr_ag_wid) + past - qbi::vlen (from); // (clear of its own blast, a tough one too)
	if (need <= 0.0f)
	{
		return false;
	}
	self.set (&qfields::attack_finished, qbi::min_ (self->attack_finished, G->time)); // (a shot held back: no wait for the next)
	const float yaw = bi::vectoyaw (from);
	const float side = self->lefty != 0.0f ? 1.0f : -1.0f;
	const bool turned = need > qvr::vr_agrunt_away_turn.value && qbi::vlen (from) > qc::VR_EnemyShove_Reach (self) + facing;
	self.set (&qfields::ideal_yaw, bi::anglemod (turned ? yaw : yaw + 180.0f));
	bi::ChangeYaw ();
	const float far = step * qvr::vr_agrunt_away_speed.value;
	if (G->time < self->vr_ag_away_till && qc::VR_AG_Walk (self, self->vr_ag_away_yaw, far) != 0.0f)
	{
		return true;
	}
	self.set (&qfields::vr_ag_away_till, 0.0f);
	for (const float turn : {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f, 135.0f, -135.0f})
	{
		constexpr float along = 90.0f, kept = 0.8f; // (degrees; s)
		if (qbi::fabs (turn) > along && qbi::vlen (from) < qc::VR_EnemyShove_Reach (self) + facing)
		{
			break; // (out of a corner past you: not into your arms)
		}
		const float way = yaw + turn * side;
		if (qc::VR_AG_Walk (self, way, far) != 0.0f)
		{
			if (qbi::fabs (turn) >= along)
			{
				self.set (&qfields::vr_ag_away_yaw, way); // (that way on: not back into the corner on its next step)
				self.set (&qfields::vr_ag_away_till, G->time + kept);
			}
			return true;
		}
	}
	return true; // (hemmed in: it stands; VR_AG_AwayOver)
}

// Patience (ogrepress, his words 2026-12-24: "if nothing happens for some period because the player is too close, the Armed
// Humanoid would realize that they cannot shoot and just go for melee and rush the player"): a gun in its hand, ready to
// attack, its enemy in sight but too near for that gun (or its shot held back by its own blast) for vr_agrunt_patience
// seconds: for the next few it goes for it (VR_AG_Rushing), and again while that lasts.
static void VR_AG_Patience (Ent g_)
{
	QCPP_VM ();
	const Ent e = g_->enemy;
	const float now = G->time;
	float after = qvr::vr_agrunt_patience.value;
	if (g_->vr_ag_away > 0.0f)
	{
		if (!VR_AG_AwayOver (g_))
		{
			return;
		}
		g_.set (&qfields::vr_ag_idle_at, now - 60.0f); // (hemmed in, or you keep up with it: at you now)
	}
	if (qc::VR_AG_Rushing (g_))
	{
		const float d = qbi::vlen (E (e)->origin - g_->origin);
		g_.set (&qfields::vr_ag_rush_from, qbi::min_ (g_->vr_ag_rush_from, d));
		if (d > VR_AG_GiveUpFrom (g_) && qc::visible (g_, e) != 0.0f)
		{
			g_.set (&qfields::vr_ag_rush_till, 0.0f);
			g_.set (&qfields::vr_ag_rush_quit, now);
			if (qc::VR_AGG_HoldFire (g_) != 0.0f)
				qc::VR_AGG_Drop (g_); // (raised for you up close: it held its fire for up to 1.5 s after you had gone)
			g_.set (&qfields::vr_ag_idle_at, now); // (its patience anew)
			g_.set (&qfields::attack_finished, qbi::min_ (g_->attack_finished, now)); // (a blow's pause: not its gun's)
		}
		return;
	}
	bool held = after > 0.0f && qc::VR_AG_Ranges (g_, g_) != 0.0f && qc::visible (g_, e) != 0.0f;
	if (held)
	{
		const float d = qbi::vlen (E (e)->origin - g_->origin);
		constexpr float past = 40.0f, dodged = 0.3f; // (a launcher at the edge of its blast waited as well)
		// (too near, or backing off still, or its shot held back)
		held = d < G->vr_ag_rmin + past || g_->vr_ag_rback != 0.0f || now < g_->vr_ag_dodge_until + dodged;
		if (!held && d < G->vr_ag_rpref + past)
		{
			held = true; // (as near as it wants to be, but no shot: something low in its line. Twice as long)
			after = after * 2.0f;
		}
	}
	// (0: its first look at an enemy, nothing waited for yet: counted from 0 it rushed before its first shot)
	if (!held || g_->vr_ag_idle_at == 0.0f)
	{
		g_.set (&qfields::vr_ag_idle_at, now);
		return;
	}
	const float since = qbi::max_ (g_->vr_ag_idle_at, qbi::max_ (g_->attack_finished, g_->vr_ag_act_at));
	if (now > since + after)
	{
		g_.set (&qfields::vr_ag_rush_till, now + qvr::vr_agrunt_patience_rush.value);
		g_.set (&qfields::vr_ag_rush_from, qbi::vlen (E (e)->origin - g_->origin));
		g_.set (&qfields::vr_ag_rush_quit, 0.0f);
		g_.set (&qfields::vr_ag_dodge_until, 0.0f);
		g_.set (&qfields::vr_ag_rback, 0.0f);
	}
}

// Out to reach you up close but walking away from you or past you (ogrepress): the engine's chase (SV_NewChaseDir) never
// turns right round, so with you straight behind it, along one of the map's axes, an ogre went on away from you to the next
// wall; and as you slid along a wall it went to and fro. The way to you free for its body: about, and a step at you.
static bool VR_AG_TurnBack (Ent self, float step)
{
	QCPP_VM ();
	const Ent e = self->enemy;
	const glm::vec3 to = E (e)->origin - self->origin;
	const float yaw = bi::vectoyaw (to);
	if (qbi::cos ((self->ideal_yaw - yaw) * 0.0174532924f) > 0.34f) // (within 70 degrees of the way to you)
	{
		return false;
	}
	const glm::vec3 up (0.0f, 0.0f, 4.0f);
	bi::tracebox (self->origin + up, self->mins, self->maxs, E (e)->origin + up, 0.0f, self);
	if (G->trace_startsolid != 0.0f || (G->trace_fraction < 1.0f && G->trace_ent != e))
	{
		return false;
	}
	self.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	return qc::VR_AG_Walk (self, yaw, step) != 0.0f;
}

// How near an enemy sends humanoid `g_`, a gun in hand, at it (ogrereach): its blade drawn (VR_AGR_GunAxe) or its step in
// to a shove (VR_AG_ShoveClose).
static float VR_AG_RushFrom (Ent g_)
{
	QCPP_VM ();
	if (g_->vr_ag_gunaxe && g_->vr_ag_prop2)
	{
		return qc::VR_AGR_BladeFrom (g_);
	}
	return qc::VR_EnemyShove_Reach (g_) + qvr::vr_agrunt_shove_close.value * qc::VR_AM_Rush (g_->vr_ag_kind);
}

// vr_armedgrunt.qc:296
float VR_AG_Ranges (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Ranges);
	float s, wary, retreat, press, t0;
	int t1 = I (86981); // (read before written on a path: the VM's slot)
	// if(!cvar_hget(cvarh_vr_agrunt_range) || !g.vr_ag_prop || !g.enemy || g.enemy.health <= 0 || !VR_AG_RangeOf(g.vr_ag_wid))
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_range);
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (g_)->enemy));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (E (g_)->enemy)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_AG_RangeOf (E (g_)->vr_ag_wid));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_AM_Row(g.vr_ag_kind);
	if (qc::VR_AG_Rushing (g_))
	{
		return 0.0f; // (out of patience: no distance of its gun's kept, no backing off)
	}
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// float s = max(0, cvar_hget(cvarh_vr_agrunt_range_scale)) * vr_am_range;
	const float stand = qc::VR_AM_Stand (E (g_)->vr_ag_kind);
	s = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_range_scale)) * G->vr_am_range / stand;
	// float wary = s; // (its least and best's scale)
	wary = s;
	// vr_ag_rthreat = VR_AG_Threat(g, g.enemy);
	G->vr_ag_rthreat = qc::VR_AG_Threat (g_, E (g_)->enemy);
	// if(vr_ag_rthreat)
	if (G->vr_ag_rthreat != 0.0f)
	{
		// wary = wary * vr_am_range_threat;
		wary = wary * G->vr_am_range_threat;
	}
	// g.vr_ag_hp0 = max(g.vr_ag_hp0, g.health);
	g_.set (&qfields::vr_ag_hp0, qbi::max_ (E (g_)->vr_ag_hp0, E (g_)->health));
	// float retreat = VR_AGAI_Retreat(); // (vr_agrunt_ai_retreat: its least and its wariness; vr_armedgrunt_ai.qc)
	retreat = qc::VR_AGAI_Retreat ();
	// float press = VR_AGAI_Press();     // (vr_agrunt_ai_aggression: its best and most nearer)
	press = qc::VR_AGAI_Press (self);
	// if(g.health < min(0.9, 0.35 * retreat) * g.vr_ag_hp0)
	t0 = E (g_)->health;
	if (t0 < (qbi::min_ (0.899999976f, 0.349999994f * retreat) * E (g_)->vr_ag_hp0))
	{
		// wary = wary * 1.2; // (badly hurt: warier)
		wary = wary * 1.20000005f;
	}
	// vr_ag_rmin = max(vr_ag_rmin * wary * retreat, VR_AG_MinRange(g.vr_ag_wid) + 10);
	t0 = (G->vr_ag_rmin * wary) * retreat;
	if (stand > 1.0f)
	{
		// (it still backs off before it would go for you: its least stays past its rush, up to what it was at 1)
		constexpr float past = 16.0f;
		t0 = qbi::max_ (t0, qbi::min_ (t0 * stand, VR_AG_RushFrom (g_) + past));
	}
	t1 = QI (qc::VR_AG_FireMin (g_, E (g_)->vr_ag_wid) + 10.0f);
	G->vr_ag_rmin = qbi::max_ (t0, QF (t1));
	// vr_ag_rpref = max(vr_ag_rpref * wary * press, vr_ag_rmin + 40);
	G->vr_ag_rpref = qbi::max_ ((G->vr_ag_rpref * wary) * press, G->vr_ag_rmin + 40.0f);
	// vr_ag_rmax = max(vr_ag_rmax * s * press, vr_ag_rpref + 80);
	G->vr_ag_rmax = qbi::max_ ((G->vr_ag_rmax * s) * press, G->vr_ag_rpref + 80.0f);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:324
float VR_AG_RangeStep (Ent self, float yaw, float d)
{
	const FnFrame frame (fnum::VR_AG_RangeStep);
	// if(d <= 0)
	if (d <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_AG_Walk(yaw, d);
	return qc::VR_AG_Walk (self, yaw, d);
}

// vr_armedgrunt.qc:354
float VR_AG_MeleeLen (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_MeleeLen);
	float len, m, ternary;
	glm::vec3 size, hi;
	// float len = 0;
	len = 0.0f;
	// vector size = agweaponextent(p); // (its front end into vr_ag_wx_front)
	size = bi::agweaponextent (p);
	// if(size_y > 1)
	if (size.y > 1.0f)
	{
		// vector hi = vr_ag_wx_front;
		hi = G->vr_ag_wx_front;
		// len = max(0, hi_x);
		len = qbi::max_ (0.0f, hi.x);
	}
	// float m = vlen(weaponmuzzle(p) - p.origin);
	QSETV (OFS_RETURN, qc::weaponmuzzle (p));
	m = qbi::vlen (QV (OFS_RETURN) - E (p)->origin);
	// if(m >= 4 && m <= 80)
	if ((m >= 4.0f) && (m <= 80.0f))
	{
		// len = max(len, m);
		len = qbi::max_ (len, m);
	}
	// return len > 0 ? len : 24;
	if (len > 0.0f)
	{
		ternary = len;
		return ternary;
	}
	ternary = 24.0f;
	return ternary;
}

// vr_armedgrunt.qc:372
float VR_AG_MeleeStandoff (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_MeleeStandoff);
	float len, arm, body, ternary, t0, t1;
	int p, e, p2;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// entity e = g.enemy;
	e = E (g_)->enemy.ofs ();
	// if(!cvar_hget(cvarh_vr_agrunt_mspace) || !p || !e || e.health <= 0 || VR_AG_Class(g.vr_ag_wid) != VR_AG_CLASS_MELEE ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_mspace);
	t0 = t0 || QCPP_ENOT (p);
	t1 = QCPP_ENOT (e);
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = qc::VR_AG_Class (E (g_)->vr_ag_wid) != 1.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// g.vr_ag_wid == WID_CHAINSAW)
		t1 = E (g_)->vr_ag_wid == 14.0f;
	}
	t0 = t0 || t1;
	if (QI (t0))
	{
		// return 0;
		return 0.0f;
	}
	// float len = VR_AG_MeleeLen(p);
	len = qc::VR_AG_MeleeLen (Ent (p));
	// entity p2 = g.vr_ag_prop2;
	p2 = E (g_)->vr_ag_prop2.ofs ();
	// if(p2 && VR_AG_Class(p2.weapon) == VR_AG_CLASS_MELEE && p2.weapon != WID_CHAINSAW)
	if (p2)
	{
		t0 = qc::VR_AG_Class (E (p2)->weapon) == 1.0f;
	}
	if ((QF (p2) && t0) && E (p2)->weapon != 14.0f)
	{
		// len = min(len, VR_AG_MeleeLen(p2)); // (two blades swung in turn: the shorter's tip still meets you)
		len = qbi::min_ (len, qc::VR_AG_MeleeLen (Ent (p2)));
	}
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// float arm = max(12, vr_am_sh_r_x + vr_am_arm); // (its shoulder ahead of its middle, its arm to the wrist)
	arm = qbi::max_ (12.0f, G->vr_am_sh_r.x + G->vr_am_arm);
	// float body = (e.flags & FL_CLIENT) ? 12 : max(8, e.maxs_x * 0.75); // (your body's front: a torso, not your box's)
	if ((float)((int)E (e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary = 12.0f;
	}
	else
	{
		ternary = qbi::max_ (8.0f, E (e)->maxs.x * 0.75f);
	}
	body = ternary;
	// vr_ag_msp_len = len;
	G->vr_ag_msp_len = len;
	// vr_ag_msp_arm = arm;
	G->vr_ag_msp_arm = arm;
	// vr_ag_msp_raw = body + max(0, cvar_hget(cvarh_vr_agrunt_mspace_reach)) * (arm + len);
	G->vr_ag_msp_raw = body + (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_mspace_reach)) * (arm + len));
	// if(vr_ag_msp_raw < cvar_hget(cvarh_vr_agrunt_mspace_min))
	if (G->vr_ag_msp_raw < qbi::cvar_hget (G->cvarh_vr_agrunt_mspace_min))
	{
		// return 0; // (a short weapon: right up to you, as before)
		return 0.0f;
	}
	// return min(vr_ag_msp_raw, max(cvar_hget(cvarh_vr_agrunt_mspace_min), cvar_hget(cvarh_vr_agrunt_mspace_max)));
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_mspace_min);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_mspace_max);
	F (OFS_RETURN) = qbi::max_ (t0, F (OFS_RETURN));
	return qbi::min_ (G->vr_ag_msp_raw, F (OFS_RETURN));
}

// vr_armedgrunt.qc:402
float VR_AG_MeleeStart (Ent g_)
{
	const FnFrame frame (fnum::VR_AG_MeleeStart);
	float t0;
	// return max(VR_AG_GRIP_REACH + 10, VR_AG_MeleeStandoff(g) + 12);
	t0 = qc::VR_AG_MeleeStandoff (g_) + 12.0f;
	return qbi::max_ (62.0f, t0);
}

// The two boxes of a humanoid and its enemy (ogrereach). A walk's step is taken whole or not at all, so its run stops up
// to a step short of the boxes' meeting; and boxes meeting at a corner stand sqrt(2) times further apart, middle to
// middle, than side to side: a fixed distance to attack from is out of reach for some sizes and angles.
struct AgBoxes
{
	float gap; // how far apart they are, seen from above, along the axis they are furthest apart on (<= 0: they meet)
	float walk; // how far the humanoid must go straight at its enemy till they meet
	bool level; // neither is wholly above the other
};

static AgBoxes VR_AG_Boxes (Ent g_)
{
	const Ent e = g_->enemy;
	const glm::vec3 to = qc::VR_AI_Origin (g_, e) - g_->origin;
	const float flat = qbi::sqrt (to.x * to.x + to.y * to.y);
	AgBoxes b {-1000.0f, 0.0f, true};
	for (int i = 0; i < 2; i++)
	{
		const float gap = to[i] > 0.0f ? (to[i] + e->mins[i]) - g_->maxs[i] : g_->mins[i] - (to[i] + e->maxs[i]);
		b.gap = qbi::max_ (b.gap, gap);
		if (gap > 0.0f)
		{
			b.walk = qbi::max_ (b.walk, gap * flat / qbi::fabs (to[i]));
		}
	}
	b.level = to.z + e->mins.z < g_->maxs.z && to.z + e->maxs.z > g_->mins.z;
	return b;
}

// Humanoid `g_` and its enemy stand body to body, `within` units of its walk (1: it can get no nearer, VR_AG_CloseIn has
// taken the last step).
bool VR_AG_BodiesMet (Ent g_, float within)
{
	const AgBoxes b = VR_AG_Boxes (g_);
	return b.level && b.walk <= within;
}

// The distance (its middle to its enemy's) humanoid `g_` starts its fists' or melee weapon's attack from; nearer still
// when the two bodies meet (VR_AG_BodiesMet).
float VR_AG_MeleeFrom (Ent g_)
{
	if (g_->vr_ag_wid == armed::chainsaw)
	{
		return qvr::vr_agrunt_saw_start.value;
	}
	return qc::VR_AG_Class (g_->vr_ag_wid) == armed::classMelee ? qc::VR_AG_MeleeStart (g_) : armed::gripReach;
}

// The last step of a fists' or melee weapon's holder: its run's step (`dist`) no longer fits between the two bodies and
// its attack does not start from here, so it walks just what is left. True: it walked.
bool VR_AG_CloseIn (Ent self, float dist)
{
	const float c = qc::VR_AG_Class (self->vr_ag_wid);
	if ((c != armed::classFists && c != armed::classMelee) || !self->enemy || self->vr_ag_seek || self->vr_ag_tug_pl)
	{
		return false;
	}
	const AgBoxes b = VR_AG_Boxes (self);
	if (!b.level || b.walk <= 1.0f || b.gap > dist + 2.0f) // (2: SV_CloseEnough's boxes are a unit wider each)
	{
		return false;
	}
	const glm::vec3 to = qc::VR_AI_Origin (self, self->enemy) - self->origin;
	if (qbi::vlen (to) < qc::VR_AG_MeleeFrom (self))
	{
		return false;
	}
	self.set (&qfields::ideal_yaw, bi::vectoyaw (to));
	bi::ChangeYaw ();
	return bi::walkmove (self->ideal_yaw, qbi::min_ (dist, b.walk - 0.5f)) != 0.0f;
}

// vr_armedgrunt.qc:414
float VR_AG_BlowBase (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlowBase);
	float ternary, t0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// vr_ag_blow_arm = max(12, vr_am_sh_r_x + vr_am_arm);
	t0 = G->vr_am_sh_r.x + G->vr_am_arm;
	G->vr_ag_blow_arm = qbi::max_ (12.0f, t0);
	// vr_ag_blow_len = (p && VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE) ? VR_AG_MeleeLen(p) : 0;
	if (p)
	{
		t0 = qc::VR_AG_Class (E (p)->weapon) == 1.0f;
	}
	if (p.bits () && t0)
	{
		t0 = qc::VR_AG_MeleeLen (p);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_ag_blow_len = ternary;
	// if(VR_AGP_Bayonet(p))
	t0 = qc::VR_AGP_Bayonet (p) != 0.0f;
	if (QI (t0))
	{
		// vr_ag_blow_len = VR_AG_MeleeLen(p) + 6.5; // (a bayonet's thrust: the gun and its blade reach, agbayonet)
		G->vr_ag_blow_len = qc::VR_AG_MeleeLen (p) + 6.5f;
	}
	// return max(VR_AG_GRIP_REACH + 10, 12 + vr_ag_blow_arm + vr_ag_blow_len + cvar_hget(cvarh_vr_enemy_melee_ag_reach));
	t0 = (12.0f + G->vr_ag_blow_arm) + G->vr_ag_blow_len;
	t0 = t0 + qbi::cvar_hget (G->cvarh_vr_enemy_melee_ag_reach);
	return qbi::max_ (62.0f, t0);
}

// vr_armedgrunt.qc:429
float VR_AG_BlowLands (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlowLands);
	float lands;
	int ternary, t0;
	glm::vec3 to;
	// entity os = self;
	// self = g;
	const SelfScope selfScope (g_);
	// float lands = TRUE;
	lands = G->TRUE_;
	// if(self.enemy && VR_MeleeArc_On())
	t0 = E (G->self)->enemy.ofs ();
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_MeleeArc_On (game::self ());
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// vector to = VR_AI_Origin(self.enemy) - self.origin;
		QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
		to = QV (OFS_RETURN) - E (G->self)->origin;
		// to_z = 0;
		to.z = 0.0f;
		// lands = VR_MeleeBlow(vlen(to) <= VR_MeleeReach(VR_AG_BlowBase(g, p)), FALSE, FALSE);
		t0 = QI (qbi::vlen (to));
		F (OFS_PARM0) = QF (t0) <= qc::VR_MeleeReach (game::self (), qc::VR_AG_BlowBase (g_, p));
		F (OFS_PARM1) = G->cVR_OffHand;
		F (OFS_PARM2) = G->cVR_OffHand;
		QCPP_CALL (650733, 3, qct::VR_MeleeBlow);
		lands = F (OFS_RETURN);
		// if(cvar_hget(cvarh_vr_enemy_melee_arc_debug))
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_enemy_melee_arc_debug) != 0.0f);
		if (t0)
		{
			// p ? p.netname : "fist", vlen(to), self.vr_melee_blow_reach, vr_ag_blow_arm, vr_ag_blow_len));
			if (p)
			{
				ternary = E (p)->netname.id ();
			}
			else
			{
				ternary = qstr::fist.id ();
			}
			F (OFS_RETURN) = qbi::vlen (to);
			bi::bprint (bi::sprintf (qstr::meleearc_s_s_blow_at_0f,
			                         E (G->self)->classname.bits (),
			                         ternary,
			                         F (OFS_RETURN),
			                         E (G->self)->vr_melee_blow_reach,
			                         G->vr_ag_blow_arm,
			                         G->vr_ag_blow_len));
		}
		// self = os;
	}
	// return lands;
	return lands;
}

// vr_armedgrunt.qc:450
float VR_AG_MeleeSpaceMove (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_MeleeSpaceMove);
	float s, d, step, t0;
	glm::vec3 to;
	// float s = VR_AG_MeleeStandoff(self);
	s = qc::VR_AG_MeleeStandoff (self);
	// if(s <= 0 || !enemy_vis || self.vr_ag_tug_pl)
	t0 = (s <= 0.0f) || (!G->enemy_vis);
	if (t0 || self->vr_ag_tug_pl.bits ())
	{
		// return FALSE;
		return 0.0f;
	}
	// vector to = VR_AI_Origin(self.enemy) - self.origin;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	to = QV (OFS_RETURN) - self->origin;
	// to_z = 0;
	to.z = 0.0f;
	// float d = vlen(to);
	d = qbi::vlen (to);
	// if(d > s + VR_AG_MSP_BAND)
	if (d > (s + qk::VR_AG_MSP_BAND))
	{
		// return FALSE; // (far: on along its path, as before)
		return 0.0f;
	}
	// self.ideal_yaw = enemy_yaw;
	self.set (&qfields::ideal_yaw, G->enemy_yaw);
	// ChangeYaw(); // (facing you all the while)
	bi::ChangeYaw ();
	// if(d <= s + 1)
	if (d <= (s + 1.0f))
	{
		// vr_ag_msp_holds = vr_ag_msp_holds + 1;
		G->vr_ag_msp_holds = G->vr_ag_msp_holds + 1.0f;
		// return TRUE; // (at its standoff, or you stepped in: it holds its ground)
		return G->TRUE_;
	}
	// float step = min(dist * max(0, cvar_hget(cvarh_vr_agrunt_mspace_speed)), d - s);
	t0 = dist * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_mspace_speed));
	step = qbi::min_ (t0, d - s);
	// if(step > 0.25 && VR_AG_Walk(self.ideal_yaw, step))
	if (step > 0.25f && qc::VR_AG_Walk (self, self->ideal_yaw, step))
	{
		// vr_ag_msp_closes = vr_ag_msp_closes + 1;
		G->vr_ag_msp_closes = G->vr_ag_msp_closes + 1.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE; // (blocked: its path, as before)
	return 0.0f;
}

// vr_armedgrunt.qc:484
float VR_AG_RangeMove (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RangeMove);
	float lev, d, yaw, side, ternary, sp, ternary_77506, t0;
	int t1 = I (86981); // (read before written on a path: the VM's slot)
	int t2;
	// float lev = cvar_hget(cvarh_vr_nav_level);
	lev = qbi::cvar_hget (G->cvarh_vr_nav_level);
	// if(lev > 0 && fabs((self.enemy.origin_z + self.enemy.mins_z) - (self.origin_z + self.mins_z)) > lev &&
	t0 = lev > 0.0f;
	if (QI (t0))
	{
		t1 = QI (E (self->enemy)->origin.z + E (self->enemy)->mins.z);
		t1 = QI (qbi::fabs (QF (t1) - (self->origin.z + self->mins.z)) > lev);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// VR_NAV_Step(dist * VR_AG_Speed()))
		F (OFS_RETURN) = qc::VR_NAV_Step (self, dist * qc::VR_AG_Speed (self));
	}
	if (t0 && F (OFS_RETURN))
	{
		// vr_ag_range_paths = vr_ag_range_paths + 1;
		G->vr_ag_range_paths = G->vr_ag_range_paths + 1.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// if(!enemy_vis || !VR_AG_Ranges(self))
	t0 = !G->enemy_vis;
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_AG_Ranges (self, self));
	}
	if (t0 || QF (t1))
	{
		// self.vr_ag_rback = 0;
		self.set (&qfields::vr_ag_rback, 0.0f);
		if (G->enemy_vis != 0.0f && VR_AG_TurnBack (self, dist * qc::VR_AG_Speed (self)))
		{
			return G->TRUE_;
		}
		// return VR_AG_MeleeSpaceMove(dist); // (a melee weapon: its standoff; vr_agrunt_mspace)
		return qc::VR_AG_MeleeSpaceMove (self, dist);
	}
	// float d = vlen(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	d = qbi::vlen (QV (OFS_RETURN) - self->origin);
	// if(d > vr_ag_rmax)
	if (d > G->vr_ag_rmax)
	{
		// self.vr_ag_rback = 0;
		self.set (&qfields::vr_ag_rback, 0.0f);
		// return FALSE; // (far: on along its path, as before)
		return 0.0f;
	}
	// float yaw = enemy_yaw;
	yaw = G->enemy_yaw;
	// self.ideal_yaw = yaw;
	self.set (&qfields::ideal_yaw, yaw);
	// ChangeYaw(); // (facing him all the while)
	bi::ChangeYaw ();
	// float side = self.lefty ? 1 : -1;
	if (self->lefty != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	side = ternary;
	// if(d < vr_ag_rmin || (self.vr_ag_rback && d < (vr_ag_rmin + vr_ag_rpref) * 0.5))
	t0 = d < G->vr_ag_rmin;
	if (!QI (t0))
	{
		t1 = QI (self->vr_ag_rback);
		t2 = QI (QF (t1) != 0.0f);
		if (t2)
		{
			t2 = QI (d < ((G->vr_ag_rmin + G->vr_ag_rpref) * 0.5f));
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	if (t0 || QF (t1))
	{
		// self.vr_ag_rback = 1;
		self.set (&qfields::vr_ag_rback, 1.0f);
		// float sp = dist * (vr_ag_rthreat ? 1 : 0.85);
		if (G->vr_ag_rthreat != 0.0f)
		{
			ternary_77506 = 1.0f;
		}
		else
		{
			ternary_77506 = 0.850000024f;
		}
		sp = dist * ternary_77506;
		// if(VR_AG_RangeStep(yaw + 180 + 30 * side, sp) || VR_AG_RangeStep(yaw + 180 - 30 * side, sp) ||
		t0 = qc::VR_AG_RangeStep (self, (yaw + 180.0f) + (30.0f * side), sp);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_AG_RangeStep (self, (yaw + 180.0f) - (30.0f * side), sp);
		}
		t0 = t0 || F (OFS_RETURN);
		if (!QI (t0))
		{
			// VR_AG_RangeStep(yaw + 90 * side, sp))
			F (OFS_RETURN) = qc::VR_AG_RangeStep (self, yaw + (90.0f * side), sp);
		}
		if (t0 || F (OFS_RETURN))
		{
			// vr_ag_range_backs = vr_ag_range_backs + 1;
			G->vr_ag_range_backs = G->vr_ag_range_backs + 1.0f;
			// return TRUE;
			return G->TRUE_;
		}
		// self.lefty = !self.lefty;
		self.set (&qfields::lefty, !self->lefty);
		// if(VR_AG_RangeStep(yaw - 90 * side, sp))
		t0 = qc::VR_AG_RangeStep (self, yaw - (90.0f * side), sp) != 0.0f;
		if (QI (t0))
		{
			// vr_ag_range_backs = vr_ag_range_backs + 1;
			G->vr_ag_range_backs = G->vr_ag_range_backs + 1.0f;
			// return TRUE;
			return G->TRUE_;
		}
		// self.vr_ag_rback = 0;
		self.set (&qfields::vr_ag_rback, 0.0f);
		// return FALSE; // (hemmed in: as before, its shove and its butt up close)
		return 0.0f;
	}
	// self.vr_ag_rback = 0;
	self.set (&qfields::vr_ag_rback, 0.0f);
	// if(d > vr_ag_rpref + 40)
	if (d > (G->vr_ag_rpref + 40.0f))
	{
		// return VR_AG_RangeStep(yaw + 35 * side, dist);
		return qc::VR_AG_RangeStep (self, yaw + (35.0f * side), dist);
	}
	// if(time > self.vr_ag_rflip)
	if (G->time > self->vr_ag_rflip)
	{
		// self.vr_ag_rflip = time + 1.5 + random() * 2;
		t0 = G->time + 1.5f;
		t1 = QI (qbi::random () * 2.0f);
		t0 = t0 + QF (t1);
		self.set (&qfields::vr_ag_rflip, t0);
		// if(random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// self.lefty = !self.lefty;
			self.set (&qfields::lefty, !self->lefty);
			// side = -side;
			side = 0.0f - side;
		}
		// if(!VR_AG_RangeStep(yaw + 90 * side, dist * 0.6))
	}
	t0 = qc::VR_AG_RangeStep (self, yaw + (90.0f * side), dist * 0.600000024f);
	if (!QI (t0))
	{
		// self.lefty = !self.lefty;
		self.set (&qfields::lefty, !self->lefty);
		// VR_AG_RangeStep(yaw - 90 * side, dist * 0.6);
		qc::VR_AG_RangeStep (self, yaw - (90.0f * side), dist * 0.600000024f);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:566
float VR_AG_ShoveClose (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShoveClose);
	float t2 = F (86981); // (read before written on a path: the VM's slot)
	float close, t0;
	int e;
	glm::vec3 to;
	// float close = cvar_hget(cvarh_vr_agrunt_shove_close);
	close = qbi::cvar_hget (G->cvarh_vr_agrunt_shove_close);
	// entity e = g.enemy;
	e = E (g_)->enemy.ofs ();
	// if(close <= 0 || !cvar_hget(cvarh_vr_enemy_shove) || !g.vr_ag_prop || !VR_AG_HasRanges(g.vr_ag_wid) || !g.th_vrshove ||
	t0 = close <= 0.0f;
	if (!QI (t0))
	{
		t2 = !qbi::cvar_hget (G->cvarh_vr_enemy_shove);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = QCPP_ENOT (E (g_)->vr_ag_prop);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !qc::VR_AG_HasRanges (E (g_)->vr_ag_wid);
	}
	t0 = (t0 || t2) || !qc::VR_EnemyShove_Can (Ent (g_));
	// g.vr_oblivious || !(e.flags & FL_CLIENT) || e.health <= 0 || (e.flags & FL_NOTARGET) || time < g.vr_eshove_next ||
	t2 = E (g_)->vr_oblivious;
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = !(float)((int)E (e)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = E (e)->health <= 0.0f;
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = (float)((int)E (e)->flags & (int)G->VR_HANDGUARD_MAIN_);
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		t2 = G->time < E (g_)->vr_eshove_next;
	}
	t0 = t0 || t2;
	if (!QI (t0))
	{
		// !VR_EnemyShove_Ready(g) || g.vr_ag_tug_pl || g.vr_ag_gunaxe)
		t2 = !qc::VR_EnemyShove_Ready (g_);
	}
	t0 = t0 || t2;
	t0 = t0 || E (g_)->vr_ag_tug_pl.bits ();
	if (t0 || (E (g_)->vr_ag_gunaxe && E (g_)->vr_ag_prop2))
	{
		// return FALSE; // (a gun and an axe: its axe up close, not a shove: VR_AGR_GunAxe; the axe lost: a shove)
		return 0.0f;
	}
	// vector to = e.origin - g.origin;
	to = E (e)->origin - E (g_)->origin;
	// if(fabs(to_z) > VR_ESHOVE_HEIGHT)
	if (qbi::fabs (to.z) > qk::VR_ESHOVE_HEIGHT)
	{
		// return FALSE;
		return 0.0f;
	}
	// to_z = 0;
	to.z = 0.0f;
	// return vlen(to) <= VR_EnemyShove_Reach(g) + close && visible(e);
	t0 = qbi::vlen (to);
	if (qc::VR_AG_MinRange (E (g_)->vr_ag_wid) <= 0.0f)
	{
		close = close * qc::VR_AM_Rush (E (g_)->vr_ag_kind); // (a launcher's holder: no further into its blast)
	}
	if (E (g_)->vr_ag_away > 0.0f)
	{
		close = 0.0f; // (it has shoved you off: only you really in its reach again)
	}
	t2 = qc::VR_EnemyShove_Reach (g_) + close;
	t0 = t0 <= t2 || qc::VR_AG_Rushing (g_); // (out of patience: from any distance)
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::visible (self, Ent (e));
	}
	return t0 && F (OFS_RETURN);
}

// vr_armedgrunt.qc:586
float VR_AG_ShoveCloseIn (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShoveCloseIn);
	float t2 = F (86981); // (read before written on a path: the VM's slot)
	float d, reach, step;
	int t0;
	glm::vec3 to;
	// if(!self.enemy || !VR_AG_ShoveClose(self))
	t0 = QI (QCPP_ENOT (E (G->self)->enemy));
	if (!t0)
	{
		t2 = !qc::VR_AG_ShoveClose (game::self (), G->self);
	}
	if (QF (t0) || t2)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_EnemyShove_Check())
	t0 = QI (qc::VR_EnemyShove_Check () != 0.0f);
	if (t0)
	{
		// vr_ag_close_shoves = vr_ag_close_shoves + 1;
		G->vr_ag_close_shoves = G->vr_ag_close_shoves + 1.0f;
		// return TRUE; // (its shove started: its own think now)
		return G->TRUE_;
	}
	// vector to = self.enemy.origin - self.origin;
	to = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// float d = vlen(to);
	d = qbi::vlen (to);
	// self.ideal_yaw = vectoyaw(to);
	game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (to));
	// ChangeYaw(); // (facing you: its shove wants you ahead)
	bi::ChangeYaw ();
	// float reach = VR_EnemyShove_Reach(self);
	reach = qc::VR_EnemyShove_Reach (G->self);
	if (d <= reach)
	{
		bi::ChangeYaw (); // (in its reach: about twice as fast)
		if (qc::VR_EnemyShove_Check () != 0.0f)
		{
			G->vr_ag_close_shoves = G->vr_ag_close_shoves + 1.0f;
			return G->TRUE_;
		}
	}
	// float step = min(dist, d - (reach - 12)); // (into its reach, a little inside it)
	step = qbi::min_ (dist, d - (reach - 12.0f));
	// if(step > 0.5 && VR_AG_Walk(self.ideal_yaw, step))
	t0 = QI (step > 0.5f);
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_AG_Walk (game::self (), E (G->self)->ideal_yaw, step);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// vr_ag_close_steps = vr_ag_close_steps + 1;
		G->vr_ag_close_steps = G->vr_ag_close_steps + 1.0f;
		// self.vr_ag_rback = 0;
		game::self ().set (&qfields::vr_ag_rback, 0.0f);
		if (qc::VR_EnemyShove_Check () != 0.0f) // (in its reach now: at once)
		{
			G->vr_ag_close_shoves = G->vr_ag_close_shoves + 1.0f;
		}
		// return TRUE;
		return G->TRUE_;
	}
	// if(d > reach)
	if (d > reach)
	{
		// return FALSE; // (blocked short of its reach: as before)
		return 0.0f;
	}
	// vr_ag_close_holds = vr_ag_close_holds + 1; // (in its reach: holding its fire for the shove's delay)
	G->vr_ag_close_holds = G->vr_ag_close_holds + 1.0f;
	// self.vr_ag_rback = 0;
	game::self ().set (&qfields::vr_ag_rback, 0.0f);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:621
float VR_AG_WalkFire (Ent self, float dt, float firing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WalkFire);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float v, d, yaw, step, side, ternary, back, ternary_77508, ternary_77509, t0;
	bool t2;
	// float v = cvar_hget(cvarh_vr_agrunt_range_walkfire);
	v = qbi::cvar_hget (G->cvarh_vr_agrunt_range_walkfire);
	// if(v <= 0 || self.health <= 0 || time - self.vr_ag_rwalk_at < 0.09 || !VR_AG_Ranges(self) || !visible(self.enemy))
	t0 = v <= 0.0f;
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (G->time - self->vr_ag_rwalk_at) < 0.0900000036f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_AG_Ranges (self, self);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::visible (self, self->enemy);
	}
	if (t0 || t1)
	{
		// return FALSE; // (once a frame: an aim cone's wait calls its frame again)
		return 0.0f;
	}
	// self.vr_ag_rwalk_at = time;
	self.set (&qfields::vr_ag_rwalk_at, G->time);
	// if(VR_AG_ShoveClose(self))
	t0 = qc::VR_AG_ShoveClose (self, self) != 0.0f;
	if (QI (t0))
	{
		// return FALSE; // (you up close: not backing off, its shove next: VR_AG_ShoveCloseIn)
		return 0.0f;
	}
	// float d = vlen(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	d = qbi::vlen (QV (OFS_RETURN) - self->origin);
	// if(VR_AGR_AxeNear(self, d))
	t0 = qc::VR_AGR_AxeNear (self, d) != 0.0f;
	if (QI (t0))
	{
		// return FALSE; // (you up close: its axe next)
		return 0.0f;
	}
	// float yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	yaw = bi::vectoyaw (QV (OFS_RETURN) - self->origin);
	// float step = v * dt;
	step = v * dt;
	if (self->vr_ag_away > 0.0f && qc::VR_AG_MinRange (self->vr_ag_wid) > 0.0f)
	{
		// (its shove has pushed you off: backing off at its run till its shot, or you were in its blast again by then)
		return qc::VR_AG_RangeStep (self, yaw + 180.0f, qc::VR_AM_RunStep (self, 0.0f) * dt * 10.0f);
	}
	// float side = self.lefty ? 1 : -1;
	if (self->lefty != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	side = ternary;
	// if(d < vr_ag_rmin || (!firing && d < vr_ag_rpref && VR_AGAI_Retreat() > 0))
	t0 = d < G->vr_ag_rmin;
	if (!QI (t0))
	{
		t2 = d < G->vr_ag_rpref;
		t1 = ((!firing) && t2) && qc::VR_AGAI_Retreat () > 0.0f;
	}
	if (t0 || t1)
	{
		// float back = d < vr_ag_rmin ? (vr_ag_rthreat ? 1.6 : 1.3) : 1;
		if (d < G->vr_ag_rmin)
		{
			if (G->vr_ag_rthreat != 0.0f)
			{
				ternary_77508 = 1.60000002f;
			}
			else
			{
				ternary_77508 = 1.29999995f;
			}
			ternary_77509 = ternary_77508;
		}
		else
		{
			ternary_77509 = 1.0f;
		}
		back = ternary_77509;
		// if(VR_AG_RangeStep(yaw + 180, step * back))
		t0 = qc::VR_AG_RangeStep (self, yaw + 180.0f, step * back) != 0.0f;
		if (QI (t0))
		{
			// vr_ag_range_backs = vr_ag_range_backs + 1;
			G->vr_ag_range_backs = G->vr_ag_range_backs + 1.0f;
			// return TRUE;
			return G->TRUE_;
		}
		// return VR_AG_RangeStep(yaw + 90 * side, step * 0.6);
		return qc::VR_AG_RangeStep (self, yaw + (90.0f * side), step * 0.600000024f);
	}
	// if(!firing)
	if (!QI (firing))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(d > vr_ag_rpref + 40)
	if (d > (G->vr_ag_rpref + 40.0f))
	{
		// return VR_AG_Class(self.vr_ag_wid) != VR_AG_CLASS_EXPLOSIVE && VR_AG_RangeStep(yaw + 20 * side, step);
		t0 = qc::VR_AG_Class (self->vr_ag_wid) != 3.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AG_RangeStep (self, yaw + (20.0f * side), step);
		}
		return t0 && F (OFS_RETURN);
	}
	// return VR_AG_RangeStep(yaw + 90 * side, step * 0.6);
	return qc::VR_AG_RangeStep (self, yaw + (90.0f * side), step * 0.600000024f);
}

// vr_armedgrunt.qc:683
float VR_AG_Decode (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Decode);
	float ternary, ternary_77501, kind, t0;
	// vr_ag_dec_wid = code;
	G->vr_ag_dec_wid = code;
	// vr_ag_dec_flags = 0;
	G->vr_ag_dec_flags = 0.0f;
	// vr_ag_dec_up = 0;
	G->vr_ag_dec_up = 0.0f;
	// if(code == VR_AG_CODE_SHADOWAXE || code == VR_AG_CODE_WIDOWMAKER || code == VR_AG_CODE_PLASMAGUN)
	t0 = (code == G->VR_AG_CODE_SHADOWAXE_) || (code == G->VR_AG_CODE_WIDOWMAKER_);
	if (t0 || (code == G->VR_AG_CODE_PLASMAGUN_))
	{
		// vr_ag_dec_wid = code == VR_AG_CODE_SHADOWAXE ? WID_AXE : code == VR_AG_CODE_WIDOWMAKER ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
		if (code == G->VR_AG_CODE_SHADOWAXE_)
		{
			ternary = 2.0f;
		}
		else
		{
			if (code == G->VR_AG_CODE_WIDOWMAKER_)
			{
				ternary_77501 = 5.0f;
			}
			else
			{
				ternary_77501 = 11.0f;
			}
			ternary = ternary_77501;
		}
		G->vr_ag_dec_wid = ternary;
		// vr_ag_dec_up = AD_UpgradeFor(vr_ag_dec_wid);
		G->vr_ag_dec_up = qc::AD_UpgradeFor (G->vr_ag_dec_wid);
		// return vr_ad_data && VR_AD_FeatureScope(AD_UpgradeScope()); // (elsewhere a plain one: not this)
		if (G->vr_ad_data != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ());
		}
		return G->vr_ad_data && F (OFS_RETURN);
	}
	// if(code == VR_AG_CODE_HKSWORD)
	if (code == qk::VR_AG_CODE_HKSWORD)
	{
		// vr_ag_dec_wid = WID_SWORD;
		G->vr_ag_dec_wid = 13.0f;
		// vr_ag_dec_flags = QVR_WPNFLAG_USE_SECONDARY_AMMO; // (weapon_hknight_sword's: the player's own, every campaign)
		G->vr_ag_dec_flags = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
		// return TRUE;
		return G->TRUE_;
	}
	// if(code == VR_AG_CODE_DAGGER)
	if (code == qk::VR_AG_CODE_DAGGER)
	{
		// vr_ag_dec_wid = WID_SWORD;
		G->vr_ag_dec_wid = 13.0f;
		// vr_ag_dec_flags = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); // (weapon_dagger's)
		G->vr_ag_dec_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		// return TRUE;
		return G->TRUE_;
	}
	// if(code == VR_AG_CODE_SPEAR)
	if (code == VR_AG_CODE_DRILL)
	{
		G->vr_ag_dec_wid = 14.0f; // (weapon_drill's: the chainsaw's id with the secondary flag, every campaign)
		G->vr_ag_dec_flags = qk::QVR_WPNFLAG_USE_SECONDARY_AMMO;
		return G->TRUE_;
	}
	if (code == VR_AG_CODE_ROTARY || code == VR_AG_CODE_LANCE)
	{
		G->vr_ag_dec_wid = code == VR_AG_CODE_ROTARY ? 5.0f : 11.0f;
		G->vr_ag_dec_up = -qc::DW_VariantFor (G->vr_ag_dec_wid); // (below 0: Dwell's variant, VR_AG_DecodedInst)
		return qc::DW_Data () != 0.0f && qc::VR_Pack_WeaponAvailable (G->vr_ag_dec_wid) != 0.0f;
	}
	if (code == qk::VR_AG_CODE_SPEAR)
	{
		// vr_ag_dec_wid = WID_SWORD;
		G->vr_ag_dec_wid = 13.0f;
		// vr_ag_dec_flags = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR); // (weapon_spear's)
		G->vr_ag_dec_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		// return TRUE;
		return G->TRUE_;
	}
	// if(code > VR_AG_CODE_ADMELEE && code <= VR_AG_CODE_ADMELEE + VR_ADMELEE_JUDGE) // (the flail, 11: not a grunt's)
	if ((code > G->BOT_PARRY_NEAR_) && (code <= 120.0f))
	{
		// float kind = code - VR_AG_CODE_ADMELEE;
		kind = code - qk::VR_AG_CODE_ADMELEE;
		// vr_ag_dec_wid = WID_SWORD;
		G->vr_ag_dec_wid = 13.0f;
		// vr_ag_dec_flags = VR_ADMelee_Flags(kind);
		G->vr_ag_dec_flags = qc::VR_ADMelee_Flags (kind);
		// if(kind == VR_ADMELEE_PHANTOM)
		if (kind == qk::VR_ADMELEE_PHANTOM)
		{
			// return VR_Has("progs/sword.mdl"); // (the Phantom Swordsman's: Rogue's data, AD's or not)
			return qc::VR_Has (qstr::progs_sword_mdl);
		}
		// return cvar_hget(cvarh_vr_ad_mounted) != 0;
		t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted) != 0.0f;
		return t0;
	}
	// return VR_AG_Usable(code);
	return qc::VR_AG_Usable (code);
}

// The variant the last decoded code asks for, on its weapon's record: vr_ag_dec_up, AD's upgrade (above 0) or Dwell's
// weapon (below 0).
void VR_AG_DecodedInst (Ent inst)
{
	QCPP_VM ();
	if (G->vr_ag_dec_up < 0.0f)
	{
		inst.set (&qfields::wi_dwvar, -G->vr_ag_dec_up);
		return;
	}
	inst.set (&qfields::wi_adup, G->vr_ag_dec_up);
}

// vr_armedgrunt.qc:727
Str VR_AG_NameOf (float wid, float flags, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_NameOf);
	float t1 = F (86981); // (read before written on a path: the VM's slot)
	float t0;
	// if(wid < 0) { return "fists"; }
	if (wid < 0.0f)
	{
		return qstr::fists;
	}
	// if(inst && inst.wi_dwvar && DW_VariantFor(wid) == inst.wi_dwvar) { return DW_VariantName(inst.wi_dwvar); } // (Dwell's weapons: dw_items.qc)
	t0 = inst.bits () && E (inst)->wi_dwvar;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::DW_VariantFor (wid);
		t1 = F (OFS_RETURN) == E (inst)->wi_dwvar;
	}
	if (t0 && t1)
	{
		return qc::DW_VariantName (E (inst)->wi_dwvar);
	}
	// if(inst && inst.wi_adup && vr_ad_data)
	if ((inst.bits () && E (inst)->wi_adup) && G->vr_ad_data)
	{
		// if(wid == WID_AXE) { return "Shadow Axe"; }
		if (wid == 2.0f)
		{
			return qstr::shadow_axe;
		}
		// if(wid == WID_SUPER_SHOTGUN) { return "Widowmaker"; }
		if (wid == 5.0f)
		{
			return qstr::widowmaker;
		}
		// if(wid == WID_LIGHTNING) { return "Plasma Gun"; }
		if (wid == 11.0f)
		{
			return qstr::plasma_gun;
		}
		// if(VR_IsADGun(wid)) { return VR_ADGun_Name(wid); }
	}
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_ADGun_Name (wid);
	}
	// return WeaponNameOf(wid, flags);
	return qc::WeaponNameOf (wid, flags);
}

// vr_armedgrunt.qc:741
void VR_AG_PoolAdd (float code, float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PoolAdd);
	// if(w <= 0 || !VR_AG_Decode(code))
	if (w <= 0.0f || !qc::VR_AG_Decode (code))
	{
		// return;
		return;
	}
	// vr_ag_pool_total = vr_ag_pool_total + w;
	G->vr_ag_pool_total = G->vr_ag_pool_total + w;
	// if(random() * vr_ag_pool_total < w)
	F (OFS_RETURN) = qbi::random ();
	if ((F (OFS_RETURN) * G->vr_ag_pool_total) < w)
	{
		// vr_ag_pool_pick = code;
		G->vr_ag_pool_pick = code;
	}
	// };
}

// vr_armedgrunt.qc:755
float VR_AG_PickWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PickWeapon);
	float k, ternary, t0;
	bool t1;
	// vr_ag_pool_total = 0;
	G->vr_ag_pool_total = 0.0f;
	// vr_ag_pool_pick = -1;
	G->vr_ag_pool_pick = -1.0f;
	// VR_AG_PoolAdd(WID_FIST, cvar_hget(cvarh_vr_agrunt_w_fists));
	qc::VR_AG_PoolAdd (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_fists));
	// VR_AG_PoolAdd(WID_AXE, cvar_hget(cvarh_vr_agrunt_w_axe));
	qc::VR_AG_PoolAdd (2.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_axe));
	// VR_AG_PoolAdd(WID_SWORD, cvar_hget(cvarh_vr_agrunt_w_sword));
	qc::VR_AG_PoolAdd (13.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_sword));
	// VR_AG_PoolAdd(VR_AG_CODE_DAGGER, cvar_hget(cvarh_vr_agrunt_w_dagger));
	qc::VR_AG_PoolAdd (G->ad_PARTICLE_STYLE_MEGAH, qbi::cvar_hget (G->cvarh_vr_agrunt_w_dagger));
	// VR_AG_PoolAdd(WID_CROWBAR, cvar_hget(cvarh_vr_agrunt_w_crowbar));
	qc::VR_AG_PoolAdd (17.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_crowbar));
	// VR_AG_PoolAdd(WID_CHAINSAW, cvar_hget(cvarh_vr_agrunt_w_chainsaw));
	qc::VR_AG_PoolAdd (14.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_chainsaw));
	// VR_AG_PoolAdd(WID_SHOTGUN, cvar_hget(cvarh_vr_agrunt_w_shotgun));
	qc::VR_AG_PoolAdd (4.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_shotgun));
	// VR_AG_PoolAdd(WID_SUPER_SHOTGUN, cvar_hget(cvarh_vr_agrunt_w_ssg));
	qc::VR_AG_PoolAdd (5.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_ssg));
	// VR_AG_PoolAdd(WID_NAILGUN, cvar_hget(cvarh_vr_agrunt_w_nailgun));
	qc::VR_AG_PoolAdd (6.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_nailgun));
	// VR_AG_PoolAdd(WID_SUPER_NAILGUN, cvar_hget(cvarh_vr_agrunt_w_sng));
	qc::VR_AG_PoolAdd (7.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_sng));
	// VR_AG_PoolAdd(WID_GRENADE_LAUNCHER, cvar_hget(cvarh_vr_agrunt_w_gl));
	qc::VR_AG_PoolAdd (8.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_gl));
	// VR_AG_PoolAdd(WID_ROCKET_LAUNCHER, cvar_hget(cvarh_vr_agrunt_w_rl));
	qc::VR_AG_PoolAdd (10.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_rl));
	// VR_AG_PoolAdd(WID_LIGHTNING, cvar_hget(cvarh_vr_agrunt_w_lg));
	qc::VR_AG_PoolAdd (11.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_lg));
	// VR_AG_PoolAdd(WID_GRUNTGUN, cvar_hget(cvarh_vr_agrunt_w_gruntgun));
	qc::VR_AG_PoolAdd (15.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_gruntgun));
	// VR_AG_PoolAdd(WID_ENFRIFLE, cvar_hget(cvarh_vr_agrunt_w_enfrifle));
	qc::VR_AG_PoolAdd (16.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_enfrifle));
	// VR_AG_PoolAdd(WID_NAILPISTOL, cvar_hget(cvarh_vr_agrunt_w_nailpistol));
	qc::VR_AG_PoolAdd (29.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_nailpistol));
	// VR_AG_PoolAdd(WID_REVOLVER, cvar_hget(cvarh_vr_agrunt_w_revolver)); // (rare: vr_revolver.qc)
	qc::VR_AG_PoolAdd (31.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_revolver));
	// VR_AG_PoolAdd(WID_MJOLNIR, cvar_hget(cvarh_vr_agrunt_w_packs));
	qc::VR_AG_PoolAdd (3.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_packs));
	// VR_AG_PoolAdd(WID_LASER_CANNON, cvar_hget(cvarh_vr_agrunt_w_packs));
	qc::VR_AG_PoolAdd (12.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_packs));
	// VR_AG_PoolAdd(WID_PROXIMITY_GUN, cvar_hget(cvarh_vr_agrunt_w_packs));
	qc::VR_AG_PoolAdd (9.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_packs));
	// VR_AG_PoolAdd(WID_ADROCKET, cvar_hget(cvarh_vr_agrunt_w_adrocket));
	qc::VR_AG_PoolAdd (20.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_adrocket));
	// VR_AG_PoolAdd(WID_ADGRENADE, cvar_hget(cvarh_vr_agrunt_w_adgrenade));
	qc::VR_AG_PoolAdd (21.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_adgrenade));
	// VR_AG_PoolAdd(WID_ADPLASMA, cvar_hget(cvarh_vr_agrunt_w_adplasma));
	qc::VR_AG_PoolAdd (22.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_adplasma));
	// VR_AG_PoolAdd(WID_ADDEFENDER, cvar_hget(cvarh_vr_agrunt_w_addefender));
	qc::VR_AG_PoolAdd (23.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_addefender));
	// VR_AG_PoolAdd(WID_ADCENTURION, cvar_hget(cvarh_vr_agrunt_w_adcenturion));
	qc::VR_AG_PoolAdd (25.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_adcenturion));
	// VR_AG_PoolAdd(WID_ADPYRO, cvar_hget(cvarh_vr_agrunt_w_adpyro));
	qc::VR_AG_PoolAdd (26.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_adpyro));
	// VR_AG_PoolAdd(WID_ADFUMIGATOR, cvar_hget(cvarh_vr_agrunt_w_adfumigator));
	qc::VR_AG_PoolAdd (27.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_adfumigator));
	// VR_AG_PoolAdd(WID_ADCROSSBOW, cvar_hget(cvarh_vr_agrunt_w_adcrossbow));
	qc::VR_AG_PoolAdd (28.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_adcrossbow));
	// VR_AG_PoolAdd(VR_AG_CODE_SHADOWAXE, cvar_hget(cvarh_vr_agrunt_w_shadowaxe));
	qc::VR_AG_PoolAdd (G->VR_AG_CODE_SHADOWAXE_, qbi::cvar_hget (G->cvarh_vr_agrunt_w_shadowaxe));
	// VR_AG_PoolAdd(VR_AG_CODE_WIDOWMAKER, cvar_hget(cvarh_vr_agrunt_w_widowmaker));
	qc::VR_AG_PoolAdd (G->VR_AG_CODE_WIDOWMAKER_, qbi::cvar_hget (G->cvarh_vr_agrunt_w_widowmaker));
	// VR_AG_PoolAdd(VR_AG_CODE_PLASMAGUN, cvar_hget(cvarh_vr_agrunt_w_plasmagun));
	qc::VR_AG_PoolAdd (G->VR_AG_CODE_PLASMAGUN_, qbi::cvar_hget (G->cvarh_vr_agrunt_w_plasmagun));
	// for(float k = 1; k <= VR_ADMELEE_MACE; k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// VR_AG_PoolAdd(VR_AG_CODE_ADMELEE + k, cvar_hget(VR_ADMelee_Heavy(k) ? cvarh_vr_agrunt_w_adheavy : cvarh_vr_agrunt_w_adsword));
		t0 = qk::VR_AG_CODE_ADMELEE + k;
		t1 = qc::VR_ADMelee_Heavy (k) != 0.0f;
		if (t1)
		{
			ternary = G->cvarh_vr_agrunt_w_adheavy;
		}
		else
		{
			ternary = G->cvarh_vr_agrunt_w_adsword;
		}
		qc::VR_AG_PoolAdd (t0, qbi::cvar_hget (ternary));
		// }
		k = k + 1.0f;
	}
	// VR_AG_PoolAdd(VR_AG_CODE_ADMELEE + VR_ADMELEE_PHANTOM, cvar_hget(cvarh_vr_agrunt_w_phantom));
	qc::VR_AG_PoolAdd (117.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_phantom));
	// VR_AG_PoolAdd(VR_AG_CODE_ADMELEE + VR_ADMELEE_DPRINCE, cvar_hget(cvarh_vr_agrunt_w_dprince));
	qc::VR_AG_PoolAdd (118.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_dprince));
	// VR_AG_PoolAdd(VR_AG_CODE_ADMELEE + VR_ADMELEE_JUSTICE, cvar_hget(cvarh_vr_agrunt_w_justice));
	qc::VR_AG_PoolAdd (119.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_justice));
	// VR_AG_PoolAdd(VR_AG_CODE_ADMELEE + VR_ADMELEE_JUDGE, cvar_hget(cvarh_vr_agrunt_w_judge));
	qc::VR_AG_PoolAdd (120.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_w_judge));
	// if(vr_ag_pool_pick == WID_FIST)
	if (G->vr_ag_pool_pick == 0.0f)
	{
		// return -1;
		return -1.0f;
	}
	// return vr_ag_pool_pick;
	return G->vr_ag_pool_pick;
}

// vr_armedgrunt.qc:809
glm::vec3 VR_AG_Rotate (glm::vec3 v, glm::vec3 k, float deg)
{
	const FnFrame frame (fnum::VR_AG_Rotate);
	float c, s;
	glm::vec3 kv, v0;
	// float c = cos(deg * (3.14159265 / 180));
	c = qbi::cos (deg * 0.0174532924f);
	// float s = sin(deg * (3.14159265 / 180));
	s = qbi::sin (deg * 0.0174532924f);
	// kv_x = k_y * v_z - k_z * v_y;
	kv.x = (k.y * v.z) - (k.z * v.y);
	// kv_y = k_z * v_x - k_x * v_z;
	kv.y = (k.z * v.x) - (k.x * v.z);
	// kv_z = k_x * v_y - k_y * v_x;
	kv.z = (k.x * v.y) - (k.y * v.x);
	// return v * c + kv * s + k * ((k * v) * (1 - c));
	v0 = (v * c) + (kv * s);
	return v0 + (k * (qdot (k, v) * (1.0f - c)));
}

// Is `g`'s second weapon the one it took last? Each taken one carries the time its reach began (its own .vr_ag_took_at:
// VR_AG_TakeBegin), as the hand and the slot don't tell: a gun and an axe go the other way round (VR_AG_ArmLeft), and a
// blow in the reach may swap the two. Neither marked (a save from before): the left hand's.
static bool VR_AG_TookSecond (Ent g_)
{
	QCPP_VM ();
	const Ent first = E (g_)->vr_ag_prop, second = E (g_)->vr_ag_prop2;
	if (!first || !second)
	{
		return second ? true : false;
	}
	const float a = E (first)->vr_ag_took_at, b = E (second)->vr_ag_took_at;
	return a != b ? b > a : E (first)->vr_ag_left == 0.0f;
}

// vr_armedgrunt.qc:835
void VR_AG_PlaceProp (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PlaceProp);
	float t1 = F (86981); // (read before written on a path: the VM's slot)
	float t0;
	int t;
	// if(g.vr_ag_took_at > 0 && time < g.vr_ag_took_grab && !VR_AG_Taking(g))
	t0 = E (g_)->vr_ag_took_at > 0.0f;
	if (QI (t0))
	{
		t1 = G->time < E (g_)->vr_ag_took_grab;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_AG_Taking (g_);
	}
	if (t0 && t1)
	{
		// g.vr_ag_took_at = 0;
		g_.set (&qfields::vr_ag_took_at, 0.0f);
		if (VR_AG_TookSecond (g_))
		{
			// VR_AG_Swap(g); // (its second was the one it reached for)
			qc::VR_AG_Swap (g_);
		}
		// entity t = g.vr_ag_prop;
		t = E (g_)->vr_ag_prop.ofs ();
		// if(t)
		if (t)
		{
			// setorigin(t, g.vr_ag_took_org);
			bi::setorigin (Ent (t), E (g_)->vr_ag_took_org);
			// VR_AG_DropHeld(g, '0 0 0');
			qc::VR_AG_DropHeld (g_, glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_AG_Log("its reach for a weapon cut short: it stays on the floor");
			qc::VR_AG_Log (qstr::its_reach_for_a_weapon_cut);
			// return;
			return;
		}
		// if(g.vr_ag_took_at > 0 && time >= g.vr_ag_took_grab && !g.vr_ag_took_done)
	}
	t0 = E (g_)->vr_ag_took_at > 0.0f;
	if (QI (t0))
	{
		t1 = G->time >= E (g_)->vr_ag_took_grab;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (g_)->vr_ag_took_done;
	}
	if (t0 && t1)
	{
		// g.vr_ag_took_done = 1;
		g_.set (&qfields::vr_ag_took_done, 1.0f);
		// entity oldself = self;
		// self = g;
		const SelfScope selfScope (g_);
		// VR_AG_TakeGrab();
		qc::VR_AG_TakeGrab (game::self ());
		// self = oldself;
	}
	// if(isragdoll(g))
	t0 = bi::isragdoll (g_) != 0.0f;
	if (QI (t0))
	{
		// VR_AG_RagProp(g, p);
		qc::VR_AG_RagProp (g_, p);
		// if(g.vr_ag_prop2 && g.vr_ag_prop2 != p)
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_prop2 != p;
		}
		if (t0 && t1)
		{
			// VR_AG_RagProp(g, g.vr_ag_prop2);
			qc::VR_AG_RagProp (g_, E (g_)->vr_ag_prop2);
		}
		// return;
		return;
	}
	// p.vr_ag_rb = 0;
	p.set (&qfields::vr_ag_rb, 0.0f);
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// g.vr_ag_prop2.vr_ag_rb = 0;
		E (g_)->vr_ag_prop2.set (&qfields::vr_ag_rb, 0.0f);
	}
	// VR_AGP_Pose(g, p);
	qc::VR_AGP_Pose (g_, p);
	// };
}

// vr_armedgrunt.qc:889
void VR_AG_PropSize (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PropSize);
	float r, t0;
	glm::vec3 a;
	// a_x = max(fabs(p.mins_x), fabs(p.maxs_x));
	t0 = qbi::fabs (E (p)->mins.x);
	a.x = qbi::max_ (t0, qbi::fabs (E (p)->maxs.x));
	// a_y = max(fabs(p.mins_y), fabs(p.maxs_y));
	t0 = qbi::fabs (E (p)->mins.y);
	a.y = qbi::max_ (t0, qbi::fabs (E (p)->maxs.y));
	// a_z = max(fabs(p.mins_z), fabs(p.maxs_z));
	t0 = qbi::fabs (E (p)->mins.z);
	a.z = qbi::max_ (t0, qbi::fabs (E (p)->maxs.z));
	// float r = max(10, vlen(a) + 2);
	t0 = qbi::vlen (a) + 2.0f;
	r = qbi::max_ (10.0f, t0);
	// setsize(p, '-1 -1 -1' * r, '1 1 1' * r);
	bi::setsize (p, glm::vec3 (-1.0f, -1.0f, -1.0f) * r, glm::vec3 (1.0f, 1.0f, 1.0f) * r);
	// };
}

// vr_armedgrunt.qc:901
void VR_AG_PropWas (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PropWas);
	// p.vr_ag_was_o2 = p.vr_ag_was_o1;
	p.set (&qfields::vr_ag_was_o2, E (p)->vr_ag_was_o1);
	// p.vr_ag_was_a2 = p.vr_ag_was_a1;
	p.set (&qfields::vr_ag_was_a2, E (p)->vr_ag_was_a1);
	// p.vr_ag_was_o1 = p.origin;
	p.set (&qfields::vr_ag_was_o1, E (p)->origin);
	// p.vr_ag_was_a1 = p.angles;
	p.set (&qfields::vr_ag_was_a1, E (p)->angles);
	// p.vr_ag_was_n = min(2, p.vr_ag_was_n + 1);
	p.set (&qfields::vr_ag_was_n, qbi::min_ (2.0f, E (p)->vr_ag_was_n + 1.0f));
	// };
}

// vr_armedgrunt.qc:911
void VR_AG_PropThink ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: VR_AG_PropThink");
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PropThink);
	float struck, still, lod, keepFt, t0, t1;
	int t2 = I (86994); // (read before written on a path: the VM's slot)
	int g_, tk;
	// VR_AG_PropWas(self);
	qc::VR_AG_PropWas (G->self);
	// VR_NailPistol_PropFrame(); // (a nail pistol's slide: back after a shot, locked back empty; vr_nailpistol.qc)
	qc::VR_NailPistol_PropFrame (game::self ());
	// entity g = self.owner;
	g_ = E (G->self)->owner.ofs ();
	// if(g.MG_deferred && g.vr_ag && g.health > 0 && (g.vr_ag_prop == self || g.vr_ag_prop2 == self))
	t0 = E (g_)->MG_deferred;
	t1 = E (g_)->vr_ag;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (g_)->vr_ag_prop == G->self;
		if (!QI (t1))
		{
			t2 = QI (E (g_)->vr_ag_prop2 == G->self);
		}
		t1 = t1 || QF (t2);
	}
	if (t0 && t1)
	{
		// if(self.model != "")
		if (QI (QCPP_SNE (E (G->self)->model, qstr::empty)))
		{
			// self.vr_agr_mdl = self.model;
			game::self ().set (&qfields::vr_agr_mdl, E (G->self)->model);
			// setmodel(self, "");
			bi::setmodel (G->self, qstr::empty);
		}
		// self.nextthink = time + 0.05;
		game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// if(self.model == "" && self.vr_agr_mdl != "")
	if (QCPP_SEQ (E (G->self)->model, qstr::empty) && QCPP_SNE (E (G->self)->vr_agr_mdl, qstr::empty))
	{
		// setmodel(self, self.vr_agr_mdl);
		bi::setmodel (G->self, E (G->self)->vr_agr_mdl);
		// VR_AG_PropSize(self);
		qc::VR_AG_PropSize (G->self);
		// self.vr_agr_mdl = "";
		game::self ().set (&qfields::vr_agr_mdl, qstr::empty);
	}
	// if(g.vr_ag_prop2 == self && g.vr_ag && g.health > 0)
	t1 = E (g_)->vr_ag;
	t0 = (E (g_)->vr_ag_prop2 == G->self) && t1;
	if (QI (t0))
	{
		t1 = E (g_)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// if(!g.vr_ag_tug_pl && !VR_AG_ThinkLod(g, VR_AG_Still(g))) // (far, unseen, quiet: skipped with the first's)
		t0 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AG_Still (Ent (g_));
			t1 = !qc::VR_AG_ThinkLod (Ent (g_), F (OFS_RETURN));
		}
		if (t0 && t1)
		{
			// VR_AG_Swap(g);
			qc::VR_AG_Swap (Ent (g_));
			// float struck = VR_AG_WeaponStruck(g, self);
			struck = qc::VR_AG_WeaponStruck (Ent (g_), G->self);
			// if(!struck && g.vr_ag_prop2 && g.vr_ag_prop == self)
			t1 = E (g_)->vr_ag_prop2.bits ();
			t0 = (!struck) && t1;
			if (QI (t0))
			{
				t1 = E (g_)->vr_ag_prop == G->self;
			}
			if (t0 && t1)
			{
				// VR_AG_Swap(g);
				qc::VR_AG_Swap (Ent (g_));
			}
			// return;
		}
		return;
	}
	// if(g.vr_ag_prop != self || !g.vr_ag || g.health <= 0 || VR_AG_Freed(g)) // (its holder removed outright: gone with it)
	t0 = E (g_)->vr_ag_prop != G->self;
	if (!QI (t0))
	{
		t1 = !E (g_)->vr_ag;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (g_)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AG_Freed (Ent (g_));
	}
	if (t0 || F (OFS_RETURN))
	{
		// deathgun: held on its dying hand a while, its last shots, then let go (vr_armedgrunt_deathgun.cpp)
		if (qc::VR_AG_DeathGunFrame (Ent (g_), G->self))
		{
			return;
		}
		// if(VR_AG_Freed(g))
		t0 = qc::VR_AG_Freed (Ent (g_)) != 0.0f;
		if (QI (t0))
		{
			// entity tk = self.vr_fuellink;
			tk = E (G->self)->vr_fuellink.ofs ();
			// if(tk && tk.classname == "vr_fueltank_worn" && tk.owner == g)
			if (tk)
			{
				t0 = QCPP_SEQ (E (tk)->classname, qstr::vr_fueltank_worn);
			}
			t0 = QF (tk) && t0;
			if (QI (t0))
			{
				t1 = E (tk)->owner.ofs () == g_;
			}
			if (t0 && t1)
			{
				// VR_FuelTank_Hush(tk);
				qc::VR_FuelTank_Hush (Ent (tk));
				// remove(tk);
				bi::remove (Ent (tk));
			}
			// if(self.weapon == WID_CHAINSAW)
			if (E (G->self)->weapon == 14.0f)
			{
				// sound(self, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM); // (its engine's loop; the engine stops it as it is freed too)
				qc::sound (G->self, G->TRUE_, qstr::misc_null_wav, 1.0f, G->TRUE_);
			}
			// self.weaponinst = world;
			game::self ().set (&qfields::weaponinst, G->world);
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// if(g.vr_ag_tug_pl && (g.vr_ag_prop == self || !g.vr_ag_prop))
		t0 = E (g_)->vr_ag_tug_pl.bits ();
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_prop == G->self;
			if (!QI (t1))
			{
				t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			t1 = t1 || QF (t2);
		}
		if (t0 && t1)
		{
			// VR_AG_TugEnd(g, FALSE, "its weapon gone"); // (never left on: its hold, its stagger)
			qc::VR_AG_TugEnd (Ent (g_), G->cVR_OffHand, qstr::its_weapon_gone);
		}
		// if(self.weapon == WID_CHAINSAW)
		if (E (G->self)->weapon == 14.0f)
		{
			// sound(self, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM); // (its engine's loop)
			qc::sound (G->self, G->TRUE_, qstr::misc_null_wav, 1.0f, G->TRUE_);
		}
		// if(VR_AG_Stream(self.weapon) && (g.vr_ag_prop == self || !g.vr_ag_prop))
		t0 = qc::VR_AG_Stream (E (G->self)->weapon);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (g_)->vr_ag_prop == G->self;
			if (!QI (t1))
			{
				t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			t1 = t1 || QF (t2);
		}
		if (t0 && t1)
		{
			// VR_ADGun_MonsterStreamEnd(g, self.weapon, TRUE); // (its wielder dead or gone while firing: its loop)
			qc::VR_ADGun_MonsterStreamEnd (Ent (g_), E (G->self)->weapon, G->TRUE_);
		}
		// self.weaponinst = world; // (its record goes with a drop, if any: never freed here)
		game::self ().set (&qfields::weaponinst, G->world);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// ghostgun: down too long (vr_agrunt_ragfire_downmax), it gets up whatever kept it down (vr_armedgrunt_ragfire.cpp)
	if (E (g_)->vr_knockdown == 1.0f)
	{
		qc::VR_AG_DownWatch (Ent (g_));
	}
	// float still = VR_AG_Still(g);
	still = qc::VR_AG_Still (Ent (g_));
	// if(!still && VR_AG_TugFrame(g, self)) // (a tug-of-war over it: vr_armedgrunt_play.qc)
	if (!still && qc::VR_AG_TugFrame (Ent (g_), G->self))
	{
		// return;
		return;
	}
	// float lod = VR_AG_ThinkLod(g, still);
	lod = qc::VR_AG_ThinkLod (Ent (g_), still);
	// if(!still && !lod && VR_AG_WeaponStruck(g, self)) // (a hard blow or a throw on the weapon itself: vr_armedgrunt_play.qc)
	if (((!still) && (!lod)) && qc::VR_AG_WeaponStruck (Ent (g_), G->self))
	{
		// return;
		return;
	}
	// if(g.vr_knockdown && cvar_hget(cvarh_vr_agrunt_disarm) && VR_AG_FallDrop(g)) // (on the floor: it lets go)
	t0 = E (g_)->vr_knockdown;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
	}
	if ((t0 && F (OFS_RETURN)) && qc::VR_AG_FallDrop (Ent (g_)))
	{
		// return;
		return;
	}
	// if(!lod || time - vr_melee_begun_last < 1.5)
	t0 = !lod;
	if (!QI (t0))
	{
		t1 = (G->time - G->vr_melee_begun_last) < 1.5f;
	}
	if (t0 || t1)
	{
		// VR_AGPar_Frame(g); // (a melee blow coming: its parry raised: vr_armedgrunt_parry.qc)
		qc::VR_AGPar_Frame (Ent (g_));
		// if(lod)
		if (lod != 0.0f)
		{
			// lod = VR_AG_ThinkLodKeep(g); // (a monster's blow coming: the frame whole)
			lod = qc::VR_AG_ThinkLodKeep (Ent (g_));
		}
		// if(lod)
	}
	if (lod != 0.0f)
	{
		// VR_AGP_LodCarry(g, self);
		qc::VR_AGP_LodCarry (Ent (g_), G->self);
		// else if(VR_AGP_Lod(g, still))
	}
	else
	{
		t0 = qc::VR_AGP_Lod (Ent (g_), still) != 0.0f;
		if (QI (t0))
		{
			// VR_AGP_LodCarry(g, self); // (unseen, far, idle: posed once every vr_agrunt_pose_lod_frames)
			qc::VR_AGP_LodCarry (Ent (g_), G->self);
			// else if(vr_agp_lod_dt > frametime)
		}
		else if (G->vr_agp_lod_dt > G->frametime)
		{
			// float keepFt = frametime;
			keepFt = G->frametime;
			// frametime = vr_agp_lod_dt;
			G->frametime = G->vr_agp_lod_dt;
			// VR_AG_PlaceProp(g, self);
			qc::VR_AG_PlaceProp (Ent (g_), G->self);
			// frametime = keepFt;
			G->frametime = keepFt;
			// else
			// VR_AG_PlaceProp(g, self);
		}
		else
		{
			qc::VR_AG_PlaceProp (Ent (g_), G->self);
			// if(g.vr_knockdown == 1 && !still && cvar_hget(cvarh_vr_agrunt_ragfire))
		}
	}
	if (((E (g_)->vr_knockdown == 1.0f) && (!still)) && qbi::cvar_hget (G->cvarh_vr_agrunt_ragfire))
	{
		// VR_AG_RagFire(g, self); // (a one-handed gun fired as it lies, staggers or is held: vr_armedgrunt_ragfire.qc)
		qc::VR_AG_RagFire (Ent (g_), G->self);
	}
	// if(g.vr_adgun_stream && time - g.vr_adgun_stream > 0.4)
	t0 = E (g_)->vr_adgun_stream;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (G->time - E (g_)->vr_adgun_stream) > 0.400000006f;
	}
	if (t0 && t1)
	{
		// VR_ADGun_MonsterStreamEnd(g, self.weapon, FALSE); // (no flame for a while: its attack cut short, a pain)
		qc::VR_ADGun_MonsterStreamEnd (Ent (g_), E (G->self)->weapon, G->cVR_OffHand);
	}
	// VR_FuelTank_Wear(self); // (a flamethrower's or sprayer's tank on its back: vr_adtankworn.qc)
	qc::VR_FuelTank_Wear (G->self);
	// };
}

// syshands (2026-12-04; part A Armed 6, part B top 7): how many hands a grunt's weapon `wid` takes, weapons.txt's
// `hands` key read through the weapon's model (VR_WeaponHands: 0 any, 1 one hand only, 2 two required, 3 pairable), the
// one answer the headset, flat play and a stuck blade read too. Before, three lists here (one-handed, big, dual gun) and
// a fourth in vr_armedgrunt_pose.qc (VR_AGP_Heavy, the two-handed hold's fallback).
float VR_AG_Hands (float wid, float flags)
{
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		return 0.0f;
	}
	// (The rocket soldier's launcher, WID_ADROCKET, has its own Weapon Offsets slot since rocketmodel: weapons.txt slot
	// 58, hands 2, two required; before, it shared slot 27 with the grenade and plasma soldiers' pairable guns.)
	return qc::VR_WeaponHands (qc::WeaponIdToModel (wid, flags));
}

// Whether a grunt's weapon `wid` is swung (weapons.txt's `melee` key): pairs only with another swung one.
float VR_AG_Swung (float wid, float flags)
{
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		return 0.0f;
	}
	return qc::VR_WeaponMelee (qc::WeaponIdToModel (wid, flags));
}

// vr_armedgrunt.qc:1046
float VR_AG_OneHanded (float wid, float flags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_OneHanded);
	// (a blade or a club a grunt may carry two of: weapons.txt hands 3, melee 1; the spear, a pole weapon, is any)
	return (qc::VR_AG_Hands (wid, flags) == 3.0f) && (qc::VR_AG_Swung (wid, flags) != 0.0f);
}

// vr_armedgrunt.qc:1062
float VR_AG_Big (float wid, float flags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Big);
	// (both hands on it, never paired: weapons.txt hands 2)
	return qc::VR_AG_Hands (wid, flags) == 2.0f;
}

// vr_armedgrunt.qc:1073
float VR_AG_DualGun (float wid, float flags)
{
	const FnFrame frame (fnum::VR_AG_DualGun);
	// (a gun a grunt may carry two of: weapons.txt hands 3, melee 0; the flare gun, fired first and thrown away, is any)
	return (qc::VR_AG_Hands (wid, flags) == 3.0f) && (qc::VR_AG_Swung (wid, flags) == 0.0f);
}

// vr_armedgrunt.qc:1080
float VR_AG_Pairable (float wid, float flags)
{
	const FnFrame frame (fnum::VR_AG_Pairable);
	// (VR_AG_OneHanded or VR_AG_DualGun: weapons.txt hands 3, swung or not)
	return qc::VR_AG_Hands (wid, flags) == 3.0f;
}

// vr_armedgrunt.qc:1085
float VR_AG_Pairs (float w1, float f1, float w2, float f2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Pairs);
	float t0;
	// if(VR_AG_OneHanded(w1, f1))
	t0 = qc::VR_AG_OneHanded (w1, f1) != 0.0f;
	if (QI (t0))
	{
		// return VR_AG_OneHanded(w2, f2);
		return qc::VR_AG_OneHanded (w2, f2);
	}
	// return VR_AG_DualGun(w1, f1) && VR_AG_DualGun(w2, f2);
	t0 = qc::VR_AG_DualGun (w1, f1);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AG_DualGun (w2, f2);
	}
	return t0 && F (OFS_RETURN);
}

// vr_armedgrunt.qc:1096
float VR_AG_DualGuns (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DualGuns);
	float t1 = F (86981); // (read before written on a path: the VM's slot)
	int t0;
	// return g.vr_ag_prop2 && VR_AG_Class(g.vr_ag_wid) != VR_AG_CLASS_MELEE && VR_AG_Class(g.vr_ag_wid2) != VR_AG_CLASS_MELEE;
	t0 = E (g_)->vr_ag_prop2.ofs ();
	if (t0)
	{
		t1 = qc::VR_AG_Class (E (g_)->vr_ag_wid) != 1.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = qc::VR_AG_Class (E (g_)->vr_ag_wid2) != 1.0f;
	}
	return QF (t0) && t1;
}

// Row `kind` holds the chainsaw and the drill in its right hand alone (vr_agonesaw.hpp: the ogre).
bool VR_AM_OneSaw (float kind)
{
	return qvr::onesaw::oneHanded (static_cast<int> (qc::VR_AM_PoseKind (kind)));
}

// vr_armedgrunt.qc:1102
float VR_AG_PairsFor (Ent g_, float w1, float f1, float w2, float f2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PairsFor);
	float t0, t1, t2;
	if (qc::VR_AM_OneSaw (E (g_)->vr_ag_kind) && w1 == armed::chainsaw && w2 != armed::chainsaw)
	{
		return G->TRUE_; // (the ogre: its chainsaw or its drill in its right hand, any other weapon in its left)
	}
	// if(VR_AG_Pairs(w1, f1, w2, f2))
	t0 = qc::VR_AG_Pairs (w1, f1, w2, f2) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return g.vr_ag_gunaxe && ((VR_AG_DualGun(w1, f1) && VR_AG_OneHanded(w2, f2)) ||
	t0 = E (g_)->vr_ag_gunaxe;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VR_AG_DualGun (w1, f1);
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VR_AG_OneHanded (w2, f2);
		}
		t1 = t1 && F (OFS_RETURN);
		if (!QI (t1))
		{
			// (VR_AG_OneHanded(w1, f1) && VR_AG_DualGun(w2, f2)));
			t2 = qc::VR_AG_OneHanded (w1, f1);
			if (t2 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_AG_DualGun (w2, f2);
			}
			t2 = t2 && F (OFS_RETURN);
		}
		t1 = t1 || t2;
	}
	return t0 && t1;
}

// vr_armedgrunt.qc:1114
void VR_AG_Swap (Ent g_)
{
	const FnFrame frame (fnum::VR_AG_Swap);
	float w, f, r;
	int p;
	// float w = g.vr_ag_wid;       g.vr_ag_wid = g.vr_ag_wid2;         g.vr_ag_wid2 = w;
	w = E (g_)->vr_ag_wid;
	g_.set (&qfields::vr_ag_wid, E (g_)->vr_ag_wid2);
	g_.set (&qfields::vr_ag_wid2, w);
	// float f = g.vr_ag_wflags;    g.vr_ag_wflags = g.vr_ag_wflags2;   g.vr_ag_wflags2 = f;
	f = E (g_)->vr_ag_wflags;
	g_.set (&qfields::vr_ag_wflags, E (g_)->vr_ag_wflags2);
	g_.set (&qfields::vr_ag_wflags2, f);
	// entity p = g.vr_ag_prop;     g.vr_ag_prop = g.vr_ag_prop2;       g.vr_ag_prop2 = p;
	p = E (g_)->vr_ag_prop.ofs ();
	g_.set (&qfields::vr_ag_prop, E (g_)->vr_ag_prop2);
	g_.set (&qfields::vr_ag_prop2, Ent (p));
	// float r = g.vr_ag_reserve;   g.vr_ag_reserve = g.vr_ag_reserve2; g.vr_ag_reserve2 = r;
	r = E (g_)->vr_ag_reserve;
	g_.set (&qfields::vr_ag_reserve, E (g_)->vr_ag_reserve2);
	g_.set (&qfields::vr_ag_reserve2, r);
	// };
}

// vr_armedgrunt.qc:1124
void VR_AG_Settle (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Settle);
	int t0, t1;
	// if(!g.vr_ag_prop && g.vr_ag_prop2)
	t1 = E (g_)->vr_ag_prop2.ofs ();
	if (QCPP_ENOT (E (g_)->vr_ag_prop) && QF (t1))
	{
		// VR_AG_Swap(g);
		qc::VR_AG_Swap (g_);
	}
	// if(g.vr_ag_prop && !g.vr_ag_prop2)
	t0 = E (g_)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop2));
	}
	if (QF (t0) && QF (t1))
	{
		// g.vr_ag_prop.vr_ag_left = 0;
		E (g_)->vr_ag_prop.set (&qfields::vr_ag_left, 0.0f);
	}
	// if(!g.vr_ag_prop2)
	if (!E (g_)->vr_ag_prop2)
	{
		// g.vr_ag_wid2 = -1;
		g_.set (&qfields::vr_ag_wid2, -1.0f);
		// g.vr_ag_wflags2 = 0;
		g_.set (&qfields::vr_ag_wflags2, 0.0f);
	}
	// };
}

// vr_armedgrunt.qc:1144
void VR_AG_Arm (Ent g_, float wid, float flags, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Arm);
	// g.vr_ag_wid = wid;
	g_.set (&qfields::vr_ag_wid, wid);
	// g.vr_ag_wflags = flags;
	g_.set (&qfields::vr_ag_wflags, flags);
	// g.vr_ag_lastwid = wid;
	g_.set (&qfields::vr_ag_lastwid, wid);
	// g.vr_ag_aim = '0 0 0';
	g_.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.vr_ag_seek = world;
	g_.set (&qfields::vr_ag_seek, G->world);
	// if(wid < 0 || wid == WID_FIST)
	if ((wid < 0.0f) || (wid == 0.0f))
	{
		// g.vr_ag_wid = -1;
		g_.set (&qfields::vr_ag_wid, -1.0f);
		// g.vr_ag_prop = world;
		g_.set (&qfields::vr_ag_prop, G->world);
		// return;
		return;
	}
	// g.vr_ag_prop = VR_AG_MakeProp(g, wid, flags, inst);
	g_.set (&qfields::vr_ag_prop, qc::VR_AG_MakeProp (g_, wid, flags, inst));
	// VR_AG_PlaceProp(g, g.vr_ag_prop);
	qc::VR_AG_PlaceProp (g_, E (g_)->vr_ag_prop);
	// };
}

// vr_armedgrunt.qc:1162
float VR_AG_ArmLeft (Ent g_, float wid, float flags, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ArmLeft);
	int t0, t1;
	// if(!g.vr_ag_prop || g.vr_ag_prop2 || !VR_AG_PairsFor(g, g.vr_ag_wid, g.vr_ag_wflags, wid, flags))
	t1 = E (g_)->vr_ag_prop2.ofs ();
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop) || QF (t1));
	if (!t0)
	{
		t1 = QI (!qc::VR_AG_PairsFor (g_, E (g_)->vr_ag_wid, E (g_)->vr_ag_wflags, wid, flags));
	}
	if (QF (t0) || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// g.vr_ag_wid2 = wid;
	g_.set (&qfields::vr_ag_wid2, wid);
	// g.vr_ag_wflags2 = flags;
	g_.set (&qfields::vr_ag_wflags2, flags);
	// g.vr_ag_reserve2 = 0;
	g_.set (&qfields::vr_ag_reserve2, 0.0f);
	// g.vr_ag_prop2 = VR_AG_MakeProp(g, wid, flags, inst);
	g_.set (&qfields::vr_ag_prop2, qc::VR_AG_MakeProp (g_, wid, flags, inst));
	// g.vr_ag_prop2.vr_ag_left = 1;
	E (g_)->vr_ag_prop2.set (&qfields::vr_ag_left, 1.0f);
	// g.vr_ag_prop.vr_ag_left = 0;
	E (g_)->vr_ag_prop.set (&qfields::vr_ag_left, 0.0f);
	const bool sawPair = qc::VR_AM_OneSaw (E (g_)->vr_ag_kind) && E (g_)->vr_ag_wid == armed::chainsaw;
	if (sawPair)
	{
		// (its saw stays in its right hand; with a gun in the other it fights as a gun and an axe: VR_AGR_GunAxe)
		g_.set (&qfields::vr_ag_gunaxe, qc::VR_AG_Class (wid) != armed::classMelee ? 1.0f : 0.0f);
	}
	// if(g.vr_ag_gunaxe && VR_AG_Class(wid) != VR_AG_CLASS_MELEE && VR_AG_Class(g.vr_ag_wid) == VR_AG_CLASS_MELEE)
	t0 = QI (!sawPair && E (g_)->vr_ag_gunaxe != 0.0f ? 1.0f : 0.0f);
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI (qc::VR_AG_Class (wid) != 1.0f);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (qc::VR_AG_Class (E (g_)->vr_ag_wid) == 1.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// g.vr_ag_prop2.vr_ag_left = 0;
		E (g_)->vr_ag_prop2.set (&qfields::vr_ag_left, 0.0f);
		// g.vr_ag_prop.vr_ag_left = 1;
		E (g_)->vr_ag_prop.set (&qfields::vr_ag_left, 1.0f);
	}
	// g.vr_ag_dual = 1;
	g_.set (&qfields::vr_ag_dual, 1.0f);
	// VR_AG_PlaceProp(g, g.vr_ag_prop);
	qc::VR_AG_PlaceProp (g_, E (g_)->vr_ag_prop);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:1186
Ent VR_AG_MakeProp (Ent g_, float wid, float flags, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_MakeProp);
	int p, ternary, m;
	// entity p = spawn();
	p = bi::spawn ().ofs ();
	// p.classname = "vr_ag_weapon";
	Ent (p).set (&qfields::classname, qstr::vr_ag_weapon);
	// p.owner = g;
	Ent (p).set (&qfields::owner, g_);
	// p.weapon = wid;
	Ent (p).set (&qfields::weapon, wid);
	// p.weaponflags = flags;
	Ent (p).set (&qfields::weaponflags, flags);
	// p.weaponinst = inst ? inst : WeaponInst_New(VR_AG_ClipSize(wid));
	if (inst)
	{
		ternary = inst.ofs ();
	}
	else
	{
		ternary = qc::WeaponInst_New (qc::VR_AG_ClipSize (wid)).ofs ();
	}
	Ent (p).set (&qfields::weaponinst, Ent (ternary));
	// p.netname = VR_AG_NameOf(wid, flags, p.weaponinst);
	Ent (p).set (&qfields::netname, qc::VR_AG_NameOf (wid, flags, E (p)->weaponinst));
	if (wid == 14.0f)
	{
		g_.set (&qfields::vr_ag_saw_snd, 0.0f); // (a chainsaw's or a drill's own idle: none plays on a new prop yet)
	}
	// if(wid == WID_FLAREGUN)
	if (wid == 30.0f)
	{
		// p.skin = VR_FlareGun_Skin(p.weaponinst.wi_clip); // (its barrels fired: vr_flaregun.qc)
		Ent (p).set (&qfields::skin, qc::VR_FlareGun_Skin (E (E (p)->weaponinst)->wi_clip));
	}
	// p.movetype = MOVETYPE_NONE;
	Ent (p).set (&qfields::movetype, 0.0f);
	// p.solid = SOLID_TRIGGER;
	Ent (p).set (&qfields::solid, qk::SOLID_TRIGGER);
	// p.effects = VR_AG_EF_HELD; // (the client finds it so: its muzzle flash, the arms' grips)
	Ent (p).set (&qfields::effects, qk::VR_AG_EF_HELD);
	// VR_ADGun_Placed(wid); // (AD's guns' and melee weapons' models made, their sounds precached: any map)
	qc::VR_ADGun_Placed (wid);
	// VR_ADMelee_Placed(wid, flags);
	qc::VR_ADMelee_Placed (wid, flags);
	// if(p.weaponinst.wi_adup)
	if (E (E (p)->weaponinst)->wi_adup != 0.0f)
	{
		// AD_WeaponsOnDemand(); // (AD's upgrades' shots' sounds, any map: the Plasma Gun's was not precached outside AD's)
		qc::AD_WeaponsOnDemand ();
	}
	// string m = AD_WeaponModel(wid, flags, p.weaponinst);
	m = qc::AD_WeaponModel (wid, flags, E (p)->weaponinst).id ();
	// precache_model(m);
	bi::precache_model (Str (m));
	// setmodel(p, m);
	bi::setmodel (Ent (p), Str (m));
	// VR_AG_PropSize(p);
	qc::VR_AG_PropSize (Ent (p));
	// p.handtouch = VR_AG_PropHandTouch;
	Ent (p).set (&qfields::handtouch, G->VR_AG_PropHandTouch);
	// p.think = VR_AG_PropThink;
	Ent (p).set (&qfields::think, G->VR_AG_PropThink);
	// p.nextthink = time;
	Ent (p).set (&qfields::nextthink, G->time);
	// return p;
	return Ent (p);
}

// vr_armedgrunt.qc:1225
void VR_AG_PocketClear (Ent g_)
{
	const FnFrame frame (fnum::VR_AG_PocketClear);
	// g.ammo_shells = 0;
	g_.set (&qfields::ammo_shells, 0.0f);
	// g.ammo_nails = 0;
	g_.set (&qfields::ammo_nails, 0.0f);
	// g.ammo_rockets = 0;
	g_.set (&qfields::ammo_rockets, 0.0f);
	// g.ammo_cells = 0;
	g_.set (&qfields::ammo_cells, 0.0f);
	// g.ammo_lava_nails = 0;
	g_.set (&qfields::ammo_lava_nails, 0.0f);
	// g.ammo_multi_rockets = 0;
	g_.set (&qfields::ammo_multi_rockets, 0.0f);
	// g.ammo_plasma = 0;
	g_.set (&qfields::ammo_plasma, 0.0f);
	// g.vr_ag_pocket_wid = 0;
	g_.set (&qfields::vr_ag_pocket_wid, 0.0f);
	// g.vr_ag_pocket_n = 0;
	g_.set (&qfields::vr_ag_pocket_n, 0.0f);
	// };
}

// vr_armedgrunt.qc:1239
void VR_AG_Pocket (Ent g_, float wid, float flags, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Pocket);
	float aid;
	// if(wid <= 0 || n <= 0)
	if ((wid <= 0.0f) || (n <= 0.0f))
	{
		// return;
		return;
	}
	// float aid = WeaponIdToAmmoId(wid, flags);
	aid = qc::WeaponIdToAmmoId (wid, flags);
	// if(aid != AID_NONE)
	if (aid != G->cVR_OffHand)
	{
		// VR_AmmoUtil_AddAmmoCountByAmmoId(g, aid, n);
		qc::VR_AmmoUtil_AddAmmoCountByAmmoId (g_, aid, n);
		// return;
		return;
	}
	// if(g.vr_ag_pocket_wid != wid)
	if (E (g_)->vr_ag_pocket_wid != wid)
	{
		// g.vr_ag_pocket_n = 0; // (another single-use gun's magazines: no use to it now, its backpack has none of them)
		g_.set (&qfields::vr_ag_pocket_n, 0.0f);
	}
	// g.vr_ag_pocket_wid = wid;
	g_.set (&qfields::vr_ag_pocket_wid, wid);
	// g.vr_ag_pocket_n = g.vr_ag_pocket_n + n;
	g_.set (&qfields::vr_ag_pocket_n, E (g_)->vr_ag_pocket_n + n);
	// };
}

// vr_armedgrunt.qc:1260
float VR_AG_Unpocket (Ent g_, float wid, float flags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Unpocket);
	float aid, n;
	// if(wid <= 0)
	if (wid <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float aid = WeaponIdToAmmoId(wid, flags);
	aid = qc::WeaponIdToAmmoId (wid, flags);
	// float n = 0;
	n = 0.0f;
	// if(aid != AID_NONE)
	if (aid != G->cVR_OffHand)
	{
		// n = VR_AmmoUtil_GetAmmoCountByAmmoId(g, aid);
		n = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (g_, aid);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(g, aid, 0);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (g_, aid, 0.0f);
		// return max(0, n);
		return qbi::max_ (0.0f, n);
	}
	// if(g.vr_ag_pocket_wid == wid && VR_AG_ClipSize(wid) > 0)
	if (E (g_)->vr_ag_pocket_wid == wid && qc::VR_AG_ClipSize (wid) > 0.0f)
	{
		// n = g.vr_ag_pocket_n;
		n = E (g_)->vr_ag_pocket_n;
		// g.vr_ag_pocket_wid = 0;
		g_.set (&qfields::vr_ag_pocket_wid, 0.0f);
		// g.vr_ag_pocket_n = 0;
		g_.set (&qfields::vr_ag_pocket_n, 0.0f);
	}
	// return n;
	return n;
}

// vr_armedgrunt.qc:1285
Ent VR_AG_DropHeld (Ent g_, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DropHeld);
	float fought, t1;
	int p, inst, w, ternary, t0, t2;
	glm::vec3 v0;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// if(!p)
	if (!p)
	{
		// return world;
		return G->world;
	}
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "disarmed otherwise");
		qc::VR_AG_TugEnd (g_, G->cVR_OffHand, qstr::disarmed_otherwise);
	}
	// g.vr_ag_took_at = 0;
	g_.set (&qfields::vr_ag_took_at, 0.0f);
	// VR_ADGun_MonsterStreamEnd(g, p.weapon, TRUE); // (its flamethrower's loop: never on after it)
	qc::VR_ADGun_MonsterStreamEnd (g_, E (p)->weapon, G->TRUE_);
	// entity inst = p.weaponinst;
	inst = E (p)->weaponinst.ofs ();
	// if(p.weapon == WID_CHAINSAW)
	if (E (p)->weapon == 14.0f)
	{
		// sound(p, CHAN_WEAPON, "misc/null.wav", 1, ATTN_NORM); // (its engine's loop: vr_armedgrunt_pose.qc VR_AGP_Saw)
		qc::sound (Ent (p), G->TRUE_, qstr::misc_null_wav, 1.0f, G->TRUE_);
		// g.vr_ag_saw_snd = VR_SAW_LOOP_NONE; // (a chainsaw taken up again: its idle played afresh)
		g_.set (&qfields::vr_ag_saw_snd, 0.0f);
	}
	// entity w = CreateThrownWeapon(g, p.weapon, p.weaponflags, inst, p.origin, p.v_angle, vel, randomVec(90),
	// FALSE /* disappear on hit ./, FALSE /* deal damage ./, WeaponIdToThrowDamage(p.weapon));
	v0 = qc::randomVec (90.0f);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (E (p)->weapon);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	w = QCALLI (qc::CreateThrownWeapon, g_, E (p)->weapon, E (p)->weaponflags, inst, E (p)->origin, E (p)->v_angle, vel, v0);
	// w.vr_ag_knock_at = time; // (not a thrown weapon on its other one as it leaves its hand: VR_AG_WeaponStruck knocked that out too)
	Ent (w).set (&qfields::vr_ag_knock_at, G->time);
	// float fought = g.vr_ag_saw_fought || (g.health > 0 && g.enemy && (g.enemy.flags & FL_CLIENT)); // (alive: after you now)
	t0 = QI (E (g_)->vr_ag_saw_fought);
	t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t2 = E (g_)->enemy.ofs ();
		t1 = (E (g_)->health > 0.0f) && QF (t2);
		if (QI (t1))
		{
			t2 = QI ((float)((int)E (E (g_)->enemy)->flags & (int)G->FL_CLIENT_));
		}
		t1 = t1 && QF (t2);
	}
	fought = QF (t0) || t1;
	// if(w && p.weapon == WID_CHAINSAW && inst.wi_clip > 0 && fought && cvar_hget(cvarh_vr_agrunt_saw_drop_running))
	if (w)
	{
		t0 = QI (E (p)->weapon == 14.0f);
	}
	t0 = QI (QF (w) && QF (t0));
	if (t0)
	{
		t1 = E (inst)->wi_clip > 0.0f;
	}
	t0 = QI ((QF (t0) && t1) && fought);
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_saw_drop_running);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// VR_Saw_PropRuns(w);
		qc::VR_Saw_PropRuns (Ent (w));
	}
	// (w.weaponflags & QVR_WPNFLAG_SAW_RUNNING) ? ", running" : ""));
	if ((float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_SAW_RUNNING) != 0.0f)
	{
		ternary = qstr::running.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	qc::VR_AG_Log (Str (QI (
	    bi::sprintf (qstr::s_dropped_g_in_its_clip, E (p)->netname.bits (), E (inst)->wi_clip, E (g_)->vr_ag_reserve, ternary)
	        .bits ())));
	// VR_AG_Pocket(g, p.weapon, p.weaponflags, g.vr_ag_reserve);
	qc::VR_AG_Pocket (g_, E (p)->weapon, E (p)->weaponflags, E (g_)->vr_ag_reserve);
	// g.vr_ag_reserve = 0;
	g_.set (&qfields::vr_ag_reserve, 0.0f);
	// p.weaponinst = world;
	Ent (p).set (&qfields::weaponinst, G->world);
	// remove(p);
	bi::remove (Ent (p));
	// g.vr_ag_prop = world;
	g_.set (&qfields::vr_ag_prop, G->world);
	// g.vr_ag_wid = -1;
	g_.set (&qfields::vr_ag_wid, -1.0f);
	// g.vr_ag_wflags = 0;
	g_.set (&qfields::vr_ag_wflags, 0.0f);
	// g.vr_ag_aim = '0 0 0';
	g_.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.vr_ag_seek_next = time + 0.5 + random() * 0.5;
	t0 = QI (G->time + 0.5f);
	t1 = qbi::random () * 0.5f;
	t0 = QI (QF (t0) + t1);
	g_.set (&qfields::vr_ag_seek_next, QF (t0));
	// VR_AG_Settle(g); // (two held: the other to the first slot)
	qc::VR_AG_Settle (g_);
	// return w;
	return Ent (w);
}

// vr_armedgrunt.qc:1333
void VR_AG_DisarmBy (Ent g_, Ent by, glm::vec3 dir, float speed, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DisarmBy);
	float wid;
	int t0;
	glm::vec3 vel, v0;
	// if(!g.vr_ag_prop || VR_AG_Still(g))
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	if (!t0)
	{
		F (OFS_RETURN) = qc::VR_AG_Still (g_);
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		// return; // (held still: the Grip Editor, the Pose Studio, where hands reach into its weapons)
		return;
	}
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(g.vr_ag_prop, g.vr_ag_prop.origin, VR_DV_DISARM, why); // (Show Disarm Volumes; where it struck: after)
		qc::VR_DV_Mark (E (g_)->vr_ag_prop, E (E (g_)->vr_ag_prop)->origin, qk::VR_DV_DISARM, why);
	}
	// if(VR_AG_TugDisarm(g, why))
	t0 = QI (qc::VR_AG_TugDisarm (g_, why) != 0.0f);
	if (t0)
	{
		// VR_AG_DisarmTry(g, by, VR_AG_TRY_DISARMED);
		qc::VR_AG_DisarmTry (g_, by, qk::VR_AG_TRY_DISARMED);
		// return; // (in a tug: into your holding hand, vr_agrunt_tug_strike: vr_armedgrunt_play.qc)
		return;
	}
	// dir_z = 0;
	dir.z = 0.0f;
	// vector vel = normalize(dir) * (speed * (0.8 + random() * 0.4)) + '0 0 1' * (speed * 0.9);
	v0 = qbi::normalize (dir);
	t0 = QI (qbi::random () * 0.400000006f);
	v0 = v0 * (speed * (0.800000012f + QF (t0)));
	vel = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (speed * 0.899999976f));
	// float wid = g.vr_ag_wid;
	wid = E (g_)->vr_ag_wid;
	// VR_AG_DropHeld(g, vel);
	qc::VR_AG_DropHeld (g_, vel);
	// g.vr_ag_disarms = g.vr_ag_disarms + 1; // (its spare rounds: in its pockets, VR_AG_DropHeld)
	g_.set (&qfields::vr_ag_disarms, E (g_)->vr_ag_disarms + 1.0f);
	// VR_AG_DisarmFeedback(g, wid); // (its clatter, its grunt: vr_armedgrunt_play.qc)
	qc::VR_AG_DisarmFeedback (g_, wid);
	// VR_AG_Log(sprintf("disarmed (%s)", why));
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::disarmed_s, why).bits ())));
	// VR_AG_DisarmTry(g, by, VR_AG_TRY_DISARMED);
	qc::VR_AG_DisarmTry (g_, by, qk::VR_AG_TRY_DISARMED);
	// };
}

// vr_armedgrunt.qc:1358
void VR_AG_Disarm (Ent g_, glm::vec3 dir, float speed, Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Disarm);
	// void(entity g, vector dir, float speed, string why) VR_AG_Disarm = { VR_AG_DisarmBy(g, world, dir, speed, why); };
	qc::VR_AG_DisarmBy (g_, G->world, dir, speed, why);
}

// vr_armedgrunt.qc:1362
void VR_AG_Yank (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Yank);
	float wid, catching;
	int w;
	// float wid = g.vr_ag_wid;
	wid = E (g_)->vr_ag_wid;
	// if(g.vr_ag_prop)
	if (E (g_)->vr_ag_prop)
	{
		// setorigin(g.vr_ag_prop, VRGetEntHandPos(pl, h)); // (into your hand: a tug's pulled it a little behind it)
		bi::setorigin (E (g_)->vr_ag_prop,
		               (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand)));
	}
	// entity w = VR_AG_DropHeld(g, '0 0 0');
	w = qc::VR_AG_DropHeld (g_, glm::vec3 (0.0f, 0.0f, 0.0f)).ofs ();
	// if(!w)
	if (!w)
	{
		// return;
		return;
	}
	// VR_AG_DisarmFeedback(g, wid);
	qc::VR_AG_DisarmFeedback (g_, wid);
	// g.vr_ag_disarms = g.vr_ag_disarms + 1;
	g_.set (&qfields::vr_ag_disarms, E (g_)->vr_ag_disarms + 1.0f);
	// w.handtouch_ent = pl;
	Ent (w).set (&qfields::handtouch_ent, pl);
	// w.handtouch_hand = h;
	Ent (w).set (&qfields::handtouch_hand, h);
	// float catching = forcegrabCatching;
	catching = G->forcegrabCatching;
	// forcegrabCatching = TRUE; // (caught however long ago the grab began: a tug won)
	G->forcegrabCatching = G->TRUE_;
	// wpnthrow_handtouch_ent(w);
	qc::wpnthrow_handtouch_ent (Ent (w));
	// forcegrabCatching = catching;
	G->forcegrabCatching = catching;
	// VR_AG_Log(sprintf("yanked out of its hand by %s (hand %g)", pl.netname, h));
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::yanked_out_of_its_hand_by, E (pl)->netname.bits (), h).bits ())));
	// };
}

// vr_armedgrunt.qc:1388
float VR_AG_GripNow (Ent p, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_GripNow);
	float t0;
	int g_;
	// if(VR_HandGrabUtil_StartedHandGrabbing(pl, h))
	t0 = qc::VR_HandGrabUtil_StartedHandGrabbing (pl, h) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// entity g = p.owner;
	g_ = E (p)->owner.ofs ();
	// return g.health > 0 && isragdoll(g) && VR_Carry_GripPressed(pl, h);
	t0 = E (g_)->health > 0.0f;
	if (QI (t0))
	{
		bi::isragdoll (Ent (g_));
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Carry_GripPressed (pl, h);
	}
	return t0 && F (OFS_RETURN);
}

// A model's axes as drawn from its angles (R_RotateForEntity: its pitch the other way round from makevectors').
struct VR_AG_Axes
{
	glm::vec3 fw, left, up;
};
static VR_AG_Axes VR_AG_ModelAxes (glm::vec3 a)
{
	constexpr float rad = 0.0174532925f;
	const float y = a.y * rad, pt = -a.x * rad, r = a.z * rad;
	const float sy = qbi::sin (y), cy = qbi::cos (y), sp = qbi::sin (pt), cp = qbi::cos (pt), sr = qbi::sin (r),
	            cr = qbi::cos (r);
	const glm::vec3 fw (cp * cy, cp * sy, -sp);
	const glm::vec3 rt ((-sr * sp * cy) + (cr * sy), (-sr * sp * sy) - (cr * cy), -sr * cp);
	const glm::vec3 up ((cr * sp * cy) + (sr * sy), (cr * sp * sy) - (sr * cy), cr * cp);
	return VR_AG_Axes {fw, -rt, up};
}

// The world speed of the point of prop p at pos this frame: its origin's, plus its turn's at that point (from where it
// was as the frame began, VR_AG_PropWas). A swinging weapon's far end moves faster than its origin; a hand moving with
// the point it takes is holding still on it (testdebt4: a staggering grunt's barrel).
static glm::vec3 VR_AG_PointVel (Ent p, glm::vec3 pos)
{
	QCPP_VM ();
	if (E (p)->vr_ag_was_n < 1.0f || G->frametime <= 0.0f || qbi::vlen (E (p)->origin - E (p)->vr_ag_was_o1) >= 32.0f)
	{
		return glm::vec3 (0.0f);
	}
	const glm::vec3 d = pos - E (p)->origin;
	const VR_AG_Axes now = VR_AG_ModelAxes (E (p)->angles);
	const VR_AG_Axes was = VR_AG_ModelAxes (E (p)->vr_ag_was_a1);
	const glm::vec3 wasPoint = E (p)->vr_ag_was_o1 + (was.fw * qdot (d, now.fw)) + (was.left * qdot (d, now.left)) +
	                           (was.up * qdot (d, now.up));
	return (pos - wasPoint) * (1.0f / G->frametime);
}

// How fast (m/s, the player's time) a hand of pl's at `at`, moving at hv against him (units a second), goes for a grab
// of the held weapon p: against him, or against the weapon there, whichever is less. The weapon is the one he sees, as
// drawn: as its holder gets up its arms come out of the ragdoll's on another way than the server's weapon goes, and the
// server's goes a whole step of its holder's in one frame (a fist riding the weapon it saw was 2 to 4 m/s "too fast",
// and the press did nothing: fr_getup). The server's too: all there is where it isn't drawn.
float VR_AG_GrabSpeed (Ent p, Ent pl, glm::vec3 at, glm::vec3 hv)
{
	QCPP_VM ();
	const glm::vec3 world = hv + E (pl)->velocity;
	float best = qbi::min_ (qbi::vlen (hv), qbi::vlen (world - VR_AG_PointVel (p, at)));
	if (glm::vec3 drawn (0.0f); qvr::hitreact::drawnWeaponVel (NUM_FOR_EDICT (p.ed ()), at, drawn))
	{
		best = qbi::min_ (best, qbi::vlen (world - drawn));
	}
	return best * (G->vr_hand_time_scale > 0.0f ? G->vr_hand_time_scale : 1.0f) / qc::VRMetersToUnits ();
}

// vr_armedgrunt.qc:1400
void VR_AG_HandGrab (Ent p, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_HandGrab);
	float t1 = F (86994); // (read before written on a path: the VM's slot)
	float most, sp, t0;
	int self0, g_;
	glm::vec3 hv, v4;
	// if(!cvar_hget(cvarh_vr_agrunt_disarm_yank) || !(pl.flags & FL_CLIENT) || pl.health <= 0)
	t0 = !qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
	if (!QI (t0))
	{
		t1 = !(float)((int)E (pl)->flags & (int)G->FL_CLIENT_);
	}
	if ((t0 || t1) || E (pl)->health <= 0.0f)
	{
		// return;
		return;
	}
	// entity self0 = self;
	self0 = G->self.ofs ();
	// self = p;
	G->self = p;
	// if(cvar_hget(cvarh_vr_agrunt_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f;
	if (QI (t0))
	{
		// VR_AG_Log(sprintf("a hand (%g) on its weapon: empty %g, grabbing %g", h, VRIsHandEmpty(pl, h),
		// VR_AG_GripNow(self, pl, h)));
		t0 = qc::VRIsHandEmpty (pl, h);
		F (OFS_RETURN) = qc::VR_AG_GripNow (G->self, pl, h);
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_hand_g_on_its_weapon, h, t0, F (OFS_RETURN)).bits ())));
	}
	// if(!VR_Hand_Free(pl, h, VR_HANDFREE_LOCKED) || !VR_AG_GripNow(self, pl, h)) // (a busy hand takes no weapon)
	if (!qc::VR_Hand_Free (pl, h, qk::VR_HANDFREE_LOCKED) || !qc::VR_AG_GripNow (G->self, pl, h))
	{
		// self = self0;
		G->self = Ent (self0);
		// return;
		return;
	}
	// float most = cvar_hget(cvarh_vr_agrunt_grab_speed);
	most = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_speed);
	// vector hv = VRGetEntHandVelU(pl, h); // (against you; + your velocity: in the world)
	hv = qc::VRGetEntHandVelU (pl, h);
	// (The weapon's at the point the hand takes, not its origin's: a swinging barrel's end outruns it.)
	v4 = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
	sp = qc::VR_AG_GrabSpeed (G->self, pl, v4, hv);
	// if(cvar_hget(cvarh_vr_agrunt_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 2.0f;
	if (QI (t0))
	{
		// vlen(VRGetEntHandPos(pl, h) - self.origin)));
		F (OFS_RETURN) = qbi::vlen (v4 - E (G->self)->origin);
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_hand_g_takes_hold_of, h, sp, F (OFS_RETURN)).bits ())));
	}
	// if(most > 0 && sp > most)
	if ((most > 0.0f) && (sp > most))
	{
		// vr_ag_grab_fast = vr_ag_grab_fast + 1;
		G->vr_ag_grab_fast = G->vr_ag_grab_fast + 1.0f;
		// if(cvar_hget(cvarh_vr_agrunt_debug))
		t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) != 0.0f;
		if (QI (t1))
		{
			// sp, most));
			qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_hand_g_through_its_weapon, h, sp, most).bits ())));
		}
		// self = self0;
		G->self = Ent (self0);
		// return;
		return;
	}
	// entity g = self.owner;
	g_ = E (G->self)->owner.ofs ();
	// self = self0;
	G->self = Ent (self0);
	// deathgun: from a dead hand, into yours at once (vr_armedgrunt_deathgun.cpp)
	if (E (g_)->health <= 0.0f)
	{
		qc::VR_AG_DeathGunGrab (Ent (g_), p, pl, h);
		return;
	}
	// if(g.vr_ag_prop2 == p)
	if (E (g_)->vr_ag_prop2 == p)
	{
		// if(g.vr_ag_tug_pl)
		if (E (g_)->vr_ag_tug_pl)
		{
			// return; // (a tug over its other weapon: one at a time)
			return;
		}
		// VR_AG_Swap(g); // (its left hand's weapon grabbed: the first slot's, for the tug and the yank)
		qc::VR_AG_Swap (Ent (g_));
	}
	// VR_AG_GrabBy(g, pl, h);
	qc::VR_AG_GrabBy (Ent (g_), pl, h);
	// };
}

// vr_armedgrunt.qc:1460
void VR_AG_PropHandTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_PropHandTouch);
	// VR_AG_HandGrab(self, self.handtouch_ent, VRGetHandtouchHand(self));
	I (OFS_PARM0) = G->self.ofs ();
	QCPP_CALL (652805, 1, qct::VRGetHandtouchHand);
	F (OFS_PARM1) = E (G->self)->handtouch_ent.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = F (OFS_RETURN);
	QCPP_CALL (652809, 3, qct::VR_AG_HandGrab);
	// };
}

// vr_armedgrunt.qc:1467
void VR_AG_RagWeaponGrab (Ent g_, Ent pl, float h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RagWeaponGrab);
	float t2 = F (77517); // (read before written on a path: the VM's slot)
	float t1;
	int t3 = I (77518); // (read before written on a path: the VM's slot)
	int p;
	glm::vec3 at;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// vector at = VRGetEntHandPos(pl, h);
	at = (E (pl)->handpos * float (h != G->cVR_OffHand)) + (E (pl)->offhandpos * float (h == G->cVR_OffHand));
	// if(g.vr_ag_prop2 && (!p || vlen(g.vr_ag_prop2.origin - at) < vlen(p.origin - at)))
	t1 = E (g_)->vr_ag_prop2.bits ();
	if (QI (t1))
	{
		t2 = QCPP_ENOT (p);
		if (!QI (t2))
		{
			t3 = QI (qbi::vlen (E (E (g_)->vr_ag_prop2)->origin - at));
			t3 = QI (QF (t3) < qbi::vlen (E (p)->origin - at));
		}
		t2 = t2 || QF (t3);
	}
	if (t1 && t2)
	{
		// p = g.vr_ag_prop2;
		p = E (g_)->vr_ag_prop2.ofs ();
	}
	// if(!p)
	if (!p)
	{
		// return;
		return;
	}
	// vr_ag_raggrabs = vr_ag_raggrabs + 1;
	G->vr_ag_raggrabs = G->vr_ag_raggrabs + 1.0f;
	// if(cvar_hget(cvarh_vr_agrunt_debug))
	t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) != 0.0f;
	if (QI (t1))
	{
		// vlen(at - p.origin)));
		F (OFS_RETURN) = qbi::vlen (at - E (p)->origin);
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_hand_g_on_its_ragdoll, h, F (OFS_RETURN)).bits ())));
	}
	// VR_AG_HandGrab(p, pl, h);
	qc::VR_AG_HandGrab (Ent (p), pl, h);
	// };
}

// vr_armedgrunt.qc:1504
float VR_AG_DualPenalty (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DualPenalty);
	float ternary, t0;
	// return VR_AG_DualGuns(g) ? max(0, cvar_hget(cvarh_vr_agrunt_dual_penalty)) : 0;
	t0 = qc::VR_AG_DualGuns (g_) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_dual_penalty));
		ternary = t0;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_armedgrunt.qc:1510
float VR_AG_KickLeft (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_KickLeft);
	float t, t0;
	// float t = max(0.01, cvar_hget(cvarh_vr_heavy_recoil_time));
	t = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_heavy_recoil_time));
	// return p.vr_ag_hk * max(0, 1 - (time - p.vr_ag_hk_at) / t);
	t0 = E (p)->vr_ag_hk;
	t0 = t0 * qbi::max_ (0.0f, 1.0f - ((G->time - E (p)->vr_ag_hk_at) / t));
	return t0;
}

// vr_armedgrunt.qc:1519
glm::vec3 VR_AG_Angles (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Angles);
	glm::vec3 a;
	// a_x = atan2(d_z, sqrt(d_x * d_x + d_y * d_y)) * 57.29578;
	F (OFS_RETURN) = qbi::sqrt ((d.x * d.x) + (d.y * d.y));
	a.x = bi::atan2 (d.z, F (OFS_RETURN)) * 57.2957802f;
	// a_y = atan2(d_y, d_x) * 57.29578;
	a.y = bi::atan2 (d.y, d.x) * 57.2957802f;
	// a_z = 0;
	a.z = 0.0f;
	// return a;
	return a;
}

// vr_armedgrunt.qc:1552
float VR_AG_Lobs (float wid)
{
	const FnFrame frame (fnum::VR_AG_Lobs);
	float t0;
	// float(float wid) VR_AG_Lobs = { return wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ADGRENADE; };
	t0 = (wid == 8.0f) || (wid == 9.0f);
	return t0 || (wid == 21.0f);
}

// vr_armedgrunt.qc:1557
float VR_AG_XOn (Ent self, Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_XOn);
	float t0, t1;
	int p;
	// entity p = self.vr_ag_prop;
	p = self->vr_ag_prop.ofs ();
	// return cvar_hget(cvarh_vr_agrunt_aim_exposed) && (t.flags & FL_CLIENT) && self.vr_ai_gate <= 0 && p &&
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_exposed);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (t)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->vr_ai_gate <= 0.0f;
	}
	t0 = (t0 && t1) && QF (p);
	if (QI (t0))
	{
		// !VR_AG_Lobs(p.weapon) && (!p.vr_ag_native || p.weapon == WID_ENFRIFLE);
		t1 = !qc::VR_AG_Lobs (E (p)->weapon);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (p)->vr_ag_native || E (p)->weapon == 16.0f;
	}
	return t0 && t1;
}

// vr_armedgrunt.qc:1565
glm::vec3 VR_AG_XPoint (Ent t, float i, glm::vec3 side, glm::vec3 toward)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_XPoint);
	float head, ternary, top, w, ternary_77511, sd, z, s, ternary_77515, ternary_77516, ternary_77517, ternary_77518,
	    ternary_77519, ternary_77520, ternary_77524, t0;
	glm::vec3 lean, v0;
	// float head = t.headpos != '0 0 0' ? t.headpos_z - t.origin_z : t.view_ofs_z;
	if (qvne (E (t)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = E (t)->headpos.z - E (t)->origin.z;
	}
	else
	{
		ternary = E (t)->view_ofs.z;
	}
	head = ternary;
	// float top = t.maxs_z;
	top = E (t)->maxs.z;
	// if(cvar_hget(cvarh_vr_hull_hit_head))
	t0 = qbi::cvar_hget (G->cvarh_vr_hull_hit_head) != 0.0f;
	if (QI (t0))
	{
		// top = min(top, max(t.mins_z + 24, head + 5)); // (the engine's: to 5 over the headset, never under 24)
		top = qbi::min_ (top, qbi::max_ (E (t)->mins.z + 24.0f, head + 5.0f));
	}
	// float w = cvar_hget(cvarh_vr_hull_hit_width);
	w = qbi::cvar_hget (G->cvarh_vr_hull_hit_width);
	// w = (w > 0 ? min(w, 32) : 32) * 0.5;
	if (w > 0.0f)
	{
		t0 = qbi::min_ (w, 32.0f);
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 32.0f;
	}
	w = ternary_77511 * 0.5f;
	// float sd = max(2, w - 4); // (the sides: 4 in from the box's)
	sd = qbi::max_ (2.0f, w - 4.0f);
	// float z = 0;
	z = 0.0f;
	// float s = 0;
	s = 0.0f;
	// if(i > VR_AG_XPARTS)
	if (i > qk::VR_AG_XPARTS)
	{
		// s = i == 12 ? -(w + 14) : (i == 13 ? w + 14 : 0);
		if (i == 12.0f)
		{
			ternary_77515 = 0.0f - (w + 14.0f);
		}
		else
		{
			if (i == 13.0f)
			{
				ternary_77516 = w + 14.0f;
			}
			else
			{
				ternary_77516 = 0.0f;
			}
			ternary_77515 = ternary_77516;
		}
		s = ternary_77515;
		// return side * s + toward * (i == 11 ? w + 14 : 4) + '0 0 1' * (t.mins_z + 3);
		v0 = side * s;
		if (i == 11.0f)
		{
			ternary_77517 = w + 14.0f;
		}
		else
		{
			ternary_77517 = 4.0f;
		}
		v0 = v0 + (toward * ternary_77517);
		return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (t)->mins.z + 3.0f));
	}
	// if(i == 1) { z = 6; } // (the chest: as before)
	switch (qcpp_case (i))
	{
		case 1:
			z = 6.0f;
			// else if(i == 2) { z = head - 2; }
			break;
		case 2:
			z = head - 2.0f;
			// else if(i == 3) { z = -6; }
			break;
		case 3:
			z = -6.0f;
			// else if(i == 4 || i == 5) { z = 12; s = i == 4 ? -sd : sd; }
			break;
		default:
			if ((i == 4.0f) || (i == 5.0f))
			{
				z = 12.0f;
				if (i == 4.0f)
				{
					ternary_77518 = 0.0f - sd;
				}
				else
				{
					ternary_77518 = sd;
				}
				s = ternary_77518;
				// else if(i == 6 || i == 7) { z = head - 2; s = (i == 6 ? -sd : sd) * 0.75; }
			}
			else if ((i == 6.0f) || (i == 7.0f))
			{
				z = head - 2.0f;
				if (i == 6.0f)
				{
					ternary_77519 = 0.0f - sd;
				}
				else
				{
					ternary_77519 = sd;
				}
				s = ternary_77519 * 0.75f;
				// else if(i == 8 || i == 9) { z = -12; s = i == 8 ? -sd : sd; }
			}
			else if ((i == 8.0f) || (i == 9.0f))
			{
				z = -12.0f;
				if (i == 8.0f)
				{
					ternary_77520 = 0.0f - sd;
				}
				else
				{
					ternary_77520 = sd;
				}
				s = ternary_77520;
				// else { z = -18; }
			}
			else
			{
				z = -18.0f;
				// z = max(t.mins_z + 2, min(z, top - 2));
			}
			break;
	}
	t0 = E (t)->mins.z + 2.0f;
	z = qbi::max_ (t0, qbi::min_ (z, top - 2.0f));
	// vector lean = '0 0 0';
	lean = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(t.headpos != '0 0 0' && i <= 7 && i != 3)
	t0 = qvne (E (t)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)) && (i <= 7.0f);
	if (t0 && (i != 3.0f))
	{
		// lean = t.headpos - t.origin;
		lean = E (t)->headpos - E (t)->origin;
		// lean_z = 0;
		lean.z = 0.0f;
		// lean = lean * ((i == 2 || i == 6 || i == 7) ? 1 : 0.6);
		t0 = (i == 2.0f) || (i == 6.0f);
		if (t0 || (i == 7.0f))
		{
			ternary_77524 = 1.0f;
		}
		else
		{
			ternary_77524 = 0.600000024f;
		}
		lean = lean * ternary_77524;
	}
	// return lean + side * s + '0 0 1' * z;
	return (lean + (side * s)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * z);
}

// vr_armedgrunt.qc:1605
glm::vec3 VR_AG_XFrom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_XFrom);
	int p;
	glm::vec3 m, ternary, v0;
	// entity p = self.vr_ag_prop;
	p = self->vr_ag_prop.ofs ();
	// vector m = p ? weaponmuzzle(p) : self.origin + self.view_ofs;
	if (p)
	{
		v0 = qc::weaponmuzzle (Ent (p));
		ternary = v0;
	}
	else
	{
		ternary = self->origin + self->view_ofs;
	}
	m = ternary;
	// if(pointcontents(m) == CONTENT_SOLID)
	if (bi::pointcontents (m) == G->CONTENT_SOLID_)
	{
		// m = self.origin + self.view_ofs;
		m = self->origin + self->view_ofs;
	}
	// return m;
	return m;
}

// vr_armedgrunt.qc:1618
float VR_AG_XReach (Ent self, glm::vec3 from, Ent t, glm::vec3 ofs, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_XReach);
	glm::vec3 at;
	// vector at = t.origin + ofs;
	at = E (t)->origin + ofs;
	// vr_ag_xtraces = vr_ag_xtraces + 1;
	G->vr_ag_xtraces = G->vr_ag_xtraces + 1.0f;
	// traceline(from, at, MOVE_HITMODEL, self);
	bi::traceline (from, at, G->FL_ONGROUND_, self);
	// if(trace_startsolid)
	if (G->trace_startsolid != 0.0f)
	{
		// return trace_ent == t && i <= VR_AG_XPARTS; // (its muzzle in you, up close: a hit; in a wall: none)
		return (G->trace_ent == t) && (i <= qk::VR_AG_XPARTS);
	}
	// if(i <= VR_AG_XPARTS)
	if (i <= qk::VR_AG_XPARTS)
	{
		// return trace_ent == t;
		return G->trace_ent == t;
	}
	// if(trace_ent != t && vlen(trace_endpos - at) > 16)
	if (G->trace_ent != t && qbi::vlen (G->trace_endpos - at) > 16.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_ag_xtraces = vr_ag_xtraces + 1;
	G->vr_ag_xtraces = G->vr_ag_xtraces + 1.0f;
	// traceline(trace_endpos + '0 0 2', t.origin, TRUE, self);
	bi::traceline (G->trace_endpos + glm::vec3 (0.0f, 0.0f, 2.0f), E (t)->origin, G->TRUE_, self);
	// return trace_fraction == 1 || trace_ent == t;
	return (G->trace_fraction == 1.0f) || (G->trace_ent == t);
}

// vr_armedgrunt.qc:1642
float VR_AG_Expose (Ent self, float force)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Expose);
	float t1 = F (77535); // (read before written on a path: the VM's slot)
	float ternary, cur, i, show, n, l, ternary_77522, ternary_77523, rl, t0;
	int t;
	glm::vec3 from, toward, ternary_77508, side, o, ol, orr, ternary_77531, v0;
	// entity t = self.enemy;
	t = self->enemy.ofs ();
	// if(!t || !VR_AG_XOn(t))
	t0 = QCPP_ENOT (t);
	if (!QI (t0))
	{
		t1 = !qc::VR_AG_XOn (self, Ent (t));
	}
	if (t0 || t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(t != self.vr_ag_xfor)
	if (t != self->vr_ag_xfor.ofs ())
	{
		// self.vr_ag_xfor = t;
		self.set (&qfields::vr_ag_xfor, Ent (t));
		// self.vr_ag_xpart = 0;
		self.set (&qfields::vr_ag_xpart, 0.0f);
		// self.vr_ag_xlast = 1;
		self.set (&qfields::vr_ag_xlast, 1.0f);
		// self.vr_ag_xshift = 0;
		self.set (&qfields::vr_ag_xshift, 0.0f);
		// self.vr_ag_xofs = '0 0 6';
		self.set (&qfields::vr_ag_xofs, glm::vec3 (0.0f, 0.0f, 6.0f));
		// self.vr_ag_xat = -1;
		self.set (&qfields::vr_ag_xat, -1.0f);
	}
	// if(self.vr_ag_xat >= 0 && time - self.vr_ag_xat < (force ? 0.05 : VR_AG_XSTEP - 0.001))
	t0 = self->vr_ag_xat >= 0.0f;
	if (QI (t0))
	{
		t1 = G->time - self->vr_ag_xat;
		if (force != 0.0f)
		{
			ternary = 0.0500000007f;
		}
		else
		{
			ternary = 0.0989999995f;
		}
		t1 = t1 < ternary;
	}
	if (t0 && t1)
	{
		// return self.vr_ag_xpart > 0;
		return self->vr_ag_xpart > 0.0f;
	}
	// self.vr_ag_xat = time;
	self.set (&qfields::vr_ag_xat, G->time);
	// vector from = VR_AG_XFrom();
	from = qc::VR_AG_XFrom (self);
	// vector toward = from - t.origin;
	toward = from - E (t)->origin;
	// toward_z = 0;
	toward.z = 0.0f;
	// toward = vlen(toward) > 0.1 ? normalize(toward) : '1 0 0';
	t0 = qbi::vlen (toward) > 0.100000001f;
	if (QI (t0))
	{
		v0 = qbi::normalize (toward);
		ternary_77508 = v0;
	}
	else
	{
		ternary_77508 = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	toward = ternary_77508;
	// side_x = -toward_y; // (its right as it looks at you: its line's x up)
	side.x = 0.0f - toward.y;
	// side_y = toward_x;
	side.y = toward.x;
	// side_z = 0;
	side.z = 0.0f;
	// float cur = self.vr_ag_xpart;
	cur = self->vr_ag_xpart;
	// float show = cvar_hget(cvarh_vr_agrunt_aim_exposed_show);
	show = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_exposed_show);
	// if(cur > 0 && time - self.vr_ag_xsince < cvar_hget(cvarh_vr_agrunt_aim_exposed_hold))
	t0 = cur > 0.0f;
	if (QI (t0))
	{
		t1 = G->time - self->vr_ag_xsince;
		t1 = t1 < qbi::cvar_hget (G->cvarh_vr_agrunt_aim_exposed_hold);
	}
	if (t0 && t1)
	{
		// o = VR_AG_XPoint(t, cur, side, toward) + side * self.vr_ag_xshift;
		QSETV (OFS_RETURN, qc::VR_AG_XPoint (Ent (t), cur, side, toward));
		o = QV (OFS_RETURN) + (side * self->vr_ag_xshift);
		// if(VR_AG_XReach(from, t, o, cur))
		t0 = qc::VR_AG_XReach (self, from, Ent (t), o, cur) != 0.0f;
		if (QI (t0))
		{
			// self.vr_ag_xofs = o; // (kept: still showing)
			self.set (&qfields::vr_ag_xofs, o);
			// if(show) { particle(t.origin + o, '0 0 0', 192, 4); }
			if (show != 0.0f)
			{
				bi::particle (E (t)->origin + o, glm::vec3 (0.0f, 0.0f, 0.0f), 192.0f, 4.0f);
			}
			// return TRUE;
			return G->TRUE_;
		}
		// float n = VR_AG_XPARTS;
	}
	n = G->MOVETYPE_BOUNCE_;
	// if(VR_AG_MinRange(self.vr_ag_prop.weapon) > 0 && (t.flags & FL_ONGROUND))
	t0 = qc::VR_AG_MinRange (E (self->vr_ag_prop)->weapon) > 0.0f;
	if (QI (t0))
	{
		t1 = (float)((int)E (t)->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 && t1)
	{
		// n = n + 3; // (a rocket: the floor at your feet, its burst reaching you, when nothing of you shows)
		n = n + 3.0f;
	}
	// for(i = 1; i <= n; i++)
	i = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= n))
			break;
		// o = VR_AG_XPoint(t, i, side, toward);
		o = qc::VR_AG_XPoint (Ent (t), i, side, toward);
		// if(VR_AG_XReach(from, t, o, i))
		t0 = qc::VR_AG_XReach (self, from, Ent (t), o, i) != 0.0f;
		if (QI (t0))
		{
			// if(i != cur)
			if (i != cur)
			{
				// self.vr_ag_xsince = time;
				self.set (&qfields::vr_ag_xsince, G->time);
			}
			// self.vr_ag_xshift = 0;
			self.set (&qfields::vr_ag_xshift, 0.0f);
			// if(i <= 3)
			if (i <= 3.0f)
			{
				// float l = (i == 1) ? 4 : ((i == 2) ? 6 : 8);
				if (i == 1.0f)
				{
					ternary_77522 = 4.0f;
				}
				else
				{
					if (i == 2.0f)
					{
						ternary_77523 = 6.0f;
					}
					else
					{
						ternary_77523 = 8.0f;
					}
					ternary_77522 = ternary_77523;
				}
				l = ternary_77522;
				// vector ol = VR_AG_XPoint(t, l, side, toward);
				ol = qc::VR_AG_XPoint (Ent (t), l, side, toward);
				// vector orr = VR_AG_XPoint(t, l + 1, side, toward);
				orr = qc::VR_AG_XPoint (Ent (t), l + 1.0f, side, toward);
				// float rl = VR_AG_XReach(from, t, ol, l);
				rl = qc::VR_AG_XReach (self, from, Ent (t), ol, l);
				// if(rl != VR_AG_XReach(from, t, orr, l + 1))
				t0 = rl != qc::VR_AG_XReach (self, from, Ent (t), orr, l + 1.0f);
				if (QI (t0))
				{
					// self.vr_ag_xshift = ((rl ? ol : orr) - o) * side * 0.5;
					if (rl != 0.0f)
					{
						ternary_77531 = ol;
					}
					else
					{
						ternary_77531 = orr;
					}
					self.set (&qfields::vr_ag_xshift, qdot (ternary_77531 - o, side) * 0.5f);
					// o = o + side * self.vr_ag_xshift;
					o = o + (side * self->vr_ag_xshift);
				}
				// self.vr_ag_xpart = i;
			}
			self.set (&qfields::vr_ag_xpart, i);
			// self.vr_ag_xlast = i;
			self.set (&qfields::vr_ag_xlast, i);
			// self.vr_ag_xofs = o;
			self.set (&qfields::vr_ag_xofs, o);
			// if(show) { particle(t.origin + o, '0 0 0', 192, 4); }
			if (show != 0.0f)
			{
				bi::particle (E (t)->origin + o, glm::vec3 (0.0f, 0.0f, 0.0f), 192.0f, 4.0f);
			}
			// return TRUE;
			return G->TRUE_;
		}
		// }
		i = i + 1.0f;
	}
	// self.vr_ag_xpart = 0;
	self.set (&qfields::vr_ag_xpart, 0.0f);
	// self.vr_ag_xofs = VR_AG_XPoint(t, self.vr_ag_xlast, side, toward) + side * self.vr_ag_xshift; // (where it last aimed)
	QSETV (OFS_RETURN, qc::VR_AG_XPoint (Ent (t), self->vr_ag_xlast, side, toward));
	v0 = QV (OFS_RETURN) + (side * self->vr_ag_xshift);
	self.set (&qfields::vr_ag_xofs, v0);
	// if(show) { particle(t.origin + self.vr_ag_xofs, '0 0 0', 73, 4); }
	if (show != 0.0f)
	{
		bi::particle (E (t)->origin + self->vr_ag_xofs, glm::vec3 (0.0f, 0.0f, 0.0f), 73.0f, 4.0f);
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt.qc:1727
glm::vec3 VR_AG_AimPoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_AimPoint);
	float t1;
	int t;
	glm::vec3 at, v0, v1;
	// entity t = self.enemy;
	t = self->enemy.ofs ();
	// vector at = VR_AI_Origin(t) - t.velocity * (0.15 * VR_Attr_Mult(self, VR_ATTR_ST_AIMLAG)); // (an elite's: none, vr_elite_aimlag)
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (t)));
	v0 = E (t)->velocity;
	v1 = QV (OFS_RETURN);
	t1 = 0.150000006f * qc::VR_Attr_Mult (self, G->AID_PLASMA_);
	at = v1 - (v0 * t1);
	// if(t.flags & FL_CLIENT)
	if ((float)((int)E (t)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// if(VR_AG_XOn(t))
		t1 = qc::VR_AG_XOn (self, Ent (t)) != 0.0f;
		if (QI (t1))
		{
			// VR_AG_Expose(FALSE);
			qc::VR_AG_Expose (self, G->cVR_OffHand);
			// return at + self.vr_ag_xofs; // (the part of you it can hit: vr_agrunt_aim_exposed)
			return at + self->vr_ag_xofs;
		}
		// at_z = at_z + 6; // (a player's chest, not his origin's waist)
		at.z = at.z + 6.0f;
	}
	// return at;
	return at;
}

// vr_armedgrunt.qc:1742
glm::vec3 VR_AG_AimDir (Ent self, glm::vec3 from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_AimDir);
	float err, t0, t3;
	glm::vec3 dir, a;
	// vector dir = normalize(VR_AG_AimPoint() - from);
	dir = qbi::normalize (qc::VR_AG_AimPoint (self) - from);
	// float err = cvar_hget(cvarh_vr_agrunt_aim_error) * (1 + vr_ag_aim_mult) / VR_AGAI_Accuracy(); // (vr_agrunt_ai_accuracy)
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_error) * (1.0f + G->vr_ag_aim_mult);
	err = t0 / qc::VR_AGAI_Accuracy (self);
	// err = err + VR_Lean_Spread(self) * VR_AIMCONE_DEG; // QVR: you leaning from cover, partly hidden (vr_leanaim.qc)
	F (OFS_RETURN) = qc::VR_Lean_Spread (self);
	err = err + (F (OFS_RETURN) * G->VR_AIMCONE_DEG_);
	// if(err > 0)
	if (err > 0.0f)
	{
		// vector a = VR_AG_Angles(dir);
		a = qc::VR_AG_Angles (dir);
		// a_x = -a_x + crandom() * err; // (a view's pitch for makevectors)
		t0 = 0.0f - a.x;
		t3 = qc::crandom () * err;
		a.x = t0 + t3;
		// a_y = a_y + crandom() * err;
		t0 = qc::crandom () * err;
		a.y = a.y + t0;
		// makevectors(a);
		bi::makevectors (a);
		// dir = v_forward;
		dir = G->v_forward;
	}
	// return dir;
	return dir;
}

// vr_armedgrunt.qc:1772
float VR_AG_MissRight (glm::vec3 m, glm::vec3 dir, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_MissRight);
	glm::vec3 off, right;
	// vector off = m + dir * ((at - m) * dir) - at;
	off = (m + (dir * qdot (at - m, dir))) - at;
	// right_x = dir_y; // (dir x up)
	right.x = dir.y;
	// right_y = -dir_x;
	right.y = 0.0f - dir.x;
	// right_z = 0;
	right.z = 0.0f;
	// right = normalize(right);
	right = qbi::normalize (right);
	// vr_ag_miss_up = off_z;
	G->vr_ag_miss_up = off.z;
	// return off * right;
	return qdot (off, right);
}

// vr_armedgrunt.qc:1791
glm::vec3 VR_AG_DrawnMuzzle (Ent p, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DrawnMuzzle);
	float ang, t0;
	glm::vec3 m, turn, ax, v0;
	// vector m = weaponmuzzle(p);
	m = qc::weaponmuzzle (p);
	// if(m == p.origin)
	if (qveq (m, E (p)->origin))
	{
		// m = p.origin + dir * 16;
		m = E (p)->origin + (dir * 16.0f);
	}
	// vr_ag_dm_dir = dir;
	G->vr_ag_dm_dir = dir;
	// vr_ag_dm_turn = 0;
	G->vr_ag_dm_turn = 0.0f;
	// if(cvar_hget(cvarh_vr_agrunt_shot_drawn) && vr_ag_rf_dir == '0 0 0') // (a ragdoll's shot: its own line, VR_AG_RagFire)
	t0 = (svs.maxclients <= 1 ? qbi::cvar_hget (G->cvarh_vr_agrunt_shot_drawn)
	                          : 0.0f) /* (sysprefs, part A Armed 2: single player only, the host's drawn view) */;
	if (t0 && qveq (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vector turn = weapondrawnpose(p, 0, 21);
		turn = bi::weapondrawnpose (p, 0.0f, 21.0f);
		// float ang = vlen(turn);
		ang = qbi::vlen (turn);
		// if(ang > 0.01 && ang < 30)
		if ((ang > 0.00999999978f) && (ang < 30.0f))
		{
			// vector ax = turn * (1 / ang);
			ax = turn * (1.0f / ang);
			// vr_ag_dm_dir = normalize(VR_AG_Rotate(dir, ax, ang));
			G->vr_ag_dm_dir = qbi::normalize (qc::VR_AG_Rotate (dir, ax, ang));
			// m = p.origin + weapondrawnpose(p, 0, 22) + VR_AG_Rotate(m - p.origin, ax, ang);
			v0 = E (p)->origin;
			v0 = v0 + bi::weapondrawnpose (p, 0.0f, 22.0f);
			m = v0 + qc::VR_AG_Rotate (m - E (p)->origin, ax, ang);
			// vr_ag_dm_turn = ang;
			G->vr_ag_dm_turn = ang;
		}
		// return m;
	}
	return m;
}

// vr_armedgrunt.qc:1815
void VR_AG_SetHand (Ent p, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SetHand);
	float xp, ternary, t1, t3, t4;
	int t0;
	glm::vec3 dir0, a, m, at, old, e, c, v0;
	// vector dir0 = dir; // (as aimed: from its grip, its error and kick in it)
	dir0 = dir;
	// self.vr_ag_aim = dir;
	game::self ().set (&qfields::vr_ag_aim, dir);
	// VR_AG_PlaceProp(self, p);
	qc::VR_AG_PlaceProp (G->self, p);
	// self.handpos = p.origin;
	game::self ().set (&qfields::handpos, E (p)->origin);
	// vector a = VR_AG_Angles(dir);
	a = qc::VR_AG_Angles (dir);
	// a_x = -a_x; // (a view's pitch, as the hands')
	a.x = 0.0f - a.x;
	// self.handrot = a;
	game::self ().set (&qfields::handrot, a);
	// self.shotrot = '0 0 0';
	game::self ().set (&qfields::shotrot, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.handvel = '0 0 0';
	game::self ().set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vector m = VR_AG_DrawnMuzzle(p, dir);
	m = qc::VR_AG_DrawnMuzzle (p, dir);
	// if(cvar_hget(cvarh_vr_agrunt_shot_drawn))
	t0 = QI ((svs.maxclients <= 1 ? qbi::cvar_hget (G->cvarh_vr_agrunt_shot_drawn) : 0.0f) /* (sysprefs, part A Armed 2: single player only, the host's drawn view) */ !=
	         0.0f);
	if (t0)
	{
		// if(vr_ag_dm_turn > 0)
		if (G->vr_ag_dm_turn > 0.0f)
		{
			// dir = vr_ag_dm_dir;
			dir = G->vr_ag_dm_dir;
			// a = VR_AG_Angles(dir);
			a = qc::VR_AG_Angles (dir);
			// a_x = -a_x;
			a.x = 0.0f - a.x;
			// self.handrot = a;
			game::self ().set (&qfields::handrot, a);
			// vr_ag_drawn_shots = vr_ag_drawn_shots + 1;
			G->vr_ag_drawn_shots = G->vr_ag_drawn_shots + 1.0f;
			// vr_ag_drawn_deg = vr_ag_drawn_deg + vr_ag_dm_turn;
			G->vr_ag_drawn_deg = G->vr_ag_drawn_deg + G->vr_ag_dm_turn;
		}
		// vr_ag_all_shots = vr_ag_all_shots + 1;
		G->vr_ag_all_shots = G->vr_ag_all_shots + 1.0f;
	}
	// if(vr_ag_shot_on && self.enemy)
	if (G->vr_ag_shot_on && E (G->self)->enemy.bits ())
	{
		// vector at = VR_AG_AimPoint();
		at = qc::VR_AG_AimPoint (game::self ());
		// vector old = vectoangles(dir); // (the old way, measured: this line, its angles in whole degrees)
		old = bi::vectoangles (dir);
		// old_x = -old_x;
		old.x = 0.0f - old.x;
		// makevectors(old);
		bi::makevectors (old);
		// vr_ag_miss_raw = VR_AG_MissRight(m, v_forward, at);
		G->vr_ag_miss_raw = qc::VR_AG_MissRight (m, G->v_forward, at);
		// if(vlen(at - m) > 8)
		t0 = QI (qbi::vlen (at - m) > 8.0f);
		if (t0)
		{
			// vector e = VR_AG_Angles(dir0) - VR_AG_Angles(vr_ag_shot_straight);
			v0 = qc::VR_AG_Angles (dir0);
			e = v0 - qc::VR_AG_Angles (G->vr_ag_shot_straight);
			// vector c = VR_AG_Angles(normalize(at - m));
			c = qc::VR_AG_Angles (qbi::normalize (at - m));
			// c_x = -(c_x + VR_Wrap180(e_x)); // (a view's pitch for makevectors)
			t1 = 360.0f * qbi::floor ((e.x + 180.0f) / 360.0f);
			c.x = 0.0f - (c.x + (e.x - t1));
			// c_y = c_y + VR_Wrap180(e_y);
			// QVR (agshotmeasure, 2026-12-04): its own yaw error (the source switch's C++ took e.x, the pitch error's)
			t3 = 360.0f * qbi::floor ((e.y + 180.0f) / 360.0f);
			c.y = c.y + (e.y - t3);
			// c_z = 0;
			c.z = 0.0f;
			// makevectors(c);
			bi::makevectors (c);
			// dir = v_forward;
			dir = G->v_forward;
			// self.handrot = c;
			game::self ().set (&qfields::handrot, c);
		}
		// makevectors(self.handrot); // (as fired: its hand's angles, the shot's line)
		bi::makevectors (E (G->self)->handrot);
		// vr_ag_miss_lat = VR_AG_MissRight(m, v_forward, at);
		G->vr_ag_miss_lat = qc::VR_AG_MissRight (m, G->v_forward, at);
		// vr_ag_miss_d = vlen(at - m);
		G->vr_ag_miss_d = qbi::vlen (at - m);
		// vr_ag_miss_n = vr_ag_miss_n + 1;
		G->vr_ag_miss_n = G->vr_ag_miss_n + 1.0f;
		// float xp = VR_AG_XOn(self.enemy) ? min(13, self.vr_ag_xpart) : 1;
		t4 = qc::VR_AG_XOn (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
		if (QI (t4))
		{
			t4 = qbi::min_ (13.0f, E (G->self)->vr_ag_xpart);
			ternary = t4;
		}
		else
		{
			ternary = 1.0f;
		}
		xp = ternary;
		// vr_ag_xshots[xp] = vr_ag_xshots[xp] + 1;
		t4 = (qc::ArrayGet_vr_ag_xshots (xp), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_vr_ag_xshots (xp, t4);
	}
	// self.muzzlepos = m;
	game::self ().set (&qfields::muzzlepos, m);
	// self.weapon = p.weapon;
	game::self ().set (&qfields::weapon, E (p)->weapon);
	// self.weaponflags = p.weaponflags;
	game::self ().set (&qfields::weaponflags, E (p)->weaponflags);
	// self.weaponinst = p.weaponinst;
	game::self ().set (&qfields::weaponinst, E (p)->weaponinst);
	// makevectors(self.handrot);
	bi::makevectors (E (G->self)->handrot);
	// QVR (agshotmeasure: a measurement, vr_agshot_start; reads the game, changes nothing): the shot as fired
	if (qvr::agshotmeasure::on () && (G->vr_ag_shot_on || qvne (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f))))
	{
		qvr::agshotmeasure::Shot s;
		s.shooter = PROG_TO_EDICT (qcpp_i (G->self));
		s.prop = PROG_TO_EDICT (qcpp_i (p));
		s.dirAI = dir0;
		s.m = m;
		s.dir = G->v_forward;
		s.m0 = qc::weaponmuzzle (p);
		if (qveq (s.m0, E (p)->origin))
		{
			s.m0 = E (p)->origin + (dir0 * 16.0f);
		}
		s.at = at;
		s.straight = G->vr_ag_shot_straight;
		s.converged = G->vr_ag_shot_on && E (G->self)->enemy.bits () && qbi::vlen (at - m) > 8.0f;
		s.ragdoll = !G->vr_ag_shot_on;
		s.turned = G->vr_ag_dm_turn > 0.0f && qbi::cvar_hget (G->cvarh_vr_agrunt_shot_drawn) != 0.0f;
		s.fallen = E (G->self)->vr_ag_fall_down != 0.0f;
		qvr::agshotmeasure::note (s);
		bi::makevectors (E (G->self)->handrot); // (as it was)
	}
	// };
}

// vr_armedgrunt.qc:1885
float VR_AG_FriendSpread (float wid)
{
	const FnFrame frame (fnum::VR_AG_FriendSpread);
	// if(wid == WID_SUPER_SHOTGUN) { return 6; }
	if (wid == 5.0f)
	{
		return 6.0f;
	}
	// if(wid == WID_SHOTGUN) { return 3.5; }
	if (wid == 4.0f)
	{
		return 3.5f;
	}
	// if(VR_AG_Class(wid) == VR_AG_CLASS_MELEE || VR_AG_Class(wid) == VR_AG_CLASS_FISTS) { return 15; }
	if (qc::VR_AG_Class (wid) == 1.0f || qc::VR_AG_Class (wid) == 0.0f)
	{
		return 15.0f;
	}
	// return 2;
	return 2.0f;
}

// vr_armedgrunt.qc:1894
float VR_AI_IsFriend (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_IsFriend);
	float t0;
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	// return e && e != self && e != self.enemy && (e.flags & FL_MONSTER) && e.health > 0 && e.enemy != self;
	t0 = e.bits () && (e != self);
	if (QI (t0))
	{
		t1 = QI (e != self->enemy);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (e)->flags & (int)G->FL_MONSTER_));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (e)->health > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (e)->enemy != self);
	}
	return t0 && QF (t1);
}

// vr_armedgrunt.qc:1901
Ent VR_AG_FriendInLine (Ent self, glm::vec3 from, float deg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FriendInLine);
	float dist, i, ternary_77518, ternary_77522, t5;
	int targ;
	glm::vec3 to, dir, side, ternary, r, v0;
	// entity targ = self.enemy;
	targ = self->enemy.ofs ();
	// vector to = VR_AI_Origin(targ) + targ.view_ofs * 0.5; // (its chest)
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (targ)));
	to = QV (OFS_RETURN) + (E (targ)->view_ofs * 0.5f);
	// float dist = vlen(to - from);
	dist = qbi::vlen (to - from);
	// if(dist < 1)
	if (dist < 1.0f)
	{
		// return world;
		return G->world;
	}
	// traceline(self.origin + '0 0 8', from, FALSE, self);
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 8.0f), from, G->cVR_OffHand, self);
	// if(VR_AI_IsFriend(trace_ent))
	t5 = qc::VR_AI_IsFriend (self, G->trace_ent) != 0.0f;
	if (QI (t5))
	{
		// return trace_ent;
		return G->trace_ent;
	}
	// vector dir = (to - from) * (1 / dist);
	dir = (to - from) * (1.0f / dist);
	// side_x = dir_y;
	side.x = dir.y;
	// side_y = -dir_x;
	side.y = 0.0f - dir.x;
	// side_z = 0;
	side.z = 0.0f;
	// side = vlen(side) > 0.01 ? normalize(side) : '1 0 0';
	t5 = qbi::vlen (side) > 0.00999999978f;
	if (QI (t5))
	{
		v0 = qbi::normalize (side);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	side = ternary;
	// for(i = 0; i < (deg > 0 ? 5 : 1); i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (deg > 0.0f)
		{
			ternary_77518 = 5.0f;
		}
		else
		{
			ternary_77518 = 1.0f;
		}
		if (!(i < ternary_77518))
			break;
		// vector r = dir;
		r = dir;
		// if(i == 1) { r = VR_AG_Rotate(dir, '0 0 1', deg); }
		switch (qcpp_case (i))
		{
			case 1:
				r = qc::VR_AG_Rotate (dir, glm::vec3 (0.0f, 0.0f, 1.0f), deg);
				// else if(i == 2) { r = VR_AG_Rotate(dir, '0 0 1', -deg); }
				break;
			case 2:
				r = qc::VR_AG_Rotate (dir, glm::vec3 (0.0f, 0.0f, 1.0f), 0.0f - deg);
				// else if(i == 3) { r = VR_AG_Rotate(dir, side, deg); }
				break;
			case 3:
				r = qc::VR_AG_Rotate (dir, side, deg);
				// else if(i == 4) { r = VR_AG_Rotate(dir, side, -deg); }
				break;
			case 4:
				r = qc::VR_AG_Rotate (dir, side, 0.0f - deg);
				break;
		}
		// traceline(from, from + r * dist, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
		v0 = from + (r * dist);
		if (self->vr_ai_gate > 0.0f)
		{
			ternary_77522 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		}
		else
		{
			ternary_77522 = G->cVR_OffHand;
		}
		bi::traceline (from, v0, ternary_77522, self);
		// if(VR_AI_IsFriend(trace_ent))
		t5 = qc::VR_AI_IsFriend (self, G->trace_ent) != 0.0f;
		if (QI (t5))
		{
			// return trace_ent;
			return G->trace_ent;
		}
		// }
		i = i + 1.0f;
	}
	// return world;
	return G->world;
}

// vr_armedgrunt.qc:1943
float VR_AI_FriendCare (Ent self, Ent f, float care, float giveup, float step, float forget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_FriendCare);
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	float off;
	int ternary, t0;
	glm::vec3 toEnemy;
	// if(!f)
	if (!f)
	{
		// self.vr_ag_ff_since = 0;
		self.set (&qfields::vr_ag_ff_since, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(self.vr_ag_ff_since <= 0 || time - self.vr_ag_ff_last > forget)
	t0 = QI (self->vr_ag_ff_since <= 0.0f);
	if (!t0)
	{
		t1 = (G->time - self->vr_ag_ff_last) > forget;
	}
	if (QF (t0) || t1)
	{
		// self.vr_ag_ff_since = time;
		self.set (&qfields::vr_ag_ff_since, G->time);
	}
	// self.vr_ag_ff_last = time;
	self.set (&qfields::vr_ag_ff_last, G->time);
	// if(giveup > 0 && time - self.vr_ag_ff_since >= giveup)
	t0 = QI (giveup > 0.0f);
	if (t0)
	{
		t1 = (G->time - self->vr_ag_ff_since) >= giveup;
	}
	if (QF (t0) && t1)
	{
		// VR_AG_Log(sprintf("its %s in the way %.1f s: fires anyway", f.classname, time - self.vr_ag_ff_since));
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::its_s_in_the_way_1f, E (f)->classname.bits (), G->time - self->vr_ag_ff_since).bits ())));
		// self.vr_ag_ff_since = time;
		self.set (&qfields::vr_ag_ff_since, G->time);
		// return FALSE;
		return 0.0f;
	}
	// if(random() >= care)
	t0 = QI (qbi::random () >= care);
	if (t0)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector toEnemy = self.enemy.origin - self.origin;
	toEnemy = E (self->enemy)->origin - self->origin;
	// makevectors([0, vectoyaw(toEnemy), 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (toEnemy));
	// float off = (f.origin - self.origin) * v_right;
	off = qdot (E (f)->origin - self->origin, G->v_right);
	// if(fabs(off) > 4)
	t0 = QI (qbi::fabs (off) > 4.0f);
	if (t0)
	{
		// self.lefty = off > 0; // (lefty: VR_AG_Run's step to its left)
		self.set (&qfields::lefty, off > 0.0f);
	}
	// if(time >= self.vr_ag_ff_until)
	if (G->time >= self->vr_ag_ff_until)
	{
		// self.lefty ? "left" : "right"));
		if (self->lefty != 0.0f)
		{
			ternary = qstr::left.id ();
		}
		else
		{
			ternary = qstr::right.id ();
		}
		qc::VR_AG_Log (
		    Str (QI (bi::sprintf (qstr::holds_its_s_in_the_way, E (f)->classname.bits (), off, ternary).bits ())));
	}
	// self.vr_ag_ff_until = time + step * (1 + random());
	t0 = QI (1.0f + qbi::random ());
	self.set (&qfields::vr_ag_ff_until, G->time + (step * QF (t0)));
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:1984
float VR_AG_FriendHold (Ent self, glm::vec3 from, float deg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FriendHold);
	float care, t0;
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	// float care = cvar_hget(cvarh_vr_agrunt_friendly_care);
	care = qbi::cvar_hget (G->cvarh_vr_agrunt_friendly_care);
	// if(care <= 0 || !self.enemy)
	t0 = care <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (self->enemy));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_AI_FriendCare(VR_AG_FriendInLine(from, deg), care, cvar_hget(cvarh_vr_agrunt_friendly_giveup), 0.4, 1.5))
	t0 = qc::VR_AG_FriendInLine (self, from, deg).bits ();
	t0 = qc::VR_AI_FriendCare (self, Ent (QI (t0)), care, qbi::cvar_hget (G->cvarh_vr_agrunt_friendly_giveup), 0.400000006f, 1.5f);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_ag_ff_held = vr_ag_ff_held + 1;
	G->vr_ag_ff_held = G->vr_ag_ff_held + 1.0f;
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:2014
glm::vec3 VR_AG_BlastPoint (Ent self, float wid, glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlastPoint);
	glm::vec3 a;
	// if(wid == WID_ROCKET_LAUNCHER || wid == WID_ADROCKET)
	if ((wid == 10.0f) || (wid == 20.0f))
	{
		// traceline(from, from + dir * 4096, FALSE, self);
		bi::traceline (from, from + (dir * 4096.0f), G->cVR_OffHand, self);
		// return trace_endpos;
		return G->trace_endpos;
	}
	// vector a = VR_AG_Angles(dir);
	a = qc::VR_AG_Angles (dir);
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// makevectors(a);
	bi::makevectors (a);
	// return VR_AG_ArcBurst(from, v_forward * 600 + v_up * 200, wid == WID_PROXIMITY_GUN);
	return qc::VR_AG_ArcBurst (self, from, (G->v_forward * 600.0f) + (G->v_up * 200.0f), float (wid == 9.0f));
}

// vr_armedgrunt.qc:2030
glm::vec3 VR_AG_ArcBurst (Ent self, glm::vec3 from, glm::vec3 vel, float mine)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ArcBurst);
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	float g_, dt, t;
	glm::vec3 pos, next;
	// vr_ag_arc_hit = world;
	G->vr_ag_arc_hit = G->world;
	// vector pos = from;
	pos = from;
	// float g = cvar_hget(cvarh_sv_gravity);
	g_ = qbi::cvar_hget (G->cvarh_sv_gravity);
	// float dt = 0.05;
	dt = 0.0500000007f;
	// for(t = 0; t < 2.5; t = t + dt)
	t = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t < 2.5f))
			break;
		// vector next = pos + vel * dt;
		next = pos + (vel * dt);
		// vel_z = vel_z - g * dt;
		vel.z = vel.z - (g_ * dt);
		// tracebox(pos, '-10 -10 -10', '10 10 10', next, FALSE, self);
		bi::tracebox (pos, glm::vec3 (-10.0f, -10.0f, -10.0f), glm::vec3 (10.0f, 10.0f, 10.0f), next, G->cVR_OffHand, self);
		// if(trace_startsolid)
		if (G->trace_startsolid != 0.0f)
		{
			// traceline(pos, next, FALSE, self);
			bi::traceline (pos, next, G->cVR_OffHand, self);
		}
		// if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// pos = next;
			pos = next;
			// continue;
			// pos = trace_endpos + trace_plane_normal * 0.5;
		}
		else
		{
			pos = G->trace_endpos + (G->trace_plane_normal * 0.5f);
			// if(trace_ent != world && trace_ent.takedamage == DAMAGE_AIM)
			if (G->trace_ent != G->world && E (G->trace_ent)->takedamage == qk::DAMAGE_AIM)
			{
				// vr_ag_arc_hit = trace_ent;
				G->vr_ag_arc_hit = G->trace_ent;
				// return trace_endpos; // (a grenade bursts on what it may hurt)
				return G->trace_endpos;
			}
			// if(mine)
			if (mine != 0.0f)
			{
				// return trace_endpos; // (a mine lands)
				return G->trace_endpos;
			}
			// vel = vel - trace_plane_normal * ((vel * trace_plane_normal) * 1.5);
			vel = vel - (G->trace_plane_normal * (qdot (vel, G->trace_plane_normal) * 1.5f));
			// if(trace_plane_normal_z > 0.7 && vel_z < 60)
			t1 = vel.z < 60.0f;
			if ((G->trace_plane_normal.z > 0.699999988f) && t1)
			{
				// return pos; // (at rest on the floor till its fuse)
				return pos;
			}
			// }
		}
		t = t + dt;
	}
	// return pos;
	return pos;
}

// vr_armedgrunt.qc:2076
float VR_AG_SafeDist (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SafeDist);
	// if(wid == WID_PROXIMITY_GUN) { return VR_AG_SAFE_DIST_MINE; }
	if (wid == 9.0f)
	{
		return G->ad_PARTICLE_STYLE_QUAD;
	}
	// return VR_AG_SAFE_DIST;
	return qk::VR_AG_SAFE_DIST;
}

// vr_armedgrunt.qc:2084
float VR_AG_BlastSafe (Ent self, Ent p, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_BlastSafe);
	float wid, t0;
	glm::vec3 from;
	// float wid = p.weapon;
	wid = E (p)->weapon;
	if (wid == 11.0f && (float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
	{
		wid = 10.0f; // (altammo: plasma bursts on what it hits: kept off it as a rocket's, a straight shot)
	}
	// if(VR_AG_Class(wid) != VR_AG_CLASS_EXPLOSIVE || !cvar_hget(cvarh_vr_agrunt_blast_safe))
	if (qc::VR_AG_Class (wid) != 3.0f || !qbi::cvar_hget (G->cvarh_vr_agrunt_blast_safe))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// vector from = weaponmuzzle(p);
	from = qc::weaponmuzzle (p);
	// vr_ag_blast_at = VR_AG_BlastPoint(wid, from, dir);
	G->vr_ag_blast_at = qc::VR_AG_BlastPoint (self, wid, from, dir);
	// return vlen(vr_ag_blast_at - self.origin) >= VR_AG_SafeDist(wid);
	t0 = qbi::vlen (G->vr_ag_blast_at - self->origin);
	// (as much nearer as it may fire from: VR_AG_FireMin)
	t0 = t0 >= qc::VR_AG_SafeDist (wid) - (qc::VR_AG_MinRange (wid) - qc::VR_AG_FireMin (self, wid));
	return t0;
}

// vr_armedgrunt.qc:2097
Ent VR_AG_NearMine (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_NearMine);
	int e;
	// entity e = findradius(self.origin, 200);
	RadiusList inRange (self->origin, 200.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.classname == "proximity_grenade")
		if (QCPP_SEQ (E (e)->classname, qstr::proximity_grenade))
		{
			// traceline(self.origin, e.origin, TRUE, self);
			bi::traceline (self->origin, E (e)->origin, G->TRUE_, self);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// return e;
				return Ent (e);
			}
			// e = e.chain;
		}
		e = inRange.next ();
	}
	// }
	// return world;
	return G->world;
}

// vr_armedgrunt.qc:2117
void VR_AG_ShootProp (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ShootProp);
	float wid, pen, kick, ternary, aid, single, pocket, h, rounds, ternary_77519, up, t0;
	int t6 = I (87042); // (read before written on a path: the VM's slot)
	int inst, ternary_77521;
	glm::vec3 dir, straight, side, v0, v1;
	// if(!p || !self.enemy)
	t0 = QCPP_ENOT (p);
	if (!QI (t0))
	{
		t6 = QI (QCPP_ENOT (E (G->self)->enemy));
	}
	if (t0 || QF (t6))
	{
		// return;
		return;
	}
	// entity inst = p.weaponinst;
	inst = E (p)->weaponinst.ofs ();
	// if(p.vr_ag_native)
	if (E (p)->vr_ag_native != 0.0f)
	{
		// VR_AGR_NativeShot(p); // (a replacement's own gun: its monster's own shot, never spent: vr_armedrepl.qc)
		qc::VR_AGR_NativeShot (p);
		// return;
		return;
	}
	// if(inst.wi_clip < 1)
	if (E (inst)->wi_clip < qc::VR_AG_ShotRounds (p))
	{
		// return;
		return;
	}
	// float wid = p.weapon;
	wid = E (p)->weapon;
	// float pen = VR_AG_DualPenalty(self);
	pen = qc::VR_AG_DualPenalty (G->self);
	// vr_ag_aim_mult = pen * (1 / max(0.05, cvar_hget(cvarh_vr_2h_spread_reduction)) - 1);
	t0 = 1.0f / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction));
	G->vr_ag_aim_mult = pen * (t0 - 1.0f);
	// vector dir = VR_AG_AimDir(p.origin);
	dir = qc::VR_AG_AimDir (game::self (), E (p)->origin);
	// vr_ag_aim_mult = -1; // (no error: the straight line, the tests' measure)
	G->vr_ag_aim_mult = -1.0f;
	// vector straight = VR_AG_AimDir(p.origin);
	straight = qc::VR_AG_AimDir (game::self (), E (p)->origin);
	// vr_ag_aim_mult = 0;
	G->vr_ag_aim_mult = 0.0f;
	// if(vr_ag_rf_dir != '0 0 0')
	if (qvne (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = vr_ag_rf_dir;
		dir = G->vr_ag_rf_dir;
		// straight = vr_ag_rf_dir;
		straight = G->vr_ag_rf_dir;
	}
	// float kick = pen > 0 ? VR_AG_KickLeft(p) : 0;
	if (pen > 0.0f)
	{
		t0 = qc::VR_AG_KickLeft (p);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	kick = ternary;
	// if(kick > 0)
	if (kick > 0.0f)
	{
		// side_x = dir_y;
		side.x = dir.y;
		// side_y = -dir_x;
		side.y = 0.0f - dir.x;
		// side_z = 0;
		side.z = 0.0f;
		// side = normalize(side);
		side = qbi::normalize (side);
		// if(side != '0 0 0')
		if (qvne (side, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// dir = VR_AG_Rotate(dir, side, kick);
			dir = qc::VR_AG_Rotate (dir, side, kick);
		}
		// vr_ag_last_kick = kick;
	}
	G->vr_ag_last_kick = kick;
	// vr_ag_last_aimdev = atan2(vlen(dir - straight * (dir * straight)), dir * straight) * 57.29578;
	F (OFS_RETURN) = qbi::vlen (dir - (straight * qdot (dir, straight)));
	G->vr_ag_last_aimdev = bi::atan2 (F (OFS_RETURN), qdot (dir, straight)) * 57.2957802f;
	// vr_ag_shot_on = vr_ag_rf_dir == '0 0 0'; // (a ragdoll's shot never converges on its target: VR_AG_SetHand)
	G->vr_ag_shot_on = qveq (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_ag_shot_straight = straight;
	G->vr_ag_shot_straight = straight;
	// VR_AG_SetHand(p, dir);
	qc::VR_AG_SetHand (p, dir);
	// vr_ag_shot_on = 0;
	G->vr_ag_shot_on = 0.0f;
	// if(!VR_AG_BlastSafe(p, dir))
	t0 = qc::VR_AG_BlastSafe (game::self (), p, dir);
	if (!QI (t0))
	{
		// self.vr_ag_held = self.vr_ag_held + 1;
		game::self ().set (&qfields::vr_ag_held, E (G->self)->vr_ag_held + 1.0f);
		// vr_ag_held_fire = vr_ag_held_fire + 1;
		G->vr_ag_held_fire = G->vr_ag_held_fire + 1.0f;
		game::self ().set (&qfields::attack_finished, 0.0f); // (no shot, so no pause after it: VR_AG_Patience counts on)
		// self.vr_ag_dodge_until = time + 0.6 + random() * 0.6;
		t0 = G->time + 0.600000024f;
		t6 = QI (qbi::random () * 0.600000024f);
		t0 = t0 + QF (t6);
		game::self ().set (&qfields::vr_ag_dodge_until, t0);
		// self.lefty = !self.lefty;
		game::self ().set (&qfields::lefty, !E (G->self)->lefty);
		// self.weaponinst = world;
		game::self ().set (&qfields::weaponinst, G->world);
		// VR_AG_Log(sprintf("%s held back: it would burst %.0f from it", p.netname, vlen(vr_ag_blast_at - self.origin)));
		F (OFS_RETURN) = qbi::vlen (G->vr_ag_blast_at - E (G->self)->origin);
		qc::VR_AG_Log (
		    Str (QI (bi::sprintf (qstr::s_held_back_it_would_burst, E (p)->netname.bits (), F (OFS_RETURN)).bits ())));
		// return;
		return;
	}
	// if(VR_AG_FriendHold(self.muzzlepos, VR_AG_FriendSpread(wid))) // (its muzzle: VR_AG_SetHand)
	F (OFS_RETURN) = qc::VR_AG_FriendSpread (wid);
	t0 = !qc::agDyingShot () && qc::VR_AG_FriendHold (game::self (), E (G->self)->muzzlepos, F (OFS_RETURN)) !=
	                                0.0f; // (deathgun: a last shot holds back for no one)
	if (QI (t0))
	{
		// self.weaponinst = world; // (a friend stepped into its line: this shot held, a step aside)
		game::self ().set (&qfields::weaponinst, G->world);
		// return;
		return;
	}
	game::self ().set (&qfields::vr_ag_idle_at, G->time); // (it fires: VR_AG_Patience from here on)
	game::self ().set (&qfields::vr_ag_rush_quit, 0.0f);
	game::self ().set (&qfields::vr_ag_away, 0.0f);
	// makevectors(self.handrot); // (VR_AG_BlastSafe's arc used the globals)
	bi::makevectors (E (G->self)->handrot);
	// float aid = WeaponIdToAmmoId(wid, p.weaponflags);
	aid = qc::WeaponIdToAmmoId (wid, E (p)->weaponflags);
	// float single = VR_AG_SingleUse(wid) || aid == AID_NONE;
	t0 = qc::VR_AG_SingleUse (wid);
	single = t0 || (aid == G->cVR_OffHand);
	// float pocket = 0; // (its .ammo_* fields hold the spare rounds of weapons no longer in its hands: VR_AG_Pocket)
	pocket = 0.0f;
	// if(!single)
	if (!QI (single))
	{
		// pocket = VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid);
		pocket = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(self, aid, inst.wi_clip); // (the fire code spends its clip as your ammo)
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->self, aid, E (inst)->wi_clip);
	}
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// float rounds = 1;
	rounds = 1.0f;
	// self.button0 = 1; // (its trigger held: the laser cannon fires only so)
	game::self ().set (&qfields::button0, 1.0f);
	// vr_fire_spread_extra = pen * (1 / max(0.05, cvar_hget(cvarh_vr_2h_spread_reduction)) - 1); // (FireBullets: x2 at 1)
	t0 = 1.0f / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction));
	G->vr_fire_spread_extra = pen * (t0 - 1.0f);
	// vr_fire_spread_extra = VR_AGAI_SpreadExtra(vr_fire_spread_extra); // (vr_agrunt_ai_accuracy)
	G->vr_fire_spread_extra = qc::VR_AGAI_SpreadExtra (game::self (), G->vr_fire_spread_extra);
	// if(inst.wi_dwvar && DW_VariantFor(wid) == inst.wi_dwvar) // (Dwell's weapons: their shot, as yours: dw_items.qc)
	t0 = E (inst)->wi_dwvar;
	t6 = QI (t0 != 0.0f);
	if (t6)
	{
		F (OFS_RETURN) = qc::DW_VariantFor (wid);
		t6 = QI (F (OFS_RETURN) == E (inst)->wi_dwvar);
	}
	if (t0 && QF (t6))
	{
		// vr_fire_prop = p;
		G->vr_fire_prop = p;
		// DW_FireVariant(h, &p.attack_finished); // (its refire on the prop, unused: the grunt keeps its own pace)
		t0 = QF (QCPP_ADDRESS (p, fld::attack_finished, 654179));
		qc::DW_FireVariant (h, QI (t0));
		// vr_fire_prop = world;
		G->vr_fire_prop = G->world;
		if (qc::VR_AG_DwellVariant (p) == 2.0f && qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) > 0.0f)
		{
			p.set (&qfields::vr_ag_lc_from, 0.0f);
			qc::DW_LanceChargeSend (p, 1.0f, 2.0f); // (its charge let go: fired)
		}
		// else if(wid == WID_SHOTGUN)         { W_FireShotgun(h); }
	}
	else if (wid == 4.0f)
	{
		qc::W_FireShotgun (h);
		// else if(wid == WID_SUPER_SHOTGUN && AD_Widowmaker(inst)) { AD_FireWidowmaker(h); } // (AD's upgrades: vr_ad_bridge.qc)
	}
	else
	{
		t0 = wid == 5.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::AD_Widowmaker (game::self (), Ent (inst));
		}
		if (t0 && F (OFS_RETURN))
		{
			qc::AD_FireWidowmaker (h);
			// else if(wid == WID_LIGHTNING && AD_PlasmaGun(h, p.weaponflags)) { AD_FirePlasma(h); }
		}
		else
		{
			t0 = wid == 11.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::AD_PlasmaGun (game::self (), h, E (p)->weaponflags);
			}
			if (t0 && F (OFS_RETURN))
			{
				qc::AD_FirePlasma (game::self (), h);
				// else if(wid == WID_ADROCKET)        { VR_ADGun_FireRocket(h); } // (AD's soldiers' guns: vr_ad_enemyguns.qc)
			}
			else if (wid == 20.0f)
			{
				qc::VR_ADGun_FireRocket (h);
				// else if(wid == WID_ADGRENADE)       { VR_ADGun_FireGrenade(h); }
			}
			else if (wid == 21.0f)
			{
				qc::VR_ADGun_FireGrenade (h);
				// else if(wid == WID_ADDEFENDER)      { VR_ADGun_FireDefender(h); }
			}
			else if (wid == 23.0f)
			{
				qc::VR_ADGun_FireDefender (h);
				// else if(wid == WID_ADCROSSBOW)      { VR_ADGun_FireCrossbow(h); }
			}
			else if (wid == 28.0f)
			{
				qc::VR_ADGun_FireCrossbow (game::self (), h);
				// else if(wid == WID_ADPLASMA || wid == WID_ADCENTURION) { VR_ADGun_FirePlasma(h, wid); }
			}
			else
			{
				t6 = QI (wid == 25.0f);
				if ((wid == 22.0f) || QF (t6))
				{
					qc::VR_ADGun_FirePlasma (game::self (), h, wid);
					// else if(VR_AG_Stream(wid))
				}
				else
				{
					t0 = qc::VR_AG_Stream (wid) != 0.0f;
					if (QI (t0))
					{
						// rounds = min(2, inst.wi_clip);
						rounds = qbi::min_ (2.0f, E (inst)->wi_clip);
						// VR_ADGun_FireFlame(h, wid);
						qc::VR_ADGun_FireFlame (game::self (), h, wid);
						// if(rounds > 1)
						if (rounds > 1.0f)
						{
							// VR_ADGun_FireFlame(h, wid);
							qc::VR_ADGun_FireFlame (game::self (), h, wid);
						}
						// else if(wid == WID_SUPER_SHOTGUN)   { W_FireSuperShotgun(h); }
					}
					else if (wid == 5.0f)
					{
						qc::W_FireSuperShotgun (h);
						// else if(wid == WID_NAILGUN || wid == WID_SUPER_NAILGUN)
					}
					else
					{
						t6 = QI (wid == 7.0f);
						if ((wid == 6.0f) || QF (t6))
						{
							// W_FireSpikes(h, (self.vr_ag_shots & 1) ? -2.35 : 2.35); // (a super nailgun's: as yours, its last odd round a lone nail)
							if ((float)((int)E (G->self)->vr_ag_shots & (int)1.0f) != 0.0f)
							{
								ternary_77519 = -2.3499999f;
							}
							else
							{
								ternary_77519 = 2.3499999f;
							}
							if ((float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
							{
								qc::W_FireLavaSpikes (game::self (), h, ternary_77519); // (altammo: lava nails, as yours)
							}
							else
							{
								qc::W_FireSpikes (h, ternary_77519);
							}
							// else if(wid == WID_NAILPISTOL)      { W_FireNailPistol(h); VR_NailPistol_PropShot(p); } // (vr_nailpistol.qc: its slide)
						}
						else
						{
							switch (qcpp_case (wid))
							{
								case 29:
									qc::W_FireNailPistol (h);
									qc::VR_NailPistol_PropShot (p);
									// else if(wid == WID_FLAREGUN)        { W_FireFlareGun(h); } // (vr_flaregun.qc: the clip below)
									break;
								case 30:
									qc::W_FireFlareGun (game::self (), h);
									// else if(wid == WID_REVOLVER)        { W_FireRevolver(h); } // (vr_revolver.qc: a slug a shot)
									break;
								case 31:
									qc::W_FireRevolver (h);
									// else if(wid == WID_GRENADE_LAUNCHER)
									break;
								case 8:
									// if(p.weaponflags & QVR_WPNFLAG_USE_SECONDARY_AMMO) { W_FireMultiGrenade(h); } else { W_FireGrenade(h); }
									if ((float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
									{
										qc::W_FireMultiGrenade (game::self (), h);
									}
									else
									{
										qc::W_FireGrenade (h);
										// else if(wid == WID_ROCKET_LAUNCHER)
									}
									break;
								case 10:
									// if(p.weaponflags & QVR_WPNFLAG_USE_SECONDARY_AMMO) { W_FireMultiRocket(h); } else { W_FireRocket(h); }
									if ((float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
									{
										qc::W_FireMultiRocket (game::self (), h);
									}
									else
									{
										qc::W_FireRocket (h);
										// else if(wid == WID_PROXIMITY_GUN)   { W_FireProximityGrenade(h); }
									}
									break;
								case 9:
									qc::W_FireProximityGrenade (h);
									// else if(wid == WID_LASER_CANNON)    { HIP_FireLaser(h, self.vr_ag_shots & 1); }
									break;
								case 12:
									qc::HIP_FireLaser (game::self (), h, (float)((int)E (G->self)->vr_ag_shots & (int)1.0f));
									// else if(wid == WID_LIGHTNING)
									break;
								case 11:
									// if(self.waterlevel > 1)
									if (E (G->self)->waterlevel > 1.0f)
									{
										// self.button0 = 0;
										game::self ().set (&qfields::button0, 0.0f);
										// self.weaponinst = world;
										game::self ().set (&qfields::weaponinst, G->world);
										// vr_fire_spread_extra = 0;
										G->vr_fire_spread_extra = 0.0f;
										// VR_AmmoUtil_SetAmmoCountByAmmoId(self, aid, pocket); // (its pocket's cells back)
										qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->self, aid, pocket);
										// return; // (it would discharge: never under water)
										return;
									}
									if ((float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
									{
										qc::W_FirePlasma (h); // (altammo: a plasma ball, as yours; no beam)
										break;
									}
									// W_FireLightning(h);
									qc::W_FireLightning (h);
									// traceline(self.muzzlepos, self.muzzlepos + dir * 600, TRUE, self);
									bi::traceline (E (G->self)->muzzlepos,
									               E (G->self)->muzzlepos + (dir * 600.0f),
									               G->TRUE_,
									               G->self);
									// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
									qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
									// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
									qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
									// WriteEntity(MSG_BROADCAST, p);
									qc::WriteEntity (to::everyoneLossy (), p);
									// WriteByte(MSG_BROADCAST, 0); // (the disambiguator: no hand's)
									qc::WriteByte (to::everyoneLossy (), 0.0f);
									// WriteVec3(MSG_BROADCAST, self.muzzlepos);
									qc::WriteVec3 (to::everyoneLossy (), E (G->self)->muzzlepos);
									// WriteVec3(MSG_BROADCAST, trace_endpos);
									qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
									// else if(wid == WID_GRUNTGUN)
									break;
								case 15:
									// if(cvar_hget(cvarh_vr_grunt_burst)) { VR_FireBurstRound(h); } else { VR_FireGruntGun(h); }
									t0 = qbi::cvar_hget (G->cvarh_vr_grunt_burst) != 0.0f;
									if (QI (t0))
									{
										qc::VR_FireBurstRound (h);
									}
									else
									{
										qc::VR_FireGruntGun (h);
										// else if(wid == WID_ENFRIFLE)        { VR_FireEnforcerRifle(h); }
									}
									break;
								case 16:
									qc::VR_FireEnforcerRifle (game::self (), h);
									break;
							}
						}
						// self.button0 = 0;
					}
				}
			}
		}
	}
	game::self ().set (&qfields::button0, 0.0f);
	// self.weaponinst = world; // (the record is its weapon's: nothing else may take the grunt for its holder)
	game::self ().set (&qfields::weaponinst, G->world);
	// vr_fire_spread_extra = 0;
	G->vr_fire_spread_extra = 0.0f;
	// if(pen > 0)
	if (pen > 0.0f)
	{
		// float up = weaponheft(WeaponIdToModel(wid, p.weaponflags), 1) * VR_AG_KICK_TIME * pen;
		bi::weaponheft (Str (QI (qc::WeaponIdToModel (wid, E (p)->weaponflags).bits ())), 1.0f);
		up = (F (OFS_RETURN) * G->VR_MELEE_RELOAD_FROM_) * pen;
		// p.vr_ag_hk = VR_AG_KickLeft(p) + up;
		t0 = qc::VR_AG_KickLeft (p) + up;
		t6 = QCPP_ADDRESS (p, fld::vr_ag_hk, 654406);
		QCPP_STOREP (t6, QI (t0));
		// p.vr_ag_hk_at = time;
		p.set (&qfields::vr_ag_hk_at, G->time);
	}
	// p.vr_ag_kick_at = time; // (its own kick drawn: two guns fire in turn)
	p.set (&qfields::vr_ag_kick_at, G->time);
	// if(VR_AG_Class(wid) != VR_AG_CLASS_MELEE && !VR_AG_Stream(wid))
	t0 = qc::VR_AG_Class (wid) != 1.0f;
	if (QI (t0))
	{
		t6 = QI (!qc::VR_AG_Stream (wid));
	}
	if (t0 && QF (t6))
	{
		// weaponfired(p, -1); // its muzzle flash on the held weapon, as yours (the engine's vr_weaponfx.cpp)
		bi::weaponfired (p, -1.0f);
	}
	// if(single)
	if (single != 0.0f)
	{
		// inst.wi_clip = max(0, inst.wi_clip - rounds);
		Ent (inst).set (&qfields::wi_clip, qbi::max_ (0.0f, E (inst)->wi_clip - rounds));
		// else
		// inst.wi_clip = max(0, VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid));
	}
	else
	{
		F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		Ent (inst).set (&qfields::wi_clip, F (OFS_RETURN));
		// VR_AmmoUtil_SetAmmoCountByAmmoId(self, aid, pocket);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->self, aid, pocket);
		// if(wid == WID_FLAREGUN)
	}
	if (wid == 30.0f)
	{
		// p.skin = VR_FlareGun_Skin(inst.wi_clip); // (the barrel just fired sooted)
		p.set (&qfields::skin, qc::VR_FlareGun_Skin (E (inst)->wi_clip));
	}
	// self.vr_ag_shots = self.vr_ag_shots + 1;
	game::self ().set (&qfields::vr_ag_shots, E (G->self)->vr_ag_shots + 1.0f);
	// self.vr_ag_total_shots = self.vr_ag_total_shots + 1;
	game::self ().set (&qfields::vr_ag_total_shots, E (G->self)->vr_ag_total_shots + 1.0f);
	// p.vr_ag_total_shots = p.vr_ag_total_shots + 1; // (each gun's: the tests)
	p.set (&qfields::vr_ag_total_shots, E (p)->vr_ag_total_shots + 1.0f);
	// vr_ag_shots_fired = vr_ag_shots_fired + 1;
	G->vr_ag_shots_fired = G->vr_ag_shots_fired + 1.0f;
	// self.vr_ag_kick_at = time;
	game::self ().set (&qfields::vr_ag_kick_at, G->time);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	// self.show_hostile = time + 1; // wakes monsters up, as your shots do
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// VR_AG_Log(sprintf("%s fired at %s (%g left in the clip), muzzle %v", p.netname, self.enemy.classname, inst.wi_clip,
	// self.muzzlepos));
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::s_fired_at_s_g_left,
	                                     E (p)->netname.bits (),
	                                     E (E (G->self)->enemy)->classname.bits (),
	                                     E (inst)->wi_clip,
	                                     E (G->self)->muzzlepos)
	                            .bits ())));
	// if(pen > 0)
	if (pen > 0.0f)
	{
		// "turn %v", p.vr_ag_left ? "left" : "right", vr_ag_last_aimdev, vr_ag_last_kick, p.vr_ag_hk, weaponmuzzle(p),
		if (E (p)->vr_ag_left != 0.0f)
		{
			ternary_77521 = qstr::left.id ();
		}
		else
		{
			ternary_77521 = qstr::right.id ();
		}
		// weapondrawnpose(p, 0, 22), weapondrawnpose(p, 0, 21)));
		v0 = qc::weaponmuzzle (p);
		v1 = bi::weapondrawnpose (p, 0.0f, 22.0f);
		bi::weapondrawnpose (p, 0.0f, 21.0f);
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::dual_s_hand_aim_2f_deg,
		                 ternary_77521,
		                 G->vr_ag_last_aimdev,
		                 G->vr_ag_last_kick,
		                 E (p)->vr_ag_hk,
		                 v0,
		                 v1,
		                 QV (OFS_RETURN))
		        .bits ())));
	}
	// };
}

// vr_armedgrunt.qc:2312
void VR_AG_Shoot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Shoot);
	// void() VR_AG_Shoot = { VR_AG_ShootProp(self.vr_ag_prop); };
	qc::VR_AG_ShootProp (Ent (QI (E (G->self)->vr_ag_prop.bits ())));
}

// vr_armedgrunt.qc:2316
void VR_AG_Strike ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Strike);
	float h, wid, ternary_77515, cells, t1;
	int p, ternary, ternary_77517;
	glm::vec3 from, ternary_77505, dir, a, v0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity p = self.vr_ag_prop;
	p = E (G->self)->vr_ag_prop.ofs ();
	// if(!VR_AG_BlowLands(self, p))
	t1 = qc::VR_AG_BlowLands (G->self, Ent (p));
	if (!QI (t1))
	{
		// self.vr_ag_strikes = self.vr_ag_strikes + 1;
		game::self ().set (&qfields::vr_ag_strikes, E (G->self)->vr_ag_strikes + 1.0f);
		// VR_AG_Log(sprintf("struck at %s with %s: outside its arc or reach, missed", self.enemy.classname,
		t1 = E (G->self)->enemy.bits ();
		// p ? p.netname : "its fists"));
		if (p)
		{
			ternary = E (p)->netname.id ();
		}
		else
		{
			ternary = qstr::its_fists.id ();
		}
		qc::VR_AG_Log (
		    Str (QI (bi::sprintf (qstr::struck_at_s_with_s_outside, E (QI (t1))->classname.bits (), ternary).bits ())));
		// return; // QVR: (the shared melee rules)
		return;
	}
	// vector from = p ? p.origin : self.origin + '0 0 16';
	if (p)
	{
		ternary_77505 = E (p)->origin;
	}
	else
	{
		ternary_77505 = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	}
	from = ternary_77505;
	// if(!p)
	if (!p)
	{
		// VR_AM_Row(self.vr_ag_kind);
		qc::VR_AM_Row (E (G->self)->vr_ag_kind);
		// from = (modelvertex(self, vr_am_hand_x) + modelvertex(self, vr_am_hand_y)) * 0.5;
		v0 = qc::modelvertex (G->self, G->vr_am_hand.x);
		v0 = v0 + qc::modelvertex (G->self, G->vr_am_hand.y);
		from = v0 * 0.5f;
		// if(trace_fraction == 0) { from = self.origin + '0 0 16'; }
		if (G->trace_fraction == 0.0f)
		{
			from = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
		}
		// vector dir = normalize(VR_AI_Origin(self.enemy) + '0 0 8' - from);
	}
	v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) + glm::vec3 (0.0f, 0.0f, 8.0f);
	dir = qbi::normalize (v0 - from);
	// if(p)
	if (p)
	{
		// VR_AG_SetHand(p, dir);
		qc::VR_AG_SetHand (Ent (p), dir);
		// else
		// self.handpos = from;
	}
	else
	{
		game::self ().set (&qfields::handpos, from);
		// vector a = VR_AG_Angles(dir);
		a = qc::VR_AG_Angles (dir);
		// a_x = -a_x;
		a.x = 0.0f - a.x;
		// self.handrot = a;
		game::self ().set (&qfields::handrot, a);
		// self.shotrot = '0 0 0';
		game::self ().set (&qfields::shotrot, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.handvel = '0 0 0';
		game::self ().set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.muzzlepos = from + dir * 4;
		game::self ().set (&qfields::muzzlepos, from + (dir * 4.0f));
		// self.weapon = WID_FIST;
		game::self ().set (&qfields::weapon, 0.0f);
		// self.weaponflags = 0;
		game::self ().set (&qfields::weaponflags, 0.0f);
		// self.weaponinst = world;
		game::self ().set (&qfields::weaponinst, G->world);
		// makevectors(a);
		bi::makevectors (a);
		// VRSetMeleeHitSoundPlayed(h, FALSE);
	}
	qc::VRSetMeleeHitSoundPlayed (game::self (), h, G->cVR_OffHand);
	// float wid = p ? p.weapon : WID_FIST;
	if (p)
	{
		ternary_77515 = E (p)->weapon;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	wid = ternary_77515;
	// float cells = self.ammo_cells;
	cells = E (G->self)->ammo_cells;
	// self.ammo_cells = 0; // (a gun's butt: no cells spent by the gun it strikes with)
	game::self ().set (&qfields::ammo_cells, 0.0f);
	// syshands (part A Armed 12, part B Embed 16, 2026-12-04): the only way here is vr_ag_swing1 from VR_AGP_Attack
	// (vr_armedgrunt_pose.qc), taken for a prop that is neither a thrusting bayonet, a running chainsaw nor a melee
	// weapon (VR_AGP_SWING, VR_AGP_PUNCH take those): a gun's butt, or an empty chainsaw's. No prop: knocked out of the
	// hand during the swing, a punch. The Mjolnir and melee-weapon branches (W_FireAxe) were never reached and drifted
	// from VR_AGP_Strike's: gone.
	// if(wid == WID_CHAINSAW) { W_ChainsawMelee(h); } else if(wid == WID_FIST) { W_FistMelee(h); } else { W_GunMelee(h); }
	if (wid == 14.0f)
	{
		qc::W_ChainsawMelee (h);
	}
	else if (wid == 0.0f)
	{
		qc::W_FistMelee (h);
	}
	else
	{
		qc::W_GunMelee (h); // (a gun's butt: an explosive one at arm's length)
	}
	// self.ammo_cells = cells;
	game::self ().set (&qfields::ammo_cells, cells);
	// self.weaponinst = world;
	game::self ().set (&qfields::weaponinst, G->world);
	// self.vr_ag_aim = '0 0 0';
	game::self ().set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.vr_ag_strikes = self.vr_ag_strikes + 1;
	game::self ().set (&qfields::vr_ag_strikes, E (G->self)->vr_ag_strikes + 1.0f);
	// VR_AG_Log(sprintf("struck at %s with %s", self.enemy.classname, p ? p.netname : "its fists"));
	t1 = E (G->self)->enemy.bits ();
	if (p)
	{
		ternary_77517 = E (p)->netname.id ();
	}
	else
	{
		ternary_77517 = qstr::its_fists.id ();
	}
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::struck_at_s_with_s, E (QI (t1))->classname.bits (), ternary_77517).bits ())));
	// };
}

// vr_armedgrunt.qc:2378
void vr_ag_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run1);
	// void() vr_ag_run1 = { VR_AM_Anim(VR_AM_A_RUN, 0, vr_ag_run2); VR_AG_Run(VR_AM_RunStep(0)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 0.0f, G->vr_ag_run2);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 0.0f));
}

// vr_armedgrunt.qc:2379
void vr_ag_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run2);
	// void() vr_ag_run2 = { VR_AM_Anim(VR_AM_A_RUN, 1, vr_ag_run3); VR_AG_Run(VR_AM_RunStep(1)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 1.0f, G->vr_ag_run3);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 1.0f));
}

// vr_armedgrunt.qc:2380
void vr_ag_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run3);
	// void() vr_ag_run3 = { VR_AM_Anim(VR_AM_A_RUN, 2, vr_ag_run4); VR_AG_Run(VR_AM_RunStep(2)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 2.0f, G->vr_ag_run4);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 2.0f));
}

// vr_armedgrunt.qc:2381
void vr_ag_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run4);
	// void() vr_ag_run4 = { VR_AM_Anim(VR_AM_A_RUN, 3, vr_ag_run5); VR_AG_Run(VR_AM_RunStep(3)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 3.0f, G->vr_ag_run5);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 3.0f));
}

// vr_armedgrunt.qc:2382
void vr_ag_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run5);
	// void() vr_ag_run5 = { VR_AM_Anim(VR_AM_A_RUN, 4, vr_ag_run6); VR_AG_Run(VR_AM_RunStep(4)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 4.0f, G->vr_ag_run6);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 4.0f));
}

// vr_armedgrunt.qc:2383
void vr_ag_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run6);
	// void() vr_ag_run6 = { VR_AM_Anim(VR_AM_A_RUN, 5, vr_ag_run7); VR_AG_Run(VR_AM_RunStep(5)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 5.0f, G->vr_ag_run7);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 5.0f));
}

// vr_armedgrunt.qc:2384
void vr_ag_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run7);
	// void() vr_ag_run7 = { VR_AM_Anim(VR_AM_A_RUN, 6, vr_ag_run8); VR_AG_Run(VR_AM_RunStep(6)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 6.0f, G->vr_ag_run8);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 6.0f));
}

// vr_armedgrunt.qc:2385
void vr_ag_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_run8);
	// void() vr_ag_run8 = { VR_AM_Anim(VR_AM_A_RUN, 7, vr_ag_run1); VR_AG_Run(VR_AM_RunStep(7)); };
	qc::VR_AM_Anim (game::self (), G->cVR_OffHand, 7.0f, G->vr_ag_run1);
	qc::VR_AG_Run (qc::VR_AM_RunStep (game::self (), 7.0f));
}

// vr_armedgrunt.qc:2395
void VR_AG_SeqEvent (Ent self, Str, Str ev, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SeqEvent);
	float t0, t1;
	int ternary;
	// if(ev == "shout")
	if (QCPP_SEQ (ev, qstr::shout))
	{
		// sound(self, CHAN_VOICE, self.vr_ag_kind == 1 ? "enforcer/sight1.wav" : "soldier/sight1.wav", 1, ATTN_NORM);
		if (self->vr_ag_kind == 1.0f)
		{
			ternary = qstr::enforcer_sight1_wav.id ();
		}
		else
		{
			ternary = qstr::soldier_sight1_wav.id ();
		}
		qc::sound (self, G->VR_ATT_DAGGER_, Str (ternary), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if((ev == "end" || ev == "stopped") && self.think == vr_ag_taunt_wait && self.health > 0)
	t1 = QCPP_SEQ (ev, qstr::stopped);
	t0 = QCPP_SEQ (ev, qstr::end) || t1;
	if (QI (t0))
	{
		t1 = self->think == G->vr_ag_taunt_wait;
	}
	if ((t0 && t1) && self->health > 0.0f)
	{
		// self.think = vr_ag_run1;
		self.set (&qfields::think, G->vr_ag_run1);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
	}
	// };
}

// vr_armedgrunt.qc:2407
void vr_ag_taunt_wait ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_taunt_wait);
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.vr_rigseq_len < 0 || time > self.vr_ag_taunt_until || !self.enemy || self.enemy.health <= 0)
	t0 = E (G->self)->vr_rigseq_len < 0.0f;
	if (!QI (t0))
	{
		t1 = G->time > E (G->self)->vr_ag_taunt_until;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_ENOT (E (G->self)->enemy);
	}
	if ((t0 || t1) || E (E (G->self)->enemy)->health <= 0.0f)
	{
		// if(self.vr_rigseq_len > 0)
		if (E (G->self)->vr_rigseq_len > 0.0f)
		{
			// VR_RigSeq_Stop(self);
			qc::VR_RigSeq_Stop (G->self);
		}
		// vr_ag_run1();
		qc::vr_ag_run1 ();
		// return;
		return;
	}
	// ai_face();
	qc::ai_face (game::self ());
	// self.think = vr_ag_taunt_wait;
	game::self ().set (&qfields::think, G->vr_ag_taunt_wait);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_armedgrunt.qc:2423
void vr_ag_hunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_hunt);
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	float t0;
	// if(!self.vr_ag_taunted && self.health > 0 && self.enemy && self.enemy.classname == "player" && !VR_AG_Still(self) &&
	t0 = !E (G->self)->vr_ag_taunted && E (G->self)->health > 0.0f;
	t1 = E (G->self)->enemy.bits ();
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player);
	}
	t0 = (t0 && t1) && !qc::VR_AG_Still (G->self);
	if (QI (t0))
	{
		// cvar_hget(cvarh_vr_agrunt_taunt))
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_taunt);
	}
	if (t0 && F (OFS_RETURN))
	{
		// self.vr_ag_taunted = 1;
		game::self ().set (&qfields::vr_ag_taunted, 1.0f);
		// self.vr_rigseq_on = VR_AG_SeqEvent;
		game::self ().set (&qfields::vr_rigseq_on, G->VR_AG_SeqEvent);
		// VR_RigSeq_Play(self, "taunt");
		qc::VR_RigSeq_Play (G->self, qstr::taunt);
		// self.vr_ag_taunt_until = time + 4;
		game::self ().set (&qfields::vr_ag_taunt_until, G->time + 4.0f);
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.think = vr_ag_taunt_wait;
		game::self ().set (&qfields::think, G->vr_ag_taunt_wait);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// VR_AG_Log("taunting");
		qc::VR_AG_Log (qstr::taunting);
		// return;
		return;
	}
	// vr_ag_run1();
	qc::vr_ag_run1 ();
	// };
}

// Held gun `p` is empty with nothing to load it with: its holder pulls the trigger once more, the player's empty click, from
// the gun, then lets go of it (launchershove, his words 2026-12-26: "it would be cool if the "dry fire" sound was played before
// dropping it, as a hint to the player"). True: it clicked a moment ago, it may go now.
bool VR_AG_DryFired (Ent p)
{
	QCPP_VM ();
	constexpr float before = 0.25f, stale = 1.0f; // s (thinks are 0.1 apart: 0.3)
	const float since = G->time - E (p)->vr_ag_dry_at;
	if (E (p)->vr_ag_dry_at > 0.0f && since >= before && since < stale)
	{
		return true;
	}
	if (E (p)->vr_ag_dry_at <= 0.0f || since >= stale || since < 0.0f)
	{
		p.set (&qfields::vr_ag_dry_at, G->time);
		qc::sound (p, G->cVR_OffHand, qstr::gunclick_wav, 1.0f, G->TRUE_); // (CHAN_AUTO, ATTN_NORM)
	}
	return false;
}

// vr_armedgrunt.qc:2442
void VR_AG_AfterAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_AfterAttack);
	{
		const Ent self = game::self ();
		const Ent a = self->vr_ag_prop, b = self->vr_ag_prop2;
		const bool dryB = !b || qc::VR_AG_Spent (b) == 0.0f || self->vr_ag_reserve2 > 0.0f || qc::VR_AG_DryFired (b);
		const bool dryA = !a || qc::VR_AG_Spent (a) == 0.0f || self->vr_ag_reserve > 0.0f || qc::VR_AG_DryFired (a);
		if (!dryA || !dryB)
		{
			qc::VR_ADGun_MonsterStreamEnd (self, self->vr_ag_wid, G->cVR_OffHand);
			self.set (&qfields::think, G->VR_AG_AfterAttack); // (its gun still on you)
			self.set (&qfields::nextthink, G->time + 0.1f);
			return;
		}
	}
	float reload, sideQ, ternary, sideP, ternary_77505;
	int p, q, t0;
	// self.vr_ag_aim = '0 0 0';
	game::self ().set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// entity p = self.vr_ag_prop;
	p = E (G->self)->vr_ag_prop.ofs ();
	// VR_ADGun_MonsterStreamEnd(self, self.vr_ag_wid, FALSE); // (a flamethrower's stream ends with its sound: the player's VR_ADGun_Frame)
	qc::VR_ADGun_MonsterStreamEnd (G->self, E (G->self)->vr_ag_wid, G->cVR_OffHand);
	// float reload = FALSE;
	reload = 0.0f;
	// entity q = self.vr_ag_prop2;
	q = E (G->self)->vr_ag_prop2.ofs ();
	// if(VR_AG_Spent(q))
	t0 = QI (qc::VR_AG_Spent (Ent (q)) != 0.0f);
	if (t0)
	{
		// if(self.vr_ag_reserve2 > 0)
		if (E (G->self)->vr_ag_reserve2 > 0.0f)
		{
			// reload = TRUE;
			reload = G->TRUE_;
			// else
			// float sideQ = q.vr_ag_left ? -1 : 1;
		}
		else
		{
			if (E (q)->vr_ag_left != 0.0f)
			{
				ternary = -1.0f;
			}
			else
			{
				ternary = 1.0f;
			}
			sideQ = ternary;
			qc::VR_AG_SpurnDrop (G->self, Ent (q)); // (agdrop: it knows it empty: never taken again while so)
			// VR_AG_Swap(self);
			qc::VR_AG_Swap (G->self);
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// VR_AG_DropHeld(self, v_right * (90 * sideQ) + v_forward * 40 + '0 0 120');
			qc::VR_AG_DropHeld (G->self,
			                    ((G->v_right * (90.0f * sideQ)) + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 120.0f));
			// VR_AG_Log("its second gun spent: thrown away");
			qc::VR_AG_Log (qstr::its_second_gun_spent_thrown_away);
			// p = self.vr_ag_prop;
			p = E (G->self)->vr_ag_prop.ofs ();
			// if(VR_AG_Spent(p))
		}
	}
	t0 = QI (qc::VR_AG_Spent (Ent (p)) != 0.0f);
	if (t0)
	{
		// if(self.vr_ag_reserve > 0)
		if (E (G->self)->vr_ag_reserve > 0.0f)
		{
			// reload = TRUE;
			reload = G->TRUE_;
			// else
			// float sideP = p.vr_ag_left ? -1 : 1;
		}
		else
		{
			if (E (p)->vr_ag_left != 0.0f)
			{
				ternary_77505 = -1.0f;
			}
			else
			{
				ternary_77505 = 1.0f;
			}
			sideP = ternary_77505;
			qc::VR_AG_SpurnDrop (G->self, Ent (p)); // (agdrop: it knows it empty: never taken again while so)
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// VR_AG_DropHeld(self, v_right * (90 * sideP) + v_forward * 40 + '0 0 120');
			qc::VR_AG_DropHeld (G->self,
			                    ((G->v_right * (90.0f * sideP)) + (G->v_forward * 40.0f)) + glm::vec3 (0.0f, 0.0f, 120.0f));
			// VR_AG_Log("its weapon spent: thrown away");
			qc::VR_AG_Log (qstr::its_weapon_spent_thrown_away);
			// VR_AG_DrawMain(self); // (its flare gun: its own weapon now)
			qc::VR_AG_DrawMain (G->self);
			// if(reload)
		}
	}
	if (reload != 0.0f)
	{
		// vr_ag_reload1();
		qc::vr_ag_reload1 (game::self ());
		// return;
		return;
	}
	// vr_ag_run1();
	qc::vr_ag_run1 ();
	// };
}

// Dwell's weapon the humanoid's gun `p` is (or a weapon lying): 1 the Rotary Shotgun, 2 the Crystal Lance, 0 neither.
float VR_AG_DwellVariant (Ent p)
{
	QCPP_VM ();
	const float v = E (E (p)->weaponinst)->wi_dwvar;
	return v != 0.0f && qc::DW_VariantFor (E (p)->weapon) == v ? v : 0.0f;
}

// How `p` fires (VR_AG_Class): the Rotary Shotgun automatic, not one shot an attack as the super shotgun it is made of.
float VR_AG_FireClass (Ent p)
{
	QCPP_VM ();
	return qc::VR_AG_DwellVariant (p) == 1.0f ? 4.0f : qc::VR_AG_Class (E (p)->weapon); // (VR_AG_CLASS_AUTO)
}

// The rounds its clip needs for a shot: the Crystal Lance's 6 cells (DW_FireVariant; with fewer it is spent).
float VR_AG_ShotRounds (Ent p)
{
	QCPP_VM ();
	return qc::VR_AG_DwellVariant (p) == 2.0f ? 6.0f : 1.0f;
}

// Dwell's Crystal Lance charged for a frame, as yours while its trigger is held (DW_LanceChargeFrame): TRUE, fully
// charged (or another gun, or vr_dw_lance_charge 0): it may fire. Called at least each 0.25 s while it means to fire;
// not (hurt, its target lost, dropped, dead), the charge is over. The clients draw and sound yours on it, told again as
// it goes on, and let it fade by themselves when no longer told (vr_lancecharge.cpp); VR_AG_ShootProp tells them it fired.
bool VR_AG_LanceCharge (Ent p)
{
	QCPP_VM ();
	const float need = qbi::cvar_hget (G->cvarh_vr_dw_lance_charge);
	if (need <= 0.0f || qc::VR_AG_DwellVariant (p) != 2.0f)
	{
		return true;
	}
	if (E (E (p)->weaponinst)->wi_clip < qc::VR_AG_ShotRounds (p))
	{
		return false; // (spent: nothing to charge)
	}
	const float last = E (p)->vr_ag_lc_at;
	const bool begin = !qc::VR_AG_LanceCharging (p);
	if (begin)
	{
		p.set (&qfields::vr_ag_lc_from, G->time);
	}
	if (begin || qbi::floor (G->time * 10.0f) != qbi::floor (last * 10.0f))
	{
		qc::DW_LanceChargeSend (p, 1.0f, 1.0f); // (its main hand's; charging)
	}
	p.set (&qfields::vr_ag_lc_at, G->time);
	return G->time >= E (p)->vr_ag_lc_from + need - 0.01f;
}

// Whether it is being charged.
bool VR_AG_LanceCharging (Ent p)
{
	QCPP_VM ();
	const float since = G->time - E (p)->vr_ag_lc_at;
	return E (p)->vr_ag_lc_from > 0.0f && since >= 0.0f && since <= 0.25f;
}

// vr_armedgrunt.qc:2492
float VR_AG_FireInterval (Ent self, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FireInterval);
	if (const float v = qc::VR_AG_DwellVariant (p); v != 0.0f)
	{
		return v == 1.0f ? 0.2f : 1.4f; // (Dwell's Rotary Shotgun, Crystal Lance: your refire, DW_FireVariant)
	}
	// if(p.weapon == WID_LIGHTNING && !(p.weaponflags & QVR_WPNFLAG_USE_SECONDARY_AMMO) && AD_PlasmaGunInst(p.weaponinst))
	if ((E (p)->weapon == 11.0f && !(float)((int)E (p)->weaponflags & (int)G->TRUE_)) &&
	    qc::AD_PlasmaGunInst (self, E (p)->weaponinst))
	{
		// return AD_PLASMAGUN_REFIRE;
		return qk::AD_PLASMAGUN_REFIRE;
	}
	if (E (p)->weapon == 11.0f && (float)((int)E (p)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
	{
		return 1.0f; // (altammo: plasma, a ball a second: your refire, weapons.cpp's W_Attack)
	}
	// return 0;
	return 0.0f;
}

// vr_armedgrunt.qc:2503
float VR_AG_RefireReady (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_RefireReady);
	float iv;
	// float iv = VR_AG_FireInterval(p);
	iv = qc::VR_AG_FireInterval (game::self (), p);
	// if(iv <= 0)
	if (iv <= 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(time < p.vr_ag_refire_at - 0.01)
	if (G->time < (E (p)->vr_ag_refire_at - 0.00999999978f))
	{
		// return FALSE;
		return 0.0f;
	}
	if (!qc::VR_AG_LanceCharge (p)) // (Dwell's Crystal Lance: charged first, once its refire is over, as yours)
	{
		return 0.0f;
	}
	// p.vr_ag_refire_at = time + iv;
	p.set (&qfields::vr_ag_refire_at, G->time + iv);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:2519
void VR_AG_AtkFrame (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_AtkFrame);
	float t2 = F (87043); // (read before written on a path: the VM's slot)
	float c, c2, t0;
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	int p, q;
	// ai_face();
	qc::ai_face (game::self ());
	// entity p = self.vr_ag_prop;
	p = E (G->self)->vr_ag_prop.ofs ();
	// if(!p || !self.enemy)
	t0 = QCPP_ENOT (p);
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (G->self)->enemy));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// A shotgun fires once per attack animation. Stretch that cycle in the same proportion
	// as the player's refire. Mixed pairs share a clock, so keep the other gun's cadence.
	const auto basicShotgun = [] (Ent gun) { return gun->weapon == 4.0f && !E (gun->weaponinst)->wi_dwvar; };
	const Ent second = E (G->self)->vr_ag_prop2;
	const bool pump = basicShotgun (Ent (p)) && (!second || basicShotgun (second));
	const float step = pump ? 0.125f : 0.1f;
	if (pump)
		game::self ().set (&qfields::nextthink, G->time + step);
	qc::VR_AG_WalkFire (game::self (), step, G->TRUE_);
	// float c = VR_AG_Class(p.weapon);
	c = qc::VR_AG_FireClass (Ent (p));
	// if(n >= 3)
	if (n >= 3.0f)
	{
		// self.vr_ag_aim = VR_AG_AimDir(p.origin); // (pointing at its target from the frame it raises the gun)
		QSETV (OFS_RETURN, qc::VR_AG_AimDir (game::self (), E (p)->origin));
		QSETV3 (G->self, fld::vr_ag_aim, 654958, QV (OFS_RETURN));
	}
	// if(c == VR_AG_CLASS_AUTO && n >= 4 && n <= 8)
	t0 = (c == 4.0f) && (n >= 4.0f);
	t1 = QI (n <= 8.0f);
	if (n == 8.0f && qc::VR_AG_DwellVariant (Ent (p)) == 2.0f && !qc::VR_AG_LanceCharging (Ent (p)))
	{
		t1 = QI (0.0f); // (the attack all but over: no charge of the Crystal Lance's begun, vr_ag_atk7 holds it for one)
	}
	if (t0 && QF (t1))
	{
		// if(VR_AG_RefireReady(p))
		t0 = qc::VR_AG_RefireReady (Ent (p)) != 0.0f;
		if (QI (t0))
		{
			// VR_AG_Shoot();
			qc::VR_AG_Shoot ();
		}
		// else if(c == VR_AG_CLASS_BURST && n >= 5 && n <= 7)
	}
	else
	{
		t0 = (c == 5.0f) && (n >= 5.0f);
		t1 = QI (n <= 7.0f);
		if (t0 && QF (t1))
		{
			// VR_AG_Shoot();
			qc::VR_AG_Shoot ();
			// else if(n == 5 && (c == VR_AG_CLASS_GUN || c == VR_AG_CLASS_EXPLOSIVE))
		}
		else
		{
			t0 = n == 5.0f;
			if (QI (t0))
			{
				t2 = c == 3.0f;
				t1 = QI ((c == 2.0f) || t2);
			}
			if (t0 && QF (t1))
			{
				// VR_AG_Shoot();
				qc::VR_AG_Shoot ();
			}
			// entity q = self.vr_ag_prop2;
		}
	}
	q = E (G->self)->vr_ag_prop2.ofs ();
	// if(q && VR_AG_DualGuns(self) && !VR_AG_ShieldingLeft(self)) // (raised to shield its eyes: vr_agrunt_dazzle_dual)
	if (q)
	{
		F (OFS_RETURN) = qc::VR_AG_DualGuns (G->self);
	}
	t0 = QF (q) && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = QI (!qc::VR_AG_ShieldingLeft (G->self));
	}
	if (t0 && QF (t1))
	{
		// float c2 = VR_AG_Class(q.weapon);
		c2 = qc::VR_AG_FireClass (Ent (q));
		// if(c2 == VR_AG_CLASS_AUTO && n >= 4 && n <= 8)
		t0 = (c2 == 4.0f) && (n >= 4.0f);
		if (t0 && (n <= 8.0f))
		{
			// if(VR_AG_RefireReady(q))
			t0 = qc::VR_AG_RefireReady (Ent (q)) != 0.0f;
			if (!QI (t0))
			{
				return;
			}
			// VR_AG_ShootProp(q);
			qc::VR_AG_ShootProp (Ent (q));
			// };
			return;
		}
		// else if((c2 == VR_AG_CLASS_BURST && n >= 6 && n <= 8) ||
		t0 = (c2 == 5.0f) && (n >= 6.0f);
		t1 = QI (n <= 8.0f);
		t0 = t0 && QF (t1);
		if (!QI (t0))
		{
			// (n == 7 && (c2 == VR_AG_CLASS_GUN || c2 == VR_AG_CLASS_EXPLOSIVE)))
			t1 = QI (n == 7.0f);
			if (t1)
			{
				t2 = (c2 == 2.0f) || (c2 == 3.0f);
			}
			t1 = QI (QF (t1) && t2);
		}
		if (t0 || QF (t1))
		{
			// VR_AG_ShootProp(q);
			qc::VR_AG_ShootProp (Ent (q));
		}
		// };
	}
}

// vr_armedgrunt.qc:2569
float VR_AG_Spent (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Spent);
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	int t0 = I (77500); // (read before written on a path: the VM's slot)
	// float(entity p) VR_AG_Spent = { return p && p.weaponinst.wi_clip < 1 && VR_AG_ClipOf(p.weapon, p.weaponinst) > 0; };
	if (p)
	{
		t0 = QI (E (E (p)->weaponinst)->wi_clip < qc::VR_AG_ShotRounds (p));
	}
	t0 = QI (p.bits () && QF (t0));
	if (t0)
	{
		t1 = qc::VR_AG_ClipOf (game::self (), E (p)->weapon, E (p)->weaponinst) > 0.0f;
	}
	return QF (t0) && t1;
}

// vr_armedgrunt.qc:2573
float VR_AG_StreamOn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StreamOn);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	int t0 = I (77501); // (read before written on a path: the VM's slot)
	int t2 = I (87043); // (read before written on a path: the VM's slot)
	int p, q;
	// entity p = self.vr_ag_prop;
	p = self->vr_ag_prop.ofs ();
	// entity q = self.vr_ag_prop2;
	q = self->vr_ag_prop2.ofs ();
	// return (p && p.weaponinst.wi_clip > 0 && VR_AG_Class(p.weapon) == VR_AG_CLASS_AUTO) ||
	if (p)
	{
		t0 = QI (E (E (p)->weaponinst)->wi_clip > 0.0f);
	}
	t0 = QI (QF (p) && QF (t0));
	if (t0)
	{
		t1 = qc::VR_AG_FireClass (Ent (p)) == 4.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (!t0)
	{
		// (q && VR_AG_DualGuns(self) && q.weaponinst.wi_clip > 0 && VR_AG_Class(q.weapon) == VR_AG_CLASS_AUTO);
		if (q)
		{
			F (OFS_RETURN) = qc::VR_AG_DualGuns (self);
		}
		t1 = QF (q) && F (OFS_RETURN);
		if (QI (t1))
		{
			t2 = QI (E (E (q)->weaponinst)->wi_clip > 0.0f);
		}
		t1 = t1 && QF (t2);
		if (QI (t1))
		{
			t2 = QI (qc::VR_AG_FireClass (Ent (q)) == 4.0f);
		}
		t1 = t1 && QF (t2);
	}
	return QF (t0) || t1;
}

// vr_armedgrunt.qc:2580
void vr_ag_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk1);
	// void() vr_ag_atk1 = { VR_AM_Anim(VR_AM_A_ATK, 0, vr_ag_atk2); self.vr_ag_shots = 0; VR_AG_AtkFrame(1); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 0.0f, G->vr_ag_atk2);
	game::self ().set (&qfields::vr_ag_shots, 0.0f);
	qc::VR_AG_AtkFrame (1.0f);
}

// vr_armedgrunt.qc:2581
void vr_ag_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk2);
	// void() vr_ag_atk2 = { VR_AM_Anim(VR_AM_A_ATK, 1, vr_ag_atk3); VR_AG_AtkFrame(2); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 1.0f, G->vr_ag_atk3);
	qc::VR_AG_AtkFrame (2.0f);
}

// vr_armedgrunt.qc:2582
void vr_ag_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk3);
	// void() vr_ag_atk3 = { VR_AM_Anim(VR_AM_A_ATK, 2, vr_ag_atk4); VR_AG_AtkFrame(3); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 2.0f, G->vr_ag_atk4);
	qc::VR_AG_AtkFrame (3.0f);
}

// vr_armedgrunt.qc:2583
void vr_ag_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk4);
	// void() vr_ag_atk4 = { VR_AM_Anim(VR_AM_A_ATK, 3, vr_ag_atk5); VR_AG_AtkFrame(4); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 3.0f, G->vr_ag_atk5);
	qc::VR_AG_AtkFrame (4.0f);
}

// vr_armedgrunt.qc:2584
void vr_ag_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk5);
	// void() vr_ag_atk5 = { VR_AM_Anim(VR_AM_A_ATK, 4, vr_ag_atk6); VR_AG_AtkFrame(5); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 4.0f, G->vr_ag_atk6);
	qc::VR_AG_AtkFrame (5.0f);
}

// vr_armedgrunt.qc:2585
void vr_ag_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk6);
	// void() vr_ag_atk6 = { VR_AM_Anim(VR_AM_A_ATK, 5, vr_ag_atk7); VR_AG_AtkFrame(6); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 5.0f, G->vr_ag_atk7);
	qc::VR_AG_AtkFrame (6.0f);
}

// vr_armedgrunt.qc:2587
void vr_ag_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk7);
	bool t0;
	// VR_AM_Anim(VR_AM_A_ATK, 6, vr_ag_atk8);
	qc::VR_AM_Anim (game::self (), G->TRUE_, 6.0f, G->vr_ag_atk8);
	// VR_AG_AtkFrame(7);
	qc::VR_AG_AtkFrame (7.0f);
	// if(VR_AG_StreamOn())
	t0 = qc::VR_AG_StreamOn (game::self ()) != 0.0f;
	if (t0)
	{
		// SUB_CheckRefire(vr_ag_atk4); // (a nail gun's or the thunderbolt's stream goes on while it sees its target)
		qc::SUB_CheckRefire (game::self (), G->vr_ag_atk4);
	}
	// (Dwell's Crystal Lance: it stands aiming until its charge is full, while it sees its target; vr_dw_lance_charge and
	// a little more, for a shot held back)
	const Ent held = E (G->self)->vr_ag_prop;
	const Ent foe = E (G->self)->enemy;
	if (held && foe && E (foe)->health > 0.0f && qc::VR_AG_DwellVariant (held) == 2.0f && qc::VR_AG_LanceCharging (held) &&
	    G->time < E (held)->vr_ag_lc_from + qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) + 0.4f &&
	    qc::visible (game::self (), foe))
	{
		game::self ().set (&qfields::think, G->vr_ag_atk4);
	}
	// };
}

// vr_armedgrunt.qc:2595
void vr_ag_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk8);
	// void() vr_ag_atk8 = { VR_AM_Anim(VR_AM_A_ATK, 7, vr_ag_atk9); VR_AG_AtkFrame(8); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 7.0f, G->vr_ag_atk9);
	qc::VR_AG_AtkFrame (8.0f);
}

// vr_armedgrunt.qc:2596
void vr_ag_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_atk9);
	// void() vr_ag_atk9 = { VR_AM_Anim(VR_AM_A_ATK, 8, vr_ag_atk9); VR_AG_AtkFrame(9); VR_AG_AfterAttack(); };
	qc::VR_AM_Anim (game::self (), G->TRUE_, 8.0f, G->vr_ag_atk9);
	qc::VR_AG_AtkFrame (9.0f);
	qc::VR_AG_AfterAttack ();
}

// vr_armedgrunt.qc:2600
void vr_ag_swing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_swing1);
	// void() vr_ag_swing1 = { VR_AM_Anim(VR_AM_A_SHOVE, 0, vr_ag_swing2); VR_MeleeArc_Face(); ai_charge(4); };
	qc::VR_AM_Anim (self, G->VR_ATT_DAGGER_, 0.0f, G->vr_ag_swing2);
	qc::VR_MeleeArc_Face (self);
	qc::ai_charge (self, 4.0f);
}

// vr_armedgrunt.qc:2601
void vr_ag_swing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_swing2);
	int ternary;
	// void() vr_ag_swing2 = { VR_AM_Anim(VR_AM_A_SHOVE, 1, vr_ag_swing3); VR_MeleeArc_Face(); ai_charge(4); self.vr_ag_swing_at = time;
	qc::VR_AM_Anim (self, G->VR_ATT_DAGGER_, 1.0f, G->vr_ag_swing3);
	qc::VR_MeleeArc_Face (self);
	qc::ai_charge (self, 4.0f);
	self.set (&qfields::vr_ag_swing_at, G->time);
	// VR_SoundVaried(self, CHAN_WEAPON, self.vr_ag_prop ? "weapons/ax1.wav" : "knight/sword1.wav", 1, ATTN_NORM); };
	if (self->vr_ag_prop)
	{
		ternary = qstr::weapons_ax1_wav.id ();
	}
	else
	{
		ternary = qstr::knight_sword1_wav.id ();
	}
	qc::VR_SoundVaried (self, G->TRUE_, Str (ternary), 1.0f, G->TRUE_);
}

// vr_armedgrunt.qc:2603
void vr_ag_swing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_swing3);
	// void() vr_ag_swing3 = { VR_AM_Anim(VR_AM_A_SHOVE, 2, vr_ag_swing4); VR_MeleeArc_Face(); ai_charge(2); };
	qc::VR_AM_Anim (self, G->VR_ATT_DAGGER_, 2.0f, G->vr_ag_swing4);
	qc::VR_MeleeArc_Face (self);
	qc::ai_charge (self, 2.0f);
}

// vr_armedgrunt.qc:2604
void vr_ag_swing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_swing4);
	// void() vr_ag_swing4 = { VR_AM_Anim(VR_AM_A_SHOVE, 3, vr_ag_swing5); VR_MeleeArc_Face(); VR_AG_Strike(); };
	qc::VR_AM_Anim (game::self (), G->VR_ATT_DAGGER_, 3.0f, G->vr_ag_swing5);
	qc::VR_MeleeArc_Face (game::self ());
	qc::VR_AG_Strike ();
}

// vr_armedgrunt.qc:2605
void vr_ag_swing5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_swing5);
	// void() vr_ag_swing5 = { VR_AM_Anim(VR_AM_A_SHOVE, 4, vr_ag_swing6); };
	qc::VR_AM_Anim (self, G->VR_ATT_DAGGER_, 4.0f, G->vr_ag_swing6);
}

// vr_armedgrunt.qc:2606
void vr_ag_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_swing6);
	// void() vr_ag_swing6 = { VR_AM_Anim(VR_AM_A_SHOVE, 5, vr_ag_swing6); VR_AG_AfterAttack(); };
	qc::VR_AM_Anim (game::self (), G->VR_ATT_DAGGER_, 5.0f, G->vr_ag_swing6);
	qc::VR_AG_AfterAttack ();
}

// vr_armedgrunt.qc:2610
void VR_AG_ReloadFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_ReloadFrame);
	float t0;
	// self.nextthink = time + VR_AG_ReloadTime(self) / 11;
	t0 = qc::VR_AG_ReloadTime (self) / 11.0f;
	self.set (&qfields::nextthink, G->time + t0);
	// if(self.enemy)
	if (self->enemy)
	{
		// VR_AG_WalkFire(self.nextthink - time, FALSE); // (stepping back as it reloads, nearer than its best)
		qc::VR_AG_WalkFire (self, self->nextthink - G->time, G->cVR_OffHand);
	}
	// };
}

// vr_armedgrunt.qc:2617
void vr_ag_reload1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload1);
	// void() vr_ag_reload1 = { VR_AM_Anim(VR_AM_A_RELOAD, 0, vr_ag_reload2); VR_AG_ReloadFrame(); self.vr_agp_rl_at = time; VR_AG_Log("reloading"); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f, G->vr_ag_reload2);
	qc::VR_AG_ReloadFrame (self);
	self.set (&qfields::vr_agp_rl_at, G->time);
	qc::VR_AG_Log (qstr::reloading);
}

// vr_armedgrunt.qc:2618
void vr_ag_reload2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload2);
	// void() vr_ag_reload2 = { VR_AM_Anim(VR_AM_A_RELOAD, 1, vr_ag_reload3); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 1.0f, G->vr_ag_reload3);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2619
void vr_ag_reload3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload3);
	// void() vr_ag_reload3 = { VR_AM_Anim(VR_AM_A_RELOAD, 2, vr_ag_reload4); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 2.0f, G->vr_ag_reload4);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2620
void vr_ag_reload4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload4);
	// void() vr_ag_reload4 = { VR_AM_Anim(VR_AM_A_RELOAD, 3, vr_ag_reload5); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 3.0f, G->vr_ag_reload5);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2621
void vr_ag_reload5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload5);
	// void() vr_ag_reload5 = { VR_AM_Anim(VR_AM_A_RELOAD, 4, vr_ag_reload6); VR_AG_ReloadFrame(); sound(self, CHAN_WEAPON, "weapons/lock4.wav", 1, ATTN_NORM); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 4.0f, G->vr_ag_reload6);
	qc::VR_AG_ReloadFrame (self);
	qc::sound (self, G->TRUE_, qstr::weapons_lock4_wav, 1.0f, G->TRUE_);
}

// vr_armedgrunt.qc:2622
void vr_ag_reload6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload6);
	// void() vr_ag_reload6 = { VR_AM_Anim(VR_AM_A_RELOAD, 5, vr_ag_reload7); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 5.0f, G->vr_ag_reload7);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2623
void vr_ag_reload7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload7);
	// void() vr_ag_reload7 = { VR_AM_Anim(VR_AM_A_RELOAD, 6, vr_ag_reload8); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 6.0f, G->vr_ag_reload8);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2624
void vr_ag_reload8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload8);
	// void() vr_ag_reload8 = { VR_AM_Anim(VR_AM_A_RELOAD, 7, vr_ag_reload9); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 7.0f, G->vr_ag_reload9);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2625
void vr_ag_reload9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload9);
	// void() vr_ag_reload9 = { VR_AM_Anim(VR_AM_A_RELOAD, 8, vr_ag_reload10); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 8.0f, G->vr_ag_reload10);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2626
void vr_ag_reload10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload10);
	// void() vr_ag_reload10 = { VR_AM_Anim(VR_AM_A_RELOAD, 9, vr_ag_reload11); VR_AG_ReloadFrame(); };
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 9.0f, G->vr_ag_reload11);
	qc::VR_AG_ReloadFrame (self);
}

// vr_armedgrunt.qc:2628
void vr_ag_reload11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_reload11);
	float n, n2;
	int t0 = I (87041); // (read before written on a path: the VM's slot)
	int p, q;
	// VR_AM_Anim(VR_AM_A_RELOAD, 10, vr_ag_run1);
	qc::VR_AM_Anim (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 10.0f, G->vr_ag_run1);
	// VR_AG_ReloadFrame();
	qc::VR_AG_ReloadFrame (self);
	// entity p = self.vr_ag_prop;
	p = self->vr_ag_prop.ofs ();
	// if(p)
	if (p)
	{
		// float n = min(VR_AG_ClipOf(p.weapon, p.weaponinst) - p.weaponinst.wi_clip, self.vr_ag_reserve);
		F (OFS_RETURN) = qc::VR_AG_ClipOf (self, E (p)->weapon, E (p)->weaponinst);
		n = qbi::min_ (F (OFS_RETURN) - E (E (p)->weaponinst)->wi_clip, self->vr_ag_reserve);
		// p.weaponinst.wi_clip = p.weaponinst.wi_clip + n;
		E (p)->weaponinst.set (&qfields::wi_clip, E (E (p)->weaponinst)->wi_clip + n);
		// self.vr_ag_reserve = self.vr_ag_reserve - n;
		self.set (&qfields::vr_ag_reserve, self->vr_ag_reserve - n);
		// self.vr_ag_reloads = self.vr_ag_reloads + 1;
		self.set (&qfields::vr_ag_reloads, self->vr_ag_reloads + 1.0f);
		// VR_AG_Log(sprintf("reloaded: %g in the clip, %g in reserve", p.weaponinst.wi_clip, self.vr_ag_reserve));
		t0 = E (p)->weaponinst.ofs ();
		qc::VR_AG_Log (
		    Str (QI (bi::sprintf (qstr::reloaded_g_in_the_clip_g, E (t0)->wi_clip, self->vr_ag_reserve).bits ())));
	}
	// entity q = self.vr_ag_prop2;
	q = self->vr_ag_prop2.ofs ();
	// if(q && VR_AG_ClipOf(q.weapon, q.weaponinst) > 0) // (two guns; a gun and an axe, the axe in hand: the gun too)
	if (q)
	{
		t0 = QI (qc::VR_AG_ClipOf (self, E (q)->weapon, E (q)->weaponinst) > 0.0f);
	}
	if (QF (q) && QF (t0))
	{
		// float n2 = min(VR_AG_ClipOf(q.weapon, q.weaponinst) - q.weaponinst.wi_clip, self.vr_ag_reserve2);
		F (OFS_RETURN) = qc::VR_AG_ClipOf (self, E (q)->weapon, E (q)->weaponinst);
		n2 = qbi::min_ (F (OFS_RETURN) - E (E (q)->weaponinst)->wi_clip, self->vr_ag_reserve2);
		// q.weaponinst.wi_clip = q.weaponinst.wi_clip + n2;
		E (q)->weaponinst.set (&qfields::wi_clip, E (E (q)->weaponinst)->wi_clip + n2);
		// self.vr_ag_reserve2 = self.vr_ag_reserve2 - n2;
		self.set (&qfields::vr_ag_reserve2, self->vr_ag_reserve2 - n2);
		// VR_AG_Log(sprintf("reloaded its second: %g in the clip, %g in reserve", q.weaponinst.wi_clip, self.vr_ag_reserve2));
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::reloaded_its_second_g_in_the, E (E (q)->weaponinst)->wi_clip, self->vr_ag_reserve2).bits ())));
	}
	// };
}

// vr_armedgrunt.qc:2661
void VR_AG_TakeBegin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TakeBegin);
	float t4 = F (87044); // (read before written on a path: the VM's slot)
	float wid, flags;
	int t1 = I (77508); // (read before written on a path: the VM's slot)
	int t2 = I (77509); // (read before written on a path: the VM's slot)
	int w, inst, ternary, t0;
	glm::vec3 a;
	// entity w = self.vr_ag_seek;
	w = E (G->self)->vr_ag_seek.ofs ();
	// self.vr_ag_seek = world;
	game::self ().set (&qfields::vr_ag_seek, G->world);
	// if(!w || w.classname != "thrown_weapon" || vlen(w.origin - self.origin) > VR_AG_PICKUP_REACH * 1.5 ||
	t0 = QI (QCPP_ENOT (w));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (w)->classname, qstr::thrown_weapon));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (qbi::vlen (E (w)->origin - E (G->self)->origin) > 60.0f);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// !VR_AM_Takes(self, w.weapon) || (self.vr_ag_prop && (self.vr_ag_prop2 || !VR_AG_PairsFor(self, self.vr_ag_wid, self.vr_ag_wflags, w.weapon, w.weaponflags))))
		t1 = QI (!qc::VR_AM_Takes (G->self, E (w)->weapon));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = E (G->self)->vr_ag_prop.ofs ();
		if (t1)
		{
			t2 = E (G->self)->vr_ag_prop2.ofs ();
			if (!t2)
			{
				t4 = !qc::VR_AG_PairsFor (G->self,
				                          E (G->self)->vr_ag_wid,
				                          E (G->self)->vr_ag_wflags,
				                          E (w)->weapon,
				                          E (w)->weaponflags);
			}
			t2 = QI (QF (t2) || t4);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	if (QF (t0) || QF (t1))
	{
		// VR_AG_Log(sprintf("take of %s called off (%s, %.0f away)", w.netname, w.classname, vlen(w.origin - self.origin)));
		F (OFS_RETURN) = qbi::vlen (E (w)->origin - E (G->self)->origin);
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::take_of_s_called_off_s, E (w)->netname.bits (), E (w)->classname.bits (), F (OFS_RETURN))
		        .bits ())));
		// return;
		return;
	}
	// entity inst = w.weaponinst;
	inst = E (w)->weaponinst.ofs ();
	// float wid = w.weapon;
	wid = E (w)->weapon;
	// float flags = w.weaponflags;
	flags = E (w)->weaponflags;
	// vector a = w.angles;
	a = E (w)->angles;
	// a_x = -a_x; // (a model's pitch: back to its forward and up)
	a.x = 0.0f - a.x;
	// makevectors(a);
	bi::makevectors (a);
	// self.vr_ag_took_org = w.origin;
	game::self ().set (&qfields::vr_ag_took_org, E (w)->origin);
	// self.vr_ag_took_fw = v_forward;
	game::self ().set (&qfields::vr_ag_took_fw, G->v_forward);
	// self.vr_ag_took_up = v_up;
	game::self ().set (&qfields::vr_ag_took_up, G->v_up);
	// w.weaponinst = world;
	Ent (w).set (&qfields::weaponinst, G->world);
	// remove(w);
	bi::remove (Ent (w));
	// self.vr_ag_took_at = time;
	game::self ().set (&qfields::vr_ag_took_at, G->time);
	// VR_AM_Row(self.vr_ag_kind);
	qc::VR_AM_Row (E (G->self)->vr_ag_kind);
	// self.vr_ag_took_grab = time + max(1, vr_am_n_take) * VR_AG_TAKE_FRAME; // (its lowest frame drawn in full)
	game::self ().set (&qfields::vr_ag_took_grab, G->time + (qbi::max_ (1.0f, G->vr_am_n_take) * G->VR_MELEE_RELOAD_FROM_));
	// self.vr_ag_took_done = 0;
	game::self ().set (&qfields::vr_ag_took_done, 0.0f);
	// if(self.vr_ag_prop)
	if (E (G->self)->vr_ag_prop)
	{
		// if(VR_AG_ArmLeft(self, wid, flags, inst)) // (its second hand's again: VR_AG_WantsSecond)
		t0 = QI (qc::VR_AG_ArmLeft (G->self, wid, flags, Ent (inst)) != 0.0f);
		if (t0)
		{
			// self.vr_ag_reserve2 = VR_AG_Unpocket(self, wid, flags); // (its spare rounds for it, if it has any)
			F (OFS_RETURN) = qc::VR_AG_Unpocket (G->self, wid, flags);
			game::self ().set (&qfields::vr_ag_reserve2, F (OFS_RETURN));
		}
		// else
		// VR_AG_Arm(self, wid, flags, inst);
	}
	else
	{
		qc::VR_AG_Arm (G->self, wid, flags, Ent (inst));
		// self.vr_ag_reserve = VR_AG_Unpocket(self, wid, flags);
		F (OFS_RETURN) = qc::VR_AG_Unpocket (G->self, wid, flags);
		game::self ().set (&qfields::vr_ag_reserve, F (OFS_RETURN));
		// self.vr_ag_took_at = time; // (VR_AG_Arm's prop placed: still where it lay)
	}
	game::self ().set (&qfields::vr_ag_took_at, G->time);
	// (The weapon marked as the one it took last: VR_AG_TookSecond.)
	Ent taken = E (G->self)->vr_ag_prop2 ? E (G->self)->vr_ag_prop2 : E (G->self)->vr_ag_prop;
	taken.set (&qfields::vr_ag_took_at, G->time);
	// VR_AG_Log(sprintf("reaching down for %s", wid == self.vr_ag_wid ? self.vr_ag_prop.netname : self.vr_ag_prop2.netname));
	if (wid == E (G->self)->vr_ag_wid)
	{
		ternary = E (E (G->self)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary = E (E (G->self)->vr_ag_prop2)->netname.id ();
	}
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::reaching_down_for_s, ternary).bits ())));
	// };
}

// vr_armedgrunt.qc:2703
void VR_AG_TakeGrab (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_TakeGrab);
	float t0;
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	int p, ternary, ternary_77501;
	// if(self.vr_ag_took_at <= 0 || !self.vr_ag_prop)
	t0 = self->vr_ag_took_at <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (self->vr_ag_prop));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// self.vr_ag_pickups = self.vr_ag_pickups + 1;
	self.set (&qfields::vr_ag_pickups, self->vr_ag_pickups + 1.0f);
	// sound(self, CHAN_ITEM, "weapons/pkup.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::weapons_pkup_wav, 1.0f, G->TRUE_);
	// entity p = self.vr_ag_prop2 ? self.vr_ag_prop2 : self.vr_ag_prop;
	if (self->vr_ag_prop2)
	{
		ternary = self->vr_ag_prop2.ofs ();
	}
	else
	{
		ternary = self->vr_ag_prop.ofs ();
	}
	p = ternary;
	// VR_AG_Log(sprintf("picked up %s (%g in its clip)%s", p.netname, p.weaponinst.wi_clip,
	t0 = E (p)->weaponinst.bits ();
	// self.vr_ag_prop2 ? " in its left hand" : ""));
	if (self->vr_ag_prop2)
	{
		ternary_77501 = qstr::in_its_left_hand.id ();
	}
	else
	{
		ternary_77501 = qstr::empty.id ();
	}
	qc::VR_AG_Log (Str (QI (
	    bi::sprintf (qstr::picked_up_s_g_in_its, E (p)->netname.bits (), E (QI (t0))->wi_clip, ternary_77501).bits ())));
	// };
}

// vr_armedgrunt.qc:2717
void vr_ag_takestep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_takestep);
	float n, i, k;
	// VR_AM_Row(self.vr_ag_kind);
	qc::VR_AM_Row (E (G->self)->vr_ag_kind);
	// float n = max(1, vr_am_n_take);
	n = qbi::max_ (1.0f, G->vr_am_n_take);
	// float i = self.vr_ag_take_i;
	i = E (G->self)->vr_ag_take_i;
	// self.vr_ag_take_i = i + 1;
	game::self ().set (&qfields::vr_ag_take_i, i + 1.0f);
	// if(i <= n)
	if (i <= n)
	{
		// VR_AM_Anim(VR_AM_A_TAKE, min(i, n - 1), vr_ag_takestep); // (down; then held at its lowest a frame)
		qc::VR_AM_Anim (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qbi::min_ (i, n - 1.0f), G->vr_ag_takestep);
		// self.nextthink = time + VR_AG_TAKE_FRAME;
		game::self ().set (&qfields::nextthink, G->time + qk::VR_AG_TAKE_FRAME);
		// return;
		return;
	}
	// float k = n - 2 - (i - n - 1);
	k = (n - 2.0f) - ((i - n) - 1.0f);
	// if(k >= 0)
	if (k >= 0.0f)
	{
		// VR_AM_Anim(VR_AM_A_TAKE, k, vr_ag_takestep); // (back up)
		qc::VR_AM_Anim (game::self (), qk::VR_AM_A_TAKE, k, G->vr_ag_takestep);
		// self.nextthink = time + VR_AG_TAKE_UP;
		game::self ().set (&qfields::nextthink, G->time + qk::VR_AG_TAKE_UP);
		// return;
		return;
	}
	qc::VR_AG_TakeDone (game::self ()); // (ammosync: an empty gun taken: reloaded first, or thrown away)
	// };
}

// ammosync (2026-12-04): a gun just taken up (its take's last frame) is what it is: its rounds are its record's (wi_clip),
// the ones it was dropped with. Empty, and its taker has rounds for it (VR_AG_Unpocket's: its reserve), it reloads first,
// its reload animation and time (vr_ag_reload1); empty with none, it throws it away at once and never takes that gun again
// (.vr_ag_spurn: its record's id; VR_AG_FindWeapon passes it over). Otherwise it goes on (vr_ag_run1).
qvr::seat::SharedWorld<AgAmmoSyncStats, qvr::seat::Replication::Authoritative> agAmmoSyncStatsStorage {"inventory sync"};
AgAmmoSyncStats& agAmmoSyncStats ()
{
	return agAmmoSyncStatsStorage.get ();
}
constexpr float kAgSpurnWitness = 768.0f; // agdrop: how near a monster sees an armed humanoid drop its gun empty

float VR_AG_Spurned (Ent g_, Ent w)
{
	QCPP_VM ();
	const Ent inst = w ? E (w)->weaponinst : G->world;
	if (!inst || E (inst)->wi_uid <= 0.0f)
		return 0.0f;
	const float uid = E (inst)->wi_uid;
	return (E (g_)->vr_ag_spurn == uid || E (g_)->vr_ag_spurn2 == uid) ? 1.0f : 0.0f;
}

// agdrop (2026-12-04): `g` knows the gun of record `inst` empty: its id into the newer of its two slots (.vr_ag_spurn, the
// older one moved to .vr_ag_spurn2; two: a pair of guns both spent). Never taken again while still empty (VR_AG_Spurned:
// FindWeapon, OwnBack take it again once it has rounds).
void VR_AG_SpurnNote (Ent g_, Ent inst)
{
	QCPP_VM ();
	if (!g_ || !inst || E (inst)->wi_uid <= 0.0f)
		return;
	const float uid = E (inst)->wi_uid;
	if (E (g_)->vr_ag_spurn == uid || E (g_)->vr_ag_spurn2 == uid)
		return;
	g_.set (&qfields::vr_ag_spurn2, E (g_)->vr_ag_spurn);
	g_.set (&qfields::vr_ag_spurn, uid);
}

// agdrop: `g` lets go of its held gun `p` because it is empty and it has nothing to load it with (spent in a fight, or
// taken up empty): it knows, and so does every live monster in sight of it near enough to see the drop (only armed
// humanoids ever read it). A gun the player put down empty is taken once (none of them knew) and thrown away so.
// Called before the drop (p's record still its).
void VR_AG_SpurnDrop (Ent g_, Ent p)
{
	QCPP_VM ();
	const Ent inst = p ? E (p)->weaponinst : G->world;
	if (!inst)
		return;
	qc::VR_AG_SpurnNote (g_, inst);
	agAmmoSyncStats ().dropKnown++;
	const glm::vec3 eye = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
	RadiusList inRange (E (g_)->origin, kAgSpurnWitness);
	for (Ent e (inRange.next ()); e; e = Ent (inRange.next ()))
	{
		if (e == g_ || E (e)->health <= 0.0f || !((int)E (e)->flags & (int)G->FL_MONSTER_))
			continue;
		bi::traceline (E (e)->origin + glm::vec3 (0.0f, 0.0f, 22.0f), eye, G->TRUE_, e);
		if (G->trace_fraction < 1.0f)
			continue;
		qc::VR_AG_SpurnNote (e, inst);
		agAmmoSyncStats ().witnessKnown++;
	}
}

void VR_AG_TakeDone (Ent g_)
{
	QCPP_VM ();
	const bool second = VR_AG_TookSecond (g_);
	const Ent p = second ? E (g_)->vr_ag_prop2 : E (g_)->vr_ag_prop;
	const Ent inst = p ? E (p)->weaponinst : G->world;
	if (!p || !inst || E (p)->vr_ag_native != 0.0f || qc::VR_AG_Class (E (p)->weapon) == 1.0f ||
	    qc::VR_AG_ClipOf (g_, E (p)->weapon, inst) <= 0.0f || E (inst)->wi_clip >= 1.0f)
	{
		qc::vr_ag_run1 ();
		return;
	}
	const float reserve = second ? E (g_)->vr_ag_reserve2 : E (g_)->vr_ag_reserve;
	if (reserve > 0.0f)
	{
		agAmmoSyncStats ().reloadFirst++;
		qc::VR_AG_Log (game::Str (PR_SetEngineString ("took it empty: reloading it first")));
		qc::vr_ag_reload1 (g_);
		return;
	}
	agAmmoSyncStats ().spurned++;
	qc::VR_AG_Log (game::Str (PR_SetEngineString ("took it empty, nothing to load it with: thrown away")));
	qc::VR_AG_AfterAttack (); // (its click, then away with it: SpurnDrop, its own weapon if it has one stowed)
}

// vr_armedgrunt.qc:2738
void vr_ag_take1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_take1);
	// self.vr_ag_take_i = 0;
	game::self ().set (&qfields::vr_ag_take_i, 0.0f);
	// self.think = vr_ag_takestep; // (taking: VR_AG_Taking, as VR_AG_TakeBegin arms it and places the weapon)
	game::self ().set (&qfields::think, G->vr_ag_takestep);
	// VR_AG_TakeBegin();
	qc::VR_AG_TakeBegin ();
	// vr_ag_takestep();
	qc::vr_ag_takestep ();
	// };
}

// vr_armedgrunt.qc:2745
void vr_ag_take2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_take2);
	// void() vr_ag_take2 = { vr_ag_takestep(); };
	qc::vr_ag_takestep ();
}

// vr_armedgrunt.qc:2746
void vr_ag_take3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_take3);
	// void() vr_ag_take3 = { vr_ag_takestep(); };
	qc::vr_ag_takestep ();
}

// vr_armedgrunt.qc:2747
void vr_ag_take4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_take4);
	// void() vr_ag_take4 = { vr_ag_takestep(); };
	qc::vr_ag_takestep ();
}

// vr_armedgrunt.qc:2748
void vr_ag_take5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_take5);
	// void() vr_ag_take5 = { vr_ag_takestep(); };
	qc::vr_ag_takestep ();
}

// vr_armedgrunt.qc:2749
void vr_ag_take6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_ag_take6);
	// void() vr_ag_take6 = { vr_ag_takestep(); };
	qc::vr_ag_takestep ();
}

// vr_armedgrunt.qc:2753
float VR_AG_Taking (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Taking);
	int t1 = I (87042); // (read before written on a path: the VM's slot)
	int t0;
	// return g.think == vr_ag_takestep || g.think == vr_ag_take2 || g.think == vr_ag_take3 || g.think == vr_ag_take4 ||
	t0 = QI (E (g_)->think == G->vr_ag_takestep);
	if (!t0)
	{
		t1 = QI (E (g_)->think == G->vr_ag_take2);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (g_)->think == G->vr_ag_take3);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (g_)->think == G->vr_ag_take4);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		// g.think == vr_ag_take5 || g.think == vr_ag_take6 || g.think == vr_ag_run1 || g.think == vr_ag_hunt;
		t1 = QI (E (g_)->think == G->vr_ag_take5);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (g_)->think == G->vr_ag_take6);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (g_)->think == G->vr_ag_run1);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (g_)->think == G->vr_ag_hunt);
	}
	return QF (t0) || QF (t1);
}

// vr_armedgrunt.qc:2769
float VR_AG_SecondOk (Ent g_, Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SecondOk);
	float range, tmax, sees, d, spent, ternary, t1;
	int t0;
	glm::vec3 v0;
	// if(!g.vr_ag_prop || g.vr_ag_dual)
	t1 = E (g_)->vr_ag_dual;
	if (QCPP_ENOT (E (g_)->vr_ag_prop) || t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float range = cvar_hget(cvarh_vr_agrunt_second_range);
	range = qbi::cvar_hget (G->cvarh_vr_agrunt_second_range);
	// float tmax = cvar_hget(cvarh_vr_agrunt_second_time);
	tmax = qbi::cvar_hget (G->cvarh_vr_agrunt_second_time);
	// if(g.enemy && g.enemy.health > 0)
	t0 = E (g_)->enemy.ofs ();
	if (t0)
	{
		t1 = E (E (g_)->enemy)->health > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// entity oldself = self;
		// self = g;
		{
			const SelfScope selfScope (g_);
			// traceline(g.origin + g.view_ofs, VR_AI_Origin(g.enemy) + g.enemy.view_ofs, FALSE, g);
			v0 = E (g_)->origin + E (g_)->view_ofs;
			QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), E (g_)->enemy));
			bi::traceline (v0, QV (OFS_RETURN) + E (E (g_)->enemy)->view_ofs, G->cVR_OffHand, g_);
			// float sees = trace_ent == g.enemy;
			sees = G->trace_ent == E (g_)->enemy;
			// self = oldself;
		}
		// if(sees)
		if (sees != 0.0f)
		{
			// range = min(range, cvar_hget(cvarh_vr_agrunt_second_combat_range));
			range = qbi::min_ (range, qbi::cvar_hget (G->cvarh_vr_agrunt_second_combat_range));
			// tmax = min(tmax, cvar_hget(cvarh_vr_agrunt_second_combat_time));
			tmax = qbi::min_ (tmax, qbi::cvar_hget (G->cvarh_vr_agrunt_second_combat_time));
			// traceline(w.origin + '0 0 24', VR_AI_Origin(g.enemy) + g.enemy.view_ofs, TRUE, w);
			v0 = E (w)->origin + glm::vec3 (0.0f, 0.0f, 24.0f);
			QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), E (g_)->enemy));
			bi::traceline (v0, QV (OFS_RETURN) + E (E (g_)->enemy)->view_ofs, G->TRUE_, w);
			// if(trace_fraction < 1 && trace_ent != g.enemy)
			t0 = QI (G->trace_fraction < 1.0f);
			if (t0)
			{
				t1 = G->trace_ent != E (g_)->enemy;
			}
			if (QF (t0) && t1)
			{
				// return FALSE; // (it would lose sight of its target there)
				return 0.0f;
			}
			// float d = vlen(w.origin - g.origin);
		}
	}
	d = qbi::vlen (E (w)->origin - E (g_)->origin);
	// float spent = g.vr_ag_seek == w ? time - g.vr_ag_seek_since : 0; // (already on its way: that counts)
	if (E (g_)->vr_ag_seek == w)
	{
		ternary = G->time - E (g_)->vr_ag_seek_since;
	}
	else
	{
		ternary = 0.0f;
	}
	spent = ternary;
	// return d <= range && spent + d / VR_AG_SECOND_SPEED <= tmax; // (the walk only: the reach down does not count)
	t0 = QI (d <= range);
	if (t0)
	{
		t1 = (spent + (d / G->MIN_CHARMER_DISTANCE_)) <= tmax;
	}
	return QF (t0) && t1;
}

// vr_armedgrunt.qc:2802
Ent VR_AG_FindWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_FindWeapon);
	const Ent self = game::self ();
	float range, punch, bestDist, d, safe, t0;
	int t1 = I (77507); // (read before written on a path: the VM's slot)
	int t2 = I (77508); // (read before written on a path: the VM's slot)
	int best, e;
	// float range = cvar_hget(cvarh_vr_agrunt_rearm_range);
	range = qbi::cvar_hget (G->cvarh_vr_agrunt_rearm_range);
	// float punch = cvar_hget(cvarh_vr_agrunt_rearm_punch);
	punch = qbi::cvar_hget (G->cvarh_vr_agrunt_rearm_punch);
	// if(punch > 0 && !self.vr_ag_prop && self.enemy && self.enemy.health > 0 &&
	t0 = punch > 0.0f;
	if (QI (t0))
	{
		t1 = QI (QCPP_ENOT (self->vr_ag_prop));
	}
	t0 = t0 && QF (t1);
	t1 = self->enemy.ofs ();
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (self->enemy)->health > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// vlen(VR_AI_Origin(self.enemy) - self.origin) < punch)
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
		t1 = QI (qbi::vlen (QV (OFS_RETURN) - self->origin) < punch);
	}
	if (t0 && QF (t1))
	{
		// range = min(range, 64);
		range = qbi::min_ (range, 64.0f);
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = range + 1;
	bestDist = range + 1.0f;
	// entity e = findradius(self.origin, range);
	RadiusList inRange (self->origin, range);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.classname == "thrown_weapon" && VR_AG_Usable(e.weapon) && !e.vr_depleted && !VR_EnemyWeapons_Spared(e) &&
		t0 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) && qc::VR_AG_Usable (E (e)->weapon);
		if (QI (t0))
		{
			t1 = QI (!E (e)->vr_depleted);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (!qc::VR_EnemyWeapons_Spared (Ent (e)));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// !e.vr_drop_fade && // (fading past the cap: not to be taken)
			t1 = QI (!E (e)->vr_drop_fade);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// !VR_AxeStick_Kept(e) && // (stuck in a wall or a body: vr_axestick.qc)
			t1 = QI (!qc::VR_AxeStick_Kept (Ent (e)));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// VR_AM_Takes(self, e.weapon) && // (a map's sword knight no gun, vr_agknight_ranged_pickup 0)
			F (OFS_RETURN) = qc::VR_AM_Takes (G->self, E (e)->weapon);
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			// (VR_AG_Class(e.weapon) == VR_AG_CLASS_MELEE || e.weaponinst.wi_clip > 0) &&
			// ammosync: an empty gun too (taken, it is reloaded or thrown away: VR_AG_TakeDone), but for the one it threw
			// away so (.vr_ag_spurn)
			t1 = QI (qc::VR_AG_Class (E (e)->weapon) == 1.0f);
			if (!t1)
			{
				t2 = QI (E (E (e)->weaponinst)->wi_clip > 0.0f || !qc::VR_AG_Spurned (G->self, Ent (e)));
			}
			t1 = QI (QF (t1) || QF (t2));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// (!self.vr_ag_prop || (VR_AG_PairsFor(self, self.vr_ag_wid, self.vr_ag_wflags, e.weapon, e.weaponflags) && // (armed: its pair's second only)
			t1 = QI (QCPP_ENOT (self->vr_ag_prop));
			if (!t1)
			{
				t2 = QI (
				    qc::VR_AG_PairsFor (G->self, self->vr_ag_wid, self->vr_ag_wflags, E (e)->weapon, E (e)->weaponflags));
				if (QF (t2) != 0.0f)
				{
					// VR_AG_SecondOk(self, e)))) // (and a near one, a short trip: vr_agrunt_second_*)
					F (OFS_RETURN) = qc::VR_AG_SecondOk (G->self, Ent (e));
				}
				t2 = QI (QF (t2) && F (OFS_RETURN));
			}
			t1 = QI (QF (t1) || QF (t2));
		}
		if (t0 && QF (t1))
		{
			// float d = vlen(e.origin - self.origin);
			d = qbi::vlen (E (e)->origin - self->origin);
			// float safe = TRUE;
			safe = G->TRUE_;
			// if(self.enemy && self.enemy.health > 0 && d > 64)
			t0 = self->enemy.bits ();
			if (QI (t0))
			{
				t1 = QI (E (self->enemy)->health > 0.0f);
			}
			t0 = t0 && QF (t1);
			t1 = QI (d > 64.0f);
			if (t0 && QF (t1))
			{
				// safe = vlen(e.origin - self.enemy.origin) > d; // (one at its feet it takes up whatever)
				safe = qbi::vlen (E (e)->origin - E (self->enemy)->origin) > d;
			}
			// if(safe && d < bestDist && fabs(e.origin_z - self.origin_z) < 64 && !VR_AG_Shunned(self, e))
			t0 = safe && (d < bestDist);
			if (QI (t0))
			{
				t2 = QI (self->origin.z);
				t1 = QI (qbi::fabs (E (e)->origin.z - QF (t2)) < 64.0f);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (!qc::VR_AG_Shunned (G->self, Ent (e)));
			}
			if (t0 && QF (t1))
			{
				// traceline(self.origin + '0 0 16', e.origin + '0 0 4', TRUE, self); // (+4: its origin may lie on the floor's plane)
				bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
				               E (e)->origin + glm::vec3 (0.0f, 0.0f, 4.0f),
				               G->TRUE_,
				               G->self);
				// if((trace_fraction == 1 || trace_ent == e) && VR_AG_Reachable(self, e)) // (walkable: vr_armedgrunt_play.qc)
				t1 = QI (G->trace_ent.ofs () == e);
				t0 = (G->trace_fraction == 1.0f) || QF (t1);
				if (QI (t0))
				{
					F (OFS_RETURN) = qc::VR_AG_Reachable (G->self, Ent (e));
				}
				if (t0 && F (OFS_RETURN))
				{
					// best = e;
					best = e;
					// bestDist = d;
					bestDist = d;
				}
				// e = e.chain;
			}
		}
		e = inRange.next ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_armedgrunt.qc:2849
float VR_AG_WantsSecond (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WantsSecond);
	float t0, t1;
	int t2 = I (87043); // (read before written on a path: the VM's slot)
	// return (g.vr_ag_dual || cvar_hget(cvarh_vr_agrunt_dual_pickup)) && g.vr_ag_prop && !g.vr_ag_prop2 &&
	t0 = E (g_)->vr_ag_dual;
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_pickup);
	}
	t1 = E (g_)->vr_ag_prop.bits ();
	t0 = (t0 || F (OFS_RETURN)) && t1;
	if (QI (t0))
	{
		t1 = QCPP_ENOT (E (g_)->vr_ag_prop2);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_AG_Pairable(g.vr_ag_wid, g.vr_ag_wflags) &&
		F (OFS_RETURN) = qc::VR_AG_Pairable (E (g_)->vr_ag_wid, E (g_)->vr_ag_wflags);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// (!g.enemy || g.enemy.health <= 0 || vlen(VR_AI_Origin(g.enemy) - g.origin) > 160);
		t1 = QCPP_ENOT (E (g_)->enemy);
		if (!QI (t1))
		{
			t2 = QI (E (E (g_)->enemy)->health <= 0.0f);
		}
		t1 = t1 || QF (t2);
		if (!QI (t1))
		{
			QSETV (OFS_RETURN, qc::VR_AI_Origin (self, E (g_)->enemy));
			t2 = QI (qbi::vlen (QV (OFS_RETURN) - E (g_)->origin) > 160.0f);
		}
		t1 = t1 || QF (t2);
	}
	return t0 && t1;
}

// vr_armedgrunt.qc:2856
float VR_AG_Seeking ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Seeking);
	const Ent self = game::self ();
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	int w, t0;
	// if((self.vr_ag_prop && !VR_AG_WantsSecond(self)) || !cvar_hget(cvarh_vr_agrunt_rearm))
	t0 = self->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = !qc::VR_AG_WantsSecond (self, G->self);
	}
	t0 = QI (QF (t0) && t1);
	if (!t0)
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_agrunt_rearm);
	}
	if (QF (t0) || t1)
	{
		// self.vr_ag_seek = world;
		self.set (&qfields::vr_ag_seek, G->world);
		// return FALSE;
		return 0.0f;
	}
	// entity w = self.vr_ag_seek;
	w = self->vr_ag_seek.ofs ();
	// if(w && self.vr_ag_prop && !self.vr_ag_dual && !VR_AG_SecondOk(self, w) && vlen(w.origin - self.origin) > VR_AG_PICKUP_REACH)
	t0 = QI (QF (w) && self->vr_ag_prop.bits ());
	if (t0)
	{
		t1 = !self->vr_ag_dual;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !qc::VR_AG_SecondOk (G->self, Ent (w));
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = qbi::vlen (E (w)->origin - self->origin) > G->IID_ANTIGRAV_;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		// self.vr_ag_shun = w;
		self.set (&qfields::vr_ag_shun, Ent (w));
		// self.vr_ag_shun_until = time + cvar_hget(cvarh_vr_agrunt_seek_shun);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_seek_shun);
		self.set (&qfields::vr_ag_shun_until, G->time + F (OFS_RETURN));
		// VR_AG_Log(sprintf("gave up on %s (not worth the trip)", w.netname));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::gave_up_on_s_not_worth, E (w)->netname.bits ()).bits ())));
		// self.vr_ag_seek = world;
		self.set (&qfields::vr_ag_seek, G->world);
		// self.vr_ag_seek_next = time + 0.5;
		t0 = QI (G->time + 0.5f);
		t1 = QF (QCPP_ADDRESS (G->self, fld::vr_ag_seek_next, 655939));
		QCPP_STOREP (QI (t1), t0);
		// w = world;
		w = G->world.ofs ();
	}
	// if(w && (w.classname != "thrown_weapon" || VR_EnemyWeapons_Spared(w) || w.vr_drop_fade || VR_AxeStick_Kept(w)))
	if (w)
	{
		t0 = QI (QCPP_SNE (E (w)->classname, qstr::thrown_weapon));
		if (!t0)
		{
			F (OFS_RETURN) = qc::VR_EnemyWeapons_Spared (Ent (w));
		}
		t1 = E (w)->vr_drop_fade;
		t0 = QI ((QF (t0) || F (OFS_RETURN)) || t1);
		if (!t0)
		{
			F (OFS_RETURN) = qc::VR_AxeStick_Kept (Ent (w));
		}
		t0 = QI (QF (t0) || F (OFS_RETURN));
	}
	if (QF (w) && QF (t0))
	{
		// self.vr_ag_seek = world; // (taken by someone else, flying, or fading past the cap)
		self.set (&qfields::vr_ag_seek, G->world);
	}
	// if(self.vr_ag_seek && !VR_AG_SeekCheck(self))
	t0 = self->vr_ag_seek.ofs ();
	if (t0)
	{
		t1 = !qc::VR_AG_SeekCheck (G->self);
	}
	if (QF (t0) && t1)
	{
		// self.vr_ag_seek = world; // (out of its reach after all: given up for a while)
		self.set (&qfields::vr_ag_seek, G->world);
		// self.vr_ag_seek_next = time + 0.5;
		t1 = QF (QCPP_ADDRESS (G->self, fld::vr_ag_seek_next, 655969));
		QCPP_STOREP (QI (t1), QI (G->time + 0.5f));
	}
	// if(!self.vr_ag_seek && (time >= self.vr_ag_seek_next || self.vr_ag_own))
	t0 = QI (QCPP_ENOT (self->vr_ag_seek));
	if (t0)
	{
		t1 = (G->time >= self->vr_ag_seek_next) || self->vr_ag_own.bits ();
	}
	if (QF (t0) && t1)
	{
		// self.vr_ag_seek_next = time + 0.5;
		self.set (&qfields::vr_ag_seek_next, G->time + 0.5f);
		// self.vr_ag_seek = VR_AG_OwnBack(self); // (its own, dropped as it fell: first)
		self.set (&qfields::vr_ag_seek, qc::VR_AG_OwnBack (G->self));
		// if(!self.vr_ag_seek)
		if (!self->vr_ag_seek)
		{
			// self.vr_ag_seek = VR_AG_FindWeapon();
			self.set (&qfields::vr_ag_seek, qc::VR_AG_FindWeapon ());
		}
		// if(self.vr_ag_seek)
		if (self->vr_ag_seek)
		{
			// VR_AG_SeekStart(self);
			qc::VR_AG_SeekStart (G->self);
			// VR_AG_Log(sprintf("going for %s, %.0f away", self.vr_ag_seek.netname, vlen(self.vr_ag_seek.origin - self.origin)));
			t0 = self->vr_ag_seek.ofs ();
			F (OFS_RETURN) = qbi::vlen (E (self->vr_ag_seek)->origin - self->origin);
			qc::VR_AG_Log (
			    Str (QI (bi::sprintf (qstr::going_for_s_0f_away, E (t0)->netname.bits (), F (OFS_RETURN)).bits ())));
		}
		// return self.vr_ag_seek != world;
	}
	return self->vr_ag_seek != G->world;
}

// vr_armedgrunt.qc:2901
static void VR_AG_RunStep (float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Run);
	float t1 = F (77514); // (read before written on a path: the VM's slot)
	float safe, ternary_77505, ternary_77506, ternary_77507, explosive, ternary_77509, ternary_77510, ternary_77511,
	    ternary_77512;
	int w, oldGoal, mine, ternary, t0;
	// self.vr_ag_myrun = time;
	game::self ().set (&qfields::vr_ag_myrun, G->time);
	// VR_AG_DrawMain(self); // (its flare gun spent and gone: its own weapon)
	qc::VR_AG_DrawMain (G->self);
	// if(VR_AG_Seeking())
	t0 = QI (qc::VR_AG_Seeking () != 0.0f);
	if (t0)
	{
		// entity w = self.vr_ag_seek;
		w = E (G->self)->vr_ag_seek.ofs ();
		// if(vlen(w.origin - self.origin) <= VR_AG_PICKUP_REACH)
		if (qbi::vlen (E (w)->origin - E (G->self)->origin) <= qk::VR_AG_PICKUP_REACH)
		{
			// vr_ag_take1();
			qc::vr_ag_take1 ();
			// return;
			return;
		}
		// self.ideal_yaw = vectoyaw(w.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (w)->origin - E (G->self)->origin));
		// ChangeYaw();
		bi::ChangeYaw ();
		// if(!VR_AG_Walk(self.ideal_yaw, d))
		t0 = QI (qc::VR_AG_Walk (game::self (), E (G->self)->ideal_yaw, d));
		if (!t0)
		{
			// entity oldGoal = self.goalentity;
			oldGoal = E (G->self)->goalentity.ofs ();
			// self.goalentity = w;
			game::self ().set (&qfields::goalentity, Ent (w));
			// movetogoal(d * VR_AG_Speed()); // (its speed: VR_AG_Walk)
			bi::movetogoal (d * qc::VR_AG_Speed (game::self ()));
			// self.goalentity = oldGoal;
			game::self ().set (&qfields::goalentity, Ent (oldGoal));
		}
		// return;
		return;
	}
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// if(!FindTarget())
		t0 = QI (qc::FindTarget ());
		if (!t0)
		{
			// self.th_stand();
			QCALLD (E (G->self)->th_stand);
		}
		// return;
		return;
	}
	// float safe = cvar_hget(cvarh_vr_agrunt_blast_safe);
	safe = qbi::cvar_hget (G->cvarh_vr_agrunt_blast_safe);
	// entity mine = safe ? VR_AG_NearMine() : world;
	if (safe != 0.0f)
	{
		t0 = QI (qc::VR_AG_NearMine (game::self ()).bits ());
		ternary = t0;
	}
	else
	{
		ternary = G->world.ofs ();
	}
	mine = ternary;
	// if(mine)
	if (mine)
	{
		// self.ideal_yaw = vectoyaw(self.origin - mine.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (G->self)->origin - E (mine)->origin));
		// ChangeYaw();
		bi::ChangeYaw ();
		// if(!VR_AG_Walk(self.ideal_yaw, d))
		t0 = QI (qc::VR_AG_Walk (game::self (), E (G->self)->ideal_yaw, d));
		if (!t0)
		{
			// VR_AG_Walk(self.ideal_yaw + (self.lefty ? 60 : -60), d);
			t0 = QI (E (G->self)->ideal_yaw);
			if (E (G->self)->lefty != 0.0f)
			{
				ternary_77505 = 60.0f;
			}
			else
			{
				ternary_77505 = -60.0f;
			}
			qc::VR_AG_Walk (game::self (), QF (t0) + ternary_77505, d);
		}
		// return;
		return;
	}
	// if(time < self.vr_ag_ff_until)
	if (G->time < E (G->self)->vr_ag_ff_until)
	{
		// ai_face();
		qc::ai_face (game::self ());
		// if(!VR_AG_Walk(self.angles_y + (self.lefty ? 90 : -90), d))
		t0 = QI (E (G->self)->angles.y);
		if (E (G->self)->lefty != 0.0f)
		{
			ternary_77506 = 90.0f;
		}
		else
		{
			ternary_77506 = -90.0f;
		}
		t0 = QI (qc::VR_AG_Walk (game::self (), QF (t0) + ternary_77506, d));
		if (!t0)
		{
			// self.lefty = !self.lefty;
			game::self ().set (&qfields::lefty, !E (G->self)->lefty);
			// VR_AG_Walk(self.angles_y + (self.lefty ? 90 : -90), d);
			t0 = QI (E (G->self)->angles.y);
			if (E (G->self)->lefty != 0.0f)
			{
				ternary_77507 = 90.0f;
			}
			else
			{
				ternary_77507 = -90.0f;
			}
			qc::VR_AG_Walk (game::self (), QF (t0) + ternary_77507, d);
		}
		// return;
		return;
	}
	qc::VR_AG_Patience (G->self);
	if (E (G->self)->vr_ag_gunaxe != 0.0f && qc::visible (game::self (), E (G->self)->enemy) != 0.0f)
	{
		// (ogrepress: its blade drawn here too: backing off with a launcher, below, it never came to VR_AG_CheckAttack)
		qc::VR_AGR_GunAxe (qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin));
	}
	// float explosive = self.vr_ag_prop && VR_AG_MinRange(self.vr_ag_wid) > 0;
	t0 = E (G->self)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = qc::VR_AG_MinRange (E (G->self)->vr_ag_wid) > 0.0f;
	}
	explosive = QF (t0) && t1;
	// if(explosive && safe && time < self.vr_ag_dodge_until)
	t0 = QI (explosive && safe);
	if (t0)
	{
		t1 = G->time < E (G->self)->vr_ag_dodge_until && E (G->self)->vr_ag_away <= 0.0f; // (its shove, or off: below)
	}
	if (QF (t0) && t1)
	{
		// ai_face();
		qc::ai_face (game::self ());
		// if(!VR_AG_Walk(self.angles_y + (self.lefty ? 90 : -90), d))
		t0 = QI (E (G->self)->angles.y);
		if (E (G->self)->lefty != 0.0f)
		{
			ternary_77509 = 90.0f;
		}
		else
		{
			ternary_77509 = -90.0f;
		}
		t0 = QI (qc::VR_AG_Walk (game::self (), QF (t0) + ternary_77509, d));
		if (!t0)
		{
			// self.lefty = !self.lefty;
			game::self ().set (&qfields::lefty, !E (G->self)->lefty);
			// VR_AG_Walk(self.angles_y + 180, d * 0.5);
			qc::VR_AG_Walk (game::self (), E (G->self)->angles.y + 180.0f, d * 0.5f);
		}
		// return;
		return;
	}
	// if(VR_AG_ShoveCloseIn(d))
	t0 = QI (qc::VR_AG_ShoveCloseIn (d) != 0.0f);
	if (t0)
	{
		// return; // (you up close: it steps in and shoves, not backing off: vr_agrunt_shove_close)
		return;
	}
	if (explosive != 0.0f && E (G->self)->vr_ag_away > 0.0f &&
	    qc::visible (game::self (), E (G->self)->enemy) != 0.0f && VR_AG_GetAway (game::self (), d))
	{
		return;
	}
	// if(explosive && visible(self.enemy) && vlen(self.enemy.origin - self.origin) < VR_AG_MinRange(self.vr_ag_wid))
	if (explosive != 0.0f)
	{
		F (OFS_RETURN) = qc::visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	t0 = QI (explosive && F (OFS_RETURN));
	if (t0)
	{
		t1 = qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin);
		const float d1 = t1;
		t1 = t1 < qc::VR_AG_FireMin (G->self, E (G->self)->vr_ag_wid);
		if (t1 && qc::VR_AG_Rushing (G->self))
		{
			// (out of patience, no blade: a blow with the gun, or on at you)
			if (d1 < 60.0f && G->time >= E (G->self)->attack_finished && G->time >= E (G->self)->vr_eshove_next)
			{
				QCALLD (E (G->self)->th_melee);
				qc::SUB_AttackFinished (game::self (), 1.0f);
				return;
			}
			t1 = 0.0f;
		}
	}
	if (QF (t0) && t1)
	{
		// ai_face();
		qc::ai_face (game::self ());
		// if(!VR_AG_Walk(self.angles_y + 180 + (self.lefty ? 30 : -30), d) && safe &&
		t0 = QI (E (G->self)->angles.y + 180.0f);
		t1 = E (G->self)->lefty != 0.0f;
		if (QI (t1))
		{
			ternary_77510 = 30.0f;
		}
		else
		{
			ternary_77510 = -30.0f;
		}
		t0 = QI (!qc::VR_AG_Walk (game::self (), QF (t0) + ternary_77510, d));
		t0 = QI (QF (t0) && safe);
		if (t0)
		{
			// !VR_AG_Walk(self.angles_y + 180 + (self.lefty ? -30 : 30), d))
			t1 = E (G->self)->angles.y + 180.0f;
			if (E (G->self)->lefty != 0.0f)
			{
				ternary_77511 = -30.0f;
			}
			else
			{
				ternary_77511 = 30.0f;
			}
			t1 = !qc::VR_AG_Walk (game::self (), t1 + ternary_77511, d);
		}
		if (QF (t0) && t1)
		{
			// self.lefty = !self.lefty;
			game::self ().set (&qfields::lefty, !E (G->self)->lefty);
			// VR_AG_Walk(self.angles_y + (self.lefty ? 90 : -90), d);
			t0 = QI (E (G->self)->angles.y);
			t1 = E (G->self)->lefty != 0.0f;
			if (QI (t1))
			{
				ternary_77512 = 90.0f;
			}
			else
			{
				ternary_77512 = -90.0f;
			}
			qc::VR_AG_Walk (game::self (), QF (t0) + ternary_77512, d);
		}
		// if(vlen(self.enemy.origin - self.origin) < 60 && time >= self.attack_finished)
		t0 = QI (qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin) < 60.0f);
		if (t0)
		{
			t1 = G->time >= E (G->self)->attack_finished && G->time >= E (G->self)->vr_eshove_next;
		}
		if (QF (t0) && t1)
		{
			// self.th_melee();
			QCALLD (E (G->self)->th_melee);
			// SUB_AttackFinished(1);
			qc::SUB_AttackFinished (game::self (), 1.0f);
		}
		// return;
		return;
	}
	// ai_run(d);
	qc::ai_run (d);
	// };
}

// A step of its run; no step taken with its enemy by it (turning to it, its shove not ready, nowhere to go): it stands
// (launchershove, his words 2026-12-26: "his running animation still plays while he's standing still in front of the player").
void VR_AG_Run (float d)
{
	QCPP_VM ();
	const Ent self = game::self ();
	const glm::vec3 was = self->origin;
	const int next = self->think.num ();
	VR_AG_RunStep (d);
	if (self.ed ()->free || self->think.num () != next || !self->enemy || !self->vr_ag_prop ||
	    qc::VR_AG_HasRanges (self->vr_ag_wid) == 0.0f)
	{
		return; // (an attack begun, or no gun in its hands)
	}
	glm::vec3 to = E (self->enemy)->origin - self->origin;
	to.z = 0.0f;
	if (qbi::vlen (self->origin - was) < 0.5f && (self->vr_ag_away > 0.0f || qbi::vlen (to) <= VR_AG_RushFrom (self)))
	{
		self.set (&qfields::frame, qc::VR_AM_StandFrame (self, qbi::floor (G->time * 10.0f)));
	}
}

// vr_armedgrunt.qc:2997
float VR_AG_Idle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Idle);
	float t1 = F (87042); // (read before written on a path: the VM's slot)
	int t0;
	// if((self.vr_ag_prop && !VR_AG_WantsSecond(self)) || self.health <= 0 || !cvar_hget(cvarh_vr_agrunt_rearm_idle) ||
	t0 = E (G->self)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = !qc::VR_AG_WantsSecond (game::self (), G->self);
	}
	t0 = QI (QF (t0) && t1);
	if (!t0)
	{
		t1 = E (G->self)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_agrunt_rearm_idle);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		// (self.spawnflags & 1) || !VR_AG_Seeking())
		t1 = (float)((int)E (G->self)->spawnflags & (int)1.0f);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !qc::VR_AG_Seeking ();
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_ag_run1();
	qc::vr_ag_run1 ();
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:3013
float VR_AM_SpellTry (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_SpellTry);
	float ternary, chance, ternary_77502, t0;
	glm::vec3 v0, v1;
	bool t1;
	// VR_AM_Row(self.vr_ag_kind);
	qc::VR_AM_Row (E (G->self)->vr_ag_kind);
	// if(vr_am_spell == SUB_Null || enemy_range == RANGE_FAR || enemy_range == RANGE_MELEE || !enemy_vis)
	t0 = (G->vr_am_spell == G->SUB_Null) || (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	t0 = t0 || (G->enemy_range == G->cVR_OffHand);
	t1 = !G->enemy_vis;
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// traceline(self.origin + self.view_ofs, VR_AI_Origin(targ) + targ.view_ofs, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	v0 = E (G->self)->origin + E (G->self)->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), targ));
	v1 = QV (OFS_RETURN) + E (targ)->view_ofs;
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	bi::traceline (v0, v1, ternary, G->self);
	// if((trace_ent != targ && !VR_Lean_Clear(targ)) || (trace_inopen && trace_inwater)) // (QVR: vr_leanaim.qc)
	t0 = G->trace_ent != targ;
	if (QI (t0))
	{
		t1 = !qc::VR_Lean_Clear (game::self (), targ);
	}
	if ((t0 && t1) || (G->trace_inopen && G->trace_inwater))
	{
		// return FALSE;
		return 0.0f;
	}
	// float chance = (enemy_range == RANGE_NEAR ? 0.2 : 0.05) * VR_AGAI_Aggression();
	if (G->enemy_range == G->TRUE_)
	{
		ternary_77502 = 0.200000003f;
	}
	else
	{
		ternary_77502 = 0.0500000007f;
	}
	chance = ternary_77502 * qc::VR_AGAI_Aggression (game::self ());
	// if(random() >= chance)
	t0 = qbi::random () >= chance;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_AGP_Cast(); // (his off hand's palm at you, the volley from it, whatever he holds: vr_armedgrunt_pose.qc)
	qc::VR_AGP_Cast ();
	// SUB_AttackFinished(2 * random());
	qc::SUB_AttackFinished (game::self (), 2.0f * qbi::random ());
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:3039
float VR_AM_GunCasts (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_GunCasts);
	float cooldown, t0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// if(vr_am_spell == SUB_Null || enemy_range == RANGE_FAR)
	if ((G->vr_am_spell == G->SUB_Null) || (G->enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_am_gun_rolls = vr_am_gun_rolls + 1;
	G->vr_am_gun_rolls = G->vr_am_gun_rolls + 1.0f;
	// float cooldown = max(0, cvar_hget(cvarh_vr_agdknight_cast_cooldown));
	cooldown = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agdknight_cast_cooldown));
	// if(!g.vr_ag_cast_ready)
	if (!QI (E (g_)->vr_ag_cast_ready))
	{
		// g.vr_ag_cast_ready = time + random() * cooldown;
		t0 = qbi::random () * cooldown;
		g_.set (&qfields::vr_ag_cast_ready, G->time + t0);
	}
	// if(time < g.vr_ag_cast_ready)
	if (G->time < E (g_)->vr_ag_cast_ready)
	{
		// return FALSE;
		return 0.0f;
	}
	// g.vr_ag_cast_ready = time + cooldown;
	g_.set (&qfields::vr_ag_cast_ready, G->time + cooldown);
	// vr_am_gun_casts = vr_am_gun_casts + 1;
	G->vr_am_gun_casts = G->vr_am_gun_casts + 1.0f;
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:3063
float VR_AG_CheckAttack ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: VR_AG_CheckAttack");
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_CheckAttack);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float t3 = F (77520); // (read before written on a path: the VM's slot)
	float d, c, mine, explosive, blastSafe, ternary_77508, exposed, native, chance, ternary_77512, ternary_77513, t0, t2;
	int targ;
	glm::vec3 v0, v1;
	// entity targ = self.enemy;
	targ = E (G->self)->enemy.ofs ();
	// float d = vlen(VR_AI_Origin(targ) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
	d = qbi::vlen (QV (OFS_RETURN) - E (G->self)->origin);
	// if(self.vr_ag_gunaxe)
	if (E (G->self)->vr_ag_gunaxe != 0.0f)
	{
		// VR_AGR_GunAxe(d); // (a gun and an axe: the gun, the axe up close or with the gun spent: vr_armedrepl.qc)
		qc::VR_AGR_GunAxe (d);
	}
	// float c = VR_AG_Class(self.vr_ag_wid);
	c = qc::VR_AG_Class (E (G->self)->vr_ag_wid);
	// float mine = time - self.vr_ag_myrun < 0.15;
	mine = (G->time - E (G->self)->vr_ag_myrun) < 0.150000006f;
	// float explosive = VR_AG_MinRange(self.vr_ag_wid) > 0;
	explosive = qc::VR_AG_MinRange (E (G->self)->vr_ag_wid) > 0.0f;
	// float blastSafe = cvar_hget(cvarh_vr_agrunt_blast_safe);
	blastSafe = qbi::cvar_hget (G->cvarh_vr_agrunt_blast_safe);
	// if(!mine && (VR_AG_Seeking() || (explosive && d < VR_AG_MinRange(self.vr_ag_wid)) || time < self.vr_ag_ff_until ||
	t0 = !mine;
	if (QI (t0))
	{
		t1 = qc::VR_AG_Seeking ();
		t2 = t1 != 0.0f;
		if (!QI (t2))
		{
			t2 = explosive != 0.0f;
			if (QI (t2))
			{
				t2 = d < qc::VR_AG_FireMin (G->self, E (G->self)->vr_ag_wid);
			}
			t2 = explosive && t2;
		}
		t1 = t1 || t2;
		if (!QI (t1))
		{
			t2 = G->time < E (G->self)->vr_ag_ff_until;
		}
		t1 = t1 || t2;
		if (!QI (t1))
		{
			// (explosive && blastSafe && (time < self.vr_ag_dodge_until || VR_AG_NearMine()))))
			t2 = explosive && blastSafe;
			if (QI (t2))
			{
				t3 = G->time < E (G->self)->vr_ag_dodge_until;
				if (!QI (t3))
				{
					I (OFS_RETURN) = qc::VR_AG_NearMine (game::self ()).ofs ();
				}
				t3 = t3 || F (OFS_RETURN);
			}
			t2 = t2 && t3;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// vr_ag_run1();
		qc::vr_ag_run1 ();
		// return TRUE;
		return G->TRUE_;
	}
	// if(explosive && blastSafe && (time < self.vr_ag_dodge_until || VR_AG_NearMine()))
	t0 = explosive && blastSafe;
	if (QI (t0))
	{
		t1 = G->time < E (G->self)->vr_ag_dodge_until;
		if (!QI (t1))
		{
			I (OFS_RETURN) = qc::VR_AG_NearMine (game::self ()).ofs ();
		}
		t1 = t1 || F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		// return FALSE; // (stepping aside, or away from a mine: VR_AG_Run)
		return 0.0f;
	}
	// if(VR_AGG_HoldFire(self))
	t0 = qc::VR_AGG_HoldFire (G->self) != 0.0f;
	if (QI (t0))
	{
		// return FALSE; // (its guard up, or rising: vr_armedgrunt_guard.qc, vr_agrunt_guard_holdfire)
		return 0.0f;
	}
	// if(VR_AG_Stream(self.vr_ag_wid) && d > 0.8 * VR_ADGun_Value(self.vr_ag_wid, "range"))
	t0 = qc::VR_AG_Stream (E (G->self)->vr_ag_wid);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = 0.800000012f * qc::VR_ADGun_Value (E (G->self)->vr_ag_wid, qstr::range);
		t1 = d > t1;
	}
	if (t0 && t1)
	{
		// return FALSE; // (a flamethrower's stream reaches so far)
		return 0.0f;
	}
	// if(self.vr_ag_seek)
	if (E (G->self)->vr_ag_seek)
	{
		// return FALSE; // (on its way to a weapon)
		return 0.0f;
	}
	// if(time < self.attack_finished)
	if (G->time < E (G->self)->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(c == VR_AG_CLASS_FISTS || c == VR_AG_CLASS_MELEE)
	t1 = c == 1.0f;
	if ((c == 0.0f) || t1)
	{
		if (d < qc::VR_AG_MeleeFrom (G->self) || qc::VR_AG_BodiesMet (G->self, 1.0f))
		{
			// if(VR_AG_FriendHold(self.origin + self.view_ofs * 0.5, VR_AG_FriendSpread(self.vr_ag_wid)))
			v0 = E (G->self)->origin + (E (G->self)->view_ofs * 0.5f);
			F (OFS_RETURN) = qc::VR_AG_FriendSpread (E (G->self)->vr_ag_wid);
			t0 = qc::VR_AG_FriendHold (game::self (), v0, F (OFS_RETURN)) != 0.0f;
			if (QI (t0))
			{
				// return FALSE; // (a friend between: no swing through it)
				return 0.0f;
			}
			// if(!VR_MeleeArc_Launch())
			t0 = qc::VR_MeleeArc_Launch (game::self ());
			if (!QI (t0))
			{
				// self.ideal_yaw = vectoyaw(VR_AI_Origin(self.enemy) - self.origin);
				QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
				game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (QV (OFS_RETURN) - E (G->self)->origin));
				// ChangeYaw();
				bi::ChangeYaw ();
				// return FALSE;
				return 0.0f;
			}
			// self.th_melee();
			QCALLD (E (G->self)->th_melee);
			// VR_AGAI_AttackFinished(0.6 + random() * 0.4); // (vr_agrunt_ai_firerate)
			t0 = qbi::random () * 0.400000006f;
			qc::VR_AGAI_AttackFinished (game::self (), 0.600000024f + t0);
			// return TRUE;
			return G->TRUE_;
		}
		// return VR_AM_SpellTry(targ); // (out of reach: its spell, if its row has one: the death knight's fireballs)
		return qc::VR_AM_SpellTry (Ent (targ));
	}
	// traceline(self.origin + self.view_ofs, VR_AI_Origin(targ) + targ.view_ofs, self.vr_ai_gate > 0 ? MOVE_PORTALS : FALSE, self);
	v0 = E (G->self)->origin + E (G->self)->view_ofs;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
	v1 = QV (OFS_RETURN) + E (targ)->view_ofs;
	if (E (G->self)->vr_ai_gate > 0.0f)
	{
		ternary_77508 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	else
	{
		ternary_77508 = G->cVR_OffHand;
	}
	bi::traceline (v0, v1, ternary_77508, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;
		return 0.0f;
	}
	// float exposed = VR_AG_XOn(targ); // (vr_agrunt_aim_exposed: its muzzle's line to a part of you decides, not its eyes')
	exposed = qc::VR_AG_XOn (game::self (), Ent (targ));
	// if(trace_ent != targ)
	if (G->trace_ent.ofs () != targ)
	{
		// if((trace_ent.flags & FL_MONSTER) && trace_ent.health > 0 && trace_ent.enemy != self)
		t0 = (float)((int)E (G->trace_ent)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->trace_ent)->health > 0.0f;
		}
		if ((t0 && t1) && E (G->trace_ent)->enemy != G->self)
		{
			// VR_AG_FriendHold(self.origin + self.view_ofs, 0); // (a friend in its sight line: a step aside)
			qc::VR_AG_FriendHold (game::self (), E (G->self)->origin + E (G->self)->view_ofs, 0.0f);
			// return FALSE;
			return 0.0f;
		}
		// if(!exposed && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
		if (!exposed && !qc::VR_Lean_Clear (game::self (), Ent (targ)))
		{
			// return FALSE;
			return 0.0f;
		}
		// if(exposed && !VR_AG_Expose(TRUE))
	}
	t0 = exposed != 0.0f;
	if (QI (t0))
	{
		t0 = !qc::VR_AG_Expose (game::self (), G->TRUE_);
	}
	if (exposed && t0)
	{
		// vr_ag_xheld = vr_ag_xheld + 1; // (nothing of you its gun's line reaches: no shot into the cover)
		G->vr_ag_xheld = G->vr_ag_xheld + 1.0f;
		// return FALSE;
		return 0.0f;
	}
	// if(VR_AG_MinRange(self.vr_ag_wid) > 0 && d < VR_AG_MinRange(self.vr_ag_wid))
	if (d < qc::VR_AG_FireMin (G->self, E (G->self)->vr_ag_wid))
	{
		// return FALSE; // (backing off: VR_AG_Run)
		return 0.0f;
	}
	// if(self.vr_ag_prop && VR_AG_FriendHold(weaponmuzzle(self.vr_ag_prop), VR_AG_FriendSpread(self.vr_ag_wid)))
	t0 = E (G->self)->vr_ag_prop.bits ();
	if (QI (t0))
	{
		QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (QI (E (G->self)->vr_ag_prop.bits ()))));
		v0 = QV (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_FriendSpread (E (G->self)->vr_ag_wid);
		F (OFS_RETURN) = qc::VR_AG_FriendHold (game::self (), v0, F (OFS_RETURN));
	}
	if (t0 && F (OFS_RETURN))
	{
		// return FALSE; // (a friend in its line of fire: a step aside, VR_AG_Run)
		return 0.0f;
	}
	// if(explosive && blastSafe && self.vr_ag_prop &&
	t1 = E (G->self)->vr_ag_prop.bits ();
	t0 = (explosive && blastSafe) && t1;
	if (QI (t0))
	{
		// !VR_AG_BlastSafe(self.vr_ag_prop, normalize(VR_AI_Origin(targ) - weaponmuzzle(self.vr_ag_prop))))
		QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (targ)));
		v0 = QV (OFS_RETURN);
		QSETV (OFS_RETURN, qbi::normalize (v0 - qc::weaponmuzzle (Ent (QI (E (G->self)->vr_ag_prop.bits ())))));
		t1 = !qc::VR_AG_BlastSafe (game::self (), Ent (QI (E (G->self)->vr_ag_prop.bits ())), QV (OFS_RETURN));
	}
	if (t0 && t1)
	{
		// self.vr_ag_dodge_until = time + 0.5 + random() * 0.5;
		t0 = G->time + 0.5f;
		t1 = qbi::random () * 0.5f;
		t0 = t0 + t1;
		game::self ().set (&qfields::vr_ag_dodge_until, t0);
		// self.lefty = !self.lefty;
		game::self ().set (&qfields::lefty, !E (G->self)->lefty);
		// VR_AG_Log(sprintf("not clear to fire: it would burst %.0f from it (%s at %v)", vlen(vr_ag_blast_at - self.origin),
		F (OFS_RETURN) = qbi::vlen (G->vr_ag_blast_at - E (G->self)->origin);
		// trace_ent.classname, vr_ag_blast_at));
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::not_clear_to_fire_it_would, F (OFS_RETURN), E (G->trace_ent)->classname.bits (), G->vr_ag_blast_at)
		        .bits ())));
		// return FALSE;
		return 0.0f;
	}
	// float native = VR_AGR_NativeAlone(self); // (its own gun alone: its monster's chances and pauses, vr_armedrepl.qc)
	native = qc::VR_AGR_NativeAlone (G->self);
	// float chance = native ? VR_AGR_NativeChance(enemy_range) : VR_AG_Chance(self.vr_ag_wid, enemy_range);
	if (native != 0.0f)
	{
		t0 = qc::VR_AGR_NativeChance (game::self (), G->enemy_range);
		ternary_77512 = t0;
	}
	else
	{
		ternary_77512 = qc::VR_AG_Chance (E (G->self)->vr_ag_wid, G->enemy_range);
	}
	chance = ternary_77512;
	// if(!explosive && VR_AG_Ranges(self) && d < vr_ag_rmin)
	t0 = !explosive;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AG_Ranges (game::self (), G->self);
	}
	t1 = d < G->vr_ag_rmin;
	if ((t0 && F (OFS_RETURN)) && t1)
	{
		// chance = chance * (vr_ag_rthreat ? 0.3 : 0.5);
		if (G->vr_ag_rthreat != 0.0f)
		{
			ternary_77513 = 0.300000012f;
		}
		else
		{
			ternary_77513 = 0.5f;
		}
		chance = chance * ternary_77513;
	}
	// chance = chance * VR_AGAI_Aggression(); // (vr_agrunt_ai_aggression)
	chance = chance * qc::VR_AGAI_Aggression (game::self ());
	constexpr float back = 2.0f;
	if (E (G->self)->vr_ag_rush_quit > 0.0f && G->time < E (G->self)->vr_ag_rush_quit + back)
	{
		chance = 1.0f; // (its charge given up, you far enough again: back to its gun at once)
	}
	if (E (G->self)->vr_ag_away > 0.0f && (explosive != 0.0f || d >= G->vr_ag_rmin))
	{
		chance = 1.0f; // (its shove has pushed you off: far enough now)
	}
	// if(random() < chance)
	t0 = qbi::random () < chance;
	if (QI (t0))
	{
		// if(!native && VR_AM_GunCasts(self))
		if (!native && qc::VR_AM_GunCasts (G->self))
		{
			// VR_AGP_Cast(); // (its spell instead of a shot: his off hand's palm at you, the volley from it)
			qc::VR_AGP_Cast ();
			// VR_AGAI_AttackFinished(1 + random());
			qc::VR_AGAI_AttackFinished (game::self (), 1.0f + qbi::random ());
			// return TRUE;
			return G->TRUE_;
		}
		// self.th_missile();
		QCALLD (E (G->self)->th_missile);
		// if(native)
		if (native != 0.0f)
		{
			// VR_AGR_NativeFinished();
			qc::VR_AGR_NativeFinished (game::self ());
			// else
			// VR_AGAI_AttackFinished(1 + random()); // (vr_agrunt_ai_firerate)
		}
		else
		{
			qc::VR_AGAI_AttackFinished (game::self (), 1.0f + qbi::random ());
			// if(!(native && self.vr_ag_kind == VR_AM_ENFORCER) && random() < 0.3) // (the enforcer's CheckAttack: never)
		}
		t0 = native != 0.0f;
		if (QI (t0))
		{
			t0 = E (G->self)->vr_ag_kind == G->TRUE_;
		}
		if (!(native && t0) && qbi::random () < 0.300000012f)
		{
			// self.lefty = !self.lefty;
			game::self ().set (&qfields::lefty, !E (G->self)->lefty);
		}
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_armedgrunt.qc:3204
void VR_AG_Missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Missile);
	bool t0;
	// if(VR_AGR_NativeAlone(self))
	t0 = qc::VR_AGR_NativeAlone (G->self) != 0.0f;
	if (t0)
	{
		// VR_AGR_NativeAttack(); // (its own gun: its monster's own attack frames and shots, vr_armedrepl.qc)
		qc::VR_AGR_NativeAttack ();
		// return;
		return;
	}
	if (E (G->self)->vr_ag_away > 0.0f && qc::VR_AG_MinRange (E (G->self)->vr_ag_wid) > 0.0f)
	{
		// (its shove has pushed you off, far enough now: its gun is on you already, no more raising it while you come back)
		game::self ().set (&qfields::vr_ag_shots, 0.0f);
		qc::vr_ag_atk3 ();
		return;
	}
	// vr_ag_atk1();
	qc::vr_ag_atk1 ();
	// };
}

// vr_armedgrunt.qc:3212
void VR_AG_Melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Melee);
	// void() VR_AG_Melee = { VR_AGP_Attack(); }; // (punches, swings, the chainsaw's thrust: vr_armedgrunt_pose.qc)
	qc::VR_AGP_Attack ();
}

// vr_armedgrunt.qc:3216
float VR_AG_DamageScale (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DamageScale);
	float native, ternary, t0, t1;
	int ternary_77505;
	// float native = inflictor.vr_ag_native || (vr_agr_native_fire && inflictor == attacker) ||
	t0 = E (inflictor)->vr_ag_native;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = G->vr_agr_native_fire && (inflictor == attacker);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (attacker.vr_agr && attacker.vr_eshove_striking);
		t1 = E (attacker)->vr_agr;
		t1 = t1 && E (attacker)->vr_eshove_striking;
	}
	native = t0 || t1;
	// if((targ.flags & FL_CLIENT) && (attacker.flags & FL_MONSTER))
	t0 = (float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 && t1)
	{
		// vr_agr_pl_hits = vr_agr_pl_hits + 1; // (the tests: vr_armedrepl_test.qc; the armed ones' scale below)
		G->vr_agr_pl_hits = G->vr_agr_pl_hits + 1.0f;
		// vr_agr_pl_raw = vr_agr_pl_raw + damage;
		G->vr_agr_pl_raw = G->vr_agr_pl_raw + damage;
		// vr_agr_pl_dmg = vr_agr_pl_dmg + damage * ((attacker.vr_ag && !native) ? max(0, cvar_hget(cvarh_vr_agrunt_damage_scale)) : 1);
		t0 = E (attacker)->vr_ag;
		if (t0 && (!native))
		{
			t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_damage_scale));
			ternary = t0;
		}
		else
		{
			ternary = 1.0f;
		}
		G->vr_agr_pl_dmg = G->vr_agr_pl_dmg + (damage * ternary);
	}
	// if(native)
	if (native != 0.0f)
	{
		// return damage;
		return damage;
	}
	// if(attacker == targ && targ.vr_ag && targ.health > 0)
	t1 = E (targ)->vr_ag;
	if (((attacker == targ) && t1) && E (targ)->health > 0.0f)
	{
		// vr_ag_self_dmg = vr_ag_self_dmg + damage; // (the tests: its own blast)
		G->vr_ag_self_dmg = G->vr_ag_self_dmg + damage;
	}
	// if(attacker.vr_ag && (targ.flags & FL_MONSTER) && attacker != targ && targ.health > 0)
	t0 = E (attacker)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	t1 = attacker != targ;
	if ((t0 && t1) && E (targ)->health > 0.0f)
	{
		// vr_ag_ff_hits = vr_ag_ff_hits + 1; // (the tests: friendly fire)
		G->vr_ag_ff_hits = G->vr_ag_ff_hits + 1.0f;
		// vr_ag_ff_dmg = vr_ag_ff_dmg + damage;
		G->vr_ag_ff_dmg = G->vr_ag_ff_dmg + damage;
		// attacker.classname, attacker.vr_ag_prop ? attacker.vr_ag_prop.netname : "fists", targ.classname, damage,
		if (E (attacker)->vr_ag_prop)
		{
			ternary_77505 = E (E (attacker)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77505 = qstr::fists.id ();
			// vlen(targ.origin - attacker.origin), time - attacker.vr_ag_ff_last));
		}
		F (OFS_RETURN) = qbi::vlen (E (targ)->origin - E (attacker)->origin);
		qc::VR_AG_Log (Str (QI (
		    bi::sprintf (qstr::friendly_hit_s_s_s_on,
		                 E (attacker)->classname.bits (),
		                 ternary_77505,
		                 E (targ)->classname.bits (),
		                 damage,
		                 F (OFS_RETURN),
		                 G->time - E (attacker)->vr_ag_ff_last)
		        .bits ())));
	}
	// if(attacker.vr_ag && (targ.flags & FL_CLIENT) && attacker != targ)
	t0 = E (attacker)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (t0 && (attacker != targ))
	{
		// damage = damage * max(0, cvar_hget(cvarh_vr_agrunt_damage_scale));
		damage = damage * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_damage_scale));
		// vr_ag_player_dmg = vr_ag_player_dmg + damage;
		G->vr_ag_player_dmg = G->vr_ag_player_dmg + damage;
		// return damage;
		return damage;
	}
	// return damage;
	return damage;
}

// vr_armedgrunt.qc:3253
void VR_AG_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Hit);
	float near_, dis, ternary, t0, t1;
	int dvp;
	glm::vec3 g2;
	// if(inflictor != world)
	if (inflictor != G->world)
	{
		// targ.vr_ag_struck_at = time;
		targ.set (&qfields::vr_ag_struck_at, G->time);
	}
	// if(targ.vr_ag && targ.vr_ag_prop && targ.health > 0 && cvar_hget(cvarh_vr_agrunt_disarm) && !vr_agpar_now &&
	t0 = E (targ)->vr_ag;
	t1 = E (targ)->vr_ag_prop.bits ();
	t0 = (t0 && t1) && E (targ)->health > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
	}
	t0 = (t0 && F (OFS_RETURN)) && (!G->vr_agpar_now);
	// inflictor != attacker && inflictor != world && VR_AG_ThrowOnWeapon(targ, inflictor, attacker))
	t0 = t0 && (inflictor != attacker);
	t1 = inflictor != G->world;
	if ((t0 && t1) && qc::VR_AG_ThrowOnWeapon (targ, inflictor, attacker))
	{
		// return;
		return;
	}
	// if(!targ.vr_ag || !targ.vr_ag_prop || targ.health <= 0 || !cvar_hget(cvarh_vr_agrunt_disarm) || vr_agpar_now ||
	t0 = !E (targ)->vr_ag;
	if (!QI (t0))
	{
		t1 = QCPP_ENOT (E (targ)->vr_ag_prop);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
	}
	t0 = (t0 || t1) || G->vr_agpar_now;
	if (!QI (t0))
	{
		// take < VR_AG_DisarmDamage(targ) || inflictor == world || inflictor.classname == "vr_burn")
		t1 = take < qc::VR_AG_DisarmDamage (targ);
	}
	t0 = t0 || t1;
	t1 = inflictor == G->world;
	if ((t0 || t1) || (qc::VR_Hit_InflictorFlags (inflictor) & dmgf::noImpulse) != 0) // (sysdmg: was "vr_burn")
	{
		// return;
		return;
	}
	// VR_HitReact_Where(targ, inflictor, attacker);
	qc::VR_HitReact_Where (targ, inflictor, attacker);
	// if(vr_hr_at == (targ.absmin + targ.absmax) * 0.5 || hit_kind == QVR_HITKIND_SPLASH)
	t1 = G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	if (qveq (G->vr_hr_at, (E (targ)->absmin + E (targ)->absmax) * 0.5f) || t1)
	{
		// return; // (where it struck isn't known, or a blast's: its box's nearest point)
		return;
	}
	// if(targ.vr_ag_prop2 && !targ.vr_ag_tug_pl)
	t0 = E (targ)->vr_ag_prop2.bits ();
	if (QI (t0))
	{
		t1 = QCPP_ENOT (E (targ)->vr_ag_tug_pl);
	}
	if (t0 && t1)
	{
		// VR_AG_DrawnFrame(targ.vr_ag_prop2);
		qc::VR_AG_DrawnFrame (E (targ)->vr_ag_prop2);
		// vector g2 = vr_ag_df_o;
		g2 = G->vr_ag_df_o;
		// VR_AG_DrawnFrame(targ.vr_ag_prop);
		qc::VR_AG_DrawnFrame (E (targ)->vr_ag_prop);
		// if(vlen(vr_hr_at - g2) < vlen(vr_hr_at - vr_ag_df_o))
		t0 = qbi::vlen (G->vr_hr_at - g2);
		t0 = t0 < qbi::vlen (G->vr_hr_at - G->vr_ag_df_o);
		if (QI (t0))
		{
			// VR_AG_Swap(targ); // (nearer its other hand's weapon: that one's the one at stake)
			qc::VR_AG_Swap (targ);
		}
		// float near = VR_AG_BlowGap(targ, targ.vr_ag_prop, vr_hr_at);
	}
	near_ = qc::VR_AG_BlowGap (targ, E (targ)->vr_ag_prop, G->vr_hr_at);
	// if(cvar_hget(cvarh_vr_agrunt_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) != 0.0f;
	if (QI (t0))
	{
		// VR_AG_Log(sprintf("hit %g at %.1f from its gun hand (part %g)", take, near, vr_hr_part));
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::hit_g_at_1f_from_its, take, near_, G->vr_hr_part).bits ())));
	}
	// entity dvp = targ.vr_ag_prop;
	dvp = E (targ)->vr_ag_prop.ofs ();
	// float dis = near <= cvar_hget(cvarh_vr_agrunt_vol_blow);
	dis = near_ <= qbi::cvar_hget (G->cvarh_vr_agrunt_vol_blow) &&
	      !qc::VR_AGS_OnForearm (targ, E (targ)->vr_ag_prop, G->vr_hr_at, G->vr_hr_at, near_);
	// if(dis)
	if (dis != 0.0f)
	{
		// VR_AG_DisarmBy(targ, attacker, vr_hr_dir, 150, sprintf("a blow of %g on its gun hand", take));
		bi::sprintf (qstr::a_blow_of_g_on_its, take);
		qc::VR_AG_DisarmBy (targ, attacker, G->vr_hr_dir, 150.0f, Str (QI (F (OFS_RETURN))));
	}
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DV_Mark(dvp, vr_hr_at, dis ? VR_DV_DISARM : VR_DV_BODY, sprintf("blow %g, %.1f from its grip (part %g)", take, near,
		if (dis != 0.0f)
		{
			ternary = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			// vr_hr_part));
		}
		bi::sprintf (qstr::blow_g_1f_from_its_grip, take, near_, G->vr_hr_part);
		qc::VR_DV_Mark (Ent (dvp), G->vr_hr_at, ternary, Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_armedgrunt.qc:3329
void VR_AG_MaybeFlareGun (Ent g_, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_MaybeFlareGun);
	float t0, t1;
	int p;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// if(r >= cvar_hget(cvarh_vr_agrunt_flaregun) || !p || g.vr_ag_prop2 || p.vr_ag_native || g.vr_ag_wid == WID_FLAREGUN ||
	t0 = r >= qbi::cvar_hget (G->cvarh_vr_agrunt_flaregun);
	t0 = t0 || QCPP_ENOT (p);
	t0 = t0 || E (g_)->vr_ag_prop2.bits ();
	t1 = E (p)->vr_ag_native;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (g_)->vr_ag_wid == 30.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// g.vr_ag_main_wid > 0 || !VR_AM_Holds(g, VR_AG_CLASS_GUN))
		t1 = E (g_)->vr_ag_main_wid > 0.0f;
	}
	if ((t0 || t1) || !qc::VR_AM_Holds (g_, 2.0f))
	{
		// return;
		return;
	}
	// g.vr_ag_main_wid = g.vr_ag_wid;
	g_.set (&qfields::vr_ag_main_wid, E (g_)->vr_ag_wid);
	// g.vr_ag_main_wflags = g.vr_ag_wflags;
	g_.set (&qfields::vr_ag_main_wflags, E (g_)->vr_ag_wflags);
	// g.vr_ag_main_inst = p.weaponinst;
	g_.set (&qfields::vr_ag_main_inst, E (p)->weaponinst);
	// g.vr_ag_main_reserve = g.vr_ag_reserve;
	g_.set (&qfields::vr_ag_main_reserve, E (g_)->vr_ag_reserve);
	// p.weaponinst = world;
	Ent (p).set (&qfields::weaponinst, G->world);
	// remove(p);
	bi::remove (Ent (p));
	// g.vr_ag_prop = world;
	g_.set (&qfields::vr_ag_prop, G->world);
	// VR_AG_Arm(g, WID_FLAREGUN, 0, world);
	qc::VR_AG_Arm (g_, 30.0f, 0.0f, G->world);
	// g.vr_ag_reserve = 0;
	g_.set (&qfields::vr_ag_reserve, 0.0f);
	// VR_AG_Log(sprintf("a flare gun first, its %s stowed", WeaponIdToWeaponName(g.vr_ag_main_wid)));
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (g_)->vr_ag_main_wid).id ();
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::a_flare_gun_first_its_s, F (OFS_RETURN)).bits ())));
	// };
}

// vr_armedgrunt.qc:3350
void VR_AG_DrawMain (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DrawMain);
	float wid, t0;
	int ternary, ternary_77502, t1;
	// if(g.vr_ag_main_wid <= 0 || g.vr_ag_prop || g.health <= 0)
	t1 = E (g_)->vr_ag_prop.ofs ();
	t0 = (E (g_)->vr_ag_main_wid <= 0.0f) || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (g_)->health <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// float wid = g.vr_ag_main_wid;
	wid = E (g_)->vr_ag_main_wid;
	// g.vr_ag_main_wid = 0;
	g_.set (&qfields::vr_ag_main_wid, 0.0f);
	// VR_AG_Arm(g, wid, g.vr_ag_main_wflags, g.vr_ag_main_inst.classname == "weapon_inst" ? g.vr_ag_main_inst : world); // (an older save's freed record: none, embedb
	if (QCPP_SEQ (E (E (g_)->vr_ag_main_inst)->classname, qstr::weapon_inst))
	{
		ternary = E (g_)->vr_ag_main_inst.ofs ();
	}
	else
	{
		ternary = G->world.ofs ();
	}
	qc::VR_AG_Arm (g_, wid, E (g_)->vr_ag_main_wflags, Ent (ternary));
	// g.vr_ag_reserve = g.vr_ag_main_reserve;
	g_.set (&qfields::vr_ag_reserve, E (g_)->vr_ag_main_reserve);
	// g.vr_ag_main_inst = world;
	g_.set (&qfields::vr_ag_main_inst, G->world);
	// g.vr_ag_main_reserve = 0;
	g_.set (&qfields::vr_ag_main_reserve, 0.0f);
	// vr_ag_flare_draws = vr_ag_flare_draws + 1;
	G->vr_ag_flare_draws = G->vr_ag_flare_draws + 1.0f;
	// sound(g, CHAN_WEAPON, "weapons/lock4.wav", 0.7, ATTN_NORM);
	qc::sound (g_, G->TRUE_, qstr::weapons_lock4_wav, 0.699999988f, G->TRUE_);
	// VR_AG_Log(sprintf("its flare gun gone: takes its %s (%g in reserve)", g.vr_ag_prop ? g.vr_ag_prop.netname : "fists",
	if (E (g_)->vr_ag_prop)
	{
		ternary_77502 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77502 = qstr::fists.id ();
		// g.vr_ag_reserve));
	}
	qc::VR_AG_Log (
	    Str (QI (bi::sprintf (qstr::its_flare_gun_gone_takes_its, ternary_77502, E (g_)->vr_ag_reserve).bits ())));
	// };
}

// vr_armedgrunt.qc:3369
void VR_AG_DropMain (Ent g_, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_DropMain);
	float wid;
	int inst, ternary;
	glm::vec3 v0, v1, v2;
	// if(g.vr_ag_main_wid <= 0)
	if (E (g_)->vr_ag_main_wid <= 0.0f)
	{
		// return;
		return;
	}
	// float wid = g.vr_ag_main_wid;
	wid = E (g_)->vr_ag_main_wid;
	// g.vr_ag_main_wid = 0;
	g_.set (&qfields::vr_ag_main_wid, 0.0f);
	// VR_AG_Pocket(g, wid, g.vr_ag_main_wflags, g.vr_ag_main_reserve); // (its spare rounds: its backpack's)
	qc::VR_AG_Pocket (g_, wid, E (g_)->vr_ag_main_wflags, E (g_)->vr_ag_main_reserve);
	// g.vr_ag_main_reserve = 0;
	g_.set (&qfields::vr_ag_main_reserve, 0.0f);
	// entity inst = g.vr_ag_main_inst.classname == "weapon_inst" ? g.vr_ag_main_inst : WeaponInst_New(VR_AG_ClipSize(wid)); // (embedbay)
	if (QCPP_SEQ (E (E (g_)->vr_ag_main_inst)->classname, qstr::weapon_inst))
	{
		ternary = E (g_)->vr_ag_main_inst.ofs ();
	}
	else
	{
		ternary = qc::WeaponInst_New (qc::VR_AG_ClipSize (wid)).ofs ();
	}
	inst = ternary;
	// g.vr_ag_main_inst = world;
	g_.set (&qfields::vr_ag_main_inst, G->world);
	// VR_EnemyHeld_Scenery(CreateThrownWeapon(g, wid, g.vr_ag_main_wflags, inst, g.origin + '0 0 12', randomVec(180), vel,
	v0 = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 12.0f);
	// randomVec(90), FALSE /* disappear on hit ./, FALSE /* deal damage ./, WeaponIdToThrowDamage(wid))); // (as it dies)
	v1 = qc::randomVec (180.0f);
	v2 = qc::randomVec (90.0f);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (wid);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	qc::VR_EnemyHeld_Scenery (
	    Ent (QI (QCALLF (qc::CreateThrownWeapon, g_, wid, E (g_)->vr_ag_main_wflags, inst, v0, v1, vel, v2))));
	// VR_AG_Log(sprintf("its stowed %s dropped", WeaponIdToWeaponName(wid)));
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (wid).id ();
	qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::its_stowed_s_dropped, F (OFS_RETURN)).bits ())));
	// };
}

// vr_armedgrunt.qc:3389
float VR_AG_SoldierDrop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_SoldierDrop);
	float t0;
	// if(!self.vr_ag)
	if (!QI (self->vr_ag))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_WP_Packless(self))
	t0 = qc::VR_WP_Packless (self) != 0.0f;
	if (QI (t0))
	{
		if (const armed::OgreVariant* const ogre = armed::ogreVariant (self->vr_hum_variant))
		{
			// (AD's hammer, mace and cleaver ogres: their rockets, though no backpack is seen on them)
			self.set (&qfields::ammo_rockets, ogre->rockets);
			qc::DropBackpack (self);
		}
		// return TRUE; // (melee-only or unarmed: no pack, no loot)
		return G->TRUE_;
	}
	// VR_AG_Pocket(self, self.vr_ag_wid, self.vr_ag_wflags, self.vr_ag_reserve);
	qc::VR_AG_Pocket (self, self->vr_ag_wid, self->vr_ag_wflags, self->vr_ag_reserve);
	// self.vr_ag_reserve = 0;
	self.set (&qfields::vr_ag_reserve, 0.0f);
	// if(self.vr_ag_prop2)
	if (self->vr_ag_prop2)
	{
		// VR_AG_Pocket(self, self.vr_ag_wid2, self.vr_ag_wflags2, self.vr_ag_reserve2);
		qc::VR_AG_Pocket (self, self->vr_ag_wid2, self->vr_ag_wflags2, self->vr_ag_reserve2);
	}
	// self.vr_ag_reserve2 = 0;
	self.set (&qfields::vr_ag_reserve2, 0.0f);
	// if(self.vr_ag_main_wid > 0)
	if (self->vr_ag_main_wid > 0.0f)
	{
		// VR_AG_Pocket(self, self.vr_ag_main_wid, self.vr_ag_main_wflags, self.vr_ag_main_reserve);
		qc::VR_AG_Pocket (self, self->vr_ag_main_wid, self->vr_ag_main_wflags, self->vr_ag_main_reserve);
		// self.vr_ag_main_reserve = 0;
		self.set (&qfields::vr_ag_main_reserve, 0.0f);
	}
	// self.vr_ag_pocket_wid = 0;
	self.set (&qfields::vr_ag_pocket_wid, 0.0f);
	// self.vr_ag_pocket_n = 0;
	self.set (&qfields::vr_ag_pocket_n, 0.0f);
	// if(!Backpack_HasAmmo(self))
	t0 = qc::Backpack_HasAmmo (self);
	if (!QI (t0))
	{
		// VR_AM_Row(self.vr_ag_kind);
		qc::VR_AM_Row (self->vr_ag_kind);
		// VR_AmmoUtil_SetAmmoCountByAmmoId(self, vr_am_loot_aid, vr_am_loot_n);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (self, G->vr_am_loot_aid, G->vr_am_loot_n);
	}
	// if(VR_WP_DeathLoot())
	t0 = qc::VR_WP_DeathLoot (self) != 0.0f;
	if (QI (t0))
	{
		// return TRUE; // (it wears its backpack, or lost it: no other dropped; vr_wornpack.qc)
		return G->TRUE_;
	}
	// DropBackpack();
	qc::DropBackpack (self);
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:3434
float VR_AG_Dying ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Dying);
	const Ent self = game::self ();
	float t0, t1;
	int ternary;
	glm::vec3 v0;
	// if(!self.vr_ag)
	if (!QI (self->vr_ag))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(damage_attacker == self)
	if (G->damage_attacker == G->self)
	{
		// vr_ag_self_kills = vr_ag_self_kills + 1; // (the tests)
		G->vr_ag_self_kills = G->vr_ag_self_kills + 1.0f;
		// VR_AG_Log(sprintf("killed by its own %s", self.vr_ag_prop ? self.vr_ag_prop.netname : "weapon"));
		if (self->vr_ag_prop)
		{
			ternary = E (self->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary = qstr::weapon.id ();
		}
		qc::VR_AG_Log (Str (QI (bi::sprintf (qstr::killed_by_its_own_s, ternary).bits ())));
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// deathgun: an ordinary death holds its weapon a while (vr_armedgrunt_deathgun.cpp); its other, if two, drops now
	if (qc::VR_AG_DeathGunBegin (self))
	{
		if (self->vr_ag_prop2)
		{
			qc::VR_AG_Swap (self); // (its other into the first slot: dropped; the held one settles back into it)
			v0 = (G->v_forward * 25.0f) + (G->v_right * 20.0f);
			t0 = qc::crandom () * 15.0f;
			qc::VR_EnemyHeld_Scenery (Ent (
			    QI (qc::VR_AG_DropHeld (G->self, (v0 + (G->v_right * t0)) + glm::vec3 (0.0f, 0.0f, 70.0f)).bits ())));
			bi::makevectors (self->angles);
		}
	}
	else
	{
		// VR_EnemyHeld_Scenery(VR_AG_DropHeld(self, v_forward * 25 - v_right * 20 + v_right * (crandom() * 15) + '0 0 70'));
		v0 = (G->v_forward * 25.0f) - (G->v_right * 20.0f);
		t0 = qc::crandom () * 15.0f;
		qc::VR_EnemyHeld_Scenery (
		    Ent (QI (qc::VR_AG_DropHeld (G->self, (v0 + (G->v_right * t0)) + glm::vec3 (0.0f, 0.0f, 70.0f)).bits ())));
		// VR_EnemyHeld_Scenery(VR_AG_DropHeld(self, v_forward * 25 + v_right * 20 + v_right * (crandom() * 15) + '0 0 70')); // (its other, if two)
		v0 = (G->v_forward * 25.0f) + (G->v_right * 20.0f);
		t0 = qc::crandom () * 15.0f;
		qc::VR_EnemyHeld_Scenery (
		    Ent (QI (qc::VR_AG_DropHeld (G->self, (v0 + (G->v_right * t0)) + glm::vec3 (0.0f, 0.0f, 70.0f)).bits ())));
	}
	// VR_AG_DropMain(self, v_forward * 15 + v_right * (crandom() * 25) + '0 0 60'); // (its own, stowed behind a flare gun)
	v0 = G->v_forward * 15.0f;
	t0 = qc::crandom () * 25.0f;
	qc::VR_AG_DropMain (G->self, (v0 + (G->v_right * t0)) + glm::vec3 (0.0f, 0.0f, 60.0f));
	// if(VR_AM_KnightBody(self.vr_ag_kind) || self.vr_ag_kind == VR_AM_DKNIGHT)
	t0 = qc::VR_AM_KnightBody (self->vr_ag_kind);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = self->vr_ag_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// VR_AG_SoldierDrop(); // (their deaths drop no loot of their own: what's left of its rounds into the pack it wears)
		qc::VR_AG_SoldierDrop (self);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt.qc:3455
void VR_AG_Die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Die);
	// void() VR_AG_Die = { army_die(); }; // (a save from before: its th_die)
	qc::army_die ();
}

/*QUAKED monster_vr_grunt (1 0 0) (-16 -16 -24) (16 16 40) Ambush
An armed grunt (experimental): a grunt holding one of your weapons. "weapon": its weapon (WID_*: 2 axe, 4 shotgun,
5 super shotgun, 6 nailgun, 7 super nailgun, 8 grenade launcher, 10 rocket launcher, 11 thunderbolt, 13 sword,
14 chainsaw, 15 grunt's rifle, 16 laser rifle, 17 crowbar; with Arcane Dimensions' data 20 AD rocket launcher, 21 AD
grenade launcher, 22 plasma rifle, 23 defender's shotgun, 25 centurion's plasma gun, 26 flamethrower, 27 poison sprayer,
28 crossbow, 101 Shadow Axe, 102 Widowmaker, 103 Plasma Gun, 107 drill (any campaign), 108 and 109 Dwell's
Rotary Shotgun and Crystal Lance (with Dwell's data), 111..116 AD's swords, hammer and mace, 118 Dark Prince's
sword, 119 justice knight's, 120 judicator's; with Rogue's data 117 Phantom sword; any campaign 104 the death knight's
sword (13 with its secondary flag); -1 its fists; 0 or unset: one from
the pool). "weaponflags": that weapon's flags. "weapon2", "weaponflags2": a second weapon in its left hand (both
one-handed: 2 axe, 13 sword, 17 crowbar, 101 Shadow Axe, 111..114 and 117..120 AD's swords; two guns not too big; a gun
and a one-handed blade, fought as the replacements' gun and axe; else one weapon).
*/
// vr_armedgrunt.qc:3469
void monster_vr_grunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_vr_grunt);
	// void() monster_vr_grunt = { VR_AM_Spawn(VR_AM_GRUNT); };
	qc::VR_AM_Spawn (G->cVR_OffHand);
}

/*QUAKED monster_vr_enforcer (1 0 0) (-16 -16 -24) (16 16 40) Ambush
An armed enforcer (experimental): an enforcer holding one of your weapons (its laser rifle's place). "weapon": its weapon
(as monster_vr_grunt's: WID_*, -1 its fists, 0 or unset: one from the pool). "weaponflags": that weapon's flags.
"weapon2", "weaponflags2": a second one-handed weapon in its left hand (as monster_vr_grunt's).
*/
// vr_armedgrunt.qc:3476
void monster_vr_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_vr_enforcer);
	// void() monster_vr_enforcer = { VR_AM_Spawn(VR_AM_ENFORCER); };
	F (OFS_PARM0) = qk::VR_AM_ENFORCER;
	QCPP_CALL (657255, 1, qct::VR_AM_Spawn);
}

/*QUAKED monster_vr_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush
An armed knight: a knight holding one of your weapons as the armed humanoids hold theirs (his own sword's
place). "weapon": its weapon (as monster_vr_grunt's: WID_*, any class; 13 the sword, the default; -1 its fists).
"weaponflags": that weapon's flags. "weapon2", "weaponflags2": a second one-handed weapon in its left hand (as
monster_vr_grunt's).
*/
// vr_armedgrunt.qc:3485
void monster_vr_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_vr_knight);
	// if(!self.weapon)
	if (!QI (E (G->self)->weapon))
	{
		// self.weapon = WID_SWORD; // (his own: the sword; not the pool's)
		game::self ().set (&qfields::weapon, 13.0f);
	}
	// VR_AM_Spawn(VR_AM_KNIGHT);
	qc::VR_AM_Spawn (qk::VR_AM_KNIGHT);
	// };
}

/*QUAKED monster_vr_dguard (1 0 0) (-16 -16 -24) (16 16 40) Ambush
An armed death guard (Arcane Dimensions' data needed; without it an armed knight): AD's death guard in its own look holding
a weapon as the armed humanoids hold theirs, a knight to the game. "weapon": its weapon (unset: the Death Guard's Sword; any
weapon; -1 its fists). "weaponflags": that weapon's flags. "weapon2", "weaponflags2": a second one in its left hand.
*/
// vr_armedgrunt.qc:3499
void monster_vr_dguard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_vr_dguard);
	// if(!self.weapon)
	if (!QI (E (G->self)->weapon))
	{
		// self.weapon = WID_SWORD; // (his own: the Death Guard's Sword)
		game::self ().set (&qfields::weapon, 13.0f);
		// self.weaponflags = VR_ADMelee_Flags(VR_ADMELEE_DGUARD);
		F (OFS_RETURN) = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_DGUARD);
		game::self ().set (&qfields::weaponflags, F (OFS_RETURN));
	}
	// VR_AM_Spawn(VR_AM_DGUARD);
	qc::VR_AM_Spawn (qk::VR_AM_DGUARD);
	// };
}

/*QUAKED monster_vr_dcrossbow (1 0 0) (-16 -16 -24) (16 16 40) Ambush
An armed crossbow knight (Arcane Dimensions' data needed; without it an armed knight): AD's crossbow knight in its own look
holding a weapon as the armed humanoids hold theirs, a knight to the game. "weapon": its weapon (unset: the Crossbow
Knight's Crossbow; any weapon; -1 its fists). "weaponflags", "weapon2", "weaponflags2" as monster_vr_dguard's.
*/
// vr_armedgrunt.qc:3514
void monster_vr_dcrossbow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_vr_dcrossbow);
	// if(!self.weapon)
	if (!QI (E (G->self)->weapon))
	{
		// self.weapon = WID_ADCROSSBOW; // (his own)
		game::self ().set (&qfields::weapon, 28.0f);
	}
	// VR_AM_Spawn(VR_AM_DCROSSBOW);
	qc::VR_AM_Spawn (qk::VR_AM_DCROSSBOW);
	// };
}

/*QUAKED monster_vr_hknight (1 0 0) (-16 -16 -24) (16 16 40) Ambush
An armed death knight: a hell knight holding a weapon as the armed humanoids hold theirs (his own sword's
place); at range he still casts his fireball volley while he holds a melee weapon or none.
"weapon": its weapon (13 the sword, the default; any weapon: 2 the axe, 3 the shotgun, ...; -1 its fists). "weapon2": a
second one in its left hand.
*/
// vr_armedgrunt.qc:3529
void monster_vr_hknight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_vr_hknight);
	// if(!self.weapon)
	if (!QI (E (G->self)->weapon))
	{
		// self.weapon = WID_SWORD; // (his own: the sword; not the pool's)
		game::self ().set (&qfields::weapon, 13.0f);
	}
	// VR_AM_Spawn(VR_AM_DKNIGHT);
	qc::VR_AM_Spawn (G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED monster_vr_ogre (1 0 0) (-32 -32 -24) (32 32 64) Ambush
An armed ogre: an ogre with its chainsaw in its right hand alone and any other weapon in its left.
"weapon": its weapon (14 the chainsaw, the default; 107 the drill; any weapon as monster_vr_grunt's; -1 its fists).
"weapon2": its left hand's (unset with the default: its own grenade launcher; any weapon beside the chainsaw or the
drill; -1 none). "weaponflags", "weaponflags2" as monster_vr_grunt's.
*/
// vr_armedgrunt.qc:3540
void monster_vr_ogre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_vr_ogre);
	const Ent self = game::self ();
	const bool own = self->weapon == 0.0f && self->weapon2 == 0.0f;
	if (self->weapon == 0.0f)
	{
		self.set (&qfields::weapon, armed::chainsaw);
	}
	if (own)
	{
		self.set (&qfields::weapon2, armed::grenadeLauncher);
	}
	qc::VR_AM_Spawn (armed::ogre);
	if (own)
	{
		qc::VR_AM_OgreOwn (self);
	}
}

// Armed ogre g's launcher made its own: it fires id's ogre's grenades, as many as it likes (VR_AGR_NativeShot).
void VR_AM_OgreOwn (Ent g_)
{
	for (const Ent p : {Ent (E (g_)->vr_ag_prop), Ent (E (g_)->vr_ag_prop2)})
	{
		if (p && E (p)->weapon == armed::grenadeLauncher)
		{
			p.set (&qfields::vr_ag_native, 1.0f);
		}
	}
}

// vr_armedgrunt.qc:3542
void VR_AM_Spawn (float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_Spawn);
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float want, flags, want2, flags2, pooled, w1, f1, tries, c2, t0;
	int inst, mdl;
	glm::vec3 mn, mx;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// kind = VR_AM_Resolve(kind); // (AD's armed knights without AD's data: the knight)
	kind = qc::VR_AM_Resolve (kind);
	// self.vr_ag_kind = kind;
	game::self ().set (&qfields::vr_ag_kind, kind);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// float want = self.weapon;
	want = E (G->self)->weapon;
	// float flags = self.weaponflags;
	flags = E (G->self)->weaponflags;
	// float want2 = self.weapon2; // (its left hand's: "weapon2", "weaponflags2"; one-handed both, VR_AG_OneHanded)
	want2 = E (G->self)->weapon2;
	// float flags2 = self.weaponflags2;
	flags2 = E (G->self)->weaponflags2;
	// self.weapon = 0;
	game::self ().set (&qfields::weapon, 0.0f);
	// self.weaponflags = 0;
	game::self ().set (&qfields::weaponflags, 0.0f);
	// self.weapon2 = 0;
	game::self ().set (&qfields::weapon2, 0.0f);
	// self.weaponflags2 = 0;
	game::self ().set (&qfields::weaponflags2, 0.0f);
	// float pooled = want == 0;
	pooled = want == 0.0f;
	// if(want == 0)
	if (want == 0.0f)
	{
		// want = VR_AG_PickWeapon();
		want = qc::VR_AG_PickWeapon ();
		// flags = 0;
		flags = 0.0f;
	}
	// if(want2 == 0 && pooled && random() < cvar_hget(cvarh_vr_agrunt_dual_chance) && VR_AG_Decode(want) &&
	t0 = (want2 == 0.0f) && pooled;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::random ();
		t1 = F (OFS_RETURN);
		t1 = t1 < qbi::cvar_hget (G->cvarh_vr_agrunt_dual_chance);
	}
	t0 = (t0 && t1) && qc::VR_AG_Decode (want);
	if (QI (t0))
	{
		// VR_AG_Pairable(vr_ag_dec_wid, vr_ag_dec_flags))
		F (OFS_RETURN) = qc::VR_AG_Pairable (G->vr_ag_dec_wid, G->vr_ag_dec_flags);
	}
	if (t0 && F (OFS_RETURN))
	{
		// float w1 = vr_ag_dec_wid;
		w1 = G->vr_ag_dec_wid;
		// float f1 = vr_ag_dec_flags;
		f1 = G->vr_ag_dec_flags;
		// for(tries = 0; tries < 12 && want2 == 0; tries++)
		tries = 0.0f;
		for (;;)
		{
			frame.loop ();
			t1 = want2 == 0.0f;
			if (!((tries < 12.0f) && t1))
				break;
			// float c2 = VR_AG_PickWeapon();
			c2 = qc::VR_AG_PickWeapon ();
			// if(c2 > 0 && VR_AG_Decode(c2) && VR_AG_Pairs(w1, f1, vr_ag_dec_wid, vr_ag_dec_flags))
			t0 = c2 > 0.0f && qc::VR_AG_Decode (c2);
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_AG_Pairs (w1, f1, G->vr_ag_dec_wid, G->vr_ag_dec_flags);
			}
			if (t0 && F (OFS_RETURN))
			{
				// want2 = c2;
				want2 = c2;
			}
			// }
			tries = tries + 1.0f;
		}
	}
	// entity inst = world;
	inst = G->world.ofs ();
	// self.vr_ag_code = want;
	game::self ().set (&qfields::vr_ag_code, want);
	// if(want > 0)
	if (want > 0.0f)
	{
		// if(!VR_AG_Decode(want))
		t0 = qc::VR_AG_Decode (want);
		if (!QI (t0))
		{
			// dprint(sprintf("armed monster: weapon %g can't be held here: its fists\n", want));
			bi::dprint (bi::sprintf (qstr::armed_monster_weapon_g_can_t, want));
			// want = -1;
			want = -1.0f;
			// else
			// want = vr_ag_dec_wid;
		}
		else
		{
			want = G->vr_ag_dec_wid;
			// flags = flags | vr_ag_dec_flags;
			flags = (float)((int)flags | (int)G->vr_ag_dec_flags);
			// if(vr_ag_dec_up)
			if (G->vr_ag_dec_up != 0.0f)
			{
				// inst = WeaponInst_New(0);
				inst = qc::WeaponInst_New (0.0f).ofs ();
				// inst.wi_adup = vr_ag_dec_up;
				qc::VR_AG_DecodedInst (Ent (inst));
				// inst.wi_clip = VR_AG_ClipOf(want, inst);
				F (OFS_RETURN) = qc::VR_AG_ClipOf (game::self (), want, Ent (inst));
				Ent (inst).set (&qfields::wi_clip, F (OFS_RETURN));
			}
			// if(!VR_OtherFlags() && !self.vr_agr)
		}
	}
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = !E (G->self)->vr_agr;
	}
	if (t0 && t1)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & (SPAWNFLAG_TRIGGER_SPAWN | SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE));
		t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)49152.0f);
		t1 = QF (QCPP_ADDRESS (G->self, fld::spawnflags, 657406));
		QCPP_STOREP (QI (t1), QI (t0));
	}
	// if(want > 0 && !VR_AM_Holds(self, VR_AG_Class(want)))
	t0 = want > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AG_Class (want);
		t1 = !qc::VR_AM_Holds (G->self, F (OFS_RETURN));
	}
	if (t0 && t1)
	{
		// want = -1; // (not a weapon its row holds: its fists)
		want = -1.0f;
	}
	// VR_AM_Row(kind);
	qc::VR_AM_Row (kind);
	// string mdl = vr_am_model;
	mdl = G->vr_am_model.id ();
	// self.classname = vr_am_classname;
	game::self ().set (&qfields::classname, G->vr_am_classname);
	// vr_am_spawning = 1; // (its monster's own spawn: never replaced again, VR_AGR_Replace)
	G->vr_am_spawning = 1.0f;
	// vr_am_spawn();
	QCALLD (G->vr_am_spawn);
	// vr_am_spawning = 0;
	G->vr_am_spawning = 0.0f;
	// precache_model(mdl);
	bi::precache_model (Str (mdl));
	// (adhead: an armed AD knight's own head, its gibbing's and decapitation's: VR_AM_HeadOf)
	if (QCPP_SNE (qc::VR_AM_RowHead (kind), qstr::empty))
	{
		bi::precache_model (qc::VR_AM_RowHead (kind));
	}
	// precache_sound("weapons/lock4.wav");
	bi::precache_sound (qstr::weapons_lock4_wav);
	// precache_sound("weapons/pkup.wav");
	bi::precache_sound (qstr::weapons_pkup_wav);
	// precache_sound("weapons/ax1.wav");
	bi::precache_sound (qstr::weapons_ax1_wav);
	// precache_sound("weapons/tink1.wav");
	bi::precache_sound (qstr::weapons_tink1_wav);
	// VR_AG_PlayPrecache(); // (its headbutt, its disarms' clatters: vr_armedgrunt_play.qc)
	qc::VR_AG_PlayPrecache ();
	// vector mn = self.mins;
	mn = E (G->self)->mins;
	// vector mx = self.maxs;
	mx = E (G->self)->maxs;
	// if(self.MG_deferred)
	if (E (G->self)->MG_deferred != 0.0f)
	{
		// self.MG_monster_model = mdl; // (a map's monster waiting for its trigger, unseen: its model when it comes)
		game::self ().set (&qfields::MG_monster_model, game::Str (mdl));
		// else
		// setmodel(self, mdl);
	}
	else
	{
		bi::setmodel (G->self, Str (mdl));
		// setsize(self, mn, mx); // (its monster's own box)
		bi::setsize (G->self, mn, mx);
		// self.vr_ag = 1;
	}
	game::self ().set (&qfields::vr_ag, 1.0f);
	// self.vr_ag_kind = kind;
	game::self ().set (&qfields::vr_ag_kind, kind);
	// self.th_run = vr_ag_hunt; // (its run; first the taunt, vr_agrunt_taunt)
	game::self ().set (&qfields::th_run, G->vr_ag_hunt);
	// self.th_missile = VR_AG_Missile;
	game::self ().set (&qfields::th_missile, G->VR_AG_Missile);
	// self.th_melee = VR_AG_Melee;
	game::self ().set (&qfields::th_melee, G->VR_AG_Melee);
	// vr_ag_arm_rolled = (pooled && want2 == 0); // (a flare gun too: one from the pool, one weapon)
	G->vr_ag_arm_rolled = pooled && (want2 == 0.0f);
	// vr_ag_arm_roll = random();
	G->vr_ag_arm_roll = qbi::random ();
	// (altammo: its weapons loaded with their alternative ammo by the skill's or the wave's chance, or the toolgun's)
	qc::VR_AG_AltAmmoRoll (G->self, want, &flags, Ent (inst), want2, &flags2);
	// VR_AM_ArmAll(want, flags, inst, want2, flags2);
	qc::VR_AM_ArmAll (want, flags, Ent (inst), want2, flags2);
	// self.vr_ag_born_ranged = VR_WP_CarriesRanged(self); // (whoever arms it: the toolgun, a wave, a map's "weapon")
	F (OFS_RETURN) = qc::VR_WP_CarriesRanged (G->self);
	game::self ().set (&qfields::vr_ag_born_ranged, F (OFS_RETURN));
	// VR_AgArmor_Spawn(self); // (its armour by the skill: vr_agarmor.qc)
	qc::VR_AgArmor_Spawn (G->self);
	// VR_WP_Spawn(self);      // (its backpack on its back if it carries a ranged weapon: vr_wornpack.qc)
	qc::VR_WP_Spawn (G->self);
	// VR_HUM_Look(self);      // (its recolour by what it holds: vr_humrepl.qc)
	qc::VR_HUM_Look (G->self);
	// VR_Attr_Spawned(self);  // (a map's attributes; Hard and Nightmare's elites: vr_attrs.qc)
	qc::VR_Attr_Spawned (G->self);
	// };
}

// vr_armedgrunt.qc:3657
void VR_AM_ArmAll (float want, float flags, Ent inst, float want2, float flags2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AM_ArmAll);
	float ternary;
	int inst2, ternary_77506, ternary_77507, ternary_77508, t0;
	// VR_AG_PocketClear(self); // (its pockets: empty)
	qc::VR_AG_PocketClear (G->self);
	// VR_AG_Arm(self, want, flags, inst);
	qc::VR_AG_Arm (G->self, want, flags, inst);
	// self.vr_ag_wid2 = -1;
	game::self ().set (&qfields::vr_ag_wid2, -1.0f);
	// if(want2 > 0 && VR_AG_Decode(want2) && VR_AM_Holds(self, VR_AG_Class(vr_ag_dec_wid)))
	t0 = QI (want2 > 0.0f);
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_AG_Decode (want2);
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_AG_Class (G->vr_ag_dec_wid);
		F (OFS_RETURN) = qc::VR_AM_Holds (G->self, F (OFS_RETURN));
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// entity inst2 = world;
		inst2 = G->world.ofs ();
		// if(vr_ag_dec_up)
		if (G->vr_ag_dec_up != 0.0f)
		{
			// inst2 = WeaponInst_New(0);
			inst2 = qc::WeaponInst_New (0.0f).ofs ();
			// inst2.wi_adup = vr_ag_dec_up;
			qc::VR_AG_DecodedInst (Ent (inst2));
			// inst2.wi_clip = VR_AG_ClipOf(vr_ag_dec_wid, inst2); // (the Plasma Gun's, the Widowmaker's: full)
			F (OFS_RETURN) = qc::VR_AG_ClipOf (game::self (), G->vr_ag_dec_wid, Ent (inst2));
			Ent (inst2).set (&qfields::wi_clip, F (OFS_RETURN));
		}
		// if(self.vr_ag_prop && VR_AG_DualGun(self.vr_ag_wid, self.vr_ag_wflags) &&
		t0 = E (G->self)->vr_ag_prop.ofs ();
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_AG_DualGun (E (G->self)->vr_ag_wid, E (G->self)->vr_ag_wflags);
		}
		t0 = QI (QF (t0) && F (OFS_RETURN));
		if (t0)
		{
			// VR_AG_OneHanded(vr_ag_dec_wid, flags2 | vr_ag_dec_flags))
			F (OFS_RETURN) = qc::VR_AG_OneHanded (G->vr_ag_dec_wid, (float)((int)flags2 | (int)G->vr_ag_dec_flags));
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// self.vr_ag_gunaxe = 1;
			game::self ().set (&qfields::vr_ag_gunaxe, 1.0f);
		}
		// if(!VR_AG_ArmLeft(self, vr_ag_dec_wid, flags2 | vr_ag_dec_flags, inst2))
		t0 = QI (qc::VR_AG_ArmLeft (G->self, G->vr_ag_dec_wid, (float)((int)flags2 | (int)G->vr_ag_dec_flags), Ent (inst2)));
		if (!t0)
		{
			// dprint(sprintf("armed monster: weapon2 %g with weapon %g: not a pair (VR_AG_Pairs), one weapon\n", want2, want));
			bi::dprint (bi::sprintf (qstr::armed_monster_weapon2_g_with_weapon, want2, want));
		}
		// VR_AGP_Spawn(self); // (its fists' pose sender)
	}
	qc::VR_AGP_Spawn (G->self);
	// VR_AGR_MaybeBayonet(self); // (a bayonet on its gun by the skill's chance: vr_armedrepl.qc, agbayonet)
	qc::VR_AGR_MaybeBayonet (G->self);
	// self.vr_ag_reserve = self.vr_ag_prop ? VR_AG_SpawnReserve(self.vr_ag_wid, self.vr_ag_prop.weaponinst) : 0;
	if (E (G->self)->vr_ag_prop)
	{
		t0 = QI (
		    qc::VR_AG_SpawnReserve (E (G->self)->vr_ag_wid, Ent (QI (E (E (G->self)->vr_ag_prop)->weaponinst.bits ()))));
		ternary = QF (t0);
	}
	else
	{
		ternary = 0.0f;
	}
	game::self ().set (&qfields::vr_ag_reserve, ternary);
	// self.vr_ag_reserve2 = 0;
	game::self ().set (&qfields::vr_ag_reserve2, 0.0f);
	// if(self.vr_ag_prop2)
	if (E (G->self)->vr_ag_prop2)
	{
		// self.vr_ag_reserve2 = VR_AG_SpawnReserve(self.vr_ag_wid2, self.vr_ag_prop2.weaponinst);
		F (OFS_RETURN) = qc::VR_AG_SpawnReserve (E (G->self)->vr_ag_wid2,
		                                         Ent (QI (E (E (G->self)->vr_ag_prop2)->weaponinst.bits ())));
		game::self ().set (&qfields::vr_ag_reserve2, F (OFS_RETURN));
	}
	// if(vr_ag_arm_rolled)
	if (G->vr_ag_arm_rolled != 0.0f)
	{
		// vr_ag_arm_rolled = FALSE;
		G->vr_ag_arm_rolled = G->cVR_OffHand;
		// VR_AG_MaybeFlareGun(self, vr_ag_arm_roll);
		qc::VR_AG_MaybeFlareGun (G->self, G->vr_ag_arm_roll);
	}
	// VR_AG_Log(sprintf("spawned with %s%s%s (%g in reserve)", self.vr_ag_prop ? self.vr_ag_prop.netname : "its fists",
	if (E (G->self)->vr_ag_prop)
	{
		ternary_77506 = E (E (G->self)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77506 = qstr::its_fists.id ();
		// self.vr_ag_prop2 ? " and in its left hand " : "", self.vr_ag_prop2 ? self.vr_ag_prop2.netname : "", self.vr_ag_reserve));
	}
	if (E (G->self)->vr_ag_prop2)
	{
		ternary_77507 = qstr::and_in_its_left_hand.id ();
	}
	else
	{
		ternary_77507 = qstr::empty.id ();
	}
	if (E (G->self)->vr_ag_prop2)
	{
		ternary_77508 = E (E (G->self)->vr_ag_prop2)->netname.id ();
	}
	else
	{
		ternary_77508 = qstr::empty.id ();
	}
	qc::VR_AG_Log (Str (QI (
	    bi::sprintf (qstr::spawned_with_s_s_s_g, ternary_77506, ternary_77507, ternary_77508, E (G->self)->vr_ag_reserve)
	        .bits ())));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_ag_xshots ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_ag_xshots (F (OFS_PARM0));
}
void ArraySet_vr_ag_xshots ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_ag_xshots (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void modelvertex ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::modelvertex (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void weaponmuzzle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::weaponmuzzle (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_AG_Log ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Log (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_Class ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Class (F (OFS_PARM0));
}
void VR_AG_Stream ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Stream (F (OFS_PARM0));
}
void VR_AG_Usable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Usable (F (OFS_PARM0));
}
void VR_AG_ClipSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ClipSize (F (OFS_PARM0));
}
void VR_AG_ClipOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ClipOf (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_AG_SingleUse ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SingleUse (F (OFS_PARM0));
}
void VR_AG_SpareClips ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SpareClips (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_AG_ReloadTime ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ReloadTime (Ent (I (OFS_PARM0)));
}
void VR_AG_SpawnReserve ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SpawnReserve (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_AG_MinRange ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_MinRange (F (OFS_PARM0));
}
void VR_AG_Chance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Chance (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_HasRanges ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_HasRanges (F (OFS_PARM0));
}
void VR_AG_RangeOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_RangeOf (F (OFS_PARM0));
}
void VR_AG_Threat ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Threat (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_Ranges ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Ranges (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AG_RangeStep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_RangeStep (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_MeleeLen ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_MeleeLen (Ent (I (OFS_PARM0)));
}
void VR_AG_MeleeStandoff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_MeleeStandoff (Ent (I (OFS_PARM0)));
}
void VR_AG_MeleeStart ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_MeleeStart (Ent (I (OFS_PARM0)));
}
void VR_AG_BlowBase ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_BlowBase (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_BlowLands ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_BlowLands (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_MeleeSpaceMove ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_MeleeSpaceMove (game::self (), F (OFS_PARM0));
}
void VR_AG_RangeMove ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_RangeMove (game::self (), F (OFS_PARM0));
}
void VR_AG_ShoveClose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ShoveClose (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AG_ShoveCloseIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ShoveCloseIn (F (OFS_PARM0));
}
void VR_AG_WalkFire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_WalkFire (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_Decode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Decode (F (OFS_PARM0));
}
void VR_AG_NameOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_NameOf (F (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2))).id ();
}
void VR_AG_PoolAdd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PoolAdd (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_PickWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_PickWeapon ();
}
void VR_AG_Rotate ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_Rotate (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AG_PlaceProp ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PlaceProp (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AG_PropSize ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PropSize (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_PropWas ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PropWas (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_PropThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PropThink ();
	QCPP_DONEG ();
}
void VR_AG_OneHanded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_OneHanded (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_Big ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Big (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_DualGun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_DualGun (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_Pairable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Pairable (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_Pairs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Pairs (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AG_DualGuns ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_DualGuns (Ent (I (OFS_PARM0)));
}
void VR_AG_PairsFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_PairsFor (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_AG_Swap ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Swap (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_Settle ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Settle (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_Arm ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Arm (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_AG_ArmLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_ArmLeft (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
}
void VR_AG_MakeProp ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_MakeProp (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3))).ofs ();
}
void VR_AG_PocketClear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PocketClear (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_Pocket ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Pocket (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AG_Unpocket ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Unpocket (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_AG_DropHeld ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_DropHeld (Ent (I (OFS_PARM0)), QV (OFS_PARM1)).ofs ();
}
void VR_AG_DisarmBy ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_DisarmBy (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3), Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_AG_Disarm ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Disarm (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_AG_Yank ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Yank (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AG_GripNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_GripNow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG_HandGrab ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_HandGrab (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AG_PropHandTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_PropHandTouch ();
	QCPP_DONEG ();
}
void VR_AG_RagWeaponGrab ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_RagWeaponGrab (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AG_DualPenalty ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_DualPenalty (Ent (I (OFS_PARM0)));
}
void VR_AG_KickLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_KickLeft (Ent (I (OFS_PARM0)));
}
void VR_AG_Angles ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_Angles (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AG_Lobs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Lobs (F (OFS_PARM0));
}
void VR_AG_XOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_XOn (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AG_XPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_XPoint (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_AG_XFrom ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_XFrom (game::self ());
	QSETV (OFS_RETURN, r);
}
void VR_AG_XReach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_XReach (game::self (), QV (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_AG_Expose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Expose (game::self (), F (OFS_PARM0));
}
void VR_AG_AimPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_AimPoint (game::self ());
	QSETV (OFS_RETURN, r);
}
void VR_AG_AimDir ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_AimDir (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_AG_MissRight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_MissRight (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_AG_DrawnMuzzle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_DrawnMuzzle (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AG_SetHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_SetHand (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_FriendSpread ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_FriendSpread (F (OFS_PARM0));
}
void VR_AI_IsFriend ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AI_IsFriend (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AG_FriendInLine ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_FriendInLine (game::self (), QV (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_AI_FriendCare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AI_FriendCare (game::self (),
	                                       Ent (I (OFS_PARM0)),
	                                       F (OFS_PARM1),
	                                       F (OFS_PARM2),
	                                       F (OFS_PARM3),
	                                       F (OFS_PARM4));
}
void VR_AG_FriendHold ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_FriendHold (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
}
void VR_AG_BlastPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_BlastPoint (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AG_ArcBurst ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AG_ArcBurst (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AG_SafeDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SafeDist (F (OFS_PARM0));
}
void VR_AG_BlastSafe ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_BlastSafe (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_AG_NearMine ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_NearMine (game::self ()).ofs ();
}
void VR_AG_ShootProp ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_ShootProp (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_Shoot ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Shoot ();
	QCPP_DONEG ();
}
void VR_AG_Strike ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Strike ();
	QCPP_DONEG ();
}
void vr_ag_run1 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run1 ();
	QCPP_DONEG ();
}
void vr_ag_run2 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run2 ();
	QCPP_DONEG ();
}
void vr_ag_run3 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run3 ();
	QCPP_DONEG ();
}
void vr_ag_run4 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run4 ();
	QCPP_DONEG ();
}
void vr_ag_run5 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run5 ();
	QCPP_DONEG ();
}
void vr_ag_run6 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run6 ();
	QCPP_DONEG ();
}
void vr_ag_run7 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run7 ();
	QCPP_DONEG ();
}
void vr_ag_run8 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_run8 ();
	QCPP_DONEG ();
}
void VR_AG_SeqEvent ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_SeqEvent (game::self (), Str (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void vr_ag_taunt_wait ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_taunt_wait ();
	QCPP_DONEG ();
}
void vr_ag_hunt ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_hunt ();
	QCPP_DONEG ();
}
void VR_AG_AfterAttack ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_AfterAttack ();
	QCPP_DONEG ();
}
void VR_AG_FireInterval ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_FireInterval (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AG_RefireReady ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_RefireReady (Ent (I (OFS_PARM0)));
}
void VR_AG_AtkFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_AtkFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AG_Spent ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Spent (Ent (I (OFS_PARM0)));
}
void VR_AG_StreamOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_StreamOn (game::self ());
}
void vr_ag_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk1 ();
	QCPP_DONEG ();
}
void vr_ag_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk2 ();
	QCPP_DONEG ();
}
void vr_ag_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk3 ();
	QCPP_DONEG ();
}
void vr_ag_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk4 ();
	QCPP_DONEG ();
}
void vr_ag_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk5 ();
	QCPP_DONEG ();
}
void vr_ag_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk6 ();
	QCPP_DONEG ();
}
void vr_ag_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk7 ();
	QCPP_DONEG ();
}
void vr_ag_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk8 ();
	QCPP_DONEG ();
}
void vr_ag_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_atk9 ();
	QCPP_DONEG ();
}
void vr_ag_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_swing1 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_swing2 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_swing3 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_swing4 ();
	QCPP_DONEG ();
}
void vr_ag_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_swing5 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_swing6 ();
	QCPP_DONEG ();
}
void VR_AG_ReloadFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_ReloadFrame (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload1 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload1 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload2 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload2 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload3 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload3 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload4 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload4 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload5 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload5 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload6 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload6 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload7 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload7 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload8 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload8 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload9 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload9 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload10 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload10 (game::self ());
	QCPP_DONEG ();
}
void vr_ag_reload11 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_reload11 (game::self ());
	QCPP_DONEG ();
}
void VR_AG_TakeBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_TakeBegin ();
	QCPP_DONEG ();
}
void VR_AG_TakeGrab ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_TakeGrab (game::self ());
	QCPP_DONEG ();
}
void vr_ag_takestep ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_takestep ();
	QCPP_DONEG ();
}
void vr_ag_take1 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_take1 ();
	QCPP_DONEG ();
}
void vr_ag_take2 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_take2 ();
	QCPP_DONEG ();
}
void vr_ag_take3 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_take3 ();
	QCPP_DONEG ();
}
void vr_ag_take4 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_take4 ();
	QCPP_DONEG ();
}
void vr_ag_take5 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_take5 ();
	QCPP_DONEG ();
}
void vr_ag_take6 ()
{
	float* const qg = qcvm->globals;
	qc::vr_ag_take6 ();
	QCPP_DONEG ();
}
void VR_AG_Taking ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Taking (Ent (I (OFS_PARM0)));
}
void VR_AG_SecondOk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SecondOk (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_AG_FindWeapon ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AG_FindWeapon ().ofs ();
}
void VR_AG_WantsSecond ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_WantsSecond (game::self (), Ent (I (OFS_PARM0)));
}
void VR_AG_Seeking ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Seeking ();
}
void VR_AG_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AG_Idle ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Idle ();
}
void VR_AM_SpellTry ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_SpellTry (Ent (I (OFS_PARM0)));
}
void VR_AM_GunCasts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AM_GunCasts (Ent (I (OFS_PARM0)));
}
void VR_AG_CheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_CheckAttack ();
}
void VR_AG_Missile ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Missile ();
	QCPP_DONEG ();
}
void VR_AG_Melee ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Melee ();
	QCPP_DONEG ();
}
void VR_AG_DamageScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_DamageScale (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_AG_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AG_MaybeFlareGun ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_MaybeFlareGun (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_DrawMain ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_DrawMain (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG_DropMain ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_DropMain (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG_SoldierDrop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_SoldierDrop (game::self ());
}
void VR_AG_Dying ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Dying ();
}
void VR_AG_Die ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG_Die ();
	QCPP_DONEG ();
}
void monster_vr_grunt ()
{
	float* const qg = qcvm->globals;
	qc::monster_vr_grunt ();
	QCPP_DONEG ();
}
void monster_vr_enforcer ()
{
	float* const qg = qcvm->globals;
	qc::monster_vr_enforcer ();
	QCPP_DONEG ();
}
void monster_vr_knight ()
{
	float* const qg = qcvm->globals;
	qc::monster_vr_knight ();
	QCPP_DONEG ();
}
void monster_vr_dguard ()
{
	float* const qg = qcvm->globals;
	qc::monster_vr_dguard ();
	QCPP_DONEG ();
}
void monster_vr_dcrossbow ()
{
	float* const qg = qcvm->globals;
	qc::monster_vr_dcrossbow ();
	QCPP_DONEG ();
}
void monster_vr_hknight ()
{
	float* const qg = qcvm->globals;
	qc::monster_vr_hknight ();
	QCPP_DONEG ();
}
void monster_vr_ogre ()
{
	float* const qg = qcvm->globals;
	qc::monster_vr_ogre ();
	QCPP_DONEG ();
}
void VR_AM_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AM_Spawn (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AM_ArmAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_AM_ArmAll (F (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
} // namespace qct
