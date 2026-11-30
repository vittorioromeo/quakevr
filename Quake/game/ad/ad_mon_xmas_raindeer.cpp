// ad_mon_xmas_raindeer.cpp -- the game code of QuakeC's ad/ad_mon_xmas_raindeer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_xmas.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_misc.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_idlebusy = 3502;
constexpr int think = 44;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int lefty = 471;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int ad_gibtype = 3819;
constexpr int ad_bboxtype = 3202;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int ad_exactskin = 3383;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_death_dmg = 3499;
constexpr int ad_gibhealth = 3231;
constexpr int ad_blockudeath = 3820;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_poisonous = 3098;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_xmas_raindeer.qc:28
void ad_raind_idlefeet1 ()
{
	QCPP_ENTERF(18190, 3);
	// void() ad_raind_idlefeet1 = [ $idlefeet1, ad_raind_idlefeet2 ] {ad_monster_footstep(ad_FALSE);ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_raind_idlefeet2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(592163, 1, qct::ad_monster_footstep);
	QCPP_CALL(592164, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:29
void ad_raind_idlefeet2 ()
{
	QCPP_ENTERF(18191, 2);
	// void() ad_raind_idlefeet2 = [ $idlefeet2, ad_raind_idlefeet3 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_raind_idlefeet3);
	QCPP_CALL(592167, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:30
void ad_raind_idlefeet3 ()
{
	QCPP_ENTERF(18192, 3);
	// void() ad_raind_idlefeet3 = [ $idlefeet3, ad_raind_idlefeet4 ] {ad_monster_footstep(ad_FALSE);ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_raind_idlefeet4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(592171, 1, qct::ad_monster_footstep);
	QCPP_CALL(592172, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:31
void ad_raind_idlefeet4 ()
{
	QCPP_ENTERF(18193, 2);
	// void() ad_raind_idlefeet4 = [ $idlefeet4, ad_raind_idlefeet5 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_raind_idlefeet5);
	QCPP_CALL(592175, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:32
void ad_raind_idlefeet5 ()
{
	QCPP_ENTERF(18194, 2);
	// void() ad_raind_idlefeet5 = [ $idlefeet5, ad_raind_idlefeet6 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_raind_idlefeet6);
	QCPP_CALL(592178, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:33
void ad_raind_idlefeet6 ()
{
	QCPP_ENTERF(18195, 2);
	// void() ad_raind_idlefeet6 = [ $idlefeet6, ad_raind_idlefeet7 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_raind_idlefeet7);
	QCPP_CALL(592181, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:34
void ad_raind_idlefeet7 ()
{
	QCPP_ENTERF(18196, 2);
	// void() ad_raind_idlefeet7 = [ $idlefeet7, ad_raind_stand1 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_raind_stand1);
	QCPP_CALL(592184, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:37
void ad_raind_stand1 ()
{
	QCPP_ENTERF(18197, 2);
	// void() ad_raind_stand1 = [ $stand1, ad_raind_stand2 ] { ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_raind_stand2);
	QCPP_CALL(592187, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(592188, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:38
void ad_raind_stand2 ()
{
	QCPP_ENTERF(18198, 2);
	// void() ad_raind_stand2 = [ $stand1, ad_raind_stand3 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_raind_stand3);
	QCPP_CALL(592191, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:39
void ad_raind_stand3 ()
{
	QCPP_ENTERF(18199, 2);
	// void() ad_raind_stand3 = [ $stand2, ad_raind_stand4 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_raind_stand4);
	QCPP_CALL(592194, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:40
void ad_raind_stand4 ()
{
	QCPP_ENTERF(18200, 2);
	// void() ad_raind_stand4 = [ $stand2, ad_raind_stand5 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_raind_stand5);
	QCPP_CALL(592197, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:41
void ad_raind_stand5 ()
{
	QCPP_ENTERF(18201, 2);
	// void() ad_raind_stand5 = [ $stand3, ad_raind_stand6 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_raind_stand6);
	QCPP_CALL(592200, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:42
void ad_raind_stand6 ()
{
	QCPP_ENTERF(18202, 2);
	// void() ad_raind_stand6 = [ $stand3, ad_raind_stand7 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_raind_stand7);
	QCPP_CALL(592203, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:43
void ad_raind_stand7 ()
{
	QCPP_ENTERF(18203, 2);
	// void() ad_raind_stand7 = [ $stand4, ad_raind_stand8 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_raind_stand8);
	QCPP_CALL(592206, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:44
void ad_raind_stand8 ()
{
	QCPP_ENTERF(18204, 4);
	// void() ad_raind_stand8 = [ $stand4, ad_raind_stand1 ] {
	QCPP_STATE(14.0f, G->ad_raind_stand1);
	// self.ad_idlebusy = ad_FALSE;
	QSETF(G->self, fld::ad_idlebusy, 592209, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) self.think = ad_raind_idlefeet1;
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		QSETI(G->self, fld::think, 592214, G->ad_raind_idlefeet1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:50
void ad_raind_walk1 ()
{
	QCPP_ENTERF(18205, 2);
	// void() ad_raind_walk1 = [ $run5, ad_raind_walk2 ] {ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(19.0f, G->ad_raind_walk2);
	QCPP_CALL(592218, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(592220, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:51
void ad_raind_walk2 ()
{
	QCPP_ENTERF(18206, 3);
	// void() ad_raind_walk2 = [ $run6, ad_raind_walk3 ] {ad_ai_walk(5);};
	QCPP_STATE(20.0f, G->ad_raind_walk3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(592224, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:52
void ad_raind_walk3 ()
{
	QCPP_ENTERF(18207, 3);
	// void() ad_raind_walk3 = [ $run7, ad_raind_walk4 ] {ad_ai_walk(10);};
	QCPP_STATE(21.0f, G->ad_raind_walk4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(592228, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:53
void ad_raind_walk4 ()
{
	QCPP_ENTERF(18208, 3);
	// void() ad_raind_walk4 = [ $run8, ad_raind_walk5 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	QCPP_STATE(22.0f, G->ad_raind_walk5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(592232, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(592234, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:54
void ad_raind_walk5 ()
{
	QCPP_ENTERF(18209, 3);
	// void() ad_raind_walk5 = [ $run1, ad_raind_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(15.0f, G->ad_raind_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(592238, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:55
void ad_raind_walk6 ()
{
	QCPP_ENTERF(18210, 3);
	// void() ad_raind_walk6 = [ $run2, ad_raind_walk7 ] {ad_ai_walk(13);};
	QCPP_STATE(16.0f, G->ad_raind_walk7);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(592242, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:56
void ad_raind_walk7 ()
{
	QCPP_ENTERF(18211, 3);
	// void() ad_raind_walk7 = [ $run3, ad_raind_walk8 ] {ad_ai_walk(5);};
	QCPP_STATE(17.0f, G->ad_raind_walk8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(592246, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:57
void ad_raind_walk8 ()
{
	QCPP_ENTERF(18212, 3);
	// void() ad_raind_walk8 = [ $run4, ad_raind_walk1 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(8);};
	QCPP_STATE(18.0f, G->ad_raind_walk1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(592250, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(592252, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:60
void ad_raind_run1 ()
{
	QCPP_ENTERF(18213, 2);
	// void() ad_raind_run1 = [ $run5, ad_raind_run2 ] {ad_monster_idle_sound();ad_ai_run(15);};
	QCPP_STATE(19.0f, G->ad_raind_run2);
	QCPP_CALL(592255, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(592257, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:61
void ad_raind_run2 ()
{
	QCPP_ENTERF(18214, 3);
	// void() ad_raind_run2 = [ $run6, ad_raind_run3 ] {ad_ai_run(10);};
	QCPP_STATE(20.0f, G->ad_raind_run3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(592261, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:62
void ad_raind_run3 ()
{
	QCPP_ENTERF(18215, 3);
	// void() ad_raind_run3 = [ $run7, ad_raind_run4 ] {ad_ai_run(20);};
	QCPP_STATE(21.0f, G->ad_raind_run4);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(592265, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:63
void ad_raind_run4 ()
{
	QCPP_ENTERF(18216, 3);
	// void() ad_raind_run4 = [ $run8, ad_raind_run5 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(10);};
	QCPP_STATE(22.0f, G->ad_raind_run5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(592269, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(592271, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:64
void ad_raind_run5 ()
{
	QCPP_ENTERF(18217, 3);
	// void() ad_raind_run5 = [ $run1, ad_raind_run6 ] {ad_ai_run(15);};
	QCPP_STATE(15.0f, G->ad_raind_run6);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(592275, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:65
void ad_raind_run6 ()
{
	QCPP_ENTERF(18218, 3);
	// void() ad_raind_run6 = [ $run2, ad_raind_run7 ] {ad_ai_run(25);};
	QCPP_STATE(16.0f, G->ad_raind_run7);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(592279, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:66
void ad_raind_run7 ()
{
	QCPP_ENTERF(18219, 3);
	// void() ad_raind_run7 = [ $run3, ad_raind_run8 ] {ad_ai_run(10);};
	QCPP_STATE(17.0f, G->ad_raind_run8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(592283, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:67
void ad_raind_run8 ()
{
	QCPP_ENTERF(18220, 3);
	// void() ad_raind_run8 = [ $run4, ad_raind_run1 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	QCPP_STATE(18.0f, G->ad_raind_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(592287, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(592289, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:73
void ad_raind_melee ()
{
	QCPP_ENTERF(18221, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_charge(10);
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(20);
	qc::ad_ai_damagebreakable(20.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEERAINDEER,ad_FALSE), ad_FALSE, ad_FALSE)) return; // AD support: reach and melee arc (fight.qc VR_MeleeBlow)
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(592308, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// sound(self, ad_CHAN_WEAPON, self.ad_pain_sound, ad_TRUE, ad_TRUE);
	qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->ad_pain_sound)), G->TRUE_, G->TRUE_);
	// ad_ldmg = (random() + random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:98
void ad_raind_ram1 ()
{
	QCPP_ENTERF(18222, 3);
	// void() ad_raind_ram1 = [ $rattack1, ad_raind_ram2 ] {ad_ai_charge(10);};
	QCPP_STATE(0.0f, G->ad_raind_ram2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(592346, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:99
void ad_raind_ram2 ()
{
	QCPP_ENTERF(18223, 2);
	// void() ad_raind_ram2 = [ $rattack2, ad_raind_ram3 ] {ad_raind_melee();};
	QCPP_STATE(1.0f, G->ad_raind_ram3);
	QCPP_CALL(592349, 0, qct::ad_raind_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:100
void ad_raind_ram3 ()
{
	QCPP_ENTERF(18224, 3);
	// void() ad_raind_ram3 = [ $rattack3, ad_raind_ram4 ] {ad_ai_charge(5);};
	QCPP_STATE(2.0f, G->ad_raind_ram4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(592353, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:101
void ad_raind_ram4 ()
{
	QCPP_ENTERF(18225, 4);
	float t0, t1;
	// void() ad_raind_ram4 = [ $rattack4, ad_raind_run1 ] {
	QCPP_STATE(3.0f, G->ad_raind_run1);
	// if (ad_ai_checkmelee(ad_MONAI_MELEERAINDEER,ad_FALSE) && self.enemy.health > 0) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.health > 0) self.think = ad_raind_ram1;
		if (E(G->self)->health > 0.0f)
		{
			QSETI(G->self, fld::think, 592370, G->ad_raind_ram1);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:112
void ad_raind_attack (glm::vec3 ad_sideofs)
{
	QCPP_ENTERF(18226, 2);
	int t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 592382, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// self.ad_attack_speed = ad_SPEED_RAINDROCK + (ad_skill * ad_SPEED_RAINDROCKSKILL);
	QSETF(G->self, fld::ad_attack_speed, 592386, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// if (self.lefty == 0)
	if (E(G->self)->lefty == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "xmas/raindeer/attack1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(69722, "xmas/raindeer/attack1.wav"), 1.0f, G->TRUE_);
		// else
		// sound (self, ad_CHAN_WEAPON, "xmas/raindeer/attack2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, QSTR(69723, "xmas/raindeer/attack2.wav"), 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	QSETF(G->self, fld::lefty, 592406, 1.0f - E(G->self)->lefty);
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_sideofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_sideofs);
	// ad_vec = v_right*(ad_sideofs_x+(random()*10));
	t0 = QI(qbi::random() * 10.0f);
	ad_vec = G->v_right * (ad_sideofs.x + QF(t0));
	// ad_dir = normalize((self.enemy.origin + ad_vec) - ad_org);
	ad_dir = qbi::normalize((E(E(G->self)->enemy)->origin + ad_vec) - ad_org);
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_RAINDEER, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_RAINDEER, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:140
void ad_raind_shoot1 ()
{
	QCPP_ENTERF(18227, 2);
	// void() ad_raind_shoot1 = [ $rattack1, ad_raind_shoot2 ] {ad_ai_face();};
	QCPP_STATE(0.0f, G->ad_raind_shoot2);
	QCPP_CALL(592433, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:141
void ad_raind_shoot2 ()
{
	QCPP_ENTERF(18228, 2);
	// void() ad_raind_shoot2 = [ $rattack2, ad_raind_shoot3 ] {};
	QCPP_STATE(1.0f, G->ad_raind_shoot3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:142
void ad_raind_shoot3 ()
{
	QCPP_ENTERF(18229, 2);
	// void() ad_raind_shoot3 = [ $rattack3, ad_raind_shoot4 ] {ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_raind_shoot4);
	QCPP_CALL(592438, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:143
void ad_raind_shoot4 ()
{
	QCPP_ENTERF(18230, 3);
	float t0;
	// void() ad_raind_shoot4 = [ $rattack4, ad_raind_shoot5 ] {
	QCPP_STATE(3.0f, G->ad_raind_shoot5);
	// if (ad_skill < ad_SKILL_HARD) {
	if (G->ad_skill < G->VR_ATT_DAGGER_)
	{
		// self.think = ad_raind_run1;
		QSETI(G->self, fld::think, 592443, G->ad_raind_run1);
		// if (random() < 0.5) ad_raind_attack('-2 -12 12');
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_raind_attack(glm::vec3(-2.0f, -12.0f, 12.0f));
			// else ad_raind_attack('-2 12 12');
			goto s592456;
		}
		qc::ad_raind_attack(glm::vec3(-2.0f, 12.0f, 12.0f));
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_raind_attack('-2 -12 12');
	qc::ad_raind_attack(glm::vec3(-2.0f, -12.0f, 12.0f));
	// };
s592456:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:153
void ad_raind_shoot5 ()
{
	QCPP_ENTERF(18231, 2);
	// void() ad_raind_shoot5 = [ $rattack1, ad_raind_shoot6 ] {ad_ai_face();};
	QCPP_STATE(0.0f, G->ad_raind_shoot6);
	QCPP_CALL(592458, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:154
void ad_raind_shoot6 ()
{
	QCPP_ENTERF(18232, 2);
	// void() ad_raind_shoot6 = [ $rattack2, ad_raind_shoot7 ] {};
	QCPP_STATE(1.0f, G->ad_raind_shoot7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:155
void ad_raind_shoot7 ()
{
	QCPP_ENTERF(18233, 2);
	// void() ad_raind_shoot7 = [ $rattack3, ad_raind_shoot8 ] {ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_raind_shoot8);
	QCPP_CALL(592463, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:156
void ad_raind_shoot8 ()
{
	QCPP_ENTERF(18234, 3);
	// void() ad_raind_shoot8 = [ $rattack4, ad_raind_run1 ] {
	QCPP_STATE(3.0f, G->ad_raind_run1);
	// ad_raind_attack('-2 12 12');
	QSETV(OFS_PARM0, glm::vec3(-2.0f, 12.0f, 12.0f));
	QCPP_CALL(592467, 1, qct::ad_raind_attack);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:163
void ad_raind_pain1 ()
{
	QCPP_ENTERF(18235, 2);
	// void() ad_raind_pain1 = [ $rattack1, ad_raind_pain2 ] {};
	QCPP_STATE(0.0f, G->ad_raind_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:164
void ad_raind_pain2 ()
{
	QCPP_ENTERF(18236, 3);
	// void() ad_raind_pain2 = [ $rattack2, ad_raind_pain3 ] {ad_ai_pain(4);};
	QCPP_STATE(1.0f, G->ad_raind_pain3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(592473, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:165
void ad_raind_pain3 ()
{
	QCPP_ENTERF(18237, 2);
	// void() ad_raind_pain3 = [ $rattack3, ad_raind_pain4 ] {};
	QCPP_STATE(2.0f, G->ad_raind_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:166
void ad_raind_pain4 ()
{
	QCPP_ENTERF(18238, 2);
	// void() ad_raind_pain4 = [ $rattack4, ad_raind_run1 ] {};
	QCPP_STATE(3.0f, G->ad_raind_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:170
void ad_raind_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(18239, 3);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) ad_raind_pain1 ();
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_raind_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.6;
			QSETF(G->self, fld::ad_pain_finished, 592500, G->time + 0.600000024f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 592502, 0.0f);
			// ad_raind_pain1 ();
			qc::ad_raind_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:191
void ad_raind_explode ()
{
	QCPP_ENTERF(18240, 2);
	int t0;
	// ad_entity_hide (self);
	qc::ad_entity_hide(G->self);
	// self.max_health = ad_MON_GIBFOUNTAIN;
	QSETF(G->self, fld::max_health, 592508, G->CONTENT_WATER_);
	// self.health = -100;
	QSETF(G->self, fld::health, 592510, -100.0f);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// if (self.ad_death_dmg > 0)
	if (E(G->self)->ad_death_dmg > 0.0f)
	{
		// ad_T_RadiusDamage (self, self, self.ad_death_dmg, world, ad_DAMAGEALL);
		qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->ad_death_dmg, G->world, G->FL_CLIENT_);
	}
	// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, self.ad_death_sound);
	qc::ad_SpawnExplosion(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E(G->self)->origin, QI(QF(E(G->self)->ad_death_sound)));
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_SpawnProjectileSmoke(self.origin, 200, 250, 100);
	qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 250.0f, 100.0f);
	// ad_ThrowGib(4, 2 + rint(random()*4));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
	qc::ad_ThrowGib(4.0f, QF(t0));
	// ad_ThrowGib(5, 2 + rint(random()*4));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 4.0f));
	qc::ad_ThrowGib(5.0f, QF(t0));
	// ad_ThrowGib(25, 1);
	qc::ad_ThrowGib(25.0f, 1.0f);
	// ad_ThrowGib(11, 2 + rint(random()*2));
	t0 = QI(2.0f + qbi::rint(qbi::random() * 2.0f));
	qc::ad_ThrowGib(11.0f, QF(t0));
	// self.ad_gibtype = ad_GIBTYPE_METAL;
	QSETF(G->self, fld::ad_gibtype, 592574, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ThrowGib(12, rint(random()*2));
	F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(12.0f, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:224
void ad_raind_die ()
{
	QCPP_ENTERF(18241, 1);
	// ad_monster_death_precheck();
	QCPP_CALL(592583, 0, qct::ad_monster_death_precheck);
	// sound (self, ad_CHAN_BODY, self.ad_death_sound, 1, ad_ATTN_NORM);
	F(OFS_PARM2) = QF(E(G->self)->ad_death_sound);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(592589, 5, qct::sound);
	// ad_raind_explode();
	QCPP_CALL(592590, 0, qct::ad_raind_explode);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:235
void ad_raind_deadbody ()
{
	QCPP_ENTERF(18242, 3);
	float t0;
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 592595, G->AID_LAVA_NAILS_);
	}
	// ad_monster_bbox();
	qc::ad_monster_bbox();
	// self.frame = $altar1;
	QSETF(G->self, fld::frame, 592598, 23.0f);
	// self.ad_exactskin = self.skin = 1;
	QSETF(G->self, fld::skin, 592600, 1.0f);
	QSETF(G->self, fld::ad_exactskin, 592602, 1.0f);
	// self.ad_gib2mdl = self.ad_gib1mdl;
	QSETI(G->self, fld::ad_gib2mdl, 592605, E(G->self)->ad_gib1mdl);
	// if (random() < 0.5) self.ad_gib3mdl = self.ad_gib1mdl;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 592611, E(G->self)->ad_gib1mdl);
	}
	// if (random() < 0.5) self.ad_gib4mdl = self.ad_gib1mdl;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib4mdl, 592617, E(G->self)->ad_gib1mdl);
	}
	// ad_misc_deadbody_setup();
	qc::ad_misc_deadbody_setup();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_xmas_raindeer.qc:253
void ad_monster_xmas_raindeer ()
{
	QCPP_ENTERF(18243, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/xmas/mon_raindeer.mdl";  // Brown meat
	QSETI(G->self, fld::mdl, 592625, QSTR(69730, "progs/xmas/mon_raindeer.mdl"));
	// self.ad_headmdl = "progs/xmas/h_raindeer.mdl";  // Bloody meat
	QSETI(G->self, fld::ad_headmdl, 592627, QSTR(69731, "progs/xmas/h_raindeer.mdl"));
	// self.ad_gib1mdl = "progs/xmas/gib_rdleg1.mdl";  // Bloody stump
	QSETI(G->self, fld::ad_gib1mdl, 592629, QSTR(69732, "progs/xmas/gib_rdleg1.mdl"));
	// self.ad_gib2mdl = "progs/xmas/gib_rdrockpack.mdl"; // Rocket backpack
	QSETI(G->self, fld::ad_gib2mdl, 592631, QSTR(69733, "progs/xmas/gib_rdrockpack.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_RAIND); // Snowy Rockets
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_RAIND);
	// precache_model (self.ad_gib1mdl);  // Legs
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);  // Rocket Packs
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// self.ad_idle_sound = "xmas/raindeer/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 592643, QSTR(69734, "xmas/raindeer/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = "xmas/raindeer/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 592647, QSTR(69735, "xmas/raindeer/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound ("xmas/raindeer/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69722, "xmas/raindeer/attack1.wav"));
	// precache_sound ("xmas/raindeer/attack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69723, "xmas/raindeer/attack2.wav"));
	// self.ad_pain_sound = "xmas/raindeer/hit.wav";
	QSETI(G->self, fld::ad_pain_sound, 592655, QSTR(67648, "xmas/raindeer/hit.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// self.ad_death_sound = "xmas/raindeer/death.wav";
	QSETI(G->self, fld::ad_death_sound, 592659, QSTR(69736, "xmas/raindeer/death.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// if (self.spawnflags & ad_MON_RAINDEER_DEAD) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_raind_deadbody(); return;
		qc::ad_raind_deadbody();
		QCPP_LEAVE(); return;
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 592669, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 592671, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 592676, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 200;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 592681, 200.0f);
	}
	// if (self.ad_death_dmg < 1) self.ad_death_dmg = ad_DAMAGE_RAINDEER;
	if (E(G->self)->ad_death_dmg < 1.0f)
	{
		QSETF(G->self, fld::ad_death_dmg, 592686, G->VR_MELEE_JUMP_);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB;  // Cannot be gibbed by weapons
	QSETF(G->self, fld::ad_gibhealth, 592688, G->ad_MON_NEVERGIB);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 592690, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 592692, 0.0f);
	// self.ad_pain_flinch = 30;    // Light pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 592694, 30.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 592696, 0.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small sounding feet
	QSETF(G->self, fld::ad_steptype, 592698, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	QSETF(G->self, fld::ad_attack_explosive, 592700, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;    // Not Supported
	QSETF(G->self, fld::ad_poisonous, 592702, 0.0f);
	// self.ad_meleeoffset = '24 0 20';  // Antler attack offset
	QSETV3(G->self, fld::ad_meleeoffset, 592704, glm::vec3(24.0f, 0.0f, 20.0f));
	// self.lefty = 0;      // Cycle attack sounds
	QSETF(G->self, fld::lefty, 592706, 0.0f);
	// self.ad_deathstring = " was trampled by a Raindeer\n";
	QSETI(G->self, fld::ad_deathstring, 592708, QSTR(69737, " was trampled by a Raindeer\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 592710, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 592712, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 592714, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 592716, 0.0f);
	// self.ad_th_checkattack = ad_RaindeerCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 592718, G->ad_RaindeerCheckAttack);
	// self.ad_th_stand = ad_raind_stand1;
	QSETI(G->self, fld::ad_th_stand, 592720, G->ad_raind_stand1);
	// self.ad_th_walk = ad_raind_walk1;
	QSETI(G->self, fld::ad_th_walk, 592722, G->ad_raind_walk1);
	// self.ad_th_run = ad_raind_run1;
	QSETI(G->self, fld::ad_th_run, 592724, G->ad_raind_run1);
	// self.ad_th_melee = ad_raind_ram1;
	QSETI(G->self, fld::ad_th_melee, 592726, G->ad_raind_ram1);
	// self.ad_th_missile = ad_raind_shoot1;
	QSETI(G->self, fld::ad_th_missile, 592728, G->ad_raind_shoot1);
	// self.ad_th_pain = ad_raind_pain;
	QSETI(G->self, fld::ad_th_pain, 592730, G->ad_raind_pain);
	// self.ad_th_die = ad_raind_die;
	QSETI(G->self, fld::ad_th_die, 592732, G->ad_raind_die);
	// self.ad_classtype = ad_CT_MONRAINDEER;
	QSETF(G->self, fld::ad_classtype, 592734, G->ad_CT_MONRAINDEER);
	// self.ad_classgroup = ad_CG_XMAS;
	QSETF(G->self, fld::ad_classgroup, 592736, G->ad_CG_XMAS);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 592738, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_raind_idlefeet1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_idlefeet1 ();
	QCPP_DONEG();
}
void ad_raind_idlefeet2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_idlefeet2 ();
	QCPP_DONEG();
}
void ad_raind_idlefeet3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_idlefeet3 ();
	QCPP_DONEG();
}
void ad_raind_idlefeet4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_idlefeet4 ();
	QCPP_DONEG();
}
void ad_raind_idlefeet5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_idlefeet5 ();
	QCPP_DONEG();
}
void ad_raind_idlefeet6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_idlefeet6 ();
	QCPP_DONEG();
}
void ad_raind_idlefeet7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_idlefeet7 ();
	QCPP_DONEG();
}
void ad_raind_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand1 ();
	QCPP_DONEG();
}
void ad_raind_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand2 ();
	QCPP_DONEG();
}
void ad_raind_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand3 ();
	QCPP_DONEG();
}
void ad_raind_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand4 ();
	QCPP_DONEG();
}
void ad_raind_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand5 ();
	QCPP_DONEG();
}
void ad_raind_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand6 ();
	QCPP_DONEG();
}
void ad_raind_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand7 ();
	QCPP_DONEG();
}
void ad_raind_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_stand8 ();
	QCPP_DONEG();
}
void ad_raind_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk1 ();
	QCPP_DONEG();
}
void ad_raind_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk2 ();
	QCPP_DONEG();
}
void ad_raind_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk3 ();
	QCPP_DONEG();
}
void ad_raind_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk4 ();
	QCPP_DONEG();
}
void ad_raind_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk5 ();
	QCPP_DONEG();
}
void ad_raind_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk6 ();
	QCPP_DONEG();
}
void ad_raind_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk7 ();
	QCPP_DONEG();
}
void ad_raind_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_walk8 ();
	QCPP_DONEG();
}
void ad_raind_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run1 ();
	QCPP_DONEG();
}
void ad_raind_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run2 ();
	QCPP_DONEG();
}
void ad_raind_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run3 ();
	QCPP_DONEG();
}
void ad_raind_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run4 ();
	QCPP_DONEG();
}
void ad_raind_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run5 ();
	QCPP_DONEG();
}
void ad_raind_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run6 ();
	QCPP_DONEG();
}
void ad_raind_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run7 ();
	QCPP_DONEG();
}
void ad_raind_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_run8 ();
	QCPP_DONEG();
}
void ad_raind_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_melee ();
	QCPP_DONEG();
}
void ad_raind_ram1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_ram1 ();
	QCPP_DONEG();
}
void ad_raind_ram2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_ram2 ();
	QCPP_DONEG();
}
void ad_raind_ram3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_ram3 ();
	QCPP_DONEG();
}
void ad_raind_ram4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_ram4 ();
	QCPP_DONEG();
}
void ad_raind_attack ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_attack (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_raind_shoot1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot1 ();
	QCPP_DONEG();
}
void ad_raind_shoot2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot2 ();
	QCPP_DONEG();
}
void ad_raind_shoot3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot3 ();
	QCPP_DONEG();
}
void ad_raind_shoot4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot4 ();
	QCPP_DONEG();
}
void ad_raind_shoot5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot5 ();
	QCPP_DONEG();
}
void ad_raind_shoot6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot6 ();
	QCPP_DONEG();
}
void ad_raind_shoot7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot7 ();
	QCPP_DONEG();
}
void ad_raind_shoot8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_shoot8 ();
	QCPP_DONEG();
}
void ad_raind_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_pain1 ();
	QCPP_DONEG();
}
void ad_raind_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_pain2 ();
	QCPP_DONEG();
}
void ad_raind_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_pain3 ();
	QCPP_DONEG();
}
void ad_raind_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_pain4 ();
	QCPP_DONEG();
}
void ad_raind_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_raind_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_explode ();
	QCPP_DONEG();
}
void ad_raind_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_die ();
	QCPP_DONEG();
}
void ad_raind_deadbody ()
{
	float *const qg = qcvm->globals;
	qc::ad_raind_deadbody ();
	QCPP_DONEG();
}
void ad_monster_xmas_raindeer ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_xmas_raindeer ();
	QCPP_DONEG();
}
} // namespace qct
