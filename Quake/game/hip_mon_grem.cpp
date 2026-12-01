// hip_mon_grem.cpp -- the game code of QuakeC's hip_mon_grem.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/orig_mon_ogre.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/hip_mon_grem.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int self = 28;
constexpr int parm0 = 4;
constexpr int FL_CLIENT_ = 620;
constexpr int QVR_WEAPONMODE_CYCLEQUICKSLOT_ = 617;
constexpr int parm1 = 7;
constexpr int QVR_HS_LEFT_SHOULDER_HOLSTER_ = 633;
constexpr int QVR_HS_RIGHT_SHOULDER_HOLSTER_ = 619;
constexpr int QVR_HS_LEFT_HIP_HOLSTER_ = 634;
constexpr int QVR_HS_RIGHT_HIP_HOLSTER_ = 635;
constexpr int QVR_HS_RIGHT_UPPER_HOLSTER_ = 637;
constexpr int parm2 = 10;
constexpr int world = 30;
constexpr int cVR_OffHand = 616;
constexpr int parm3 = 13;
constexpr int parm4 = 16;
constexpr int IID_SHELLS_ = 675;
constexpr int IID_NAILS_ = 695;
constexpr int IID_ROCKETS_ = 696;
constexpr int IID_CELLS_ = 697;
constexpr int AID_NAILS_ = 618;
constexpr int time = 31;
} // namespace g
namespace fld
{
constexpr int stoleweapon = 2747;
constexpr int enemy = 75;
constexpr int flags = 76;
constexpr int origin = 10;
constexpr int holsterweapon0 = 141;
constexpr int holsterweapon1 = 142;
constexpr int holsterweapon2 = 143;
constexpr int holsterweapon3 = 144;
constexpr int holsterweapon4 = 145;
constexpr int holsterweapon5 = 146;
constexpr int weapon = 50;
constexpr int weapon2 = 125;
constexpr int attack_finished = 475;
constexpr int lastvictim = 2748;
constexpr int search_time = 472;
constexpr int wait = 511;
constexpr int origin_z = 12;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int punchangle_x = 25;
constexpr int v_angle = 70;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int GremlinDoAmmoAndWeaponSteal = 6733;
constexpr int GremlinFindTarget = 6735;
constexpr int gremlin_walk = 6736;
constexpr int gremlin_stand = 6737;
constexpr int gremlin_run = 6738;
constexpr int gremlin_stand1 = 6739;
constexpr int gremlin_stand2 = 6740;
constexpr int gremlin_stand3 = 6741;
constexpr int gremlin_stand4 = 6742;
constexpr int gremlin_stand5 = 6743;
constexpr int gremlin_stand6 = 6744;
constexpr int gremlin_stand7 = 6745;
constexpr int gremlin_stand8 = 6746;
constexpr int gremlin_stand9 = 6747;
constexpr int gremlin_stand10 = 6748;
constexpr int gremlin_stand11 = 6749;
constexpr int gremlin_stand12 = 6750;
constexpr int gremlin_stand13 = 6751;
constexpr int gremlin_stand14 = 6752;
constexpr int gremlin_stand15 = 6753;
constexpr int gremlin_stand16 = 6754;
constexpr int gremlin_stand17 = 6755;
constexpr int gremlin_walk1 = 6756;
constexpr int gremlin_walk2 = 6757;
constexpr int gremlin_walk3 = 6758;
constexpr int gremlin_walk4 = 6759;
constexpr int gremlin_walk5 = 6760;
constexpr int gremlin_walk6 = 6761;
constexpr int gremlin_walk7 = 6762;
constexpr int gremlin_walk8 = 6763;
constexpr int gremlin_walk9 = 6764;
constexpr int gremlin_walk10 = 6765;
constexpr int gremlin_walk11 = 6766;
constexpr int gremlin_walk12 = 6767;
constexpr int gremlin_run1 = 6768;
constexpr int gremlin_run2 = 6769;
constexpr int gremlin_run3 = 6770;
constexpr int gremlin_run4 = 6771;
constexpr int gremlin_run5 = 6772;
constexpr int gremlin_run6 = 6773;
constexpr int gremlin_run7 = 6774;
constexpr int gremlin_run8 = 6775;
constexpr int gremlin_run9 = 6776;
constexpr int gremlin_run10 = 6777;
constexpr int gremlin_run11 = 6778;
constexpr int gremlin_run12 = 6779;
constexpr int gremlin_run13 = 6780;
constexpr int gremlin_run14 = 6781;
constexpr int gremlin_run15 = 6782;
constexpr int gremlin_jump1 = 6783;
constexpr int gremlin_jump2 = 6784;
constexpr int gremlin_jump3 = 6785;
constexpr int gremlin_jump4 = 6786;
constexpr int gremlin_jump5 = 6787;
constexpr int gremlin_jump6 = 6788;
constexpr int gremlin_jump7 = 6789;
constexpr int gremlin_jump8 = 6790;
constexpr int gremlin_jump9 = 6791;
constexpr int gremlin_jump10 = 6792;
constexpr int gremlin_jump11 = 6793;
constexpr int gremlin_jump12 = 6794;
constexpr int gremlin_jump13 = 6795;
constexpr int gremlin_jump14 = 6796;
constexpr int gremlin_jump15 = 6797;
constexpr int gremlin_jump16 = 6798;
constexpr int gremlin_shot1 = 6799;
constexpr int gremlin_shot2 = 6800;
constexpr int gremlin_shot3 = 6801;
constexpr int gremlin_shot4 = 6802;
constexpr int gremlin_shot5 = 6803;
constexpr int gremlin_shot6 = 6804;
constexpr int gremlin_nail1 = 6805;
constexpr int gremlin_nail2 = 6806;
constexpr int gremlin_nail3 = 6807;
constexpr int gremlin_nail4 = 6808;
constexpr int gremlin_nail5 = 6809;
constexpr int gremlin_nail6 = 6810;
constexpr int gremlin_nail7 = 6811;
constexpr int gremlin_laser1 = 6812;
constexpr int gremlin_laser2 = 6813;
constexpr int gremlin_laser3 = 6814;
constexpr int gremlin_laser4 = 6815;
constexpr int gremlin_laser5 = 6816;
constexpr int gremlin_laser6 = 6817;
constexpr int gremlin_laser7 = 6818;
constexpr int gremlin_light1 = 6819;
constexpr int gremlin_light2 = 6820;
constexpr int gremlin_light3 = 6821;
constexpr int gremlin_light4 = 6822;
constexpr int gremlin_light5 = 6823;
constexpr int gremlin_rocket1 = 6824;
constexpr int gremlin_rocket2 = 6825;
constexpr int gremlin_rocket3 = 6826;
constexpr int gremlin_rocket4 = 6827;
constexpr int gremlin_rocket5 = 6828;
constexpr int gremlin_rocket6 = 6829;
constexpr int gremlin_lunge1 = 6830;
constexpr int gremlin_lunge2 = 6831;
constexpr int gremlin_lunge3 = 6832;
constexpr int gremlin_lunge4 = 6833;
constexpr int gremlin_lunge5 = 6834;
constexpr int gremlin_lunge6 = 6835;
constexpr int gremlin_lunge7 = 6836;
constexpr int gremlin_lunge8 = 6837;
constexpr int gremlin_lunge9 = 6838;
constexpr int gremlin_lunge10 = 6839;
constexpr int gremlin_lunge11 = 6840;
constexpr int gremlin_claw1 = 6841;
constexpr int gremlin_claw2 = 6842;
constexpr int gremlin_claw3 = 6843;
constexpr int gremlin_claw4 = 6844;
constexpr int gremlin_claw5 = 6845;
constexpr int gremlin_claw6 = 6846;
constexpr int gremlin_claw7 = 6847;
constexpr int gremlin_claw8 = 6848;
constexpr int gremlin_claw9 = 6849;
constexpr int gremlin_claw10 = 6850;
constexpr int gremlin_claw11 = 6851;
constexpr int gremlin_gorge1 = 6852;
constexpr int gremlin_gorge2 = 6853;
constexpr int gremlin_gorge3 = 6854;
constexpr int gremlin_gorge4 = 6855;
constexpr int gremlin_gorge5 = 6856;
constexpr int gremlin_gorge6 = 6857;
constexpr int gremlin_gorge7 = 6858;
constexpr int gremlin_gorge8 = 6859;
constexpr int gremlin_gorge9 = 6860;
constexpr int gremlin_gorge10 = 6861;
constexpr int gremlin_gorge11 = 6862;
constexpr int gremlin_gorge12 = 6863;
constexpr int gremlin_gorge13 = 6864;
constexpr int gremlin_look1 = 6865;
constexpr int gremlin_look2 = 6866;
constexpr int gremlin_look3 = 6867;
constexpr int gremlin_look4 = 6868;
constexpr int gremlin_look5 = 6869;
constexpr int gremlin_look6 = 6870;
constexpr int gremlin_look7 = 6871;
constexpr int gremlin_look8 = 6872;
constexpr int gremlin_look9 = 6873;
constexpr int gremlin_glook1 = 6874;
constexpr int gremlin_glook2 = 6875;
constexpr int gremlin_glook3 = 6876;
constexpr int gremlin_glook4 = 6877;
constexpr int gremlin_glook5 = 6878;
constexpr int gremlin_glook6 = 6879;
constexpr int gremlin_glook7 = 6880;
constexpr int gremlin_glook8 = 6881;
constexpr int gremlin_glook9 = 6882;
constexpr int gremlin_glook10 = 6883;
constexpr int gremlin_glook11 = 6884;
constexpr int gremlin_glook12 = 6885;
constexpr int gremlin_glook13 = 6886;
constexpr int gremlin_glook14 = 6887;
constexpr int gremlin_glook15 = 6888;
constexpr int gremlin_glook16 = 6889;
constexpr int gremlin_glook17 = 6890;
constexpr int gremlin_glook18 = 6891;
constexpr int gremlin_glook19 = 6892;
constexpr int gremlin_glook20 = 6893;
constexpr int gremlin_pain1 = 6894;
constexpr int gremlin_pain2 = 6895;
constexpr int gremlin_pain3 = 6896;
constexpr int gremlin_pain4 = 6897;
constexpr int gremlin_gunpain1 = 6898;
constexpr int gremlin_gunpain2 = 6899;
constexpr int gremlin_gunpain3 = 6900;
constexpr int gremlin_pain = 6901;
constexpr int gremlin_spawn1 = 6902;
constexpr int gremlin_spawn2 = 6903;
constexpr int gremlin_spawn3 = 6904;
constexpr int gremlin_spawn4 = 6905;
constexpr int gremlin_spawn5 = 6906;
constexpr int gremlin_spawn6 = 6907;
constexpr int gremlin_die1 = 6908;
constexpr int gremlin_die2 = 6909;
constexpr int gremlin_die3 = 6910;
constexpr int gremlin_die4 = 6911;
constexpr int gremlin_die5 = 6912;
constexpr int gremlin_die6 = 6913;
constexpr int gremlin_die7 = 6914;
constexpr int gremlin_die8 = 6915;
constexpr int gremlin_die9 = 6916;
constexpr int gremlin_die10 = 6917;
constexpr int gremlin_die11 = 6918;
constexpr int gremlin_die12 = 6919;
constexpr int gremlin_gib = 6920;
constexpr int gremlin_flip1 = 6921;
constexpr int gremlin_flip2 = 6922;
constexpr int gremlin_flip3 = 6923;
constexpr int gremlin_flip4 = 6924;
constexpr int gremlin_flip5 = 6925;
constexpr int gremlin_flip6 = 6926;
constexpr int gremlin_flip_stuck = 6927;
constexpr int gremlin_flip7 = 6928;
constexpr int gremlin_flip8 = 6929;
constexpr int GremlinDropBackpack = 6930;
constexpr int gremlin_die = 6931;
constexpr int Gremlin_MeleeAttack = 6932;
constexpr int GremlinCheckNoAmmo = 6933;
constexpr int GremlinFindVictim = 6934;
constexpr int Gremlin_FireRocket = 6935;
constexpr int Gremlin_FireNailGun = 6936;
constexpr int Gremlin_FireLaserGun = 6937;
constexpr int Gremlin_FireShotGun = 6938;
constexpr int Gremlin_FireSuperShotGun = 6939;
constexpr int Gremlin_FireLightningGun = 6940;
constexpr int GremlinFireProximityGrenade = 6941;
constexpr int GremlinWeaponAttack = 6942;
constexpr int Gremlin_MissileAttack = 6943;
constexpr int monster_gremlin = 6944;
constexpr int GremlinCheckAttack = 6945;
constexpr int Gremlin_Melee = 6946;
constexpr int Gremlin_ThrowHead = 6947;
constexpr int Gremlin_Damage = 6948;
constexpr int Gremlin_Split = 6949;
constexpr int Gremlin_Gorge = 6950;
constexpr int Gremlin_JumpTouch = 6951;
constexpr int Gremlin_FlipTouch = 6952;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm demon_dhit2_wav {55573}; // "demon/dhit2.wav"
constexpr game::StrImm demon_djump_wav {55574}; // "demon/djump.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grem_attack_wav {62214}; // "grem/attack.wav"
constexpr game::StrImm grem_death_wav {62194}; // "grem/death.wav"
constexpr game::StrImm grem_idle_wav {55944}; // "grem/idle.wav"
constexpr game::StrImm grem_pain1_wav {62191}; // "grem/pain1.wav"
constexpr game::StrImm grem_pain2_wav {62192}; // "grem/pain2.wav"
constexpr game::StrImm grem_pain3_wav {62193}; // "grem/pain3.wav"
constexpr game::StrImm grem_sight1_wav {53655}; // "grem/sight1.wav"
constexpr game::StrImm gremlin_meleeing_with_stolen_weapon {62204}; // "gremlin meleeing with stolen weapon"
constexpr game::StrImm gremlin_stole_your {62183}; // "Gremlin stole your "
constexpr game::StrImm hipnotic {62108}; // "Hipnotic"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm nl {62184}; // "!\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_grem_mdl {56451}; // "progs/grem.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_h_grem_mdl {53718}; // "progs/h_grem.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_h_mega_mdl {53706}; // "progs/h_mega.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm progs_h_scourg_mdl {53719}; // "progs/h_scourg.mdl"
constexpr game::StrImm progs_h_shal_mdl {53715}; // "progs/h_shal.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_h_wizard_mdl {53717}; // "progs/h_wizard.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_proxbomb_mdl {54216}; // "progs/proxbomb.mdl"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm sound_demon_dhit2_wav {62205}; // "sound/demon/dhit2.wav"
constexpr game::StrImm sound_demon_djump_wav {62206}; // "sound/demon/djump.wav"
constexpr game::StrImm sound_grem_attack_wav {62207}; // "sound/grem/attack.wav"
constexpr game::StrImm sound_grem_death_wav {62208}; // "sound/grem/death.wav"
constexpr game::StrImm sound_grem_idle_wav {62209}; // "sound/grem/idle.wav"
constexpr game::StrImm sound_grem_pain1_wav {62210}; // "sound/grem/pain1.wav"
constexpr game::StrImm sound_grem_pain2_wav {62211}; // "sound/grem/pain2.wav"
constexpr game::StrImm sound_grem_pain3_wav {62212}; // "sound/grem/pain3.wav"
constexpr game::StrImm sound_grem_sight1_wav {62213}; // "sound/grem/sight1.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_guncock_wav {56970}; // "weapons/guncock.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_shotgn2_wav {56974}; // "weapons/shotgn2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// hip_mon_grem.qc:124
void ArrayGet_victimWeapons (float __indexg)
{
	QCPP_ENTERF (24935);
	constexpr int l_victimWeapons = 77504;
	// float victimWeapons[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_victimWeapons);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_victimWeapons + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_victimWeapons + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (l_victimWeapons + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_victimWeapons + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_victimWeapons + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_victimWeapons + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (l_victimWeapons + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (l_victimWeapons + 7);
	return;
}


// hip_mon_grem.qc:77
void GremlinDoAmmoAndWeaponSteal (Ent xEntVictim, Ent xEntGremlin, float xWeaponId, float xAmmoId, float xAmmoLimit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinDoAmmoAndWeaponSteal);
	float amount;
	// amount = VR_AmmoUtil_GetAmmoCountByAmmoId(xEntVictim, xAmmoId);
	amount = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (xEntVictim, xAmmoId);
	// if(amount > xAmmoLimit) { amount = xAmmoLimit; }
	if (amount > xAmmoLimit)
	{
		amount = xAmmoLimit;
	}
	// VR_AmmoUtil_DelAmmoCountByAmmoId(xEntVictim, xAmmoId, amount);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (xEntVictim, xAmmoId, amount);
	// VR_AmmoUtil_AddAmmoCountByAmmoId(xEntGremlin, xAmmoId, amount);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (xEntGremlin, xAmmoId, amount);
	// VR_ItemUtil_EntAddItem(xEntGremlin, VR_AmmoUtil_AmmoIdToItemId(xAmmoId));
	qc::VR_ItemUtil_EntAddItem (xEntGremlin, qc::VR_AmmoUtil_AmmoIdToItemId (xAmmoId));
	// xEntGremlin.currentammo = VR_AmmoUtil_GetAmmoCountByAmmoId(xEntGremlin, xAmmoId);
	xEntGremlin.set (&qfields::currentammo, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (xEntGremlin, xAmmoId));
	// sprint(xEntVictim, "Gremlin stole your ");
	qc::sprint (xEntVictim, qstr::gremlin_stole_your);
	// sprint(xEntVictim, WeaponIdToWeaponName(xWeaponId));
	qc::sprint (xEntVictim, game::Str (QI (qc::WeaponIdToWeaponName (xWeaponId).bits ())));
	// sprint(xEntVictim, "!\n");
	qc::sprint (xEntVictim, qstr::nl);
	// }
}

