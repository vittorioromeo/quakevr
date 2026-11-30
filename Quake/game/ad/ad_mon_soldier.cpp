// ad_mon_soldier.cpp -- the game code of QuakeC's ad/ad_mon_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_soldier.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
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
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_pain_finished = 3035;
constexpr int ad_attack_track = 3412;
constexpr int ad_attack_elev = 3400;
constexpr int pos1 = 530;
constexpr int lip = 528;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_gib1skin = 3786;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ammo_shells = 54;
constexpr int ad_randomskin = 3382;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_exactskin = 3383;
constexpr int ammo_rockets = 56;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_th_melee = 3027;
constexpr int ad_bouncegrenade = 3406;
constexpr int ammo_cells = 57;
} // namespace fld
namespace qb
{
constexpr int weaponfired = 76;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_soldier.qc:42
void ad_army_stand1 ()
{
	QCPP_ENTERF(12562, 2);
	// void() ad_army_stand1 =[ $stand1, ad_army_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_army_stand2);
	QCPP_CALL(546423, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(546424, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:43
void ad_army_stand2 ()
{
	QCPP_ENTERF(12563, 2);
	// void() ad_army_stand2 =[ $stand2, ad_army_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_army_stand3);
	QCPP_CALL(546427, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:44
void ad_army_stand3 ()
{
	QCPP_ENTERF(12564, 2);
	// void() ad_army_stand3 =[ $stand3, ad_army_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_army_stand4);
	QCPP_CALL(546430, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:45
void ad_army_stand4 ()
{
	QCPP_ENTERF(12565, 2);
	// void() ad_army_stand4 =[ $stand4, ad_army_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_army_stand5);
	QCPP_CALL(546433, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:46
void ad_army_stand5 ()
{
	QCPP_ENTERF(12566, 2);
	// void() ad_army_stand5 =[ $stand5, ad_army_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_army_stand6);
	QCPP_CALL(546436, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:47
void ad_army_stand6 ()
{
	QCPP_ENTERF(12567, 2);
	// void() ad_army_stand6 =[ $stand6, ad_army_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_army_stand7);
	QCPP_CALL(546439, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:48
void ad_army_stand7 ()
{
	QCPP_ENTERF(12568, 2);
	// void() ad_army_stand7 =[ $stand7, ad_army_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_army_stand8);
	QCPP_CALL(546442, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:49
void ad_army_stand8 ()
{
	QCPP_ENTERF(12569, 2);
	// void() ad_army_stand8 =[ $stand8, ad_army_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_army_stand1);
	QCPP_CALL(546445, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:52
void ad_army_walk1 ()
{
	QCPP_ENTERF(12570, 3);
	// void() ad_army_walk1 =[ $walk_1, ad_army_walk2 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(1);};
	QCPP_STATE(90.0f, G->ad_army_walk2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546449, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546451, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:53
void ad_army_walk2 ()
{
	QCPP_ENTERF(12571, 2);
	// void() ad_army_walk2 =[ $walk_2, ad_army_walk3 ] {ad_monster_idle_sound();ad_ai_walk(1);};
	QCPP_STATE(91.0f, G->ad_army_walk3);
	QCPP_CALL(546454, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546456, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:54
void ad_army_walk3 ()
{
	QCPP_ENTERF(12572, 3);
	// void() ad_army_walk3 =[ $walk_3, ad_army_walk4 ] {ad_ai_walk(1);};
	QCPP_STATE(92.0f, G->ad_army_walk4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546460, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:55
void ad_army_walk4 ()
{
	QCPP_ENTERF(12573, 3);
	// void() ad_army_walk4 =[ $walk_4, ad_army_walk5 ] {ad_ai_walk(1);};
	QCPP_STATE(93.0f, G->ad_army_walk5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546464, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:56
void ad_army_walk5 ()
{
	QCPP_ENTERF(12574, 3);
	// void() ad_army_walk5 =[ $walk_5, ad_army_walk6 ] {ad_ai_walk(2);};
	QCPP_STATE(94.0f, G->ad_army_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546468, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:57
void ad_army_walk6 ()
{
	QCPP_ENTERF(12575, 3);
	// void() ad_army_walk6 =[ $walk_6, ad_army_walk7 ] {ad_ai_walk(3);};
	QCPP_STATE(95.0f, G->ad_army_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546472, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:58
void ad_army_walk7 ()
{
	QCPP_ENTERF(12576, 3);
	// void() ad_army_walk7 =[ $walk_7, ad_army_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(96.0f, G->ad_army_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(546476, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:59
void ad_army_walk8 ()
{
	QCPP_ENTERF(12577, 3);
	// void() ad_army_walk8 =[ $walk_8, ad_army_walk9 ] {ad_ai_walk(4);};
	QCPP_STATE(97.0f, G->ad_army_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(546480, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:60
void ad_army_walk9 ()
{
	QCPP_ENTERF(12578, 3);
	// void() ad_army_walk9 =[ $walk_9, ad_army_walk10 ] {ad_ai_walk(2);};
	QCPP_STATE(98.0f, G->ad_army_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546484, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:61
void ad_army_walk10 ()
{
	QCPP_ENTERF(12579, 3);
	// void() ad_army_walk10 =[ $walk_10, ad_army_walk11 ] {ad_ai_walk(2);};
	QCPP_STATE(99.0f, G->ad_army_walk11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546488, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:62
void ad_army_walk11 ()
{
	QCPP_ENTERF(12580, 3);
	// void() ad_army_walk11 =[ $walk_11, ad_army_walk12 ] {ad_ai_walk(2);};
	QCPP_STATE(100.0f, G->ad_army_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546492, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:63
void ad_army_walk12 ()
{
	QCPP_ENTERF(12581, 3);
	// void() ad_army_walk12 =[ $walk_12, ad_army_walk13 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(1);};
	QCPP_STATE(101.0f, G->ad_army_walk13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546496, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546498, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:64
void ad_army_walk13 ()
{
	QCPP_ENTERF(12582, 3);
	// void() ad_army_walk13 =[ $walk_13, ad_army_walk14 ] {ad_ai_walk(0);};
	QCPP_STATE(102.0f, G->ad_army_walk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(546502, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:65
void ad_army_walk14 ()
{
	QCPP_ENTERF(12583, 3);
	// void() ad_army_walk14 =[ $walk_14, ad_army_walk15 ] {ad_ai_walk(1);};
	QCPP_STATE(103.0f, G->ad_army_walk15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546506, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:66
void ad_army_walk15 ()
{
	QCPP_ENTERF(12584, 3);
	// void() ad_army_walk15 =[ $walk_15, ad_army_walk16 ] {ad_ai_walk(1);};
	QCPP_STATE(104.0f, G->ad_army_walk16);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546510, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:67
void ad_army_walk16 ()
{
	QCPP_ENTERF(12585, 3);
	// void() ad_army_walk16 =[ $walk_16, ad_army_walk17 ] {ad_ai_walk(1);};
	QCPP_STATE(105.0f, G->ad_army_walk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546514, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:68
void ad_army_walk17 ()
{
	QCPP_ENTERF(12586, 3);
	// void() ad_army_walk17 =[ $walk_17, ad_army_walk18 ] {ad_ai_walk(3);};
	QCPP_STATE(106.0f, G->ad_army_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546518, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:69
void ad_army_walk18 ()
{
	QCPP_ENTERF(12587, 3);
	// void() ad_army_walk18 =[ $walk_18, ad_army_walk19 ] {ad_ai_walk(3);};
	QCPP_STATE(107.0f, G->ad_army_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546522, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:70
void ad_army_walk19 ()
{
	QCPP_ENTERF(12588, 3);
	// void() ad_army_walk19 =[ $walk_19, ad_army_walk20 ] {ad_ai_walk(3);};
	QCPP_STATE(108.0f, G->ad_army_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546526, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:71
void ad_army_walk20 ()
{
	QCPP_ENTERF(12589, 3);
	// void() ad_army_walk20 =[ $walk_20, ad_army_walk21 ] {ad_ai_walk(3);};
	QCPP_STATE(109.0f, G->ad_army_walk21);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546530, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:72
void ad_army_walk21 ()
{
	QCPP_ENTERF(12590, 3);
	// void() ad_army_walk21 =[ $walk_21, ad_army_walk22 ] {ad_ai_walk(2);};
	QCPP_STATE(110.0f, G->ad_army_walk22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546534, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:73
void ad_army_walk22 ()
{
	QCPP_ENTERF(12591, 3);
	// void() ad_army_walk22 =[ $walk_22, ad_army_walk23 ] {ad_ai_walk(1);};
	QCPP_STATE(111.0f, G->ad_army_walk23);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546538, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:74
void ad_army_walk23 ()
{
	QCPP_ENTERF(12592, 3);
	// void() ad_army_walk23 =[ $walk_23, ad_army_walk24 ] {ad_ai_walk(1);};
	QCPP_STATE(112.0f, G->ad_army_walk24);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546542, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:75
void ad_army_walk24 ()
{
	QCPP_ENTERF(12593, 3);
	// void() ad_army_walk24 =[ $walk_24, ad_army_walk1 ] {ad_ai_walk(1);};
	QCPP_STATE(113.0f, G->ad_army_walk1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546546, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:78
void ad_army_run1 ()
{
	QCPP_ENTERF(12594, 2);
	// void() ad_army_run1 =[ $run1,  ad_army_run2 ] {ad_monster_idle_sound();ad_ai_run(11);};
	QCPP_STATE(73.0f, G->ad_army_run2);
	QCPP_CALL(546549, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(546551, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:79
void ad_army_run2 ()
{
	QCPP_ENTERF(12595, 3);
	// void() ad_army_run2 =[ $run2,  ad_army_run3 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	QCPP_STATE(74.0f, G->ad_army_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546555, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546557, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:80
void ad_army_run3 ()
{
	QCPP_ENTERF(12596, 3);
	// void() ad_army_run3 =[ $run3,  ad_army_run4 ] {ad_ai_run(10);};
	QCPP_STATE(75.0f, G->ad_army_run4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546561, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:81
void ad_army_run4 ()
{
	QCPP_ENTERF(12597, 3);
	// void() ad_army_run4 =[ $run4,  ad_army_run5 ] {ad_ai_run(10);};
	QCPP_STATE(76.0f, G->ad_army_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546565, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:82
void ad_army_run5 ()
{
	QCPP_ENTERF(12598, 3);
	// void() ad_army_run5 =[ $run5,  ad_army_run6 ] {ad_ai_run(8);};
	QCPP_STATE(77.0f, G->ad_army_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546569, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:83
void ad_army_run6 ()
{
	QCPP_ENTERF(12599, 3);
	// void() ad_army_run6 =[ $run6,  ad_army_run7 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	QCPP_STATE(78.0f, G->ad_army_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546573, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546575, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:84
void ad_army_run7 ()
{
	QCPP_ENTERF(12600, 3);
	// void() ad_army_run7 =[ $run7,  ad_army_run8 ] {ad_ai_run(10);};
	QCPP_STATE(79.0f, G->ad_army_run8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546579, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:85
void ad_army_run8 ()
{
	QCPP_ENTERF(12601, 3);
	// void() ad_army_run8 =[ $run8,  ad_army_run1 ] {ad_ai_run(8);};
	QCPP_STATE(80.0f, G->ad_army_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546583, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:88
void ad_army_runback1 ()
{
	QCPP_ENTERF(12602, 3);
	// void() ad_army_runback1 =[ $run8, ad_army_runback2 ] {ad_ai_backface(8);};
	QCPP_STATE(80.0f, G->ad_army_runback2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546587, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:89
void ad_army_runback2 ()
{
	QCPP_ENTERF(12603, 3);
	// void() ad_army_runback2 =[ $run7, ad_army_runback3 ] {ad_ai_backface(10);};
	QCPP_STATE(79.0f, G->ad_army_runback3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546591, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:90
void ad_army_runback3 ()
{
	QCPP_ENTERF(12604, 3);
	// void() ad_army_runback3 =[ $run6, ad_army_runback4 ] {ad_monster_footstep(ad_FALSE);ad_ai_backface(15);};
	QCPP_STATE(78.0f, G->ad_army_runback4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546595, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546597, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:91
void ad_army_runback4 ()
{
	QCPP_ENTERF(12605, 3);
	// void() ad_army_runback4 =[ $run5, ad_army_runback5 ] {ad_ai_backface(8);};
	QCPP_STATE(77.0f, G->ad_army_runback5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546601, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:92
void ad_army_runback5 ()
{
	QCPP_ENTERF(12606, 3);
	// void() ad_army_runback5 =[ $run4, ad_army_runback6 ] {ad_ai_backface(10);};
	QCPP_STATE(76.0f, G->ad_army_runback6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546605, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:93
void ad_army_runback6 ()
{
	QCPP_ENTERF(12607, 3);
	// void() ad_army_runback6 =[ $run3, ad_army_runback7 ] {ad_ai_backface(10);};
	QCPP_STATE(75.0f, G->ad_army_runback7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546609, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:94
void ad_army_runback7 ()
{
	QCPP_ENTERF(12608, 3);
	// void() ad_army_runback7 =[ $run2, ad_army_runback8 ] {ad_monster_footstep(ad_FALSE);ad_ai_backface(15);};
	QCPP_STATE(74.0f, G->ad_army_runback8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546613, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546615, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:95
void ad_army_runback8 ()
{
	QCPP_ENTERF(12609, 3);
	// void() ad_army_runback8 =[ $run1, ad_army_run1 ] {ad_ai_backface(11);};
	QCPP_STATE(73.0f, G->ad_army_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(546619, 1, qct::ad_ai_backface);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:99
void ad_army_fire ()
{
	QCPP_ENTERF(12610, 3);
	float t0;
	// if (VR_AimCone_Wait(ad_army_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_fire, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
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
	// ad_ai_face();
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 546637, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "soldier/sattck1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55586, "soldier/sattck1.wav"), 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI(t0))
	{
		// ad_FireBullets (ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT);
		qc::ad_FireBullets(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_Launch_Shells(ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(1);
	qc::ad_Launch_ShellCasing(1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:119
void ad_army_atk1 ()
{
	QCPP_ENTERF(12611, 2);
	// void() ad_army_atk1 =[ $shoot1, ad_army_atk2 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_army_atk2);
	QCPP_CALL(546661, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:120
void ad_army_atk2 ()
{
	QCPP_ENTERF(12612, 2);
	// void() ad_army_atk2 =[ $shoot2, ad_army_atk3 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_army_atk3);
	QCPP_CALL(546664, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:121
void ad_army_atk3 ()
{
	QCPP_ENTERF(12613, 2);
	// void() ad_army_atk3 =[ $shoot3, ad_army_atk4 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_army_atk4);
	QCPP_CALL(546667, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:122
void ad_army_atk4 ()
{
	QCPP_ENTERF(12614, 2);
	// void() ad_army_atk4 =[ $shoot4, ad_army_atk5 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_army_atk5);
	QCPP_CALL(546670, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:123
void ad_army_atk5 ()
{
	QCPP_ENTERF(12615, 2);
	// void() ad_army_atk5 =[ $shoot5, ad_army_atk6 ] {ad_ai_face();ad_army_fire();};
	QCPP_STATE(85.0f, G->ad_army_atk6);
	QCPP_CALL(546673, 0, qct::ad_ai_face);
	QCPP_CALL(546674, 0, qct::ad_army_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:124
void ad_army_atk6 ()
{
	QCPP_ENTERF(12616, 2);
	// void() ad_army_atk6 =[ $shoot6, ad_army_atk7 ] {};
	QCPP_STATE(86.0f, G->ad_army_atk7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:125
void ad_army_atk7 ()
{
	QCPP_ENTERF(12617, 2);
	// void() ad_army_atk7 =[ $shoot7, ad_army_atk8 ] {ad_ai_face();ad_SUB_CheckRefire (ad_army_atk1);};
	QCPP_STATE(87.0f, G->ad_army_atk8);
	QCPP_CALL(546679, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_army_atk1;
	QCPP_CALL(546681, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:126
void ad_army_atk8 ()
{
	QCPP_ENTERF(12618, 2);
	// void() ad_army_atk8 =[ $shoot8, ad_army_atk9 ] {};
	QCPP_STATE(88.0f, G->ad_army_atk9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:127
void ad_army_atk9 ()
{
	QCPP_ENTERF(12619, 2);
	// void() ad_army_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546686, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:131
void ad_army_fire_rocket ()
{
	QCPP_ENTERF(12620, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_army_fire_rocket, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_fire_rocket, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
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
	QSETF(G->self, fld::effects, 546703, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "soldier/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68842, "soldier/rocket_fire.wav"), 1.0f, G->TRUE_);
	// weaponfired(self, QVR_FIRED_ROCKET); // AD support: its tube's flash, smoke and backblast (vr_weaponfx.cpp, vr_gunfx.cpp)
	QBUILTIN(qb::weaponfired, G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_speed = ad_SPEED_ARMYROCKPROJ + (ad_skill * ad_SPEED_ARMYROCKPROJSKILL);
	QSETF(G->self, fld::ad_attack_speed, 546716, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = normalize(self.ad_attack_track - ad_org);
	ad_dir = qbi::normalize(E(G->self)->ad_attack_track - ad_org);
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_ARMY, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ARMY, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:158
void ad_army_rocket_atk1 ()
{
	QCPP_ENTERF(12621, 2);
	glm::vec3 v0;
	// void() ad_army_rocket_atk1 =[ $load2, ad_army_rocket_atk2 ] {ad_ai_face();
	QCPP_STATE(30.0f, G->ad_army_rocket_atk2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 546739, G->time + 1.0f);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_attack_track, 546743, v0);
	// sound (self, ad_CHAN_WEAPON, "soldier/rocket_load.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68843, "soldier/rocket_load.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:163
void ad_army_rocket_atk2 ()
{
	QCPP_ENTERF(12622, 2);
	// void() ad_army_rocket_atk2 =[ $load3, ad_army_rocket_atk3 ] {ad_ai_trackenemy();};
	QCPP_STATE(31.0f, G->ad_army_rocket_atk3);
	QCPP_CALL(546753, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:164
void ad_army_rocket_atk3 ()
{
	QCPP_ENTERF(12623, 2);
	// void() ad_army_rocket_atk3 =[ $load4, ad_army_rocket_atk4 ] {ad_ai_trackenemy();};
	QCPP_STATE(32.0f, G->ad_army_rocket_atk4);
	QCPP_CALL(546756, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:165
void ad_army_rocket_atk4 ()
{
	QCPP_ENTERF(12624, 2);
	// void() ad_army_rocket_atk4 =[ $load5, ad_army_rocket_atk5 ] {ad_ai_trackenemy();};
	QCPP_STATE(33.0f, G->ad_army_rocket_atk5);
	QCPP_CALL(546759, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:166
void ad_army_rocket_atk5 ()
{
	QCPP_ENTERF(12625, 2);
	// void() ad_army_rocket_atk5 =[ $load6, ad_army_rocket_atk6 ] {ad_ai_trackenemy();};
	QCPP_STATE(34.0f, G->ad_army_rocket_atk6);
	QCPP_CALL(546762, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:167
void ad_army_rocket_atk6 ()
{
	QCPP_ENTERF(12626, 2);
	// void() ad_army_rocket_atk6 =[ $load7, ad_army_rocket_atk7 ] {ad_ai_trackenemy();};
	QCPP_STATE(35.0f, G->ad_army_rocket_atk7);
	QCPP_CALL(546765, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:168
void ad_army_rocket_atk7 ()
{
	QCPP_ENTERF(12627, 2);
	// void() ad_army_rocket_atk7 =[ $load8, ad_army_rocket_atk8 ] {ad_ai_trackenemy();};
	QCPP_STATE(36.0f, G->ad_army_rocket_atk8);
	QCPP_CALL(546768, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:169
void ad_army_rocket_atk8 ()
{
	QCPP_ENTERF(12628, 2);
	// void() ad_army_rocket_atk8 =[ $load9, ad_army_rocket_atk9 ] {ad_ai_trackenemy();};
	QCPP_STATE(37.0f, G->ad_army_rocket_atk9);
	QCPP_CALL(546771, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:170
void ad_army_rocket_atk9 ()
{
	QCPP_ENTERF(12629, 2);
	// void() ad_army_rocket_atk9 =[ $shoot6, ad_army_rocket_atk10 ] {ad_army_fire_rocket();};
	QCPP_STATE(86.0f, G->ad_army_rocket_atk10);
	QCPP_CALL(546774, 0, qct::ad_army_fire_rocket);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:171
void ad_army_rocket_atk10 ()
{
	QCPP_ENTERF(12630, 2);
	// void() ad_army_rocket_atk10 =[ $shoot7, ad_army_rocket_atk11 ] {};
	QCPP_STATE(87.0f, G->ad_army_rocket_atk11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:172
void ad_army_rocket_atk11 ()
{
	QCPP_ENTERF(12631, 3);
	// void() ad_army_rocket_atk11 =[ $shoot8, ad_army_rocket_atk12 ] {ad_SUB_CheckRefire (ad_army_rocket_atk1);};
	QCPP_STATE(88.0f, G->ad_army_rocket_atk12);
	I(OFS_PARM0) = G->ad_army_rocket_atk1;
	QCPP_CALL(546780, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:173
void ad_army_rocket_atk12 ()
{
	QCPP_ENTERF(12632, 2);
	// void() ad_army_rocket_atk12 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546783, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:176
void ad_army_grenade_atk1 ()
{
	QCPP_ENTERF(12633, 2);
	// void() ad_army_grenade_atk1 =[ $shoot1, ad_army_grenade_atk2 ] {ad_ai_face();
	QCPP_STATE(81.0f, G->ad_army_grenade_atk2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 546788, G->time + 1.0f);
	// if (self.enemy.ad_bouncegrenade) ad_army_atk1();
	if (E(E(G->self)->enemy)->ad_bouncegrenade != 0.0f)
	{
		qc::ad_army_atk1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:181
void ad_army_grenade_atk2 ()
{
	QCPP_ENTERF(12634, 2);
	// void() ad_army_grenade_atk2 =[ $shoot2, ad_army_grenade_atk3 ] {ad_ai_face();
	QCPP_STATE(82.0f, G->ad_army_grenade_atk3);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	QSETF(G->self, fld::ad_attack_speed, 546800, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed);};
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 546808, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:184
void ad_army_grenade_atk3 ()
{
	QCPP_ENTERF(12635, 2);
	// void() ad_army_grenade_atk3 =[ $shoot3, ad_army_grenade_atk4 ] {ad_ai_face();
	QCPP_STATE(83.0f, G->ad_army_grenade_atk4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 546819, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:186
void ad_army_grenade_atk4 ()
{
	QCPP_ENTERF(12636, 2);
	// void() ad_army_grenade_atk4 =[ $shoot4, ad_army_grenade_atk5 ] {ad_ai_face();
	QCPP_STATE(84.0f, G->ad_army_grenade_atk5);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 546830, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:188
void ad_army_grenade_atk5 ()
{
	QCPP_ENTERF(12637, 4);
	float t0;
	glm::vec3 v0;
	// void() ad_army_grenade_atk5 =[ $shoot5, ad_army_grenade_atk6 ] {
	QCPP_STATE(85.0f, G->ad_army_grenade_atk6);
	// if (VR_AimCone_Wait(ad_army_grenade_atk5, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_grenade_atk5, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.pos1 = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	v0 = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	QSETV3(G->self, fld::pos1, 546847, v0);
	// ad_MonsterFireGrenade(self.pos1, self.enemy.origin);
	qc::ad_MonsterFireGrenade(E(G->self)->pos1, E(E(G->self)->enemy)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:195
void ad_army_grenade_atk6 ()
{
	QCPP_ENTERF(12638, 2);
	// void() ad_army_grenade_atk6 =[ $shoot6, ad_army_grenade_atk7 ] {};
	QCPP_STATE(86.0f, G->ad_army_grenade_atk7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:196
void ad_army_grenade_atk7 ()
{
	QCPP_ENTERF(12639, 2);
	// void() ad_army_grenade_atk7 =[ $shoot7, ad_army_grenade_atk8 ] {ad_ai_face();};
	QCPP_STATE(87.0f, G->ad_army_grenade_atk8);
	QCPP_CALL(546857, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:197
void ad_army_grenade_atk8 ()
{
	QCPP_ENTERF(12640, 3);
	// void() ad_army_grenade_atk8 =[ $shoot8, ad_army_grenade_atk9 ] {ad_SUB_CheckRefire (ad_army_grenade_atk1);};
	QCPP_STATE(88.0f, G->ad_army_grenade_atk9);
	I(OFS_PARM0) = G->ad_army_grenade_atk1;
	QCPP_CALL(546861, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:198
void ad_army_grenade_atk9 ()
{
	QCPP_ENTERF(12641, 2);
	// void() ad_army_grenade_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546864, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:202
void ad_army_plasma_fire ()
{
	QCPP_ENTERF(12642, 3);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_army_plasma_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_plasma_fire, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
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
	QSETF(G->self, fld::effects, 546881, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/plasma_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(66913, "weapons/plasma_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONARMYPLASMA, ad_SPEED_PLASMA);
	qc::ad_launch_plasma(ad_org, ad_vec, G->ad_CT_MONARMYPLASMA, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:221
void ad_army_plasma_atk1 ()
{
	QCPP_ENTERF(12643, 2);
	// void() ad_army_plasma_atk1 =[ $shoot1, ad_army_plasma_atk2 ] {ad_ai_face();
	QCPP_STATE(81.0f, G->ad_army_plasma_atk2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	QSETF(G->self, fld::ad_pain_finished, 546910, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68759, "enforcer/elim_pg_load.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:225
void ad_army_plasma_atk2 ()
{
	QCPP_ENTERF(12644, 2);
	// void() ad_army_plasma_atk2 =[ $shoot2, ad_army_plasma_atk3 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_army_plasma_atk3);
	QCPP_CALL(546920, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:226
void ad_army_plasma_atk3 ()
{
	QCPP_ENTERF(12645, 2);
	// void() ad_army_plasma_atk3 =[ $shoot3, ad_army_plasma_atk4 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_army_plasma_atk4);
	QCPP_CALL(546923, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:227
void ad_army_plasma_atk4 ()
{
	QCPP_ENTERF(12646, 2);
	// void() ad_army_plasma_atk4 =[ $shoot4, ad_army_plasma_atk5 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_army_plasma_atk5);
	QCPP_CALL(546926, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:228
void ad_army_plasma_atk5 ()
{
	QCPP_ENTERF(12647, 2);
	// void() ad_army_plasma_atk5 =[ $shoot5, ad_army_plasma_atk6 ] {ad_ai_face();ad_army_plasma_fire();};
	QCPP_STATE(85.0f, G->ad_army_plasma_atk6);
	QCPP_CALL(546929, 0, qct::ad_ai_face);
	QCPP_CALL(546930, 0, qct::ad_army_plasma_fire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:229
void ad_army_plasma_atk6 ()
{
	QCPP_ENTERF(12648, 2);
	// void() ad_army_plasma_atk6 =[ $shoot6, ad_army_plasma_atk7 ] {};
	QCPP_STATE(86.0f, G->ad_army_plasma_atk7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:230
void ad_army_plasma_atk7 ()
{
	QCPP_ENTERF(12649, 2);
	// void() ad_army_plasma_atk7 =[ $shoot7, ad_army_plasma_atk8 ] {ad_ai_face();};
	QCPP_STATE(87.0f, G->ad_army_plasma_atk8);
	QCPP_CALL(546935, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:231
void ad_army_plasma_atk8 ()
{
	QCPP_ENTERF(12650, 3);
	// void() ad_army_plasma_atk8 =[ $shoot8, ad_army_plasma_atk9 ] {ad_SUB_CheckRefire (ad_army_plasma_atk1);};
	QCPP_STATE(88.0f, G->ad_army_plasma_atk9);
	I(OFS_PARM0) = G->ad_army_plasma_atk1;
	QCPP_CALL(546939, 1, qct::ad_SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:232
void ad_army_plasma_atk9 ()
{
	QCPP_ENTERF(12651, 2);
	// void() ad_army_plasma_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546942, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:235
void ad_army_pain1 ()
{
	QCPP_ENTERF(12652, 2);
	// void() ad_army_pain1 =[ $pain1,  ad_army_pain2 ] {};
	QCPP_STATE(40.0f, G->ad_army_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:236
void ad_army_pain2 ()
{
	QCPP_ENTERF(12653, 2);
	// void() ad_army_pain2 =[ $pain2,  ad_army_pain3 ] {};
	QCPP_STATE(41.0f, G->ad_army_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:237
void ad_army_pain3 ()
{
	QCPP_ENTERF(12654, 2);
	// void() ad_army_pain3 =[ $pain3,  ad_army_pain4 ] {};
	QCPP_STATE(42.0f, G->ad_army_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:238
void ad_army_pain4 ()
{
	QCPP_ENTERF(12655, 2);
	// void() ad_army_pain4 =[ $pain4,  ad_army_pain5 ] {};
	QCPP_STATE(43.0f, G->ad_army_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:239
void ad_army_pain5 ()
{
	QCPP_ENTERF(12656, 2);
	// void() ad_army_pain5 =[ $pain5,  ad_army_pain6 ] {};
	QCPP_STATE(44.0f, G->ad_army_pain6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:240
void ad_army_pain6 ()
{
	QCPP_ENTERF(12657, 3);
	// void() ad_army_pain6 =[ $pain6,  ad_army_run1 ] {ad_ai_pain(1);};
	QCPP_STATE(45.0f, G->ad_army_run1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546956, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:243
void ad_army_painb1 ()
{
	QCPP_ENTERF(12658, 2);
	// void() ad_army_painb1 =[ $painb1, ad_army_painb2 ] {};
	QCPP_STATE(46.0f, G->ad_army_painb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:244
void ad_army_painb2 ()
{
	QCPP_ENTERF(12659, 3);
	// void() ad_army_painb2 =[ $painb2, ad_army_painb3 ] {ad_ai_painforward(13);};
	QCPP_STATE(47.0f, G->ad_army_painb3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(546962, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:245
void ad_army_painb3 ()
{
	QCPP_ENTERF(12660, 3);
	// void() ad_army_painb3 =[ $painb3, ad_army_painb4 ] {ad_ai_painforward(9);};
	QCPP_STATE(48.0f, G->ad_army_painb4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(546966, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:246
void ad_army_painb4 ()
{
	QCPP_ENTERF(12661, 2);
	// void() ad_army_painb4 =[ $painb4, ad_army_painb5 ] {};
	QCPP_STATE(49.0f, G->ad_army_painb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:247
void ad_army_painb5 ()
{
	QCPP_ENTERF(12662, 2);
	// void() ad_army_painb5 =[ $painb5, ad_army_painb6 ] {};
	QCPP_STATE(50.0f, G->ad_army_painb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:248
void ad_army_painb6 ()
{
	QCPP_ENTERF(12663, 2);
	// void() ad_army_painb6 =[ $painb6, ad_army_painb7 ] {};
	QCPP_STATE(51.0f, G->ad_army_painb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:249
void ad_army_painb7 ()
{
	QCPP_ENTERF(12664, 2);
	// void() ad_army_painb7 =[ $painb7, ad_army_painb8 ] {};
	QCPP_STATE(52.0f, G->ad_army_painb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:250
void ad_army_painb8 ()
{
	QCPP_ENTERF(12665, 2);
	// void() ad_army_painb8 =[ $painb8, ad_army_painb9 ] {};
	QCPP_STATE(53.0f, G->ad_army_painb9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:251
void ad_army_painb9 ()
{
	QCPP_ENTERF(12666, 2);
	// void() ad_army_painb9 =[ $painb9, ad_army_painb10] {};
	QCPP_STATE(54.0f, G->ad_army_painb10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:252
void ad_army_painb10 ()
{
	QCPP_ENTERF(12667, 2);
	// void() ad_army_painb10=[ $painb10, ad_army_painb11] {};
	QCPP_STATE(55.0f, G->ad_army_painb11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:253
void ad_army_painb11 ()
{
	QCPP_ENTERF(12668, 3);
	// void() ad_army_painb11=[ $painb11, ad_army_painb12] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(56.0f, G->ad_army_painb12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546984, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:254
void ad_army_painb12 ()
{
	QCPP_ENTERF(12669, 3);
	// void() ad_army_painb12=[ $painb12, ad_army_painb13] {ad_ai_pain(2);};
	QCPP_STATE(57.0f, G->ad_army_painb13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546988, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:255
void ad_army_painb13 ()
{
	QCPP_ENTERF(12670, 2);
	// void() ad_army_painb13=[ $painb13, ad_army_painb14] {};
	QCPP_STATE(58.0f, G->ad_army_painb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:256
void ad_army_painb14 ()
{
	QCPP_ENTERF(12671, 2);
	// void() ad_army_painb14=[ $painb14, ad_army_run1 ] {};
	QCPP_STATE(59.0f, G->ad_army_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:259
void ad_army_painc1 ()
{
	QCPP_ENTERF(12672, 2);
	// void() ad_army_painc1 =[ $painc1, ad_army_painc2 ] {};
	QCPP_STATE(60.0f, G->ad_army_painc2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:260
void ad_army_painc2 ()
{
	QCPP_ENTERF(12673, 3);
	// void() ad_army_painc2 =[ $painc2, ad_army_painc3 ] {ad_ai_pain(1);};
	QCPP_STATE(61.0f, G->ad_army_painc3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546998, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:261
void ad_army_painc3 ()
{
	QCPP_ENTERF(12674, 2);
	// void() ad_army_painc3 =[ $painc3, ad_army_painc4 ] {};
	QCPP_STATE(62.0f, G->ad_army_painc4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:262
void ad_army_painc4 ()
{
	QCPP_ENTERF(12675, 2);
	// void() ad_army_painc4 =[ $painc4, ad_army_painc5 ] {};
	QCPP_STATE(63.0f, G->ad_army_painc5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:263
void ad_army_painc5 ()
{
	QCPP_ENTERF(12676, 3);
	// void() ad_army_painc5 =[ $painc5, ad_army_painc6 ] {ad_ai_painforward(1);};
	QCPP_STATE(64.0f, G->ad_army_painc6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(547006, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:264
void ad_army_painc6 ()
{
	QCPP_ENTERF(12677, 3);
	// void() ad_army_painc6 =[ $painc6, ad_army_painc7 ] {ad_ai_painforward(1);};
	QCPP_STATE(65.0f, G->ad_army_painc7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(547010, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:265
void ad_army_painc7 ()
{
	QCPP_ENTERF(12678, 2);
	// void() ad_army_painc7 =[ $painc7, ad_army_painc8 ] {};
	QCPP_STATE(66.0f, G->ad_army_painc8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:266
void ad_army_painc8 ()
{
	QCPP_ENTERF(12679, 3);
	// void() ad_army_painc8 =[ $painc8, ad_army_painc9 ] {ad_ai_pain(1);};
	QCPP_STATE(67.0f, G->ad_army_painc9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(547016, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:267
void ad_army_painc9 ()
{
	QCPP_ENTERF(12680, 3);
	// void() ad_army_painc9 =[ $painc9, ad_army_painc10] {ad_monster_footstep(ad_FALSE); ad_ai_painforward(4);};
	QCPP_STATE(68.0f, G->ad_army_painc10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(547020, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(547022, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:268
void ad_army_painc10 ()
{
	QCPP_ENTERF(12681, 3);
	// void() ad_army_painc10=[ $painc10, ad_army_painc11] {ad_ai_painforward(3);};
	QCPP_STATE(69.0f, G->ad_army_painc11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(547026, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:269
void ad_army_painc11 ()
{
	QCPP_ENTERF(12682, 3);
	// void() ad_army_painc11=[ $painc11, ad_army_painc12] {ad_ai_painforward(6);};
	QCPP_STATE(70.0f, G->ad_army_painc12);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(547030, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:270
void ad_army_painc12 ()
{
	QCPP_ENTERF(12683, 3);
	// void() ad_army_painc12=[ $painc12, ad_army_painc13] {ad_ai_painforward(8);};
	QCPP_STATE(71.0f, G->ad_army_painc13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(547034, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:271
void ad_army_painc13 ()
{
	QCPP_ENTERF(12684, 2);
	// void() ad_army_painc13=[ $painc13, ad_army_run1] {};
	QCPP_STATE(72.0f, G->ad_army_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:275
void ad_army_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(12685, 3);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// if (self.ad_pain_check == 1) {
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::lip, 547048, F(OFS_RETURN));
			// if (self.lip < 0.2) {
			if (E(G->self)->lip < 0.200000003f)
			{
				// self.ad_pain_finished = time + 0.6;
				QSETF(G->self, fld::ad_pain_finished, 547054, G->time + 0.600000024f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
				// ad_army_pain1();
				qc::ad_army_pain1();
				// else if (self.lip < 0.6) {
				goto s547119;
			}
			if (E(G->self)->lip < 0.600000024f)
			{
				// self.ad_pain_finished = time + 1.1;
				QSETF(G->self, fld::ad_pain_finished, 547068, G->time + 1.10000002f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
				// ad_army_painb1();
				qc::ad_army_painb1();
				// else {
				goto s547119;
			}
			// self.ad_pain_finished = time + 1.1;
			QSETF(G->self, fld::ad_pain_finished, 547079, G->time + 1.10000002f);
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
			// ad_army_painc1();
			qc::ad_army_painc1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.3;
			QSETF(G->self, fld::ad_pain_finished, 547093, G->time + 1.29999995f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 547095, 0.0f);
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
				// if (random() < 0.5) ad_army_painb1();
			}
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::ad_army_painb1();
				// };
				QCPP_LEAVE(); return;
			}
			// else ad_army_painc1();
			qc::ad_army_painc1();
		}
		// };
	}
s547119:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:315
void ad_army_die1 ()
{
	QCPP_ENTERF(12686, 2);
	// void() ad_army_die1 =[ $death1, ad_army_die2 ] {};
	QCPP_STATE(8.0f, G->ad_army_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:316
void ad_army_die2 ()
{
	QCPP_ENTERF(12687, 2);
	// void() ad_army_die2 =[ $death2, ad_army_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(9.0f, G->ad_army_die3);
	QCPP_CALL(547123, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:317
void ad_army_die3 ()
{
	QCPP_ENTERF(12688, 2);
	// void() ad_army_die3 =[ $death3, ad_army_die4 ] {ad_monster_check_gib();
	QCPP_STATE(10.0f, G->ad_army_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	QSETF(G->self, fld::solid, 547127, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:319
void ad_army_die4 ()
{
	QCPP_ENTERF(12689, 2);
	// void() ad_army_die4 =[ $death4, ad_army_die5 ] {};
	QCPP_STATE(11.0f, G->ad_army_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:320
void ad_army_die5 ()
{
	QCPP_ENTERF(12690, 2);
	// void() ad_army_die5 =[ $death5, ad_army_die6 ] {};
	QCPP_STATE(12.0f, G->ad_army_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:321
void ad_army_die6 ()
{
	QCPP_ENTERF(12691, 2);
	// void() ad_army_die6 =[ $death6, ad_army_die7 ] {};
	QCPP_STATE(13.0f, G->ad_army_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:322
void ad_army_die7 ()
{
	QCPP_ENTERF(12692, 2);
	// void() ad_army_die7 =[ $death7, ad_army_die8 ] {};
	QCPP_STATE(14.0f, G->ad_army_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:323
void ad_army_die8 ()
{
	QCPP_ENTERF(12693, 2);
	// void() ad_army_die8 =[ $death8, ad_army_die9 ] {};
	QCPP_STATE(15.0f, G->ad_army_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:324
void ad_army_die9 ()
{
	QCPP_ENTERF(12694, 2);
	// void() ad_army_die9 =[ $death9, ad_army_die10 ] {ad_monster_death_postcheck();};
	QCPP_STATE(16.0f, G->ad_army_die10);
	QCPP_CALL(547144, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:325
void ad_army_die10 ()
{
	QCPP_ENTERF(12695, 2);
	// void() ad_army_die10 =[ $death10, ad_army_die10 ] {ad_monster_deadbody_check();};
	QCPP_STATE(17.0f, G->ad_army_die10);
	QCPP_CALL(547147, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:328
void ad_army_cdie1 ()
{
	QCPP_ENTERF(12696, 2);
	// void() ad_army_cdie1 =[ $deathc1, ad_army_cdie2 ] {};
	QCPP_STATE(18.0f, G->ad_army_cdie2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:329
void ad_army_cdie2 ()
{
	QCPP_ENTERF(12697, 2);
	// void() ad_army_cdie2 =[ $deathc2, ad_army_cdie3 ] {ad_monster_check_gib();ad_ai_back(5);};
	QCPP_STATE(19.0f, G->ad_army_cdie3);
	QCPP_CALL(547152, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(547154, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:330
void ad_army_cdie3 ()
{
	QCPP_ENTERF(12698, 2);
	// void() ad_army_cdie3 =[ $deathc3, ad_army_cdie4 ] {ad_monster_check_gib();
	QCPP_STATE(20.0f, G->ad_army_cdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); ad_ai_back(4);};
	QSETF(G->self, fld::solid, 547158, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	qc::ad_ai_back(4.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:332
void ad_army_cdie4 ()
{
	QCPP_ENTERF(12699, 3);
	// void() ad_army_cdie4 =[ $deathc4, ad_army_cdie5 ] {ad_ai_back(13);};
	QCPP_STATE(21.0f, G->ad_army_cdie5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(547168, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:333
void ad_army_cdie5 ()
{
	QCPP_ENTERF(12700, 3);
	// void() ad_army_cdie5 =[ $deathc5, ad_army_cdie6 ] {ad_ai_back(3);};
	QCPP_STATE(22.0f, G->ad_army_cdie6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(547172, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:334
void ad_army_cdie6 ()
{
	QCPP_ENTERF(12701, 3);
	// void() ad_army_cdie6 =[ $deathc6, ad_army_cdie7 ] {ad_ai_back(4);};
	QCPP_STATE(23.0f, G->ad_army_cdie7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(547176, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:335
void ad_army_cdie7 ()
{
	QCPP_ENTERF(12702, 2);
	// void() ad_army_cdie7 =[ $deathc7, ad_army_cdie8 ] {};
	QCPP_STATE(24.0f, G->ad_army_cdie8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:336
void ad_army_cdie8 ()
{
	QCPP_ENTERF(12703, 2);
	// void() ad_army_cdie8 =[ $deathc8, ad_army_cdie9 ] {};
	QCPP_STATE(25.0f, G->ad_army_cdie9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:337
void ad_army_cdie9 ()
{
	QCPP_ENTERF(12704, 2);
	// void() ad_army_cdie9 =[ $deathc9, ad_army_cdie10 ] {};
	QCPP_STATE(26.0f, G->ad_army_cdie10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:338
void ad_army_cdie10 ()
{
	QCPP_ENTERF(12705, 2);
	// void() ad_army_cdie10 =[ $deathc10, ad_army_cdie11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(27.0f, G->ad_army_cdie11);
	QCPP_CALL(547185, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:339
void ad_army_cdie11 ()
{
	QCPP_ENTERF(12706, 2);
	// void() ad_army_cdie11 =[ $deathc11, ad_army_cdie11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(28.0f, G->ad_army_cdie11);
	QCPP_CALL(547188, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:343
void ad_army_die ()
{
	QCPP_ENTERF(12707, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "soldier/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55582, "soldier/death1.wav"), 1.0f, G->TRUE_);
		// if (random() < 0.5) ad_army_die1 ();  // Forward
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_army_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_army_cdie1 ();         // Backward/side
		qc::ad_army_cdie1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:359
void ad_monster_army ()
{
	QCPP_ENTERF(12708, 1);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_soldier.mdl";
	QSETI(G->self, fld::mdl, 547214, QSTR(68844, "progs/mon_soldier.mdl"));
	// self.ad_headmdl = "progs/h_soldier.mdl";
	QSETI(G->self, fld::ad_headmdl, 547216, QSTR(58023, "progs/h_soldier.mdl"));
	// self.ad_gib1mdl = "progs/w_soldiergun.mdl"; // Unique weapon
	QSETI(G->self, fld::ad_gib1mdl, 547218, QSTR(68446, "progs/w_soldiergun.mdl"));
	// self.ad_gib2mdl = "progs/gib_soldfoot1.mdl"; // Upright foot
	QSETI(G->self, fld::ad_gib2mdl, 547220, QSTR(68443, "progs/gib_soldfoot1.mdl"));
	// self.ad_gib3mdl = "progs/gib_soldfoot2.mdl"; // Fallen down foot
	QSETI(G->self, fld::ad_gib3mdl, 547222, QSTR(68444, "progs/gib_soldfoot2.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 547234, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1skin = 1;  // Bloody weapon
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETF(G->self, fld::ad_gib1skin, 547239, 1.0f);
	}
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib2mdl, 547244, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 547249, G->ad_string_null);
	}
	// self.ad_idle_sound = "soldier/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 547251, QSTR(55583, "soldier/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("soldier/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55582, "soldier/death1.wav"));
	// self.ad_pain_sound = "soldier/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 547257, QSTR(55584, "soldier/pain1.wav"));
	// self.ad_pain_sound2 = "soldier/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 547259, QSTR(55585, "soldier/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound ("player/udeath.wav"); // gib death
	QBUILTIN(qb::precache_sound, QSTR(53745, "player/udeath.wav"));
	// precache_sound ("soldier/sattck1.wav"); // Shotgun sound
	QBUILTIN(qb::precache_sound, QSTR(55586, "soldier/sattck1.wav"));
	// self.ad_sight_sound = "soldier/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 547269, QSTR(53652, "soldier/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 547277, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 547279, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 547281, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 547286, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = ad_HP_MONARMY;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 547291, G->IID_LAVA_NAILGUN_);
	}
	// self.ad_gibhealth = -35;    // Easy to gib
	QSETF(G->self, fld::ad_gibhealth, 547293, -35.0f);
	// self.ad_gibbed = ad_FALSE;    // Still together
	QSETF(G->self, fld::ad_gibbed, 547295, 0.0f);
	// self.ad_pain_flinch = 20;    // Easy to pain
	QSETF(G->self, fld::ad_pain_flinch, 547297, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 547299, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;  // Average feet
	QSETF(G->self, fld::ad_steptype, 547301, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_offset = '12 8 12';  // End of Gun
	QSETV3(G->self, fld::ad_attack_offset, 547303, glm::vec3(12.0f, 8.0f, 12.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ(E(G->self)->ad_deathstring, QSTR(53425, "")))
	{
		// self.ad_deathstring = " was shot by a Grunt\n";
		QSETI(G->self, fld::ad_deathstring, 547308, QSTR(56595, " was shot by a Grunt\n"));
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 547310, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 547312, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 547314, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 547316, 0.0f);
	// self.ad_th_checkattack = ad_SoldierCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 547318, G->ad_SoldierCheckAttack);
	// self.ad_th_stand = ad_army_stand1;
	QSETI(G->self, fld::ad_th_stand, 547320, G->ad_army_stand1);
	// self.ad_th_walk = ad_army_walk1;
	QSETI(G->self, fld::ad_th_walk, 547322, G->ad_army_walk1);
	// self.ad_th_run = ad_army_run1;
	QSETI(G->self, fld::ad_th_run, 547324, G->ad_army_run1);
	// if (!self.ad_th_missile) self.ad_th_missile = ad_army_atk1;
	if (!E(G->self)->ad_th_missile)
	{
		QSETI(G->self, fld::ad_th_missile, 547328, G->ad_army_atk1);
	}
	// self.ad_th_pain = ad_army_pain;
	QSETI(G->self, fld::ad_th_pain, 547330, G->ad_army_pain);
	// self.ad_th_die = ad_army_die;
	QSETI(G->self, fld::ad_th_die, 547332, G->ad_army_die);
	// if (!self.ad_classtype) {
	if (!QI(E(G->self)->ad_classtype))
	{
		// self.ad_classtype = ad_CT_MONARMY;
		QSETF(G->self, fld::ad_classtype, 547336, G->VR_DUMMY_HEALTH_);
		// if (self.ammo_shells < 0) self.ammo_shells = 0;
		if (E(G->self)->ammo_shells < 0.0f)
		{
			QSETF(G->self, fld::ammo_shells, 547341, 0.0f);
			// else if (self.ammo_shells == 0) self.ammo_shells = 5;
		}
		else if (E(G->self)->ammo_shells == 0.0f)
		{
			QSETF(G->self, fld::ammo_shells, 547347, 5.0f);
		}
		// if (!self.ad_exactskin) self.ad_randomskin = 4;
		if (!QI(E(G->self)->ad_exactskin))
		{
			QSETF(G->self, fld::ad_randomskin, 547351, 4.0f);
		}
		// self.ad_classgroup = ad_CG_ARMY;
	}
	QSETF(G->self, fld::ad_classgroup, 547353, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 547355, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:444
void ad_monster_army_rocket ()
{
	QCPP_ENTERF(12709, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ROCKET)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_MONARMYROCKET;
	QSETF(G->self, fld::ad_classtype, 547368, G->ad_CT_MONARMYROCKET);
	// precache_model (ad_MODEL_PROJ_ROCKET);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ROCKET);
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_ROCKETGRN);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ROCKETGRN);
	}
	// if (self.health < 1) self.health = 45;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 547380, 45.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 4;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETF(G->self, fld::ad_exactskin, 547385, 4.0f);
		// else self.ad_exactskin = 5;
	}
	else
	{
		QSETF(G->self, fld::ad_exactskin, 547388, 5.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 547393, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E(G->self)->ammo_rockets == 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 547399, 1.0f);
	}
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	QSETF(G->self, fld::ad_attack_explosive, 547401, G->TRUE_);
	// precache_sound ("soldier/rocket_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68843, "soldier/rocket_load.wav"));
	// precache_sound ("soldier/rocket_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(68842, "soldier/rocket_fire.wav"));
	// precache_sound ("soldier/rocket_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(67655, "soldier/rocket_hit.wav"));
	// self.ad_th_missile = ad_army_rocket_atk1;
	QSETI(G->self, fld::ad_th_missile, 547409, G->ad_army_rocket_atk1);
	// self.ad_th_melee = ad_army_runback1;
	QSETI(G->self, fld::ad_th_melee, 547411, G->ad_army_runback1);
	// self.ad_deathstring = " was blown up by a Rocketeer\n";
	QSETI(G->self, fld::ad_deathstring, 547413, QSTR(68848, " was blown up by a Rocketeer\n"));
	// ad_monster_army();
	qc::ad_monster_army();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:475
void ad_monster_army_grenade ()
{
	QCPP_ENTERF(12710, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_GRENADE)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_MONARMYGRENADE;
	QSETF(G->self, fld::ad_classtype, 547426, G->ad_CT_MONARMYGRENADE);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_GRENADEGRN);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// if (self.health < 1) self.health = 60;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 547438, 60.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 6;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETF(G->self, fld::ad_exactskin, 547443, 6.0f);
		// else self.ad_exactskin = 7;
	}
	else
	{
		QSETF(G->self, fld::ad_exactskin, 547446, 7.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 547451, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E(G->self)->ammo_rockets == 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 547457, 1.0f);
	}
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	QSETF(G->self, fld::ad_attack_explosive, 547459, G->TRUE_);
	// self.ad_th_missile = ad_army_grenade_atk1;
	QSETI(G->self, fld::ad_th_missile, 547461, G->ad_army_grenade_atk1);
	// self.ad_th_melee = ad_army_runback1;
	QSETI(G->self, fld::ad_th_melee, 547463, G->ad_army_runback1);
	// self.ad_bouncegrenade = ad_TRUE;
	QSETF(G->self, fld::ad_bouncegrenade, 547465, G->TRUE_);
	// self.ad_deathstring = " was pineappled by a Grenader\n";
	QSETI(G->self, fld::ad_deathstring, 547467, QSTR(68849, " was pineappled by a Grenader\n"));
	// ad_monster_army();
	qc::ad_monster_army();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_soldier.qc:503
void ad_monster_army_plasma ()
{
	QCPP_ENTERF(12711, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_PLASMA)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->QVR_HS_LEFT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_MONARMYPLASMA;
	QSETF(G->self, fld::ad_classtype, 547480, G->ad_CT_MONARMYPLASMA);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_PLASMAGRN);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// if (self.health < 1) self.health = 75;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 547492, 75.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 8;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETF(G->self, fld::ad_exactskin, 547497, 8.0f);
		// else self.ad_exactskin = 9;
	}
	else
	{
		QSETF(G->self, fld::ad_exactskin, 547500, 9.0f);
		// if (self.ammo_cells < 0) self.ammo_cells = 0;
	}
	if (E(G->self)->ammo_cells < 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 547505, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 2;
	}
	else if (E(G->self)->ammo_cells == 0.0f)
	{
		QSETF(G->self, fld::ammo_cells, 547511, 2.0f);
	}
	// precache_sound ("enforcer/elim_pg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68759, "enforcer/elim_pg_load.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// self.ad_th_missile = ad_army_plasma_atk1;
	QSETI(G->self, fld::ad_th_missile, 547519, G->ad_army_plasma_atk1);
	// self.ad_deathstring = " was fried by an Electrocutioner\n";
	QSETI(G->self, fld::ad_deathstring, 547521, QSTR(68850, " was fried by an Electrocutioner\n"));
	// ad_monster_army();
	qc::ad_monster_army();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_army_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand1 ();
	QCPP_DONEG();
}
void ad_army_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand2 ();
	QCPP_DONEG();
}
void ad_army_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand3 ();
	QCPP_DONEG();
}
void ad_army_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand4 ();
	QCPP_DONEG();
}
void ad_army_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand5 ();
	QCPP_DONEG();
}
void ad_army_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand6 ();
	QCPP_DONEG();
}
void ad_army_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand7 ();
	QCPP_DONEG();
}
void ad_army_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand8 ();
	QCPP_DONEG();
}
void ad_army_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk1 ();
	QCPP_DONEG();
}
void ad_army_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk2 ();
	QCPP_DONEG();
}
void ad_army_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk3 ();
	QCPP_DONEG();
}
void ad_army_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk4 ();
	QCPP_DONEG();
}
void ad_army_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk5 ();
	QCPP_DONEG();
}
void ad_army_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk6 ();
	QCPP_DONEG();
}
void ad_army_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk7 ();
	QCPP_DONEG();
}
void ad_army_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk8 ();
	QCPP_DONEG();
}
void ad_army_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk9 ();
	QCPP_DONEG();
}
void ad_army_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk10 ();
	QCPP_DONEG();
}
void ad_army_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk11 ();
	QCPP_DONEG();
}
void ad_army_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk12 ();
	QCPP_DONEG();
}
void ad_army_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk13 ();
	QCPP_DONEG();
}
void ad_army_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk14 ();
	QCPP_DONEG();
}
void ad_army_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk15 ();
	QCPP_DONEG();
}
void ad_army_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk16 ();
	QCPP_DONEG();
}
void ad_army_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk17 ();
	QCPP_DONEG();
}
void ad_army_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk18 ();
	QCPP_DONEG();
}
void ad_army_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk19 ();
	QCPP_DONEG();
}
void ad_army_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk20 ();
	QCPP_DONEG();
}
void ad_army_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk21 ();
	QCPP_DONEG();
}
void ad_army_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk22 ();
	QCPP_DONEG();
}
void ad_army_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk23 ();
	QCPP_DONEG();
}
void ad_army_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk24 ();
	QCPP_DONEG();
}
void ad_army_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run1 ();
	QCPP_DONEG();
}
void ad_army_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run2 ();
	QCPP_DONEG();
}
void ad_army_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run3 ();
	QCPP_DONEG();
}
void ad_army_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run4 ();
	QCPP_DONEG();
}
void ad_army_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run5 ();
	QCPP_DONEG();
}
void ad_army_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run6 ();
	QCPP_DONEG();
}
void ad_army_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run7 ();
	QCPP_DONEG();
}
void ad_army_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run8 ();
	QCPP_DONEG();
}
void ad_army_runback1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback1 ();
	QCPP_DONEG();
}
void ad_army_runback2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback2 ();
	QCPP_DONEG();
}
void ad_army_runback3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback3 ();
	QCPP_DONEG();
}
void ad_army_runback4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback4 ();
	QCPP_DONEG();
}
void ad_army_runback5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback5 ();
	QCPP_DONEG();
}
void ad_army_runback6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback6 ();
	QCPP_DONEG();
}
void ad_army_runback7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback7 ();
	QCPP_DONEG();
}
void ad_army_runback8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback8 ();
	QCPP_DONEG();
}
void ad_army_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_fire ();
	QCPP_DONEG();
}
void ad_army_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk1 ();
	QCPP_DONEG();
}
void ad_army_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk2 ();
	QCPP_DONEG();
}
void ad_army_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk3 ();
	QCPP_DONEG();
}
void ad_army_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk4 ();
	QCPP_DONEG();
}
void ad_army_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk5 ();
	QCPP_DONEG();
}
void ad_army_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk6 ();
	QCPP_DONEG();
}
void ad_army_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk7 ();
	QCPP_DONEG();
}
void ad_army_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk8 ();
	QCPP_DONEG();
}
void ad_army_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk9 ();
	QCPP_DONEG();
}
void ad_army_fire_rocket ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_fire_rocket ();
	QCPP_DONEG();
}
void ad_army_rocket_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk1 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk2 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk3 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk4 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk5 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk6 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk7 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk8 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk9 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk10 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk11 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk12 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk1 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk2 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk3 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk4 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk5 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk6 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk7 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk8 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk9 ();
	QCPP_DONEG();
}
void ad_army_plasma_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_fire ();
	QCPP_DONEG();
}
void ad_army_plasma_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk1 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk2 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk3 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk4 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk5 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk6 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk7 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk8 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk9 ();
	QCPP_DONEG();
}
void ad_army_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain1 ();
	QCPP_DONEG();
}
void ad_army_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain2 ();
	QCPP_DONEG();
}
void ad_army_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain3 ();
	QCPP_DONEG();
}
void ad_army_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain4 ();
	QCPP_DONEG();
}
void ad_army_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain5 ();
	QCPP_DONEG();
}
void ad_army_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain6 ();
	QCPP_DONEG();
}
void ad_army_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb1 ();
	QCPP_DONEG();
}
void ad_army_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb2 ();
	QCPP_DONEG();
}
void ad_army_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb3 ();
	QCPP_DONEG();
}
void ad_army_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb4 ();
	QCPP_DONEG();
}
void ad_army_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb5 ();
	QCPP_DONEG();
}
void ad_army_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb6 ();
	QCPP_DONEG();
}
void ad_army_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb7 ();
	QCPP_DONEG();
}
void ad_army_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb8 ();
	QCPP_DONEG();
}
void ad_army_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb9 ();
	QCPP_DONEG();
}
void ad_army_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb10 ();
	QCPP_DONEG();
}
void ad_army_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb11 ();
	QCPP_DONEG();
}
void ad_army_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb12 ();
	QCPP_DONEG();
}
void ad_army_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb13 ();
	QCPP_DONEG();
}
void ad_army_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb14 ();
	QCPP_DONEG();
}
void ad_army_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc1 ();
	QCPP_DONEG();
}
void ad_army_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc2 ();
	QCPP_DONEG();
}
void ad_army_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc3 ();
	QCPP_DONEG();
}
void ad_army_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc4 ();
	QCPP_DONEG();
}
void ad_army_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc5 ();
	QCPP_DONEG();
}
void ad_army_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc6 ();
	QCPP_DONEG();
}
void ad_army_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc7 ();
	QCPP_DONEG();
}
void ad_army_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc8 ();
	QCPP_DONEG();
}
void ad_army_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc9 ();
	QCPP_DONEG();
}
void ad_army_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc10 ();
	QCPP_DONEG();
}
void ad_army_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc11 ();
	QCPP_DONEG();
}
void ad_army_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc12 ();
	QCPP_DONEG();
}
void ad_army_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc13 ();
	QCPP_DONEG();
}
void ad_army_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_army_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die1 ();
	QCPP_DONEG();
}
void ad_army_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die2 ();
	QCPP_DONEG();
}
void ad_army_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die3 ();
	QCPP_DONEG();
}
void ad_army_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die4 ();
	QCPP_DONEG();
}
void ad_army_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die5 ();
	QCPP_DONEG();
}
void ad_army_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die6 ();
	QCPP_DONEG();
}
void ad_army_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die7 ();
	QCPP_DONEG();
}
void ad_army_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die8 ();
	QCPP_DONEG();
}
void ad_army_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die9 ();
	QCPP_DONEG();
}
void ad_army_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die10 ();
	QCPP_DONEG();
}
void ad_army_cdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie1 ();
	QCPP_DONEG();
}
void ad_army_cdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie2 ();
	QCPP_DONEG();
}
void ad_army_cdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie3 ();
	QCPP_DONEG();
}
void ad_army_cdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie4 ();
	QCPP_DONEG();
}
void ad_army_cdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie5 ();
	QCPP_DONEG();
}
void ad_army_cdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie6 ();
	QCPP_DONEG();
}
void ad_army_cdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie7 ();
	QCPP_DONEG();
}
void ad_army_cdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie8 ();
	QCPP_DONEG();
}
void ad_army_cdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie9 ();
	QCPP_DONEG();
}
void ad_army_cdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie10 ();
	QCPP_DONEG();
}
void ad_army_cdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie11 ();
	QCPP_DONEG();
}
void ad_army_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die ();
	QCPP_DONEG();
}
void ad_monster_army ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army ();
	QCPP_DONEG();
}
void ad_monster_army_rocket ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army_rocket ();
	QCPP_DONEG();
}
void ad_monster_army_grenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army_grenade ();
	QCPP_DONEG();
}
void ad_monster_army_plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army_plasma ();
	QCPP_DONEG();
}
} // namespace qct
