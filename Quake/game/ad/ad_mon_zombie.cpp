// ad_mon_zombie.cpp -- the game code of QuakeC's ad/ad_mon_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_zombie.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int solid = 9;
constexpr int ad_inpain = 3065;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_elev = 3400;
constexpr int lip = 528;
constexpr int ad_meleeattack = 3453;
constexpr int spawnflags = 89;
constexpr int health = 48;
constexpr int ad_axhitme = 3046;
constexpr int lefty = 471;
constexpr int use = 43;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int count = 527;
constexpr int ad_bodyonflr = 3569;
constexpr int aflag = 517;
constexpr int ad_zombieflr = 3568;
constexpr int frame = 30;
constexpr int angles_y = 20;
constexpr int fixangle = 69;
constexpr int ad_idletimer = 3504;
constexpr int ad_pain_finished = 3035;
constexpr int movetype = 8;
constexpr int ad_randomskin = 3382;
constexpr int skin = 31;
constexpr int takedamage = 59;
constexpr int velocity = 16;
constexpr int deadflag = 61;
constexpr int view_ofs = 62;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_th_run = 3025;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_gibbed = 3232;
constexpr int max_health = 79;
constexpr int ad_gibhealth = 3231;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_nomonstercount = 3531;
constexpr int flags = 76;
constexpr int effects = 32;
constexpr int oldorigin = 13;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_bboxtype = 3202;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_steptype = 3559;
constexpr int ad_altsteptype = 3560;
constexpr int ad_movespeed = 3089;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_wakeup = 3389;
constexpr int ad_exactskin = 3383;
constexpr int ad_no_liquiddmg = 3115;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_zombie.qc:56
void ad_zombie_stand1 ()
{
	QCPP_ENTERF(12807, 3);
	// void() ad_zombie_stand1 =[ $stand1,  ad_zombie_stand2 ] {
	QCPP_STATE(0.0f, G->ad_zombie_stand2);
	// ad_zombie_sound(2); self.solid = ad_SOLID_SLIDEBOX; ad_ai_stand();
	qc::ad_zombie_sound(2.0f);
	QSETF(G->self, fld::solid, 548715, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:59
void ad_zombie_stand2 ()
{
	QCPP_ENTERF(12808, 2);
	// void() ad_zombie_stand2 =[ $stand2,  ad_zombie_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_zombie_stand3);
	QCPP_CALL(548720, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:60
void ad_zombie_stand3 ()
{
	QCPP_ENTERF(12809, 2);
	// void() ad_zombie_stand3 =[ $stand3,  ad_zombie_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_zombie_stand4);
	QCPP_CALL(548723, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:61
void ad_zombie_stand4 ()
{
	QCPP_ENTERF(12810, 2);
	// void() ad_zombie_stand4 =[ $stand4,  ad_zombie_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_zombie_stand5);
	QCPP_CALL(548726, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:62
void ad_zombie_stand5 ()
{
	QCPP_ENTERF(12811, 2);
	// void() ad_zombie_stand5 =[ $stand5,  ad_zombie_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_zombie_stand6);
	QCPP_CALL(548729, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:63
void ad_zombie_stand6 ()
{
	QCPP_ENTERF(12812, 2);
	// void() ad_zombie_stand6 =[ $stand6,  ad_zombie_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_zombie_stand7);
	QCPP_CALL(548732, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:64
void ad_zombie_stand7 ()
{
	QCPP_ENTERF(12813, 2);
	// void() ad_zombie_stand7 =[ $stand7,  ad_zombie_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_zombie_stand8);
	QCPP_CALL(548735, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:65
void ad_zombie_stand8 ()
{
	QCPP_ENTERF(12814, 2);
	// void() ad_zombie_stand8 =[ $stand8,  ad_zombie_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_zombie_stand9);
	QCPP_CALL(548738, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:66
void ad_zombie_stand9 ()
{
	QCPP_ENTERF(12815, 2);
	// void() ad_zombie_stand9 =[ $stand9,  ad_zombie_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_zombie_stand10);
	QCPP_CALL(548741, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:67
void ad_zombie_stand10 ()
{
	QCPP_ENTERF(12816, 2);
	// void() ad_zombie_stand10 =[ $stand10,  ad_zombie_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_zombie_stand11);
	QCPP_CALL(548744, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:68
void ad_zombie_stand11 ()
{
	QCPP_ENTERF(12817, 2);
	// void() ad_zombie_stand11 =[ $stand11,  ad_zombie_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_zombie_stand12);
	QCPP_CALL(548747, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:69
void ad_zombie_stand12 ()
{
	QCPP_ENTERF(12818, 2);
	// void() ad_zombie_stand12 =[ $stand12,  ad_zombie_stand13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_zombie_stand13);
	QCPP_CALL(548750, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:70
void ad_zombie_stand13 ()
{
	QCPP_ENTERF(12819, 2);
	// void() ad_zombie_stand13 =[ $stand13,  ad_zombie_stand14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_zombie_stand14);
	QCPP_CALL(548753, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:71
void ad_zombie_stand14 ()
{
	QCPP_ENTERF(12820, 2);
	// void() ad_zombie_stand14 =[ $stand14,  ad_zombie_stand15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_zombie_stand15);
	QCPP_CALL(548756, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:72
void ad_zombie_stand15 ()
{
	QCPP_ENTERF(12821, 2);
	// void() ad_zombie_stand15 =[ $stand15,  ad_zombie_stand1 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_zombie_stand1);
	QCPP_CALL(548759, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:75
void ad_zombie_walk1 ()
{
	QCPP_ENTERF(12822, 7);
	// void() ad_zombie_walk1  =[ $walk1,  ad_zombie_walk2 ] {
	QCPP_STATE(15.0f, G->ad_zombie_walk2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_walk(0);};
	QSETF(G->self, fld::ad_inpain, 548762, 0.0f);
	QSETF(G->self, fld::solid, 548764, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_walk(0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:77
void ad_zombie_walk2 ()
{
	QCPP_ENTERF(12823, 3);
	// void() ad_zombie_walk2  =[ $walk2,  ad_zombie_walk3 ] {ad_monster_footstep(ad_TRUE); ad_ai_walk(2);};
	QCPP_STATE(16.0f, G->ad_zombie_walk3);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(548771, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548773, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:78
void ad_zombie_walk3 ()
{
	QCPP_ENTERF(12824, 3);
	// void() ad_zombie_walk3  =[ $walk3,  ad_zombie_walk4 ] {ad_ai_walk(3);};
	QCPP_STATE(17.0f, G->ad_zombie_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548777, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:79
void ad_zombie_walk4 ()
{
	QCPP_ENTERF(12825, 3);
	// void() ad_zombie_walk4  =[ $walk4,  ad_zombie_walk5 ] {ad_ai_walk(2);};
	QCPP_STATE(18.0f, G->ad_zombie_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548781, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:80
void ad_zombie_walk5 ()
{
	QCPP_ENTERF(12826, 3);
	// void() ad_zombie_walk5  =[ $walk5,  ad_zombie_walk6 ] {ad_ai_walk(1);};
	QCPP_STATE(19.0f, G->ad_zombie_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548785, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:81
void ad_zombie_walk6 ()
{
	QCPP_ENTERF(12827, 3);
	// void() ad_zombie_walk6  =[ $walk6,  ad_zombie_walk7 ] {ad_ai_walk(0);};
	QCPP_STATE(20.0f, G->ad_zombie_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548789, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:82
void ad_zombie_walk7 ()
{
	QCPP_ENTERF(12828, 3);
	// void() ad_zombie_walk7  =[ $walk7,  ad_zombie_walk8 ] {ad_ai_walk(0);};
	QCPP_STATE(21.0f, G->ad_zombie_walk8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548793, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:83
void ad_zombie_walk8 ()
{
	QCPP_ENTERF(12829, 3);
	// void() ad_zombie_walk8  =[ $walk8,  ad_zombie_walk9 ] {ad_ai_walk(0);};
	QCPP_STATE(22.0f, G->ad_zombie_walk9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548797, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:84
void ad_zombie_walk9 ()
{
	QCPP_ENTERF(12830, 3);
	// void() ad_zombie_walk9  =[ $walk9,  ad_zombie_walk10 ] {ad_ai_walk(0);};
	QCPP_STATE(23.0f, G->ad_zombie_walk10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548801, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:85
void ad_zombie_walk10 ()
{
	QCPP_ENTERF(12831, 3);
	// void() ad_zombie_walk10 =[ $walk10, ad_zombie_walk11 ] {ad_ai_walk(0);};
	QCPP_STATE(24.0f, G->ad_zombie_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548805, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:86
void ad_zombie_walk11 ()
{
	QCPP_ENTERF(12832, 3);
	// void() ad_zombie_walk11 =[ $walk11, ad_zombie_walk12 ] {ad_ai_walk(2);};
	QCPP_STATE(25.0f, G->ad_zombie_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548809, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:87
void ad_zombie_walk12 ()
{
	QCPP_ENTERF(12833, 3);
	// void() ad_zombie_walk12 =[ $walk12, ad_zombie_walk13 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(2);};
	QCPP_STATE(26.0f, G->ad_zombie_walk13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(548813, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548815, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:88
void ad_zombie_walk13 ()
{
	QCPP_ENTERF(12834, 3);
	// void() ad_zombie_walk13 =[ $walk13, ad_zombie_walk14 ] {ad_ai_walk(1);};
	QCPP_STATE(27.0f, G->ad_zombie_walk14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548819, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:89
void ad_zombie_walk14 ()
{
	QCPP_ENTERF(12835, 3);
	// void() ad_zombie_walk14 =[ $walk14, ad_zombie_walk15 ] {ad_ai_walk(0);};
	QCPP_STATE(28.0f, G->ad_zombie_walk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548823, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:90
void ad_zombie_walk15 ()
{
	QCPP_ENTERF(12836, 3);
	// void() ad_zombie_walk15 =[ $walk15, ad_zombie_walk16 ] {ad_ai_walk(0);};
	QCPP_STATE(29.0f, G->ad_zombie_walk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548827, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:91
void ad_zombie_walk16 ()
{
	QCPP_ENTERF(12837, 3);
	// void() ad_zombie_walk16 =[ $walk16, ad_zombie_walk17 ] {ad_ai_walk(0);};
	QCPP_STATE(30.0f, G->ad_zombie_walk17);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548831, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:92
void ad_zombie_walk17 ()
{
	QCPP_ENTERF(12838, 3);
	// void() ad_zombie_walk17 =[ $walk17, ad_zombie_walk18 ] {ad_ai_walk(0);};
	QCPP_STATE(31.0f, G->ad_zombie_walk18);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548835, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:93
void ad_zombie_walk18 ()
{
	QCPP_ENTERF(12839, 3);
	// void() ad_zombie_walk18 =[ $walk18, ad_zombie_walk19 ] {ad_ai_walk(0);};
	QCPP_STATE(32.0f, G->ad_zombie_walk19);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548839, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:94
void ad_zombie_walk19 ()
{
	QCPP_ENTERF(12840, 3);
	// void() ad_zombie_walk19 =[ $walk19, ad_zombie_walk1 ] {ad_zombie_sound(2);ad_ai_walk(0);};
	QCPP_STATE(33.0f, G->ad_zombie_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548843, 1, qct::ad_zombie_sound);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548845, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:97
void ad_zombie_run1 ()
{
	QCPP_ENTERF(12841, 7);
	// void() ad_zombie_run1  =[ $run1,  ad_zombie_run2 ] {
	QCPP_STATE(34.0f, G->ad_zombie_run2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_run(1);
	QSETF(G->self, fld::ad_inpain, 548848, 0.0f);
	QSETF(G->self, fld::solid, 548850, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_run(1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:100
void ad_zombie_run2 ()
{
	QCPP_ENTERF(12842, 3);
	// void() ad_zombie_run2  =[ $run2,  ad_zombie_run3 ] {ad_ai_run(1);};
	QCPP_STATE(35.0f, G->ad_zombie_run3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548857, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:101
void ad_zombie_run3 ()
{
	QCPP_ENTERF(12843, 3);
	// void() ad_zombie_run3  =[ $run3,  ad_zombie_run4 ] {ad_ai_run(0);};
	QCPP_STATE(36.0f, G->ad_zombie_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548861, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:102
void ad_zombie_run4 ()
{
	QCPP_ENTERF(12844, 3);
	// void() ad_zombie_run4  =[ $run4,  ad_zombie_run5 ] {ad_ai_run(1);};
	QCPP_STATE(37.0f, G->ad_zombie_run5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(548865, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:103
void ad_zombie_run5 ()
{
	QCPP_ENTERF(12845, 3);
	// void() ad_zombie_run5  =[ $run5,  ad_zombie_run6 ] {ad_ai_run(2);};
	QCPP_STATE(38.0f, G->ad_zombie_run6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548869, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:104
void ad_zombie_run6 ()
{
	QCPP_ENTERF(12846, 3);
	// void() ad_zombie_run6  =[ $run6,  ad_zombie_run7 ] {ad_ai_run(3);};
	QCPP_STATE(39.0f, G->ad_zombie_run7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548873, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:105
void ad_zombie_run7 ()
{
	QCPP_ENTERF(12847, 3);
	// void() ad_zombie_run7  =[ $run7,  ad_zombie_run8 ] {ad_ai_run(4);};
	QCPP_STATE(40.0f, G->ad_zombie_run8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(548877, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:106
void ad_zombie_run8 ()
{
	QCPP_ENTERF(12848, 3);
	// void() ad_zombie_run8  =[ $run8,  ad_zombie_run9 ] {ad_ai_run(4);};
	QCPP_STATE(41.0f, G->ad_zombie_run9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(548881, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:107
void ad_zombie_run9 ()
{
	QCPP_ENTERF(12849, 3);
	// void() ad_zombie_run9  =[ $run9,  ad_zombie_run10] {ad_monster_footstep(ad_FALSE); ad_ai_run(2);};
	QCPP_STATE(42.0f, G->ad_zombie_run10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(548885, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548887, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:108
void ad_zombie_run10 ()
{
	QCPP_ENTERF(12850, 3);
	// void() ad_zombie_run10  =[ $run10,  ad_zombie_run11] {ad_ai_run(0);};
	QCPP_STATE(43.0f, G->ad_zombie_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548891, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:109
void ad_zombie_run11 ()
{
	QCPP_ENTERF(12851, 3);
	// void() ad_zombie_run11  =[ $run11,  ad_zombie_run12] {ad_ai_run(0);};
	QCPP_STATE(44.0f, G->ad_zombie_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548895, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:110
void ad_zombie_run12 ()
{
	QCPP_ENTERF(12852, 3);
	// void() ad_zombie_run12  =[ $run12,  ad_zombie_run13] {ad_ai_run(0);};
	QCPP_STATE(45.0f, G->ad_zombie_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(548899, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:111
void ad_zombie_run13 ()
{
	QCPP_ENTERF(12853, 3);
	// void() ad_zombie_run13  =[ $run13,  ad_zombie_run14] {ad_ai_run(2);};
	QCPP_STATE(46.0f, G->ad_zombie_run14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(548903, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:112
void ad_zombie_run14 ()
{
	QCPP_ENTERF(12854, 3);
	// void() ad_zombie_run14  =[ $run14,  ad_zombie_run15] {ad_ai_run(4);};
	QCPP_STATE(47.0f, G->ad_zombie_run15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(548907, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:113
void ad_zombie_run15 ()
{
	QCPP_ENTERF(12855, 3);
	// void() ad_zombie_run15  =[ $run15,  ad_zombie_run16] {ad_ai_run(6);};
	QCPP_STATE(48.0f, G->ad_zombie_run16);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(548911, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:114
void ad_zombie_run16 ()
{
	QCPP_ENTERF(12856, 3);
	// void() ad_zombie_run16  =[ $run16,  ad_zombie_run17] {ad_ai_run(7);};
	QCPP_STATE(49.0f, G->ad_zombie_run17);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(548915, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:115
void ad_zombie_run17 ()
{
	QCPP_ENTERF(12857, 3);
	// void() ad_zombie_run17  =[ $run17,  ad_zombie_run18] {ad_monster_footstep(ad_FALSE); ad_ai_run(3);};
	QCPP_STATE(50.0f, G->ad_zombie_run18);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(548919, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548921, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:116
void ad_zombie_run18 ()
{
	QCPP_ENTERF(12858, 3);
	// void() ad_zombie_run18  =[ $run18,  ad_zombie_run1 ] {ad_zombie_sound(3); ad_ai_run(8); };
	QCPP_STATE(51.0f, G->ad_zombie_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(548925, 1, qct::ad_zombie_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(548927, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:122
void ad_ZombieThrowFlesh (glm::vec3 ad_st)
{
	QCPP_ENTERF(12859, 3);
	float t2;
	glm::vec3 ad_org, ad_dir, ad_ang, ad_avel, v0;
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_st);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_st);
	// if ( ad_query_configflag(ad_SVR_ZAWARE) || self.ad_no_zaware ) {
	t2 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	if (t2 || E(G->self)->ad_no_zaware)
	{
		// ad_dir = normalize(self.enemy.origin - ad_org);
		ad_dir = qbi::normalize(E(E(G->self)->enemy)->origin - ad_org);
		// ad_dir = ad_dir * ad_SPEED_ZOMBFLESH;
		ad_dir = ad_dir * G->ad_CT_REFLECTLIGHT;
		// ad_dir_z = ad_ELEV_ZAXIS;
		ad_dir.z = G->MAX_CHARMER_DISTANCE_;
		// else {
		// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	}
	else
	{
		QSETF(G->self, fld::ad_attack_speed, 548956, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
		// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, ad_org, self.enemy.origin, self.ad_attack_speed);
		F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, ad_org, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
		QSETF(G->self, fld::ad_attack_elev, 548964, F(OFS_RETURN));
		// ad_ang = vectoangles(self.enemy.origin - ad_org);
		ad_ang = QBUILTINV(qb::vectoangles, E(E(G->self)->enemy)->origin - ad_org);
		// ad_ang_x = -self.ad_attack_elev;
		ad_ang.x = 0.0f - E(G->self)->ad_attack_elev;
		// makevectors (ad_ang);
		QBUILTIN(qb::makevectors, ad_ang);
		// ad_dir = v_forward * self.ad_attack_speed;
		ad_dir = G->v_forward * E(G->self)->ad_attack_speed;
		// ad_avel = ad_vecrand(100,200,ad_FALSE);
	}
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_FLESH);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_FLESH);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:152
void ad_zombie_atta1 ()
{
	QCPP_ENTERF(12860, 2);
	// void() ad_zombie_atta1  =[ $atta1,  ad_zombie_atta2 ] {ad_ai_face();};
	QCPP_STATE(52.0f, G->ad_zombie_atta2);
	QCPP_CALL(548989, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:153
void ad_zombie_atta2 ()
{
	QCPP_ENTERF(12861, 2);
	// void() ad_zombie_atta2  =[ $atta2,  ad_zombie_atta3 ] {ad_ai_face();};
	QCPP_STATE(53.0f, G->ad_zombie_atta3);
	QCPP_CALL(548992, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:154
void ad_zombie_atta3 ()
{
	QCPP_ENTERF(12862, 2);
	// void() ad_zombie_atta3  =[ $atta3,  ad_zombie_atta4 ] {ad_ai_face();};
	QCPP_STATE(54.0f, G->ad_zombie_atta4);
	QCPP_CALL(548995, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:155
void ad_zombie_atta4 ()
{
	QCPP_ENTERF(12863, 2);
	// void() ad_zombie_atta4  =[ $atta4,  ad_zombie_atta5 ] {ad_ai_face();};
	QCPP_STATE(55.0f, G->ad_zombie_atta5);
	QCPP_CALL(548998, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:156
void ad_zombie_atta5 ()
{
	QCPP_ENTERF(12864, 2);
	// void() ad_zombie_atta5  =[ $atta5,  ad_zombie_atta6 ] {ad_ai_face();};
	QCPP_STATE(56.0f, G->ad_zombie_atta6);
	QCPP_CALL(549001, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:157
void ad_zombie_atta6 ()
{
	QCPP_ENTERF(12865, 2);
	// void() ad_zombie_atta6  =[ $atta6,  ad_zombie_atta7 ] {ad_ai_face();};
	QCPP_STATE(57.0f, G->ad_zombie_atta7);
	QCPP_CALL(549004, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:158
void ad_zombie_atta7 ()
{
	QCPP_ENTERF(12866, 2);
	// void() ad_zombie_atta7  =[ $atta7,  ad_zombie_atta8 ] {ad_ai_face();};
	QCPP_STATE(58.0f, G->ad_zombie_atta8);
	QCPP_CALL(549007, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:159
void ad_zombie_atta8 ()
{
	QCPP_ENTERF(12867, 2);
	// void() ad_zombie_atta8  =[ $atta8,  ad_zombie_atta9 ] {ad_ai_face();};
	QCPP_STATE(59.0f, G->ad_zombie_atta9);
	QCPP_CALL(549010, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:160
void ad_zombie_atta9 ()
{
	QCPP_ENTERF(12868, 2);
	// void() ad_zombie_atta9  =[ $atta9,  ad_zombie_atta10 ] {ad_ai_face();};
	QCPP_STATE(60.0f, G->ad_zombie_atta10);
	QCPP_CALL(549013, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:161
void ad_zombie_atta10 ()
{
	QCPP_ENTERF(12869, 2);
	// void() ad_zombie_atta10 =[ $atta10, ad_zombie_atta11 ] {ad_ai_face();
	QCPP_STATE(61.0f, G->ad_zombie_atta11);
	qc::ad_ai_face();
	// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	QSETF(G->self, fld::ad_attack_speed, 549019, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 549027, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:164
void ad_zombie_atta11 ()
{
	QCPP_ENTERF(12870, 2);
	// void() ad_zombie_atta11 =[ $atta11, ad_zombie_atta12 ] {ad_ai_face();
	QCPP_STATE(62.0f, G->ad_zombie_atta12);
	qc::ad_ai_face();
	// self.ad_attack_speed = ad_SPEED_ZOMBFLESH + (ad_skill * ad_SPEED_ZOMBIESKILL);
	QSETF(G->self, fld::ad_attack_speed, 549034, G->ad_CT_REFLECTLIGHT + (G->ad_skill * G->IID_ROCKETS_));
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 549042, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:167
void ad_zombie_atta12 ()
{
	QCPP_ENTERF(12871, 4);
	bool t0;
	// void() ad_zombie_atta12 =[ $atta12, ad_zombie_atta13 ] {
	QCPP_STATE(63.0f, G->ad_zombie_atta13);
	// if (VR_AimCone_Wait(ad_zombie_atta12, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_zombie_atta12, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_ZombieThrowFlesh('8 12 28');};
	qc::ad_ZombieThrowFlesh(glm::vec3(8.0f, 12.0f, 28.0f));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:171
void ad_zombie_atta13 ()
{
	QCPP_ENTERF(12872, 2);
	// void() ad_zombie_atta13 =[ $atta13, ad_zombie_run1 ] {};
	QCPP_STATE(64.0f, G->ad_zombie_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:174
void ad_zombie_attb1 ()
{
	QCPP_ENTERF(12873, 2);
	// void() ad_zombie_attb1  =[ $attb1,  ad_zombie_attb2 ] {ad_ai_face();};
	QCPP_STATE(65.0f, G->ad_zombie_attb2);
	QCPP_CALL(549059, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:175
void ad_zombie_attb2 ()
{
	QCPP_ENTERF(12874, 2);
	// void() ad_zombie_attb2  =[ $attb2,  ad_zombie_attb3 ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_zombie_attb3);
	QCPP_CALL(549062, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:176
void ad_zombie_attb3 ()
{
	QCPP_ENTERF(12875, 2);
	// void() ad_zombie_attb3  =[ $attb3,  ad_zombie_attb4 ] {ad_ai_face();};
	QCPP_STATE(67.0f, G->ad_zombie_attb4);
	QCPP_CALL(549065, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:177
void ad_zombie_attb4 ()
{
	QCPP_ENTERF(12876, 2);
	// void() ad_zombie_attb4  =[ $attb4,  ad_zombie_attb5 ] {ad_ai_face();};
	QCPP_STATE(68.0f, G->ad_zombie_attb5);
	QCPP_CALL(549068, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:178
void ad_zombie_attb5 ()
{
	QCPP_ENTERF(12877, 2);
	// void() ad_zombie_attb5  =[ $attb5,  ad_zombie_attb6 ] {ad_ai_face();};
	QCPP_STATE(69.0f, G->ad_zombie_attb6);
	QCPP_CALL(549071, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:179
void ad_zombie_attb6 ()
{
	QCPP_ENTERF(12878, 2);
	// void() ad_zombie_attb6  =[ $attb6,  ad_zombie_attb7 ] {ad_ai_face();};
	QCPP_STATE(70.0f, G->ad_zombie_attb7);
	QCPP_CALL(549074, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:180
void ad_zombie_attb7 ()
{
	QCPP_ENTERF(12879, 2);
	// void() ad_zombie_attb7  =[ $attb7,  ad_zombie_attb8 ] {ad_ai_face();};
	QCPP_STATE(71.0f, G->ad_zombie_attb8);
	QCPP_CALL(549077, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:181
void ad_zombie_attb8 ()
{
	QCPP_ENTERF(12880, 2);
	// void() ad_zombie_attb8  =[ $attb8,  ad_zombie_attb9 ] {ad_ai_face();};
	QCPP_STATE(72.0f, G->ad_zombie_attb9);
	QCPP_CALL(549080, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:182
void ad_zombie_attb9 ()
{
	QCPP_ENTERF(12881, 2);
	// void() ad_zombie_attb9  =[ $attb9,  ad_zombie_attb10 ] {ad_ai_face();};
	QCPP_STATE(73.0f, G->ad_zombie_attb10);
	QCPP_CALL(549083, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:183
void ad_zombie_attb10 ()
{
	QCPP_ENTERF(12882, 2);
	// void() ad_zombie_attb10 =[ $attb10, ad_zombie_attb11 ] {ad_ai_face();};
	QCPP_STATE(74.0f, G->ad_zombie_attb11);
	QCPP_CALL(549086, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:184
void ad_zombie_attb11 ()
{
	QCPP_ENTERF(12883, 2);
	// void() ad_zombie_attb11 =[ $attb11, ad_zombie_attb12 ] {ad_ai_face();
	QCPP_STATE(75.0f, G->ad_zombie_attb12);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	QSETF(G->self, fld::ad_attack_elev, 549096, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:186
void ad_zombie_attb12 ()
{
	QCPP_ENTERF(12884, 2);
	// void() ad_zombie_attb12 =[ $attb12, ad_zombie_attb13 ] {ad_ai_face();
	QCPP_STATE(76.0f, G->ad_zombie_attb13);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	QSETF(G->self, fld::ad_attack_elev, 549107, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:188
void ad_zombie_attb13 ()
{
	QCPP_ENTERF(12885, 4);
	bool t0;
	// void() ad_zombie_attb13 =[ $attb13, ad_zombie_attb14 ] {
	QCPP_STATE(77.0f, G->ad_zombie_attb14);
	// if (VR_AimCone_Wait(ad_zombie_attb13, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_zombie_attb13, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_ZombieThrowFlesh('6 -6 26');};
	qc::ad_ZombieThrowFlesh(glm::vec3(6.0f, -6.0f, 26.0f));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:192
void ad_zombie_attb14 ()
{
	QCPP_ENTERF(12886, 2);
	// void() ad_zombie_attb14 =[ $attb13, ad_zombie_run1 ] {};
	QCPP_STATE(77.0f, G->ad_zombie_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:195
void ad_zombie_attc1 ()
{
	QCPP_ENTERF(12887, 2);
	// void() ad_zombie_attc1  =[ $attc1,  ad_zombie_attc2 ] {ad_ai_face();};
	QCPP_STATE(79.0f, G->ad_zombie_attc2);
	QCPP_CALL(549124, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:196
void ad_zombie_attc2 ()
{
	QCPP_ENTERF(12888, 2);
	// void() ad_zombie_attc2  =[ $attc2,  ad_zombie_attc3 ] {ad_ai_face();};
	QCPP_STATE(80.0f, G->ad_zombie_attc3);
	QCPP_CALL(549127, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:197
void ad_zombie_attc3 ()
{
	QCPP_ENTERF(12889, 2);
	// void() ad_zombie_attc3  =[ $attc3,  ad_zombie_attc4 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_zombie_attc4);
	QCPP_CALL(549130, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:198
void ad_zombie_attc4 ()
{
	QCPP_ENTERF(12890, 2);
	// void() ad_zombie_attc4  =[ $attc4,  ad_zombie_attc5 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_zombie_attc5);
	QCPP_CALL(549133, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:199
void ad_zombie_attc5 ()
{
	QCPP_ENTERF(12891, 2);
	// void() ad_zombie_attc5  =[ $attc5,  ad_zombie_attc6 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_zombie_attc6);
	QCPP_CALL(549136, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:200
void ad_zombie_attc6 ()
{
	QCPP_ENTERF(12892, 2);
	// void() ad_zombie_attc6  =[ $attc6,  ad_zombie_attc7 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_zombie_attc7);
	QCPP_CALL(549139, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:201
void ad_zombie_attc7 ()
{
	QCPP_ENTERF(12893, 2);
	// void() ad_zombie_attc7  =[ $attc7,  ad_zombie_attc8 ] {ad_ai_face();};
	QCPP_STATE(85.0f, G->ad_zombie_attc8);
	QCPP_CALL(549142, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:202
void ad_zombie_attc8 ()
{
	QCPP_ENTERF(12894, 2);
	// void() ad_zombie_attc8  =[ $attc8,  ad_zombie_attc9 ] {ad_ai_face();};
	QCPP_STATE(86.0f, G->ad_zombie_attc9);
	QCPP_CALL(549145, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:203
void ad_zombie_attc9 ()
{
	QCPP_ENTERF(12895, 2);
	// void() ad_zombie_attc9  =[ $attc9,  ad_zombie_attc10 ] {ad_ai_face();
	QCPP_STATE(87.0f, G->ad_zombie_attc10);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	QSETF(G->self, fld::ad_attack_elev, 549155, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:205
void ad_zombie_attc10 ()
{
	QCPP_ENTERF(12896, 2);
	// void() ad_zombie_attc10 =[ $attc10, ad_zombie_attc11 ] {ad_ai_face();
	QCPP_STATE(88.0f, G->ad_zombie_attc11);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_ZOMBFLESH); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->ad_CT_REFLECTLIGHT);
	QSETF(G->self, fld::ad_attack_elev, 549166, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:207
void ad_zombie_attc11 ()
{
	QCPP_ENTERF(12897, 4);
	bool t0;
	// void() ad_zombie_attc11 =[ $attc11, ad_zombie_attc12 ] {
	QCPP_STATE(89.0f, G->ad_zombie_attc12);
	// if (VR_AimCone_Wait(ad_zombie_attc11, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_zombie_attc11, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_ZombieThrowFlesh('18 13 24');};
	qc::ad_ZombieThrowFlesh(glm::vec3(18.0f, 13.0f, 24.0f));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:211
void ad_zombie_attc12 ()
{
	QCPP_ENTERF(12898, 2);
	// void() ad_zombie_attc12 =[ $attc12, ad_zombie_run1  ] {};
	QCPP_STATE(90.0f, G->ad_zombie_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:215
void ad_zombie_missile ()
{
	QCPP_ENTERF(12899, 3);
	// self.lip = self.ad_meleeattack;
	QSETF(G->self, fld::lip, 549183, E(G->self)->ad_meleeattack);
	// while (self.lip == self.ad_meleeattack) {
	for (;;)
	{
		QCPP_LOOP(4);
		if (!(E(G->self)->lip == E(G->self)->ad_meleeattack)) break;
		// self.lip = rint(random()*3);
		F(OFS_RETURN) = qbi::rint(qbi::random() * 3.0f);
		QSETF(G->self, fld::lip, 549192, F(OFS_RETURN));
	}
	// }
	// self.ad_meleeattack = self.lip;
	QSETF(G->self, fld::ad_meleeattack, 549196, E(G->self)->lip);
	// if (self.ad_meleeattack == 1) ad_zombie_atta1 ();
	if (E(G->self)->ad_meleeattack == 1.0f)
	{
		qc::ad_zombie_atta1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_meleeattack == 2) ad_zombie_attb1 ();
	if (E(G->self)->ad_meleeattack == 2.0f)
	{
		qc::ad_zombie_attb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_zombie_attc1 ();
	qc::ad_zombie_attc1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:231
void ad_zombie_paina1 ()
{
	QCPP_ENTERF(12900, 3);
	// void() ad_zombie_paina1 =[ $paina1, ad_zombie_paina2 ] {ad_zombie_sound(4);};
	QCPP_STATE(91.0f, G->ad_zombie_paina2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(549212, 1, qct::ad_zombie_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:232
void ad_zombie_paina2 ()
{
	QCPP_ENTERF(12901, 3);
	// void() ad_zombie_paina2 =[ $paina2, ad_zombie_paina3 ] {ad_ai_painforward(3);};
	QCPP_STATE(92.0f, G->ad_zombie_paina3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549216, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:233
void ad_zombie_paina3 ()
{
	QCPP_ENTERF(12902, 3);
	// void() ad_zombie_paina3 =[ $paina3, ad_zombie_paina4 ] {ad_ai_painforward(1);};
	QCPP_STATE(93.0f, G->ad_zombie_paina4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549220, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:234
void ad_zombie_paina4 ()
{
	QCPP_ENTERF(12903, 3);
	// void() ad_zombie_paina4 =[ $paina4, ad_zombie_paina5 ] {ad_ai_pain(1);};
	QCPP_STATE(94.0f, G->ad_zombie_paina5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549224, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:235
void ad_zombie_paina5 ()
{
	QCPP_ENTERF(12904, 3);
	// void() ad_zombie_paina5 =[ $paina5, ad_zombie_paina6 ] {ad_ai_pain(3);};
	QCPP_STATE(95.0f, G->ad_zombie_paina6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549228, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:236
void ad_zombie_paina6 ()
{
	QCPP_ENTERF(12905, 3);
	// void() ad_zombie_paina6 =[ $paina6, ad_zombie_paina7 ] {ad_ai_pain(1);};
	QCPP_STATE(96.0f, G->ad_zombie_paina7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549232, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:237
void ad_zombie_paina7 ()
{
	QCPP_ENTERF(12906, 2);
	// void() ad_zombie_paina7 =[ $paina7, ad_zombie_paina8 ] {};
	QCPP_STATE(97.0f, G->ad_zombie_paina8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:238
void ad_zombie_paina8 ()
{
	QCPP_ENTERF(12907, 2);
	// void() ad_zombie_paina8 =[ $paina8, ad_zombie_paina9 ] {};
	QCPP_STATE(98.0f, G->ad_zombie_paina9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:239
void ad_zombie_paina9 ()
{
	QCPP_ENTERF(12908, 2);
	// void() ad_zombie_paina9 =[ $paina9, ad_zombie_paina10 ] {};
	QCPP_STATE(99.0f, G->ad_zombie_paina10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:240
void ad_zombie_paina10 ()
{
	QCPP_ENTERF(12909, 2);
	// void() ad_zombie_paina10 =[ $paina10, ad_zombie_paina11 ] {};
	QCPP_STATE(100.0f, G->ad_zombie_paina11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:241
void ad_zombie_paina11 ()
{
	QCPP_ENTERF(12910, 2);
	// void() ad_zombie_paina11 =[ $paina11, ad_zombie_paina12 ] {};
	QCPP_STATE(101.0f, G->ad_zombie_paina12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:242
void ad_zombie_paina12 ()
{
	QCPP_ENTERF(12911, 2);
	// void() ad_zombie_paina12 =[ $paina12, ad_zombie_run1  ] {};
	QCPP_STATE(102.0f, G->ad_zombie_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:245
void ad_zombie_painc1 ()
{
	QCPP_ENTERF(12912, 3);
	// void() ad_zombie_painc1 =[ $painc1, ad_zombie_painc2 ] {ad_zombie_sound(4);};
	QCPP_STATE(131.0f, G->ad_zombie_painc2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(549248, 1, qct::ad_zombie_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:246
void ad_zombie_painc2 ()
{
	QCPP_ENTERF(12913, 2);
	// void() ad_zombie_painc2 =[ $painc2, ad_zombie_painc3 ] {};
	QCPP_STATE(132.0f, G->ad_zombie_painc3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:247
void ad_zombie_painc3 ()
{
	QCPP_ENTERF(12914, 3);
	// void() ad_zombie_painc3 =[ $painc3, ad_zombie_painc4 ] {ad_ai_pain(3);};
	QCPP_STATE(133.0f, G->ad_zombie_painc4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549254, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:248
void ad_zombie_painc4 ()
{
	QCPP_ENTERF(12915, 3);
	// void() ad_zombie_painc4 =[ $painc4, ad_zombie_painc5 ] {ad_ai_pain(1);};
	QCPP_STATE(134.0f, G->ad_zombie_painc5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549258, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:249
void ad_zombie_painc5 ()
{
	QCPP_ENTERF(12916, 2);
	// void() ad_zombie_painc5 =[ $painc5, ad_zombie_painc6 ] {};
	QCPP_STATE(135.0f, G->ad_zombie_painc6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:250
void ad_zombie_painc6 ()
{
	QCPP_ENTERF(12917, 2);
	// void() ad_zombie_painc6 =[ $painc6, ad_zombie_painc7 ] {};
	QCPP_STATE(136.0f, G->ad_zombie_painc7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:251
void ad_zombie_painc7 ()
{
	QCPP_ENTERF(12918, 2);
	// void() ad_zombie_painc7 =[ $painc7, ad_zombie_painc8 ] {};
	QCPP_STATE(137.0f, G->ad_zombie_painc8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:252
void ad_zombie_painc8 ()
{
	QCPP_ENTERF(12919, 2);
	// void() ad_zombie_painc8 =[ $painc8, ad_zombie_painc9 ] {};
	QCPP_STATE(138.0f, G->ad_zombie_painc9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:253
void ad_zombie_painc9 ()
{
	QCPP_ENTERF(12920, 2);
	// void() ad_zombie_painc9 =[ $painc9, ad_zombie_painc10 ] {};
	QCPP_STATE(139.0f, G->ad_zombie_painc10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:254
void ad_zombie_painc10 ()
{
	QCPP_ENTERF(12921, 2);
	// void() ad_zombie_painc10 =[ $painc10, ad_zombie_painc11 ] {};
	QCPP_STATE(140.0f, G->ad_zombie_painc11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:255
void ad_zombie_painc11 ()
{
	QCPP_ENTERF(12922, 3);
	// void() ad_zombie_painc11 =[ $painc11, ad_zombie_painc12 ] {ad_ai_painforward(1);};
	QCPP_STATE(141.0f, G->ad_zombie_painc12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549274, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:256
void ad_zombie_painc12 ()
{
	QCPP_ENTERF(12923, 3);
	// void() ad_zombie_painc12 =[ $painc12, ad_zombie_painc13 ] {ad_ai_painforward(1);};
	QCPP_STATE(142.0f, G->ad_zombie_painc13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549278, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:257
void ad_zombie_painc13 ()
{
	QCPP_ENTERF(12924, 2);
	// void() ad_zombie_painc13 =[ $painc13, ad_zombie_painc14 ] {};
	QCPP_STATE(143.0f, G->ad_zombie_painc14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:258
void ad_zombie_painc14 ()
{
	QCPP_ENTERF(12925, 2);
	// void() ad_zombie_painc14 =[ $painc14, ad_zombie_painc15 ] {};
	QCPP_STATE(144.0f, G->ad_zombie_painc15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:259
void ad_zombie_painc15 ()
{
	QCPP_ENTERF(12926, 2);
	// void() ad_zombie_painc15 =[ $painc15, ad_zombie_painc16 ] {};
	QCPP_STATE(145.0f, G->ad_zombie_painc16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:260
void ad_zombie_painc16 ()
{
	QCPP_ENTERF(12927, 2);
	// void() ad_zombie_painc16 =[ $painc16, ad_zombie_painc17 ] {};
	QCPP_STATE(146.0f, G->ad_zombie_painc17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:261
void ad_zombie_painc17 ()
{
	QCPP_ENTERF(12928, 2);
	// void() ad_zombie_painc17 =[ $painc17, ad_zombie_painc18 ] {};
	QCPP_STATE(147.0f, G->ad_zombie_painc18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:262
void ad_zombie_painc18 ()
{
	QCPP_ENTERF(12929, 2);
	// void() ad_zombie_painc18 =[ $painc18, ad_zombie_run1 ] {};
	QCPP_STATE(148.0f, G->ad_zombie_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:265
void ad_zombie_paind1 ()
{
	QCPP_ENTERF(12930, 3);
	// void() ad_zombie_paind1 =[ $paind1, ad_zombie_paind2 ] {ad_zombie_sound(4);};
	QCPP_STATE(149.0f, G->ad_zombie_paind2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(549294, 1, qct::ad_zombie_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:266
void ad_zombie_paind2 ()
{
	QCPP_ENTERF(12931, 2);
	// void() ad_zombie_paind2 =[ $paind2, ad_zombie_paind3 ] {};
	QCPP_STATE(150.0f, G->ad_zombie_paind3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:267
void ad_zombie_paind3 ()
{
	QCPP_ENTERF(12932, 2);
	// void() ad_zombie_paind3 =[ $paind3, ad_zombie_paind4 ] {};
	QCPP_STATE(151.0f, G->ad_zombie_paind4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:268
void ad_zombie_paind4 ()
{
	QCPP_ENTERF(12933, 2);
	// void() ad_zombie_paind4 =[ $paind4, ad_zombie_paind5 ] {};
	QCPP_STATE(152.0f, G->ad_zombie_paind5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:269
void ad_zombie_paind5 ()
{
	QCPP_ENTERF(12934, 2);
	// void() ad_zombie_paind5 =[ $paind5, ad_zombie_paind6 ] {};
	QCPP_STATE(153.0f, G->ad_zombie_paind6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:270
void ad_zombie_paind6 ()
{
	QCPP_ENTERF(12935, 2);
	// void() ad_zombie_paind6 =[ $paind6, ad_zombie_paind7 ] {};
	QCPP_STATE(154.0f, G->ad_zombie_paind7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:271
void ad_zombie_paind7 ()
{
	QCPP_ENTERF(12936, 2);
	// void() ad_zombie_paind7 =[ $paind7, ad_zombie_paind8 ] {};
	QCPP_STATE(155.0f, G->ad_zombie_paind8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:272
void ad_zombie_paind8 ()
{
	QCPP_ENTERF(12937, 2);
	// void() ad_zombie_paind8 =[ $paind8, ad_zombie_paind9 ] {};
	QCPP_STATE(156.0f, G->ad_zombie_paind9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:273
void ad_zombie_paind9 ()
{
	QCPP_ENTERF(12938, 3);
	// void() ad_zombie_paind9 =[ $paind9, ad_zombie_paind10 ] {ad_ai_pain(1);};
	QCPP_STATE(157.0f, G->ad_zombie_paind10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549312, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:274
void ad_zombie_paind10 ()
{
	QCPP_ENTERF(12939, 2);
	// void() ad_zombie_paind10 =[ $paind10, ad_zombie_paind11 ] {};
	QCPP_STATE(158.0f, G->ad_zombie_paind11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:275
void ad_zombie_paind11 ()
{
	QCPP_ENTERF(12940, 2);
	// void() ad_zombie_paind11 =[ $paind11, ad_zombie_paind12 ] {};
	QCPP_STATE(159.0f, G->ad_zombie_paind12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:276
void ad_zombie_paind12 ()
{
	QCPP_ENTERF(12941, 2);
	// void() ad_zombie_paind12 =[ $paind12, ad_zombie_paind13 ] {};
	QCPP_STATE(160.0f, G->ad_zombie_paind13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:277
void ad_zombie_paind13 ()
{
	QCPP_ENTERF(12942, 2);
	// void() ad_zombie_paind13 =[ $paind13, ad_zombie_run1 ] {};
	QCPP_STATE(161.0f, G->ad_zombie_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:282
void ad_zombie_painb1 ()
{
	QCPP_ENTERF(12943, 4);
	// void() ad_zombie_painb1 =[ $painb1, ad_zombie_painb2 ] {self.ad_inpain = 2;};
	QCPP_STATE(103.0f, G->ad_zombie_painb2);
	QSETF(G->self, fld::ad_inpain, 549323, 2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:283
void ad_zombie_painb2 ()
{
	QCPP_ENTERF(12944, 3);
	// void() ad_zombie_painb2 =[ $painb2, ad_zombie_painb3 ] {ad_ai_pain(2);};
	QCPP_STATE(104.0f, G->ad_zombie_painb3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549328, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:284
void ad_zombie_painb3 ()
{
	QCPP_ENTERF(12945, 3);
	// void() ad_zombie_painb3 =[ $painb3, ad_zombie_painb4 ] {ad_ai_pain(8);};
	QCPP_STATE(105.0f, G->ad_zombie_painb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(549332, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:285
void ad_zombie_painb4 ()
{
	QCPP_ENTERF(12946, 3);
	// void() ad_zombie_painb4 =[ $painb4, ad_zombie_painb5 ] {ad_ai_pain(6);};
	QCPP_STATE(106.0f, G->ad_zombie_painb5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(549336, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:286
void ad_zombie_painb5 ()
{
	QCPP_ENTERF(12947, 3);
	// void() ad_zombie_painb5 =[ $painb5, ad_zombie_painb6 ] {ad_ai_pain(2);};
	QCPP_STATE(107.0f, G->ad_zombie_painb6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549340, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:287
void ad_zombie_painb6 ()
{
	QCPP_ENTERF(12948, 2);
	// void() ad_zombie_painb6 =[ $painb6, ad_zombie_painb7 ] {};
	QCPP_STATE(108.0f, G->ad_zombie_painb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:288
void ad_zombie_painb7 ()
{
	QCPP_ENTERF(12949, 3);
	// void() ad_zombie_painb7 =[ $painb7, ad_zombie_painb8 ] {ad_zombie_sound(5);};
	QCPP_STATE(109.0f, G->ad_zombie_painb8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549346, 1, qct::ad_zombie_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:289
void ad_zombie_painb8 ()
{
	QCPP_ENTERF(12950, 4);
	// void() ad_zombie_painb8 =[ $painb8, ad_zombie_painb9 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(110.0f, G->ad_zombie_painb9);
	QSETF(G->self, fld::solid, 549349, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:290
void ad_zombie_painb9 ()
{
	QCPP_ENTERF(12951, 3);
	// void() ad_zombie_painb9 =[ $painb9, ad_zombie_painb9 ] {
	QCPP_STATE(111.0f, G->ad_zombie_painb9);
	// ad_zombie_onground(ad_MONAI_ZOMBIEUPB);};
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	QCPP_CALL(549354, 1, qct::ad_zombie_onground);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:294
void ad_zombie_painb10 ()
{
	QCPP_ENTERF(12952, 2);
	// void() ad_zombie_painb10 =[ $painb10, ad_zombie_painb11 ] {};
	QCPP_STATE(112.0f, G->ad_zombie_painb11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:295
void ad_zombie_painb11 ()
{
	QCPP_ENTERF(12953, 2);
	// void() ad_zombie_painb11 =[ $painb11, ad_zombie_painb12 ] {};
	QCPP_STATE(113.0f, G->ad_zombie_painb12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:296
void ad_zombie_painb12 ()
{
	QCPP_ENTERF(12954, 2);
	// void() ad_zombie_painb12 =[ $painb12, ad_zombie_painb13 ] {};
	QCPP_STATE(114.0f, G->ad_zombie_painb13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:297
void ad_zombie_painb13 ()
{
	QCPP_ENTERF(12955, 2);
	// void() ad_zombie_painb13 =[ $painb13, ad_zombie_painb14 ] {};
	QCPP_STATE(115.0f, G->ad_zombie_painb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:298
void ad_zombie_painb14 ()
{
	QCPP_ENTERF(12956, 2);
	// void() ad_zombie_painb14 =[ $painb14, ad_zombie_painb15 ] {};
	QCPP_STATE(116.0f, G->ad_zombie_painb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:299
void ad_zombie_painb15 ()
{
	QCPP_ENTERF(12957, 2);
	// void() ad_zombie_painb15 =[ $painb15, ad_zombie_painb16 ] {};
	QCPP_STATE(117.0f, G->ad_zombie_painb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:300
void ad_zombie_painb16 ()
{
	QCPP_ENTERF(12958, 2);
	// void() ad_zombie_painb16 =[ $painb16, ad_zombie_painb17 ] {};
	QCPP_STATE(118.0f, G->ad_zombie_painb17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:301
void ad_zombie_painb17 ()
{
	QCPP_ENTERF(12959, 2);
	// void() ad_zombie_painb17 =[ $painb17, ad_zombie_painb18 ] {};
	QCPP_STATE(119.0f, G->ad_zombie_painb18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:302
void ad_zombie_painb18 ()
{
	QCPP_ENTERF(12960, 2);
	// void() ad_zombie_painb18 =[ $painb18, ad_zombie_painb19 ] {};
	QCPP_STATE(120.0f, G->ad_zombie_painb19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:303
void ad_zombie_painb19 ()
{
	QCPP_ENTERF(12961, 2);
	// void() ad_zombie_painb19 =[ $painb19, ad_zombie_painb20 ] {};
	QCPP_STATE(121.0f, G->ad_zombie_painb20);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:304
void ad_zombie_painb20 ()
{
	QCPP_ENTERF(12962, 2);
	// void() ad_zombie_painb20 =[ $painb20, ad_zombie_painb21 ] {};
	QCPP_STATE(122.0f, G->ad_zombie_painb21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:305
void ad_zombie_painb21 ()
{
	QCPP_ENTERF(12963, 2);
	// void() ad_zombie_painb21 =[ $painb21, ad_zombie_painb22 ] {};
	QCPP_STATE(123.0f, G->ad_zombie_painb22);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:306
void ad_zombie_painb22 ()
{
	QCPP_ENTERF(12964, 2);
	// void() ad_zombie_painb22 =[ $painb22, ad_zombie_painb23 ] {};
	QCPP_STATE(124.0f, G->ad_zombie_painb23);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:307
void ad_zombie_painb23 ()
{
	QCPP_ENTERF(12965, 2);
	// void() ad_zombie_painb23 =[ $painb23, ad_zombie_painb24 ] {};
	QCPP_STATE(125.0f, G->ad_zombie_painb24);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:308
void ad_zombie_painb24 ()
{
	QCPP_ENTERF(12966, 2);
	// void() ad_zombie_painb24 =[ $painb24, ad_zombie_painb25 ] {};
	QCPP_STATE(126.0f, G->ad_zombie_painb25);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:309
void ad_zombie_painb25 ()
{
	QCPP_ENTERF(12967, 3);
	// void() ad_zombie_painb25 =[ $painb25, ad_zombie_painb26 ] {ad_monster_footstep(ad_FALSE); ad_ai_painforward(1);};
	QCPP_STATE(127.0f, G->ad_zombie_painb26);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(549388, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549390, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:310
void ad_zombie_painb26 ()
{
	QCPP_ENTERF(12968, 2);
	// void() ad_zombie_painb26 =[ $painb26, ad_zombie_painb27 ] {};
	QCPP_STATE(128.0f, G->ad_zombie_painb27);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:311
void ad_zombie_painb27 ()
{
	QCPP_ENTERF(12969, 2);
	// void() ad_zombie_painb27 =[ $painb27, ad_zombie_painb28 ] {};
	QCPP_STATE(129.0f, G->ad_zombie_painb28);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:312
void ad_zombie_painb28 ()
{
	QCPP_ENTERF(12970, 5);
	// void() ad_zombie_painb28 =[ $painb28, ad_zombie_run1  ] {
	QCPP_STATE(130.0f, G->ad_zombie_run1);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		QSETF(G->self, fld::spawnflags, 549403, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:321
void ad_zombie_paine1 ()
{
	QCPP_ENTERF(12971, 4);
	// void() ad_zombie_paine1 =[ $paine1, ad_zombie_paine2 ] {self.ad_inpain = 2;};
	QCPP_STATE(162.0f, G->ad_zombie_paine2);
	QSETF(G->self, fld::ad_inpain, 549408, 2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:322
void ad_zombie_paine2 ()
{
	QCPP_ENTERF(12972, 3);
	// void() ad_zombie_paine2 =[ $paine2, ad_zombie_paine3 ] {ad_ai_pain(8);};
	QCPP_STATE(163.0f, G->ad_zombie_paine3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(549413, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:323
void ad_zombie_paine3 ()
{
	QCPP_ENTERF(12973, 3);
	// void() ad_zombie_paine3 =[ $paine3, ad_zombie_paine4 ] {ad_ai_pain(5);};
	QCPP_STATE(164.0f, G->ad_zombie_paine4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549417, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:324
void ad_zombie_paine4 ()
{
	QCPP_ENTERF(12974, 3);
	// void() ad_zombie_paine4 =[ $paine4, ad_zombie_paine5 ] {ad_ai_pain(3);};
	QCPP_STATE(165.0f, G->ad_zombie_paine5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549421, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:325
void ad_zombie_paine5 ()
{
	QCPP_ENTERF(12975, 3);
	// void() ad_zombie_paine5 =[ $paine5, ad_zombie_paine6 ] {ad_ai_pain(1);};
	QCPP_STATE(166.0f, G->ad_zombie_paine6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549425, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:326
void ad_zombie_paine6 ()
{
	QCPP_ENTERF(12976, 3);
	// void() ad_zombie_paine6 =[ $paine6, ad_zombie_paine7 ] {ad_ai_pain(2);};
	QCPP_STATE(167.0f, G->ad_zombie_paine7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549429, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:327
void ad_zombie_paine7 ()
{
	QCPP_ENTERF(12977, 3);
	// void() ad_zombie_paine7 =[ $paine7, ad_zombie_paine8 ] {ad_ai_pain(1);};
	QCPP_STATE(168.0f, G->ad_zombie_paine8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549433, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:328
void ad_zombie_paine8 ()
{
	QCPP_ENTERF(12978, 3);
	// void() ad_zombie_paine8 =[ $paine8, ad_zombie_paine9 ] {ad_ai_pain(1);};
	QCPP_STATE(169.0f, G->ad_zombie_paine9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549437, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:329
void ad_zombie_paine9 ()
{
	QCPP_ENTERF(12979, 3);
	// void() ad_zombie_paine9 =[ $paine9, ad_zombie_paine10 ] {ad_ai_pain(2);};
	QCPP_STATE(170.0f, G->ad_zombie_paine10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(549441, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:330
void ad_zombie_paine10 ()
{
	QCPP_ENTERF(12980, 3);
	// void() ad_zombie_paine10 =[ $paine10, ad_zombie_paine11 ] {ad_zombie_sound(5);};
	QCPP_STATE(171.0f, G->ad_zombie_paine11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549445, 1, qct::ad_zombie_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:331
void ad_zombie_paine11 ()
{
	QCPP_ENTERF(12981, 4);
	// void() ad_zombie_paine11 =[ $paine11, ad_zombie_paine12 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(172.0f, G->ad_zombie_paine12);
	QSETF(G->self, fld::solid, 549448, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:332
void ad_zombie_paine12 ()
{
	QCPP_ENTERF(12982, 3);
	// void() ad_zombie_paine12 =[ $paine12, ad_zombie_paine12 ] {
	QCPP_STATE(173.0f, G->ad_zombie_paine12);
	// ad_zombie_onground(ad_MONAI_ZOMBIEUPE);};
	F(OFS_PARM0) = G->FL_CLIENT_;
	QCPP_CALL(549453, 1, qct::ad_zombie_onground);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:336
void ad_zombie_paine13 ()
{
	QCPP_ENTERF(12983, 2);
	// void() ad_zombie_paine13 =[ $paine13, ad_zombie_paine14 ] {};
	QCPP_STATE(174.0f, G->ad_zombie_paine14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:337
void ad_zombie_paine14 ()
{
	QCPP_ENTERF(12984, 2);
	// void() ad_zombie_paine14 =[ $paine14, ad_zombie_paine15 ] {};
	QCPP_STATE(175.0f, G->ad_zombie_paine15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:338
void ad_zombie_paine15 ()
{
	QCPP_ENTERF(12985, 2);
	// void() ad_zombie_paine15 =[ $paine15, ad_zombie_paine16 ] {};
	QCPP_STATE(176.0f, G->ad_zombie_paine16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:339
void ad_zombie_paine16 ()
{
	QCPP_ENTERF(12986, 2);
	// void() ad_zombie_paine16 =[ $paine16, ad_zombie_paine17 ] {};
	QCPP_STATE(177.0f, G->ad_zombie_paine17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:340
void ad_zombie_paine17 ()
{
	QCPP_ENTERF(12987, 2);
	// void() ad_zombie_paine17 =[ $paine17, ad_zombie_paine18 ] {};
	QCPP_STATE(178.0f, G->ad_zombie_paine18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:341
void ad_zombie_paine18 ()
{
	QCPP_ENTERF(12988, 2);
	// void() ad_zombie_paine18 =[ $paine18, ad_zombie_paine19 ] {};
	QCPP_STATE(179.0f, G->ad_zombie_paine19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:342
void ad_zombie_paine19 ()
{
	QCPP_ENTERF(12989, 2);
	// void() ad_zombie_paine19 =[ $paine19, ad_zombie_paine20 ] {};
	QCPP_STATE(180.0f, G->ad_zombie_paine20);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:343
void ad_zombie_paine20 ()
{
	QCPP_ENTERF(12990, 2);
	// void() ad_zombie_paine20 =[ $paine20, ad_zombie_paine21 ] {};
	QCPP_STATE(181.0f, G->ad_zombie_paine21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:344
void ad_zombie_paine21 ()
{
	QCPP_ENTERF(12991, 2);
	// void() ad_zombie_paine21 =[ $paine21, ad_zombie_paine22 ] {};
	QCPP_STATE(182.0f, G->ad_zombie_paine22);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:345
void ad_zombie_paine22 ()
{
	QCPP_ENTERF(12992, 2);
	// void() ad_zombie_paine22 =[ $paine22, ad_zombie_paine23 ] {};
	QCPP_STATE(183.0f, G->ad_zombie_paine23);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:346
void ad_zombie_paine23 ()
{
	QCPP_ENTERF(12993, 2);
	// void() ad_zombie_paine23 =[ $paine23, ad_zombie_paine24 ] {};
	QCPP_STATE(184.0f, G->ad_zombie_paine24);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:347
void ad_zombie_paine24 ()
{
	QCPP_ENTERF(12994, 3);
	// void() ad_zombie_paine24 =[ $paine24, ad_zombie_paine25 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(185.0f, G->ad_zombie_paine25);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(549479, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:348
void ad_zombie_paine25 ()
{
	QCPP_ENTERF(12995, 3);
	// void() ad_zombie_paine25 =[ $paine25, ad_zombie_paine26 ] {ad_ai_painforward(5);};
	QCPP_STATE(186.0f, G->ad_zombie_paine26);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(549483, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:349
void ad_zombie_paine26 ()
{
	QCPP_ENTERF(12996, 3);
	// void() ad_zombie_paine26 =[ $paine26, ad_zombie_paine27 ] {ad_ai_painforward(3);};
	QCPP_STATE(187.0f, G->ad_zombie_paine27);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(549487, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:350
void ad_zombie_paine27 ()
{
	QCPP_ENTERF(12997, 3);
	// void() ad_zombie_paine27 =[ $paine27, ad_zombie_paine28 ] {ad_ai_painforward(1);};
	QCPP_STATE(188.0f, G->ad_zombie_paine28);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549491, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:351
void ad_zombie_paine28 ()
{
	QCPP_ENTERF(12998, 3);
	// void() ad_zombie_paine28 =[ $paine28, ad_zombie_paine29 ] {ad_ai_pain(1);};
	QCPP_STATE(189.0f, G->ad_zombie_paine29);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549495, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:352
void ad_zombie_paine29 ()
{
	QCPP_ENTERF(12999, 2);
	// void() ad_zombie_paine29 =[ $paine29, ad_zombie_paine30 ] {};
	QCPP_STATE(190.0f, G->ad_zombie_paine30);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:353
void ad_zombie_paine30 ()
{
	QCPP_ENTERF(13000, 5);
	// void() ad_zombie_paine30 =[ $paine30, ad_zombie_run1  ] {
	QCPP_STATE(191.0f, G->ad_zombie_run1);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		QSETF(G->self, fld::spawnflags, 549506, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:368
void ad_zombie_pain (int, int ad_attacker, float ad_take)
{
	QCPP_ENTERF(13001, 3);
	float t0;
	int t1;
	// if (self.deadflag > ad_DEAD_NO) return;
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// self.health = self.max_health;
	t1 = QCPP_ADDRESS(G->self, fld::health, 549515);
	QCPP_STOREP(t1, QI(E(G->self)->max_health));
	// if (self.ad_inpain > 0 && self.ad_axhitme == 2) {
	t0 = E(G->self)->ad_inpain > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_axhitme == 2.0f);
	}
	if (t0 && QF(t1))
	{
		// self.ad_axhitme = 0;    // Reset axe
		QSETF(G->self, fld::ad_axhitme, 549524, 0.0f);
		// self.health = self.ad_gibhealth; // Reset Health
		QSETF(G->self, fld::health, 549527, E(G->self)->ad_gibhealth);
		// ad_Killed (self, ad_attacker);  // Gib time
		qc::ad_Killed(G->self, ad_attacker);
		// return;
		QCPP_LEAVE(); return;
	}
	// else self.ad_axhitme = 0; // Reset axe
	QSETF(G->self, fld::ad_axhitme, 549533, 0.0f);
	// if (ad_take < ad_MONAI_ZOMBIELOW_DAM || self.ad_inpain == 2) return;
	t0 = ad_take < G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	if (!QI(t0))
	{
		t1 = QI(E(G->self)->ad_inpain == 2.0f);
	}
	if (t0 || QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_take > ad_MONAI_ZOMBIEHGH_DAM) {
	if (ad_take > G->SVC_FOUNDSECRET_)
	{
		// ad_zombie_paine1();
		qc::ad_zombie_paine1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.lefty < time && self.ad_inpain == 1) {
	t0 = E(G->self)->lefty < G->time;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_inpain == 1.0f);
	}
	if (t0 && QF(t1))
	{
		// ad_zombie_paine1 ();
		qc::ad_zombie_paine1();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_inpain) return; // Already in minor pain
	if (E(G->self)->ad_inpain != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_inpain = 1;   // Minor pain active
	QSETF(G->self, fld::ad_inpain, 549559, 1.0f);
	// self.lefty = time + 0.5; // Wait for second hit
	QSETF(G->self, fld::lefty, 549562, G->time + 0.5f);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 549565, F(OFS_RETURN));
	// if (self.lip < 0.25) ad_zombie_paina1 ();  // 12 frames (bent over, short)
	if (E(G->self)->lip < 0.25f)
	{
		qc::ad_zombie_paina1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.5) ad_zombie_painb1 (); // 28 frames (9 = on ground)
	if (E(G->self)->lip < 0.5f)
	{
		qc::ad_zombie_painb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.75) ad_zombie_painc1 (); // 18 frames (bent over, long)
	if (E(G->self)->lip < 0.75f)
	{
		qc::ad_zombie_painc1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_zombie_paind1 ();      // 13 frames (slight hit)
	qc::ad_zombie_paind1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:426
void ad_zombie_wakeup ()
{
	QCPP_ENTERF(13002, 5);
	float t0;
	// if (self.ad_gibbed || self.deadflag) return; // Do nothing dead (QVR: or killed whole, beheaded)
	t0 = E(G->self)->ad_gibbed;
	if (t0 || E(G->self)->deadflag)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;    // No more using at this point
	QSETI(G->self, fld::use, 549590, G->ad_SUB_Null);
	// if (!self.enemy) ad_FindTarget();  // If no enemy, look around?
	if (!E(G->self)->enemy)
	{
		qc::ad_FindTarget();
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 549599, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (!ad_walkmove (0, 0))
	t0 = qc::ad_walkmove(0.0f, 0.0f);
	if (!QI(t0))
	{
		// self.ad_inpain = 2;    // On ground
		QSETF(G->self, fld::ad_inpain, 549606, 2.0f);
		// self.nextthink = time + 0.1; // Keep checking
		QSETF(G->self, fld::nextthink, 549609, G->time + 0.100000001f);
		// self.think = self.ad_th_wakeup; // Same function
		QSETI(G->self, fld::think, 549612, E(G->self)->ad_th_wakeup);
		// self.solid = ad_SOLID_NOT;   // No world interaction yet
		QSETF(G->self, fld::solid, 549614, 0.0f);
		// self.count = self.count + 1;
		QSETF(G->self, fld::count, 549618, E(G->self)->count + 1.0f);
		// if (self.count > ad_MONAI_ZOMBGRDBLOCK) {
		if (!(E(G->self)->count > G->VR_GRENSHOT_KNOCK_MIN_)) goto s549650;
		// self.health = self.ad_gibhealth; // Gib time
		QSETF(G->self, fld::health, 549624, E(G->self)->ad_gibhealth);
		// ad_Killed(self, self);    // Register death
		qc::ad_Killed(G->self, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_bodyonflr = "";   // Body is chop proof!
	QSETI(G->self, fld::ad_bodyonflr, 549631, QSTR(53425, ""));
	// self.ad_inpain = 2;    // Animation not finished
	QSETF(G->self, fld::ad_inpain, 549633, 2.0f);
	// ad_zombie_sound(6);    // Wake up sound
	qc::ad_zombie_sound(6.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 549638, G->time + 0.100000001f);
	// self.use = ad_monster_use;   // Just in case interruption
	QSETI(G->self, fld::use, 549640, G->ad_monster_use);
	// if (self.ad_zombieflr == ad_MONAI_ZOMBIEUPB) self.think = ad_zombie_painb10;
	if (E(G->self)->ad_zombieflr == G->VR_ATT_DAGGER_)
	{
		QSETI(G->self, fld::think, 549645, G->ad_zombie_painb10);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = ad_zombie_paine13;
	QSETI(G->self, fld::think, 549648, G->ad_zombie_paine13);
	// };
s549650:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:468
void ad_zombie_onground (float ad_frameno)
{
	QCPP_ENTERF(13003, 13);
	float t0;
	int t1;
	// self.health = self.max_health; // reset health
	QSETF(G->self, fld::health, 549652, E(G->self)->max_health);
	// self.ad_inpain = 2;    // Lying on floor, no pain
	QSETF(G->self, fld::ad_inpain, 549654, 2.0f);
	// self.count = 0;     // Reset get up tries
	QSETF(G->self, fld::count, 549656, 0.0f);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	QSETF(G->self, fld::solid, 549658, 0.0f);
	// self.ad_bodyonflr = ad_MON_ONFLR;  // mark body for the chop
	QSETI(G->self, fld::ad_bodyonflr, 549660, G->ad_MON_ONFLR);
	// if (ad_frameno == ad_MONAI_ZOMBIEFLR) {
	if (ad_frameno == G->TRUE_)
	{
		// self.nextthink = self.ad_pausetime;
		t1 = QCPP_ADDRESS(G->self, fld::nextthink, 549665);
		QCPP_STOREP(t1, QI(E(G->self)->ad_pausetime));
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 549667, G->ad_SUB_Null);
		// if (self.aflag < 1 || self.aflag > 2) {
		t0 = E(G->self)->aflag < 1.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->aflag > 2.0f);
		}
		if (t0 || QF(t1))
		{
			// if (random() < 0.5) self.aflag = 1;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QSETF(G->self, fld::aflag, 549679, 1.0f);
				// else self.aflag = 2;
			}
			else
			{
				QSETF(G->self, fld::aflag, 549682, 2.0f);
				// if (self.aflag == 1) {
			}
		}
		if (E(G->self)->aflag == 1.0f)
		{
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPB;
			QSETF(G->self, fld::ad_zombieflr, 549687, G->VR_ATT_DAGGER_);
			// self.frame = $painb9;
			QSETF(G->self, fld::frame, 549689, 111.0f);
			// else {
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPE;
		}
		else
		{
			QSETF(G->self, fld::ad_zombieflr, 549692, G->FL_CLIENT_);
			// self.frame = $paine12;
			QSETF(G->self, fld::frame, 549694, 173.0f);
			// if (self.angles_y < 1) self.angles_y = rint(random()*359);
		}
		if (E(G->self)->angles.y < 1.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
			QSETF(G->self, fld::angles_y, 549702, F(OFS_RETURN));
		}
		// self.use = self.ad_th_wakeup;
		QSETI(G->self, fld::use, 549705, E(G->self)->ad_th_wakeup);
		// self.fixangle = ad_TRUE;
		QSETF(G->self, fld::fixangle, 549707, G->TRUE_);
		// self.aflag = 0;
		QSETF(G->self, fld::aflag, 549709, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_zombieflr = ad_frameno; // Wakeup pose for later
	QSETF(G->self, fld::ad_zombieflr, 549712, ad_frameno);
	// self.nextthink = self.nextthink + ad_MONAI_ZOMBGRDTIMER;
	QSETF(G->self, fld::nextthink, 549716, E(G->self)->nextthink + G->VR_ATT_DAGGER_);
	// self.think = self.ad_th_wakeup;
	QSETI(G->self, fld::think, 549719, E(G->self)->ad_th_wakeup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:523
void ad_zombie_sound (float ad_type)
{
	QCPP_ENTERF(13004, 3);
	float t0, t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_SPAWN_NOIDLE && ad_type < 3) return;
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	t1 = ad_type < 3.0f;
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 549734, F(OFS_RETURN));
	// if (ad_type == 1) {
	if (ad_type == 1.0f)
	{
		// if (self.lip < 0.1)
		if (!(E(G->self)->lip < 0.100000001f)) goto s549859;
		// sound (self, ad_CHAN_VOICE, "zombie/idle_w2.wav", 1, ad_ATTN_STATIC);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55624, "zombie/idle_w2.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_type == 2 && self.ad_idletimer < time) {
	t0 = ad_type == 2.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::ad_idletimer, 549758, t0);
		// if (self.lip < 0.2)
		if (!(E(G->self)->lip < 0.200000003f)) goto s549859;
		// sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_type == 3 && self.ad_idletimer < time) {
	t0 = ad_type == 3.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->ad_idletimer < G->time;
	}
	if (t0 && t1)
	{
		// self.ad_idletimer = time + 1 + (random()*2);
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::ad_idletimer, 549780, t0);
		// if (self.lip < 0.2) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (E(G->self)->lip < 0.200000003f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (self.lip > 0.8) sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
		if (!(E(G->self)->lip > 0.800000012f)) goto s549859;
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_type == 4) {
	if (ad_type == 4.0f)
	{
		// if (self.lip < 0.25) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (E(G->self)->lip < 0.25f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// else if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			goto s549859;
		}
		if (!(E(G->self)->lip < 0.5f)) goto s549859;
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_type == 5) {
	if (ad_type == 5.0f)
	{
		// sound (self, ad_CHAN_BODY, "zombie/z_fall.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55622, "zombie/z_fall.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_type == 6) {
	if (ad_type == 6.0f)
	{
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (E(G->self)->lip < 0.5f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
			// else sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
			goto s549859;
		}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_type == 7) {
	if (ad_type == 7.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "zombie/z_shot1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(55618, "zombie/z_shot1.wav"), 1.0f, G->TRUE_);
	}
	// };
s549859:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:562
void ad_zombie_die ()
{
	QCPP_ENTERF(13005, 4);
	// self.health = self.ad_gibhealth; // Force gib
	QSETF(G->self, fld::health, 549861, E(G->self)->ad_gibhealth);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:568
void ad_zombie_cruc1 ()
{
	QCPP_ENTERF(13006, 3);
	// void() ad_zombie_cruc1 = [$cruc_1,ad_zombie_cruc2] {ad_zombie_sound(1);};
	QCPP_STATE(192.0f, G->ad_zombie_cruc2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(549867, 1, qct::ad_zombie_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:569
void ad_zombie_cruc2 ()
{
	QCPP_ENTERF(13007, 3);
	float t0, t1;
	// void() ad_zombie_cruc2 = [$cruc_2,ad_zombie_cruc3] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(193.0f, G->ad_zombie_cruc3);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 549874, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:570
void ad_zombie_cruc3 ()
{
	QCPP_ENTERF(13008, 3);
	float t0, t1;
	// void() ad_zombie_cruc3 = [$cruc_3,ad_zombie_cruc4] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(194.0f, G->ad_zombie_cruc4);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 549882, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:571
void ad_zombie_cruc4 ()
{
	QCPP_ENTERF(13009, 3);
	float t0, t1;
	// void() ad_zombie_cruc4 = [$cruc_4,ad_zombie_cruc5] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(195.0f, G->ad_zombie_cruc5);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 549890, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:572
void ad_zombie_cruc5 ()
{
	QCPP_ENTERF(13010, 3);
	float t0, t1;
	// void() ad_zombie_cruc5 = [$cruc_5,ad_zombie_cruc6] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(196.0f, G->ad_zombie_cruc6);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 549898, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:573
void ad_zombie_cruc6 ()
{
	QCPP_ENTERF(13011, 3);
	float t0, t1;
	// void() ad_zombie_cruc6 = [$cruc_6,ad_zombie_cruc1] {self.nextthink = time + 0.1 + random()*0.1;};
	QCPP_STATE(197.0f, G->ad_zombie_cruc1);
	t0 = G->time + 0.100000001f;
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	QSETF(G->self, fld::nextthink, 549906, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:577
void ad_zombie_cruc_pain (int, int, float)
{
	QCPP_ENTERF(13012, 6);
	float t0;
	// self.health = self.max_health;    // reset health
	QSETF(G->self, fld::health, 549910, E(G->self)->max_health);
	// if (self.ad_pain_finished < time) ad_zombie_sound(4);
	if (E(G->self)->ad_pain_finished < G->time)
	{
		qc::ad_zombie_sound(4.0f);
	}
	// self.ad_pain_finished = time + 1 + random();
	t0 = G->time + 1.0f;
	t0 = t0 + qbi::random();
	QSETF(G->self, fld::ad_pain_finished, 549920, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:586
void ad_zombie_cruc_spawn ()
{
	QCPP_ENTERF(13013, 9);
	// self.use = ad_SUB_Null;    // No more triggers
	QSETI(G->self, fld::use, 549923, G->ad_SUB_Null);
	// self.solid = ad_SOLID_BBOX;   // Interact with objects
	QSETF(G->self, fld::solid, 549925, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_FLY;  // Cannot be movetype_none
	QSETF(G->self, fld::movetype, 549927, G->AID_LAVA_NAILS_);
	// setmodel(self, self.mdl);   // Nail to cross
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.ad_randomskin = 4;
	QSETF(G->self, fld::ad_randomskin, 549936, 4.0f);
	// if (self.ad_exactskin > 0) self.skin = rint(self.ad_exactskin);
	if (E(G->self)->ad_exactskin > 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(E(G->self)->ad_exactskin);
		QSETF(G->self, fld::skin, 549943, F(OFS_RETURN));
		// else self.skin = rint(random()*(self.ad_randomskin-1));
	}
	else
	{
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(F(OFS_RETURN) * (E(G->self)->ad_randomskin + -1.0f));
		QSETF(G->self, fld::skin, 549951, F(OFS_RETURN));
		// if (self.skin < 0) self.skin = 0; // Double check no negatives
	}
	if (E(G->self)->skin < 0.0f)
	{
		QSETF(G->self, fld::skin, 549956, 0.0f);
	}
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	QSETF(G->self, fld::takedamage, 549958, G->VR_ATT_DAGGER_);
	// self.velocity = '0 0 0';   // Make sure stationary
	QSETV3(G->self, fld::velocity, 549960, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.deadflag = ad_DEAD_NO;   // used to stop death re-triggering
	QSETF(G->self, fld::deadflag, 549962, 0.0f);
	// self.view_ofs = '0 0 -24';   // Standard setup
	QSETV3(G->self, fld::view_ofs, 549964, glm::vec3(0.0f, 0.0f, -24.0f));
	// self.ad_pain_timeout = 1;    // Default
	QSETF(G->self, fld::ad_pain_timeout, 549966, 1.0f);
	// ad_zombie_cruc1 ();     // Time to do some moaning
	qc::ad_zombie_cruc1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:610
void ad_zombie_cruc_setup ()
{
	QCPP_ENTERF(13014, 27);
	int t0, t1;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_zombie_cruc1;
	QSETI(G->self, fld::ad_th_run, 549970, G->ad_zombie_cruc1);
	QSETI(G->self, fld::ad_th_walk, 549972, G->ad_zombie_cruc1);
	QSETI(G->self, fld::ad_th_stand, 549974, G->ad_zombie_cruc1);
	// self.ad_th_pain = ad_zombie_cruc_pain; self.ad_th_die = ad_zombie_die;
	QSETI(G->self, fld::ad_th_pain, 549976, G->ad_zombie_cruc_pain);
	QSETI(G->self, fld::ad_th_die, 549978, G->ad_zombie_die);
	// self.ad_gibbed = ad_FALSE;    // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 549980, 0.0f);
	// self.health = self.max_health = 60; // Save for later
	QSETF(G->self, fld::max_health, 549982, 60.0f);
	QSETF(G->self, fld::health, 549984, 60.0f);
	// self.ad_gibhealth = 0 - self.health; // Work out damage trigger
	QSETF(G->self, fld::ad_gibhealth, 549988, 0.0f - E(G->self)->health);
	// self.ad_pain_flinch = 10;    // Always in pain
	QSETF(G->self, fld::ad_pain_flinch, 549990, 10.0f);
	// self.ad_nomonstercount = ad_TRUE;   // Don't include in initial total
	QSETF(G->self, fld::ad_nomonstercount, 549992, G->TRUE_);
	// if (self.angles_y < 0) self.angles_y = 0;
	if (E(G->self)->angles.y < 0.0f)
	{
		QSETF(G->self, fld::angles_y, 549997, 0.0f);
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (E(G->self)->angles.y > 360.0f)
	{
		QSETF(G->self, fld::angles_y, 550002, 360.0f);
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_ONFLOOR);
	t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	QSETF(G->self, fld::spawnflags, 550008, QF(t0));
	// self.flags = ad_FL_MONSTER;   // Always reset this flag
	QSETF(G->self, fld::flags, 550010, G->FL_MONSTER_);
	// self.effects = 0;     // Always reset
	QSETF(G->self, fld::effects, 550012, 0.0f);
	// self.oldorigin = self.origin;  // Save origin
	QSETV3(G->self, fld::oldorigin, 550015, E(G->self)->origin);
	// self.ad_bbmins = '-8 -8 -24';   // Narrow pole
	QSETV3(G->self, fld::ad_bbmins, 550017, glm::vec3(-8.0f, -8.0f, -24.0f));
	// self.ad_bbmaxs = '8 8 32';
	QSETV3(G->self, fld::ad_bbmaxs, 550019, glm::vec3(8.0f, 8.0f, 32.0f));
	// if (self.spawnflags & ad_MON_SPAWN_DELAY) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// setmodel(self, ad_string_null);
		QBUILTIN(qb::setmodel, G->self, G->ad_string_null);
		// self.solid = ad_SOLID_NOT;    // No world interaction
		QSETF(G->self, fld::solid, 550028, 0.0f);
		// self.use = ad_zombie_cruc_spawn;  // Wait for trigger
		QSETI(G->self, fld::use, 550030, G->ad_zombie_cruc_spawn);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.1 + random()*0.4;
	t0 = QI(G->time + 0.100000001f);
	t1 = QI(qbi::random() * 0.400000006f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(G->self, fld::nextthink, 550037, QF(t0));
	// self.think = ad_zombie_cruc_spawn;
	QSETI(G->self, fld::think, 550039, G->ad_zombie_cruc_spawn);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:651
void ad_monster_zombie ()
{
	QCPP_ENTERF(13015, 1);
	float t0, t1;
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
	// if (self.ad_classtype != ad_CT_MONMUMMY) {
	if (E(G->self)->ad_classtype != G->ad_CT_MONMUMMY)
	{
		// if (self.spawnflags & ad_MON_ZOMCRUCIFIED || self.spawnflags & ad_MON_ZOMBAMBUSH) {
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		if (t0 || t1)
		{
			// self.health = 0;  // Temporarily use this variable
			QSETF(G->self, fld::health, 550061, 0.0f);
			// if (self.spawnflags & ad_MON_ZOMCRUCIFIED) self.health = self.health + ad_MON_CRUCIFIED;
			if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
			{
				QSETF(G->self, fld::health, 550069, E(G->self)->health + G->VR_ATT_DAGGER_);
			}
			// if (self.spawnflags & ad_MON_ZOMBAMBUSH) self.health = self.health + ad_MON_AMBUSH;
			if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				QSETF(G->self, fld::health, 550077, E(G->self)->health + G->TRUE_);
			}
			// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_ZOMIDHACK);
			t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			QSETF(G->self, fld::spawnflags, 550083, t0);
			// self.spawnflags = self.spawnflags + self.health;
			t0 = E(G->self)->spawnflags + E(G->self)->health;
			QSETF(G->self, fld::spawnflags, 550088, t0);
		}
		// self.mdl = "progs/mon_zombie.mdl";
	}
	QSETI(G->self, fld::mdl, 550090, QSTR(68582, "progs/mon_zombie.mdl"));
	// self.ad_headmdl = "progs/h_zombie.mdl";
	QSETI(G->self, fld::ad_headmdl, 550092, QSTR(53720, "progs/h_zombie.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_FLESH);  // Also in world.qc
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FLESH);
	// precache_sound ("zombie/z_idle.wav"); // Idle A
	QBUILTIN(qb::precache_sound, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound ("zombie/z_idle1.wav"); // Idle B
	QBUILTIN(qb::precache_sound, QSTR(55617, "zombie/z_idle1.wav"));
	// precache_sound ("zombie/idle_w2.wav"); // Crucified
	QBUILTIN(qb::precache_sound, QSTR(55624, "zombie/idle_w2.wav"));
	// self.ad_pain_sound = "zombie/z_pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 550106, QSTR(55620, "zombie/z_pain.wav"));
	// self.ad_pain_sound2 = "zombie/z_pain1.wav";
	QSETI(G->self, fld::ad_pain_sound2, 550108, QSTR(55621, "zombie/z_pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound ("zombie/z_shot1.wav"); // Swipe sound
	QBUILTIN(qb::precache_sound, QSTR(55618, "zombie/z_shot1.wav"));
	// precache_sound ("zombie/z_fall.wav"); // Impact - floor
	QBUILTIN(qb::precache_sound, QSTR(55622, "zombie/z_fall.wav"));
	// precache_sound ("zombie/z_miss.wav"); // Impact - miss
	QBUILTIN(qb::precache_sound, QSTR(55197, "zombie/z_miss.wav"));
	// precache_sound ("zombie/z_hit.wav"); // Impact - hit
	QBUILTIN(qb::precache_sound, QSTR(55623, "zombie/z_hit.wav"));
	// precache_sound ("zombie/z_gib.wav"); // Death sound
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// self.ad_sight_sound = "zombie/z_idle.wav";
	QSETI(G->self, fld::ad_sight_sound, 550124, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();    // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON;  // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 550132, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_FLESHP); // Green flesh!?!
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_FLESHP);
	}
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	QSETF(G->self, fld::solid, 550136, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	QSETF(G->self, fld::movetype, 550138, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 550143, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (!self.ad_classtype) self.ad_classtype = ad_CT_MONZOMBIE;
	if (!QI(E(G->self)->ad_classtype))
	{
		QSETF(G->self, fld::ad_classtype, 550147, G->ad_CT_MONZOMBIE);
	}
	// self.ad_classgroup = ad_CG_ZOMBIE;   // One big happy zombie family!
	QSETF(G->self, fld::ad_classgroup, 550149, G->ad_CG_ZOMBIE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 550151, G->TRUE_);
	// if (!self.ad_exactskin) self.ad_randomskin = 4;
	if (!QI(E(G->self)->ad_exactskin))
	{
		QSETF(G->self, fld::ad_randomskin, 550155, 4.0f);
	}
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ(E(G->self)->ad_deathstring, QSTR(53425, "")))
	{
		// self.ad_deathstring = " joins the Zombies\n";
		QSETI(G->self, fld::ad_deathstring, 550160, QSTR(56602, " joins the Zombies\n"));
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 550162, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 550164, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 550166, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 550168, 0.0f);
	// if (self.spawnflags & ad_MON_CRUCIFIED) ad_zombie_cruc_setup();
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_zombie_cruc_setup();
		// };
		QCPP_LEAVE(); return;
	}
	// self.health = ad_HP_MONZOMBIE;    // Basic health (cannot override)
	QSETF(G->self, fld::health, 550176, G->VR_MELEE_TIPJUMP_);
	// self.ad_gibhealth = -60;     // Gib value, not used
	QSETF(G->self, fld::ad_gibhealth, 550178, -60.0f);
	// self.ad_gibbed = ad_FALSE;     // In one piece
	QSETF(G->self, fld::ad_gibbed, 550180, 0.0f);
	// self.ad_pain_flinch = ad_MONAI_ZOMBIEHGH_DAM;
	QSETF(G->self, fld::ad_pain_flinch, 550182, G->SVC_FOUNDSECRET_);
	// self.ad_steptype = ad_FS_TYPESLOW;   // Small leg
	QSETF(G->self, fld::ad_steptype, 550184, G->TRUE_);
	// self.ad_altsteptype = ad_FS_TYPEDRAG;   // Clubfoot
	QSETF(G->self, fld::ad_altsteptype, 550186, G->VR_ATT_DAGGER_);
	// self.ad_pain_timeout = -5;     // Always go into pain (health reset)
	QSETF(G->self, fld::ad_pain_timeout, 550188, -5.0f);
	// if (!self.ad_movespeed) self.ad_movespeed = 1;// Adjustable speed via skill level
	if (!QI(E(G->self)->ad_movespeed))
	{
		QSETF(G->self, fld::ad_movespeed, 550192, 1.0f);
	}
	// self.ad_inpain = 0;      // Zombie starts with no pain lock
	QSETF(G->self, fld::ad_inpain, 550194, 0.0f);
	// self.count = 0;       // Reset get up timer
	QSETF(G->self, fld::count, 550196, 0.0f);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y < 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 550204, F(OFS_RETURN));
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (E(G->self)->angles.y > 360.0f)
	{
		QSETF(G->self, fld::angles_y, 550209, 360.0f);
	}
	// self.ad_th_stand = ad_zombie_stand1;
	QSETI(G->self, fld::ad_th_stand, 550211, G->ad_zombie_stand1);
	// self.ad_th_walk = ad_zombie_walk1;
	QSETI(G->self, fld::ad_th_walk, 550213, G->ad_zombie_walk1);
	// self.ad_th_run = ad_zombie_run1;
	QSETI(G->self, fld::ad_th_run, 550215, G->ad_zombie_run1);
	// self.ad_th_pain = ad_zombie_pain;
	QSETI(G->self, fld::ad_th_pain, 550217, G->ad_zombie_pain);
	// self.ad_th_die = ad_zombie_die;
	QSETI(G->self, fld::ad_th_die, 550219, G->ad_zombie_die);
	// self.ad_th_missile = ad_zombie_missile;
	QSETI(G->self, fld::ad_th_missile, 550221, G->ad_zombie_missile);
	// self.ad_th_wakeup = ad_zombie_wakeup;   // Get off floor
	QSETI(G->self, fld::ad_th_wakeup, 550223, G->ad_zombie_wakeup);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombie.qc:752
void ad_monster_mummy ()
{
	QCPP_ENTERF(13016, 15);
	int t0;
	// self.ad_classtype = ad_CT_MONMUMMY;   // Special poison zombie
	QSETF(G->self, fld::ad_classtype, 550227, G->ad_CT_MONMUMMY);
	// self.ad_exactskin = 6;      // Mouldly bandages
	QSETF(G->self, fld::ad_exactskin, 550229, 6.0f);
	// self.ad_no_liquiddmg = ad_TRUE;    // Immune to slime/lava
	QSETF(G->self, fld::ad_no_liquiddmg, 550231, G->TRUE_);
	// self.spawnflags  = self.spawnflags - (self.spawnflags & ad_MON_CRUCIFIED);
	t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	QSETF(G->self, fld::spawnflags, 550237, QF(t0));
	// self.ad_deathstring = " was Mummified\n";
	QSETI(G->self, fld::ad_deathstring, 550239, QSTR(56605, " was Mummified\n"));
	// ad_monster_zombie();
	qc::ad_monster_zombie();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_zombie_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand1 ();
	QCPP_DONEG();
}
void ad_zombie_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand2 ();
	QCPP_DONEG();
}
void ad_zombie_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand3 ();
	QCPP_DONEG();
}
void ad_zombie_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand4 ();
	QCPP_DONEG();
}
void ad_zombie_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand5 ();
	QCPP_DONEG();
}
void ad_zombie_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand6 ();
	QCPP_DONEG();
}
void ad_zombie_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand7 ();
	QCPP_DONEG();
}
void ad_zombie_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand8 ();
	QCPP_DONEG();
}
void ad_zombie_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand9 ();
	QCPP_DONEG();
}
void ad_zombie_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand10 ();
	QCPP_DONEG();
}
void ad_zombie_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand11 ();
	QCPP_DONEG();
}
void ad_zombie_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand12 ();
	QCPP_DONEG();
}
void ad_zombie_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand13 ();
	QCPP_DONEG();
}
void ad_zombie_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand14 ();
	QCPP_DONEG();
}
void ad_zombie_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_stand15 ();
	QCPP_DONEG();
}
void ad_zombie_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk1 ();
	QCPP_DONEG();
}
void ad_zombie_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk2 ();
	QCPP_DONEG();
}
void ad_zombie_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk3 ();
	QCPP_DONEG();
}
void ad_zombie_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk4 ();
	QCPP_DONEG();
}
void ad_zombie_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk5 ();
	QCPP_DONEG();
}
void ad_zombie_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk6 ();
	QCPP_DONEG();
}
void ad_zombie_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk7 ();
	QCPP_DONEG();
}
void ad_zombie_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk8 ();
	QCPP_DONEG();
}
void ad_zombie_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk9 ();
	QCPP_DONEG();
}
void ad_zombie_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk10 ();
	QCPP_DONEG();
}
void ad_zombie_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk11 ();
	QCPP_DONEG();
}
void ad_zombie_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk12 ();
	QCPP_DONEG();
}
void ad_zombie_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk13 ();
	QCPP_DONEG();
}
void ad_zombie_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk14 ();
	QCPP_DONEG();
}
void ad_zombie_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk15 ();
	QCPP_DONEG();
}
void ad_zombie_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk16 ();
	QCPP_DONEG();
}
void ad_zombie_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk17 ();
	QCPP_DONEG();
}
void ad_zombie_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk18 ();
	QCPP_DONEG();
}
void ad_zombie_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_walk19 ();
	QCPP_DONEG();
}
void ad_zombie_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run1 ();
	QCPP_DONEG();
}
void ad_zombie_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run2 ();
	QCPP_DONEG();
}
void ad_zombie_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run3 ();
	QCPP_DONEG();
}
void ad_zombie_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run4 ();
	QCPP_DONEG();
}
void ad_zombie_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run5 ();
	QCPP_DONEG();
}
void ad_zombie_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run6 ();
	QCPP_DONEG();
}
void ad_zombie_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run7 ();
	QCPP_DONEG();
}
void ad_zombie_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run8 ();
	QCPP_DONEG();
}
void ad_zombie_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run9 ();
	QCPP_DONEG();
}
void ad_zombie_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run10 ();
	QCPP_DONEG();
}
void ad_zombie_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run11 ();
	QCPP_DONEG();
}
void ad_zombie_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run12 ();
	QCPP_DONEG();
}
void ad_zombie_run13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run13 ();
	QCPP_DONEG();
}
void ad_zombie_run14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run14 ();
	QCPP_DONEG();
}
void ad_zombie_run15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run15 ();
	QCPP_DONEG();
}
void ad_zombie_run16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run16 ();
	QCPP_DONEG();
}
void ad_zombie_run17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run17 ();
	QCPP_DONEG();
}
void ad_zombie_run18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_run18 ();
	QCPP_DONEG();
}
void ad_ZombieThrowFlesh ()
{
	float *const qg = qcvm->globals;
	qc::ad_ZombieThrowFlesh (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombie_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta1 ();
	QCPP_DONEG();
}
void ad_zombie_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta2 ();
	QCPP_DONEG();
}
void ad_zombie_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta3 ();
	QCPP_DONEG();
}
void ad_zombie_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta4 ();
	QCPP_DONEG();
}
void ad_zombie_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta5 ();
	QCPP_DONEG();
}
void ad_zombie_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta6 ();
	QCPP_DONEG();
}
void ad_zombie_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta7 ();
	QCPP_DONEG();
}
void ad_zombie_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta8 ();
	QCPP_DONEG();
}
void ad_zombie_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta9 ();
	QCPP_DONEG();
}
void ad_zombie_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta10 ();
	QCPP_DONEG();
}
void ad_zombie_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta11 ();
	QCPP_DONEG();
}
void ad_zombie_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta12 ();
	QCPP_DONEG();
}
void ad_zombie_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_atta13 ();
	QCPP_DONEG();
}
void ad_zombie_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb1 ();
	QCPP_DONEG();
}
void ad_zombie_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb2 ();
	QCPP_DONEG();
}
void ad_zombie_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb3 ();
	QCPP_DONEG();
}
void ad_zombie_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb4 ();
	QCPP_DONEG();
}
void ad_zombie_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb5 ();
	QCPP_DONEG();
}
void ad_zombie_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb6 ();
	QCPP_DONEG();
}
void ad_zombie_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb7 ();
	QCPP_DONEG();
}
void ad_zombie_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb8 ();
	QCPP_DONEG();
}
void ad_zombie_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb9 ();
	QCPP_DONEG();
}
void ad_zombie_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb10 ();
	QCPP_DONEG();
}
void ad_zombie_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb11 ();
	QCPP_DONEG();
}
void ad_zombie_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb12 ();
	QCPP_DONEG();
}
void ad_zombie_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb13 ();
	QCPP_DONEG();
}
void ad_zombie_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attb14 ();
	QCPP_DONEG();
}
void ad_zombie_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc1 ();
	QCPP_DONEG();
}
void ad_zombie_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc2 ();
	QCPP_DONEG();
}
void ad_zombie_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc3 ();
	QCPP_DONEG();
}
void ad_zombie_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc4 ();
	QCPP_DONEG();
}
void ad_zombie_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc5 ();
	QCPP_DONEG();
}
void ad_zombie_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc6 ();
	QCPP_DONEG();
}
void ad_zombie_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc7 ();
	QCPP_DONEG();
}
void ad_zombie_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc8 ();
	QCPP_DONEG();
}
void ad_zombie_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc9 ();
	QCPP_DONEG();
}
void ad_zombie_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc10 ();
	QCPP_DONEG();
}
void ad_zombie_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc11 ();
	QCPP_DONEG();
}
void ad_zombie_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_attc12 ();
	QCPP_DONEG();
}
void ad_zombie_missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_missile ();
	QCPP_DONEG();
}
void ad_zombie_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina1 ();
	QCPP_DONEG();
}
void ad_zombie_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina2 ();
	QCPP_DONEG();
}
void ad_zombie_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina3 ();
	QCPP_DONEG();
}
void ad_zombie_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina4 ();
	QCPP_DONEG();
}
void ad_zombie_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina5 ();
	QCPP_DONEG();
}
void ad_zombie_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina6 ();
	QCPP_DONEG();
}
void ad_zombie_paina7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina7 ();
	QCPP_DONEG();
}
void ad_zombie_paina8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina8 ();
	QCPP_DONEG();
}
void ad_zombie_paina9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina9 ();
	QCPP_DONEG();
}
void ad_zombie_paina10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina10 ();
	QCPP_DONEG();
}
void ad_zombie_paina11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina11 ();
	QCPP_DONEG();
}
void ad_zombie_paina12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paina12 ();
	QCPP_DONEG();
}
void ad_zombie_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc1 ();
	QCPP_DONEG();
}
void ad_zombie_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc2 ();
	QCPP_DONEG();
}
void ad_zombie_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc3 ();
	QCPP_DONEG();
}
void ad_zombie_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc4 ();
	QCPP_DONEG();
}
void ad_zombie_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc5 ();
	QCPP_DONEG();
}
void ad_zombie_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc6 ();
	QCPP_DONEG();
}
void ad_zombie_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc7 ();
	QCPP_DONEG();
}
void ad_zombie_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc8 ();
	QCPP_DONEG();
}
void ad_zombie_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc9 ();
	QCPP_DONEG();
}
void ad_zombie_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc10 ();
	QCPP_DONEG();
}
void ad_zombie_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc11 ();
	QCPP_DONEG();
}
void ad_zombie_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc12 ();
	QCPP_DONEG();
}
void ad_zombie_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc13 ();
	QCPP_DONEG();
}
void ad_zombie_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc14 ();
	QCPP_DONEG();
}
void ad_zombie_painc15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc15 ();
	QCPP_DONEG();
}
void ad_zombie_painc16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc16 ();
	QCPP_DONEG();
}
void ad_zombie_painc17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc17 ();
	QCPP_DONEG();
}
void ad_zombie_painc18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painc18 ();
	QCPP_DONEG();
}
void ad_zombie_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind1 ();
	QCPP_DONEG();
}
void ad_zombie_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind2 ();
	QCPP_DONEG();
}
void ad_zombie_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind3 ();
	QCPP_DONEG();
}
void ad_zombie_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind4 ();
	QCPP_DONEG();
}
void ad_zombie_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind5 ();
	QCPP_DONEG();
}
void ad_zombie_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind6 ();
	QCPP_DONEG();
}
void ad_zombie_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind7 ();
	QCPP_DONEG();
}
void ad_zombie_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind8 ();
	QCPP_DONEG();
}
void ad_zombie_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind9 ();
	QCPP_DONEG();
}
void ad_zombie_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind10 ();
	QCPP_DONEG();
}
void ad_zombie_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind11 ();
	QCPP_DONEG();
}
void ad_zombie_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind12 ();
	QCPP_DONEG();
}
void ad_zombie_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paind13 ();
	QCPP_DONEG();
}
void ad_zombie_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb1 ();
	QCPP_DONEG();
}
void ad_zombie_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb2 ();
	QCPP_DONEG();
}
void ad_zombie_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb3 ();
	QCPP_DONEG();
}
void ad_zombie_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb4 ();
	QCPP_DONEG();
}
void ad_zombie_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb5 ();
	QCPP_DONEG();
}
void ad_zombie_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb6 ();
	QCPP_DONEG();
}
void ad_zombie_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb7 ();
	QCPP_DONEG();
}
void ad_zombie_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb8 ();
	QCPP_DONEG();
}
void ad_zombie_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb9 ();
	QCPP_DONEG();
}
void ad_zombie_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb10 ();
	QCPP_DONEG();
}
void ad_zombie_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb11 ();
	QCPP_DONEG();
}
void ad_zombie_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb12 ();
	QCPP_DONEG();
}
void ad_zombie_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb13 ();
	QCPP_DONEG();
}
void ad_zombie_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb14 ();
	QCPP_DONEG();
}
void ad_zombie_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb15 ();
	QCPP_DONEG();
}
void ad_zombie_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb16 ();
	QCPP_DONEG();
}
void ad_zombie_painb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb17 ();
	QCPP_DONEG();
}
void ad_zombie_painb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb18 ();
	QCPP_DONEG();
}
void ad_zombie_painb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb19 ();
	QCPP_DONEG();
}
void ad_zombie_painb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb20 ();
	QCPP_DONEG();
}
void ad_zombie_painb21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb21 ();
	QCPP_DONEG();
}
void ad_zombie_painb22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb22 ();
	QCPP_DONEG();
}
void ad_zombie_painb23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb23 ();
	QCPP_DONEG();
}
void ad_zombie_painb24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb24 ();
	QCPP_DONEG();
}
void ad_zombie_painb25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb25 ();
	QCPP_DONEG();
}
void ad_zombie_painb26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb26 ();
	QCPP_DONEG();
}
void ad_zombie_painb27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb27 ();
	QCPP_DONEG();
}
void ad_zombie_painb28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_painb28 ();
	QCPP_DONEG();
}
void ad_zombie_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine1 ();
	QCPP_DONEG();
}
void ad_zombie_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine2 ();
	QCPP_DONEG();
}
void ad_zombie_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine3 ();
	QCPP_DONEG();
}
void ad_zombie_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine4 ();
	QCPP_DONEG();
}
void ad_zombie_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine5 ();
	QCPP_DONEG();
}
void ad_zombie_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine6 ();
	QCPP_DONEG();
}
void ad_zombie_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine7 ();
	QCPP_DONEG();
}
void ad_zombie_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine8 ();
	QCPP_DONEG();
}
void ad_zombie_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine9 ();
	QCPP_DONEG();
}
void ad_zombie_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine10 ();
	QCPP_DONEG();
}
void ad_zombie_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine11 ();
	QCPP_DONEG();
}
void ad_zombie_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine12 ();
	QCPP_DONEG();
}
void ad_zombie_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine13 ();
	QCPP_DONEG();
}
void ad_zombie_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine14 ();
	QCPP_DONEG();
}
void ad_zombie_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine15 ();
	QCPP_DONEG();
}
void ad_zombie_paine16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine16 ();
	QCPP_DONEG();
}
void ad_zombie_paine17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine17 ();
	QCPP_DONEG();
}
void ad_zombie_paine18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine18 ();
	QCPP_DONEG();
}
void ad_zombie_paine19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine19 ();
	QCPP_DONEG();
}
void ad_zombie_paine20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine20 ();
	QCPP_DONEG();
}
void ad_zombie_paine21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine21 ();
	QCPP_DONEG();
}
void ad_zombie_paine22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine22 ();
	QCPP_DONEG();
}
void ad_zombie_paine23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine23 ();
	QCPP_DONEG();
}
void ad_zombie_paine24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine24 ();
	QCPP_DONEG();
}
void ad_zombie_paine25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine25 ();
	QCPP_DONEG();
}
void ad_zombie_paine26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine26 ();
	QCPP_DONEG();
}
void ad_zombie_paine27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine27 ();
	QCPP_DONEG();
}
void ad_zombie_paine28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine28 ();
	QCPP_DONEG();
}
void ad_zombie_paine29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine29 ();
	QCPP_DONEG();
}
void ad_zombie_paine30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_paine30 ();
	QCPP_DONEG();
}
void ad_zombie_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_zombie_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_wakeup ();
	QCPP_DONEG();
}
void ad_zombie_onground ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_onground (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombie_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombie_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_die ();
	QCPP_DONEG();
}
void ad_zombie_cruc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc1 ();
	QCPP_DONEG();
}
void ad_zombie_cruc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc2 ();
	QCPP_DONEG();
}
void ad_zombie_cruc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc3 ();
	QCPP_DONEG();
}
void ad_zombie_cruc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc4 ();
	QCPP_DONEG();
}
void ad_zombie_cruc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc5 ();
	QCPP_DONEG();
}
void ad_zombie_cruc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc6 ();
	QCPP_DONEG();
}
void ad_zombie_cruc_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_zombie_cruc_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc_spawn ();
	QCPP_DONEG();
}
void ad_zombie_cruc_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombie_cruc_setup ();
	QCPP_DONEG();
}
void ad_monster_zombie ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_zombie ();
	QCPP_DONEG();
}
void ad_monster_mummy ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_mummy ();
	QCPP_DONEG();
}
} // namespace qct