// hip_mon_grem.qc:95
float GremlinAttemptWeaponSteal ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QCCpp_EnterFn (vm, 6734);
	constexpr int l_delta = 77499;
	constexpr int l_return = 1;
	constexpr int l_victim = 77503;
	constexpr int l_victimWeapons = 77504;
	constexpr int l_idx = 77512;
	constexpr int l_best = 77502;
	constexpr int l_tries = 77513;
	constexpr int l_hotspot = 77514;
	constexpr int l_hand = 77516;
	// if(self.stoleweapon)
	I (86278) = QCPP_LOAD (I (g::self), fld::stoleweapon);
	F (86278) = F (86278) != 0.0f;
	if (I (86278))
	{
		// dprint("gremlin trying to steal a weapon again\n");
		I (g::parm0) = PR_SetEngineString ("gremlin trying to steal a weapon again\n");
		QCPP_BUILTIN (370985, 1, 22); // dprint
		// return FALSE;
		QCPP_RETURN (616, 370986);
		return F (OFS_RETURN);
	}
	// if(!(self.enemy.flags & FL_CLIENT))
	I (86278) = QCPP_LOAD (I (g::self), fld::enemy);
	I (86278) = QCPP_LOAD (I (86278), fld::flags);
	F (86278) = (float)((int)F (86278) & (int)F (g::FL_CLIENT_));
	if (!I (86278))
	{
		// return FALSE;
		QCPP_RETURN (616, 370991);
		return F (OFS_RETURN);
	}
	// delta = (self.enemy.origin - self.origin);
	I (86278) = QCPP_LOAD (I (g::self), fld::enemy);
	QCPP_LOADV (86224, I (86278), fld::origin);
	QCPP_LOADV (86227, I (g::self), fld::origin);
	QCPP_VSUB (l_delta, 86224, 86227);
	// if(vlen(delta) > 100)
	QCPP_VSTORE (g::parm0, l_delta);
	QCPP_BUILTIN (370997, 1, 11); // vlen
	F (86278) = F (l_return) > 100.0f;
	if (I (86278))
	{
		// return FALSE;
		QCPP_RETURN (616, 371000);
		return F (OFS_RETURN);
	}
	// if(random() < 0.4)
	QCPP_BUILTIN (371001, 0, 7); // random
	F (86278) = F (l_return) < 0.400000006f;
	if (I (86278))
	{
		// return FALSE;
		QCPP_RETURN (616, 371004);
		return F (OFS_RETURN);
	}
	// victim = self.enemy;
	I (l_victim) = QCPP_LOAD (I (g::self), fld::enemy);
	// victimWeapons[0] = victim.holsterweapon0;
	I (l_victimWeapons) = QCPP_LOAD (I (l_victim), fld::holsterweapon0);
	// victimWeapons[1] = victim.holsterweapon1;
	I (l_victimWeapons + 1) = QCPP_LOAD (I (l_victim), fld::holsterweapon1);
	// victimWeapons[2] = victim.holsterweapon2;
	I (l_victimWeapons + 2) = QCPP_LOAD (I (l_victim), fld::holsterweapon2);
	// victimWeapons[3] = victim.holsterweapon3;
	I (l_victimWeapons + 3) = QCPP_LOAD (I (l_victim), fld::holsterweapon3);
	// victimWeapons[4] = victim.holsterweapon4;
	I (l_victimWeapons + 4) = QCPP_LOAD (I (l_victim), fld::holsterweapon4);
	// victimWeapons[5] = victim.holsterweapon5;
	I (l_victimWeapons + 5) = QCPP_LOAD (I (l_victim), fld::holsterweapon5);
	// victimWeapons[6] = victim.weapon;
	I (l_victimWeapons + 6) = QCPP_LOAD (I (l_victim), fld::weapon);
	// victimWeapons[7] = victim.weapon2;
	I (l_victimWeapons + 7) = QCPP_LOAD (I (l_victim), fld::weapon2);
	// float idx = -1;
	F (l_idx) = -1.0f;
	// best = WID_FIST;
	F (l_best) = 0.0f;
	// for(float tries = 0; tries < 15; ++tries)
	F (l_tries) = 0.0f;
	for (;;)
	{
		F (86278) = F (l_tries) < 15.0f;
		if (!I (86278))
			break;
		// idx = ceil(random() * 7.1);
		QCPP_BUILTIN (371019, 0, 7); // random
		F (g::parm0) = F (l_return) * 7.0999999f;
		QCPP_BUILTIN (371021, 1, 34); // ceil
		I (l_idx) = I (l_return);
		// if(idx < 0)      { idx = 0; }
		F (86278) = F (l_idx) < 0.0f;
		if (I (86278))
		{
			F (l_idx) = 0.0f;
			// else if(idx > 7) { idx = 7; }
		}
		else
		{
			F (86278) = F (l_idx) > 7.0f;
			if (I (86278))
			{
				F (l_idx) = 7.0f;
			}
			// if(victimWeapons[idx] == WID_FIST)
		}
		I (g::parm0) = I (l_idx);
		QCPP_CALL (371031, 1, qct::ArrayGet_victimWeapons);
		F (86278) = F (l_return) == 0.0f;
		if (I (86278))
		{
			// continue;
			// best = victimWeapons[idx];
		}
		else
		{
			I (g::parm0) = I (l_idx);
			QCPP_CALL (371036, 1, qct::ArrayGet_victimWeapons);
			I (l_best) = I (l_return);
			// break;
			break;
			// }
		}
		F (l_tries) = F (l_tries) + 1.0f;
	}
	// if(best == WID_FIST || best == WID_MJOLNIR)
	F (86278) = F (l_best) == 0.0f;
	F (86279) = F (l_best) == 3.0f;
	F (86278) = F (86278) || F (86279);
	if (I (86278))
	{
		// return FALSE;
		QCPP_RETURN (616, 371045);
		return F (OFS_RETURN);
	}
	// if(getWeaponMode() == QVR_WEAPONMODE_CYCLEQUICKSLOT)
	QCPP_CALL (371046, 0, qct::getWeaponMode);
	F (86278) = F (l_return) == F (g::QVR_WEAPONMODE_CYCLEQUICKSLOT_);
	if (I (86278))
	{
		// VR_WeaponUtil_EntDelWeapon(victim, best);
		I (g::parm0) = I (l_victim);
		I (g::parm1) = I (l_best);
		QCPP_CALL (371051, 2, qct::VR_WeaponUtil_EntDelWeapon);
	}
	// hotspot = -1;
	F (l_hotspot) = -1.0f;
	// if(idx == 0)           { hotspot = QVR_HS_LEFT_SHOULDER_HOLSTER; }
	F (86278) = F (l_idx) == 0.0f;
	if (I (86278))
	{
		I (l_hotspot) = I (g::QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// else if(idx == 1)      { hotspot = QVR_HS_RIGHT_SHOULDER_HOLSTER; }
	}
	else
	{
		F (86278) = F (l_idx) == 1.0f;
		if (I (86278))
		{
			I (l_hotspot) = I (g::QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else if(idx == 2)      { hotspot = QVR_HS_LEFT_HIP_HOLSTER; }
		}
		else
		{
			F (86278) = F (l_idx) == 2.0f;
			if (I (86278))
			{
				I (l_hotspot) = I (g::QVR_HS_LEFT_HIP_HOLSTER_);
				// else if(idx == 3)      { hotspot = QVR_HS_RIGHT_HIP_HOLSTER; }
			}
			else
			{
				F (86278) = F (l_idx) == 3.0f;
				if (I (86278))
				{
					I (l_hotspot) = I (g::QVR_HS_RIGHT_HIP_HOLSTER_);
					// else if(idx == 4)      { hotspot = QVR_HS_LEFT_UPPER_HOLSTER; }
				}
				else
				{
					F (86278) = F (l_idx) == 4.0f;
					if (I (86278))
					{
						I (l_hotspot) = I (g::FL_CLIENT_);
						// else { ASSERT(idx == 5); hotspot = QVR_HS_RIGHT_UPPER_HOLSTER; }
					}
					else
					{
						F (86278) = F (l_idx) == 5.0f;
						if (!I (86278))
						{
							I (g::parm0) = PR_SetEngineString (
							    "Assertion failure!\n'GremlinAttemptWeaponSteal' at 172\nExpression is false: 'idx == 5'\n");
							QCPP_BUILTIN (371076, 1, 21); // bprint
						}
						I (l_hotspot) = I (g::QVR_HS_RIGHT_UPPER_HOLSTER_);
						// if(hotspot != -1)
					}
				}
			}
		}
	}
	F (86278) = F (l_hotspot) != -1.0f;
	if (I (86278))
	{
		// tmpSelf = self;
		I (77515) = I (g::self);
		// self = victim;
		I (g::self) = I (l_victim);
		// setHolsterWeapon(hotspot, WID_FIST);
		I (g::parm0) = I (l_hotspot);
		F (g::parm1) = 0.0f;
		QCPP_CALL (371084, 2, qct::setHolsterWeapon);
		// setHolsterWeaponModel(hotspot, WeaponIdToModel(WID_FIST, 0 /* weaponflags ./));
		F (g::parm0) = 0.0f;
		F (g::parm1) = 0.0f;
		QCPP_CALL (371087, 2, qct::WeaponIdToModel);
		I (g::parm0) = I (l_hotspot);
		I (g::parm1) = I (l_return);
		QCPP_CALL (371090, 2, qct::setHolsterWeaponModel);
		// VRSetEntHolsterWeaponInst(victim, hotspot, world); // (the weapon gone: its record freed)
		I (g::parm0) = I (l_victim);
		I (g::parm1) = I (l_hotspot);
		I (g::parm2) = I (g::world);
		QCPP_CALL (371094, 3, qct::VRSetEntHolsterWeaponInst);
		// self = tmpSelf;
		I (g::self) = I (77515);
		// else
		// if(idx == 6) { hand = cVR_MainHand; }
	}
	else
	{
		F (86278) = F (l_idx) == 6.0f;
		if (I (86278))
		{
			I (l_hand) = I (g::QVR_WEAPONMODE_CYCLEQUICKSLOT_);
			// else { ASSERT(idx == 7); hand = cVR_OffHand; }
		}
		else
		{
			F (86278) = F (l_idx) == 7.0f;
			if (!I (86278))
			{
				I (g::parm0) = PR_SetEngineString (
				    "Assertion failure!\n'GremlinAttemptWeaponSteal' at 192\nExpression is false: 'idx == 7'\n");
				QCPP_BUILTIN (371104, 1, 21); // bprint
			}
			I (l_hand) = I (g::cVR_OffHand);
			// VRSetHandEmpty(victim, hand);
		}
		I (g::parm0) = I (l_victim);
		I (g::parm1) = I (l_hand);
		QCPP_CALL (371108, 2, qct::VRSetHandEmpty);
		// tmpSelf = self;
		I (77515) = I (g::self);
		// self = victim;
		I (g::self) = I (l_victim);
		// W_SetCurrentAmmoFor(hand);
		I (g::parm0) = I (l_hand);
		QCPP_CALL (371112, 1, qct::W_SetCurrentAmmoFor);
		// self = tmpSelf;
		I (g::self) = I (77515);
		// VR_SoundVaried(victim, CHAN_BODY, "knight/sword2.wav", 0.7, ATTN_NORM);
	}
	I (g::parm0) = I (l_victim);
	I (g::parm1) = I (g::QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	I (g::parm2) = qstr::knight_sword2_wav.id ();
	F (g::parm3) = 0.699999988f;
	I (g::parm4) = I (g::QVR_WEAPONMODE_CYCLEQUICKSLOT_);
	QCPP_CALL (371119, 5, qct::VR_SoundVaried);
	// VR_WeaponUtil_EntAddWeapon(self, best);
	I (g::parm0) = I (g::self);
	I (g::parm1) = I (l_best);
	QCPP_CALL (371122, 2, qct::VR_WeaponUtil_EntAddWeapon);
	// self.weapon = best;
	I (86278) = QCPP_ADDRESS (I (g::self), fld::weapon, 371123);
	QCPP_STOREP (I (86278), I (l_best));
	// VR_ItemUtil_EntDelItem(self, IID_SHELLS);
	I (g::parm0) = I (g::self);
	I (g::parm1) = I (g::IID_SHELLS_);
	QCPP_CALL (371127, 2, qct::VR_ItemUtil_EntDelItem);
	// VR_ItemUtil_EntDelItem(self, IID_NAILS);
	I (g::parm0) = I (g::self);
	I (g::parm1) = I (g::IID_NAILS_);
	QCPP_CALL (371130, 2, qct::VR_ItemUtil_EntDelItem);
	// VR_ItemUtil_EntDelItem(self, IID_ROCKETS);
	I (g::parm0) = I (g::self);
	I (g::parm1) = I (g::IID_ROCKETS_);
	QCPP_CALL (371133, 2, qct::VR_ItemUtil_EntDelItem);
	// VR_ItemUtil_EntDelItem(self, IID_CELLS);
	I (g::parm0) = I (g::self);
	I (g::parm1) = I (g::IID_CELLS_);
	QCPP_CALL (371136, 2, qct::VR_ItemUtil_EntDelItem);
	// if(best == WID_AXE)
	F (86278) = F (l_best) == 2.0f;
	if (I (86278))
	{
		// sprint(victim, "Gremlin stole your ");
		I (g::parm0) = I (l_victim);
		I (g::parm1) = qstr::gremlin_stole_your.id ();
		QCPP_CALL (371141, 2, qct::sprint);
		// sprint(victim, WeaponIdToWeaponName(best));
		I (g::parm0) = I (l_best);
		QCPP_CALL (371143, 1, qct::WeaponIdToWeaponName);
		I (g::parm0) = I (l_victim);
		I (g::parm1) = I (l_return);
		QCPP_CALL (371146, 2, qct::sprint);
		// sprint(victim, "!\n");
		I (g::parm0) = I (l_victim);
		I (g::parm1) = qstr::nl.id ();
		QCPP_CALL (371149, 2, qct::sprint);
		// else if(best == WID_SHOTGUN)
	}
	else
	{
		F (86278) = F (l_best) == 4.0f;
		if (I (86278))
		{
			// GremlinDoAmmoAndWeaponSteal(victim, self, WID_SHOTGUN, AID_SHELLS, 10);
			I (g::parm0) = I (l_victim);
			I (g::parm1) = I (g::self);
			F (g::parm2) = 4.0f;
			I (g::parm3) = I (g::QVR_WEAPONMODE_CYCLEQUICKSLOT_);
			F (g::parm4) = 10.0f;
			QCPP_CALL (371158, 5, qct::GremlinDoAmmoAndWeaponSteal);
			// else if(best == WID_SUPER_SHOTGUN)
		}
		else
		{
			F (86278) = F (l_best) == 5.0f;
			if (I (86278))
			{
				// GremlinDoAmmoAndWeaponSteal(victim, self, WID_SUPER_SHOTGUN, AID_SHELLS, 20);
				I (g::parm0) = I (l_victim);
				I (g::parm1) = I (g::self);
				F (g::parm2) = 5.0f;
				I (g::parm3) = I (g::QVR_WEAPONMODE_CYCLEQUICKSLOT_);
				F (g::parm4) = 20.0f;
				QCPP_CALL (371167, 5, qct::GremlinDoAmmoAndWeaponSteal);
				// else if(best == WID_NAILGUN)
			}
			else
			{
				F (86278) = F (l_best) == 6.0f;
				if (I (86278))
				{
					// GremlinDoAmmoAndWeaponSteal(victim, self, WID_NAILGUN, AID_NAILS, 40);
					I (g::parm0) = I (l_victim);
					I (g::parm1) = I (g::self);
					F (g::parm2) = 6.0f;
					I (g::parm3) = I (g::AID_NAILS_);
					F (g::parm4) = 40.0f;
					QCPP_CALL (371176, 5, qct::GremlinDoAmmoAndWeaponSteal);
					// else if(best == WID_SUPER_NAILGUN)
				}
				else
				{
					F (86278) = F (l_best) == 7.0f;
					if (I (86278))
					{
						// GremlinDoAmmoAndWeaponSteal(victim, self, WID_SUPER_NAILGUN, AID_NAILS, 40);
						I (g::parm0) = I (l_victim);
						I (g::parm1) = I (g::self);
						F (g::parm2) = 7.0f;
						I (g::parm3) = I (g::AID_NAILS_);
						F (g::parm4) = 40.0f;
						QCPP_CALL (371185, 5, qct::GremlinDoAmmoAndWeaponSteal);
						// else if(best == WID_GRENADE_LAUNCHER)
					}
					else
					{
						F (86278) = F (l_best) == 8.0f;
						if (I (86278))
						{
							// GremlinDoAmmoAndWeaponSteal(victim, self, WID_GRENADE_LAUNCHER, AID_ROCKETS, 5);
							I (g::parm0) = I (l_victim);
							I (g::parm1) = I (g::self);
							F (g::parm2) = 8.0f;
							I (g::parm3) = I (g::QVR_HS_LEFT_SHOULDER_HOLSTER_);
							F (g::parm4) = 5.0f;
							QCPP_CALL (371194, 5, qct::GremlinDoAmmoAndWeaponSteal);
							// else if(best == WID_ROCKET_LAUNCHER)
						}
						else
						{
							F (86278) = F (l_best) == 10.0f;
							if (I (86278))
							{
								// GremlinDoAmmoAndWeaponSteal(victim, self, WID_ROCKET_LAUNCHER, AID_ROCKETS, 5);
								I (g::parm0) = I (l_victim);
								I (g::parm1) = I (g::self);
								F (g::parm2) = 10.0f;
								I (g::parm3) = I (g::QVR_HS_LEFT_SHOULDER_HOLSTER_);
								F (g::parm4) = 5.0f;
								QCPP_CALL (371203, 5, qct::GremlinDoAmmoAndWeaponSteal);
								// else if(best == WID_LIGHTNING)
							}
							else
							{
								F (86278) = F (l_best) == 11.0f;
								if (I (86278))
								{
									// GremlinDoAmmoAndWeaponSteal(victim, self, WID_LIGHTNING, AID_CELLS, 40);
									I (g::parm0) = I (l_victim);
									I (g::parm1) = I (g::self);
									F (g::parm2) = 11.0f;
									I (g::parm3) = I (g::QVR_HS_RIGHT_SHOULDER_HOLSTER_);
									F (g::parm4) = 40.0f;
									QCPP_CALL (371212, 5, qct::GremlinDoAmmoAndWeaponSteal);
									// else if(best == WID_LASER_CANNON)
								}
								else
								{
									F (86278) = F (l_best) == 12.0f;
									if (I (86278))
									{
										// GremlinDoAmmoAndWeaponSteal(victim, self, WID_LASER_CANNON, AID_CELLS, 40);
										I (g::parm0) = I (l_victim);
										I (g::parm1) = I (g::self);
										F (g::parm2) = 12.0f;
										I (g::parm3) = I (g::QVR_HS_RIGHT_SHOULDER_HOLSTER_);
										F (g::parm4) = 40.0f;
										QCPP_CALL (371221, 5, qct::GremlinDoAmmoAndWeaponSteal);
										// else if(best == WID_PROXIMITY_GUN)
									}
									else
									{
										F (86278) = F (l_best) == 9.0f;
										if (I (86278))
										{
											// GremlinDoAmmoAndWeaponSteal(victim, self, WID_PROXIMITY_GUN, AID_ROCKETS, 5);
											I (g::parm0) = I (l_victim);
											I (g::parm1) = I (g::self);
											F (g::parm2) = 9.0f;
											I (g::parm3) = I (g::QVR_HS_LEFT_SHOULDER_HOLSTER_);
											F (g::parm4) = 5.0f;
											QCPP_CALL (371230, 5, qct::GremlinDoAmmoAndWeaponSteal);
										}
										// self.stoleweapon = TRUE;
									}
								}
							}
						}
					}
				}
			}
		}
	}
	I (86278) = QCPP_ADDRESS (I (g::self), fld::stoleweapon, 371231);
	QCPP_STOREP (I (86278), I (g::QVR_WEAPONMODE_CYCLEQUICKSLOT_));
	// self.attack_finished = time;
	I (86278) = QCPP_ADDRESS (I (g::self), fld::attack_finished, 371233);
	QCPP_STOREP (I (86278), I (g::time));
	// if(random() > 0.85)
	QCPP_BUILTIN (371235, 0, 7); // random
	F (86278) = F (l_return) > 0.850000024f;
	if (I (86278))
	{
		// self.lastvictim = victim;
		I (86278) = QCPP_ADDRESS (I (g::self), fld::lastvictim, 371238);
		QCPP_STOREP (I (86278), I (l_victim));
		// else
		// self.lastvictim = self;
	}
	else
	{
		I (86278) = QCPP_ADDRESS (I (g::self), fld::lastvictim, 371241);
		QCPP_STOREP (I (86278), I (g::self));
		// victim = GremlinFindVictim();
	}
	QCPP_CALL (371243, 0, qct::GremlinFindVictim);
	I (l_victim) = I (l_return);
	// if(victim != world)
	F (86278) = I (l_victim) != I (g::world);
	if (I (86278))
	{
		// self.enemy = victim;
		I (86278) = QCPP_ADDRESS (I (g::self), fld::enemy, 371247);
		QCPP_STOREP (I (86278), I (l_victim));
		// FoundTarget();
		QCPP_CALL (371249, 0, qct::FoundTarget);
		// self.attack_finished = time;
		I (86278) = QCPP_ADDRESS (I (g::self), fld::attack_finished, 371250);
		QCPP_STOREP (I (86278), I (g::time));
		// self.search_time = time + 1.0;
		F (86278) = F (g::time) + 1.0f;
		I (86279) = QCPP_ADDRESS (I (g::self), fld::search_time, 371253);
		QCPP_STOREP (I (86279), I (86278));
	}
	// return TRUE;
	QCPP_RETURN (g::QVR_WEAPONMODE_CYCLEQUICKSLOT_, 371255);
	return F (OFS_RETURN);
}

// hip_mon_grem.qc:295
float GremlinFindTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinFindTarget);
	const Ent self = game::self ();
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float dist, result, t0;
	int head, gorge;
	// if((self.stoleweapon==0) && time > self.wait)
	t0 = self->stoleweapon == 0.0f;
	if (QI (t0))
	{
		t1 = G->time > self->wait;
	}
	if (t0 && t1)
	{
		// self.wait = time + 1.0;
		t1 = QF (QCPP_ADDRESS (G->self, fld::wait, 371264));
		QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
		// dist = 2000;
		dist = 2000.0f;
		// gorge = world;
		gorge = G->world.ofs ();
		// head = nextent(world);
		head = bi::nextent (G->world).ofs ();
		// while(head!=world)
		for (;;)
		{
			frame.loop ();
			if (!(head != G->world.ofs ()))
				break;
			// if((head.health < 1) && (head.flags & (FL_MONSTER|FL_CLIENT)))
			t0 = E (head)->health < 1.0f;
			if (QI (t0))
			{
				t1 = (float)((int)E (head)->flags & (int)40.0f);
			}
			if (t0 && t1)
			{
				// result = fabs(head.origin_z - self.origin_z);
				result = qbi::fabs (E (head)->origin.z - self->origin.z);
				// if((visible(head)) && (result<80) && (head.gorging == FALSE) && (visible_distance<dist))
				t0 = qc::visible (self, Ent (head));
				t1 = result < 80.0f;
				t0 = (t0 && t1) && E (head)->gorging == G->cVR_OffHand;
				t1 = G->visible_distance < dist;
				if (t0 && t1)
				{
					// dist = visible_distance;
					dist = G->visible_distance;
					// gorge = head;
					gorge = head;
				}
				// head = nextent(head);
			}
			head = bi::nextent (Ent (head)).ofs ();
		}
		// }
		// if((gorge != world) && (dist < (700*random())))
		t0 = gorge != G->world.ofs ();
		if (QI (t0))
		{
			t1 = 700.0f * qbi::random ();
			t1 = dist < t1;
		}
		if (!(t0 && t1))
			goto s371340;
		// self.oldenemy = self.enemy;
		self.set (&qfields::oldenemy, self->enemy);
		// self.gorging = TRUE;
		self.set (&qfields::gorging, G->TRUE_);
		// self.enemy = gorge;
		self.set (&qfields::enemy, Ent (gorge));
		// self.search_time = time + 4.0;
		self.set (&qfields::search_time, G->time + 4.0f);
		// FoundTarget();
		qc::FoundTarget (self);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.stoleweapon)
	if (self->stoleweapon != 0.0f)
	{
		// head = GremlinFindVictim();
		head = qc::GremlinFindVictim (self).ofs ();
		// if(head != world)
		if (head != G->world.ofs ())
		{
			// self.enemy = head;
			self.set (&qfields::enemy, Ent (head));
			// FoundTarget();
			qc::FoundTarget (self);
			// self.attack_finished = time;
			self.set (&qfields::attack_finished, G->time);
			// self.search_time = time + 2.0;
			self.set (&qfields::search_time, G->time + 2.0f);
			// return TRUE;
			return G->TRUE_;
		}
		// result = FindTarget();
	}
s371340:
	result = qc::FindTarget ();
	// self.search_time = time + 2.0;
	self.set (&qfields::search_time, G->time + 2.0f);
	// return result;
	return result;
}

