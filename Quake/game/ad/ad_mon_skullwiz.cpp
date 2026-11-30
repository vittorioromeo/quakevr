// ad_mon_skullwiz.cpp -- the game code of QuakeC's ad/ad_mon_skullwiz.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_skullwiz.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_mon.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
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
constexpr int velocity = 16;
constexpr int ideal_yaw = 85;
constexpr int angles_y = 20;
constexpr int ad_bodyphased = 3470;
constexpr int takedamage = 59;
constexpr int oldorigin = 13;
constexpr int solid = 9;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int ad_enemydist = 3518;
constexpr int targetname = 91;
constexpr int ad_movelast = 3315;
constexpr int ad_target2 = 3220;
constexpr int ad_pain_finished = 3035;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_finished = 3034;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int velocity_z = 18;
constexpr int frame = 30;
constexpr int ad_classtype = 3226;
constexpr int movetype = 8;
constexpr int count = 527;
constexpr int touch = 42;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int mdl = 496;
constexpr int state = 529;
constexpr int skin = 31;
constexpr int alpha = 662;
constexpr int pos1 = 530;
constexpr int aflag = 517;
constexpr int pos2 = 533;
constexpr int classname = 28;
constexpr int spawnflags = 89;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_updmissile = 3392;
constexpr int ltime = 7;
constexpr int health = 48;
constexpr int ad_gib2skin = 3787;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int height = 536;
constexpr int ad_distmin = 3398;
constexpr int ad_distmax = 3399;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_exactskin = 3383;
constexpr int ad_part_style = 3709;
constexpr int enemy = 75;
constexpr int mangle = 497;
constexpr int distance = 539;
} // namespace fld
namespace qb
{
constexpr int vectoyaw = 12;
constexpr int traceline = 15;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int spawn = 13;
constexpr int dprint = 22;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_skullwiz.qc:58
void ad_skullw_stand1 ()
{
	QCPP_ENTERF(17064, 4);
	// void() ad_skullw_stand1 =[ $stand1, ad_skullw_stand2 ] {
	QCPP_STATE(106.0f, G->ad_skullw_stand2);
	// self.ad_idlebusy=ad_SKULLW_STAND; ad_monster_idle_sound();ad_ai_stand();};
	QSETF(G->self, fld::ad_idlebusy, 581987, G->TRUE_);
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:60
void ad_skullw_stand2 ()
{
	QCPP_ENTERF(17065, 2);
	// void() ad_skullw_stand2 =[ $stand18, ad_skullw_stand3 ] {ad_ai_stand();};
	QCPP_STATE(123.0f, G->ad_skullw_stand3);
	QCPP_CALL(581993, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:61
void ad_skullw_stand3 ()
{
	QCPP_ENTERF(17066, 2);
	// void() ad_skullw_stand3 =[ $stand16, ad_skullw_stand4 ] {ad_ai_stand();};
	QCPP_STATE(121.0f, G->ad_skullw_stand4);
	QCPP_CALL(581996, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:62
void ad_skullw_stand4 ()
{
	QCPP_ENTERF(17067, 2);
	// void() ad_skullw_stand4 =[ $stand14, ad_skullw_stand5 ] {ad_ai_stand();};
	QCPP_STATE(119.0f, G->ad_skullw_stand5);
	QCPP_CALL(581999, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:63
void ad_skullw_stand5 ()
{
	QCPP_ENTERF(17068, 2);
	// void() ad_skullw_stand5 =[ $stand12, ad_skullw_stand6 ] {ad_ai_stand();};
	QCPP_STATE(117.0f, G->ad_skullw_stand6);
	QCPP_CALL(582002, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:64
void ad_skullw_stand6 ()
{
	QCPP_ENTERF(17069, 2);
	// void() ad_skullw_stand6 =[ $stand3, ad_skullw_stand7 ] {ad_ai_stand();};
	QCPP_STATE(108.0f, G->ad_skullw_stand7);
	QCPP_CALL(582005, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:65
void ad_skullw_stand7 ()
{
	QCPP_ENTERF(17070, 2);
	// void() ad_skullw_stand7 =[ $stand5, ad_skullw_stand8 ] {ad_ai_stand();};
	QCPP_STATE(110.0f, G->ad_skullw_stand8);
	QCPP_CALL(582008, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:66
void ad_skullw_stand8 ()
{
	QCPP_ENTERF(17071, 2);
	// void() ad_skullw_stand8 =[ $stand7, ad_skullw_stand9 ] {ad_ai_stand();};
	QCPP_STATE(112.0f, G->ad_skullw_stand9);
	QCPP_CALL(582011, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:67
void ad_skullw_stand9 ()
{
	QCPP_ENTERF(17072, 2);
	// void() ad_skullw_stand9 =[ $stand9, ad_skullw_stand10 ] {ad_ai_stand();};
	QCPP_STATE(114.0f, G->ad_skullw_stand10);
	QCPP_CALL(582014, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:68
void ad_skullw_stand10 ()
{
	QCPP_ENTERF(17073, 2);
	// void() ad_skullw_stand10 =[ $stand11, ad_skullw_stand11 ] {ad_ai_stand();};
	QCPP_STATE(116.0f, G->ad_skullw_stand11);
	QCPP_CALL(582017, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:69
void ad_skullw_stand11 ()
{
	QCPP_ENTERF(17074, 2);
	// void() ad_skullw_stand11 =[ $stand13, ad_skullw_stand12 ] {ad_ai_stand();};
	QCPP_STATE(118.0f, G->ad_skullw_stand12);
	QCPP_CALL(582020, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:70
void ad_skullw_stand12 ()
{
	QCPP_ENTERF(17075, 2);
	// void() ad_skullw_stand12 =[ $stand15, ad_skullw_stand13 ] {ad_ai_stand();};
	QCPP_STATE(120.0f, G->ad_skullw_stand13);
	QCPP_CALL(582023, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:71
void ad_skullw_stand13 ()
{
	QCPP_ENTERF(17076, 2);
	// void() ad_skullw_stand13 =[ $stand17, ad_skullw_stand14 ] {ad_ai_stand();};
	QCPP_STATE(122.0f, G->ad_skullw_stand14);
	QCPP_CALL(582026, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:72
void ad_skullw_stand14 ()
{
	QCPP_ENTERF(17077, 2);
	// void() ad_skullw_stand14 =[ $stand19, ad_skullw_stand1 ] {ad_ai_stand();};
	QCPP_STATE(124.0f, G->ad_skullw_stand1);
	QCPP_CALL(582029, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:75
void ad_skullw_walk1 ()
{
	QCPP_ENTERF(17078, 3);
	// void() ad_skullw_walk1 =[ $walk1,  ad_skullw_walk2 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(125.0f, G->ad_skullw_walk2);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// self.ad_idlebusy=ad_SKULLW_WALK; ad_monster_idle_sound();ad_ai_walk(2);};
	QSETF(G->self, fld::ad_idlebusy, 582034, G->VR_ATT_DAGGER_);
	qc::ad_monster_idle_sound();
	qc::ad_ai_walk(2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:77
void ad_skullw_walk2 ()
{
	QCPP_ENTERF(17079, 3);
	// void() ad_skullw_walk2 =[ $walk3,  ad_skullw_walk3 ] {ad_ai_walk(5);};
	QCPP_STATE(127.0f, G->ad_skullw_walk3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582042, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:78
void ad_skullw_walk3 ()
{
	QCPP_ENTERF(17080, 3);
	// void() ad_skullw_walk3 =[ $walk4,  ad_skullw_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(128.0f, G->ad_skullw_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582046, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:79
void ad_skullw_walk4 ()
{
	QCPP_ENTERF(17081, 3);
	// void() ad_skullw_walk4 =[ $walk5,  ad_skullw_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(129.0f, G->ad_skullw_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582050, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:80
void ad_skullw_walk5 ()
{
	QCPP_ENTERF(17082, 3);
	// void() ad_skullw_walk5 =[ $walk7,  ad_skullw_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(131.0f, G->ad_skullw_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582054, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:81
void ad_skullw_walk6 ()
{
	QCPP_ENTERF(17083, 3);
	// void() ad_skullw_walk6 =[ $walk8,  ad_skullw_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(132.0f, G->ad_skullw_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582058, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:82
void ad_skullw_walk7 ()
{
	QCPP_ENTERF(17084, 3);
	// void() ad_skullw_walk7 =[ $walk9,  ad_skullw_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(133.0f, G->ad_skullw_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582062, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:83
void ad_skullw_walk8 ()
{
	QCPP_ENTERF(17085, 3);
	// void() ad_skullw_walk8 =[ $walk11, ad_skullw_walk9 ] {ad_ai_walk(2);};
	QCPP_STATE(135.0f, G->ad_skullw_walk9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582066, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:84
void ad_skullw_walk9 ()
{
	QCPP_ENTERF(17086, 3);
	// void() ad_skullw_walk9 =[ $walk12, ad_skullw_walk10 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(2);};
	QCPP_STATE(136.0f, G->ad_skullw_walk10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(582070, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582072, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:85
void ad_skullw_walk10 ()
{
	QCPP_ENTERF(17087, 3);
	// void() ad_skullw_walk10 =[ $walk13, ad_skullw_walk11 ] {ad_ai_walk(5);};
	QCPP_STATE(137.0f, G->ad_skullw_walk11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582076, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:86
void ad_skullw_walk11 ()
{
	QCPP_ENTERF(17088, 3);
	// void() ad_skullw_walk11 =[ $walk15, ad_skullw_walk12 ] {ad_ai_walk(5);};
	QCPP_STATE(139.0f, G->ad_skullw_walk12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(582080, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:87
void ad_skullw_walk12 ()
{
	QCPP_ENTERF(17089, 3);
	// void() ad_skullw_walk12 =[ $walk16, ad_skullw_walk13 ] {ad_ai_walk(4);};
	QCPP_STATE(140.0f, G->ad_skullw_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582084, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:88
void ad_skullw_walk13 ()
{
	QCPP_ENTERF(17090, 3);
	// void() ad_skullw_walk13 =[ $walk17, ad_skullw_walk14 ] {ad_ai_walk(4);};
	QCPP_STATE(141.0f, G->ad_skullw_walk14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(582088, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:89
void ad_skullw_walk14 ()
{
	QCPP_ENTERF(17091, 3);
	// void() ad_skullw_walk14 =[ $walk19, ad_skullw_walk15 ] {ad_ai_walk(2);};
	QCPP_STATE(143.0f, G->ad_skullw_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582092, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:90
void ad_skullw_walk15 ()
{
	QCPP_ENTERF(17092, 3);
	// void() ad_skullw_walk15 =[ $walk20, ad_skullw_walk16 ] {ad_ai_walk(2);};
	QCPP_STATE(144.0f, G->ad_skullw_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(582096, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:91
void ad_skullw_walk16 ()
{
	QCPP_ENTERF(17093, 3);
	// void() ad_skullw_walk16 =[ $walk22, ad_skullw_walk1 ] {ad_ai_walk(3);};
	QCPP_STATE(146.0f, G->ad_skullw_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(582100, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:95
void ad_skullw_transA1 ()
{
	QCPP_ENTERF(17094, 2);
	// void() ad_skullw_transA1 =[ $transA5, ad_skullw_transA2 ] {};
	QCPP_STATE(61.0f, G->ad_skullw_transA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:96
void ad_skullw_transA2 ()
{
	QCPP_ENTERF(17095, 2);
	// void() ad_skullw_transA2 =[ $transA7, ad_skullw_transA3 ] {};
	QCPP_STATE(63.0f, G->ad_skullw_transA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:97
void ad_skullw_transA3 ()
{
	QCPP_ENTERF(17096, 2);
	// void() ad_skullw_transA3 =[ $transA9, ad_skullw_transA4 ] {};
	QCPP_STATE(65.0f, G->ad_skullw_transA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:98
void ad_skullw_transA4 ()
{
	QCPP_ENTERF(17097, 2);
	// void() ad_skullw_transA4 =[ $transA11, ad_skullw_stand1 ] {};
	QCPP_STATE(67.0f, G->ad_skullw_stand1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:101
void ad_skullw_transB1 ()
{
	QCPP_ENTERF(17098, 2);
	// void() ad_skullw_transB1 =[ $transB3, ad_skullw_transB2 ] {};
	QCPP_STATE(101.0f, G->ad_skullw_transB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:102
void ad_skullw_transB2 ()
{
	QCPP_ENTERF(17099, 2);
	// void() ad_skullw_transB2 =[ $transB5, ad_skullw_transB3 ] {};
	QCPP_STATE(103.0f, G->ad_skullw_transB3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:103
void ad_skullw_transB3 ()
{
	QCPP_ENTERF(17100, 2);
	// void() ad_skullw_transB3 =[ $transB7, ad_skullw_walk1 ] {};
	QCPP_STATE(105.0f, G->ad_skullw_walk1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:107
void ad_skullw_stand ()
{
	QCPP_ENTERF(17101, 3);
	// if (self.ad_idlebusy == ad_SKULLW_WALK) ad_skullw_transA1();
	if (E(G->self)->ad_idlebusy == G->VR_ATT_DAGGER_)
	{
		qc::ad_skullw_transA1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_skullw_stand1();
	qc::ad_skullw_stand1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:114
void ad_skullw_walk ()
{
	QCPP_ENTERF(17102, 3);
	// if (self.ad_idlebusy == ad_SKULLW_STAND) ad_skullw_transB1();
	if (E(G->self)->ad_idlebusy == G->TRUE_)
	{
		qc::ad_skullw_transB1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_skullw_walk1();
	qc::ad_skullw_walk1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:120
void ad_skullw_run1 ()
{
	QCPP_ENTERF(17103, 2);
	// void() ad_skullw_run1 =[ $stand1,  ad_skullw_run2 ] {ad_ai_face();
	QCPP_STATE(106.0f, G->ad_skullw_run2);
	QCPP_CALL(582131, 0, qct::ad_ai_face);
	// ad_monster_idle_sound();ad_ai_run(0);};
	QCPP_CALL(582132, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582134, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:122
void ad_skullw_run2 ()
{
	QCPP_ENTERF(17104, 2);
	// void() ad_skullw_run2 =[ $stand18,  ad_skullw_run3 ] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(123.0f, G->ad_skullw_run3);
	QCPP_CALL(582137, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582139, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:123
void ad_skullw_run3 ()
{
	QCPP_ENTERF(17105, 3);
	// void() ad_skullw_run3 =[ $stand16,  ad_skullw_run4 ] {ad_ai_run(0);};
	QCPP_STATE(121.0f, G->ad_skullw_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582143, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:124
void ad_skullw_run4 ()
{
	QCPP_ENTERF(17106, 3);
	// void() ad_skullw_run4 =[ $stand14,  ad_skullw_run5 ] {ad_ai_run(0);};
	QCPP_STATE(119.0f, G->ad_skullw_run5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582147, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:125
void ad_skullw_run5 ()
{
	QCPP_ENTERF(17107, 2);
	// void() ad_skullw_run5 =[ $stand12,  ad_skullw_run6 ] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(117.0f, G->ad_skullw_run6);
	QCPP_CALL(582150, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582152, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:126
void ad_skullw_run6 ()
{
	QCPP_ENTERF(17108, 2);
	// void() ad_skullw_run6 =[ $stand3,  ad_skullw_run7 ] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(108.0f, G->ad_skullw_run7);
	QCPP_CALL(582155, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582157, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:127
void ad_skullw_run7 ()
{
	QCPP_ENTERF(17109, 3);
	// void() ad_skullw_run7 =[ $stand5,  ad_skullw_run8 ] {ad_ai_run(0);};
	QCPP_STATE(110.0f, G->ad_skullw_run8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582161, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:128
void ad_skullw_run8 ()
{
	QCPP_ENTERF(17110, 3);
	// void() ad_skullw_run8 =[ $stand7,  ad_skullw_run9 ] {ad_ai_run(0);};
	QCPP_STATE(112.0f, G->ad_skullw_run9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582165, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:129
void ad_skullw_run9 ()
{
	QCPP_ENTERF(17111, 2);
	// void() ad_skullw_run9 =[ $stand9,  ad_skullw_run10] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(114.0f, G->ad_skullw_run10);
	QCPP_CALL(582168, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582170, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:130
void ad_skullw_run10 ()
{
	QCPP_ENTERF(17112, 2);
	// void() ad_skullw_run10=[ $stand11,  ad_skullw_run11] {ad_ai_face();ad_ai_run(0);};
	QCPP_STATE(116.0f, G->ad_skullw_run11);
	QCPP_CALL(582173, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582175, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:131
void ad_skullw_run11 ()
{
	QCPP_ENTERF(17113, 3);
	// void() ad_skullw_run11=[ $stand13,  ad_skullw_run12] {ad_ai_run(0);};
	QCPP_STATE(118.0f, G->ad_skullw_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582179, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:132
void ad_skullw_run12 ()
{
	QCPP_ENTERF(17114, 3);
	// void() ad_skullw_run12=[ $stand15,  ad_skullw_run13] {ad_ai_run(0);};
	QCPP_STATE(120.0f, G->ad_skullw_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582183, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:133
void ad_skullw_run13 ()
{
	QCPP_ENTERF(17115, 3);
	// void() ad_skullw_run13=[ $stand17,  ad_skullw_run14] {ad_ai_run(0);};
	QCPP_STATE(122.0f, G->ad_skullw_run14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582187, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:134
void ad_skullw_run14 ()
{
	QCPP_ENTERF(17116, 3);
	// void() ad_skullw_run14=[ $stand19,  ad_skullw_run1 ] {ad_ai_run(0);};
	QCPP_STATE(124.0f, G->ad_skullw_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(582191, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:139
void ad_skullw_tfin1 ()
{
	QCPP_ENTERF(17117, 8);
	// void() ad_skullw_tfin1 =[ $tele9, ad_skullw_tfin2 ] {
	QCPP_STATE(157.0f, G->ad_skullw_tfin2);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 582194, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ideal_yaw, 582201, F(OFS_RETURN));
	// self.angles_y = self.ideal_yaw;
	QSETF(G->self, fld::angles_y, 582204, E(G->self)->ideal_yaw);
	// sound (self, ad_CHAN_AUTO, "skullwiz/blinkin.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->cVR_OffHand, QSTR(69485, "skullwiz/blinkin.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:146
void ad_skullw_tfin2 ()
{
	QCPP_ENTERF(17118, 2);
	// void() ad_skullw_tfin2 =[ $tele7, ad_skullw_tfin3 ] {ad_ai_face();};
	QCPP_STATE(155.0f, G->ad_skullw_tfin3);
	QCPP_CALL(582214, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:147
void ad_skullw_tfin3 ()
{
	QCPP_ENTERF(17119, 2);
	// void() ad_skullw_tfin3 =[ $tele5, ad_skullw_tfin4 ] {ad_ai_face();};
	QCPP_STATE(153.0f, G->ad_skullw_tfin4);
	QCPP_CALL(582217, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:148
void ad_skullw_tfin4 ()
{
	QCPP_ENTERF(17120, 2);
	// void() ad_skullw_tfin4 =[ $tele3, ad_skullw_tfin5 ] {ad_ai_face();};
	QCPP_STATE(151.0f, G->ad_skullw_tfin5);
	QCPP_CALL(582220, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:149
void ad_skullw_tfin5 ()
{
	QCPP_ENTERF(17121, 2);
	// void() ad_skullw_tfin5 =[ $tele1, ad_skullw_run1 ] {ad_ai_face();
	QCPP_STATE(149.0f, G->ad_skullw_run1);
	qc::ad_ai_face();
	// self.ad_bodyphased = ad_MONAI_SKULLWSOLID;
	QSETF(G->self, fld::ad_bodyphased, 582224, G->TRUE_);
	// self.takedamage = ad_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 582226, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:157
void ad_skullw_blink ()
{
	QCPP_ENTERF(17122, 16);
	float ad_dist, ad_edist, ad_blinkfinished, ad_blinkcount;
	int t2;
	glm::vec3 ad_org, ad_org_ofs, ad_angle_vec;
	// ad_blinkfinished = ad_TRUE; ad_blinkcount = 0;
	ad_blinkfinished = G->TRUE_;
	ad_blinkcount = 0.0f;
	// ad_org = ad_angle_vec = ad_org_ofs = '0 0 0';
	ad_org_ofs = glm::vec3(0.0f, 0.0f, 0.0f);
	ad_angle_vec = glm::vec3(0.0f, 0.0f, 0.0f);
	ad_org = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_org_ofs_z = self.height;
	ad_org_ofs.z = E(G->self)->height;
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 582236, E(G->self)->origin);
	// traceline(self.origin, self.origin+ad_org_ofs, ad_TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + ad_org_ofs, G->TRUE_, G->self);
	// ad_org_ofs = trace_endpos;
	ad_org_ofs = G->trace_endpos;
	// while(ad_blinkfinished) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_blinkfinished != 0.0f)) break;
		// ad_blinkcount = ad_blinkcount + 1;  // next loop
		ad_blinkcount = ad_blinkcount + 1.0f;
		// ad_angle_vec_y = random() * 360;  // Random direction
		ad_angle_vec.y = qbi::random() * 360.0f;
		// makevectors(ad_angle_vec);    // make vector
		QBUILTIN(qb::makevectors, ad_angle_vec);
		// ad_dist = self.ad_distmin + (random() * self.ad_distmax);
		t2 = QI(E(G->self)->ad_distmin);
		F(OFS_RETURN) = qbi::random();
		ad_dist = QF(t2) + (F(OFS_RETURN) * E(G->self)->ad_distmax);
		// ad_org = ad_org_ofs + (v_forward * ad_dist);
		ad_org = ad_org_ofs + (G->v_forward * ad_dist);
		// traceline(ad_org_ofs, ad_org, ad_TRUE, self);
		QBUILTIN(qb::traceline, ad_org_ofs, ad_org, G->TRUE_, G->self);
		// ad_dist = vlen(trace_endpos - ad_org_ofs) - 32;
		ad_dist = qbi::vlen(G->trace_endpos - ad_org_ofs) - 32.0f;
		// ad_org = ad_org_ofs + (v_forward * ad_dist);
		ad_org = ad_org_ofs + (G->v_forward * ad_dist);
		// ad_edist = vlen(self.enemy.origin - ad_org);
		ad_edist = qbi::vlen(E(E(G->self)->enemy)->origin - ad_org);
		// if (ad_edist > ad_MONAI_MELEESKULLW) {
		if (ad_edist > G->QVR_WPNFLAG_SSG_SPENT_)
		{
			// traceline(ad_org, ad_org - '0 0 512', ad_TRUE, self);
			QBUILTIN(qb::traceline, ad_org, ad_org - glm::vec3(0.0f, 0.0f, 512.0f), G->TRUE_, G->self);
			// ad_org = trace_endpos + self.view_ofs;
			ad_org = G->trace_endpos + E(G->self)->view_ofs;
			// traceline(ad_org, self.origin, ad_TRUE, self);
			QBUILTIN(qb::traceline, ad_org, E(G->self)->origin, G->TRUE_, G->self);
			// if (trace_fraction == 1) ad_blinkfinished = ad_FALSE;
			if (G->trace_fraction == 1.0f)
			{
				ad_blinkfinished = G->cVR_OffHand;
			}
			// if (ad_blinkcount > 10) {
		}
		if (!(ad_blinkcount > 10.0f)) continue;
		// ad_blinkfinished = ad_FALSE;
		ad_blinkfinished = G->cVR_OffHand;
		// ad_org = self.origin;
		ad_org = E(G->self)->origin;
	}
	// }
	// self.solid = ad_SOLID_SLIDEBOX;    // Standard monster movement
	QSETF(G->self, fld::solid, 582298, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// setorigin(self, ad_org);      // move to new location
	QBUILTIN(qb::setorigin, G->self, ad_org);
	// if (!ad_walkmove (0, 0)) {
	t2 = QI(qc::ad_walkmove(0.0f, 0.0f));
	if (!t2)
	{
		// self.solid = ad_SOLID_NOT;     // No world interaction yet
		QSETF(G->self, fld::solid, 582315, 0.0f);
		// setmodel(self,"");      // Turn off model
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// setorigin(self, self.oldorigin);  // restore original location
		QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
		// self.nextthink = time + 1;    // Keep checking
		QSETF(G->self, fld::nextthink, 582324, G->time + 1.0f);
		// self.think = ad_skullw_blink;
		QSETI(G->self, fld::think, 582326, G->ad_skullw_blink);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_skullw_tfin1();
	qc::ad_skullw_tfin1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:237
void ad_skullw_waitforlink ()
{
	QCPP_ENTERF(17123, 2);
	float t0;
	int t1;
	// self.nextthink = time + 0.5 + random();
	t0 = G->time + 0.5f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::nextthink, 582334, t0);
	// self.think = ad_skullw_waitforlink;
	QSETI(G->self, fld::think, 582336, G->ad_skullw_waitforlink);
	// setorigin(self, self.ad_movelast.origin); // move to new location
	QBUILTIN(qb::setorigin, G->self, E(E(G->self)->ad_movelast)->origin);
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
	QSETF(G->self, fld::ad_enemydist, 582345, F(OFS_RETURN));
	// if (self.ad_enemydist > self.ad_movelast.distance || self.enemy.health < 1) {
	t1 = QI(E(E(G->self)->ad_movelast)->distance);
	t0 = E(G->self)->ad_enemydist > QF(t1);
	if (!QI(t0))
	{
		t1 = QI(E(E(G->self)->enemy)->health < 1.0f);
	}
	if (t0 || QF(t1))
	{
		// self.solid = ad_SOLID_SLIDEBOX;    // Standard monster movement
		QSETF(G->self, fld::solid, 582357, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// setmodel(self, self.mdl);     // Setup model
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// if (!ad_walkmove (0, 0)) {
		t0 = qc::ad_walkmove(0.0f, 0.0f);
		if (!QI(t0))
		{
			// self.solid = ad_SOLID_NOT;     // No world interaction yet
			QSETF(G->self, fld::solid, 582371, 0.0f);
			// setmodel(self,"");      // Turn off model
			QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_skullw_tfin1();
		qc::ad_skullw_tfin1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:260
void ad_skullw_checkblinklist ()
{
	QCPP_ENTERF(17124, 4);
	// if (self.ad_movelast.ad_classtype != ad_CT_SKULLTELEPORT) {
	if (E(E(G->self)->ad_movelast)->ad_classtype != G->ad_CT_SKULLTELEPORT)
	{
		// self.ad_movelast = find(world,targetname,self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::ad_movelast, 582387, I(OFS_RETURN));
		// if (self.ad_movelast.ad_classtype == ad_CT_SKULLTELEPORT)
		if (E(E(G->self)->ad_movelast)->ad_classtype == G->ad_CT_SKULLTELEPORT)
		{
			// ad_skullw_waitforlink();
			qc::ad_skullw_waitforlink();
			// else {
			goto s582404;
		}
		// self.ad_target2 = "";
		QSETI(G->self, fld::ad_target2, 582395, QSTR(53425, ""));
		// ad_skullw_blink();
		qc::ad_skullw_blink();
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_movelast = self.ad_movelast.enemy;
	QSETI(G->self, fld::ad_movelast, 582401, E(E(G->self)->ad_movelast)->enemy);
	// ad_skullw_waitforlink();
	qc::ad_skullw_waitforlink();
	// };
s582404:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:283
void ad_skullw_tele1 ()
{
	QCPP_ENTERF(17125, 5);
	float t0;
	// void() ad_skullw_tele1 =[ $spellB3, ad_skullw_tele2    ] {
	QCPP_STATE(86.0f, G->ad_skullw_tele2);
	// self.ad_pain_finished = time + 1;    // no pain during teleportation
	QSETF(G->self, fld::ad_pain_finished, 582407, G->time + 1.0f);
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "skullwiz/blinkspk1.wav", 1, ad_ATTN_NORM);
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69486, "skullwiz/blinkspk1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound (self, ad_CHAN_VOICE, "skullwiz/blinkspk2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69487, "skullwiz/blinkspk2.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:288
void ad_skullw_tele2 ()
{
	QCPP_ENTERF(17126, 2);
	// void() ad_skullw_tele2 =[ $spellB5, ad_skullw_tele3 ] {};
	QCPP_STATE(88.0f, G->ad_skullw_tele3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:289
void ad_skullw_tele3 ()
{
	QCPP_ENTERF(17127, 2);
	// void() ad_skullw_tele3 =[ $spellB7, ad_skullw_tele4 ] {};
	QCPP_STATE(90.0f, G->ad_skullw_tele4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:290
void ad_skullw_tele4 ()
{
	QCPP_ENTERF(17128, 2);
	// void() ad_skullw_tele4 =[ $spellB9, ad_skullw_tele6 ] {};
	QCPP_STATE(92.0f, G->ad_skullw_tele6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:291
void ad_skullw_tele6 ()
{
	QCPP_ENTERF(17129, 2);
	// void() ad_skullw_tele6 =[ $spellB13, ad_skullw_tele8 ] {};
	QCPP_STATE(96.0f, G->ad_skullw_tele8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:292
void ad_skullw_tele8 ()
{
	QCPP_ENTERF(17130, 13);
	// void() ad_skullw_tele8 =[ $tele1,  ad_skullw_tele9 ] {
	QCPP_STATE(149.0f, G->ad_skullw_tele9);
	// self.takedamage = ad_DAMAGE_NO; // No damage or impact, phasing out
	QSETF(G->self, fld::takedamage, 582435, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 582437, 0.0f);
	// self.ad_bodyphased = ad_MONAI_SKULLWINVIS;
	QSETF(G->self, fld::ad_bodyphased, 582439, G->VR_ATT_DAGGER_);
	// ad_particle_explode(self.origin, 100, 1, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(E(G->self)->origin, 100.0f, 1.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// sound (self, ad_CHAN_VOICE, "skullwiz/blinkout.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69488, "skullwiz/blinkout.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:299
void ad_skullw_tele9 ()
{
	QCPP_ENTERF(17131, 2);
	// void() ad_skullw_tele9 =[ $tele3, ad_skullw_tele10 ] {};
	QCPP_STATE(151.0f, G->ad_skullw_tele10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:300
void ad_skullw_tele10 ()
{
	QCPP_ENTERF(17132, 2);
	// void() ad_skullw_tele10=[ $tele5, ad_skullw_tele11 ] {};
	QCPP_STATE(153.0f, G->ad_skullw_tele11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:301
void ad_skullw_tele11 ()
{
	QCPP_ENTERF(17133, 2);
	// void() ad_skullw_tele11=[ $tele7, ad_skullw_tele12 ] {};
	QCPP_STATE(155.0f, G->ad_skullw_tele12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:302
void ad_skullw_tele12 ()
{
	QCPP_ENTERF(17134, 2);
	// void() ad_skullw_tele12=[ $tele9, ad_skullw_tele13 ] {};
	QCPP_STATE(157.0f, G->ad_skullw_tele13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:303
void ad_skullw_tele13 ()
{
	QCPP_ENTERF(17135, 3);
	// setmodel(self,"");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// if (self.ad_target2 != "") ad_skullw_checkblinklist();
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_skullw_checkblinklist();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_skullw_blink();
	qc::ad_skullw_blink();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:314
void ad_skullw_fire (glm::vec3 ad_orgofs)
{
	QCPP_ENTERF(17136, 2);
	int t0;
	glm::vec3 ad_org, ad_dir, v0;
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
	QSETF(G->self, fld::effects, 582481, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// if (random() < 0.5) sound (self, ad_CHAN_WEAPON, "skullwiz/skull1.wav", 1, ad_ATTN_NORM);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self, G->TRUE_, QSTR(69489, "skullwiz/skull1.wav"), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_WEAPON, "skullwiz/skull2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, QSTR(69490, "skullwiz/skull2.wav"), 1.0f, G->TRUE_);
		// ad_ai_face();
	}
	qc::ad_ai_face();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// ad_dir = normalize(self.enemy.origin - ad_org);
	ad_dir = qbi::normalize(E(E(G->self)->enemy)->origin - ad_org);
	// self.ad_attack_speed = ad_SPEED_SWIZMISSILE + (ad_skill * ad_SPEED_SWIZSKILL);
	QSETF(G->self, fld::ad_attack_speed, 582513, G->ad_SPEED_DEFLECTROCKET + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_SKULLW, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_SKULLW, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:334
void ad_skullw_attack1 ()
{
	QCPP_ENTERF(17137, 7);
	// void() ad_skullw_attack1 =[ $spellA3, ad_skullw_attack2    ] {
	QCPP_STATE(71.0f, G->ad_skullw_attack2);
	// sound (self, ad_CHAN_VOICE, "skullwiz/attack.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(69491, "skullwiz/attack.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(582528, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:336
void ad_skullw_attack2 ()
{
	QCPP_ENTERF(17138, 2);
	// void() ad_skullw_attack2 =[ $spellA5, ad_skullw_attack3 ] {ad_ai_face();};
	QCPP_STATE(73.0f, G->ad_skullw_attack3);
	QCPP_CALL(582531, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:337
void ad_skullw_attack3 ()
{
	QCPP_ENTERF(17139, 2);
	// void() ad_skullw_attack3 =[ $spellA7, ad_skullw_attack4 ] {ad_ai_face();};
	QCPP_STATE(75.0f, G->ad_skullw_attack4);
	QCPP_CALL(582534, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:338
void ad_skullw_attack4 ()
{
	QCPP_ENTERF(17140, 2);
	// void() ad_skullw_attack4 =[ $spellA10, ad_skullw_attack5 ] {ad_ai_face();};
	QCPP_STATE(78.0f, G->ad_skullw_attack5);
	QCPP_CALL(582537, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:339
void ad_skullw_attack5 ()
{
	QCPP_ENTERF(17141, 2);
	// void() ad_skullw_attack5 =[ $spellA11, ad_skullw_attack6 ] {ad_ai_face();};
	QCPP_STATE(79.0f, G->ad_skullw_attack6);
	QCPP_CALL(582540, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:340
void ad_skullw_attack6 ()
{
	QCPP_ENTERF(17142, 4);
	bool t0;
	// void() ad_skullw_attack6 =[ $spellA12, ad_skullw_attack7 ] {
	QCPP_STATE(80.0f, G->ad_skullw_attack7);
	// if (VR_AimCone_Wait(ad_skullw_attack6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_skullw_attack6, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_skullw_fire('30 0 16');};
	qc::ad_skullw_fire(glm::vec3(30.0f, 0.0f, 16.0f));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:343
void ad_skullw_attack7 ()
{
	QCPP_ENTERF(17143, 2);
	// void() ad_skullw_attack7 =[ $spellA13, ad_skullw_attack8 ] {};
	QCPP_STATE(81.0f, G->ad_skullw_attack8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:344
void ad_skullw_attack8 ()
{
	QCPP_ENTERF(17144, 2);
	// void() ad_skullw_attack8 =[ $spellA15, ad_skullw_run1  ] {};
	QCPP_STATE(83.0f, G->ad_skullw_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:350
void ad_skullw_poison_touch ()
{
	QCPP_ENTERF(17145, 3);
	// if (other.solid == ad_SOLID_TRIGGER) return;
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_TEMPSTREAM) return;
	if (E(G->other)->ad_classtype == G->ad_CT_TEMPSTREAM)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health > 0) return;
	if (E(G->other)->health > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + 1;
	QSETF(G->self, fld::ad_attack_finished, 582573, G->time + 1.0f);
	// self.modelindex = 0;   // Make sure no model
	QSETF(G->self, fld::modelindex, 582575, 0.0f);
	// self.model = "";
	QSETI(G->self, fld::model, 582577, QSTR(53425, ""));
	// self.think = ad_SUB_Remove;
	QSETI(G->self, fld::think, 582579, G->ad_SUB_Remove);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 582582, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:365
void ad_skullw_poison_think ()
{
	QCPP_ENTERF(17146, 3);
	float t0, t1;
	// self.velocity_z = self.velocity_z + 10 + (random() * 20);
	t0 = E(G->self)->velocity.z + 10.0f;
	t1 = qbi::random() * 20.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::velocity_z, 582590, t0);
	// self.velocity = self.velocity - (self.velocity * 0.125);
	QSETV3(G->self, fld::velocity, 582596, E(G->self)->velocity - (E(G->self)->velocity * 0.125f));
	// self.frame = self.frame + 1;
	QSETF(G->self, fld::frame, 582600, E(G->self)->frame + 1.0f);
	// if (self.frame > self.count) ad_SUB_Remove();
	if (E(G->self)->frame > E(G->self)->count)
	{
		qc::ad_SUB_Remove();
		// };
		QCPP_LEAVE(); return;
	}
	// else self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 582609, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:377
void ad_skullw_guardian ()
{
	QCPP_ENTERF(17147, 2);
	float ad_poison_loop, t2;
	glm::vec3 ad_poison_angles, ad_org, ad_dir;
	// if (!self.ad_poisonous) return;
	if (!QI(E(G->self)->ad_poisonous))
	{
		QCPP_LEAVE(); return;
	}
	// ad_entity_remove(self, 1);
	qc::ad_entity_remove(G->self, 1.0f);
	// sound (self, ad_CHAN_WEAPON, "skullwiz/poison_hit.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(69495, "skullwiz/poison_hit.wav"), 1.0f, G->TRUE_);
	// if (other.takedamage) {
	if (E(G->other)->takedamage != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, ad_DAMAGE_SWIZPOISON, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), G->IID_LAVA_NAILGUN_, G->TRUE_);
		// if (other.flags & ad_FL_CLIENT) ad_PoisonDeBuff(other);
		if ((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			qc::ad_PoisonDeBuff(G->other);
		}
		// ad_poison_loop = 0;
	}
	ad_poison_loop = 0.0f;
	// ad_poison_angles = '0 0 0';
	ad_poison_angles = glm::vec3(0.0f, 0.0f, 0.0f);
	// while (ad_poison_loop < 360) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_poison_loop < 360.0f)) break;
		// ad_newmis = spawn();
		G->ad_newmis = QBUILTINI(qb::spawn);
		// ad_newmis.ad_classtype = ad_CT_TEMPSTREAM;
		QSETF(G->ad_newmis, fld::ad_classtype, 582645, G->ad_CT_TEMPSTREAM);
		// ad_newmis.movetype = ad_MOVETYPE_FLY;  // Fly, no gravity
		QSETF(G->ad_newmis, fld::movetype, 582647, G->AID_LAVA_NAILS_);
		// ad_newmis.solid = ad_SOLID_TRIGGER;
		QSETF(G->ad_newmis, fld::solid, 582649, G->TRUE_);
		// setmodel(ad_newmis, ad_SBURST_POISON);
		QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_SBURST_POISON);
		// ad_org = self.origin;
		ad_org = E(G->self)->origin;
		// ad_org_z = ad_org_z + (ad_crandom() * 24);
		t2 = qc::ad_crandom() * 24.0f;
		ad_org.z = ad_org.z + t2;
		// setorigin(ad_newmis, ad_org);
		QBUILTIN(qb::setorigin, G->ad_newmis, ad_org);
		// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_poison_angles_y = ad_poison_loop;
		ad_poison_angles.y = ad_poison_loop;
		// makevectors(ad_poison_angles);
		QBUILTIN(qb::makevectors, ad_poison_angles);
		// ad_dir = ad_vecrand(0,50,ad_FALSE);
		ad_dir = qc::ad_vecrand(0.0f, 50.0f, G->cVR_OffHand);
		// ad_dir = ad_dir + (v_forward * (400 + random() * 50));
		t2 = qbi::random() * 50.0f;
		ad_dir = ad_dir + (G->v_forward * (400.0f + t2));
		// ad_newmis.velocity = ad_dir;
		QSETV3(G->ad_newmis, fld::velocity, 582678, ad_dir);
		// ad_newmis.count = 6;
		QSETF(G->ad_newmis, fld::count, 582680, 6.0f);
		// ad_newmis.frame = rint(random()*2);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
		QSETF(G->ad_newmis, fld::frame, 582685, F(OFS_RETURN));
		// if (ad_engine == ad_ENG_DPEXT) ad_newmis.effects = ad_newmis.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			QSETF(G->ad_newmis, fld::effects, 582691, E(G->ad_newmis)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// ad_newmis.think = ad_skullw_poison_think;
		QSETI(G->ad_newmis, fld::think, 582693, G->ad_skullw_poison_think);
		// ad_newmis.touch = ad_skullw_poison_touch;
		QSETI(G->ad_newmis, fld::touch, 582695, G->ad_skullw_poison_touch);
		// ad_newmis.nextthink = time + 0.1;
		QSETF(G->ad_newmis, fld::nextthink, 582698, G->time + 0.100000001f);
		// ad_poison_loop = ad_poison_loop + rint(random()*15);
		ad_poison_loop = ad_poison_loop + qbi::rint(qbi::random() * 15.0f);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:433
void ad_skullw_create_attachment ()
{
	QCPP_ENTERF(17148, 2);
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 582709, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 582712, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		QSETF(E(G->self)->ad_attachment, fld::ad_classtype, 582715, G->VR_WZ_REACH_);
		// self.ad_attachment.mdl = ad_MODEL_PROJ_SWBALL;
		QSETI(E(G->self)->ad_attachment, fld::mdl, 582718, G->ad_MODEL_PROJ_SWBALL);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:445
void ad_skullw_finish_attachment ()
{
	QCPP_ENTERF(17149, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QSTR(53425, ""));
		// self.ad_attachment.state = ad_STATE_OFF;
		QSETF(E(G->self)->ad_attachment, fld::state, 582727, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:454
void ad_skullw_remove_attachment ()
{
	QCPP_ENTERF(17150, 2);
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		QSETI(E(G->self)->ad_attachment, fld::think, 582733, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 582737, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:465
void ad_skullw_sumball (glm::vec3 ad_orgofs, float ad_dbframe)
{
	QCPP_ENTERF(17151, 2);
	float t0;
	glm::vec3 ad_org, v0;
	// if (ad_dbframe == 0) {
	if (ad_dbframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		QSETF(E(G->self)->ad_attachment, fld::state, 582743, G->TRUE_);
		// setorigin(self.ad_attachment, self.pos2);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->pos2);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_attachment), QF(E(E(G->self)->ad_attachment)->mdl));
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(G->self)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->ad_attachment, fld::movetype, 582757, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->ad_attachment, fld::solid, 582760, 0.0f);
		// self.ad_attachment.skin = 0;
		QSETF(E(G->self)->ad_attachment, fld::skin, 582763, 0.0f);
		// self.ad_attachment.alpha = 0.85;
		QSETF(E(G->self)->ad_attachment, fld::alpha, 582766, 0.850000024f);
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_orgofs);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_orgofs);
	// setorigin(self.ad_attachment, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), ad_org);
	// self.ad_attachment.angles_y = rint(random()*359);
	t0 = QF(E(G->self)->ad_attachment);
	F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
	QSETF(QI(t0), fld::angles_y, 582781, F(OFS_RETURN));
	// self.ad_attachment.frame = ad_dbframe;
	QSETF(E(G->self)->ad_attachment, fld::frame, 582784, ad_dbframe);
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos2, 3, 1, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);
	if (E(G->self)->aflag == G->TRUE_)
	{
		qc::ad_particle_explode(E(G->self)->pos2, 3.0f, 1.0f, E(G->self)->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:499
void ad_skullw_summon1 ()
{
	QCPP_ENTERF(17152, 2);
	// void() ad_skullw_summon1 =[ $summon1, ad_skullw_summon2 ] {
	QCPP_STATE(15.0f, G->ad_skullw_summon2);
	// ad_ai_face();self.ad_pain_finished = time + 2;};
	qc::ad_ai_face();
	QSETF(G->self, fld::ad_pain_finished, 582799, G->time + 2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:501
void ad_skullw_summon2 ()
{
	QCPP_ENTERF(17153, 2);
	// void() ad_skullw_summon2 =[ $summon3, ad_skullw_summon3 ] {
	QCPP_STATE(17.0f, G->ad_skullw_summon3);
	// ad_ai_face();ad_skullw_sumball('22 -2 6',0);};
	QCPP_CALL(582803, 0, qct::ad_ai_face);
	QSETV(OFS_PARM0, glm::vec3(22.0f, -2.0f, 6.0f));
	F(OFS_PARM1) = 0.0f;
	QCPP_CALL(582806, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:503
void ad_skullw_summon3 ()
{
	QCPP_ENTERF(17154, 2);
	// void() ad_skullw_summon3 =[ $summon5, ad_skullw_summon4 ] {
	QCPP_STATE(19.0f, G->ad_skullw_summon4);
	// ad_ai_face(); ad_skullw_sumball('23 -3 7',1);
	QCPP_CALL(582809, 0, qct::ad_ai_face);
	QSETV(OFS_PARM0, glm::vec3(23.0f, -3.0f, 7.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(582812, 2, qct::ad_skullw_sumball);
	// sound (self, ad_CHAN_BODY, "skullwiz/summon.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69502, "skullwiz/summon.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(582818, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:513
void ad_skullw_summon4 ()
{
	QCPP_ENTERF(17155, 4);
	// void() ad_skullw_summon4 =[ $summon7, ad_skullw_summon5 ] {ad_skullw_sumball('24 -4 9',2);};
	QCPP_STATE(21.0f, G->ad_skullw_summon5);
	QSETV(OFS_PARM0, glm::vec3(24.0f, -4.0f, 9.0f));
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(582823, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:514
void ad_skullw_summon5 ()
{
	QCPP_ENTERF(17156, 4);
	// void() ad_skullw_summon5 =[ $summon9, ad_skullw_summon6 ] {ad_skullw_sumball('26 -4 10',3);};
	QCPP_STATE(23.0f, G->ad_skullw_summon6);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 10.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(582828, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:515
void ad_skullw_summon6 ()
{
	QCPP_ENTERF(17157, 4);
	// void() ad_skullw_summon6 =[ $summon11, ad_skullw_summon7 ] {ad_skullw_sumball('26 -4 12',3);};
	QCPP_STATE(25.0f, G->ad_skullw_summon7);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 12.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(582833, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:516
void ad_skullw_summon7 ()
{
	QCPP_ENTERF(17158, 3);
	glm::vec3 v0;
	// void() ad_skullw_summon7 =[ $summon13, ad_skullw_summon8 ] {
	QCPP_STATE(27.0f, G->ad_skullw_summon8);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = self.origin + self.view_ofs + v_forward*64 + v_up*16;
	v0 = E(G->self)->origin + E(G->self)->view_ofs;
	v0 = v0 + (G->v_forward * 64.0f);
	QSETV3(G->self, fld::pos1, 582845, v0 + (G->v_up * 16.0f));
	// self.aflag = ad_find_minionspace(self.pos1);
	F(OFS_RETURN) = qc::ad_find_minionspace(E(G->self)->pos1);
	QSETF(G->self, fld::aflag, 582849, F(OFS_RETURN));
	// if (self.aflag == ad_TRUE) {
	if (E(G->self)->aflag == G->TRUE_)
	{
		// ad_minion_lostsoul(self.pos1, self.enemy);
		qc::ad_minion_lostsoul(E(G->self)->pos1, QI(QF(E(G->self)->enemy)));
		// self.pos2 = self.pos1 - '0 0 16'; // Where to spawn particles
		QSETV3(G->self, fld::pos2, 582859, E(G->self)->pos1 - glm::vec3(0.0f, 0.0f, 16.0f));
		// ad_skullw_sumball('26 -4 14',4);
		qc::ad_skullw_sumball(glm::vec3(26.0f, -4.0f, 14.0f), 4.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:539
void ad_skullw_summon8 ()
{
	QCPP_ENTERF(17159, 4);
	// void() ad_skullw_summon8 =[ $summon15, ad_skullw_summon9 ] {ad_skullw_sumball('26 -4 16',4);};
	QCPP_STATE(29.0f, G->ad_skullw_summon9);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 16.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(582868, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:540
void ad_skullw_summon9 ()
{
	QCPP_ENTERF(17160, 4);
	// void() ad_skullw_summon9 =[ $summon17, ad_skullw_summon10 ] {ad_skullw_sumball('26 -4 19',4);};
	QCPP_STATE(31.0f, G->ad_skullw_summon10);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -4.0f, 19.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(582873, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:541
void ad_skullw_summon10 ()
{
	QCPP_ENTERF(17161, 4);
	// void() ad_skullw_summon10 =[ $summon19, ad_skullw_summon11 ] {ad_skullw_sumball('26 -5 23',4);};
	QCPP_STATE(33.0f, G->ad_skullw_summon11);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -5.0f, 23.0f));
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(582878, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:542
void ad_skullw_summon11 ()
{
	QCPP_ENTERF(17162, 4);
	// void() ad_skullw_summon11 =[ $summon21, ad_skullw_summon12 ] {ad_skullw_sumball('26 -6 30',3);};
	QCPP_STATE(35.0f, G->ad_skullw_summon12);
	QSETV(OFS_PARM0, glm::vec3(26.0f, -6.0f, 30.0f));
	F(OFS_PARM1) = 3.0f;
	QCPP_CALL(582883, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:543
void ad_skullw_summon12 ()
{
	QCPP_ENTERF(17163, 4);
	// void() ad_skullw_summon12 =[ $summon23, ad_skullw_summon13 ] {ad_skullw_sumball('19 -7 32',1);};
	QCPP_STATE(37.0f, G->ad_skullw_summon13);
	QSETV(OFS_PARM0, glm::vec3(19.0f, -7.0f, 32.0f));
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(582888, 2, qct::ad_skullw_sumball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:544
void ad_skullw_summon13 ()
{
	QCPP_ENTERF(17164, 2);
	// void() ad_skullw_summon13 =[ $summon25, ad_skullw_summon14 ] {ad_skullw_finish_attachment();
	QCPP_STATE(39.0f, G->ad_skullw_summon14);
	qc::ad_skullw_finish_attachment();
	// if (self.aflag == ad_TRUE) ad_particle_explode(self.pos1, 15, 2, self.ad_part_style, ad_PARTICLE_BURST_MINOTAUR);};
	if (E(G->self)->aflag == G->TRUE_)
	{
		qc::ad_particle_explode(E(G->self)->pos1, 15.0f, 2.0f, E(G->self)->ad_part_style, G->FL_FORCEGRABBABLE_);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:546
void ad_skullw_summon14 ()
{
	QCPP_ENTERF(17165, 2);
	// void() ad_skullw_summon14 =[ $summon27, ad_skullw_summon15 ] {ad_ai_face();};
	QCPP_STATE(41.0f, G->ad_skullw_summon15);
	QCPP_CALL(582903, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:547
void ad_skullw_summon15 ()
{
	QCPP_ENTERF(17166, 2);
	float t0;
	// void() ad_skullw_summon15 =[ $summon29, ad_skullw_run1 ] {
	QCPP_STATE(43.0f, G->ad_skullw_run1);
	// ad_ai_face();ad_SUB_AttackFinished (1 + 2*random());};
	qc::ad_ai_face();
	t0 = 2.0f * qbi::random();
	qc::ad_SUB_AttackFinished(1.0f + t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:554
void ad_skullw_magic ()
{
	QCPP_ENTERF(17167, 1);
	float t0, t1;
	int ad_miniondef;
	// ad_skullw_create_attachment();
	qc::ad_skullw_create_attachment();
	// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS && !self.ad_minion_active) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !E(G->self)->ad_minion_active;
	}
	if (t0 && t1)
	{
		// ad_miniondef = find(world,classname,"monster_skullwizminion");
		ad_miniondef = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57128, "monster_skullwizminion"));
		// if (ad_miniondef.ad_classtype == ad_CT_CACHELOSTSOUL) ad_setup_minionsupport();
		if (E(ad_miniondef)->ad_classtype == G->ad_CT_CACHELOSTSOUL)
		{
			qc::ad_setup_minionsupport();
			// else {
			// dprint("\b[SKULLWIZ]\b Cannot find minion template!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(69530, ".......... Cannot find minion template!\n"));
			// self.spawnflags = self.spawnflags - ad_MON_SKULLWIZ_MINIONS;
			QSETF(G->self, fld::spawnflags, 582935, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// if (self.enemy.flags & ad_FL_CLIENT) {
		}
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// if (ad_query_minionactive(self) == ad_TRUE) ad_skullw_summon1();
			F(OFS_RETURN) = qc::ad_query_minionactive(G->self);
			if (F(OFS_RETURN) == G->TRUE_)
			{
				qc::ad_skullw_summon1();
				// else {
				goto s582962;
			}
			// if (self.ad_minion_baseattack > 0 ) ad_skullw_attack1();
			if (E(G->self)->ad_minion_baseattack > 0.0f)
			{
				qc::ad_skullw_attack1();
				// else ad_skullw_run1();
				goto s582962;
			}
			qc::ad_skullw_run1();
			// else ad_skullw_attack1();
			goto s582962;
		}
		qc::ad_skullw_attack1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_skullw_attack1();
	qc::ad_skullw_attack1();
	// };
s582962:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:590
void ad_skullw_phased ()
{
	QCPP_ENTERF(17168, 6);
	float t0;
	// self.nextthink = time + 0.1; // Keep looking for player
	QSETF(G->self, fld::nextthink, 582964, G->time + 0.100000001f);
	// self.think = ad_skullw_phased;  // Keep looping
	QSETI(G->self, fld::think, 582966, G->ad_skullw_phased);
	// if (random() < 0.02)
	t0 = qbi::random() < 0.0199999996f;
	if (QI(t0))
	{
		// ad_particle_explode(self.origin, rint(10+random()*10), 1, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
		t0 = qbi::random() * 10.0f;
		F(OFS_RETURN) = qbi::rint(10.0f + t0);
		qc::ad_particle_explode(E(G->self)->origin, F(OFS_RETURN), 1.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	// ad_monster_idle_sound();    // High chance of idle sound
	qc::ad_monster_idle_sound();
	// ad_ai_stand();      // Keep looking
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:601
void ad_skullw_wakeup ()
{
	QCPP_ENTERF(17169, 19);
	int t0;
	// self.ad_th_stand = ad_skullw_stand;
	QSETI(G->self, fld::ad_th_stand, 582984, G->ad_skullw_stand);
	// self.ad_th_walk = ad_skullw_walk;
	QSETI(G->self, fld::ad_th_walk, 582986, G->ad_skullw_walk);
	// self.ad_th_run = ad_skullw_run1;
	QSETI(G->self, fld::ad_th_run, 582988, G->ad_skullw_run1);
	// self.ad_th_missile = ad_skullw_magic;
	QSETI(G->self, fld::ad_th_missile, 582990, G->ad_skullw_magic);
	// self.ad_th_melee = ad_skullw_tele1;
	QSETI(G->self, fld::ad_th_melee, 582992, G->ad_skullw_tele1);
	// self.ad_th_updmissile = ad_skullw_guardian;
	QSETI(G->self, fld::ad_th_updmissile, 582994, G->ad_skullw_guardian);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 582996, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 582998, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// if (!ad_walkmove (0, 0)) {
	t0 = QI(qc::ad_walkmove(0.0f, 0.0f));
	if (!t0)
	{
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 583012, 0.0f);
		// setmodel(self,"");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 583018, G->time + 0.100000001f);
		// self.think = ad_skullw_blink;
		QSETI(G->self, fld::think, 583020, G->ad_skullw_blink);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_skullw_tfin1();
	qc::ad_skullw_tfin1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:629
void ad_skullw_painA1 ()
{
	QCPP_ENTERF(17170, 2);
	// void() ad_skullw_painA1 =[ $painA2, ad_skullw_painA2 ] {};
	QCPP_STATE(46.0f, G->ad_skullw_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:630
void ad_skullw_painA2 ()
{
	QCPP_ENTERF(17171, 2);
	// void() ad_skullw_painA2 =[ $painA4, ad_skullw_painA3 ] {};
	QCPP_STATE(48.0f, G->ad_skullw_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:631
void ad_skullw_painA3 ()
{
	QCPP_ENTERF(17172, 2);
	// void() ad_skullw_painA3 =[ $painA6, ad_skullw_painA4 ] {};
	QCPP_STATE(50.0f, G->ad_skullw_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:632
void ad_skullw_painA4 ()
{
	QCPP_ENTERF(17173, 2);
	// void() ad_skullw_painA4 =[ $painA8, ad_skullw_painA5 ] {};
	QCPP_STATE(52.0f, G->ad_skullw_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:633
void ad_skullw_painA5 ()
{
	QCPP_ENTERF(17174, 2);
	// void() ad_skullw_painA5 =[ $painA10, ad_skullw_painA6 ] {};
	QCPP_STATE(54.0f, G->ad_skullw_painA6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:634
void ad_skullw_painA6 ()
{
	QCPP_ENTERF(17175, 2);
	// void() ad_skullw_painA6 =[ $painA12, ad_skullw_run1 ]  {};
	QCPP_STATE(56.0f, G->ad_skullw_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:637
void ad_skullw_painB1 ()
{
	QCPP_ENTERF(17176, 2);
	// void() ad_skullw_painB1 =[ $painA2, ad_skullw_painB3 ] {};
	QCPP_STATE(46.0f, G->ad_skullw_painB3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:638
void ad_skullw_painB3 ()
{
	QCPP_ENTERF(17177, 2);
	// void() ad_skullw_painB3 =[ $painA3, ad_skullw_painB4 ] {};
	QCPP_STATE(47.0f, G->ad_skullw_painB4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:639
void ad_skullw_painB4 ()
{
	QCPP_ENTERF(17178, 2);
	// void() ad_skullw_painB4 =[ $painA4, ad_skullw_painB5 ] {};
	QCPP_STATE(48.0f, G->ad_skullw_painB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:640
void ad_skullw_painB5 ()
{
	QCPP_ENTERF(17179, 2);
	// void() ad_skullw_painB5 =[ $painA5, ad_skullw_painB6 ] {};
	QCPP_STATE(49.0f, G->ad_skullw_painB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:641
void ad_skullw_painB6 ()
{
	QCPP_ENTERF(17180, 2);
	// void() ad_skullw_painB6 =[ $painA6, ad_skullw_painB7 ] {};
	QCPP_STATE(50.0f, G->ad_skullw_painB7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:642
void ad_skullw_painB7 ()
{
	QCPP_ENTERF(17181, 2);
	// void() ad_skullw_painB7 =[ $painA7, ad_skullw_painB8 ] {};
	QCPP_STATE(51.0f, G->ad_skullw_painB8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:643
void ad_skullw_painB8 ()
{
	QCPP_ENTERF(17182, 2);
	// void() ad_skullw_painB8 =[ $painA8, ad_skullw_painB9 ] {};
	QCPP_STATE(52.0f, G->ad_skullw_painB9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:644
void ad_skullw_painB9 ()
{
	QCPP_ENTERF(17183, 2);
	// void() ad_skullw_painB9 =[ $painA9, ad_skullw_painB10 ] {};
	QCPP_STATE(53.0f, G->ad_skullw_painB10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:645
void ad_skullw_painB10 ()
{
	QCPP_ENTERF(17184, 2);
	// void() ad_skullw_painB10 =[ $painA10, ad_skullw_painB11 ] {};
	QCPP_STATE(54.0f, G->ad_skullw_painB11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:646
void ad_skullw_painB11 ()
{
	QCPP_ENTERF(17185, 2);
	// void() ad_skullw_painB11 =[ $painA11, ad_skullw_run1 ]  {};
	QCPP_STATE(55.0f, G->ad_skullw_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:650
void ad_skullw_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(17186, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_bodyphased == ad_MONAI_SKULLWINVIS) return;
	if (E(G->self)->ad_bodyphased == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// ad_skullw_finish_attachment();
	qc::ad_skullw_finish_attachment();
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.85) ad_skullw_painA1(); // classic, body recoil
			t0 = qbi::random() < 0.850000024f;
			if (QI(t0))
			{
				qc::ad_skullw_painA1();
				// };
				QCPP_LEAVE(); return;
			}
			// else ad_skullw_painB1();     // Really long version
			qc::ad_skullw_painB1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:671
void ad_skullw_fadeaway ()
{
	QCPP_ENTERF(17187, 6);
	// ad_particle_explode(self.origin, 100, 3, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(E(G->self)->origin, 100.0f, 3.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.think = ad_model_fade;
	QSETI(G->self, fld::think, 583104, G->ad_model_fade);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 583107, G->time + 0.100000001f);
	// self.ltime = self.nextthink;
	QSETF(G->self, fld::ltime, 583110, E(G->self)->nextthink);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:682
void ad_skullw_explode ()
{
	QCPP_ENTERF(17188, 8);
	// self.health = ad_MON_NOGIBVELOCITY; // Low gib directional modifier
	QSETF(G->self, fld::health, 583113, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_particle_explode(self.origin, 100, 3, ad_PARTICLE_BURST_WHITE, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(E(G->self)->origin, 100.0f, 3.0f, G->QVR_VRBITS0_OFFHAND_RELOADING_, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// self.ad_gib2skin = self.ad_exactskin;  // Update book skin
	QSETF(G->self, fld::ad_gib2skin, 583122, E(G->self)->ad_exactskin);
	// ad_ThrowGib(11,1); ad_ThrowGib(12,1);  // Throw head and book
	qc::ad_ThrowGib(11.0f, 1.0f);
	qc::ad_ThrowGib(12.0f, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:690
void ad_skullw_death1 ()
{
	QCPP_ENTERF(17189, 2);
	// void() ad_skullw_death1 =[ $death2, ad_skullw_death2 ] {ad_ai_face();};
	QCPP_STATE(1.0f, G->ad_skullw_death2);
	QCPP_CALL(583132, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:691
void ad_skullw_death2 ()
{
	QCPP_ENTERF(17190, 2);
	// void() ad_skullw_death2 =[ $death3, ad_skullw_death3 ] {ad_ai_face();};
	QCPP_STATE(2.0f, G->ad_skullw_death3);
	QCPP_CALL(583135, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:692
void ad_skullw_death3 ()
{
	QCPP_ENTERF(17191, 2);
	// void() ad_skullw_death3 =[ $death4, ad_skullw_death4 ] {ad_ai_face();self.solid = ad_SOLID_NOT;};
	QCPP_STATE(3.0f, G->ad_skullw_death4);
	qc::ad_ai_face();
	QSETF(G->self, fld::solid, 583139, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:693
void ad_skullw_death4 ()
{
	QCPP_ENTERF(17192, 2);
	// void() ad_skullw_death4 =[ $death5, ad_skullw_death5 ] {ad_ai_face();};
	QCPP_STATE(4.0f, G->ad_skullw_death5);
	QCPP_CALL(583143, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:694
void ad_skullw_death5 ()
{
	QCPP_ENTERF(17193, 2);
	// void() ad_skullw_death5 =[ $death6, ad_skullw_death6 ] {ad_skullw_explode();};
	QCPP_STATE(5.0f, G->ad_skullw_death6);
	QCPP_CALL(583146, 0, qct::ad_skullw_explode);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:695
void ad_skullw_death6 ()
{
	QCPP_ENTERF(17194, 2);
	// void() ad_skullw_death6 =[ $death7, ad_skullw_death7 ] {};
	QCPP_STATE(6.0f, G->ad_skullw_death7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:696
void ad_skullw_death7 ()
{
	QCPP_ENTERF(17195, 2);
	// void() ad_skullw_death7 =[ $death8, ad_skullw_death8 ] {};
	QCPP_STATE(7.0f, G->ad_skullw_death8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:697
void ad_skullw_death8 ()
{
	QCPP_ENTERF(17196, 2);
	// void() ad_skullw_death8 =[ $death9, ad_skullw_death9 ] {};
	QCPP_STATE(8.0f, G->ad_skullw_death9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:698
void ad_skullw_death9 ()
{
	QCPP_ENTERF(17197, 2);
	// void() ad_skullw_death9 =[ $death10, ad_skullw_death10 ] {};
	QCPP_STATE(9.0f, G->ad_skullw_death10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:699
void ad_skullw_death10 ()
{
	QCPP_ENTERF(17198, 2);
	// void() ad_skullw_death10 =[ $death11, ad_skullw_death11 ] {};
	QCPP_STATE(10.0f, G->ad_skullw_death11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:700
void ad_skullw_death11 ()
{
	QCPP_ENTERF(17199, 2);
	// void() ad_skullw_death11 =[ $death12, ad_skullw_death12 ] {};
	QCPP_STATE(11.0f, G->ad_skullw_death12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:701
void ad_skullw_death12 ()
{
	QCPP_ENTERF(17200, 2);
	// void() ad_skullw_death12 =[ $death13, ad_skullw_death13 ] {};
	QCPP_STATE(12.0f, G->ad_skullw_death13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:702
void ad_skullw_death13 ()
{
	QCPP_ENTERF(17201, 2);
	// void() ad_skullw_death13 =[ $death14, ad_skullw_death14  ] {};
	QCPP_STATE(13.0f, G->ad_skullw_death14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:703
void ad_skullw_death14 ()
{
	QCPP_ENTERF(17202, 5);
	float t1;
	int t0;
	// void() ad_skullw_death14 =[ $death15, ad_skullw_death14] {
	QCPP_STATE(14.0f, G->ad_skullw_death14);
	// self.think = ad_skullw_fadeaway;
	QSETI(G->self, fld::think, 583165, G->ad_skullw_fadeaway);
	// self.nextthink = time + 8 + random() * 8;
	t0 = QI(G->time + 8.0f);
	t1 = qbi::random() * 8.0f;
	t0 = QI(QF(t0) + t1);
	QSETF(G->self, fld::nextthink, 583171, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:711
void ad_skullw_die ()
{
	QCPP_ENTERF(17203, 6);
	// sound (self, ad_CHAN_VOICE, "skullwiz/death.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69531, "skullwiz/death.wav"), 1.0f, G->TRUE_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// ad_skullw_remove_attachment();
	qc::ad_skullw_remove_attachment();
	// if (self.health < -40) {
	if (E(G->self)->health < -40.0f)
	{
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
		// ad_SpawnExplosion(ad_EXPLODE_MED, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion(G->VR_ATT_DAGGER_, E(G->self)->origin, G->ad_SOUND_REXP3);
		// self.health = ad_MON_NOGIBVELOCITY; // Low gib directional modifier
		QSETF(G->self, fld::health, 583204, G->MGH_HORDE_SQUAD_CAT_ERROR_);
		// self.ad_gib2skin = self.ad_exactskin;  // Update book skin
		QSETF(G->self, fld::ad_gib2skin, 583207, E(G->self)->ad_exactskin);
		// ad_ThrowGib(11,1); ad_ThrowGib(12,1);  // Throw head and book
		qc::ad_ThrowGib(11.0f, 1.0f);
		qc::ad_ThrowGib(12.0f, 1.0f);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_particle_explode(self.origin, 100, 3, self.ad_part_style, ad_PARTICLE_BURST_SKULLUP);
	qc::ad_particle_explode(E(G->self)->origin, 100.0f, 3.0f, E(G->self)->ad_part_style, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// ad_skullw_death1();
	qc::ad_skullw_death1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:747
void ad_monster_skullwiz ()
{
	QCPP_ENTERF(17204, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_skullwiz.mdl";
	QSETI(G->self, fld::mdl, 583230, QSTR(69532, "progs/mon_skullwiz.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (ad_MODEL_PROJ_SWSKULL);  // explosive flaming skull
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWSKULL);
	// precache_model (ad_MODEL_PROJ_SWSKULLP);  // explosive poison skull
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWSKULLP);
	// precache_model (ad_MODEL_PROJ_SWBALL);   // Purple minion ball
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SWBALL);
	// precache_model (ad_SBURST_POISON);    // Poison explosion
	QBUILTIN(qb::precache_model, G->ad_SBURST_POISON);
	// self.ad_gib1mdl = "progs/h_skullwiz.mdl";  // Skull head
	QSETI(G->self, fld::ad_gib1mdl, 583242, QSTR(69533, "progs/h_skullwiz.mdl"));
	// self.ad_gib2mdl = "progs/w_skullbook.mdl";  // Unique book item
	QSETI(G->self, fld::ad_gib2mdl, 583244, QSTR(69534, "progs/w_skullbook.mdl"));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// self.ad_idle_sound = "skullwiz/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 583250, QSTR(69535, "skullwiz/idle1.wav"));
	// self.ad_idle_sound2 = "skullwiz/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 583252, QSTR(69536, "skullwiz/idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound ("skullwiz/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69531, "skullwiz/death.wav"));
	// self.ad_pain_sound = "skullwiz/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 583260, QSTR(69537, "skullwiz/pain1.wav"));
	// self.ad_pain_sound2 = "skullwiz/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 583262, QSTR(69538, "skullwiz/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound ("skullwiz/attack.wav");  // fire spell
	QBUILTIN(qb::precache_sound, QSTR(69491, "skullwiz/attack.wav"));
	// precache_sound ("skullwiz/skull1.wav");  // Screaming skull attack
	QBUILTIN(qb::precache_sound, QSTR(69489, "skullwiz/skull1.wav"));
	// precache_sound ("skullwiz/skull2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69490, "skullwiz/skull2.wav"));
	// precache_sound ("skullwiz/summon.wav");
	QBUILTIN(qb::precache_sound, QSTR(69502, "skullwiz/summon.wav"));
	// precache_sound ("skullwiz/poison_hit.wav"); // Guardian Explosion
	QBUILTIN(qb::precache_sound, QSTR(69495, "skullwiz/poison_hit.wav"));
	// precache_sound ("skullwiz/blinkspk1.wav"); // Talk casting blink spell
	QBUILTIN(qb::precache_sound, QSTR(69486, "skullwiz/blinkspk1.wav"));
	// precache_sound ("skullwiz/blinkspk2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69487, "skullwiz/blinkspk2.wav"));
	// precache_sound ("skullwiz/blinkout.wav"); // Sound of blink animation
	QBUILTIN(qb::precache_sound, QSTR(69488, "skullwiz/blinkout.wav"));
	// precache_sound ("skullwiz/blinkin.wav");
	QBUILTIN(qb::precache_sound, QSTR(69485, "skullwiz/blinkin.wav"));
	// self.ad_sight_sound = "skullwiz/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 583286, QSTR(69539, "skullwiz/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 583290, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 583292, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 583297, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 120;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 583302, 120.0f);
	}
	// self.ad_gibhealth = ad_MON_NEVERGIB; // Cannot be gibbed by weapons
	QSETF(G->self, fld::ad_gibhealth, 583304, G->ad_MON_NEVERGIB);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 583306, 0.0f);
	// self.ad_pain_flinch = 50;   // Armour strength robes!
	QSETF(G->self, fld::ad_pain_flinch, 583308, 50.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM; // Humanoid footsteps
	QSETF(G->self, fld::ad_steptype, 583310, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;  // No long pain animation
	QSETF(G->self, fld::ad_pain_longanim, 583312, 0.0f);
	// self.ad_poisonous = ad_FALSE;   // Only Guardians can be poisonous
	QSETF(G->self, fld::ad_poisonous, 583314, 0.0f);
	// self.ad_deathstring = " was blown apart by a Skull Wizard\n";
	QSETI(G->self, fld::ad_deathstring, 583316, QSTR(69540, " was blown apart by a Skull Wizard\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 583318, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 583320, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 583322, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 583324, 0.0f);
	// self.ad_idlebusy = ad_SKULLW_STAND;
	QSETF(G->self, fld::ad_idlebusy, 583326, G->TRUE_);
	// if (self.height <= 0) self.height = ad_SKULLW_HEIGHT;
	if (E(G->self)->height <= 0.0f)
	{
		QSETF(G->self, fld::height, 583331, G->HIT_NEAR_);
	}
	// if (self.ad_distmin <= 0) self.ad_distmin = ad_SKULLW_DISTMIN;
	if (E(G->self)->ad_distmin <= 0.0f)
	{
		QSETF(G->self, fld::ad_distmin, 583336, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	// if (self.ad_distmax <= 0) self.ad_distmax = ad_SKULLW_DISTMAX;
	if (E(G->self)->ad_distmax <= 0.0f)
	{
		QSETF(G->self, fld::ad_distmax, 583341, G->FL_ONGROUND_);
	}
	// if (!self.ad_bodyphased) self.ad_bodyphased = ad_MONAI_SKULLWSOLID;
	if (!QI(E(G->self)->ad_bodyphased))
	{
		QSETF(G->self, fld::ad_bodyphased, 583345, G->TRUE_);
		// else self.ad_bodyphased = ad_MONAI_SKULLWINVIS;
	}
	else
	{
		QSETF(G->self, fld::ad_bodyphased, 583348, G->VR_ATT_DAGGER_);
		// self.ad_th_checkattack = ad_SkullWizCheckAttack;
	}
	QSETI(G->self, fld::ad_th_checkattack, 583350, G->ad_SkullWizCheckAttack);
	// self.ad_th_updmissile = ad_skullw_guardian;
	QSETI(G->self, fld::ad_th_updmissile, 583352, G->ad_skullw_guardian);
	// self.ad_th_pain = ad_skullw_pain;
	QSETI(G->self, fld::ad_th_pain, 583354, G->ad_skullw_pain);
	// self.ad_th_die = ad_skullw_die;
	QSETI(G->self, fld::ad_th_die, 583356, G->ad_skullw_die);
	// if (self.ad_bodyphased == ad_MONAI_SKULLWINVIS) {
	if (E(G->self)->ad_bodyphased == G->VR_ATT_DAGGER_)
	{
		// self.ad_th_stand = ad_skullw_phased;
		QSETI(G->self, fld::ad_th_stand, 583361, G->ad_skullw_phased);
		// self.ad_th_walk = ad_skullw_phased;
		QSETI(G->self, fld::ad_th_walk, 583363, G->ad_skullw_phased);
		// self.ad_th_run = ad_skullw_wakeup;
		QSETI(G->self, fld::ad_th_run, 583365, G->ad_skullw_wakeup);
		// self.ad_th_missile = ad_skullw_wakeup;
		QSETI(G->self, fld::ad_th_missile, 583367, G->ad_skullw_wakeup);
		// self.ad_th_melee = ad_skullw_wakeup;
		QSETI(G->self, fld::ad_th_melee, 583369, G->ad_skullw_wakeup);
		// else {
		// self.ad_th_stand = ad_skullw_stand;
	}
	else
	{
		QSETI(G->self, fld::ad_th_stand, 583372, G->ad_skullw_stand);
		// self.ad_th_walk = ad_skullw_walk;
		QSETI(G->self, fld::ad_th_walk, 583374, G->ad_skullw_walk);
		// self.ad_th_run = ad_skullw_run1;
		QSETI(G->self, fld::ad_th_run, 583376, G->ad_skullw_run1);
		// self.ad_th_missile = ad_skullw_magic;
		QSETI(G->self, fld::ad_th_missile, 583378, G->ad_skullw_magic);
		// self.ad_th_melee = ad_skullw_tele1;
		QSETI(G->self, fld::ad_th_melee, 583380, G->ad_skullw_tele1);
		// self.ad_classtype = ad_CT_MONSKULLW;
	}
	QSETF(G->self, fld::ad_classtype, 583382, G->ad_CT_MONSKULLW);
	// self.ad_classgroup = ad_CG_WIZARD;
	QSETF(G->self, fld::ad_classgroup, 583384, G->ad_CG_WIZARD);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 583386, G->TRUE_);
	// if (self.spawnflags & ad_MON_SKULLWIZ_MINIONS) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health * 1.5;   // 150% HP
		QSETF(G->self, fld::health, 583394, E(G->self)->health * 1.5f);
		// if (!self.ad_exactskin) self.ad_exactskin = 2; // Black robes
		if (!QI(E(G->self)->ad_exactskin))
		{
			QSETF(G->self, fld::ad_exactskin, 583398, 2.0f);
		}
		// else if (self.spawnflags & ad_MON_SKULLWIZ_GUARDIAN) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.health = self.health * 2;    // 200% HP
		QSETF(G->self, fld::health, 583407, E(G->self)->health * 2.0f);
		// if (!self.ad_exactskin) self.ad_exactskin = 3; // Green robes
		if (!QI(E(G->self)->ad_exactskin))
		{
			QSETF(G->self, fld::ad_exactskin, 583411, 3.0f);
		}
		// self.ad_poisonous = ad_TRUE;      // Explosive Poison
		QSETF(G->self, fld::ad_poisonous, 583413, G->TRUE_);
	}
	// if (self.ad_exactskin == 1) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
	switch (qcpp_case(E(G->self)->ad_exactskin))
	{
	case 1:
		QSETF(G->self, fld::ad_part_style, 583418, G->VR_ATT_DAGGER_);
		// else if (self.ad_exactskin == 2) self.ad_part_style = ad_PARTICLE_BURST_PURPLE;
		break;
	case 2:
		QSETF(G->self, fld::ad_part_style, 583424, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// else if (self.ad_exactskin == 3) self.ad_part_style = ad_PARTICLE_BURST_GREEN;
		break;
	case 3:
		QSETF(G->self, fld::ad_part_style, 583430, G->VR_ATT_DAGGER_);
		// else if (self.ad_exactskin == 4) self.ad_part_style = ad_PARTICLE_BURST_WHITE;
		break;
	case 4:
		QSETF(G->self, fld::ad_part_style, 583436, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// else self.ad_part_style = ad_PARTICLE_BURST_RED;
		break;
	default:
		QSETF(G->self, fld::ad_part_style, 583439, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_start();
		break;
	}
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:875
void ad_info_skullwiz_link ()
{
	QCPP_ENTERF(17205, 2);
	float ad_loopcondition;
	int ad_currlink, ad_master;
	// if (self.enemy) return;
	if (E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// ad_master = self;
	ad_master = G->self;
	// ad_loopcondition = ad_TRUE;
	ad_loopcondition = G->TRUE_;
	// while (ad_loopcondition)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopcondition != 0.0f)) break;
		// self.enemy = ad_master;
		QSETI(G->self, fld::enemy, 583450, ad_master);
		// ad_currlink = find(world, targetname, self.target);
		ad_currlink = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// if (!ad_currlink || ad_currlink == ad_master)
		if (QCPP_ENOT(ad_currlink) || (ad_currlink == ad_master))
		{
			// ad_loopcondition = ad_FALSE;
			ad_loopcondition = G->cVR_OffHand;
			// else {
			continue;
		}
		// self.enemy = ad_currlink;
		QSETI(G->self, fld::enemy, 583463, ad_currlink);
		// self = ad_currlink;
		G->self = ad_currlink;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_skullwiz.qc:905
void ad_info_skullwiz_destination ()
{
	QCPP_ENTERF(17206, 3);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.targetname == "" || self.target == "") {
	t0 = QI(QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->target, QSTR(53425, "")));
	}
	if (QF(t0) || QF(t1))
	{
		// dprint("\b[SKULLWIZ_DEST]\b missing target or targetname\n");
		QBUILTIN(qb::dprint, QSTR(69541, "............... missing target or targetname\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_SKULLTELEPORT;
	QSETF(G->self, fld::ad_classtype, 583483, G->ad_CT_SKULLTELEPORT);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 583486, E(G->self)->angles);
	// if (self.distance <=0) self.distance = ad_MONAI_MELEESKULLW;
	if (E(G->self)->distance <= 0.0f)
	{
		QSETF(G->self, fld::distance, 583491, G->QVR_WPNFLAG_SSG_SPENT_);
	}
	// self.state = ad_FALSE;
	QSETF(G->self, fld::state, 583493, 0.0f);
	// if (self.targetname == self.target) {
	if (QCPP_SEQ(E(G->self)->targetname, E(G->self)->target))
	{
		// self.enemy = self;
		QSETI(G->self, fld::enemy, 583499, G->self);
		// self.owner = self;
		QSETI(G->self, fld::owner, 583501, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_info_skullwiz_link;
	QSETI(G->self, fld::think, 583504, G->ad_info_skullwiz_link);
	// self.nextthink = time + 0.2 + random();
	t0 = QI(G->time + 0.200000003f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 583509, QF(t0));
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_skullw_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand1 ();
	QCPP_DONEG();
}
void ad_skullw_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand2 ();
	QCPP_DONEG();
}
void ad_skullw_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand3 ();
	QCPP_DONEG();
}
void ad_skullw_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand4 ();
	QCPP_DONEG();
}
void ad_skullw_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand5 ();
	QCPP_DONEG();
}
void ad_skullw_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand6 ();
	QCPP_DONEG();
}
void ad_skullw_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand7 ();
	QCPP_DONEG();
}
void ad_skullw_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand8 ();
	QCPP_DONEG();
}
void ad_skullw_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand9 ();
	QCPP_DONEG();
}
void ad_skullw_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand10 ();
	QCPP_DONEG();
}
void ad_skullw_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand11 ();
	QCPP_DONEG();
}
void ad_skullw_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand12 ();
	QCPP_DONEG();
}
void ad_skullw_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand13 ();
	QCPP_DONEG();
}
void ad_skullw_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand14 ();
	QCPP_DONEG();
}
void ad_skullw_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk1 ();
	QCPP_DONEG();
}
void ad_skullw_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk2 ();
	QCPP_DONEG();
}
void ad_skullw_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk3 ();
	QCPP_DONEG();
}
void ad_skullw_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk4 ();
	QCPP_DONEG();
}
void ad_skullw_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk5 ();
	QCPP_DONEG();
}
void ad_skullw_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk6 ();
	QCPP_DONEG();
}
void ad_skullw_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk7 ();
	QCPP_DONEG();
}
void ad_skullw_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk8 ();
	QCPP_DONEG();
}
void ad_skullw_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk9 ();
	QCPP_DONEG();
}
void ad_skullw_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk10 ();
	QCPP_DONEG();
}
void ad_skullw_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk11 ();
	QCPP_DONEG();
}
void ad_skullw_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk12 ();
	QCPP_DONEG();
}
void ad_skullw_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk13 ();
	QCPP_DONEG();
}
void ad_skullw_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk14 ();
	QCPP_DONEG();
}
void ad_skullw_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk15 ();
	QCPP_DONEG();
}
void ad_skullw_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk16 ();
	QCPP_DONEG();
}
void ad_skullw_transA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA1 ();
	QCPP_DONEG();
}
void ad_skullw_transA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA2 ();
	QCPP_DONEG();
}
void ad_skullw_transA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA3 ();
	QCPP_DONEG();
}
void ad_skullw_transA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transA4 ();
	QCPP_DONEG();
}
void ad_skullw_transB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transB1 ();
	QCPP_DONEG();
}
void ad_skullw_transB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transB2 ();
	QCPP_DONEG();
}
void ad_skullw_transB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_transB3 ();
	QCPP_DONEG();
}
void ad_skullw_stand ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_stand ();
	QCPP_DONEG();
}
void ad_skullw_walk ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_walk ();
	QCPP_DONEG();
}
void ad_skullw_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run1 ();
	QCPP_DONEG();
}
void ad_skullw_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run2 ();
	QCPP_DONEG();
}
void ad_skullw_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run3 ();
	QCPP_DONEG();
}
void ad_skullw_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run4 ();
	QCPP_DONEG();
}
void ad_skullw_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run5 ();
	QCPP_DONEG();
}
void ad_skullw_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run6 ();
	QCPP_DONEG();
}
void ad_skullw_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run7 ();
	QCPP_DONEG();
}
void ad_skullw_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run8 ();
	QCPP_DONEG();
}
void ad_skullw_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run9 ();
	QCPP_DONEG();
}
void ad_skullw_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run10 ();
	QCPP_DONEG();
}
void ad_skullw_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run11 ();
	QCPP_DONEG();
}
void ad_skullw_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run12 ();
	QCPP_DONEG();
}
void ad_skullw_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run13 ();
	QCPP_DONEG();
}
void ad_skullw_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_run14 ();
	QCPP_DONEG();
}
void ad_skullw_tfin1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin1 ();
	QCPP_DONEG();
}
void ad_skullw_tfin2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin2 ();
	QCPP_DONEG();
}
void ad_skullw_tfin3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin3 ();
	QCPP_DONEG();
}
void ad_skullw_tfin4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin4 ();
	QCPP_DONEG();
}
void ad_skullw_tfin5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tfin5 ();
	QCPP_DONEG();
}
void ad_skullw_blink ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_blink ();
	QCPP_DONEG();
}
void ad_skullw_waitforlink ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_waitforlink ();
	QCPP_DONEG();
}
void ad_skullw_checkblinklist ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_checkblinklist ();
	QCPP_DONEG();
}
void ad_skullw_tele1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele1 ();
	QCPP_DONEG();
}
void ad_skullw_tele2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele2 ();
	QCPP_DONEG();
}
void ad_skullw_tele3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele3 ();
	QCPP_DONEG();
}
void ad_skullw_tele4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele4 ();
	QCPP_DONEG();
}
void ad_skullw_tele6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele6 ();
	QCPP_DONEG();
}
void ad_skullw_tele8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele8 ();
	QCPP_DONEG();
}
void ad_skullw_tele9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele9 ();
	QCPP_DONEG();
}
void ad_skullw_tele10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele10 ();
	QCPP_DONEG();
}
void ad_skullw_tele11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele11 ();
	QCPP_DONEG();
}
void ad_skullw_tele12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele12 ();
	QCPP_DONEG();
}
void ad_skullw_tele13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_tele13 ();
	QCPP_DONEG();
}
void ad_skullw_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_fire (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_skullw_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack1 ();
	QCPP_DONEG();
}
void ad_skullw_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack2 ();
	QCPP_DONEG();
}
void ad_skullw_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack3 ();
	QCPP_DONEG();
}
void ad_skullw_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack4 ();
	QCPP_DONEG();
}
void ad_skullw_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack5 ();
	QCPP_DONEG();
}
void ad_skullw_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack6 ();
	QCPP_DONEG();
}
void ad_skullw_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack7 ();
	QCPP_DONEG();
}
void ad_skullw_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_attack8 ();
	QCPP_DONEG();
}
void ad_skullw_poison_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_poison_touch ();
	QCPP_DONEG();
}
void ad_skullw_poison_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_poison_think ();
	QCPP_DONEG();
}
void ad_skullw_guardian ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_guardian ();
	QCPP_DONEG();
}
void ad_skullw_create_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_create_attachment ();
	QCPP_DONEG();
}
void ad_skullw_finish_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_finish_attachment ();
	QCPP_DONEG();
}
void ad_skullw_remove_attachment ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_remove_attachment ();
	QCPP_DONEG();
}
void ad_skullw_sumball ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_sumball (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_skullw_summon1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon1 ();
	QCPP_DONEG();
}
void ad_skullw_summon2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon2 ();
	QCPP_DONEG();
}
void ad_skullw_summon3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon3 ();
	QCPP_DONEG();
}
void ad_skullw_summon4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon4 ();
	QCPP_DONEG();
}
void ad_skullw_summon5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon5 ();
	QCPP_DONEG();
}
void ad_skullw_summon6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon6 ();
	QCPP_DONEG();
}
void ad_skullw_summon7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon7 ();
	QCPP_DONEG();
}
void ad_skullw_summon8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon8 ();
	QCPP_DONEG();
}
void ad_skullw_summon9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon9 ();
	QCPP_DONEG();
}
void ad_skullw_summon10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon10 ();
	QCPP_DONEG();
}
void ad_skullw_summon11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon11 ();
	QCPP_DONEG();
}
void ad_skullw_summon12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon12 ();
	QCPP_DONEG();
}
void ad_skullw_summon13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon13 ();
	QCPP_DONEG();
}
void ad_skullw_summon14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon14 ();
	QCPP_DONEG();
}
void ad_skullw_summon15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_summon15 ();
	QCPP_DONEG();
}
void ad_skullw_magic ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_magic ();
	QCPP_DONEG();
}
void ad_skullw_phased ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_phased ();
	QCPP_DONEG();
}
void ad_skullw_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_wakeup ();
	QCPP_DONEG();
}
void ad_skullw_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA1 ();
	QCPP_DONEG();
}
void ad_skullw_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA2 ();
	QCPP_DONEG();
}
void ad_skullw_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA3 ();
	QCPP_DONEG();
}
void ad_skullw_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA4 ();
	QCPP_DONEG();
}
void ad_skullw_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA5 ();
	QCPP_DONEG();
}
void ad_skullw_painA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painA6 ();
	QCPP_DONEG();
}
void ad_skullw_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB1 ();
	QCPP_DONEG();
}
void ad_skullw_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB3 ();
	QCPP_DONEG();
}
void ad_skullw_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB4 ();
	QCPP_DONEG();
}
void ad_skullw_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB5 ();
	QCPP_DONEG();
}
void ad_skullw_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB6 ();
	QCPP_DONEG();
}
void ad_skullw_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB7 ();
	QCPP_DONEG();
}
void ad_skullw_painB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB8 ();
	QCPP_DONEG();
}
void ad_skullw_painB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB9 ();
	QCPP_DONEG();
}
void ad_skullw_painB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB10 ();
	QCPP_DONEG();
}
void ad_skullw_painB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_painB11 ();
	QCPP_DONEG();
}
void ad_skullw_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_skullw_fadeaway ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_fadeaway ();
	QCPP_DONEG();
}
void ad_skullw_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_explode ();
	QCPP_DONEG();
}
void ad_skullw_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death1 ();
	QCPP_DONEG();
}
void ad_skullw_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death2 ();
	QCPP_DONEG();
}
void ad_skullw_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death3 ();
	QCPP_DONEG();
}
void ad_skullw_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death4 ();
	QCPP_DONEG();
}
void ad_skullw_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death5 ();
	QCPP_DONEG();
}
void ad_skullw_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death6 ();
	QCPP_DONEG();
}
void ad_skullw_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death7 ();
	QCPP_DONEG();
}
void ad_skullw_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death8 ();
	QCPP_DONEG();
}
void ad_skullw_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death9 ();
	QCPP_DONEG();
}
void ad_skullw_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death10 ();
	QCPP_DONEG();
}
void ad_skullw_death11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death11 ();
	QCPP_DONEG();
}
void ad_skullw_death12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death12 ();
	QCPP_DONEG();
}
void ad_skullw_death13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death13 ();
	QCPP_DONEG();
}
void ad_skullw_death14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_death14 ();
	QCPP_DONEG();
}
void ad_skullw_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_skullw_die ();
	QCPP_DONEG();
}
void ad_monster_skullwiz ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_skullwiz ();
	QCPP_DONEG();
}
void ad_info_skullwiz_link ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_skullwiz_link ();
	QCPP_DONEG();
}
void ad_info_skullwiz_destination ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_skullwiz_destination ();
	QCPP_DONEG();
}
} // namespace qct
