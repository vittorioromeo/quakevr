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
#include "vr_to.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
constexpr int self = 28;
constexpr int parm0 = 4;
constexpr int FL_CLIENT_ = 620;
constexpr int TRUE_ = 617;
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
		I (OFS_RETURN) = I (l_victimWeapons + game::arrayIndex (F (OFS_PARM0), 8));
		F (86278) = F (l_return) == 0.0f;
		if (I (86278))
		{
			// continue;
			// best = victimWeapons[idx];
		}
		else
		{
			I (g::parm0) = I (l_idx);
			I (OFS_RETURN) = I (l_victimWeapons + game::arrayIndex (F (OFS_PARM0), 8));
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
			I (l_hand) = I (g::TRUE_);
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
	I (g::parm4) = I (g::TRUE_);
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
			I (g::parm3) = I (g::TRUE_);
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
				I (g::parm3) = I (g::TRUE_);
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
	QCPP_STOREP (I (86278), I (g::TRUE_));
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
	QCPP_RETURN (g::TRUE_, 371255);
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
			game::playFrame (G->gremlin_glook1);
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

// hip_mon_grem.qc:572
static void gremlin_walk1_act (Ent)
{
	QCPP_VM ();
	// void()   gremlin_walk1 =[ $walk1.asc,      gremlin_walk2 ] {
	bool t0;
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

// hip_mon_grem.qc:588
static void gremlin_run1_act (Ent)
{
	QCPP_VM ();
	// void()   gremlin_run1 =[ $run1.asc,      gremlin_run2 ] {
	bool t0;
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

// hip_mon_grem.qc:611
static void gremlin_jump5_act (Ent)
{
	QCPP_VM ();
	// void()   gremlin_jump5   =[ $jump5.asc,     gremlin_jump6   ]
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
	game::playFrame (G->gremlin_run1);
	// };
}

// hip_mon_grem.qc:656
static void gremlin_nail1_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_nail1   =[$gfire1.asc, gremlin_nail2  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:661
static void gremlin_nail2_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_nail2   =[$gfire1.asc, gremlin_nail3  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:666
static void gremlin_nail3_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_nail3   =[$gfire1.asc, gremlin_nail4  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:671
static void gremlin_nail4_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_nail4   =[$gfire1.asc, gremlin_nail5  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:676
static void gremlin_nail5_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_nail5   =[$gfire1.asc, gremlin_nail6  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:681
static void gremlin_nail6_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_nail6   =[$gfire1.asc, gremlin_nail7  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireNailGun(4);
	qc::Gremlin_FireNailGun (4.0f);
	// };
}

// hip_mon_grem.qc:691
static void gremlin_laser1_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_laser1   =[$gfire1.asc, gremlin_laser2  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:696
static void gremlin_laser2_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_laser2   =[$gfire1.asc, gremlin_laser3  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:701
static void gremlin_laser3_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_laser3   =[$gfire1.asc, gremlin_laser4  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:706
static void gremlin_laser4_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_laser4   =[$gfire1.asc, gremlin_laser5  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:711
static void gremlin_laser5_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_laser5   =[$gfire1.asc, gremlin_laser6  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:716
static void gremlin_laser6_act (Ent self)
{
	QCPP_VM ();
	// void() gremlin_laser6   =[$gfire1.asc, gremlin_laser7  ]
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// Gremlin_FireLaserGun(4);
	qc::Gremlin_FireLaserGun (self, 4.0f);
	// };
}

// hip_mon_grem.qc:799
static void gremlin_look9_act (Ent)
{
	QCPP_VM ();
	// void()   gremlin_look9   =[ $look9.asc,     gremlin_run1]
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

// hip_mon_grem.qc:836
static void gremlin_glook20_act (Ent)
{
	QCPP_VM ();
	// void()   gremlin_glook20   =[ $glook20.asc,     gremlin_glook20]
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
		game::playFrame (G->gremlin_gunpain1, self);
		// };
		return;
	}
	// gremlin_pain1();
	game::playFrame (G->gremlin_pain1, self);
	// };
}

// hip_mon_grem.qc:901
static void gremlin_spawn1_act (Ent self)
{
	QCPP_VM ();
	// void()   gremlin_spawn1 =[ $spawn1.asc,      gremlin_spawn2 ] {self.nextthink = time + 0.3;
	self.set (&qfields::nextthink, G->time + 0.300000012f);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// };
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
static void gremlin_flip1_act (Ent self)
{
	QCPP_VM ();
	// void()   gremlin_flip1    =[ $flip1.asc,    gremlin_flip2 ]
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
		game::playFrame (G->gremlin_flip8, self);
		// return;
		return;
	}
	// gremlin_gib();
	qc::gremlin_gib (self);
	// };
}

// hip_mon_grem.qc:968
static void gremlin_flip8_act (Ent self)
{
	// void()   gremlin_flip8    =[ $flip8.asc,    gremlin_flip8 ]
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
		game::playFrame (G->gremlin_flip1, self);
		// return;
		return;
	}
	// gremlin_die1();
	game::playFrame (G->gremlin_die1, self);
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
		game::playFrame (G->gremlin_gorge1, self);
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
		game::playFrame (G->gremlin_claw1, self);
		// }
		return;
	}
	// else if(num < 0.6)
	if (num < 0.600000024f)
	{
		// gremlin_lunge1();
		game::playFrame (G->gremlin_lunge1, self);
		// }
		return;
	}
	// gremlin_claw1();
	game::playFrame (G->gremlin_claw1, self);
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
	RadiusList inRange (self->origin, 1000.0f);
	head = inRange.next ();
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
		head = inRange.next ();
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
		game::playFrame (G->gremlin_shot1);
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
		game::playFrame (G->gremlin_shot1);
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
		game::playFrame (G->gremlin_nail3);
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_SUPER_NAILGUN)
	if (E (G->self)->weapon == 7.0f)
	{
		// gremlin_nail3();
		game::playFrame (G->gremlin_nail3);
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_GRENADE_LAUNCHER)
	if (E (G->self)->weapon == 8.0f)
	{
		// gremlin_rocket1();
		game::playFrame (G->gremlin_rocket1);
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
		game::playFrame (G->gremlin_rocket1);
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
		game::playFrame (G->gremlin_light1);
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
		game::playFrame (G->gremlin_laser3);
		// SUB_AttackFinished(1);
		qc::SUB_AttackFinished (game::self (), 1.0f);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(self.weapon == WID_PROXIMITY_GUN)
	if (E (G->self)->weapon == 9.0f)
	{
		// gremlin_rocket1();
		game::playFrame (G->gremlin_rocket1);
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
			game::playFrame (G->gremlin_jump1);
			// return;
			return;
		}
		// if(self.flags & FL_ONGROUND)
	}
	if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// gremlin_jump1();
		game::playFrame (G->gremlin_jump1);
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
		RadiusList inRange (pos, 35.0f);
		head = inRange.next ();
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
			head = inRange.next ();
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
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
	qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
	// WriteLong(MSG_BROADCAST, total_monsters);
	qc::WriteLong (to::everyoneLossy (), G->total_monsters);
	// setorigin(grem, pos);
	bi::setorigin (Ent (grem), pos);
	// entity temp = self;
	// self = grem;
	const SelfScope selfScope {Ent (grem)};
	// gremlin_spawn1();
	game::playFrame (G->gremlin_spawn1);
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
		game::playFrame (G->gremlin_look1);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_hip_mon_grem[] = {
	// hip_mon_grem.qc:554
	{fnum::gremlin_stand1, 0, fnum::gremlin_stand2, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand1.asc
	{fnum::gremlin_stand2, 1, fnum::gremlin_stand3, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand2.asc
	{fnum::gremlin_stand3, 2, fnum::gremlin_stand4, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand3.asc
	{fnum::gremlin_stand4, 3, fnum::gremlin_stand5, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand4.asc
	{fnum::gremlin_stand5, 4, fnum::gremlin_stand6, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand5.asc
	{fnum::gremlin_stand6, 5, fnum::gremlin_stand7, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand6.asc
	{fnum::gremlin_stand7, 6, fnum::gremlin_stand8, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand7.asc
	{fnum::gremlin_stand8, 7, fnum::gremlin_stand9, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand8.asc
	{fnum::gremlin_stand9, 8, fnum::gremlin_stand10, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand9.asc
	{fnum::gremlin_stand10, 9, fnum::gremlin_stand11, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand10.asc
	{fnum::gremlin_stand11, 10, fnum::gremlin_stand12, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand11.asc
	{fnum::gremlin_stand12, 11, fnum::gremlin_stand13, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand12.asc
	{fnum::gremlin_stand13, 12, fnum::gremlin_stand14, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand13.asc
	{fnum::gremlin_stand14, 13, fnum::gremlin_stand15, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand14.asc
	{fnum::gremlin_stand15, 14, fnum::gremlin_stand16, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand15.asc
	{fnum::gremlin_stand16, 15, fnum::gremlin_stand17, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand16.asc
	{fnum::gremlin_stand17, 16, fnum::gremlin_stand1, [] (Ent) { QCPP_VM (); qc::gremlin_stand (); game::self ().set (&qfields::nextthink, G->time + 0.200000003f); }}, // $stand17.asc

	// hip_mon_grem.qc:572
	{fnum::gremlin_walk1, 17, fnum::gremlin_walk2, gremlin_walk1_act}, // $walk1.asc
	{fnum::gremlin_walk2, 18, fnum::gremlin_walk3, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk2.asc
	{fnum::gremlin_walk3, 19, fnum::gremlin_walk4, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk3.asc
	{fnum::gremlin_walk4, 20, fnum::gremlin_walk5, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk4.asc
	{fnum::gremlin_walk5, 21, fnum::gremlin_walk6, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk5.asc
	{fnum::gremlin_walk6, 22, fnum::gremlin_walk7, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk6.asc
	{fnum::gremlin_walk7, 23, fnum::gremlin_walk8, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk7.asc
	{fnum::gremlin_walk8, 24, fnum::gremlin_walk9, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk8.asc
	{fnum::gremlin_walk9, 25, fnum::gremlin_walk10, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk9.asc
	{fnum::gremlin_walk10, 26, fnum::gremlin_walk11, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk10.asc
	{fnum::gremlin_walk11, 27, fnum::gremlin_walk12, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk11.asc
	{fnum::gremlin_walk12, 28, fnum::gremlin_walk1, [] (Ent) { qc::gremlin_walk (8.0f); }}, // $walk12.asc

	// hip_mon_grem.qc:588
	{fnum::gremlin_run1, 29, fnum::gremlin_run2, gremlin_run1_act}, // $run1.asc
	{fnum::gremlin_run2, 30, fnum::gremlin_run3, [] (Ent) { qc::gremlin_run (8.0f); }}, // $run2.asc
	{fnum::gremlin_run3, 31, fnum::gremlin_run4, [] (Ent) { qc::gremlin_run (12.0f); }}, // $run3.asc
	{fnum::gremlin_run4, 32, fnum::gremlin_run5, [] (Ent) { qc::gremlin_run (16.0f); }}, // $run4.asc
	{fnum::gremlin_run5, 33, fnum::gremlin_run6, [] (Ent) { qc::gremlin_run (16.0f); }}, // $run5.asc
	{fnum::gremlin_run6, 34, fnum::gremlin_run7, [] (Ent) { qc::gremlin_run (12.0f); }}, // $run6.asc
	{fnum::gremlin_run7, 35, fnum::gremlin_run8, [] (Ent) { qc::gremlin_run (8.0f); }}, // $run7.asc
	{fnum::gremlin_run8, 36, fnum::gremlin_run9, [] (Ent) { qc::gremlin_run (0.0f); }}, // $run8.asc
	{fnum::gremlin_run9, 37, fnum::gremlin_run10, [] (Ent) { qc::gremlin_run (8.0f); }}, // $run9.asc
	{fnum::gremlin_run10, 38, fnum::gremlin_run11, [] (Ent) { qc::gremlin_run (12.0f); }}, // $run10.asc
	{fnum::gremlin_run11, 39, fnum::gremlin_run12, [] (Ent) { qc::gremlin_run (16.0f); }}, // $run11.asc
	{fnum::gremlin_run12, 40, fnum::gremlin_run1, [] (Ent) { qc::gremlin_run (16.0f); }}, // $run12.asc
	{fnum::gremlin_run13, 41, fnum::gremlin_run14, [] (Ent) { qc::gremlin_run (12.0f); }}, // $run13.asc
	{fnum::gremlin_run14, 42, fnum::gremlin_run15, [] (Ent) { qc::gremlin_run (8.0f); }}, // $run14.asc
	{fnum::gremlin_run15, 43, fnum::gremlin_run1, [] (Ent) { qc::gremlin_run (0.0f); }}, // $run15.asc

	// hip_mon_grem.qc:607
	{fnum::gremlin_jump1, 44, fnum::gremlin_jump2, [] (Ent self) { qc::ai_face (self); }}, // $jump1.asc
	{fnum::gremlin_jump2, 45, fnum::gremlin_jump3, [] (Ent self) { qc::ai_face (self); }}, // $jump2.asc
	{fnum::gremlin_jump3, 46, fnum::gremlin_jump4, [] (Ent self) { qc::ai_face (self); }}, // $jump3.asc
	{fnum::gremlin_jump4, 47, fnum::gremlin_jump5, [] (Ent self) { qc::ai_face (self); }}, // $jump4.asc
	{fnum::gremlin_jump5, 48, fnum::gremlin_jump6, gremlin_jump5_act}, // $jump5.asc
	{fnum::gremlin_jump6, 49, fnum::gremlin_jump7}, // $jump6.asc
	{fnum::gremlin_jump7, 50, fnum::gremlin_jump8}, // $jump7.asc
	{fnum::gremlin_jump8, 51, fnum::gremlin_jump9}, // $jump8.asc
	{fnum::gremlin_jump9, 52, fnum::gremlin_jump10}, // $jump9.asc
	{fnum::gremlin_jump10, 53, fnum::gremlin_jump11}, // $jump10.asc
	{fnum::gremlin_jump11, 54, fnum::gremlin_jump1, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 3.0f); }}, // $jump11.asc
	{fnum::gremlin_jump12, 55, fnum::gremlin_jump13}, // $jump12.asc
	{fnum::gremlin_jump13, 56, fnum::gremlin_jump14}, // $jump13.asc
	{fnum::gremlin_jump14, 57, fnum::gremlin_jump15}, // $jump14.asc
	{fnum::gremlin_jump15, 58, fnum::gremlin_jump16}, // $jump15.asc
	{fnum::gremlin_jump16, 59, fnum::gremlin_run1}, // $jump16.asc

	// hip_mon_grem.qc:645
	{fnum::gremlin_shot1, 135, fnum::gremlin_shot2, [] (Ent self) { QCPP_VM (); self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_)); }}, // $gfire1.asc
	{fnum::gremlin_shot2, 136, fnum::gremlin_shot3}, // $gfire2.asc
	{fnum::gremlin_shot3, 137, fnum::gremlin_shot4}, // $gfire3.asc
	{fnum::gremlin_shot4, 138, fnum::gremlin_shot5}, // $gfire4.asc
	{fnum::gremlin_shot5, 139, fnum::gremlin_shot6}, // $gfire5.asc
	{fnum::gremlin_shot6, 140, fnum::gremlin_run1}, // $gfire6.asc

	// hip_mon_grem.qc:656
	{fnum::gremlin_nail1, 135, fnum::gremlin_nail2, gremlin_nail1_act}, // $gfire1.asc
	{fnum::gremlin_nail2, 135, fnum::gremlin_nail3, gremlin_nail2_act}, // $gfire1.asc
	{fnum::gremlin_nail3, 135, fnum::gremlin_nail4, gremlin_nail3_act}, // $gfire1.asc
	{fnum::gremlin_nail4, 135, fnum::gremlin_nail5, gremlin_nail4_act}, // $gfire1.asc
	{fnum::gremlin_nail5, 135, fnum::gremlin_nail6, gremlin_nail5_act}, // $gfire1.asc
	{fnum::gremlin_nail6, 135, fnum::gremlin_nail7, gremlin_nail6_act}, // $gfire1.asc
	{fnum::gremlin_nail7, 135, fnum::gremlin_run1}, // $gfire1.asc

	// hip_mon_grem.qc:691
	{fnum::gremlin_laser1, 135, fnum::gremlin_laser2, gremlin_laser1_act}, // $gfire1.asc
	{fnum::gremlin_laser2, 135, fnum::gremlin_laser3, gremlin_laser2_act}, // $gfire1.asc
	{fnum::gremlin_laser3, 135, fnum::gremlin_laser4, gremlin_laser3_act}, // $gfire1.asc
	{fnum::gremlin_laser4, 135, fnum::gremlin_laser5, gremlin_laser4_act}, // $gfire1.asc
	{fnum::gremlin_laser5, 135, fnum::gremlin_laser6, gremlin_laser5_act}, // $gfire1.asc
	{fnum::gremlin_laser6, 135, fnum::gremlin_laser7, gremlin_laser6_act}, // $gfire1.asc
	{fnum::gremlin_laser7, 135, fnum::gremlin_run1}, // $gfire1.asc

	// hip_mon_grem.qc:726
	{fnum::gremlin_light1, 135, fnum::gremlin_light2, [] (Ent) { qc::Gremlin_FireLightningGun (); }}, // $gfire1.asc
	{fnum::gremlin_light2, 135, fnum::gremlin_light3, [] (Ent) { qc::Gremlin_FireLightningGun (); }}, // $gfire1.asc
	{fnum::gremlin_light3, 135, fnum::gremlin_light4, [] (Ent) { qc::Gremlin_FireLightningGun (); }}, // $gfire1.asc
	{fnum::gremlin_light4, 135, fnum::gremlin_light5, [] (Ent) { qc::Gremlin_FireLightningGun (); }}, // $gfire1.asc
	{fnum::gremlin_light5, 135, fnum::gremlin_run1}, // $gfire1.asc

	// hip_mon_grem.qc:746
	{fnum::gremlin_rocket1, 135, fnum::gremlin_rocket2, [] (Ent self) { QCPP_VM (); self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_)); }}, // $gfire1.asc
	{fnum::gremlin_rocket2, 136, fnum::gremlin_rocket3}, // $gfire2.asc
	{fnum::gremlin_rocket3, 137, fnum::gremlin_rocket4}, // $gfire3.asc
	{fnum::gremlin_rocket4, 138, fnum::gremlin_rocket5}, // $gfire4.asc
	{fnum::gremlin_rocket5, 139, fnum::gremlin_rocket6}, // $gfire5.asc
	{fnum::gremlin_rocket6, 140, fnum::gremlin_run1}, // $gfire6.asc

	// hip_mon_grem.qc:753
	{fnum::gremlin_lunge1, 124, fnum::gremlin_lunge2, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge1.asc
	{fnum::gremlin_lunge2, 125, fnum::gremlin_lunge3, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge2.asc
	{fnum::gremlin_lunge3, 126, fnum::gremlin_lunge4, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge3.asc
	{fnum::gremlin_lunge4, 127, fnum::gremlin_lunge5, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge4.asc
	{fnum::gremlin_lunge5, 128, fnum::gremlin_lunge6, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge5.asc
	{fnum::gremlin_lunge6, 129, fnum::gremlin_lunge7, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge6.asc
	{fnum::gremlin_lunge7, 130, fnum::gremlin_lunge8, [] (Ent self) { qc::ai_charge (self, 15.0f); }}, // $lunge7.asc
	{fnum::gremlin_lunge8, 131, fnum::gremlin_lunge9, [] (Ent self) { qc::ai_charge (self, 0.0f); qc::Gremlin_Melee (0.0f); }}, // $lunge8.asc
	{fnum::gremlin_lunge9, 132, fnum::gremlin_lunge10, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge9.asc
	{fnum::gremlin_lunge10, 133, fnum::gremlin_lunge11, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge10.asc
	{fnum::gremlin_lunge11, 134, fnum::gremlin_run1, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $lunge11.asc

	// hip_mon_grem.qc:765
	{fnum::gremlin_claw1, 60, fnum::gremlin_claw2, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk1.asc
	{fnum::gremlin_claw2, 61, fnum::gremlin_claw3, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk2.asc
	{fnum::gremlin_claw3, 62, fnum::gremlin_claw4, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk3.asc
	{fnum::gremlin_claw4, 63, fnum::gremlin_claw5, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk4.asc
	{fnum::gremlin_claw5, 64, fnum::gremlin_claw6, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk5.asc
	{fnum::gremlin_claw6, 65, fnum::gremlin_claw7, [] (Ent self) { qc::ai_charge (self, 0.0f); qc::Gremlin_Melee (200.0f); }}, // $attk6.asc
	{fnum::gremlin_claw7, 66, fnum::gremlin_claw8, [] (Ent self) { qc::ai_charge (self, 15.0f); }}, // $attk7.asc
	{fnum::gremlin_claw8, 67, fnum::gremlin_claw9, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk8.asc
	{fnum::gremlin_claw9, 68, fnum::gremlin_claw10, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk9.asc
	{fnum::gremlin_claw10, 69, fnum::gremlin_claw11, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk10.asc
	{fnum::gremlin_claw11, 70, fnum::gremlin_run1, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attk11.asc

	// hip_mon_grem.qc:777
	{fnum::gremlin_gorge1, 71, fnum::gremlin_gorge2, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $maul1.asc
	{fnum::gremlin_gorge2, 72, fnum::gremlin_gorge3, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $maul2.asc
	{fnum::gremlin_gorge3, 73, fnum::gremlin_gorge4, [] (Ent self) { qc::ai_charge (self, 2.0f); }}, // $maul3.asc
	{fnum::gremlin_gorge4, 74, fnum::gremlin_gorge5, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul4.asc
	{fnum::gremlin_gorge5, 75, fnum::gremlin_gorge6, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul5.asc
	{fnum::gremlin_gorge6, 76, fnum::gremlin_gorge7, [] (Ent self) { qc::ai_charge (self, 0.0f); qc::Gremlin_Gorge (200.0f); }}, // $maul6.asc
	{fnum::gremlin_gorge7, 77, fnum::gremlin_gorge8, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul7.asc
	{fnum::gremlin_gorge8, 78, fnum::gremlin_gorge9, [] (Ent self) { qc::ai_charge (self, 0.0f); qc::Gremlin_Gorge (-200.0f); }}, // $maul8.asc
	{fnum::gremlin_gorge9, 79, fnum::gremlin_gorge10, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul9.asc
	{fnum::gremlin_gorge10, 80, fnum::gremlin_gorge11, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul10.asc
	{fnum::gremlin_gorge11, 81, fnum::gremlin_gorge12, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul11.asc
	{fnum::gremlin_gorge12, 82, fnum::gremlin_gorge13, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul12.asc
	{fnum::gremlin_gorge13, 83, fnum::gremlin_gorge1, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $maul13.asc

	// hip_mon_grem.qc:791
	{fnum::gremlin_look1, 90, fnum::gremlin_look2, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look1.asc
	{fnum::gremlin_look2, 91, fnum::gremlin_look3, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look2.asc
	{fnum::gremlin_look3, 92, fnum::gremlin_look4, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look3.asc
	{fnum::gremlin_look4, 93, fnum::gremlin_look5, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look4.asc
	{fnum::gremlin_look5, 94, fnum::gremlin_look6, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look5.asc
	{fnum::gremlin_look6, 95, fnum::gremlin_look7, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look6.asc
	{fnum::gremlin_look7, 96, fnum::gremlin_look8, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look7.asc
	{fnum::gremlin_look8, 97, fnum::gremlin_look9, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.200000003f); }}, // $look8.asc
	{fnum::gremlin_look9, 98, fnum::gremlin_run1, gremlin_look9_act}, // $look9.asc

	// hip_mon_grem.qc:817
	{fnum::gremlin_glook1, 141, fnum::gremlin_glook2}, // $glook1.asc
	{fnum::gremlin_glook2, 142, fnum::gremlin_glook3}, // $glook2.asc
	{fnum::gremlin_glook3, 143, fnum::gremlin_glook4}, // $glook3.asc
	{fnum::gremlin_glook4, 144, fnum::gremlin_glook5}, // $glook4.asc
	{fnum::gremlin_glook5, 145, fnum::gremlin_glook6}, // $glook5.asc
	{fnum::gremlin_glook6, 146, fnum::gremlin_glook7}, // $glook6.asc
	{fnum::gremlin_glook7, 147, fnum::gremlin_glook8}, // $glook7.asc
	{fnum::gremlin_glook8, 148, fnum::gremlin_glook9}, // $glook8.asc
	{fnum::gremlin_glook9, 149, fnum::gremlin_glook10}, // $glook9.asc
	{fnum::gremlin_glook10, 150, fnum::gremlin_glook11}, // $glook10.asc
	{fnum::gremlin_glook11, 151, fnum::gremlin_glook12}, // $glook11.asc
	{fnum::gremlin_glook12, 152, fnum::gremlin_glook13}, // $glook12.asc
	{fnum::gremlin_glook13, 153, fnum::gremlin_glook14}, // $glook13.asc
	{fnum::gremlin_glook14, 154, fnum::gremlin_glook15}, // $glook14.asc
	{fnum::gremlin_glook15, 155, fnum::gremlin_glook16}, // $glook15.asc
	{fnum::gremlin_glook16, 156, fnum::gremlin_glook17}, // $glook16.asc
	{fnum::gremlin_glook17, 157, fnum::gremlin_glook18}, // $glook17.asc
	{fnum::gremlin_glook18, 158, fnum::gremlin_glook19}, // $glook18.asc
	{fnum::gremlin_glook19, 159, fnum::gremlin_glook20}, // $glook19.asc
	{fnum::gremlin_glook20, 160, fnum::gremlin_glook20, gremlin_glook20_act}, // $glook20.asc

	// hip_mon_grem.qc:854
	{fnum::gremlin_pain1, 100, fnum::gremlin_pain2, [] (Ent self) { qc::ai_back (self, 4.0f); }}, // $pain1.asc
	{fnum::gremlin_pain2, 101, fnum::gremlin_pain3, [] (Ent self) { qc::ai_back (self, 4.0f); }}, // $pain2.asc
	{fnum::gremlin_pain3, 102, fnum::gremlin_pain4, [] (Ent self) { qc::ai_back (self, 2.0f); }}, // $pain3.asc
	{fnum::gremlin_pain4, 103, fnum::gremlin_run1}, // $pain4.asc

	// hip_mon_grem.qc:859
	{fnum::gremlin_gunpain1, 161, fnum::gremlin_gunpain2, [] (Ent self) { qc::ai_back (self, 4.0f); }}, // $gpain1.asc
	{fnum::gremlin_gunpain2, 162, fnum::gremlin_gunpain3, [] (Ent self) { qc::ai_back (self, 2.0f); }}, // $gpain2.asc
	{fnum::gremlin_gunpain3, 163, fnum::gremlin_run1}, // $gpain3.asc

	// hip_mon_grem.qc:901
	{fnum::gremlin_spawn1, 84, fnum::gremlin_spawn2, gremlin_spawn1_act}, // $spawn1.asc
	{fnum::gremlin_spawn2, 85, fnum::gremlin_spawn3, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.300000012f); }}, // $spawn2.asc
	{fnum::gremlin_spawn3, 86, fnum::gremlin_spawn4, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.300000012f); }}, // $spawn3.asc
	{fnum::gremlin_spawn4, 87, fnum::gremlin_spawn5, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.300000012f); }}, // $spawn4.asc
	{fnum::gremlin_spawn5, 88, fnum::gremlin_spawn6, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 0.300000012f); }}, // $spawn5.asc
	{fnum::gremlin_spawn6, 89, fnum::gremlin_run1, [] (Ent self) { QCPP_VM (); self.set (&qfields::th_pain, G->gremlin_pain); }}, // $spawn6.asc

	// hip_mon_grem.qc:913
	{fnum::gremlin_die1, 104, fnum::gremlin_die2, [] (Ent self) { QCPP_VM (); qc::sound (self, G->VR_ATT_DAGGER_, qstr::grem_death_wav, 1.0f, G->TRUE_); }}, // $death1.asc
	{fnum::gremlin_die2, 105, fnum::gremlin_die3, [] (Ent self) { qc::ai_forward (self, 2.0f); }}, // $death2.asc
	{fnum::gremlin_die3, 106, fnum::gremlin_die4, [] (Ent self) { qc::ai_forward (self, 1.0f); }}, // $death3.asc
	{fnum::gremlin_die4, 107, fnum::gremlin_die5, [] (Ent self) { qc::ai_forward (self, 2.0f); }}, // $death4.asc
	{fnum::gremlin_die5, 108, fnum::gremlin_die6, [] (Ent self) { qc::ai_forward (self, 1.0f); }}, // $death5.asc
	{fnum::gremlin_die6, 109, fnum::gremlin_die7, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death6.asc
	{fnum::gremlin_die7, 110, fnum::gremlin_die8, [] (Ent self) { qc::ai_forward (self, 2.0f); }}, // $death7.asc
	{fnum::gremlin_die8, 111, fnum::gremlin_die9, [] (Ent self) { qc::ai_forward (self, 1.0f); }}, // $death8.asc
	{fnum::gremlin_die9, 112, fnum::gremlin_die10, [] (Ent self) { qc::ai_forward (self, 2.0f); }}, // $death9.asc
	{fnum::gremlin_die10, 113, fnum::gremlin_die11, [] (Ent self) { qc::ai_forward (self, 1.0f); }}, // $death10.asc
	{fnum::gremlin_die11, 114, fnum::gremlin_die12, [] (Ent self) { qc::ai_forward (self, 2.0f); }}, // $death11.asc
	{fnum::gremlin_die12, 115, fnum::gremlin_die12}, // $death12.asc

	// hip_mon_grem.qc:937
	{fnum::gremlin_flip1, 116, fnum::gremlin_flip2, gremlin_flip1_act}, // $flip1.asc
	{fnum::gremlin_flip2, 117, fnum::gremlin_flip3, [] (Ent self) { qc::ai_face (self); }}, // $flip2.asc
	{fnum::gremlin_flip3, 118, fnum::gremlin_flip4}, // $flip3.asc
	{fnum::gremlin_flip4, 119, fnum::gremlin_flip5}, // $flip4.asc
	{fnum::gremlin_flip5, 120, fnum::gremlin_flip6}, // $flip5.asc
	{fnum::gremlin_flip6, 121, fnum::gremlin_flip7, [] (Ent self) { QCPP_VM (); self.set (&qfields::touch, G->Gremlin_FlipTouch); }}, // $flip6.asc
	{fnum::gremlin_flip7, 122, fnum::gremlin_flip_stuck, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 3.0f); }}, // $flip7.asc
	{fnum::gremlin_flip8, 123, fnum::gremlin_flip8, gremlin_flip8_act}, // $flip8.asc
};
// clang-format on
extern const game::FrameTable hip_mon_grem_frames {frames_hip_mon_grem, (int)Q_COUNTOF (frames_hip_mon_grem)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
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
void gremlin_pain ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void gremlin_gib ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_gib (game::self ());
	QCPP_DONEG ();
}
void gremlin_flip_stuck ()
{
	float* const qg = qcvm->globals;
	qc::gremlin_flip_stuck (game::self ());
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