// hip_mon_grem.qc:358
void gremlin_walk (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk);
	bool t0;
	// movedist = dist;
	G->movedist = dist;
	// if(GremlinFindTarget ())
	t0 = qc::GremlinFindTarget () != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// movetogoal (dist);
	bi::movetogoal (dist);
	// };
}

// hip_mon_grem.qc:378
void gremlin_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand);
	float t0;
	// if(FindTarget ())
	t0 = qc::FindTarget () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(time > self.pausetime)
	if (G->time > E (G->self)->pausetime)
	{
		// self.th_walk();
		QCALLD (E (G->self)->th_walk);
		// return;
		return;
	}
	// };
}

// hip_mon_grem.qc:400
void gremlin_run (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run);
	float r, done, c, t1, t2;
	glm::vec3 d, ang, end;
	// if(self.watertype == CONTENT_LAVA)
	if (E (G->self)->watertype == G->CONTENT_LAVA_)
	{
		// T_Damage(self, world, world, 2000);
		qc::T_Damage (G->self, G->world, G->world, 2000.0f);
	}
	// movedist = dist;
	G->movedist = dist;
	// if(self.stoleweapon && self.weapon != WID_AXE)
	t1 = E (G->self)->stoleweapon;
	t2 = t1 != 0.0f;
	if (QI (t2))
	{
		t2 = E (G->self)->weapon != 2.0f;
	}
	if (t1 && t2)
	{
		// self.frame = self.frame + $grun1.asc - $run1.asc;
		game::self ().set (&qfields::frame, (E (G->self)->frame + 164.0f) - 29.0f);
	}
	// if(self.gorging)
	if (E (G->self)->gorging != 0.0f)
	{
		// traceline(self.origin, self.enemy.origin, TRUE, self);
		bi::traceline (E (G->self)->origin, E (E (G->self)->enemy)->origin, G->TRUE_, G->self);
		// if(trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// self.gorging = FALSE;
			game::self ().set (&qfields::gorging, 0.0f);
			// return;
			return;
		}
		// if(!visible(self.enemy))
		t1 = qc::visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		if (!QI (t1))
		{
			// self.gorging = FALSE;
			game::self ().set (&qfields::gorging, 0.0f);
			// return;
			return;
		}
		// r = vlen(self.enemy.origin - self.origin);
		r = qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin);
		// if(r < 130)
		if (r < 130.0f)
		{
			// ai_face();
			qc::ai_face (game::self ());
			// if(r < 45)
			if (r < 45.0f)
			{
				// self.vr_melee_begun = time; // VR: one attack's blows, one parry (combat.qc VR_Parry)
				game::self ().set (&qfields::vr_melee_begun, G->time);
				// vr_melee_begun_last = time;
				G->vr_melee_begun_last = G->time;
				// self.th_melee();
				QCALLD (E (G->self)->th_melee);
				// self.attack_state = AS_STRAIGHT;
				game::self ().set (&qfields::attack_state, G->TRUE_);
				// return;
				return;
			}
			// else if(walkmove(self.angles_y, dist) == FALSE)
			bi::walkmove (E (G->self)->angles.y, dist);
			if (F (OFS_RETURN) == G->cVR_OffHand)
			{
				// self.gorging = FALSE;
				game::self ().set (&qfields::gorging, 0.0f);
				// return;
				return;
			}
			// return;
			return;
		}
		// movetogoal (dist);      // done in C code...
		bi::movetogoal (dist);
		// };
		return;
	}
	// if(random()>0.97)
	t1 = qbi::random () > 0.970000029f;
	if (QI (t1))
	{
		// if(GremlinFindTarget())
		t1 = qc::GremlinFindTarget () != 0.0f;
		if (QI (t1))
		{
			// return;
			return;
		}
		// if(self.stoleweapon && self.weapon != WID_AXE)
	}
	t1 = E (G->self)->stoleweapon;
	t2 = t1 != 0.0f;
	if (QI (t2))
	{
		t2 = E (G->self)->weapon != 2.0f;
	}
	if (t1 && t2)
	{
		// if(self.enemy.health < 0 && self.enemy.classname == "player")
		t1 = E (E (G->self)->enemy)->health < 0.0f;
		if (QI (t1))
		{
			t2 = QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player);
		}
		if (t1 && t2)
		{
			// gremlin_glook1();
			qc::gremlin_glook1 ();
			// return;
			return;
		}
		// if(!GremlinCheckNoAmmo())
		t1 = qc::GremlinCheckNoAmmo (game::self ());
		if (!QI (t1))
		{
			// if(self.t_length==1)
			if (E (G->self)->t_length == 1.0f)
			{
				// remove(self.trigger_field);
				bi::remove (E (G->self)->trigger_field);
				// self.goalentity = self.enemy;
				game::self ().set (&qfields::goalentity, E (G->self)->enemy);
				// self.t_length = 0;
				game::self ().set (&qfields::t_length, 0.0f);
			}
			// return;
			return;
		}
		// r = vlen(self.enemy.origin - self.origin);
		r = qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin);
		// d = normalize(self.origin-self.enemy.origin);
		d = qbi::normalize (E (G->self)->origin - E (E (G->self)->enemy)->origin);
		// if(self.t_length == 0)
		if (E (G->self)->t_length == 0.0f)
		{
			// if(r<150)
			if (r < 150.0f)
			{
				// self.trigger_field = spawn();
				game::self ().set (&qfields::trigger_field, bi::spawn ());
				// setsize(self.trigger_field,'-1 -1 -1','1 1 1');
				bi::setsize (E (G->self)->trigger_field, glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
				// self.t_length = 1;
				game::self ().set (&qfields::t_length, 1.0f);
			}
			// if(self.t_length==1)
		}
		if (E (G->self)->t_length == 1.0f)
		{
			// if(r > 250)
			if (r > 250.0f)
			{
				// remove(self.trigger_field);
				bi::remove (E (G->self)->trigger_field);
				// self.goalentity = self.enemy;
				game::self ().set (&qfields::goalentity, E (G->self)->enemy);
				// self.t_length = 0;
				game::self ().set (&qfields::t_length, 0.0f);
				// else
				// if(r < 160)
			}
			else
			{
				if (r < 160.0f)
				{
					// vector end = self.enemy.origin;
					end = E (E (G->self)->enemy)->origin;
					// ang = vectoangles(d);
					ang = bi::vectoangles (d);
					// done = 0;
					done = 0.0f;
					// c = 0;
					c = 0.0f;
					// while(done == 0)
					for (;;)
					{
						frame.loop ();
						if (!(done == 0.0f))
							break;
						// makevectors(ang);
						bi::makevectors (ang);
						// end = self.enemy.origin + v_forward * 350;
						end = E (E (G->self)->enemy)->origin + (G->v_forward * 350.0f);
						// traceline(self.enemy.origin,end,FALSE,self);
						bi::traceline (E (E (G->self)->enemy)->origin, end, G->cVR_OffHand, G->self);
						// if(trace_fraction == 1.0)
						if (G->trace_fraction == 1.0f)
						{
							// traceline(self.origin,end,FALSE,self);
							bi::traceline (E (G->self)->origin, end, G->cVR_OffHand, G->self);
							// if(trace_fraction == 1.0)
							if (G->trace_fraction == 1.0f)
							{
								// done = 1;
								done = 1.0f;
							}
							// ang_y = anglemod(ang_y + 36);
						}
						ang.y = bi::anglemod (ang.y + 36.0f);
						// c = c + 1;
						c = c + 1.0f;
						// if(c == 10)
						if (!(c == 10.0f))
							continue;
						// done = 1;
						done = 1.0f;
					}
					// }
					// setorigin(self.trigger_field,end);
					bi::setorigin (E (G->self)->trigger_field, end);
				}
				// self.goalentity = self.trigger_field;
				game::self ().set (&qfields::goalentity, E (G->self)->trigger_field);
				// self.ideal_yaw = vectoyaw(normalize(self.goalentity.origin-self.origin));
				game::self ().set (&qfields::ideal_yaw,
				                   bi::vectoyaw (qbi::normalize (E (E (G->self)->goalentity)->origin - E (G->self)->origin)));
				// ChangeYaw();
				bi::ChangeYaw ();
				// movetogoal (dist);      // done in C code...
				bi::movetogoal (dist);
				// self.nextthink = time + 0.1;
				game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
				// return;
				return;
				// ai_run(dist);
			}
		}
	}
	qc::ai_run (dist);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// hip_mon_grem.qc:554
void gremlin_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand1);
	// void()   gremlin_stand1  =[ $stand1.asc, gremlin_stand2  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (0.0f, G->gremlin_stand2);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:555
void gremlin_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand2);
	// void()   gremlin_stand2  =[ $stand2.asc, gremlin_stand3  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (1.0f, G->gremlin_stand3);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:556
void gremlin_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand3);
	// void()   gremlin_stand3  =[ $stand3.asc, gremlin_stand4  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (2.0f, G->gremlin_stand4);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:557
void gremlin_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand4);
	// void()   gremlin_stand4  =[ $stand4.asc, gremlin_stand5  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (3.0f, G->gremlin_stand5);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:558
void gremlin_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand5);
	// void()   gremlin_stand5  =[ $stand5.asc, gremlin_stand6  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (4.0f, G->gremlin_stand6);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:559
void gremlin_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand6);
	// void()   gremlin_stand6  =[ $stand6.asc, gremlin_stand7  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (5.0f, G->gremlin_stand7);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:560
void gremlin_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand7);
	// void()   gremlin_stand7  =[ $stand7.asc, gremlin_stand8  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (6.0f, G->gremlin_stand8);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:561
void gremlin_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand8);
	// void()   gremlin_stand8  =[ $stand8.asc, gremlin_stand9  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (7.0f, G->gremlin_stand9);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:562
void gremlin_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand9);
	// void()   gremlin_stand9  =[ $stand9.asc, gremlin_stand10 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (8.0f, G->gremlin_stand10);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:563
void gremlin_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand10);
	// void()   gremlin_stand10 =[ $stand10.asc,   gremlin_stand11 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (9.0f, G->gremlin_stand11);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:564
void gremlin_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand11);
	// void()   gremlin_stand11 =[ $stand11.asc,   gremlin_stand12 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (10.0f, G->gremlin_stand12);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:565
void gremlin_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand12);
	// void()   gremlin_stand12 =[ $stand12.asc,   gremlin_stand13 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (11.0f, G->gremlin_stand13);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:566
void gremlin_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand13);
	// void()   gremlin_stand13 =[ $stand13.asc,   gremlin_stand14 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (12.0f, G->gremlin_stand14);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:567
void gremlin_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand14);
	// void()   gremlin_stand14 =[ $stand14.asc,   gremlin_stand15 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (13.0f, G->gremlin_stand15);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:568
void gremlin_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand15);
	// void()   gremlin_stand15 =[ $stand15.asc,   gremlin_stand16 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (14.0f, G->gremlin_stand16);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:569
void gremlin_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand16);
	// void()   gremlin_stand16 =[ $stand16.asc,   gremlin_stand17 ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (15.0f, G->gremlin_stand17);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:570
void gremlin_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_stand17);
	// void()   gremlin_stand17 =[ $stand17.asc,   gremlin_stand1  ] {gremlin_stand();self.nextthink = time + 0.2;};
	game::self ().state (16.0f, G->gremlin_stand1);
	qc::gremlin_stand ();
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:572
void gremlin_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk1);
	bool t0;
	// void()   gremlin_walk1 =[ $walk1.asc,      gremlin_walk2 ] {
	game::self ().state (17.0f, G->gremlin_walk2);
	// if(random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "grem/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::grem_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// gremlin_walk(8);};
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:576
void gremlin_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk2);
	// void()   gremlin_walk2 =[ $walk2.asc,      gremlin_walk3 ] {gremlin_walk(8);};
	game::self ().state (18.0f, G->gremlin_walk3);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:577
void gremlin_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk3);
	// void()   gremlin_walk3 =[ $walk3.asc,      gremlin_walk4 ] {gremlin_walk(8);};
	game::self ().state (19.0f, G->gremlin_walk4);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:578
void gremlin_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk4);
	// void()   gremlin_walk4 =[ $walk4.asc,      gremlin_walk5 ] {gremlin_walk(8);};
	game::self ().state (20.0f, G->gremlin_walk5);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:579
void gremlin_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk5);
	// void()   gremlin_walk5 =[ $walk5.asc,      gremlin_walk6 ] {gremlin_walk(8);};
	game::self ().state (21.0f, G->gremlin_walk6);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:580
void gremlin_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk6);
	// void()   gremlin_walk6 =[ $walk6.asc,      gremlin_walk7 ] {gremlin_walk(8);};
	game::self ().state (22.0f, G->gremlin_walk7);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:581
void gremlin_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk7);
	// void()   gremlin_walk7 =[ $walk7.asc,      gremlin_walk8 ] {gremlin_walk(8);};
	game::self ().state (23.0f, G->gremlin_walk8);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:582
void gremlin_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk8);
	// void()   gremlin_walk8 =[ $walk8.asc,      gremlin_walk9 ] {gremlin_walk(8);};
	game::self ().state (24.0f, G->gremlin_walk9);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:583
void gremlin_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk9);
	// void()   gremlin_walk9 =[ $walk9.asc,      gremlin_walk10 ] {gremlin_walk(8);};
	game::self ().state (25.0f, G->gremlin_walk10);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:584
void gremlin_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk10);
	// void()   gremlin_walk10 =[ $walk10.asc,      gremlin_walk11 ] {gremlin_walk(8);};
	game::self ().state (26.0f, G->gremlin_walk11);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:585
void gremlin_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk11);
	// void()   gremlin_walk11 =[ $walk11.asc,      gremlin_walk12 ] {gremlin_walk(8);};
	game::self ().state (27.0f, G->gremlin_walk12);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:586
void gremlin_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_walk12);
	// void()   gremlin_walk12 =[ $walk12.asc,      gremlin_walk1 ] {gremlin_walk(8);};
	game::self ().state (28.0f, G->gremlin_walk1);
	qc::gremlin_walk (8.0f);
}

// hip_mon_grem.qc:588
void gremlin_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run1);
	bool t0;
	// void()   gremlin_run1 =[ $run1.asc,      gremlin_run2 ] {
	game::self ().state (29.0f, G->gremlin_run2);
	// if(random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "grem/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::grem_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// gremlin_run(0);};
	qc::gremlin_run (0.0f);
}

// hip_mon_grem.qc:592
void gremlin_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run2);
	// void()   gremlin_run2 =[ $run2.asc,      gremlin_run3 ] {gremlin_run(8);};
	game::self ().state (30.0f, G->gremlin_run3);
	qc::gremlin_run (8.0f);
}

// hip_mon_grem.qc:593
void gremlin_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run3);
	// void()   gremlin_run3 =[ $run3.asc,      gremlin_run4 ] {gremlin_run(12);};
	game::self ().state (31.0f, G->gremlin_run4);
	qc::gremlin_run (12.0f);
}

// hip_mon_grem.qc:594
void gremlin_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run4);
	// void()   gremlin_run4 =[ $run4.asc,      gremlin_run5 ] {gremlin_run(16);};
	game::self ().state (32.0f, G->gremlin_run5);
	qc::gremlin_run (16.0f);
}

// hip_mon_grem.qc:595
void gremlin_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run5);
	// void()   gremlin_run5 =[ $run5.asc,      gremlin_run6 ] {gremlin_run(16);};
	game::self ().state (33.0f, G->gremlin_run6);
	qc::gremlin_run (16.0f);
}

// hip_mon_grem.qc:596
void gremlin_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run6);
	// void()   gremlin_run6 =[ $run6.asc,      gremlin_run7 ] {gremlin_run(12);};
	game::self ().state (34.0f, G->gremlin_run7);
	qc::gremlin_run (12.0f);
}

// hip_mon_grem.qc:597
void gremlin_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run7);
	// void()   gremlin_run7 =[ $run7.asc,      gremlin_run8 ] {gremlin_run(8);};
	game::self ().state (35.0f, G->gremlin_run8);
	qc::gremlin_run (8.0f);
}

// hip_mon_grem.qc:598
void gremlin_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run8);
	// void()   gremlin_run8 =[ $run8.asc,      gremlin_run9 ] {gremlin_run(0);};
	game::self ().state (36.0f, G->gremlin_run9);
	qc::gremlin_run (0.0f);
}

// hip_mon_grem.qc:599
void gremlin_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run9);
	// void()   gremlin_run9 =[ $run9.asc,      gremlin_run10 ] {gremlin_run(8);};
	game::self ().state (37.0f, G->gremlin_run10);
	qc::gremlin_run (8.0f);
}

// hip_mon_grem.qc:600
void gremlin_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run10);
	// void()   gremlin_run10 =[ $run10.asc,      gremlin_run11 ] {gremlin_run(12);};
	game::self ().state (38.0f, G->gremlin_run11);
	qc::gremlin_run (12.0f);
}

// hip_mon_grem.qc:601
void gremlin_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run11);
	// void()   gremlin_run11 =[ $run11.asc,      gremlin_run12 ] {gremlin_run(16);};
	game::self ().state (39.0f, G->gremlin_run12);
	qc::gremlin_run (16.0f);
}

// hip_mon_grem.qc:602
void gremlin_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run12);
	// void()   gremlin_run12 =[ $run12.asc,      gremlin_run1 ] {gremlin_run(16);};
	game::self ().state (40.0f, G->gremlin_run1);
	qc::gremlin_run (16.0f);
}

// hip_mon_grem.qc:603
void gremlin_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run13);
	// void()   gremlin_run13 =[ $run13.asc,      gremlin_run14 ] {gremlin_run(12);};
	game::self ().state (41.0f, G->gremlin_run14);
	qc::gremlin_run (12.0f);
}

// hip_mon_grem.qc:604
void gremlin_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run14);
	// void()   gremlin_run14 =[ $run14.asc,      gremlin_run15 ] {gremlin_run(8);};
	game::self ().state (42.0f, G->gremlin_run15);
	qc::gremlin_run (8.0f);
}

// hip_mon_grem.qc:605
void gremlin_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_run15);
	// void()   gremlin_run15 =[ $run15.asc,      gremlin_run1 ] {gremlin_run(0);};
	game::self ().state (43.0f, G->gremlin_run1);
	qc::gremlin_run (0.0f);
}

// hip_mon_grem.qc:607
void gremlin_jump1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump1);
	// void()   gremlin_jump1   =[ $jump1.asc,     gremlin_jump2   ] {ai_face();};
	self.state (44.0f, G->gremlin_jump2);
	qc::ai_face (self);
}

// hip_mon_grem.qc:608
void gremlin_jump2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump2);
	// void()   gremlin_jump2   =[ $jump2.asc,     gremlin_jump3   ] {ai_face();};
	self.state (45.0f, G->gremlin_jump3);
	qc::ai_face (self);
}

// hip_mon_grem.qc:609
void gremlin_jump3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump3);
	// void()   gremlin_jump3   =[ $jump3.asc,     gremlin_jump4   ] {ai_face();};
	self.state (46.0f, G->gremlin_jump4);
	qc::ai_face (self);
}

// hip_mon_grem.qc:610
void gremlin_jump4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump4);
	// void()   gremlin_jump4   =[ $jump4.asc,     gremlin_jump5   ] {ai_face();};
	self.state (47.0f, G->gremlin_jump5);
	qc::ai_face (self);
}

// hip_mon_grem.qc:611
void gremlin_jump5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump5);
	// void()   gremlin_jump5   =[ $jump5.asc,     gremlin_jump6   ]
	game::self ().state (48.0f, G->gremlin_jump6);
	// ai_face();
	qc::ai_face (game::self ());
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.touch = Gremlin_JumpTouch;
		game::self ().set (&qfields::touch, G->Gremlin_JumpTouch);
		// makevectors(self.angles);
		bi::makevectors (E (G->self)->angles);
		// self.origin_z = self.origin_z + 1;
		QSETF (G->self, fld::origin_z, 371837, E (G->self)->origin.z + 1.0f);
		// self.velocity = v_forward * 300 + '0 0 300';
		game::self ().set (&qfields::velocity, (G->v_forward * 300.0f) + glm::vec3 (0.0f, 0.0f, 300.0f));
		// self.flags = self.flags - FL_ONGROUND;
		game::self ().set (&qfields::flags, E (G->self)->flags - G->FL_ONGROUND_);
		// };
		return;
	}
	// gremlin_run1();
	qc::gremlin_run1 ();
	// };
}

// hip_mon_grem.qc:628
void gremlin_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump6);
	// void()   gremlin_jump6   =[ $jump6.asc,     gremlin_jump7   ] {};
	game::self ().state (49.0f, G->gremlin_jump7);
}

// hip_mon_grem.qc:629
void gremlin_jump7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump7);
	// void()   gremlin_jump7   =[ $jump7.asc,     gremlin_jump8   ] {};
	game::self ().state (50.0f, G->gremlin_jump8);
}

// hip_mon_grem.qc:630
void gremlin_jump8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump8);
	// void()   gremlin_jump8   =[ $jump8.asc,     gremlin_jump9   ] {};
	game::self ().state (51.0f, G->gremlin_jump9);
}

// hip_mon_grem.qc:631
void gremlin_jump9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump9);
	// void()   gremlin_jump9   =[ $jump9.asc,     gremlin_jump10   ] {};
	game::self ().state (52.0f, G->gremlin_jump10);
}

// hip_mon_grem.qc:632
void gremlin_jump10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump10);
	// void()   gremlin_jump10   =[ $jump10.asc,     gremlin_jump11   ] {};
	game::self ().state (53.0f, G->gremlin_jump11);
}

// hip_mon_grem.qc:633
void gremlin_jump11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump11);
	// void()   gremlin_jump11   =[ $jump11.asc,     gremlin_jump1   ]
	self.state (54.0f, G->gremlin_jump1);
	// self.nextthink = time + 3;
	self.set (&qfields::nextthink, G->time + 3.0f);
	// };
}

// hip_mon_grem.qc:639
void gremlin_jump12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump12);
	// void()   gremlin_jump12   =[ $jump12.asc,    gremlin_jump13  ] {};
	game::self ().state (55.0f, G->gremlin_jump13);
}

// hip_mon_grem.qc:640
void gremlin_jump13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump13);
	// void()   gremlin_jump13   =[ $jump13.asc,    gremlin_jump14  ] {};
	game::self ().state (56.0f, G->gremlin_jump14);
}

// hip_mon_grem.qc:641
void gremlin_jump14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump14);
	// void()   gremlin_jump14   =[ $jump14.asc,    gremlin_jump15  ] {};
	game::self ().state (57.0f, G->gremlin_jump15);
}

// hip_mon_grem.qc:642
void gremlin_jump15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump15);
	// void()   gremlin_jump15   =[ $jump15.asc,    gremlin_jump16  ] {};
	game::self ().state (58.0f, G->gremlin_jump16);
}

// hip_mon_grem.qc:643
void gremlin_jump16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_jump16);
	// void()   gremlin_jump16   =[ $jump16.asc,    gremlin_run1 ] {};
	game::self ().state (59.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:645
void gremlin_shot1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_shot1);
	// void()   gremlin_shot1 = [$gfire1.asc, gremlin_shot2   ] {self.effects = self.effects | EF_MUZZLEFLASH;};
	self.state (135.0f, G->gremlin_shot2);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// hip_mon_grem.qc:646
void gremlin_shot2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_shot2);
	// void()   gremlin_shot2 = [$gfire2.asc, gremlin_shot3   ] {};
	game::self ().state (136.0f, G->gremlin_shot3);
}

// hip_mon_grem.qc:647
void gremlin_shot3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_shot3);
	// void()   gremlin_shot3 = [$gfire3.asc, gremlin_shot4   ] {};
	game::self ().state (137.0f, G->gremlin_shot4);
}

// hip_mon_grem.qc:648
void gremlin_shot4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_shot4);
	// void()   gremlin_shot4 = [$gfire4.asc, gremlin_shot5   ] {};
	game::self ().state (138.0f, G->gremlin_shot5);
}

// hip_mon_grem.qc:649
void gremlin_shot5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_shot5);
	// void()   gremlin_shot5 = [$gfire5.asc, gremlin_shot6   ] {};
	game::self ().state (139.0f, G->gremlin_shot6);
}

// hip_mon_grem.qc:650
void gremlin_shot6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_shot6);
	// void()   gremlin_shot6 = [$gfire6.asc, gremlin_run1   ] {};
	game::self ().state (140.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:656
void gremlin_nail1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_nail1);
	const Ent self = game::self ();
	// void() gremlin_nail1   =[$gfire1.asc, gremlin_nail2  ]
	self.state (135.0f, G->gremlin_nail2);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:661
void gremlin_nail2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_nail2);
	const Ent self = game::self ();
	// void() gremlin_nail2   =[$gfire1.asc, gremlin_nail3  ]
	self.state (135.0f, G->gremlin_nail3);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:666
void gremlin_nail3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_nail3);
	const Ent self = game::self ();
	// void() gremlin_nail3   =[$gfire1.asc, gremlin_nail4  ]
	self.state (135.0f, G->gremlin_nail4);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:671
void gremlin_nail4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_nail4);
	const Ent self = game::self ();
	// void() gremlin_nail4   =[$gfire1.asc, gremlin_nail5  ]
	self.state (135.0f, G->gremlin_nail5);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:676
void gremlin_nail5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_nail5);
	const Ent self = game::self ();
	// void() gremlin_nail5   =[$gfire1.asc, gremlin_nail6  ]
	self.state (135.0f, G->gremlin_nail6);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:681
void gremlin_nail6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_nail6);
	const Ent self = game::self ();
	// void() gremlin_nail6   =[$gfire1.asc, gremlin_nail7  ]
	self.state (135.0f, G->gremlin_nail7);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:686
void gremlin_nail7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_nail7);
	// void() gremlin_nail7 = [$gfire1.asc, gremlin_run1   ] {};
	game::self ().state (135.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:691
void gremlin_laser1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_laser1);
	// void() gremlin_laser1   =[$gfire1.asc, gremlin_laser2  ]
	self.state (135.0f, G->gremlin_laser2);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:696
void gremlin_laser2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_laser2);
	// void() gremlin_laser2   =[$gfire1.asc, gremlin_laser3  ]
	self.state (135.0f, G->gremlin_laser3);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:701
void gremlin_laser3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_laser3);
	// void() gremlin_laser3   =[$gfire1.asc, gremlin_laser4  ]
	self.state (135.0f, G->gremlin_laser4);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:706
void gremlin_laser4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_laser4);
	// void() gremlin_laser4   =[$gfire1.asc, gremlin_laser5  ]
	self.state (135.0f, G->gremlin_laser5);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:711
void gremlin_laser5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_laser5);
	// void() gremlin_laser5   =[$gfire1.asc, gremlin_laser6  ]
	self.state (135.0f, G->gremlin_laser6);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:716
void gremlin_laser6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_laser6);
	// void() gremlin_laser6   =[$gfire1.asc, gremlin_laser7  ]
	self.state (135.0f, G->gremlin_laser7);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:721
void gremlin_laser7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_laser7);
	// void() gremlin_laser7 = [$gfire1.asc, gremlin_run1   ] {};
	game::self ().state (135.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:726
void gremlin_light1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_light1);
	// void() gremlin_light1   =[$gfire1.asc, gremlin_light2  ]
	game::self ().state (135.0f, G->gremlin_light2);
	// Gremlin_FireLightningGun();
	qc::Gremlin_FireLightningGun ();
	// };
}

// hip_mon_grem.qc:730
void gremlin_light2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_light2);
	// void() gremlin_light2 = [$gfire1.asc, gremlin_light3   ]
	game::self ().state (135.0f, G->gremlin_light3);
	// Gremlin_FireLightningGun();
	qc::Gremlin_FireLightningGun ();
	// };
}

// hip_mon_grem.qc:734
void gremlin_light3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_light3);
	// void() gremlin_light3   =[$gfire1.asc, gremlin_light4  ]
	game::self ().state (135.0f, G->gremlin_light4);
	// Gremlin_FireLightningGun();
	qc::Gremlin_FireLightningGun ();
	// };
}

// hip_mon_grem.qc:738
void gremlin_light4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_light4);
	// void() gremlin_light4 = [$gfire1.asc, gremlin_light5   ]
	game::self ().state (135.0f, G->gremlin_light5);
	// Gremlin_FireLightningGun();
	qc::Gremlin_FireLightningGun ();
	// };
}

// hip_mon_grem.qc:742
void gremlin_light5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_light5);
	// void() gremlin_light5 = [$gfire1.asc, gremlin_run1   ] {};
	game::self ().state (135.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:746
void gremlin_rocket1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_rocket1);
	// void()   gremlin_rocket1 = [$gfire1.asc, gremlin_rocket2   ] {self.effects = self.effects | EF_MUZZLEFLASH;};
	self.state (135.0f, G->gremlin_rocket2);
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
}

// hip_mon_grem.qc:747
void gremlin_rocket2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_rocket2);
	// void()   gremlin_rocket2 = [$gfire2.asc, gremlin_rocket3   ] {};
	game::self ().state (136.0f, G->gremlin_rocket3);
}

// hip_mon_grem.qc:748
void gremlin_rocket3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_rocket3);
	// void()   gremlin_rocket3 = [$gfire3.asc, gremlin_rocket4   ] {};
	game::self ().state (137.0f, G->gremlin_rocket4);
}

// hip_mon_grem.qc:749
void gremlin_rocket4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_rocket4);
	// void()   gremlin_rocket4 = [$gfire4.asc, gremlin_rocket5   ] {};
	game::self ().state (138.0f, G->gremlin_rocket5);
}

// hip_mon_grem.qc:750
void gremlin_rocket5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_rocket5);
	// void()   gremlin_rocket5 = [$gfire5.asc, gremlin_rocket6   ] {};
	game::self ().state (139.0f, G->gremlin_rocket6);
}

// hip_mon_grem.qc:751
void gremlin_rocket6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_rocket6);
	// void()   gremlin_rocket6 = [$gfire6.asc, gremlin_run1   ] {};
	game::self ().state (140.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:753
void gremlin_lunge1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge1);
	// void()   gremlin_lunge1   =[ $lunge1.asc,     gremlin_lunge2   ] {ai_charge(0);};
	self.state (124.0f, G->gremlin_lunge2);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:754
void gremlin_lunge2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge2);
	// void()   gremlin_lunge2   =[ $lunge2.asc,     gremlin_lunge3   ] {ai_charge(0);};
	self.state (125.0f, G->gremlin_lunge3);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:755
void gremlin_lunge3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge3);
	// void()   gremlin_lunge3   =[ $lunge3.asc,     gremlin_lunge4   ] {ai_charge(0);};
	self.state (126.0f, G->gremlin_lunge4);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:756
void gremlin_lunge4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge4);
	// void()   gremlin_lunge4   =[ $lunge4.asc,     gremlin_lunge5   ] {ai_charge(0);};
	self.state (127.0f, G->gremlin_lunge5);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:757
void gremlin_lunge5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge5);
	// void()   gremlin_lunge5   =[ $lunge5.asc,     gremlin_lunge6   ] {ai_charge(0);};
	self.state (128.0f, G->gremlin_lunge6);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:758
void gremlin_lunge6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge6);
	// void()   gremlin_lunge6   =[ $lunge6.asc,     gremlin_lunge7   ] {ai_charge(0);};
	self.state (129.0f, G->gremlin_lunge7);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:759
void gremlin_lunge7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge7);
	// void()   gremlin_lunge7   =[ $lunge7.asc,     gremlin_lunge8   ] {ai_charge(15);};
	self.state (130.0f, G->gremlin_lunge8);
	qc::ai_charge (self, 15.0f);
}

// hip_mon_grem.qc:760
void gremlin_lunge8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge8);
	// void()   gremlin_lunge8   =[ $lunge8.asc,     gremlin_lunge9   ] {ai_charge(0);Gremlin_Melee(0);};
	game::self ().state (131.0f, G->gremlin_lunge9);
	qc::ai_charge (game::self (), 0.0f);
	qc::Gremlin_Melee (0.0f);
}

// hip_mon_grem.qc:761
void gremlin_lunge9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge9);
	// void()   gremlin_lunge9   =[ $lunge9.asc,     gremlin_lunge10] {ai_charge(0);};
	self.state (132.0f, G->gremlin_lunge10);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:762
void gremlin_lunge10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge10);
	// void()   gremlin_lunge10  =[ $lunge10.asc,    gremlin_lunge11] {ai_charge(0);};
	self.state (133.0f, G->gremlin_lunge11);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:763
void gremlin_lunge11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_lunge11);
	// void()   gremlin_lunge11  =[ $lunge11.asc,    gremlin_run1] {ai_charge(0);};
	self.state (134.0f, G->gremlin_run1);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:765
void gremlin_claw1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw1);
	// void()   gremlin_claw1   =[ $attk1.asc,     gremlin_claw2   ] {ai_charge(0);};
	self.state (60.0f, G->gremlin_claw2);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:766
void gremlin_claw2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw2);
	// void()   gremlin_claw2   =[ $attk2.asc,     gremlin_claw3   ] {ai_charge(0);};
	self.state (61.0f, G->gremlin_claw3);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:767
void gremlin_claw3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw3);
	// void()   gremlin_claw3   =[ $attk3.asc,     gremlin_claw4   ] {ai_charge(0);};
	self.state (62.0f, G->gremlin_claw4);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:768
void gremlin_claw4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw4);
	// void()   gremlin_claw4   =[ $attk4.asc,     gremlin_claw5   ] {ai_charge(0);};
	self.state (63.0f, G->gremlin_claw5);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:769
void gremlin_claw5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw5);
	// void()   gremlin_claw5   =[ $attk5.asc,     gremlin_claw6   ] {ai_charge(0);};
	self.state (64.0f, G->gremlin_claw6);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:770
void gremlin_claw6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw6);
	// void()   gremlin_claw6   =[ $attk6.asc,     gremlin_claw7   ] {ai_charge(0);Gremlin_Melee(200);};
	game::self ().state (65.0f, G->gremlin_claw7);
	qc::ai_charge (game::self (), 0.0f);
	qc::Gremlin_Melee (200.0f);
}

// hip_mon_grem.qc:771
void gremlin_claw7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw7);
	// void()   gremlin_claw7   =[ $attk7.asc,     gremlin_claw8   ] {ai_charge(15);};
	self.state (66.0f, G->gremlin_claw8);
	qc::ai_charge (self, 15.0f);
}

// hip_mon_grem.qc:772
void gremlin_claw8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw8);
	// void()   gremlin_claw8   =[ $attk8.asc,     gremlin_claw9   ] {ai_charge(0);};
	self.state (67.0f, G->gremlin_claw9);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:773
void gremlin_claw9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw9);
	// void()   gremlin_claw9   =[ $attk9.asc,     gremlin_claw10] {ai_charge(0);};
	self.state (68.0f, G->gremlin_claw10);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:774
void gremlin_claw10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw10);
	// void()   gremlin_claw10  =[ $attk10.asc,    gremlin_claw11] {ai_charge(0);};
	self.state (69.0f, G->gremlin_claw11);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:775
void gremlin_claw11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_claw11);
	// void()   gremlin_claw11  =[ $attk11.asc,    gremlin_run1] {ai_charge(0);};
	self.state (70.0f, G->gremlin_run1);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:777
void gremlin_gorge1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge1);
	// void()   gremlin_gorge1   =[ $maul1.asc,     gremlin_gorge2] {ai_charge(1);};
	self.state (71.0f, G->gremlin_gorge2);
	qc::ai_charge (self, 1.0f);
}

// hip_mon_grem.qc:778
void gremlin_gorge2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge2);
	// void()   gremlin_gorge2   =[ $maul2.asc,     gremlin_gorge3] {ai_charge(1);};
	self.state (72.0f, G->gremlin_gorge3);
	qc::ai_charge (self, 1.0f);
}

// hip_mon_grem.qc:779
void gremlin_gorge3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge3);
	// void()   gremlin_gorge3   =[ $maul3.asc,     gremlin_gorge4] {ai_charge(2);};
	self.state (73.0f, G->gremlin_gorge4);
	qc::ai_charge (self, 2.0f);
}

// hip_mon_grem.qc:780
void gremlin_gorge4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge4);
	// void()   gremlin_gorge4   =[ $maul4.asc,     gremlin_gorge5] {ai_charge(0);};
	self.state (74.0f, G->gremlin_gorge5);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:781
void gremlin_gorge5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge5);
	// void()   gremlin_gorge5   =[ $maul5.asc,     gremlin_gorge6] {ai_charge(0);};
	self.state (75.0f, G->gremlin_gorge6);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:782
void gremlin_gorge6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge6);
	// void()   gremlin_gorge6   =[ $maul6.asc,     gremlin_gorge7] {ai_charge(0);Gremlin_Gorge(200);};
	game::self ().state (76.0f, G->gremlin_gorge7);
	qc::ai_charge (game::self (), 0.0f);
	qc::Gremlin_Gorge (200.0f);
}

// hip_mon_grem.qc:783
void gremlin_gorge7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge7);
	// void()   gremlin_gorge7   =[ $maul7.asc,     gremlin_gorge8] {ai_charge(0);};
	self.state (77.0f, G->gremlin_gorge8);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:784
void gremlin_gorge8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge8);
	// void()   gremlin_gorge8   =[ $maul8.asc,     gremlin_gorge9] {ai_charge(0);Gremlin_Gorge(-200);};
	game::self ().state (78.0f, G->gremlin_gorge9);
	qc::ai_charge (game::self (), 0.0f);
	qc::Gremlin_Gorge (-200.0f);
}

// hip_mon_grem.qc:785
void gremlin_gorge9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge9);
	// void()   gremlin_gorge9   =[ $maul9.asc,     gremlin_gorge10] {ai_charge(0);};
	self.state (79.0f, G->gremlin_gorge10);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:786
void gremlin_gorge10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge10);
	// void()   gremlin_gorge10   =[ $maul10.asc,     gremlin_gorge11] {ai_charge(0);};
	self.state (80.0f, G->gremlin_gorge11);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:787
void gremlin_gorge11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge11);
	// void()   gremlin_gorge11   =[ $maul11.asc,     gremlin_gorge12] {ai_charge(0);};
	self.state (81.0f, G->gremlin_gorge12);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:788
void gremlin_gorge12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge12);
	// void()   gremlin_gorge12   =[ $maul12.asc,     gremlin_gorge13] {ai_charge(0);};
	self.state (82.0f, G->gremlin_gorge13);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:789
void gremlin_gorge13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gorge13);
	// void()   gremlin_gorge13   =[ $maul13.asc,     gremlin_gorge1] {ai_charge(0);};
	self.state (83.0f, G->gremlin_gorge1);
	qc::ai_charge (self, 0.0f);
}

// hip_mon_grem.qc:791
void gremlin_look1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look1);
	// void()   gremlin_look1   =[ $look1.asc,     gremlin_look2] {self.nextthink = time + 0.2;};
	self.state (90.0f, G->gremlin_look2);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:792
void gremlin_look2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look2);
	// void()   gremlin_look2   =[ $look2.asc,     gremlin_look3] {self.nextthink = time + 0.2;};
	self.state (91.0f, G->gremlin_look3);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:793
void gremlin_look3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look3);
	// void()   gremlin_look3   =[ $look3.asc,     gremlin_look4] {self.nextthink = time + 0.2;};
	self.state (92.0f, G->gremlin_look4);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:794
void gremlin_look4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look4);
	// void()   gremlin_look4   =[ $look4.asc,     gremlin_look5] {self.nextthink = time + 0.2;};
	self.state (93.0f, G->gremlin_look5);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:795
void gremlin_look5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look5);
	// void()   gremlin_look5   =[ $look5.asc,     gremlin_look6] {self.nextthink = time + 0.2;};
	self.state (94.0f, G->gremlin_look6);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:796
void gremlin_look6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look6);
	// void()   gremlin_look6   =[ $look6.asc,     gremlin_look7] {self.nextthink = time + 0.2;};
	self.state (95.0f, G->gremlin_look7);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:797
void gremlin_look7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look7);
	// void()   gremlin_look7   =[ $look7.asc,     gremlin_look8] {self.nextthink = time + 0.2;};
	self.state (96.0f, G->gremlin_look8);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:798
void gremlin_look8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look8);
	// void()   gremlin_look8   =[ $look8.asc,     gremlin_look9] {self.nextthink = time + 0.2;};
	self.state (97.0f, G->gremlin_look9);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// hip_mon_grem.qc:799
void gremlin_look9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_look9);
	// void()   gremlin_look9   =[ $look9.asc,     gremlin_run1]
	game::self ().state (98.0f, G->gremlin_run1);
	// if(self.oldenemy.health > 0)
	if (E (E (G->self)->oldenemy)->health > 0.0f)
	{
		// self.enemy = self.oldenemy;
		game::self ().set (&qfields::enemy, E (G->self)->oldenemy);
		// HuntTarget();
		qc::HuntTarget (game::self ());
		// };
		return;
	}
	// if(self.movetarget)
	if (E (G->self)->movetarget)
	{
		// self.th_walk();
		QCALLD (E (G->self)->th_walk);
		// };
		return;
	}
	// self.th_stand();
	QCALLD (E (G->self)->th_stand);
	// };
}

// hip_mon_grem.qc:817
void gremlin_glook1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook1);
	// void()   gremlin_glook1   =[ $glook1.asc,     gremlin_glook2] {};
	game::self ().state (141.0f, G->gremlin_glook2);
}

// hip_mon_grem.qc:818
void gremlin_glook2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook2);
	// void()   gremlin_glook2   =[ $glook2.asc,     gremlin_glook3] {};
	game::self ().state (142.0f, G->gremlin_glook3);
}

// hip_mon_grem.qc:819
void gremlin_glook3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook3);
	// void()   gremlin_glook3   =[ $glook3.asc,     gremlin_glook4] {};
	game::self ().state (143.0f, G->gremlin_glook4);
}

// hip_mon_grem.qc:820
void gremlin_glook4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook4);
	// void()   gremlin_glook4   =[ $glook4.asc,     gremlin_glook5] {};
	game::self ().state (144.0f, G->gremlin_glook5);
}

// hip_mon_grem.qc:821
void gremlin_glook5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook5);
	// void()   gremlin_glook5   =[ $glook5.asc,     gremlin_glook6] {};
	game::self ().state (145.0f, G->gremlin_glook6);
}

// hip_mon_grem.qc:822
void gremlin_glook6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook6);
	// void()   gremlin_glook6   =[ $glook6.asc,     gremlin_glook7] {};
	game::self ().state (146.0f, G->gremlin_glook7);
}

// hip_mon_grem.qc:823
void gremlin_glook7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook7);
	// void()   gremlin_glook7   =[ $glook7.asc,     gremlin_glook8] {};
	game::self ().state (147.0f, G->gremlin_glook8);
}

// hip_mon_grem.qc:824
void gremlin_glook8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook8);
	// void()   gremlin_glook8   =[ $glook8.asc,     gremlin_glook9] {};
	game::self ().state (148.0f, G->gremlin_glook9);
}

// hip_mon_grem.qc:825
void gremlin_glook9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook9);
	// void()   gremlin_glook9   =[ $glook9.asc,     gremlin_glook10] {};
	game::self ().state (149.0f, G->gremlin_glook10);
}

// hip_mon_grem.qc:826
void gremlin_glook10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook10);
	// void()   gremlin_glook10   =[ $glook10.asc,     gremlin_glook11] {};
	game::self ().state (150.0f, G->gremlin_glook11);
}

// hip_mon_grem.qc:827
void gremlin_glook11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook11);
	// void()   gremlin_glook11   =[ $glook11.asc,     gremlin_glook12] {};
	game::self ().state (151.0f, G->gremlin_glook12);
}

// hip_mon_grem.qc:828
void gremlin_glook12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook12);
	// void()   gremlin_glook12   =[ $glook12.asc,     gremlin_glook13] {};
	game::self ().state (152.0f, G->gremlin_glook13);
}

// hip_mon_grem.qc:829
void gremlin_glook13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook13);
	// void()   gremlin_glook13   =[ $glook13.asc,     gremlin_glook14] {};
	game::self ().state (153.0f, G->gremlin_glook14);
}

// hip_mon_grem.qc:830
void gremlin_glook14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook14);
	// void()   gremlin_glook14   =[ $glook14.asc,     gremlin_glook15] {};
	game::self ().state (154.0f, G->gremlin_glook15);
}

// hip_mon_grem.qc:831
void gremlin_glook15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook15);
	// void()   gremlin_glook15   =[ $glook15.asc,     gremlin_glook16] {};
	game::self ().state (155.0f, G->gremlin_glook16);
}

// hip_mon_grem.qc:832
void gremlin_glook16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook16);
	// void()   gremlin_glook16   =[ $glook16.asc,     gremlin_glook17] {};
	game::self ().state (156.0f, G->gremlin_glook17);
}

// hip_mon_grem.qc:833
void gremlin_glook17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook17);
	// void()   gremlin_glook17   =[ $glook17.asc,     gremlin_glook18] {};
	game::self ().state (157.0f, G->gremlin_glook18);
}

// hip_mon_grem.qc:834
void gremlin_glook18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook18);
	// void()   gremlin_glook18   =[ $glook18.asc,     gremlin_glook19] {};
	game::self ().state (158.0f, G->gremlin_glook19);
}

// hip_mon_grem.qc:835
void gremlin_glook19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook19);
	// void()   gremlin_glook19   =[ $glook19.asc,     gremlin_glook20] {};
	game::self ().state (159.0f, G->gremlin_glook20);
}

// hip_mon_grem.qc:836
void gremlin_glook20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_glook20);
	// void()   gremlin_glook20   =[ $glook20.asc,     gremlin_glook20]
	game::self ().state (160.0f, G->gremlin_glook20);
	// GremlinDropBackpack();
	qc::GremlinDropBackpack (game::self ());
	// self.stoleweapon = FALSE;
	game::self ().set (&qfields::stoleweapon, 0.0f);
	// if(self.oldenemy.health > 0)
	if (E (E (G->self)->oldenemy)->health > 0.0f)
	{
		// self.enemy = self.oldenemy;
		game::self ().set (&qfields::enemy, E (G->self)->oldenemy);
		// HuntTarget();
		qc::HuntTarget (game::self ());
		// };
		return;
	}
	// if(self.movetarget)
	if (E (G->self)->movetarget)
	{
		// self.th_walk();
		QCALLD (E (G->self)->th_walk);
		// };
		return;
	}
	// self.th_stand();
	QCALLD (E (G->self)->th_stand);
	// };
}

// hip_mon_grem.qc:854
void gremlin_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_pain1);
	// void()   gremlin_pain1   =[ $pain1.asc,     gremlin_pain2   ] {ai_back(4);};
	self.state (100.0f, G->gremlin_pain2);
	qc::ai_back (self, 4.0f);
}

// hip_mon_grem.qc:855
void gremlin_pain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_pain2);
	// void()   gremlin_pain2   =[ $pain2.asc,     gremlin_pain3   ] {ai_back(4);};
	self.state (101.0f, G->gremlin_pain3);
	qc::ai_back (self, 4.0f);
}

// hip_mon_grem.qc:856
void gremlin_pain3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_pain3);
	// void()   gremlin_pain3   =[ $pain3.asc,     gremlin_pain4   ] {ai_back(2);};
	self.state (102.0f, G->gremlin_pain4);
	qc::ai_back (self, 2.0f);
}

// hip_mon_grem.qc:857
void gremlin_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_pain4);
	// void()   gremlin_pain4   =[ $pain4.asc,     gremlin_run1 ] {};
	game::self ().state (103.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:859
void gremlin_gunpain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gunpain1);
	// void()   gremlin_gunpain1   =[ $gpain1.asc,     gremlin_gunpain2   ] {ai_back(4);};
	self.state (161.0f, G->gremlin_gunpain2);
	qc::ai_back (self, 4.0f);
}

// hip_mon_grem.qc:860
void gremlin_gunpain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gunpain2);
	// void()   gremlin_gunpain2   =[ $gpain2.asc,     gremlin_gunpain3   ] {ai_back(2);};
	self.state (162.0f, G->gremlin_gunpain3);
	qc::ai_back (self, 2.0f);
}

// hip_mon_grem.qc:861
void gremlin_gunpain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gunpain3);
	// void()   gremlin_gunpain3   =[ $gpain3.asc,     gremlin_run1 ] {};
	game::self ().state (163.0f, G->gremlin_run1);
}

// hip_mon_grem.qc:864
void gremlin_pain (Ent self, Ent attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_pain);
	float r, t0;
	int t1;
	// if(random()<0.8)
	t0 = qbi::random () < 0.800000012f;
	if (QI (t0))
	{
		// self.gorging = FALSE;
		self.set (&qfields::gorging, 0.0f);
		// self.enemy = attacker;
		self.set (&qfields::enemy, attacker);
		// FoundTarget();
		qc::FoundTarget (self);
	}
	// if(self.touch == Gremlin_JumpTouch)
	if (self->touch == G->Gremlin_JumpTouch)
	{
		// return;
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// r = random();
	r = qbi::random ();
	// if(r<0.33)
	if (r < 0.330000013f)
	{
		// sound(self, CHAN_VOICE, "grem/pain1.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::grem_pain1_wav, 1.0f, G->TRUE_);
		// else if(r<0.66)
	}
	else if (r < 0.660000026f)
	{
		// sound(self, CHAN_VOICE, "grem/pain2.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::grem_pain2_wav, 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "grem/pain3.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::grem_pain3_wav, 1.0f, G->TRUE_);
		// if(self.stoleweapon && self.weapon != WID_AXE)
	}
	t0 = self->stoleweapon;
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (self->weapon != 2.0f);
	}
	if (t0 && QF (t1))
	{
		// gremlin_gunpain1();
		qc::gremlin_gunpain1 (self);
		// };
		return;
	}
	// gremlin_pain1();
	qc::gremlin_pain1 (self);
	// };
}

// hip_mon_grem.qc:901
void gremlin_spawn1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_spawn1);
	// void()   gremlin_spawn1 =[ $spawn1.asc,      gremlin_spawn2 ] {self.nextthink = time + 0.3;
	self.state (84.0f, G->gremlin_spawn2);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// };
}

// hip_mon_grem.qc:904
void gremlin_spawn2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_spawn2);
	// void()   gremlin_spawn2 =[ $spawn2.asc,      gremlin_spawn3 ] {self.nextthink = time + 0.3;};
	self.state (85.0f, G->gremlin_spawn3);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
}

// hip_mon_grem.qc:905
void gremlin_spawn3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_spawn3);
	// void()   gremlin_spawn3 =[ $spawn3.asc,      gremlin_spawn4 ] {self.nextthink = time + 0.3;};
	self.state (86.0f, G->gremlin_spawn4);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
}

// hip_mon_grem.qc:906
void gremlin_spawn4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_spawn4);
	// void()   gremlin_spawn4 =[ $spawn4.asc,      gremlin_spawn5 ] {self.nextthink = time + 0.3;};
	self.state (87.0f, G->gremlin_spawn5);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
}

// hip_mon_grem.qc:907
void gremlin_spawn5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_spawn5);
	// void()   gremlin_spawn5 =[ $spawn5.asc,      gremlin_spawn6 ] {self.nextthink = time + 0.3;};
	self.state (88.0f, G->gremlin_spawn6);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
}

// hip_mon_grem.qc:908
void gremlin_spawn6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_spawn6);
	// void()   gremlin_spawn6 =[ $spawn6.asc,      gremlin_run1 ] {
	self.state (89.0f, G->gremlin_run1);
	// self.th_pain = gremlin_pain;
	self.set (&qfields::th_pain, G->gremlin_pain);
	// };
}

// hip_mon_grem.qc:913
void gremlin_die1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die1);
	// void()   gremlin_die1    =[ $death1.asc,    gremlin_die2 ] {
	self.state (104.0f, G->gremlin_die2);
	// sound(self, CHAN_VOICE, "grem/death.wav", 1, ATTN_NORM);};
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::grem_death_wav, 1.0f, G->TRUE_);
}

// hip_mon_grem.qc:915
void gremlin_die2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die2);
	// void()   gremlin_die2    =[ $death2.asc,    gremlin_die3 ] {ai_forward(2);};
	self.state (105.0f, G->gremlin_die3);
	qc::ai_forward (self, 2.0f);
}

// hip_mon_grem.qc:916
void gremlin_die3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die3);
	// void()   gremlin_die3    =[ $death3.asc,    gremlin_die4 ] {ai_forward(1);};
	self.state (106.0f, G->gremlin_die4);
	qc::ai_forward (self, 1.0f);
}

// hip_mon_grem.qc:917
void gremlin_die4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die4);
	// void()   gremlin_die4    =[ $death4.asc,    gremlin_die5 ] {ai_forward(2);};
	self.state (107.0f, G->gremlin_die5);
	qc::ai_forward (self, 2.0f);
}

// hip_mon_grem.qc:918
void gremlin_die5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die5);
	// void()   gremlin_die5    =[ $death5.asc,    gremlin_die6 ] {ai_forward(1);};
	self.state (108.0f, G->gremlin_die6);
	qc::ai_forward (self, 1.0f);
}

// hip_mon_grem.qc:919
void gremlin_die6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die6);
	// void()   gremlin_die6    =[ $death6.asc,    gremlin_die7 ]
	self.state (109.0f, G->gremlin_die7);
	// {self.solid = SOLID_NOT;};
	self.set (&qfields::solid, 0.0f);
}

// hip_mon_grem.qc:921
void gremlin_die7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die7);
	// void()   gremlin_die7    =[ $death7.asc,    gremlin_die8 ] {ai_forward(2);};
	self.state (110.0f, G->gremlin_die8);
	qc::ai_forward (self, 2.0f);
}

// hip_mon_grem.qc:922
void gremlin_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die8);
	// void()   gremlin_die8    =[ $death8.asc,    gremlin_die9 ] {ai_forward(1);};
	self.state (111.0f, G->gremlin_die9);
	qc::ai_forward (self, 1.0f);
}

// hip_mon_grem.qc:923
void gremlin_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die9);
	// void()   gremlin_die9    =[ $death9.asc,    gremlin_die10 ] {ai_forward(2);};
	self.state (112.0f, G->gremlin_die10);
	qc::ai_forward (self, 2.0f);
}

// hip_mon_grem.qc:924
void gremlin_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die10);
	// void()   gremlin_die10    =[ $death10.asc,    gremlin_die11 ] {ai_forward(1);};
	self.state (113.0f, G->gremlin_die11);
	qc::ai_forward (self, 1.0f);
}

// hip_mon_grem.qc:925
void gremlin_die11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die11);
	// void()   gremlin_die11    =[ $death11.asc,    gremlin_die12 ] {ai_forward(2);};
	self.state (114.0f, G->gremlin_die12);
	qc::ai_forward (self, 2.0f);
}

// hip_mon_grem.qc:926
void gremlin_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die12);
	// void()   gremlin_die12    =[ $death12.asc,    gremlin_die12 ] {};
	game::self ().state (115.0f, G->gremlin_die12);
}

// hip_mon_grem.qc:929
void gremlin_gib (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_gib);
	// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
	// ThrowHead ("progs/h_grem.mdl", -35);
	qc::ThrowHead (self, qstr::progs_h_grem_mdl, -35.0f);
	// ThrowGib("progs/gib1.mdl", -35);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -35.0f);
	// ThrowGib("progs/gib1.mdl", -35);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -35.0f);
	// ThrowGib("progs/gib1.mdl", -35);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -35.0f);
	// };
}

// hip_mon_grem.qc:937
void gremlin_flip1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip1);
	// void()   gremlin_flip1    =[ $flip1.asc,    gremlin_flip2 ]
	self.state (116.0f, G->gremlin_flip2);
	// ai_face();
	qc::ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.origin_z = self.origin_z + 1;
	QSETF (self, fld::origin_z, 372472, self->origin.z + 1.0f);
	// self.velocity = '0 0 350' - (v_forward * 200);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 350.0f) - (G->v_forward * 200.0f));
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// sound(self, CHAN_VOICE, "grem/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::grem_death_wav, 1.0f, G->TRUE_);
	// };
}

// hip_mon_grem.qc:947
void gremlin_flip2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip2);
	// void()   gremlin_flip2    =[ $flip2.asc,    gremlin_flip3 ] {ai_face();};
	self.state (117.0f, G->gremlin_flip3);
	qc::ai_face (self);
}

// hip_mon_grem.qc:948
void gremlin_flip3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip3);
	// void()   gremlin_flip3    =[ $flip3.asc,    gremlin_flip4 ] {};
	game::self ().state (118.0f, G->gremlin_flip4);
}

// hip_mon_grem.qc:949
void gremlin_flip4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip4);
	// void()   gremlin_flip4    =[ $flip4.asc,    gremlin_flip5 ] {};
	game::self ().state (119.0f, G->gremlin_flip5);
}

// hip_mon_grem.qc:950
void gremlin_flip5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip5);
	// void()   gremlin_flip5    =[ $flip5.asc,    gremlin_flip6 ] {};
	game::self ().state (120.0f, G->gremlin_flip6);
}

// hip_mon_grem.qc:951
void gremlin_flip6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip6);
	// void()   gremlin_flip6    =[ $flip6.asc,    gremlin_flip7 ] {self.touch = Gremlin_FlipTouch;};
	self.state (121.0f, G->gremlin_flip7);
	self.set (&qfields::touch, G->Gremlin_FlipTouch);
}

// hip_mon_grem.qc:955
void gremlin_flip_stuck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip_stuck);
	bool t0;
	// if(isragdoll(self))
	t0 = bi::isragdoll (self) != 0.0f;
	if (t0)
	{
		// gremlin_flip8();
		qc::gremlin_flip8 (self);
		// return;
		return;
	}
	// gremlin_gib();
	qc::gremlin_gib (self);
	// };
}

// hip_mon_grem.qc:963
void gremlin_flip7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip7);
	// void()   gremlin_flip7    =[ $flip7.asc,    gremlin_flip_stuck ]
	self.state (122.0f, G->gremlin_flip_stuck);
	// self.nextthink = time + 3;
	self.set (&qfields::nextthink, G->time + 3.0f);
	// };
}

// hip_mon_grem.qc:968
void gremlin_flip8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_flip8);
	// void()   gremlin_flip8    =[ $flip8.asc,    gremlin_flip8 ]
	self.state (123.0f, G->gremlin_flip8);
	// if(self.vr_corpse != 2 && !self.vr_corpse_dying)
	if (self->vr_corpse != 2.0f && !self->vr_corpse_dying)
	{
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
	}
	// };
}

// hip_mon_grem.qc:981
void GremlinDropBackpack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinDropBackpack);
	float t0;
	int item;
	// if(!(self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells))
	t0 = self->ammo_shells + self->ammo_nails;
	t0 = t0 + self->ammo_rockets;
	if (!QI (t0 + self->ammo_cells))
	{
		// return; // nothing in it
		return;
	}
	// item = spawn();
	item = bi::spawn ().ofs ();
	// item.origin = self.origin - '0 0 24';
	Ent (item).set (&qfields::origin, self->origin - glm::vec3 (0.0f, 0.0f, 24.0f));
	// item.ammo_shells = self.ammo_shells;
	Ent (item).set (&qfields::ammo_shells, self->ammo_shells);
	// item.ammo_nails = self.ammo_nails;
	Ent (item).set (&qfields::ammo_nails, self->ammo_nails);
	// item.ammo_rockets = self.ammo_rockets;
	Ent (item).set (&qfields::ammo_rockets, self->ammo_rockets);
	// item.ammo_cells = self.ammo_cells;
	Ent (item).set (&qfields::ammo_cells, self->ammo_cells);
	// if(item.ammo_shells < 0) { item.ammo_shells = 0; }
	if (E (item)->ammo_shells < 0.0f)
	{
		Ent (item).set (&qfields::ammo_shells, 0.0f);
	}
	// if(item.ammo_nails < 0) { item.ammo_nails = 0; }
	if (E (item)->ammo_nails < 0.0f)
	{
		Ent (item).set (&qfields::ammo_nails, 0.0f);
	}
	// if(item.ammo_rockets < 0) { item.ammo_rockets = 0; }
	if (E (item)->ammo_rockets < 0.0f)
	{
		Ent (item).set (&qfields::ammo_rockets, 0.0f);
	}
	// if(item.ammo_cells < 0) { item.ammo_cells = 0; }
	if (E (item)->ammo_cells < 0.0f)
	{
		Ent (item).set (&qfields::ammo_cells, 0.0f);
	}
	// item.velocity_z = 300;
	QSETF (item, fld::velocity_z, 372577, 300.0f);
	// item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random () * 200.0f;
	QSETF (item, fld::velocity, 372582, -100.0f + t0);
	// item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random () * 200.0f;
	QSETF (item, fld::velocity_y, 372587, -100.0f + t0);
	// item.flags = FL_ITEM;
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel(item, "progs/backpack.mdl");
	bi::setmodel (Ent (item), qstr::progs_backpack_mdl);
	// setsize(item, '-8 -8 0', '8 8 24');
	bi::setsize (Ent (item), glm::vec3 (-8.0f, -8.0f, 0.0f), glm::vec3 (8.0f, 8.0f, 24.0f));
	// item.touch = BackpackTouch;
	Ent (item).set (&qfields::touch, G->BackpackTouch);
	// item.nextthink = time + 120;    // remove after 2 minutes
	Ent (item).set (&qfields::nextthink, G->time + 120.0f);
	// item.think = SUB_Remove;
	Ent (item).set (&qfields::think, G->SUB_Remove);
	// };
}

// hip_mon_grem.qc:1016
void gremlin_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::gremlin_die);
	const Ent self = game::self ();
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float dot, t0;
	glm::vec3 vec;
	// GremlinDropBackpack();
	qc::GremlinDropBackpack (self);
	// if(self.stoleweapon)
	if (self->stoleweapon != 0.0f)
	{
		// CreateWeaponDrop(self, self.weapon, self.origin);
		qc::CreateWeaponDrop (G->self, self->weapon, self->origin);
		// self.stoleweapon = FALSE;
		self.set (&qfields::stoleweapon, 0.0f);
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vec = normalize(damage_attacker.origin - self.origin);
	vec = qbi::normalize (E (G->damage_attacker)->origin - self->origin);
	// dot = vec * v_forward;
	dot = qdot (vec, G->v_forward);
	// if(self.health < -35)
	if (self->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowHead("progs/h_grem.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_grem_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// return;
		return;
	}
	// if(dot>0.7 && (random() < 0.5) && (self.flags & FL_ONGROUND))
	t0 = dot > 0.699999988f;
	if (QI (t0))
	{
		t1 = qbi::random () < 0.5f;
	}
	if ((t0 && t1) && (float)((int)self->flags & (int)G->FL_ONGROUND_))
	{
		// gremlin_flip1();
		qc::gremlin_flip1 (self);
		// return;
		return;
	}
	// gremlin_die1();
	qc::gremlin_die1 (self);
	// };
}

// hip_mon_grem.qc:1056
void Gremlin_MeleeAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_MeleeAttack);
	float num, t0;
	bool t1;
	// if(self.gorging)
	if (self->gorging != 0.0f)
	{
		// gremlin_gorge1();
		qc::gremlin_gorge1 (self);
		// }
		return;
	}
	// if(self.stoleweapon == 1)
	if (self->stoleweapon == 1.0f)
	{
		// if(self.weapon != WID_AXE)
		if (self->weapon != 2.0f)
		{
			// objerror("gremlin meleeing with stolen weapon");
			bi::objerror (qstr::gremlin_meleeing_with_stolen_weapon);
		}
		// else if((self.enemy.flags & FL_CLIENT) && random() < 0.4)
	}
	else
	{
		t0 = (float)((int)E (self->enemy)->flags & (int)G->FL_CLIENT_);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = qbi::random () < 0.400000006f;
		}
		if (t0 && t1)
		{
			// if(GremlinAttemptWeaponSteal())
			t0 = qc::GremlinAttemptWeaponSteal () != 0.0f;
			if (QI (t0))
			{
				// return;
				return;
			}
			// num = random();
		}
	}
	num = qbi::random ();
	// if(num < 0.3)
	if (num < 0.300000012f)
	{
		// gremlin_claw1();
		qc::gremlin_claw1 (self);
		// }
		return;
	}
	// else if(num < 0.6)
	if (num < 0.600000024f)
	{
		// gremlin_lunge1();
		qc::gremlin_lunge1 (self);
		// }
		return;
	}
	// gremlin_claw1();
	qc::gremlin_claw1 (self);
	// }
}

// hip_mon_grem.qc:1138
float GremlinCheckNoAmmo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinCheckNoAmmo);
	// if(self.weapon == WID_AXE)
	if (self->weapon == 2.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(self.currentammo > 0)
	if (self->currentammo > 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// self.stoleweapon = FALSE;
	self.set (&qfields::stoleweapon, 0.0f);
	// return FALSE;
	return 0.0f;
}

// hip_mon_grem.qc:1157
Ent GremlinFindVictim (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinFindVictim);
	float dist, head_dist, t0, t2;
	int head, selected, t1;
	// self.search_time = time + 1.0;
	t1 = QCPP_ADDRESS (self, fld::search_time, 372715);
	QCPP_STOREP (t1, QI (G->time + 1.0f));
	// selected = world;
	selected = G->world.ofs ();
	// dist = 1000;
	dist = 1000.0f;
	// head = findradius(self.origin, 1000);
	head = bi::findradius (self->origin, 1000.0f).ofs ();
	// while(head)
	for (;;)
	{
		frame.loop ();
		if (!head)
			break;
		// if(!(head.flags & FL_NOTARGET) && ((head.flags & FL_MONSTER) || (head.flags & FL_CLIENT)))
		t0 = !(float)((int)E (head)->flags & (int)G->VR_HANDGUARD_MAIN_);
		if (QI (t0))
		{
			t1 = QI ((float)((int)E (head)->flags & (int)G->FL_MONSTER_));
			t2 = QF (t1) != 0.0f;
			if (!QI (t2))
			{
				t2 = (float)((int)E (head)->flags & (int)G->FL_CLIENT_);
			}
			t1 = QI (QF (t1) || t2);
		}
		if (t0 && QF (t1))
		{
			// if(visible(head) && (head.health > 0) && (head != self))
			t0 = qc::visible (self, Ent (head));
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI (E (head)->health > 0.0f);
			}
			t0 = t0 && QF (t1);
			t1 = QI (head != self.ofs ());
			if (t0 && QF (t1))
			{
				// head_dist = vlen(head.origin-self.origin);
				head_dist = qbi::vlen (E (head)->origin - self->origin);
				// if(head == self.lastvictim)
				if (head == self->lastvictim.ofs ())
				{
					// head_dist = head_dist * 2;
					head_dist = head_dist * 2.0f;
				}
				// if(head.flags & FL_CLIENT)
				if ((float)((int)E (head)->flags & (int)G->FL_CLIENT_) != 0.0f)
				{
					// head_dist = head_dist / 1.5;
					head_dist = head_dist / 1.5f;
				}
				// if(head.classname == self.classname)
				t1 = self->classname.id ();
				if (QCPP_SEQ (E (head)->classname, t1))
				{
					// head_dist = head_dist * 1.5;
					head_dist = head_dist * 1.5f;
				}
				// if(head_dist < dist)
				if (head_dist < dist)
				{
					// selected = head;
					selected = head;
					// dist = head_dist;
					dist = head_dist;
				}
				// head = head.chain;
			}
		}
		head = E (head)->chain.ofs ();
	}
	// }
	// self.lastvictim = selected;
	self.set (&qfields::lastvictim, Ent (selected));
	// return selected;
	return Ent (selected);
}

// hip_mon_grem.qc:1211
void Gremlin_FireRocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_FireRocket);
	float t0;
	int missile;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 16')) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	if (!QI (t0))
	{
		return;
	}
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t0 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t0);
	self.set (&qfields::currentammo, t0);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sgun1_wav, 1.0f, G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 372798, -2.0f);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "missile";
	Ent (missile).set (&qfields::classname, qstr::missile);
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// self.v_angle = vectoangles(dir);
	self.set (&qfields::v_angle, bi::vectoangles (dir));
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// dir = dir + crandom()* 0.1 * v_right + crandom()* 0.1 *v_up;
	t0 = qc::crandom () * 0.100000001f;
	v0 = dir + (t0 * G->v_right);
	t0 = qc::crandom () * 0.100000001f;
	dir = v0 + (t0 * G->v_up);
	// missile.velocity = VR_AimCone_Bend(normalize(dir), VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	Ent (missile).set (&qfields::velocity, qc::VR_AimCone_Bend (self, qbi::normalize (dir), G->TRUE_));
	// missile.velocity = missile.velocity * 1000;
	Ent (missile).set (&qfields::velocity, E (missile)->velocity * 1000.0f);
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = T_MissileTouch;
	Ent (missile).set (&qfields::touch, G->T_MissileTouch);
	// missile.nextthink = time + 5;
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin + v_forward*8 + '0 0 16');
	bi::setorigin (Ent (missile), (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
	// };
}

// hip_mon_grem.qc:1260
void Gremlin_FireNailGun (float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_FireNailGun);
	const Ent self = game::self ();
	float t0;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 16')) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	if (!QI (t0))
	{
		return;
	}
	// self.currentammo = self.ammo_nails = self.ammo_nails - 1;
	t0 = self->ammo_nails - 1.0f;
	self.set (&qfields::ammo_nails, t0);
	self.set (&qfields::currentammo, t0);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/rocket1i.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_rocket1i_wav, 1.0f, G->TRUE_);
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// self.v_angle = vectoangles(dir);
	self.set (&qfields::v_angle, bi::vectoangles (dir));
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// dir = dir + crandom()* 0.1 * v_right + crandom()* 0.1 *v_up;
	t0 = qc::crandom () * 0.100000001f;
	v0 = dir + (t0 * G->v_right);
	t0 = qc::crandom () * 0.100000001f;
	dir = v0 + (t0 * G->v_up);
	// dir = VR_AimCone_Bend(normalize(dir), VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	dir = qc::VR_AimCone_Bend (self, qbi::normalize (dir), G->TRUE_);
	// launch_spike (self.origin + '0 0 16', dir);
	qc::launch_spike (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f), dir);
	// };
}

// hip_mon_grem.qc:1284
void Gremlin_FireLaserGun (Ent self, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_FireLaserGun);
	float t0;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 16')) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	if (!QI (t0))
	{
		return;
	}
	// self.currentammo = self.ammo_cells = self.ammo_cells - 1;
	t0 = self->ammo_cells - 1.0f;
	self.set (&qfields::ammo_cells, t0);
	self.set (&qfields::currentammo, t0);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/rocket1i.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_rocket1i_wav, 1.0f, G->TRUE_);
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// self.v_angle = vectoangles(dir);
	self.set (&qfields::v_angle, bi::vectoangles (dir));
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// dir = dir + crandom()* 0.1 * v_right + crandom()* 0.1 *v_up;
	t0 = qc::crandom () * 0.100000001f;
	v0 = dir + (t0 * G->v_right);
	t0 = qc::crandom () * 0.100000001f;
	dir = v0 + (t0 * G->v_up);
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// HIP_LaunchLaser(self.origin + '0 0 16', dir, '0 0 0', 0);
	qc::HIP_LaunchLaser (self, self->origin + glm::vec3 (0.0f, 0.0f, 16.0f), dir, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
	// };
}

// hip_mon_grem.qc:1308
void Gremlin_FireShotGun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_FireShotGun);
	float t0;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 16')) { return; }
	t0 = qc::VR_AI_ShotReady (game::self (), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	if (!QI (t0))
	{
		return;
	}
	// self.currentammo = self.ammo_shells = self.ammo_shells - 1;
	t0 = E (G->self)->ammo_shells - 1.0f;
	game::self ().set (&qfields::ammo_shells, t0);
	game::self ().set (&qfields::currentammo, t0);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/guncock.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_guncock_wav, 1.0f, G->TRUE_);
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	dir = qbi::normalize (QV (OFS_RETURN) - E (G->self)->origin);
	// self.v_angle = vectoangles(dir);
	bi::vectoangles (dir);
	QSETV3 (G->self, fld::v_angle, 373004, QV (OFS_RETURN));
	// makevectors(self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// dir = dir + crandom()* 0.1 *v_right + crandom()* 0.1 *v_up;
	t0 = qc::crandom () * 0.100000001f;
	v0 = dir + (t0 * G->v_right);
	t0 = qc::crandom () * 0.100000001f;
	dir = v0 + (t0 * G->v_up);
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// self.v_angle = vectoangles(dir);
	bi::vectoangles (dir);
	QSETV3 (G->self, fld::v_angle, 373021, QV (OFS_RETURN));
	// EnemyFireBullets(6, dir, '0.04 0.04 0');
	qc::EnemyFireBullets (6.0f, dir, glm::vec3 (0.0399999991f, 0.0399999991f, 0.0f));
	// };
}

// hip_mon_grem.qc:1333
void Gremlin_FireSuperShotGun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_FireSuperShotGun);
	float t0;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 16')) { return; }
	t0 = qc::VR_AI_ShotReady (game::self (), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	if (!QI (t0))
	{
		return;
	}
	// self.currentammo = self.ammo_shells = self.ammo_shells - 2;
	t0 = E (G->self)->ammo_shells - 2.0f;
	game::self ().set (&qfields::ammo_shells, t0);
	game::self ().set (&qfields::currentammo, t0);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self ,CHAN_WEAPON, "weapons/shotgn2.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::weapons_shotgn2_wav, 1.0f, G->TRUE_);
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	dir = qbi::normalize (QV (OFS_RETURN) - E (G->self)->origin);
	// self.v_angle = vectoangles(dir);
	bi::vectoangles (dir);
	QSETV3 (G->self, fld::v_angle, 373058, QV (OFS_RETURN));
	// makevectors(self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// dir = dir + crandom()* 0.3 *v_right + crandom()* 0.3 *v_up;
	t0 = qc::crandom () * 0.300000012f;
	v0 = dir + (t0 * G->v_right);
	t0 = qc::crandom () * 0.300000012f;
	dir = v0 + (t0 * G->v_up);
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// self.v_angle = vectoangles(dir);
	bi::vectoangles (dir);
	QSETV3 (G->self, fld::v_angle, 373075, QV (OFS_RETURN));
	// EnemyFireBullets(14, dir, '0.14 0.08 0');
	qc::EnemyFireBullets (14.0f, dir, glm::vec3 (0.140000001f, 0.0799999982f, 0.0f));
	// };
}

// hip_mon_grem.qc:1358
void Gremlin_FireLightningGun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_FireLightningGun);
	float cells, t0;
	glm::vec3 org, dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 16')) { return; }
	t0 = qc::VR_AI_ShotReady (game::self (), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	if (!QI (t0))
	{
		return;
	}
	// if(self.watertype <= CONTENT_WATER)
	if (E (G->self)->watertype <= G->CONTENT_WATER_)
	{
		// cells = self.ammo_cells;
		cells = E (G->self)->ammo_cells;
		// self.ammo_cells = 0;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// discharged = 1;
		G->discharged = 1.0f;
		// T_RadiusDamage(self, self, 35*cells, world);
		qc::T_RadiusDamage (G->self, G->self, 35.0f * cells, G->world);
		// discharged = 0;
		G->discharged = 0.0f;
		// return;
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// ai_face();
	qc::ai_face (game::self ());
	// self.currentammo = self.ammo_cells = self.ammo_cells - 2;
	t0 = E (G->self)->ammo_cells - 2.0f;
	game::self ().set (&qfields::ammo_cells, t0);
	game::self ().set (&qfields::currentammo, t0);
	// org = self.origin + '0 0 16';
	org = E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	// dir = VR_AI_Origin(self.enemy) + '0 0 16' - org;
	v0 = qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) + glm::vec3 (0.0f, 0.0f, 16.0f);
	dir = v0 - org;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (game::self (), Ent (QI (E (G->self)->enemy.bits ()))));
	dir = qbi::normalize (QV (OFS_RETURN) - E (G->self)->origin);
	// self.v_angle = vectoangles(dir);
	bi::vectoangles (dir);
	QSETV3 (G->self, fld::v_angle, 373131, QV (OFS_RETURN));
	// makevectors(self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// dir = dir + crandom()* 0.1 *v_right + crandom()* 0.1 *v_up;
	t0 = qc::crandom () * 0.100000001f;
	v0 = dir + (t0 * G->v_right);
	t0 = qc::crandom () * 0.100000001f;
	dir = v0 + (t0 * G->v_up);
	// dir = VR_AimCone_Bend(normalize(dir), VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	dir = qc::VR_AimCone_Bend (game::self (), qbi::normalize (dir), G->TRUE_);
	// VR_AI_Lightning(org, dir, 600, TE_LIGHTNING2, 30);
	qc::VR_AI_Lightning (org, dir, 600.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_, 30.0f);
	// };
}

// hip_mon_grem.qc:1398
void GremlinFireProximityGrenade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinFireProximityGrenade);
	float t0;
	int missile, t1;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 16')) { return; }
	t0 = qc::VR_AI_ShotReady (self, self->origin + glm::vec3 (0.0f, 0.0f, 16.0f));
	if (!QI (t0))
	{
		return;
	}
	// NumProximityGrenades = NumProximityGrenades + 1;
	G->NumProximityGrenades = G->NumProximityGrenades + 1.0f;
	// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
	t0 = self->ammo_rockets - 1.0f;
	self.set (&qfields::ammo_rockets, t0);
	self.set (&qfields::currentammo, t0);
	// sound(self, CHAN_WEAPON, "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_grenade_wav, 1.0f, G->TRUE_);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.lastvictim = self;
	Ent (missile).set (&qfields::lastvictim, self);
	// missile.movetype = MOVETYPE_TOSS;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "proximity_grenade";
	Ent (missile).set (&qfields::classname, qstr::proximity_grenade);
	// missile.takedamage = DAMAGE_NO;
	Ent (missile).set (&qfields::takedamage, 0.0f);
	// missile.health = 5;
	Ent (missile).set (&qfields::health, 5.0f);
	// missile.state = 0;
	Ent (missile).set (&qfields::state, 0.0f);
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// self.v_angle = vectoangles(dir);
	self.set (&qfields::v_angle, bi::vectoangles (dir));
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// dir = dir + crandom()* 0.1 *v_right + crandom()* 0.1 *v_up;
	t0 = qc::crandom () * 0.100000001f;
	v0 = dir + (t0 * G->v_right);
	t0 = qc::crandom () * 0.100000001f;
	dir = v0 + (t0 * G->v_up);
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// missile.velocity = dir * 600;
	Ent (missile).set (&qfields::velocity, dir * 600.0f);
	// missile.velocity_z = 200;
	QSETF (missile, fld::velocity_z, 373221, 200.0f);
	// missile.velocity = VR_AimCone_Bend(missile.velocity, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	Ent (missile).set (&qfields::velocity, qc::VR_AimCone_Bend (self, E (missile)->velocity, G->VR_ATT_DAGGER_));
	// missile.avelocity = '100 600 100';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (100.0f, 600.0f, 100.0f));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = ProximityGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->ProximityGrenadeTouch);
	// missile.nextthink = time + 2;
	Ent (missile).set (&qfields::nextthink, G->time + 2.0f);
	// missile.delay = time + 15 + (10*random());
	t0 = G->time + 15.0f;
	t1 = QI (10.0f * qbi::random ());
	t0 = t0 + QF (t1);
	Ent (missile).set (&qfields::delay, t0);
	// missile.think = ProximityBomb;
	Ent (missile).set (&qfields::think, G->ProximityBomb);
	// missile.th_die = ProximityGrenadeExplode;
	Ent (missile).set (&qfields::th_die, G->ProximityGrenadeExplode);
	// setmodel(missile, "progs/proxbomb.mdl");
	bi::setmodel (Ent (missile), qstr::progs_proxbomb_mdl);
	// setorigin(missile, self.origin);
	bi::setorigin (Ent (missile), self->origin);
	// setsize(missile, '-1 -1 -1', '1 1 1');
	bi::setsize (Ent (missile), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	// };
}

// hip_mon_grem.qc:1457
float GremlinWeaponAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinWeaponAttack);
	float t0;
	// if(!GremlinCheckNoAmmo())
	t0 = qc::GremlinCheckNoAmmo (game::self ());
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// self.show_hostile = time + 1; // wake monsters up
	game::self ().set (&qfields::show_hostile, G->time + 1.0f);
	// if(self.weapon == WID_SHOTGUN)
	if (E (G->self)->weapon == 4.0f)
	{
		// gremlin_shot1();
		qc::gremlin_shot1 (game::self ());
		// Gremlin_FireShotGun();
		qc::Gremlin_FireShotGun ();
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_SUPER_SHOTGUN)
	if (E (G->self)->weapon == 5.0f)
	{
		// gremlin_shot1();
		qc::gremlin_shot1 (game::self ());
		// Gremlin_FireSuperShotGun();
		qc::Gremlin_FireSuperShotGun ();
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_NAILGUN)
	if (E (G->self)->weapon == 6.0f)
	{
		// gremlin_nail3();
		qc::gremlin_nail3 ();
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_SUPER_NAILGUN)
	if (E (G->self)->weapon == 7.0f)
	{
		// gremlin_nail3();
		qc::gremlin_nail3 ();
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_GRENADE_LAUNCHER)
	if (E (G->self)->weapon == 8.0f)
	{
		// gremlin_rocket1();
		qc::gremlin_rocket1 (game::self ());
		// OgreFireGrenade();
		qc::OgreFireGrenade (game::self ());
		// self.currentammo = self.ammo_rockets = self.ammo_rockets - 1;
		t0 = E (G->self)->ammo_rockets - 1.0f;
		game::self ().set (&qfields::ammo_rockets, t0);
		game::self ().set (&qfields::currentammo, t0);
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_ROCKET_LAUNCHER)
	if (E (G->self)->weapon == 10.0f)
	{
		// gremlin_rocket1();
		qc::gremlin_rocket1 (game::self ());
		// Gremlin_FireRocket();
		qc::Gremlin_FireRocket (game::self ());
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_LIGHTNING)
	if (E (G->self)->weapon == 11.0f)
	{
		// gremlin_light1();
		qc::gremlin_light1 ();
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// sound(self, CHAN_AUTO, "weapons/lstart.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->cVR_OffHand, qstr::weapons_lstart_wav, 1.0f, G->TRUE_);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_LASER_CANNON)
	if (E (G->self)->weapon == 12.0f)
	{
		// gremlin_laser3();
		qc::gremlin_laser3 (game::self ());
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_PROXIMITY_GUN)
	if (E (G->self)->weapon == 9.0f)
	{
		// gremlin_rocket1();
		qc::gremlin_rocket1 (game::self ());
		// GremlinFireProximityGrenade();
		qc::GremlinFireProximityGrenade (game::self ());
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
	}
	// return TRUE;
	return G->TRUE_;
}

// hip_mon_grem.qc:1522
void Gremlin_MissileAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_MissileAttack);
	float t0, t1;
	// if(self.stoleweapon && self.weapon != WID_AXE)
	t0 = E (G->self)->stoleweapon;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->weapon != 2.0f;
	}
	if (t0 && t1)
	{
		// if(GremlinWeaponAttack())
		t0 = qc::GremlinWeaponAttack () != 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// if((random()<0.1) && (self.flags & FL_ONGROUND))
		if (qbi::random () < 0.100000001f && (float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_))
		{
			// gremlin_jump1();
			qc::gremlin_jump1 (game::self ());
			// return;
			return;
		}
		// if(self.flags & FL_ONGROUND)
	}
	if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// gremlin_jump1();
		qc::gremlin_jump1 (game::self ());
	}
	// }
}

/*QUAKED monster_gremlin (1 0 0) (-32 -32 -24) (32 32 64) Ambush

*/
// hip_mon_grem.qc:1545
void monster_gremlin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_gremlin);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/grem.mdl", "progs/h_grem.mdl", "sound/demon/dhit2.wav", "sound/demon/djump.wav") && VR_Has4("sound/grem/attack.wav", "so
	t0 = qc::VR_Has4 (qstr::progs_grem_mdl, qstr::progs_h_grem_mdl, qstr::sound_demon_dhit2_wav, qstr::sound_demon_djump_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_grem_attack_wav,
		                              qstr::sound_grem_death_wav,
		                              qstr::sound_grem_idle_wav,
		                              qstr::sound_grem_pain1_wav);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_grem_pain2_wav,
		                              qstr::sound_grem_pain3_wav,
		                              qstr::sound_grem_sight1_wav,
		                              qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::hipnotic);
	if (!QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupReverse(cvarh_vr_knockdown_chance_gremlin, $death12.asc, $death1.asc, -1, -1); // VR: knocked down (vr_knockdown.qc): its death backwards
	qc::VR_Knockdown_SetupReverse (self, G->cvarh_vr_knockdown_chance_gremlin, 115.0f, 104.0f, -1.0f, -1.0f);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// NumGremlins = NumGremlins + 1;
	G->NumGremlins = G->NumGremlins + 1.0f;
	// precache_model("progs/grem.mdl");
	bi::precache_model (qstr::progs_grem_mdl);
	// precache_model("progs/h_grem.mdl");
	bi::precache_model (qstr::progs_h_grem_mdl);
	// precache_sound("grem/death.wav");
	bi::precache_sound (qstr::grem_death_wav);
	// precache_sound("grem/attack.wav");
	bi::precache_sound (qstr::grem_attack_wav);
	// precache_sound("demon/djump.wav");
	bi::precache_sound (qstr::demon_djump_wav);
	// precache_sound("demon/dhit2.wav");
	bi::precache_sound (qstr::demon_dhit2_wav);
	// precache_sound("grem/pain1.wav");
	bi::precache_sound (qstr::grem_pain1_wav);
	// precache_sound("grem/pain2.wav");
	bi::precache_sound (qstr::grem_pain2_wav);
	// precache_sound("grem/pain3.wav");
	bi::precache_sound (qstr::grem_pain3_wav);
	// precache_sound("grem/idle.wav");
	bi::precache_sound (qstr::grem_idle_wav);
	// precache_sound("grem/sight1.wav");
	bi::precache_sound (qstr::grem_sight1_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/grem.mdl");
	bi::setmodel (self, qstr::progs_grem_mdl);
	// setsize(self, '-12 -12 -18', '12 12 18');
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -18.0f), glm::vec3 (12.0f, 12.0f, 18.0f));
	// self.health = 100;
	self.set (&qfields::health, 100.0f);
	// self.max_health = 101;
	self.set (&qfields::max_health, 101.0f);
	// self.yaw_speed = 40;
	self.set (&qfields::yaw_speed, 40.0f);
	// self.th_stand = gremlin_stand1;
	self.set (&qfields::th_stand, G->gremlin_stand1);
	// self.th_walk = gremlin_walk1;
	self.set (&qfields::th_walk, G->gremlin_walk1);
	// self.th_run = gremlin_run1;
	self.set (&qfields::th_run, G->gremlin_run1);
	// self.th_die = gremlin_die;
	self.set (&qfields::th_die, G->gremlin_die);
	// self.th_melee = Gremlin_MeleeAttack;     // one of two attacks
	self.set (&qfields::th_melee, G->Gremlin_MeleeAttack);
	// self.th_missile = Gremlin_MissileAttack; // check for random jump or firing of weapon
	self.set (&qfields::th_missile, G->Gremlin_MissileAttack);
	// self.th_pain = gremlin_pain;
	self.set (&qfields::th_pain, G->gremlin_pain);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// hip_mon_grem.qc:1594
float GremlinCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GremlinCheckAttack);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float chance, t0;
	int targ;
	glm::vec3 spot1, spot2;
	// targ = self.enemy;
	targ = self->enemy.ofs ();
	// if(time < self.attack_finished)
	if (G->time < self->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// spot1 = self.origin;// + self.view_ofs;
	spot1 = self->origin;
	// spot2 = targ.origin;// + targ.view_ofs;
	spot2 = E (targ)->origin;
	// if(self.vr_ai_gate <= 0 && (vlen(spot2 - spot1) <= 90) &&
	t0 = self->vr_ai_gate <= 0.0f;
	if (QI (t0))
	{
		t1 = qbi::vlen (spot2 - spot1) <= 90.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (self.stoleweapon == 0 || self.weapon == WID_AXE))
		t1 = self->stoleweapon == 0.0f || self->weapon == 2.0f;
	}
	if (t0 && t1)
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// chance = 0.03 + self.stoleweapon;
	chance = 0.0299999993f + self->stoleweapon;
	// if(random() < chance)
	t0 = qbi::random () < chance;
	if (QI (t0))
	{
		// self.attack_state = AS_MISSILE;
		self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// hip_mon_grem.qc:1630
void Gremlin_Melee (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_Melee);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// VR_MeleeArc_Face(); // QVR: (melee arc: fight.qc)
	qc::VR_MeleeArc_Face (game::self ());
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, TRUE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->TRUE_));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	// sound(self, CHAN_WEAPON, "grem/attack.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::grem_attack_wav, 1.0f, G->TRUE_);
	// ldmg = 10 + 5*random();
	t0 = QI (5.0f * qbi::random ());
	ldmg = 10.0f + QF (t0);
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// SpawnMeatSpray (self.origin + v_forward*16, side * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	qc::SpawnMeatSpray (game::self (), v0, side * G->v_right);
	// };
}

// hip_mon_grem.qc:1655
void Gremlin_ThrowHead (Ent self, float dm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_ThrowHead);
	int gibname;
	// if(self.classname == "monster_ogre")
	if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		// gibname = "progs/h_ogre.mdl";
		gibname = qstr::progs_h_ogre_mdl.id ();
		// else if(self.classname == "monster_knight")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_knight))
	{
		// gibname = "progs/h_knight.mdl";
		gibname = qstr::progs_h_knight_mdl.id ();
		// else if(self.classname == "monster_shambler")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		// gibname = "progs/h_shams.mdl";
		gibname = qstr::progs_h_shams_mdl.id ();
		// else if(self.classname == "monster_demon1")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		// gibname = "progs/h_demon.mdl";
		gibname = qstr::progs_h_demon_mdl.id ();
		// else if(self.classname == "monster_wizard")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		// gibname = "progs/h_wizard.mdl";
		gibname = qstr::progs_h_wizard_mdl.id ();
		// else if(self.classname == "monster_zombie")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		// gibname = "progs/h_zombie.mdl";
		gibname = qstr::progs_h_zombie_mdl.id ();
		// else if(self.classname == "monster_dog")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		// gibname = "progs/h_dog.mdl";
		gibname = qstr::progs_h_dog_mdl.id ();
		// else if(self.classname == "monster_hell_knight")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		// gibname = "progs/h_hellkn.mdl";
		gibname = qstr::progs_h_hellkn_mdl.id ();
		// else if(self.classname == "monster_enforcer")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		// gibname = "progs/h_mega.mdl";
		gibname = qstr::progs_h_mega_mdl.id ();
		// else if(self.classname == "monster_army")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		// gibname = "progs/h_guard.mdl";
		gibname = qstr::progs_h_guard_mdl.id ();
		// else if(self.classname == "monster_shalrath")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		// gibname = "progs/h_shal.mdl";
		gibname = qstr::progs_h_shal_mdl.id ();
		// else if(self.classname == "monster_gremlin")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_gremlin))
	{
		// gibname = "progs/h_grem.mdl";
		gibname = qstr::progs_h_grem_mdl.id ();
		// else if(self.classname == "monster_scourge")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_scourge))
	{
		// gibname = "progs/h_scourg.mdl";
		gibname = qstr::progs_h_scourg_mdl.id ();
		// else if(self.classname == "monster_fish")
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_fish))
	{
		// gibname = "progs/gib1.mdl";
		gibname = qstr::progs_gib1_mdl.id ();
		// else
		// gibname = "progs/h_player.mdl";
	}
	else
	{
		gibname = qstr::progs_h_player_mdl.id ();
		// ThrowHead(gibname, dm);
	}
	qc::ThrowHead (self, game::Str (gibname), dm);
	// }
}

// hip_mon_grem.qc:1702
void Gremlin_Damage (Ent self, Ent targ, Ent, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_Damage);
	float t0;
	int t1 = I (86279); // (read before written on a path: the VM's slot)
	// if(targ.flags & FL_GODMODE)
	if ((float)((int)E (targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// return;
		return;
	}
	// if(targ.invincible_finished >= time)
	if (E (targ)->invincible_finished >= G->time)
	{
		// if(self.invincible_sound < time)
		if (self->invincible_sound < G->time)
		{
			// sound(targ, CHAN_ITEM, "items/protect3.wav", 1, ATTN_NORM);
			qc::sound (targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_protect3_wav, 1.0f, G->TRUE_);
			// self.invincible_sound = time + 2;
			self.set (&qfields::invincible_sound, G->time + 2.0f);
		}
		// return;
		return;
	}
	// if((teamplay == 1) && (targ.team > 0)&&(targ.team == attacker.team))
	t0 = G->teamplay == 1.0f;
	if (QI (t0))
	{
		t1 = QI (E (targ)->team > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (targ)->team == E (attacker)->team);
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// targ.health = targ.health - damage;
	targ.set (&qfields::health, E (targ)->health - damage);
	// }
}

// hip_mon_grem.qc:1731
void Gremlin_Split ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_Split);
	float t3 = F (86279); // (read before written on a path: the VM's slot)
	float done, c, proceed, t2;
	int head, grem;
	glm::vec3 ang, pos;
	// if(NumSpawnGremlins >= (NumGremlins * 2))
	if (G->NumSpawnGremlins >= (G->NumGremlins * 2.0f))
	{
		// return;
		return;
	}
	// float done = 0;
	done = 0.0f;
	// float c = 0;
	c = 0.0f;
	// vector ang = self.angles;
	ang = E (G->self)->angles;
	// vector pos = self.origin + (80 * v_forward);
	pos = E (G->self)->origin + (80.0f * G->v_forward);
	// while(done == 0)
s373661:
	frame.loop ();
	if (done == 0.0f)
	{
		// makevectors(ang);
		bi::makevectors (ang);
		// pos = self.origin + (80 * v_forward);
		pos = E (G->self)->origin + (80.0f * G->v_forward);
		// entity head = findradius(pos, 35);
		head = bi::findradius (pos, 35.0f).ofs ();
		// float proceed = 1;
		proceed = 1.0f;
		// while(head)
		for (;;)
		{
			frame.loop ();
			if (!head)
				break;
			// if((head.health > 0) && (head.flags & (FL_MONSTER | FL_CLIENT)))
			t2 = E (head)->health > 0.0f;
			if (QI (t2))
			{
				t3 = (float)((int)E (head)->flags & (int)40.0f);
			}
			if (t2 && t3)
			{
				// proceed = 0;
				proceed = 0.0f;
			}
			// head = head.chain;
			head = E (head)->chain.ofs ();
		}
		// }
		// traceline(self.origin, pos, FALSE, self);
		bi::traceline (E (G->self)->origin, pos, G->cVR_OffHand, G->self);
		// if(trace_fraction == 1 && (proceed == 1))
		t3 = proceed == 1.0f;
		if ((G->trace_fraction == 1.0f) && t3)
		{
			// traceline(self.origin, (pos - '40 40 0'), FALSE, self);
			bi::traceline (E (G->self)->origin, pos - glm::vec3 (40.0f, 40.0f, 0.0f), G->cVR_OffHand, G->self);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// traceline(self.origin, (pos + '40 40 0'), FALSE, self);
				bi::traceline (E (G->self)->origin, pos + glm::vec3 (40.0f, 40.0f, 0.0f), G->cVR_OffHand, G->self);
				// if(trace_fraction == 1)
				if (G->trace_fraction == 1.0f)
				{
					// traceline(self.origin, (pos + '0 0 64'), FALSE, self);
					bi::traceline (E (G->self)->origin, pos + glm::vec3 (0.0f, 0.0f, 64.0f), G->cVR_OffHand, G->self);
					// if(trace_fraction == 1)
					if (G->trace_fraction == 1.0f)
					{
						// traceline(self.origin, (pos - '0 0 64'), FALSE, self);
						bi::traceline (E (G->self)->origin, pos - glm::vec3 (0.0f, 0.0f, 64.0f), G->cVR_OffHand, G->self);
						// if(trace_fraction != 1)
						if (G->trace_fraction != 1.0f)
						{
							// done = 1;
							done = 1.0f;
						}
						// if(done == 0)
					}
				}
			}
		}
		if (!(done == 0.0f))
			goto s373661;
		// ang_y = ang_y + 36;
		ang.y = ang.y + 36.0f;
		// c = c + 1;
		c = c + 1.0f;
		// if(c == 10)
		if (!(c == 10.0f))
			goto s373661;
		// return;
		return;
	}
	// NumSpawnGremlins = NumSpawnGremlins + 1;
	G->NumSpawnGremlins = G->NumSpawnGremlins + 1.0f;
	// entity grem = spawn();
	grem = bi::spawn ().ofs ();
	// SUB_CopyEntity(self, grem);
	qc::SUB_CopyEntity (G->self, Ent (grem));
	// grem.solid = SOLID_SLIDEBOX;
	Ent (grem).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// grem.movetype = MOVETYPE_STEP;
	Ent (grem).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(grem, "progs/grem.mdl");
	bi::setmodel (Ent (grem), qstr::progs_grem_mdl);
	// setsize(grem, '-12 -12 -18', '12 12 18');
	bi::setsize (Ent (grem), glm::vec3 (-12.0f, -12.0f, -18.0f), glm::vec3 (12.0f, 12.0f, 18.0f));
	// if(self.health < 100)
	if (E (G->self)->health < 100.0f)
	{
		// self.health = 100;
		game::self ().set (&qfields::health, 100.0f);
	}
	// grem.health = self.health / 2;
	Ent (grem).set (&qfields::health, E (G->self)->health / 2.0f);
	// self.health = self.health / 2;
	game::self ().set (&qfields::health, E (G->self)->health / 2.0f);
	// grem.stoleweapon = FALSE;
	Ent (grem).set (&qfields::stoleweapon, 0.0f);
	// VR_ItemUtil_EntClearItems(grem);
	qc::VR_ItemUtil_EntClearItems (Ent (grem));
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
	qc::WriteByte (G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
	qc::WriteByte (G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
	// WriteLong(MSG_BROADCAST, total_monsters);
	qc::WriteLong (G->cVR_OffHand, G->total_monsters);
	// setorigin(grem, pos);
	bi::setorigin (Ent (grem), pos);
	// entity temp = self;
	// self = grem;
	const SelfScope selfScope {Ent (grem)};
	// gremlin_spawn1();
	qc::gremlin_spawn1 (game::self ());
	// self.enemy = world;
	game::self ().set (&qfields::enemy, G->world);
	// self.gorging = FALSE;
	game::self ().set (&qfields::gorging, 0.0f);
	// self = temp;
	// }
}

// hip_mon_grem.qc:1822
void Gremlin_Gorge (float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_Gorge);
	float ldmg;
	int t1;
	[[maybe_unused]] glm::vec3 delta;
	glm::vec3 v0;
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// sound(self, CHAN_WEAPON, "demon/dhit2.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::demon_dhit2_wav, 1.0f, G->TRUE_);
	// ldmg = 7+5*random();
	t1 = QI (5.0f * qbi::random ());
	ldmg = 7.0f + QF (t1);
	// Gremlin_Damage(self.enemy, self, self, ldmg);
	qc::Gremlin_Damage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// SpawnMeatSpray(self.origin + v_forward*16, side * v_right);
	v0 = E (G->self)->origin + (G->v_forward * 16.0f);
	qc::SpawnMeatSpray (game::self (), v0, side * G->v_right);
	// if(self.enemy.health < -200.0)
	if (E (E (G->self)->enemy)->health < -200.0f)
	{
		// if(self.enemy.gorging==FALSE)
		if (E (E (G->self)->enemy)->gorging == G->cVR_OffHand)
		{
			// self.enemy.gorging = TRUE;
			Ent (E (G->self)->enemy).set (&qfields::gorging, G->TRUE_);
			// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
			// temp = self;
			// self = self.enemy;
			{
				const SelfScope selfScope (E (G->self)->enemy);
				// Gremlin_ThrowHead(-15);
				qc::Gremlin_ThrowHead (game::self (), -15.0f);
				// self = temp;
			}
			// ldmg = 150 + 100*random();
			t1 = QI (100.0f * qbi::random ());
			ldmg = 150.0f + QF (t1);
			// T_Heal(self,ldmg,FALSE);
			qc::T_Heal (G->self, ldmg, G->cVR_OffHand);
			// Gremlin_Split();
			qc::Gremlin_Split ();
		}
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
		// self.gorging = FALSE;
		game::self ().set (&qfields::gorging, 0.0f);
		// gremlin_look1();
		qc::gremlin_look1 (game::self ());
	}
	// };
}

// hip_mon_grem.qc:1900
void Gremlin_JumpTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_JumpTouch);
	float t0;
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(!checkbottom(self))
	t0 = bi::checkbottom (self);
	if (!QI (t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			self.set (&qfields::touch, G->SUB_Null);
			// self.think = gremlin_jump1;
			self.set (&qfields::think, G->gremlin_jump1);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return; // not on ground yet
		return;
	}
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// self.think = gremlin_jump12;
	self.set (&qfields::think, G->gremlin_jump12);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// hip_mon_grem.qc:1935
void Gremlin_FlipTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Gremlin_FlipTouch);
	float t0;
	// if(!checkbottom(self))
	t0 = bi::checkbottom (self);
	if (!QI (t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			self.set (&qfields::touch, G->SUB_Null);
			// self.think = gremlin_flip1;
			self.set (&qfields::think, G->gremlin_flip1);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return; // not on ground yet
		return;
	}
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// self.think = gremlin_flip8;
	self.set (&qfields::think, G->gremlin_flip8);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_victimWeapons ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_victimWeapons (F (OFS_PARM0));
}
void GremlinDoAmmoAndWeaponSteal ()
{
	float* const qg = qcvm->globals;
	qc::GremlinDoAmmoAndWeaponSteal (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void GremlinAttemptWeaponSteal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GremlinAttemptWeaponSteal ();
}
void GremlinFindTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GremlinFindTarget ();
}
void gremlin_walk ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk (F (OFS_PARM0));
	QCPP_DONEG ();
}
void gremlin_stand ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand ();
	QCPP_DONEG ();
}
void gremlin_run ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void gremlin_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand1 ();
	QCPP_DONEG ();
}
void gremlin_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand2 ();
	QCPP_DONEG ();
}
void gremlin_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand3 ();
	QCPP_DONEG ();
}
void gremlin_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand4 ();
	QCPP_DONEG ();
}
void gremlin_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand5 ();
	QCPP_DONEG ();
}
void gremlin_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand6 ();
	QCPP_DONEG ();
}
void gremlin_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand7 ();
	QCPP_DONEG ();
}
void gremlin_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand8 ();
	QCPP_DONEG ();
}
void gremlin_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand9 ();
	QCPP_DONEG ();
}
void gremlin_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand10 ();
	QCPP_DONEG ();
}
void gremlin_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand11 ();
	QCPP_DONEG ();
}
void gremlin_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand12 ();
	QCPP_DONEG ();
}
void gremlin_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand13 ();
	QCPP_DONEG ();
}
void gremlin_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand14 ();
	QCPP_DONEG ();
}
void gremlin_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand15 ();
	QCPP_DONEG ();
}
void gremlin_stand16 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand16 ();
	QCPP_DONEG ();
}
void gremlin_stand17 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_stand17 ();
	QCPP_DONEG ();
}
void gremlin_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk1 ();
	QCPP_DONEG ();
}
void gremlin_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk2 ();
	QCPP_DONEG ();
}
void gremlin_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk3 ();
	QCPP_DONEG ();
}
void gremlin_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk4 ();
	QCPP_DONEG ();
}
void gremlin_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk5 ();
	QCPP_DONEG ();
}
void gremlin_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk6 ();
	QCPP_DONEG ();
}
void gremlin_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk7 ();
	QCPP_DONEG ();
}
void gremlin_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk8 ();
	QCPP_DONEG ();
}
void gremlin_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk9 ();
	QCPP_DONEG ();
}
void gremlin_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk10 ();
	QCPP_DONEG ();
}
void gremlin_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk11 ();
	QCPP_DONEG ();
}
void gremlin_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_walk12 ();
	QCPP_DONEG ();
}
void gremlin_run1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run1 ();
	QCPP_DONEG ();
}
void gremlin_run2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run2 ();
	QCPP_DONEG ();
}
void gremlin_run3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run3 ();
	QCPP_DONEG ();
}
void gremlin_run4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run4 ();
	QCPP_DONEG ();
}
void gremlin_run5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run5 ();
	QCPP_DONEG ();
}
void gremlin_run6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run6 ();
	QCPP_DONEG ();
}
void gremlin_run7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run7 ();
	QCPP_DONEG ();
}
void gremlin_run8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run8 ();
	QCPP_DONEG ();
}
void gremlin_run9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run9 ();
	QCPP_DONEG ();
}
void gremlin_run10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run10 ();
	QCPP_DONEG ();
}
void gremlin_run11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run11 ();
	QCPP_DONEG ();
}
void gremlin_run12 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run12 ();
	QCPP_DONEG ();
}
void gremlin_run13 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run13 ();
	QCPP_DONEG ();
}
void gremlin_run14 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run14 ();
	QCPP_DONEG ();
}
void gremlin_run15 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_run15 ();
	QCPP_DONEG ();
}
void gremlin_jump1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_jump2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_jump3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_jump4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_jump5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump5 ();
	QCPP_DONEG ();
}
void gremlin_jump6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump6 ();
	QCPP_DONEG ();
}
void gremlin_jump7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump7 ();
	QCPP_DONEG ();
}
void gremlin_jump8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump8 ();
	QCPP_DONEG ();
}
void gremlin_jump9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump9 ();
	QCPP_DONEG ();
}
void gremlin_jump10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump10 ();
	QCPP_DONEG ();
}
void gremlin_jump11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump11 (game::self ());
	QCPP_DONEG ();
}
void gremlin_jump12 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump12 ();
	QCPP_DONEG ();
}
void gremlin_jump13 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump13 ();
	QCPP_DONEG ();
}
void gremlin_jump14 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump14 ();
	QCPP_DONEG ();
}
void gremlin_jump15 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump15 ();
	QCPP_DONEG ();
}
void gremlin_jump16 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_jump16 ();
	QCPP_DONEG ();
}
void gremlin_shot1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_shot1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_shot2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_shot2 ();
	QCPP_DONEG ();
}
void gremlin_shot3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_shot3 ();
	QCPP_DONEG ();
}
void gremlin_shot4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_shot4 ();
	QCPP_DONEG ();
}
void gremlin_shot5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_shot5 ();
	QCPP_DONEG ();
}
void gremlin_shot6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_shot6 ();
	QCPP_DONEG ();
}
void gremlin_nail1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_nail1 ();
	QCPP_DONEG ();
}
void gremlin_nail2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_nail2 ();
	QCPP_DONEG ();
}
void gremlin_nail3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_nail3 ();
	QCPP_DONEG ();
}
void gremlin_nail4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_nail4 ();
	QCPP_DONEG ();
}
void gremlin_nail5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_nail5 ();
	QCPP_DONEG ();
}
void gremlin_nail6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_nail6 ();
	QCPP_DONEG ();
}
void gremlin_nail7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_nail7 ();
	QCPP_DONEG ();
}
void gremlin_laser1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_laser1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_laser2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_laser2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_laser3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_laser3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_laser4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_laser4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_laser5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_laser5 (game::self ());
	QCPP_DONEG ();
}
void gremlin_laser6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_laser6 (game::self ());
	QCPP_DONEG ();
}
void gremlin_laser7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_laser7 ();
	QCPP_DONEG ();
}
void gremlin_light1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_light1 ();
	QCPP_DONEG ();
}
void gremlin_light2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_light2 ();
	QCPP_DONEG ();
}
void gremlin_light3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_light3 ();
	QCPP_DONEG ();
}
void gremlin_light4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_light4 ();
	QCPP_DONEG ();
}
void gremlin_light5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_light5 ();
	QCPP_DONEG ();
}
void gremlin_rocket1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_rocket1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_rocket2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_rocket2 ();
	QCPP_DONEG ();
}
void gremlin_rocket3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_rocket3 ();
	QCPP_DONEG ();
}
void gremlin_rocket4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_rocket4 ();
	QCPP_DONEG ();
}
void gremlin_rocket5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_rocket5 ();
	QCPP_DONEG ();
}
void gremlin_rocket6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_rocket6 ();
	QCPP_DONEG ();
}
void gremlin_lunge1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge5 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge6 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge7 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge8 ();
	QCPP_DONEG ();
}
void gremlin_lunge9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge9 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge10 (game::self ());
	QCPP_DONEG ();
}
void gremlin_lunge11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_lunge11 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw5 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw6 ();
	QCPP_DONEG ();
}
void gremlin_claw7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw7 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw8 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw9 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw10 (game::self ());
	QCPP_DONEG ();
}
void gremlin_claw11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_claw11 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge5 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge6 ();
	QCPP_DONEG ();
}
void gremlin_gorge7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge7 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge8 ();
	QCPP_DONEG ();
}
void gremlin_gorge9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge9 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge10 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge11 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge12 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge12 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gorge13 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gorge13 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look5 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look6 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look7 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look8 (game::self ());
	QCPP_DONEG ();
}
void gremlin_look9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_look9 ();
	QCPP_DONEG ();
}
void gremlin_glook1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook1 ();
	QCPP_DONEG ();
}
void gremlin_glook2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook2 ();
	QCPP_DONEG ();
}
void gremlin_glook3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook3 ();
	QCPP_DONEG ();
}
void gremlin_glook4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook4 ();
	QCPP_DONEG ();
}
void gremlin_glook5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook5 ();
	QCPP_DONEG ();
}
void gremlin_glook6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook6 ();
	QCPP_DONEG ();
}
void gremlin_glook7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook7 ();
	QCPP_DONEG ();
}
void gremlin_glook8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook8 ();
	QCPP_DONEG ();
}
void gremlin_glook9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook9 ();
	QCPP_DONEG ();
}
void gremlin_glook10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook10 ();
	QCPP_DONEG ();
}
void gremlin_glook11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook11 ();
	QCPP_DONEG ();
}
void gremlin_glook12 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook12 ();
	QCPP_DONEG ();
}
void gremlin_glook13 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook13 ();
	QCPP_DONEG ();
}
void gremlin_glook14 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook14 ();
	QCPP_DONEG ();
}
void gremlin_glook15 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook15 ();
	QCPP_DONEG ();
}
void gremlin_glook16 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook16 ();
	QCPP_DONEG ();
}
void gremlin_glook17 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook17 ();
	QCPP_DONEG ();
}
void gremlin_glook18 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook18 ();
	QCPP_DONEG ();
}
void gremlin_glook19 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook19 ();
	QCPP_DONEG ();
}
void gremlin_glook20 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_glook20 ();
	QCPP_DONEG ();
}
void gremlin_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_pain1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_pain2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_pain3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_pain4 ();
	QCPP_DONEG ();
}
void gremlin_gunpain1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gunpain1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gunpain2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gunpain2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_gunpain3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gunpain3 ();
	QCPP_DONEG ();
}
void gremlin_pain ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void gremlin_spawn1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_spawn1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_spawn2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_spawn2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_spawn3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_spawn3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_spawn4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_spawn4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_spawn5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_spawn5 (game::self ());
	QCPP_DONEG ();
}
void gremlin_spawn6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_spawn6 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die3 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die4 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die5 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die6 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die7 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die8 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die9 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die9 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die10 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die10 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die11 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die11 (game::self ());
	QCPP_DONEG ();
}
void gremlin_die12 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die12 ();
	QCPP_DONEG ();
}
void gremlin_gib ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gib (game::self ());
	QCPP_DONEG ();
}
void gremlin_flip1 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip1 (game::self ());
	QCPP_DONEG ();
}
void gremlin_flip2 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip2 (game::self ());
	QCPP_DONEG ();
}
void gremlin_flip3 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip3 ();
	QCPP_DONEG ();
}
void gremlin_flip4 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip4 ();
	QCPP_DONEG ();
}
void gremlin_flip5 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip5 ();
	QCPP_DONEG ();
}
void gremlin_flip6 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip6 (game::self ());
	QCPP_DONEG ();
}
void gremlin_flip_stuck ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip_stuck (game::self ());
	QCPP_DONEG ();
}
void gremlin_flip7 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip7 (game::self ());
	QCPP_DONEG ();
}
void gremlin_flip8 ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip8 (game::self ());
	QCPP_DONEG ();
}
void GremlinDropBackpack ()
{
	float* const qg = qcvm->globals;
	qc::GremlinDropBackpack (game::self ());
	QCPP_DONEG ();
}
void gremlin_die ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_die ();
	QCPP_DONEG ();
}
void Gremlin_MeleeAttack ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_MeleeAttack (game::self ());
	QCPP_DONEG ();
}
void GremlinCheckNoAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GremlinCheckNoAmmo (game::self ());
}
void GremlinFindVictim ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::GremlinFindVictim (game::self ()).ofs ();
}
void Gremlin_FireRocket ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_FireRocket (game::self ());
	QCPP_DONEG ();
}
void Gremlin_FireNailGun ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_FireNailGun (F (OFS_PARM0));
	QCPP_DONEG ();
}
void Gremlin_FireLaserGun ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_FireLaserGun (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void Gremlin_FireShotGun ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_FireShotGun ();
	QCPP_DONEG ();
}
void Gremlin_FireSuperShotGun ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_FireSuperShotGun ();
	QCPP_DONEG ();
}
void Gremlin_FireLightningGun ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_FireLightningGun ();
	QCPP_DONEG ();
}
void GremlinFireProximityGrenade ()
{
	float* const qg = qcvm->globals;
	qc::GremlinFireProximityGrenade (game::self ());
	QCPP_DONEG ();
}
void GremlinWeaponAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GremlinWeaponAttack ();
}
void Gremlin_MissileAttack ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_MissileAttack ();
	QCPP_DONEG ();
}
void monster_gremlin ()
{
	float* const qg = qcvm->globals;
	qc::monster_gremlin (game::self ());
	QCPP_DONEG ();
}
void GremlinCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GremlinCheckAttack (game::self ());
}
void Gremlin_Melee ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_Melee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void Gremlin_ThrowHead ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_ThrowHead (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void Gremlin_Damage ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_Damage (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void Gremlin_Split ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_Split ();
	QCPP_DONEG ();
}
void Gremlin_Gorge ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_Gorge (F (OFS_PARM0));
	QCPP_DONEG ();
}
void Gremlin_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_JumpTouch (game::self ());
	QCPP_DONEG ();
}
void Gremlin_FlipTouch ()
{
	float* const qg = qcvm->globals;
	qc::Gremlin_FlipTouch (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
