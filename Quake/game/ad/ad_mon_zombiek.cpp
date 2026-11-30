// ad_mon_zombiek.cpp -- the game code of QuakeC's ad/ad_mon_zombiek.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_zombiek.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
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
constexpr int solid = 9;
constexpr int lefty = 471;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int ad_inpain = 3065;
constexpr int ad_steptype = 3559;
constexpr int vr_melee_time = 421;
constexpr int touch = 42;
constexpr int ad_jumptouch = 3533;
constexpr int nextthink = 46;
constexpr int jump_flag = 491;
constexpr int velocity = 16;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int oldorigin = 13;
constexpr int ideal_yaw = 85;
constexpr int spawnflags = 89;
constexpr int health = 48;
constexpr int ad_attack_elev = 3400;
constexpr int ad_axhitme = 3046;
constexpr int use = 43;
constexpr int count = 527;
constexpr int ad_bodyonflr = 3569;
constexpr int aflag = 517;
constexpr int ad_zombieflr = 3568;
constexpr int frame = 30;
constexpr int angles_y = 20;
constexpr int fixangle = 69;
constexpr int ad_idletimer = 3504;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib1sound = 3794;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_gib1skin = 3786;
constexpr int ad_exactskin = 3383;
constexpr int skin = 31;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_altsteptype = 3560;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_deathstring = 3500;
constexpr int ad_jumpdist = 3537;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_jump = 3390;
constexpr int ad_th_jumpexit = 3391;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_th_wakeup = 3389;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int setsize = 5;
constexpr int ChangeYaw = 43;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_zombiek.qc:78
void ad_zombiek_standB1 ()
{
	QCPP_ENTERF(17805, 2);
	// void() ad_zombiek_standB1 =[ $idleb1,  ad_zombiek_standB2 ] {ad_ai_stand();};
	QCPP_STATE(203.0f, G->ad_zombiek_standB2);
	QCPP_CALL(589578, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:79
void ad_zombiek_standB2 ()
{
	QCPP_ENTERF(17806, 2);
	// void() ad_zombiek_standB2 =[ $idleb2,  ad_zombiek_standB3 ] {ad_ai_stand();};
	QCPP_STATE(204.0f, G->ad_zombiek_standB3);
	QCPP_CALL(589581, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:80
void ad_zombiek_standB3 ()
{
	QCPP_ENTERF(17807, 2);
	// void() ad_zombiek_standB3 =[ $idleb3,  ad_zombiek_standB4 ] {ad_ai_stand();};
	QCPP_STATE(205.0f, G->ad_zombiek_standB4);
	QCPP_CALL(589584, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:81
void ad_zombiek_standB4 ()
{
	QCPP_ENTERF(17808, 2);
	// void() ad_zombiek_standB4 =[ $idleb4,  ad_zombiek_standB5 ] {ad_ai_stand();};
	QCPP_STATE(206.0f, G->ad_zombiek_standB5);
	QCPP_CALL(589587, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:82
void ad_zombiek_standB5 ()
{
	QCPP_ENTERF(17809, 2);
	// void() ad_zombiek_standB5 =[ $idleb5,  ad_zombiek_standB6 ] {ad_ai_stand();};
	QCPP_STATE(207.0f, G->ad_zombiek_standB6);
	QCPP_CALL(589590, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:83
void ad_zombiek_standB6 ()
{
	QCPP_ENTERF(17810, 2);
	// void() ad_zombiek_standB6 =[ $idleb6,  ad_zombiek_standB7 ] {ad_ai_stand();};
	QCPP_STATE(208.0f, G->ad_zombiek_standB7);
	QCPP_CALL(589593, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:84
void ad_zombiek_standB7 ()
{
	QCPP_ENTERF(17811, 2);
	// void() ad_zombiek_standB7 =[ $idleb7,  ad_zombiek_standB8 ] {ad_ai_stand();};
	QCPP_STATE(209.0f, G->ad_zombiek_standB8);
	QCPP_CALL(589596, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:85
void ad_zombiek_standB8 ()
{
	QCPP_ENTERF(17812, 2);
	// void() ad_zombiek_standB8 =[ $idleb8,  ad_zombiek_standB9 ] {ad_ai_stand();};
	QCPP_STATE(210.0f, G->ad_zombiek_standB9);
	QCPP_CALL(589599, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:86
void ad_zombiek_standB9 ()
{
	QCPP_ENTERF(17813, 2);
	// void() ad_zombiek_standB9 =[ $idleb9,  ad_zombiek_standB10 ] {ad_ai_stand();};
	QCPP_STATE(211.0f, G->ad_zombiek_standB10);
	QCPP_CALL(589602, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:87
void ad_zombiek_standB10 ()
{
	QCPP_ENTERF(17814, 2);
	// void() ad_zombiek_standB10 =[ $idleb10,  ad_zombiek_standB11 ] {ad_ai_stand();};
	QCPP_STATE(212.0f, G->ad_zombiek_standB11);
	QCPP_CALL(589605, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:88
void ad_zombiek_standB11 ()
{
	QCPP_ENTERF(17815, 2);
	// void() ad_zombiek_standB11 =[ $idleb11,  ad_zombiek_standB12 ] {ad_ai_stand();};
	QCPP_STATE(213.0f, G->ad_zombiek_standB12);
	QCPP_CALL(589608, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:89
void ad_zombiek_standB12 ()
{
	QCPP_ENTERF(17816, 2);
	// void() ad_zombiek_standB12 =[ $idleb12,  ad_zombiek_standB13 ] {ad_ai_stand();};
	QCPP_STATE(214.0f, G->ad_zombiek_standB13);
	QCPP_CALL(589611, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:90
void ad_zombiek_standB13 ()
{
	QCPP_ENTERF(17817, 2);
	// void() ad_zombiek_standB13 =[ $idleb13,  ad_zombiek_standB14 ] {ad_ai_stand();};
	QCPP_STATE(215.0f, G->ad_zombiek_standB14);
	QCPP_CALL(589614, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:91
void ad_zombiek_standB14 ()
{
	QCPP_ENTERF(17818, 2);
	// void() ad_zombiek_standB14 =[ $idleb14,  ad_zombiek_standB15 ] {ad_ai_stand();};
	QCPP_STATE(216.0f, G->ad_zombiek_standB15);
	QCPP_CALL(589617, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:92
void ad_zombiek_standB15 ()
{
	QCPP_ENTERF(17819, 2);
	// void() ad_zombiek_standB15 =[ $idleb15,  ad_zombiek_standB16 ] {ad_ai_stand();};
	QCPP_STATE(217.0f, G->ad_zombiek_standB16);
	QCPP_CALL(589620, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:93
void ad_zombiek_standB16 ()
{
	QCPP_ENTERF(17820, 2);
	// void() ad_zombiek_standB16 =[ $idleb16,  ad_zombiek_standB17 ] {ad_ai_stand();};
	QCPP_STATE(218.0f, G->ad_zombiek_standB17);
	QCPP_CALL(589623, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:94
void ad_zombiek_standB17 ()
{
	QCPP_ENTERF(17821, 2);
	// void() ad_zombiek_standB17 =[ $idleb17,  ad_zombiek_standB18 ] {ad_ai_stand();};
	QCPP_STATE(219.0f, G->ad_zombiek_standB18);
	QCPP_CALL(589626, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:95
void ad_zombiek_standB18 ()
{
	QCPP_ENTERF(17822, 2);
	// void() ad_zombiek_standB18 =[ $idleb18,  ad_zombiek_standB19 ] {ad_ai_stand();};
	QCPP_STATE(220.0f, G->ad_zombiek_standB19);
	QCPP_CALL(589629, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:96
void ad_zombiek_standB19 ()
{
	QCPP_ENTERF(17823, 2);
	// void() ad_zombiek_standB19 =[ $idleb19,  ad_zombiek_standB20 ] {ad_ai_stand();};
	QCPP_STATE(221.0f, G->ad_zombiek_standB20);
	QCPP_CALL(589632, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:97
void ad_zombiek_standB20 ()
{
	QCPP_ENTERF(17824, 2);
	// void() ad_zombiek_standB20 =[ $idleb20,  ad_zombiek_stand1 ] {ad_ai_stand();};
	QCPP_STATE(222.0f, G->ad_zombiek_stand1);
	QCPP_CALL(589635, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:100
void ad_zombiek_standC1 ()
{
	QCPP_ENTERF(17825, 2);
	// void() ad_zombiek_standC1 =[ $idlec1,  ad_zombiek_standC2 ] {ad_ai_stand();};
	QCPP_STATE(223.0f, G->ad_zombiek_standC2);
	QCPP_CALL(589638, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:101
void ad_zombiek_standC2 ()
{
	QCPP_ENTERF(17826, 2);
	// void() ad_zombiek_standC2 =[ $idlec2,  ad_zombiek_standC3 ] {ad_ai_stand();};
	QCPP_STATE(224.0f, G->ad_zombiek_standC3);
	QCPP_CALL(589641, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:102
void ad_zombiek_standC3 ()
{
	QCPP_ENTERF(17827, 2);
	// void() ad_zombiek_standC3 =[ $idlec3,  ad_zombiek_standC4 ] {ad_ai_stand();};
	QCPP_STATE(225.0f, G->ad_zombiek_standC4);
	QCPP_CALL(589644, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:103
void ad_zombiek_standC4 ()
{
	QCPP_ENTERF(17828, 2);
	// void() ad_zombiek_standC4 =[ $idlec4,  ad_zombiek_standC5 ] {ad_ai_stand();};
	QCPP_STATE(226.0f, G->ad_zombiek_standC5);
	QCPP_CALL(589647, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:104
void ad_zombiek_standC5 ()
{
	QCPP_ENTERF(17829, 2);
	// void() ad_zombiek_standC5 =[ $idlec5,  ad_zombiek_standC6 ] {ad_ai_stand();};
	QCPP_STATE(227.0f, G->ad_zombiek_standC6);
	QCPP_CALL(589650, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:105
void ad_zombiek_standC6 ()
{
	QCPP_ENTERF(17830, 2);
	// void() ad_zombiek_standC6 =[ $idlec6,  ad_zombiek_standC7 ] {ad_ai_stand();};
	QCPP_STATE(228.0f, G->ad_zombiek_standC7);
	QCPP_CALL(589653, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:106
void ad_zombiek_standC7 ()
{
	QCPP_ENTERF(17831, 2);
	// void() ad_zombiek_standC7 =[ $idlec7,  ad_zombiek_standC8 ] {ad_ai_stand();};
	QCPP_STATE(229.0f, G->ad_zombiek_standC8);
	QCPP_CALL(589656, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:107
void ad_zombiek_standC8 ()
{
	QCPP_ENTERF(17832, 2);
	// void() ad_zombiek_standC8 =[ $idlec8,  ad_zombiek_standC9 ] {ad_ai_stand();};
	QCPP_STATE(230.0f, G->ad_zombiek_standC9);
	QCPP_CALL(589659, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:108
void ad_zombiek_standC9 ()
{
	QCPP_ENTERF(17833, 2);
	// void() ad_zombiek_standC9 =[ $idlec9,  ad_zombiek_standC10 ] {ad_ai_stand();};
	QCPP_STATE(231.0f, G->ad_zombiek_standC10);
	QCPP_CALL(589662, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:109
void ad_zombiek_standC10 ()
{
	QCPP_ENTERF(17834, 2);
	// void() ad_zombiek_standC10 =[ $idlec10,  ad_zombiek_standC11 ] {ad_ai_stand();};
	QCPP_STATE(232.0f, G->ad_zombiek_standC11);
	QCPP_CALL(589665, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:110
void ad_zombiek_standC11 ()
{
	QCPP_ENTERF(17835, 2);
	// void() ad_zombiek_standC11 =[ $idlec11,  ad_zombiek_standC12 ] {ad_ai_stand();};
	QCPP_STATE(233.0f, G->ad_zombiek_standC12);
	QCPP_CALL(589668, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:111
void ad_zombiek_standC12 ()
{
	QCPP_ENTERF(17836, 2);
	// void() ad_zombiek_standC12 =[ $idlec12,  ad_zombiek_standC13 ] {ad_ai_stand();};
	QCPP_STATE(234.0f, G->ad_zombiek_standC13);
	QCPP_CALL(589671, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:112
void ad_zombiek_standC13 ()
{
	QCPP_ENTERF(17837, 2);
	// void() ad_zombiek_standC13 =[ $idlec13,  ad_zombiek_standC14 ] {ad_ai_stand();};
	QCPP_STATE(235.0f, G->ad_zombiek_standC14);
	QCPP_CALL(589674, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:113
void ad_zombiek_standC14 ()
{
	QCPP_ENTERF(17838, 2);
	// void() ad_zombiek_standC14 =[ $idlec14,  ad_zombiek_standC15 ] {ad_ai_stand();};
	QCPP_STATE(236.0f, G->ad_zombiek_standC15);
	QCPP_CALL(589677, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:114
void ad_zombiek_standC15 ()
{
	QCPP_ENTERF(17839, 2);
	// void() ad_zombiek_standC15 =[ $idlec15,  ad_zombiek_stand1 ] {ad_ai_stand();};
	QCPP_STATE(237.0f, G->ad_zombiek_stand1);
	QCPP_CALL(589680, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:117
void ad_zombiek_standD1 ()
{
	QCPP_ENTERF(17840, 2);
	// void() ad_zombiek_standD1 =[ $idled1,  ad_zombiek_standD2 ] {ad_ai_stand();};
	QCPP_STATE(238.0f, G->ad_zombiek_standD2);
	QCPP_CALL(589683, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:118
void ad_zombiek_standD2 ()
{
	QCPP_ENTERF(17841, 2);
	// void() ad_zombiek_standD2 =[ $idled2,  ad_zombiek_standD3 ] {ad_ai_stand();};
	QCPP_STATE(239.0f, G->ad_zombiek_standD3);
	QCPP_CALL(589686, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:119
void ad_zombiek_standD3 ()
{
	QCPP_ENTERF(17842, 2);
	// void() ad_zombiek_standD3 =[ $idled3,  ad_zombiek_standD4 ] {ad_ai_stand();};
	QCPP_STATE(240.0f, G->ad_zombiek_standD4);
	QCPP_CALL(589689, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:120
void ad_zombiek_standD4 ()
{
	QCPP_ENTERF(17843, 2);
	// void() ad_zombiek_standD4 =[ $idled4,  ad_zombiek_standD5 ] {ad_ai_stand();};
	QCPP_STATE(241.0f, G->ad_zombiek_standD5);
	QCPP_CALL(589692, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:121
void ad_zombiek_standD5 ()
{
	QCPP_ENTERF(17844, 2);
	// void() ad_zombiek_standD5 =[ $idled5,  ad_zombiek_standD6 ] {ad_ai_stand();};
	QCPP_STATE(242.0f, G->ad_zombiek_standD6);
	QCPP_CALL(589695, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:122
void ad_zombiek_standD6 ()
{
	QCPP_ENTERF(17845, 2);
	// void() ad_zombiek_standD6 =[ $idled6,  ad_zombiek_standD7 ] {ad_ai_stand();};
	QCPP_STATE(243.0f, G->ad_zombiek_standD7);
	QCPP_CALL(589698, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:123
void ad_zombiek_standD7 ()
{
	QCPP_ENTERF(17846, 2);
	// void() ad_zombiek_standD7 =[ $idled7,  ad_zombiek_standD8 ] {ad_ai_stand();};
	QCPP_STATE(244.0f, G->ad_zombiek_standD8);
	QCPP_CALL(589701, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:124
void ad_zombiek_standD8 ()
{
	QCPP_ENTERF(17847, 2);
	// void() ad_zombiek_standD8 =[ $idled8,  ad_zombiek_standD9 ] {ad_ai_stand();};
	QCPP_STATE(245.0f, G->ad_zombiek_standD9);
	QCPP_CALL(589704, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:125
void ad_zombiek_standD9 ()
{
	QCPP_ENTERF(17848, 2);
	// void() ad_zombiek_standD9 =[ $idled9,  ad_zombiek_standD10 ] {ad_ai_stand();};
	QCPP_STATE(246.0f, G->ad_zombiek_standD10);
	QCPP_CALL(589707, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:126
void ad_zombiek_standD10 ()
{
	QCPP_ENTERF(17849, 2);
	// void() ad_zombiek_standD10 =[ $idled10,  ad_zombiek_standD11 ] {ad_ai_stand();};
	QCPP_STATE(247.0f, G->ad_zombiek_standD11);
	QCPP_CALL(589710, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:127
void ad_zombiek_standD11 ()
{
	QCPP_ENTERF(17850, 2);
	// void() ad_zombiek_standD11 =[ $idled11,  ad_zombiek_standD12 ] {ad_ai_stand();};
	QCPP_STATE(248.0f, G->ad_zombiek_standD12);
	QCPP_CALL(589713, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:128
void ad_zombiek_standD12 ()
{
	QCPP_ENTERF(17851, 2);
	// void() ad_zombiek_standD12 =[ $idled12,  ad_zombiek_standD13 ] {ad_ai_stand();};
	QCPP_STATE(249.0f, G->ad_zombiek_standD13);
	QCPP_CALL(589716, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:129
void ad_zombiek_standD13 ()
{
	QCPP_ENTERF(17852, 2);
	// void() ad_zombiek_standD13 =[ $idled13,  ad_zombiek_standD14 ] {ad_ai_stand();};
	QCPP_STATE(250.0f, G->ad_zombiek_standD14);
	QCPP_CALL(589719, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:130
void ad_zombiek_standD14 ()
{
	QCPP_ENTERF(17853, 2);
	// void() ad_zombiek_standD14 =[ $idled14,  ad_zombiek_standD15 ] {ad_ai_stand();};
	QCPP_STATE(251.0f, G->ad_zombiek_standD15);
	QCPP_CALL(589722, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:131
void ad_zombiek_standD15 ()
{
	QCPP_ENTERF(17854, 2);
	// void() ad_zombiek_standD15 =[ $idled15,  ad_zombiek_stand1 ] {ad_ai_stand();};
	QCPP_STATE(252.0f, G->ad_zombiek_stand1);
	QCPP_CALL(589725, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:134
void ad_zombiek_standE1 ()
{
	QCPP_ENTERF(17855, 2);
	// void() ad_zombiek_standE1 =[ $idlec1,  ad_zombiek_standE2 ] {ad_ai_stand();};
	QCPP_STATE(223.0f, G->ad_zombiek_standE2);
	QCPP_CALL(589728, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:135
void ad_zombiek_standE2 ()
{
	QCPP_ENTERF(17856, 2);
	// void() ad_zombiek_standE2 =[ $idlec2,  ad_zombiek_standE3 ] {ad_ai_stand();};
	QCPP_STATE(224.0f, G->ad_zombiek_standE3);
	QCPP_CALL(589731, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:136
void ad_zombiek_standE3 ()
{
	QCPP_ENTERF(17857, 2);
	// void() ad_zombiek_standE3 =[ $idlec3,  ad_zombiek_standE4 ] {ad_ai_stand();};
	QCPP_STATE(225.0f, G->ad_zombiek_standE4);
	QCPP_CALL(589734, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:137
void ad_zombiek_standE4 ()
{
	QCPP_ENTERF(17858, 2);
	// void() ad_zombiek_standE4 =[ $idlec4,  ad_zombiek_standE5 ] {ad_ai_stand();};
	QCPP_STATE(226.0f, G->ad_zombiek_standE5);
	QCPP_CALL(589737, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:138
void ad_zombiek_standE5 ()
{
	QCPP_ENTERF(17859, 2);
	// void() ad_zombiek_standE5 =[ $idlec5,  ad_zombiek_standE6 ] {ad_ai_stand();};
	QCPP_STATE(227.0f, G->ad_zombiek_standE6);
	QCPP_CALL(589740, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:139
void ad_zombiek_standE6 ()
{
	QCPP_ENTERF(17860, 2);
	// void() ad_zombiek_standE6 =[ $idlec6,  ad_zombiek_standE7 ] {ad_ai_stand();};
	QCPP_STATE(228.0f, G->ad_zombiek_standE7);
	QCPP_CALL(589743, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:140
void ad_zombiek_standE7 ()
{
	QCPP_ENTERF(17861, 2);
	// void() ad_zombiek_standE7 =[ $idlec7,  ad_zombiek_standE8 ] {ad_ai_stand();};
	QCPP_STATE(229.0f, G->ad_zombiek_standE8);
	QCPP_CALL(589746, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:141
void ad_zombiek_standE8 ()
{
	QCPP_ENTERF(17862, 2);
	// void() ad_zombiek_standE8 =[ $idlec8,  ad_zombiek_standE9 ] {ad_ai_stand();};
	QCPP_STATE(230.0f, G->ad_zombiek_standE9);
	QCPP_CALL(589749, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:142
void ad_zombiek_standE9 ()
{
	QCPP_ENTERF(17863, 2);
	// void() ad_zombiek_standE9 =[ $idlec9,  ad_zombiek_standE10 ] {ad_ai_stand();};
	QCPP_STATE(231.0f, G->ad_zombiek_standE10);
	QCPP_CALL(589752, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:143
void ad_zombiek_standE10 ()
{
	QCPP_ENTERF(17864, 2);
	// void() ad_zombiek_standE10 =[ $idlec10,  ad_zombiek_standE11 ] {ad_ai_stand();};
	QCPP_STATE(232.0f, G->ad_zombiek_standE11);
	QCPP_CALL(589755, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:144
void ad_zombiek_standE11 ()
{
	QCPP_ENTERF(17865, 2);
	// void() ad_zombiek_standE11 =[ $idlec11,  ad_zombiek_standE12 ] {ad_ai_stand();};
	QCPP_STATE(233.0f, G->ad_zombiek_standE12);
	QCPP_CALL(589758, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:145
void ad_zombiek_standE12 ()
{
	QCPP_ENTERF(17866, 2);
	// void() ad_zombiek_standE12 =[ $idlec12,  ad_zombiek_standE13 ] {ad_ai_stand();};
	QCPP_STATE(234.0f, G->ad_zombiek_standE13);
	QCPP_CALL(589761, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:146
void ad_zombiek_standE13 ()
{
	QCPP_ENTERF(17867, 2);
	// void() ad_zombiek_standE13 =[ $idlec13,  ad_zombiek_standE14 ] {ad_ai_stand();};
	QCPP_STATE(235.0f, G->ad_zombiek_standE14);
	QCPP_CALL(589764, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:147
void ad_zombiek_standE14 ()
{
	QCPP_ENTERF(17868, 2);
	// void() ad_zombiek_standE14 =[ $idlec14,  ad_zombiek_standE15 ] {ad_ai_stand();};
	QCPP_STATE(236.0f, G->ad_zombiek_standE15);
	QCPP_CALL(589767, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:148
void ad_zombiek_standE15 ()
{
	QCPP_ENTERF(17869, 2);
	// void() ad_zombiek_standE15 =[ $idlec15,  ad_zombiek_standE16 ] {ad_ai_stand();};
	QCPP_STATE(237.0f, G->ad_zombiek_standE16);
	QCPP_CALL(589770, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:149
void ad_zombiek_standE16 ()
{
	QCPP_ENTERF(17870, 2);
	// void() ad_zombiek_standE16 =[ $idled1,  ad_zombiek_standE17 ] {ad_ai_stand();};
	QCPP_STATE(238.0f, G->ad_zombiek_standE17);
	QCPP_CALL(589773, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:150
void ad_zombiek_standE17 ()
{
	QCPP_ENTERF(17871, 2);
	// void() ad_zombiek_standE17 =[ $idled2,  ad_zombiek_standE18 ] {ad_ai_stand();};
	QCPP_STATE(239.0f, G->ad_zombiek_standE18);
	QCPP_CALL(589776, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:151
void ad_zombiek_standE18 ()
{
	QCPP_ENTERF(17872, 2);
	// void() ad_zombiek_standE18 =[ $idled3,  ad_zombiek_standE19 ] {ad_ai_stand();};
	QCPP_STATE(240.0f, G->ad_zombiek_standE19);
	QCPP_CALL(589779, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:152
void ad_zombiek_standE19 ()
{
	QCPP_ENTERF(17873, 2);
	// void() ad_zombiek_standE19 =[ $idled4,  ad_zombiek_standE20 ] {ad_ai_stand();};
	QCPP_STATE(241.0f, G->ad_zombiek_standE20);
	QCPP_CALL(589782, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:153
void ad_zombiek_standE20 ()
{
	QCPP_ENTERF(17874, 2);
	// void() ad_zombiek_standE20 =[ $idled5,  ad_zombiek_standE21 ] {ad_ai_stand();};
	QCPP_STATE(242.0f, G->ad_zombiek_standE21);
	QCPP_CALL(589785, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:154
void ad_zombiek_standE21 ()
{
	QCPP_ENTERF(17875, 2);
	// void() ad_zombiek_standE21 =[ $idled6,  ad_zombiek_standE22 ] {ad_ai_stand();};
	QCPP_STATE(243.0f, G->ad_zombiek_standE22);
	QCPP_CALL(589788, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:155
void ad_zombiek_standE22 ()
{
	QCPP_ENTERF(17876, 2);
	// void() ad_zombiek_standE22 =[ $idled7,  ad_zombiek_standE23 ] {ad_ai_stand();};
	QCPP_STATE(244.0f, G->ad_zombiek_standE23);
	QCPP_CALL(589791, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:156
void ad_zombiek_standE23 ()
{
	QCPP_ENTERF(17877, 2);
	// void() ad_zombiek_standE23 =[ $idled8,  ad_zombiek_standE24 ] {ad_ai_stand();};
	QCPP_STATE(245.0f, G->ad_zombiek_standE24);
	QCPP_CALL(589794, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:157
void ad_zombiek_standE24 ()
{
	QCPP_ENTERF(17878, 2);
	// void() ad_zombiek_standE24 =[ $idled9,  ad_zombiek_standE25 ] {ad_ai_stand();};
	QCPP_STATE(246.0f, G->ad_zombiek_standE25);
	QCPP_CALL(589797, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:158
void ad_zombiek_standE25 ()
{
	QCPP_ENTERF(17879, 2);
	// void() ad_zombiek_standE25 =[ $idled10,  ad_zombiek_standE26 ] {ad_ai_stand();};
	QCPP_STATE(247.0f, G->ad_zombiek_standE26);
	QCPP_CALL(589800, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:159
void ad_zombiek_standE26 ()
{
	QCPP_ENTERF(17880, 2);
	// void() ad_zombiek_standE26 =[ $idled11,  ad_zombiek_standE27 ] {ad_ai_stand();};
	QCPP_STATE(248.0f, G->ad_zombiek_standE27);
	QCPP_CALL(589803, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:160
void ad_zombiek_standE27 ()
{
	QCPP_ENTERF(17881, 2);
	// void() ad_zombiek_standE27 =[ $idled12,  ad_zombiek_standE28 ] {ad_ai_stand();};
	QCPP_STATE(249.0f, G->ad_zombiek_standE28);
	QCPP_CALL(589806, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:161
void ad_zombiek_standE28 ()
{
	QCPP_ENTERF(17882, 2);
	// void() ad_zombiek_standE28 =[ $idled13,  ad_zombiek_standE29 ] {ad_ai_stand();};
	QCPP_STATE(250.0f, G->ad_zombiek_standE29);
	QCPP_CALL(589809, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:162
void ad_zombiek_standE29 ()
{
	QCPP_ENTERF(17883, 2);
	// void() ad_zombiek_standE29 =[ $idled14,  ad_zombiek_standE30 ] {ad_ai_stand();};
	QCPP_STATE(251.0f, G->ad_zombiek_standE30);
	QCPP_CALL(589812, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:163
void ad_zombiek_standE30 ()
{
	QCPP_ENTERF(17884, 2);
	// void() ad_zombiek_standE30 =[ $idled15,  ad_zombiek_stand1 ] {ad_ai_stand();};
	QCPP_STATE(252.0f, G->ad_zombiek_stand1);
	QCPP_CALL(589815, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:166
void ad_zombiek_stand1 ()
{
	QCPP_ENTERF(17885, 2);
	// void() ad_zombiek_stand1 =[ $stand1,  ad_zombiek_stand2 ] {ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_zombiek_stand2);
	QCPP_CALL(589818, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:167
void ad_zombiek_stand2 ()
{
	QCPP_ENTERF(17886, 2);
	// void() ad_zombiek_stand2 =[ $stand2,  ad_zombiek_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_zombiek_stand3);
	QCPP_CALL(589821, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:168
void ad_zombiek_stand3 ()
{
	QCPP_ENTERF(17887, 2);
	// void() ad_zombiek_stand3 =[ $stand3,  ad_zombiek_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_zombiek_stand4);
	QCPP_CALL(589824, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:169
void ad_zombiek_stand4 ()
{
	QCPP_ENTERF(17888, 2);
	// void() ad_zombiek_stand4 =[ $stand4,  ad_zombiek_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_zombiek_stand5);
	QCPP_CALL(589827, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:170
void ad_zombiek_stand5 ()
{
	QCPP_ENTERF(17889, 2);
	// void() ad_zombiek_stand5 =[ $stand5,  ad_zombiek_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_zombiek_stand6);
	QCPP_CALL(589830, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:171
void ad_zombiek_stand6 ()
{
	QCPP_ENTERF(17890, 2);
	// void() ad_zombiek_stand6 =[ $stand6,  ad_zombiek_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_zombiek_stand7);
	QCPP_CALL(589833, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:172
void ad_zombiek_stand7 ()
{
	QCPP_ENTERF(17891, 2);
	// void() ad_zombiek_stand7 =[ $stand7,  ad_zombiek_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_zombiek_stand8);
	QCPP_CALL(589836, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:173
void ad_zombiek_stand8 ()
{
	QCPP_ENTERF(17892, 2);
	// void() ad_zombiek_stand8 =[ $stand8,  ad_zombiek_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_zombiek_stand9);
	QCPP_CALL(589839, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:174
void ad_zombiek_stand9 ()
{
	QCPP_ENTERF(17893, 2);
	// void() ad_zombiek_stand9 =[ $stand9,  ad_zombiek_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_zombiek_stand10);
	QCPP_CALL(589842, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:175
void ad_zombiek_stand10 ()
{
	QCPP_ENTERF(17894, 2);
	// void() ad_zombiek_stand10 =[ $stand10,  ad_zombiek_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_zombiek_stand11);
	QCPP_CALL(589845, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:176
void ad_zombiek_stand11 ()
{
	QCPP_ENTERF(17895, 2);
	// void() ad_zombiek_stand11 =[ $stand11,  ad_zombiek_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_zombiek_stand12);
	QCPP_CALL(589848, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:177
void ad_zombiek_stand12 ()
{
	QCPP_ENTERF(17896, 2);
	// void() ad_zombiek_stand12 =[ $stand12,  ad_zombiek_stand13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_zombiek_stand13);
	QCPP_CALL(589851, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:178
void ad_zombiek_stand13 ()
{
	QCPP_ENTERF(17897, 2);
	// void() ad_zombiek_stand13 =[ $stand13,  ad_zombiek_stand14 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_zombiek_stand14);
	QCPP_CALL(589854, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:179
void ad_zombiek_stand14 ()
{
	QCPP_ENTERF(17898, 2);
	// void() ad_zombiek_stand14 =[ $stand14,  ad_zombiek_stand15 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_zombiek_stand15);
	QCPP_CALL(589857, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:180
void ad_zombiek_stand15 ()
{
	QCPP_ENTERF(17899, 6);
	// void() ad_zombiek_stand15 =[ $stand15,  ad_zombiek_stand1 ] {
	QCPP_STATE(14.0f, G->ad_zombiek_stand1);
	// self.ad_idlebusy = ad_FALSE;
	QSETF(G->self, fld::ad_idlebusy, 589860, 0.0f);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 589862, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		QSETF(G->self, fld::ad_idlebusy, 589867, G->TRUE_);
		// self.lefty = self.lip;
		QSETF(G->self, fld::lefty, 589870, E(G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*4);}
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(G->self)->lefty == E(G->self)->lip)) break;
			F(OFS_RETURN) = qbi::rint(qbi::random() * 4.0f);
			QSETF(G->self, fld::lefty, 589879, F(OFS_RETURN));
		}
		// self.lip = self.lefty;
		QSETF(G->self, fld::lip, 589883, E(G->self)->lefty);
		// if (self.lip < 1) self.think = ad_zombiek_standB1;    // Pick brains!
		if (E(G->self)->lip < 1.0f)
		{
			QSETI(G->self, fld::think, 589888, G->ad_zombiek_standB1);
			// else if (self.lip < 2) self.think = ad_zombiek_standE1; // Look BOTH
		}
		else if (E(G->self)->lip < 2.0f)
		{
			QSETI(G->self, fld::think, 589894, G->ad_zombiek_standE1);
			// else if (self.lip < 3) self.think = ad_zombiek_standC1; // Look LEFT
		}
		else if (E(G->self)->lip < 3.0f)
		{
			QSETI(G->self, fld::think, 589900, G->ad_zombiek_standC1);
			// else self.think = ad_zombiek_standD1;          // Look RIGHT
		}
		else
		{
			QSETI(G->self, fld::think, 589903, G->ad_zombiek_standD1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:198
void ad_zombiek_walk1 ()
{
	QCPP_ENTERF(17900, 7);
	// void() ad_zombiek_walk1 =[ $walk1,  ad_zombiek_walk2 ] {
	QCPP_STATE(15.0f, G->ad_zombiek_walk2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_walk(1);};
	QSETF(G->self, fld::ad_inpain, 589908, 0.0f);
	QSETF(G->self, fld::solid, 589910, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_walk(1.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:200
void ad_zombiek_walk2 ()
{
	QCPP_ENTERF(17901, 3);
	// void() ad_zombiek_walk2 =[ $walk2,  ad_zombiek_walk3 ] {ad_ai_walk(1);};
	QCPP_STATE(16.0f, G->ad_zombiek_walk3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589917, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:201
void ad_zombiek_walk3 ()
{
	QCPP_ENTERF(17902, 3);
	// void() ad_zombiek_walk3 =[ $walk3,  ad_zombiek_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_zombiek_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(589921, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:202
void ad_zombiek_walk4 ()
{
	QCPP_ENTERF(17903, 3);
	// void() ad_zombiek_walk4 =[ $walk4,  ad_zombiek_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(18.0f, G->ad_zombiek_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(589925, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:203
void ad_zombiek_walk5 ()
{
	QCPP_ENTERF(17904, 3);
	// void() ad_zombiek_walk5 =[ $walk5,  ad_zombiek_walk6 ] {ad_ai_walk(2);};
	QCPP_STATE(19.0f, G->ad_zombiek_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(589929, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:204
void ad_zombiek_walk6 ()
{
	QCPP_ENTERF(17905, 3);
	// void() ad_zombiek_walk6 =[ $walk6,  ad_zombiek_walk7 ] {ad_ai_walk(1);};
	QCPP_STATE(20.0f, G->ad_zombiek_walk7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589933, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:205
void ad_zombiek_walk7 ()
{
	QCPP_ENTERF(17906, 3);
	// void() ad_zombiek_walk7 =[ $walk7,  ad_zombiek_walk8 ] {ad_ai_walk(1);};
	QCPP_STATE(21.0f, G->ad_zombiek_walk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589937, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:206
void ad_zombiek_walk8 ()
{
	QCPP_ENTERF(17907, 3);
	// void() ad_zombiek_walk8 =[ $walk8,  ad_zombiek_walk9 ] {ad_ai_walk(1);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(22.0f, G->ad_zombiek_walk9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589941, 1, qct::ad_ai_walk);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(589943, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:207
void ad_zombiek_walk9 ()
{
	QCPP_ENTERF(17908, 3);
	// void() ad_zombiek_walk9 =[ $walk9,  ad_zombiek_walk10] {ad_ai_walk(1);};
	QCPP_STATE(23.0f, G->ad_zombiek_walk10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589947, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:208
void ad_zombiek_walk10 ()
{
	QCPP_ENTERF(17909, 3);
	// void() ad_zombiek_walk10 =[ $walk10, ad_zombiek_walk11] {ad_ai_walk(1);};
	QCPP_STATE(24.0f, G->ad_zombiek_walk11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589951, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:209
void ad_zombiek_walk11 ()
{
	QCPP_ENTERF(17910, 3);
	// void() ad_zombiek_walk11 =[ $walk11, ad_zombiek_walk12] {ad_ai_walk(1);};
	QCPP_STATE(25.0f, G->ad_zombiek_walk12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589955, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:210
void ad_zombiek_walk12 ()
{
	QCPP_ENTERF(17911, 3);
	// void() ad_zombiek_walk12 =[ $walk12, ad_zombiek_walk13] {ad_ai_walk(1);ad_monster_footstep(ad_TRUE);}; // Scrapping Clubfoot
	QCPP_STATE(26.0f, G->ad_zombiek_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589959, 1, qct::ad_ai_walk);
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(589961, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:211
void ad_zombiek_walk13 ()
{
	QCPP_ENTERF(17912, 3);
	// void() ad_zombiek_walk13 =[ $walk13, ad_zombiek_walk14] {ad_ai_walk(1);};
	QCPP_STATE(27.0f, G->ad_zombiek_walk14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589965, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:212
void ad_zombiek_walk14 ()
{
	QCPP_ENTERF(17913, 3);
	// void() ad_zombiek_walk14 =[ $walk14, ad_zombiek_walk1 ] {ad_zombiek_sound(2);ad_ai_walk(1);};
	QCPP_STATE(28.0f, G->ad_zombiek_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(589969, 1, qct::ad_zombiek_sound);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(589971, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:215
void ad_zombiek_run1 ()
{
	QCPP_ENTERF(17914, 7);
	// void() ad_zombiek_run1  =[ $run1,  ad_zombiek_run2 ] {
	QCPP_STATE(29.0f, G->ad_zombiek_run2);
	// self.ad_inpain = 0; self.solid = ad_SOLID_SLIDEBOX; ad_ai_run(12);};
	QSETF(G->self, fld::ad_inpain, 589974, 0.0f);
	QSETF(G->self, fld::solid, 589976, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	qc::ad_ai_run(12.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:217
void ad_zombiek_run2 ()
{
	QCPP_ENTERF(17915, 3);
	// void() ad_zombiek_run2  =[ $run2,  ad_zombiek_run3 ] {ad_ai_run(12);};
	QCPP_STATE(30.0f, G->ad_zombiek_run3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(589983, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:218
void ad_zombiek_run3 ()
{
	QCPP_ENTERF(17916, 3);
	// void() ad_zombiek_run3  =[ $run3,  ad_zombiek_run4 ] {ad_ai_run(13);};
	QCPP_STATE(31.0f, G->ad_zombiek_run4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(589987, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:219
void ad_zombiek_run4 ()
{
	QCPP_ENTERF(17917, 3);
	// void() ad_zombiek_run4  =[ $run4,  ad_zombiek_run5 ] {ad_ai_run(12);};
	QCPP_STATE(32.0f, G->ad_zombiek_run5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(589991, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:220
void ad_zombiek_run5 ()
{
	QCPP_ENTERF(17918, 3);
	// void() ad_zombiek_run5  =[ $run5,  ad_zombiek_run6 ] {ad_ai_run(12);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(33.0f, G->ad_zombiek_run6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(589995, 1, qct::ad_ai_run);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(589997, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:221
void ad_zombiek_run6 ()
{
	QCPP_ENTERF(17919, 3);
	// void() ad_zombiek_run6  =[ $run6,  ad_zombiek_run7 ] {ad_ai_run(12);};
	QCPP_STATE(34.0f, G->ad_zombiek_run7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(590001, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:222
void ad_zombiek_run7 ()
{
	QCPP_ENTERF(17920, 3);
	// void() ad_zombiek_run7  =[ $run7,  ad_zombiek_run8 ] {ad_ai_run(12);};
	QCPP_STATE(35.0f, G->ad_zombiek_run8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(590005, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:223
void ad_zombiek_run8 ()
{
	QCPP_ENTERF(17921, 3);
	// void() ad_zombiek_run8  =[ $run8,  ad_zombiek_run9 ] {ad_ai_run(11);};
	QCPP_STATE(36.0f, G->ad_zombiek_run9);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(590009, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:224
void ad_zombiek_run9 ()
{
	QCPP_ENTERF(17922, 3);
	// void() ad_zombiek_run9  =[ $run9,  ad_zombiek_run10 ] {ad_ai_run(14);};
	QCPP_STATE(37.0f, G->ad_zombiek_run10);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(590013, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:225
void ad_zombiek_run10 ()
{
	QCPP_ENTERF(17923, 3);
	// void() ad_zombiek_run10 =[ $run10,  ad_zombiek_run11 ] {ad_ai_run(13);};
	QCPP_STATE(38.0f, G->ad_zombiek_run11);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(590017, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:226
void ad_zombiek_run11 ()
{
	QCPP_ENTERF(17924, 3);
	// void() ad_zombiek_run11 =[ $run11,  ad_zombiek_run1 ] {ad_ai_run(11);
	QCPP_STATE(39.0f, G->ad_zombiek_run1);
	qc::ad_ai_run(11.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy clubfoot
	QSETF(G->self, fld::ad_steptype, 590022, G->AID_LAVA_NAILS_);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Normal zombie foot
	QSETF(G->self, fld::ad_steptype, 590026, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:235
void ad_zombiek_attb1 ()
{
	QCPP_ENTERF(17925, 2);
	// void() ad_zombiek_attb1 =[ $attb2,  ad_zombiek_attb6 ] {ad_ai_face();};
	QCPP_STATE(172.0f, G->ad_zombiek_attb6);
	QCPP_CALL(590030, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:236
void ad_zombiek_attb6 ()
{
	QCPP_ENTERF(17926, 2);
	// void() ad_zombiek_attb6 =[ $attb6,  ad_zombiek_attb8 ] {ad_ai_face();};
	QCPP_STATE(176.0f, G->ad_zombiek_attb8);
	QCPP_CALL(590033, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:237
void ad_zombiek_attb8 ()
{
	QCPP_ENTERF(17927, 2);
	// void() ad_zombiek_attb8 =[ $attb8,  ad_zombiek_attb9 ] {ad_ai_face();ad_zombiek_sound(7);};
	QCPP_STATE(178.0f, G->ad_zombiek_attb9);
	QCPP_CALL(590036, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(590038, 1, qct::ad_zombiek_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:238
void ad_zombiek_attb9 ()
{
	QCPP_ENTERF(17928, 2);
	// void() ad_zombiek_attb9 =[ $attb9,  ad_zombiek_attb10] {ad_ai_face();};
	QCPP_STATE(179.0f, G->ad_zombiek_attb10);
	QCPP_CALL(590041, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:239
void ad_zombiek_attb10 ()
{
	QCPP_ENTERF(17929, 2);
	// void() ad_zombiek_attb10=[ $attb10, ad_zombiek_attb11] {ad_ai_face();ad_ai_melee();};
	QCPP_STATE(180.0f, G->ad_zombiek_attb11);
	QCPP_CALL(590044, 0, qct::ad_ai_face);
	QCPP_CALL(590045, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:240
void ad_zombiek_attb11 ()
{
	QCPP_ENTERF(17930, 2);
	// void() ad_zombiek_attb11=[ $attb11, ad_zombiek_attb12] {ad_ai_melee();};
	QCPP_STATE(181.0f, G->ad_zombiek_attb12);
	QCPP_CALL(590048, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:241
void ad_zombiek_attb12 ()
{
	QCPP_ENTERF(17931, 2);
	// void() ad_zombiek_attb12=[ $attb12, ad_zombiek_attb13] {ad_ai_melee();};
	QCPP_STATE(182.0f, G->ad_zombiek_attb13);
	QCPP_CALL(590051, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:242
void ad_zombiek_attb13 ()
{
	QCPP_ENTERF(17932, 2);
	// void() ad_zombiek_attb13=[ $attb13, ad_zombiek_attb14] {};
	QCPP_STATE(183.0f, G->ad_zombiek_attb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:243
void ad_zombiek_attb14 ()
{
	QCPP_ENTERF(17933, 2);
	// void() ad_zombiek_attb14=[ $attb14, ad_zombiek_attb15] {};
	QCPP_STATE(184.0f, G->ad_zombiek_attb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:244
void ad_zombiek_attb15 ()
{
	QCPP_ENTERF(17934, 2);
	// void() ad_zombiek_attb15=[ $attb15, ad_zombiek_attb16] {};
	QCPP_STATE(185.0f, G->ad_zombiek_attb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:245
void ad_zombiek_attb16 ()
{
	QCPP_ENTERF(17935, 2);
	// void() ad_zombiek_attb16=[ $attb16, ad_zombiek_attb17] {};
	QCPP_STATE(186.0f, G->ad_zombiek_attb17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:246
void ad_zombiek_attb17 ()
{
	QCPP_ENTERF(17936, 2);
	// void() ad_zombiek_attb17=[ $attb17, ad_zombiek_run1 ] {};
	QCPP_STATE(187.0f, G->ad_zombiek_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:251
void ad_zombiek_attc1 ()
{
	QCPP_ENTERF(17937, 2);
	// void() ad_zombiek_attc1 =[ $attc2,  ad_zombiek_attc4 ] {ad_ai_face();};
	QCPP_STATE(189.0f, G->ad_zombiek_attc4);
	QCPP_CALL(590064, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:252
void ad_zombiek_attc4 ()
{
	QCPP_ENTERF(17938, 2);
	// void() ad_zombiek_attc4 =[ $attc4,  ad_zombiek_attc5 ] {ad_ai_face();};
	QCPP_STATE(191.0f, G->ad_zombiek_attc5);
	QCPP_CALL(590067, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:253
void ad_zombiek_attc5 ()
{
	QCPP_ENTERF(17939, 3);
	// void() ad_zombiek_attc5 =[ $attc5,  ad_zombiek_attc6 ] {ad_zombiek_sound(7); ad_ai_face();};
	QCPP_STATE(192.0f, G->ad_zombiek_attc6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(590071, 1, qct::ad_zombiek_sound);
	QCPP_CALL(590072, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:254
void ad_zombiek_attc6 ()
{
	QCPP_ENTERF(17940, 2);
	// void() ad_zombiek_attc6 =[ $attc6,  ad_zombiek_attc7 ] {ad_ai_face();};
	QCPP_STATE(193.0f, G->ad_zombiek_attc7);
	QCPP_CALL(590075, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:255
void ad_zombiek_attc7 ()
{
	QCPP_ENTERF(17941, 2);
	// void() ad_zombiek_attc7 =[ $attc7,  ad_zombiek_attc8 ] {ad_ai_face();ad_ai_melee();};
	QCPP_STATE(194.0f, G->ad_zombiek_attc8);
	QCPP_CALL(590078, 0, qct::ad_ai_face);
	QCPP_CALL(590079, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:256
void ad_zombiek_attc8 ()
{
	QCPP_ENTERF(17942, 2);
	// void() ad_zombiek_attc8 =[ $attc8,  ad_zombiek_attc9 ] {ad_ai_melee();};
	QCPP_STATE(195.0f, G->ad_zombiek_attc9);
	QCPP_CALL(590082, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:257
void ad_zombiek_attc9 ()
{
	QCPP_ENTERF(17943, 2);
	// void() ad_zombiek_attc9 =[ $attc9,  ad_zombiek_attc10] {ad_ai_melee();};
	QCPP_STATE(196.0f, G->ad_zombiek_attc10);
	QCPP_CALL(590085, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:258
void ad_zombiek_attc10 ()
{
	QCPP_ENTERF(17944, 2);
	// void() ad_zombiek_attc10=[ $attc10, ad_zombiek_attc11] {};
	QCPP_STATE(197.0f, G->ad_zombiek_attc11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:259
void ad_zombiek_attc11 ()
{
	QCPP_ENTERF(17945, 2);
	// void() ad_zombiek_attc11=[ $attc11, ad_zombiek_attc12] {};
	QCPP_STATE(198.0f, G->ad_zombiek_attc12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:260
void ad_zombiek_attc12 ()
{
	QCPP_ENTERF(17946, 2);
	// void() ad_zombiek_attc12=[ $attc12, ad_zombiek_attc13] {};
	QCPP_STATE(199.0f, G->ad_zombiek_attc13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:261
void ad_zombiek_attc13 ()
{
	QCPP_ENTERF(17947, 2);
	// void() ad_zombiek_attc13=[ $attc13, ad_zombiek_attc14] {};
	QCPP_STATE(200.0f, G->ad_zombiek_attc14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:262
void ad_zombiek_attc14 ()
{
	QCPP_ENTERF(17948, 2);
	// void() ad_zombiek_attc14=[ $attc14, ad_zombiek_run1 ] {};
	QCPP_STATE(201.0f, G->ad_zombiek_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:266
void ad_zombiek_melee ()
{
	QCPP_ENTERF(17949, 1);
	int t0;
	glm::vec3 ad_before;
	// ad_ai_face ();  // Turn towards enemy target
	qc::ad_ai_face();
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	QSETF(G->self, fld::vr_melee_time, 590098, G->time);
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = E(G->self)->origin;
	// ad_walkmove (self.ideal_yaw, 20);
	qc::ad_walkmove(E(G->self)->ideal_yaw, 20.0f);
	// VR_MeleeSpace_Step(ad_before);
	qc::VR_MeleeSpace_Step(ad_before);
	// if (random() < 0.5) ad_zombiek_attb1(); // Stationary over arm swing
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::ad_zombiek_attb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_zombiek_attc1();     // Stationary sideways swing
	qc::ad_zombiek_attc1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:283
void ad_zombiek_JumpTouch ()
{
	QCPP_ENTERF(17950, 3);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	QSETI(G->self, fld::touch, 590119, G->ad_SUB_Null);
	// self.think = self.ad_th_jumpexit; // Exit frame
	QSETI(G->self, fld::think, 590122, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	QSETI(G->self, fld::ad_jumptouch, 590124, G->other);
	// if ( ad_CanDamage(other, self) ) {
	t0 = qc::ad_CanDamage(G->other, G->self) != 0.0f;
	if (QI(t0))
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 10.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E(G->self)->count < 2.0f)
			{
				QSETI(G->self, fld::think, 590170, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	QSETF(G->self, fld::nextthink, 590173, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:318
void ad_zombiek_jump1 ()
{
	QCPP_ENTERF(17951, 3);
	// void() ad_zombiek_jump1 =[ $atta1,  ad_zombiek_jump2 ] {ad_ai_charge(12);
	QCPP_STATE(152.0f, G->ad_zombiek_jump2);
	qc::ad_ai_charge(12.0f);
	// self.jump_flag = time + ad_MONAI_JUMPZOMBTIME;
	QSETF(G->self, fld::jump_flag, 590180, G->time + G->VR_ATT_DAGGER_);
	// ad_zombiek_sound(3); // Moan about jumping forward
	qc::ad_zombiek_sound(3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:322
void ad_zombiek_jump2 ()
{
	QCPP_ENTERF(17952, 3);
	// void() ad_zombiek_jump2 =[ $atta2,  ad_zombiek_jump3 ] {ad_ai_charge(16);};
	QCPP_STATE(153.0f, G->ad_zombiek_jump3);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(590187, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:323
void ad_zombiek_jump3 ()
{
	QCPP_ENTERF(17953, 2);
	float t0;
	int t1;
	glm::vec3 v0;
	// void() ad_zombiek_jump3 =[ $atta3,  ad_zombiek_jump4 ] {
	QCPP_STATE(154.0f, G->ad_zombiek_jump4);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPZOMBTIME;
	QSETF(G->self, fld::jump_flag, 590192, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_zombiek_JumpTouch;
	QSETI(G->self, fld::touch, 590194, G->ad_zombiek_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = (v_forward*(self.ad_jumpdist_x + random()*50)) + ('0 0 1'*self.ad_jumpdist_z);
	t0 = E(G->self)->ad_jumpdist.x;
	t1 = QI(qbi::random() * 50.0f);
	v0 = G->v_forward * (t0 + QF(t1));
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->ad_jumpdist.z);
	QSETV3(G->self, fld::velocity, 590206, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 590210, E(G->self)->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 590216, t0);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 590219, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:335
void ad_zombiek_jump4 ()
{
	QCPP_ENTERF(17954, 2);
	// void() ad_zombiek_jump4 =[ $atta4,  ad_zombiek_jump5 ] {ad_ai_face();};
	QCPP_STATE(155.0f, G->ad_zombiek_jump5);
	QCPP_CALL(590223, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:336
void ad_zombiek_jump5 ()
{
	QCPP_ENTERF(17955, 2);
	// void() ad_zombiek_jump5 =[ $atta5,  ad_zombiek_jump6 ] {ad_ai_face();};
	QCPP_STATE(156.0f, G->ad_zombiek_jump6);
	QCPP_CALL(590226, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:337
void ad_zombiek_jump6 ()
{
	QCPP_ENTERF(17956, 2);
	// void() ad_zombiek_jump6 =[ $atta6,  ad_zombiek_jump6 ] {ad_ai_face();};
	QCPP_STATE(157.0f, G->ad_zombiek_jump6);
	QCPP_CALL(590229, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:338
void ad_zombiek_jump7 ()
{
	QCPP_ENTERF(17957, 2);
	// void() ad_zombiek_jump7 =[ $atta7,  ad_zombiek_jump7 ] {ad_ai_face();};
	QCPP_STATE(158.0f, G->ad_zombiek_jump7);
	QCPP_CALL(590232, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:339
void ad_zombiek_jump8 ()
{
	QCPP_ENTERF(17958, 2);
	float t0, t1;
	// void() ad_zombiek_jump8 =[ $atta8,  ad_zombiek_jump9 ] {ad_ai_face();
	QCPP_STATE(159.0f, G->ad_zombiek_jump9);
	qc::ad_ai_face();
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(E(G->self)->oldorigin, E(G->self)->origin);
	}
	if (t0 || t1)
	{
		// if (!checkbottom(self)) {
		t0 = QBUILTINF(qb::checkbottom, G->self);
		if (!QI(t0))
		{
			// self.ideal_yaw = random() * 360;  //random jump angle
			t0 = qbi::random() * 360.0f;
			QSETF(G->self, fld::ideal_yaw, 590252, t0);
			// self.think = ad_zombiek_jump3;
			QSETI(G->self, fld::think, 590254, G->ad_zombiek_jump3);
		}
		// self.oldorigin = self.origin;
	}
	QSETV3(G->self, fld::oldorigin, 590257, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:352
void ad_zombiek_jump9 ()
{
	QCPP_ENTERF(17959, 2);
	// void() ad_zombiek_jump9 =[ $atta9,  ad_zombiek_jump10] {ad_ai_melee();};
	QCPP_STATE(160.0f, G->ad_zombiek_jump10);
	QCPP_CALL(590261, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:353
void ad_zombiek_jump10 ()
{
	QCPP_ENTERF(17960, 2);
	// void() ad_zombiek_jump10=[ $atta10, ad_zombiek_jump11] {ad_ai_melee();};
	QCPP_STATE(161.0f, G->ad_zombiek_jump11);
	QCPP_CALL(590264, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:354
void ad_zombiek_jump11 ()
{
	QCPP_ENTERF(17961, 2);
	// void() ad_zombiek_jump11=[ $atta11, ad_zombiek_jump12] {};
	QCPP_STATE(162.0f, G->ad_zombiek_jump12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:355
void ad_zombiek_jump12 ()
{
	QCPP_ENTERF(17962, 2);
	float t0;
	// void() ad_zombiek_jump12=[ $atta12, ad_zombiek_jump13] {
	QCPP_STATE(163.0f, G->ad_zombiek_jump13);
	// if (random() < 0.5) self.think = ad_zombiek_jump15;}; // quick recovery
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::think, 590272, G->ad_zombiek_jump15);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:357
void ad_zombiek_jump13 ()
{
	QCPP_ENTERF(17963, 2);
	// void() ad_zombiek_jump13=[ $atta13, ad_zombiek_jump14] {};
	QCPP_STATE(164.0f, G->ad_zombiek_jump14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:358
void ad_zombiek_jump14 ()
{
	QCPP_ENTERF(17964, 2);
	// void() ad_zombiek_jump14=[ $atta14, ad_zombiek_jump16] {};
	QCPP_STATE(165.0f, G->ad_zombiek_jump16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:359
void ad_zombiek_jump15 ()
{
	QCPP_ENTERF(17965, 2);
	// void() ad_zombiek_jump15=[ $atta15, ad_zombiek_jump16] {};
	QCPP_STATE(166.0f, G->ad_zombiek_jump16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:360
void ad_zombiek_jump16 ()
{
	QCPP_ENTERF(17966, 2);
	// void() ad_zombiek_jump16=[ $atta16, ad_zombiek_jump18] {};
	QCPP_STATE(167.0f, G->ad_zombiek_jump18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:361
void ad_zombiek_jump18 ()
{
	QCPP_ENTERF(17967, 2);
	// void() ad_zombiek_jump18=[ $atta18, ad_zombiek_run1 ] {ad_ai_resetangles();};
	QCPP_STATE(169.0f, G->ad_zombiek_run1);
	QCPP_CALL(590284, 0, qct::ad_ai_resetangles);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:366
void ad_zombiek_paina1 ()
{
	QCPP_ENTERF(17968, 3);
	// void() ad_zombiek_paina1 =[ $paina1,  ad_zombiek_paina2 ] {ad_zombiek_sound(4);ad_ai_painforward(8);};
	QCPP_STATE(40.0f, G->ad_zombiek_paina2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590288, 1, qct::ad_zombiek_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(590290, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:367
void ad_zombiek_paina2 ()
{
	QCPP_ENTERF(17969, 3);
	// void() ad_zombiek_paina2 =[ $paina2,  ad_zombiek_paina3 ] {ad_ai_painforward(3);};
	QCPP_STATE(41.0f, G->ad_zombiek_paina3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590294, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:368
void ad_zombiek_paina3 ()
{
	QCPP_ENTERF(17970, 3);
	// void() ad_zombiek_paina3 =[ $paina3,  ad_zombiek_paina4 ] {ad_ai_painforward(3);};
	QCPP_STATE(42.0f, G->ad_zombiek_paina4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590298, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:369
void ad_zombiek_paina4 ()
{
	QCPP_ENTERF(17971, 3);
	// void() ad_zombiek_paina4 =[ $paina4,  ad_zombiek_paina5 ] {ad_ai_painforward(3);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(43.0f, G->ad_zombiek_paina5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590302, 1, qct::ad_ai_painforward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(590304, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:370
void ad_zombiek_paina5 ()
{
	QCPP_ENTERF(17972, 3);
	// void() ad_zombiek_paina5 =[ $paina5,  ad_zombiek_paina6 ] {ad_ai_painforward(3);};
	QCPP_STATE(44.0f, G->ad_zombiek_paina6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590308, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:371
void ad_zombiek_paina6 ()
{
	QCPP_ENTERF(17973, 3);
	// void() ad_zombiek_paina6 =[ $paina6,  ad_zombiek_paina7 ] {ad_ai_painforward(3);};
	QCPP_STATE(45.0f, G->ad_zombiek_paina7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590312, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:372
void ad_zombiek_paina7 ()
{
	QCPP_ENTERF(17974, 3);
	// void() ad_zombiek_paina7 =[ $paina7,  ad_zombiek_paina8 ] {ad_ai_painforward(3);};
	QCPP_STATE(46.0f, G->ad_zombiek_paina8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590316, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:373
void ad_zombiek_paina8 ()
{
	QCPP_ENTERF(17975, 3);
	// void() ad_zombiek_paina8 =[ $paina8,  ad_zombiek_paina9 ] {ad_ai_painforward(3);};
	QCPP_STATE(47.0f, G->ad_zombiek_paina9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590320, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:374
void ad_zombiek_paina9 ()
{
	QCPP_ENTERF(17976, 3);
	// void() ad_zombiek_paina9 =[ $paina9,  ad_zombiek_paina10 ] {ad_ai_painforward(2);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(48.0f, G->ad_zombiek_paina10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590324, 1, qct::ad_ai_painforward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(590326, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:375
void ad_zombiek_paina10 ()
{
	QCPP_ENTERF(17977, 3);
	// void() ad_zombiek_paina10 =[ $paina10,  ad_zombiek_paina11 ] {ad_ai_painforward(1);};
	QCPP_STATE(49.0f, G->ad_zombiek_paina11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590330, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:376
void ad_zombiek_paina11 ()
{
	QCPP_ENTERF(17978, 3);
	// void() ad_zombiek_paina11 =[ $paina11,  ad_zombiek_paina12 ] {ad_ai_painforward(2);};
	QCPP_STATE(50.0f, G->ad_zombiek_paina12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590334, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:377
void ad_zombiek_paina12 ()
{
	QCPP_ENTERF(17979, 3);
	// void() ad_zombiek_paina12 =[ $paina12,  ad_zombiek_run1 ] {ad_ai_painforward(1);self.ad_inpain = 0;};
	QCPP_STATE(51.0f, G->ad_zombiek_run1);
	qc::ad_ai_painforward(1.0f);
	QSETF(G->self, fld::ad_inpain, 590339, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:380
void ad_zombiek_painb1 ()
{
	QCPP_ENTERF(17980, 3);
	// void() ad_zombiek_painb1 =[ $painb1,  ad_zombiek_painb2 ] {ad_zombiek_sound(4);ad_ai_painforward(8);};
	QCPP_STATE(52.0f, G->ad_zombiek_painb2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590344, 1, qct::ad_zombiek_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(590346, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:381
void ad_zombiek_painb2 ()
{
	QCPP_ENTERF(17981, 3);
	// void() ad_zombiek_painb2 =[ $painb2,  ad_zombiek_painb3 ] {ad_ai_pain(1);};
	QCPP_STATE(53.0f, G->ad_zombiek_painb3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590350, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:382
void ad_zombiek_painb3 ()
{
	QCPP_ENTERF(17982, 3);
	// void() ad_zombiek_painb3 =[ $painb3,  ad_zombiek_painb4 ] {ad_ai_pain(1);};
	QCPP_STATE(54.0f, G->ad_zombiek_painb4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590354, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:383
void ad_zombiek_painb4 ()
{
	QCPP_ENTERF(17983, 3);
	// void() ad_zombiek_painb4 =[ $painb4,  ad_zombiek_painb5 ] {ad_ai_pain(1);};
	QCPP_STATE(55.0f, G->ad_zombiek_painb5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590358, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:384
void ad_zombiek_painb5 ()
{
	QCPP_ENTERF(17984, 3);
	// void() ad_zombiek_painb5 =[ $painb5,  ad_zombiek_painb6 ] {ad_ai_pain(1);};
	QCPP_STATE(56.0f, G->ad_zombiek_painb6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590362, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:385
void ad_zombiek_painb6 ()
{
	QCPP_ENTERF(17985, 3);
	// void() ad_zombiek_painb6 =[ $painb6,  ad_zombiek_painb7 ] {ad_ai_pain(2);};
	QCPP_STATE(57.0f, G->ad_zombiek_painb7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590366, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:386
void ad_zombiek_painb7 ()
{
	QCPP_ENTERF(17986, 3);
	// void() ad_zombiek_painb7 =[ $painb7,  ad_zombiek_painb8 ] {ad_ai_pain(2);};
	QCPP_STATE(58.0f, G->ad_zombiek_painb8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590370, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:387
void ad_zombiek_painb8 ()
{
	QCPP_ENTERF(17987, 3);
	// void() ad_zombiek_painb8 =[ $painb8,  ad_zombiek_painb9 ] {ad_ai_pain(4);};
	QCPP_STATE(59.0f, G->ad_zombiek_painb9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590374, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:388
void ad_zombiek_painb9 ()
{
	QCPP_ENTERF(17988, 3);
	// void() ad_zombiek_painb9 =[ $painb9,  ad_zombiek_painb10 ] {ad_ai_pain(4);};
	QCPP_STATE(60.0f, G->ad_zombiek_painb10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590378, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:389
void ad_zombiek_painb10 ()
{
	QCPP_ENTERF(17989, 3);
	// void() ad_zombiek_painb10 =[ $painb10,  ad_zombiek_painb11 ] {ad_ai_pain(4);};
	QCPP_STATE(61.0f, G->ad_zombiek_painb11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590382, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:390
void ad_zombiek_painb11 ()
{
	QCPP_ENTERF(17990, 3);
	// void() ad_zombiek_painb11 =[ $painb11,  ad_zombiek_painb12 ] {ad_ai_pain(2);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(62.0f, G->ad_zombiek_painb12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590386, 1, qct::ad_ai_pain);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(590388, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:391
void ad_zombiek_painb12 ()
{
	QCPP_ENTERF(17991, 3);
	// void() ad_zombiek_painb12 =[ $painb12,  ad_zombiek_painb13 ] {ad_ai_pain(2);};
	QCPP_STATE(63.0f, G->ad_zombiek_painb13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590392, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:392
void ad_zombiek_painb13 ()
{
	QCPP_ENTERF(17992, 3);
	// void() ad_zombiek_painb13 =[ $painb13,  ad_zombiek_painb14 ] {ad_ai_pain(3);};
	QCPP_STATE(64.0f, G->ad_zombiek_painb14);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590396, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:393
void ad_zombiek_painb14 ()
{
	QCPP_ENTERF(17993, 2);
	// void() ad_zombiek_painb14 =[ $painb14,  ad_zombiek_painb15 ] {};
	QCPP_STATE(65.0f, G->ad_zombiek_painb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:394
void ad_zombiek_painb15 ()
{
	QCPP_ENTERF(17994, 2);
	// void() ad_zombiek_painb15 =[ $painb15,  ad_zombiek_painb16 ] {};
	QCPP_STATE(66.0f, G->ad_zombiek_painb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:395
void ad_zombiek_painb16 ()
{
	QCPP_ENTERF(17995, 2);
	// void() ad_zombiek_painb16 =[ $painb16,  ad_zombiek_painb17 ] {};
	QCPP_STATE(67.0f, G->ad_zombiek_painb17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:396
void ad_zombiek_painb17 ()
{
	QCPP_ENTERF(17996, 2);
	// void() ad_zombiek_painb17 =[ $painb17,  ad_zombiek_painb18 ] {};
	QCPP_STATE(68.0f, G->ad_zombiek_painb18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:397
void ad_zombiek_painb18 ()
{
	QCPP_ENTERF(17997, 3);
	// void() ad_zombiek_painb18 =[ $painb18,  ad_zombiek_painb19 ] {ad_ai_painforward(3);};
	QCPP_STATE(69.0f, G->ad_zombiek_painb19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590408, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:398
void ad_zombiek_painb19 ()
{
	QCPP_ENTERF(17998, 3);
	// void() ad_zombiek_painb19 =[ $painb19,  ad_zombiek_painb20 ] {ad_ai_painforward(3);};
	QCPP_STATE(70.0f, G->ad_zombiek_painb20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590412, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:399
void ad_zombiek_painb20 ()
{
	QCPP_ENTERF(17999, 3);
	// void() ad_zombiek_painb20 =[ $painb20,  ad_zombiek_painb21 ] {ad_ai_painforward(3);};
	QCPP_STATE(71.0f, G->ad_zombiek_painb21);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590416, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:400
void ad_zombiek_painb21 ()
{
	QCPP_ENTERF(18000, 3);
	// void() ad_zombiek_painb21 =[ $painb21,  ad_zombiek_painb22 ] {ad_ai_painforward(3);};
	QCPP_STATE(72.0f, G->ad_zombiek_painb22);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590420, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:401
void ad_zombiek_painb22 ()
{
	QCPP_ENTERF(18001, 3);
	// void() ad_zombiek_painb22 =[ $painb22,  ad_zombiek_painb23 ] {ad_ai_painforward(3);};
	QCPP_STATE(73.0f, G->ad_zombiek_painb23);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590424, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:402
void ad_zombiek_painb23 ()
{
	QCPP_ENTERF(18002, 3);
	// void() ad_zombiek_painb23 =[ $painb23,  ad_zombiek_painb24 ] {ad_ai_painforward(3);};
	QCPP_STATE(74.0f, G->ad_zombiek_painb24);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590428, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:403
void ad_zombiek_painb24 ()
{
	QCPP_ENTERF(18003, 3);
	// void() ad_zombiek_painb24 =[ $painb24,  ad_zombiek_painb25 ] {ad_ai_painforward(3);};
	QCPP_STATE(75.0f, G->ad_zombiek_painb25);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590432, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:404
void ad_zombiek_painb25 ()
{
	QCPP_ENTERF(18004, 3);
	// void() ad_zombiek_painb25 =[ $painb25,  ad_zombiek_run1 ] {ad_ai_painforward(3);};
	QCPP_STATE(76.0f, G->ad_zombiek_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590436, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:407
void ad_zombiek_painc1 ()
{
	QCPP_ENTERF(18005, 3);
	// void() ad_zombiek_painc1 =[ $painc1,  ad_zombiek_painc2 ] {ad_zombiek_sound(4);ad_ai_painforward(8);};
	QCPP_STATE(77.0f, G->ad_zombiek_painc2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590440, 1, qct::ad_zombiek_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(590442, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:408
void ad_zombiek_painc2 ()
{
	QCPP_ENTERF(18006, 3);
	// void() ad_zombiek_painc2 =[ $painc2,  ad_zombiek_painc3 ] {ad_ai_painforward(6);};
	QCPP_STATE(78.0f, G->ad_zombiek_painc3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(590446, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:409
void ad_zombiek_painc3 ()
{
	QCPP_ENTERF(18007, 3);
	// void() ad_zombiek_painc3 =[ $painc3,  ad_zombiek_painc4 ] {ad_ai_painforward(5);};
	QCPP_STATE(79.0f, G->ad_zombiek_painc4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(590450, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:410
void ad_zombiek_painc4 ()
{
	QCPP_ENTERF(18008, 3);
	// void() ad_zombiek_painc4 =[ $painc4,  ad_zombiek_painc5 ] {ad_ai_painforward(7);ad_zombiek_sound(5);};
	QCPP_STATE(80.0f, G->ad_zombiek_painc5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(590454, 1, qct::ad_ai_painforward);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(590456, 1, qct::ad_zombiek_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:411
void ad_zombiek_painc5 ()
{
	QCPP_ENTERF(18009, 3);
	// void() ad_zombiek_painc5 =[ $painc5,  ad_zombiek_painc6 ] {ad_ai_painforward(6);};
	QCPP_STATE(81.0f, G->ad_zombiek_painc6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(590460, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:412
void ad_zombiek_painc6 ()
{
	QCPP_ENTERF(18010, 3);
	// void() ad_zombiek_painc6 =[ $painc6,  ad_zombiek_painc7 ] {ad_ai_painforward(3);};
	QCPP_STATE(82.0f, G->ad_zombiek_painc7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590464, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:413
void ad_zombiek_painc7 ()
{
	QCPP_ENTERF(18011, 3);
	// void() ad_zombiek_painc7 =[ $painc7,  ad_zombiek_painc8 ] {ad_ai_painforward(3);};
	QCPP_STATE(83.0f, G->ad_zombiek_painc8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590468, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:414
void ad_zombiek_painc8 ()
{
	QCPP_ENTERF(18012, 2);
	// void() ad_zombiek_painc8 =[ $painc8,  ad_zombiek_painc9 ] {};
	QCPP_STATE(84.0f, G->ad_zombiek_painc9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:415
void ad_zombiek_painc9 ()
{
	QCPP_ENTERF(18013, 2);
	// void() ad_zombiek_painc9 =[ $painc9,  ad_zombiek_painc10 ] {};
	QCPP_STATE(85.0f, G->ad_zombiek_painc10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:418
void ad_zombiek_painc10 ()
{
	QCPP_ENTERF(18014, 2);
	// void() ad_zombiek_painc10 =[ $painc10,  ad_zombiek_painc11 ] {};
	QCPP_STATE(86.0f, G->ad_zombiek_painc11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:419
void ad_zombiek_painc11 ()
{
	QCPP_ENTERF(18015, 2);
	// void() ad_zombiek_painc11 =[ $painc11,  ad_zombiek_painc12 ] {};
	QCPP_STATE(87.0f, G->ad_zombiek_painc12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:420
void ad_zombiek_painc12 ()
{
	QCPP_ENTERF(18016, 2);
	// void() ad_zombiek_painc12 =[ $painc12,  ad_zombiek_painc13 ] {};
	QCPP_STATE(88.0f, G->ad_zombiek_painc13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:421
void ad_zombiek_painc13 ()
{
	QCPP_ENTERF(18017, 2);
	// void() ad_zombiek_painc13 =[ $painc13,  ad_zombiek_painc14 ] {};
	QCPP_STATE(89.0f, G->ad_zombiek_painc14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:422
void ad_zombiek_painc14 ()
{
	QCPP_ENTERF(18018, 2);
	// void() ad_zombiek_painc14 =[ $painc14,  ad_zombiek_painc15 ] {};
	QCPP_STATE(90.0f, G->ad_zombiek_painc15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:423
void ad_zombiek_painc15 ()
{
	QCPP_ENTERF(18019, 2);
	// void() ad_zombiek_painc15 =[ $painc15,  ad_zombiek_painc16 ] {};
	QCPP_STATE(91.0f, G->ad_zombiek_painc16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:424
void ad_zombiek_painc16 ()
{
	QCPP_ENTERF(18020, 2);
	// void() ad_zombiek_painc16 =[ $painc16,  ad_zombiek_painc17 ] {};
	QCPP_STATE(92.0f, G->ad_zombiek_painc17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:425
void ad_zombiek_painc17 ()
{
	QCPP_ENTERF(18021, 2);
	// void() ad_zombiek_painc17 =[ $painc17,  ad_zombiek_painc18 ] {};
	QCPP_STATE(93.0f, G->ad_zombiek_painc18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:426
void ad_zombiek_painc18 ()
{
	QCPP_ENTERF(18022, 2);
	// void() ad_zombiek_painc18 =[ $painc18,  ad_zombiek_painc19 ] {};
	QCPP_STATE(94.0f, G->ad_zombiek_painc19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:427
void ad_zombiek_painc19 ()
{
	QCPP_ENTERF(18023, 3);
	// void() ad_zombiek_painc19 =[ $painc19,  ad_zombiek_painc20 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(95.0f, G->ad_zombiek_painc20);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(590494, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:428
void ad_zombiek_painc20 ()
{
	QCPP_ENTERF(18024, 2);
	// void() ad_zombiek_painc20 =[ $painc20,  ad_zombiek_painc21 ] {};
	QCPP_STATE(96.0f, G->ad_zombiek_painc21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:429
void ad_zombiek_painc21 ()
{
	QCPP_ENTERF(18025, 2);
	// void() ad_zombiek_painc21 =[ $painc21,  ad_zombiek_run1 ] {};
	QCPP_STATE(97.0f, G->ad_zombiek_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:432
void ad_zombiek_paind1 ()
{
	QCPP_ENTERF(18026, 5);
	// void() ad_zombiek_paind1 =[ $paind1,  ad_zombiek_paind2 ] {
	QCPP_STATE(98.0f, G->ad_zombiek_paind2);
	// self.ad_inpain = 2;
	QSETF(G->self, fld::ad_inpain, 590501, 2.0f);
	// ad_zombiek_sound(4);
	qc::ad_zombiek_sound(4.0f);
	// ad_ai_painforward(8);
	qc::ad_ai_painforward(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:437
void ad_zombiek_paind2 ()
{
	QCPP_ENTERF(18027, 3);
	// void() ad_zombiek_paind2 =[ $paind2,  ad_zombiek_paind3 ] {ad_ai_painforward(4);};
	QCPP_STATE(99.0f, G->ad_zombiek_paind3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590510, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:438
void ad_zombiek_paind3 ()
{
	QCPP_ENTERF(18028, 3);
	// void() ad_zombiek_paind3 =[ $paind3,  ad_zombiek_paind4 ] {ad_ai_painforward(4);};
	QCPP_STATE(100.0f, G->ad_zombiek_paind4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590514, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:439
void ad_zombiek_paind4 ()
{
	QCPP_ENTERF(18029, 3);
	// void() ad_zombiek_paind4 =[ $paind4,  ad_zombiek_paind5 ] {ad_ai_painforward(4);};
	QCPP_STATE(101.0f, G->ad_zombiek_paind5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590518, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:440
void ad_zombiek_paind5 ()
{
	QCPP_ENTERF(18030, 3);
	// void() ad_zombiek_paind5 =[ $paind5,  ad_zombiek_paind6 ] {ad_ai_painforward(3);};
	QCPP_STATE(102.0f, G->ad_zombiek_paind6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590522, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:441
void ad_zombiek_paind6 ()
{
	QCPP_ENTERF(18031, 3);
	// void() ad_zombiek_paind6 =[ $paind6,  ad_zombiek_paind7 ] {ad_ai_painforward(2);};
	QCPP_STATE(103.0f, G->ad_zombiek_paind7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590526, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:442
void ad_zombiek_paind7 ()
{
	QCPP_ENTERF(18032, 3);
	// void() ad_zombiek_paind7 =[ $paind7,  ad_zombiek_paind8 ] {ad_ai_painforward(2);};
	QCPP_STATE(104.0f, G->ad_zombiek_paind8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590530, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:443
void ad_zombiek_paind8 ()
{
	QCPP_ENTERF(18033, 2);
	// void() ad_zombiek_paind8 =[ $paind8,  ad_zombiek_paind9 ] {};
	QCPP_STATE(105.0f, G->ad_zombiek_paind9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:444
void ad_zombiek_paind9 ()
{
	QCPP_ENTERF(18034, 2);
	// void() ad_zombiek_paind9 =[ $paind9,  ad_zombiek_paind10 ] {};
	QCPP_STATE(106.0f, G->ad_zombiek_paind10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:445
void ad_zombiek_paind10 ()
{
	QCPP_ENTERF(18035, 3);
	// void() ad_zombiek_paind10 =[ $paind10,  ad_zombiek_paind11 ] {ad_zombiek_sound(5);};
	QCPP_STATE(107.0f, G->ad_zombiek_paind11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(590538, 1, qct::ad_zombiek_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:446
void ad_zombiek_paind11 ()
{
	QCPP_ENTERF(18036, 4);
	// void() ad_zombiek_paind11 =[ $paind11,  ad_zombiek_paind12 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(108.0f, G->ad_zombiek_paind12);
	QSETF(G->self, fld::solid, 590541, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:447
void ad_zombiek_paind12 ()
{
	QCPP_ENTERF(18037, 3);
	// void() ad_zombiek_paind12 =[ $paind12,  ad_zombiek_paind12 ] {ad_zombiek_onground(ad_MONAI_ZOMBIEUPD);};
	QCPP_STATE(109.0f, G->ad_zombiek_paind12);
	F(OFS_PARM0) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QCPP_CALL(590546, 1, qct::ad_zombiek_onground);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:450
void ad_zombiek_paind13 ()
{
	QCPP_ENTERF(18038, 2);
	// void() ad_zombiek_paind13 =[ $paind13,  ad_zombiek_paind14 ] {};
	QCPP_STATE(110.0f, G->ad_zombiek_paind14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:451
void ad_zombiek_paind14 ()
{
	QCPP_ENTERF(18039, 2);
	// void() ad_zombiek_paind14 =[ $paind14,  ad_zombiek_paind15 ] {};
	QCPP_STATE(111.0f, G->ad_zombiek_paind15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:452
void ad_zombiek_paind15 ()
{
	QCPP_ENTERF(18040, 2);
	// void() ad_zombiek_paind15 =[ $paind15,  ad_zombiek_paind16 ] {};
	QCPP_STATE(112.0f, G->ad_zombiek_paind16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:453
void ad_zombiek_paind16 ()
{
	QCPP_ENTERF(18041, 2);
	// void() ad_zombiek_paind16 =[ $paind16,  ad_zombiek_paind17 ] {};
	QCPP_STATE(113.0f, G->ad_zombiek_paind17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:454
void ad_zombiek_paind17 ()
{
	QCPP_ENTERF(18042, 3);
	// void() ad_zombiek_paind17 =[ $paind17,  ad_zombiek_paind18 ] {
	QCPP_STATE(114.0f, G->ad_zombiek_paind18);
	// ad_monster_footstep(ad_TRUE);ad_ai_pain(1);};  // Scrapping feet sound while standing up
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(590558, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590560, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:456
void ad_zombiek_paind18 ()
{
	QCPP_ENTERF(18043, 3);
	// void() ad_zombiek_paind18 =[ $paind18,  ad_zombiek_paind19 ] {ad_ai_pain(1);};
	QCPP_STATE(115.0f, G->ad_zombiek_paind19);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590564, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:457
void ad_zombiek_paind19 ()
{
	QCPP_ENTERF(18044, 3);
	// void() ad_zombiek_paind19 =[ $paind19,  ad_zombiek_paind20 ] {ad_ai_pain(1);};
	QCPP_STATE(116.0f, G->ad_zombiek_paind20);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590568, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:458
void ad_zombiek_paind20 ()
{
	QCPP_ENTERF(18045, 3);
	// void() ad_zombiek_paind20 =[ $paind20,  ad_zombiek_paind21 ] {ad_ai_pain(1);};
	QCPP_STATE(117.0f, G->ad_zombiek_paind21);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590572, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:459
void ad_zombiek_paind21 ()
{
	QCPP_ENTERF(18046, 3);
	// void() ad_zombiek_paind21 =[ $paind21,  ad_zombiek_paind22 ] {ad_ai_pain(1);};
	QCPP_STATE(118.0f, G->ad_zombiek_paind22);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(590576, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:460
void ad_zombiek_paind22 ()
{
	QCPP_ENTERF(18047, 3);
	// void() ad_zombiek_paind22 =[ $paind22,  ad_zombiek_paind23 ] {ad_ai_pain(2);};
	QCPP_STATE(119.0f, G->ad_zombiek_paind23);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590580, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:461
void ad_zombiek_paind23 ()
{
	QCPP_ENTERF(18048, 3);
	// void() ad_zombiek_paind23 =[ $paind23,  ad_zombiek_painw10 ] {ad_ai_pain(2);};
	QCPP_STATE(120.0f, G->ad_zombiek_painw10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590584, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:463
void ad_zombiek_painw10 ()
{
	QCPP_ENTERF(18049, 2);
	// void() ad_zombiek_painw10 =[ $painc10,  ad_zombiek_painw11 ] {};
	QCPP_STATE(86.0f, G->ad_zombiek_painw11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:464
void ad_zombiek_painw11 ()
{
	QCPP_ENTERF(18050, 2);
	// void() ad_zombiek_painw11 =[ $painc11,  ad_zombiek_painw12 ] {};
	QCPP_STATE(87.0f, G->ad_zombiek_painw12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:465
void ad_zombiek_painw12 ()
{
	QCPP_ENTERF(18051, 2);
	// void() ad_zombiek_painw12 =[ $painc12,  ad_zombiek_painw13 ] {};
	QCPP_STATE(88.0f, G->ad_zombiek_painw13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:466
void ad_zombiek_painw13 ()
{
	QCPP_ENTERF(18052, 2);
	// void() ad_zombiek_painw13 =[ $painc13,  ad_zombiek_painw14 ] {};
	QCPP_STATE(89.0f, G->ad_zombiek_painw14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:467
void ad_zombiek_painw14 ()
{
	QCPP_ENTERF(18053, 2);
	// void() ad_zombiek_painw14 =[ $painc14,  ad_zombiek_painw15 ] {};
	QCPP_STATE(90.0f, G->ad_zombiek_painw15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:468
void ad_zombiek_painw15 ()
{
	QCPP_ENTERF(18054, 2);
	// void() ad_zombiek_painw15 =[ $painc15,  ad_zombiek_painw16 ] {};
	QCPP_STATE(91.0f, G->ad_zombiek_painw16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:469
void ad_zombiek_painw16 ()
{
	QCPP_ENTERF(18055, 2);
	// void() ad_zombiek_painw16 =[ $painc16,  ad_zombiek_painw17 ] {};
	QCPP_STATE(92.0f, G->ad_zombiek_painw17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:470
void ad_zombiek_painw17 ()
{
	QCPP_ENTERF(18056, 2);
	// void() ad_zombiek_painw17 =[ $painc17,  ad_zombiek_painw18 ] {};
	QCPP_STATE(93.0f, G->ad_zombiek_painw18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:471
void ad_zombiek_painw18 ()
{
	QCPP_ENTERF(18057, 2);
	// void() ad_zombiek_painw18 =[ $painc18,  ad_zombiek_painw19 ] {};
	QCPP_STATE(94.0f, G->ad_zombiek_painw19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:472
void ad_zombiek_painw19 ()
{
	QCPP_ENTERF(18058, 3);
	// void() ad_zombiek_painw19 =[ $painc19,  ad_zombiek_painw20 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(95.0f, G->ad_zombiek_painw20);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(590606, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:473
void ad_zombiek_painw20 ()
{
	QCPP_ENTERF(18059, 2);
	// void() ad_zombiek_painw20 =[ $painc20,  ad_zombiek_painw21 ] {};
	QCPP_STATE(96.0f, G->ad_zombiek_painw21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:474
void ad_zombiek_painw21 ()
{
	QCPP_ENTERF(18060, 5);
	// void() ad_zombiek_painw21 =[ $painc21,  ad_zombiek_run1 ] {
	QCPP_STATE(97.0f, G->ad_zombiek_run1);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		QSETF(G->self, fld::spawnflags, 590617, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:483
void ad_zombiek_paine1 ()
{
	QCPP_ENTERF(18061, 5);
	// void() ad_zombiek_paine1 =[ $paine1,  ad_zombiek_paine2 ] {
	QCPP_STATE(121.0f, G->ad_zombiek_paine2);
	// self.ad_inpain = 2;
	QSETF(G->self, fld::ad_inpain, 590622, 2.0f);
	// ad_zombiek_sound(4);
	qc::ad_zombiek_sound(4.0f);
	// ad_ai_pain(8);
	qc::ad_ai_pain(8.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:488
void ad_zombiek_paine2 ()
{
	QCPP_ENTERF(18062, 3);
	// void() ad_zombiek_paine2 =[ $paine2,  ad_zombiek_paine3 ] {ad_ai_pain(4);};
	QCPP_STATE(122.0f, G->ad_zombiek_paine3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(590631, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:489
void ad_zombiek_paine3 ()
{
	QCPP_ENTERF(18063, 3);
	// void() ad_zombiek_paine3 =[ $paine3,  ad_zombiek_paine4 ] {ad_ai_pain(3);};
	QCPP_STATE(123.0f, G->ad_zombiek_paine4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590635, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:490
void ad_zombiek_paine4 ()
{
	QCPP_ENTERF(18064, 3);
	// void() ad_zombiek_paine4 =[ $paine4,  ad_zombiek_paine5 ] {ad_ai_pain(3);};
	QCPP_STATE(124.0f, G->ad_zombiek_paine5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590639, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:491
void ad_zombiek_paine5 ()
{
	QCPP_ENTERF(18065, 3);
	// void() ad_zombiek_paine5 =[ $paine5,  ad_zombiek_paine6 ] {ad_ai_pain(3);};
	QCPP_STATE(125.0f, G->ad_zombiek_paine6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590643, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:492
void ad_zombiek_paine6 ()
{
	QCPP_ENTERF(18066, 3);
	// void() ad_zombiek_paine6 =[ $paine6,  ad_zombiek_paine7 ] {ad_ai_pain(2);};
	QCPP_STATE(126.0f, G->ad_zombiek_paine7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590647, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:493
void ad_zombiek_paine7 ()
{
	QCPP_ENTERF(18067, 3);
	// void() ad_zombiek_paine7 =[ $paine7,  ad_zombiek_paine8 ] {ad_ai_pain(2);};
	QCPP_STATE(127.0f, G->ad_zombiek_paine8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(590651, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:494
void ad_zombiek_paine8 ()
{
	QCPP_ENTERF(18068, 2);
	// void() ad_zombiek_paine8 =[ $paine8,  ad_zombiek_paine9 ] {};
	QCPP_STATE(128.0f, G->ad_zombiek_paine9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:495
void ad_zombiek_paine9 ()
{
	QCPP_ENTERF(18069, 2);
	// void() ad_zombiek_paine9 =[ $paine9,  ad_zombiek_paine10 ] {};
	QCPP_STATE(129.0f, G->ad_zombiek_paine10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:496
void ad_zombiek_paine10 ()
{
	QCPP_ENTERF(18070, 4);
	// void() ad_zombiek_paine10 =[ $paine10,  ad_zombiek_paine11 ] {self.solid = ad_SOLID_NOT;};
	QCPP_STATE(130.0f, G->ad_zombiek_paine11);
	QSETF(G->self, fld::solid, 590658, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:497
void ad_zombiek_paine11 ()
{
	QCPP_ENTERF(18071, 3);
	// void() ad_zombiek_paine11 =[ $paine11,  ad_zombiek_paine12 ] {ad_zombiek_sound(5);};
	QCPP_STATE(131.0f, G->ad_zombiek_paine12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(590663, 1, qct::ad_zombiek_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:498
void ad_zombiek_paine12 ()
{
	QCPP_ENTERF(18072, 3);
	// void() ad_zombiek_paine12 =[ $paine12,  ad_zombiek_paine12 ] {ad_zombiek_onground(ad_MONAI_ZOMBIEUPE);};
	QCPP_STATE(132.0f, G->ad_zombiek_paine12);
	F(OFS_PARM0) = G->FL_CLIENT_;
	QCPP_CALL(590667, 1, qct::ad_zombiek_onground);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:501
void ad_zombiek_paine13 ()
{
	QCPP_ENTERF(18073, 3);
	// void() ad_zombiek_paine13 =[ $paine13,  ad_zombiek_paine14 ] {
	QCPP_STATE(133.0f, G->ad_zombiek_paine14);
	// ad_monster_footstep(ad_TRUE);  // Scrapping feet sound while standing up
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(590671, 1, qct::ad_monster_footstep);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:504
void ad_zombiek_paine14 ()
{
	QCPP_ENTERF(18074, 2);
	// void() ad_zombiek_paine14 =[ $paine14,  ad_zombiek_paine15 ] {};
	QCPP_STATE(134.0f, G->ad_zombiek_paine15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:505
void ad_zombiek_paine15 ()
{
	QCPP_ENTERF(18075, 2);
	// void() ad_zombiek_paine15 =[ $paine15,  ad_zombiek_paine16 ] {};
	QCPP_STATE(135.0f, G->ad_zombiek_paine16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:506
void ad_zombiek_paine16 ()
{
	QCPP_ENTERF(18076, 2);
	// void() ad_zombiek_paine16 =[ $paine16,  ad_zombiek_paine17 ] {};
	QCPP_STATE(136.0f, G->ad_zombiek_paine17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:507
void ad_zombiek_paine17 ()
{
	QCPP_ENTERF(18077, 2);
	// void() ad_zombiek_paine17 =[ $paine18,  ad_zombiek_paine18 ] {};
	QCPP_STATE(138.0f, G->ad_zombiek_paine18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:508
void ad_zombiek_paine18 ()
{
	QCPP_ENTERF(18078, 2);
	// void() ad_zombiek_paine18 =[ $paine17,  ad_zombiek_paine19 ] {};
	QCPP_STATE(137.0f, G->ad_zombiek_paine19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:509
void ad_zombiek_paine19 ()
{
	QCPP_ENTERF(18079, 5);
	// void() ad_zombiek_paine19 =[ $paine19,  ad_zombiek_paine20 ] {
	QCPP_STATE(139.0f, G->ad_zombiek_paine20);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // Heavy clubfoot
	QSETF(G->self, fld::ad_steptype, 590684, G->AID_LAVA_NAILS_);
	// ad_monster_footstep(ad_FALSE);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Normal zombie foot
	QSETF(G->self, fld::ad_steptype, 590688, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:514
void ad_zombiek_paine20 ()
{
	QCPP_ENTERF(18080, 2);
	// void() ad_zombiek_paine20 =[ $paine20,  ad_zombiek_paine21 ] {};
	QCPP_STATE(140.0f, G->ad_zombiek_paine21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:515
void ad_zombiek_paine21 ()
{
	QCPP_ENTERF(18081, 2);
	// void() ad_zombiek_paine21 =[ $paine21,  ad_zombiek_paine22 ] {};
	QCPP_STATE(141.0f, G->ad_zombiek_paine22);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:516
void ad_zombiek_paine22 ()
{
	QCPP_ENTERF(18082, 2);
	// void() ad_zombiek_paine22 =[ $paine22,  ad_zombiek_paine23 ] {};
	QCPP_STATE(142.0f, G->ad_zombiek_paine23);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:517
void ad_zombiek_paine23 ()
{
	QCPP_ENTERF(18083, 2);
	// void() ad_zombiek_paine23 =[ $paine23,  ad_zombiek_paine24 ] {};
	QCPP_STATE(143.0f, G->ad_zombiek_paine24);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:518
void ad_zombiek_paine24 ()
{
	QCPP_ENTERF(18084, 2);
	// void() ad_zombiek_paine24 =[ $paine24,  ad_zombiek_paine25 ] {};
	QCPP_STATE(144.0f, G->ad_zombiek_paine25);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:519
void ad_zombiek_paine25 ()
{
	QCPP_ENTERF(18085, 2);
	// void() ad_zombiek_paine25 =[ $paine25,  ad_zombiek_paine26 ] {};
	QCPP_STATE(145.0f, G->ad_zombiek_paine26);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:520
void ad_zombiek_paine26 ()
{
	QCPP_ENTERF(18086, 2);
	// void() ad_zombiek_paine26 =[ $paine26,  ad_zombiek_paine27 ] {};
	QCPP_STATE(146.0f, G->ad_zombiek_paine27);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:521
void ad_zombiek_paine27 ()
{
	QCPP_ENTERF(18087, 3);
	// void() ad_zombiek_paine27 =[ $paine27,  ad_zombiek_paine28 ] {ad_ai_painforward(3);};
	QCPP_STATE(147.0f, G->ad_zombiek_paine28);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590707, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:522
void ad_zombiek_paine28 ()
{
	QCPP_ENTERF(18088, 3);
	// void() ad_zombiek_paine28 =[ $paine28,  ad_zombiek_paine29 ] {ad_ai_painforward(3);};
	QCPP_STATE(148.0f, G->ad_zombiek_paine29);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590711, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:523
void ad_zombiek_paine29 ()
{
	QCPP_ENTERF(18089, 3);
	// void() ad_zombiek_paine29 =[ $paine29,  ad_zombiek_paine30 ] {ad_ai_painforward(3);};
	QCPP_STATE(149.0f, G->ad_zombiek_paine30);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590715, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:524
void ad_zombiek_paine30 ()
{
	QCPP_ENTERF(18090, 3);
	// void() ad_zombiek_paine30 =[ $paine30,  ad_zombiek_paine31 ] {ad_ai_painforward(3);};
	QCPP_STATE(150.0f, G->ad_zombiek_paine31);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(590719, 1, qct::ad_ai_painforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:525
void ad_zombiek_paine31 ()
{
	QCPP_ENTERF(18091, 3);
	// void() ad_zombiek_paine31 =[ $paine31,  ad_zombiek_run1 ] {ad_ai_painforward(3);
	QCPP_STATE(151.0f, G->ad_zombiek_run1);
	qc::ad_ai_painforward(3.0f);
	// if (self.spawnflags & ad_MON_ONFLOOR) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_MON_ONFLOOR;
		QSETF(G->self, fld::spawnflags, 590730, E(G->self)->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_monster_targets();
		qc::ad_monster_targets();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:540
void ad_zombiek_pain (int, int ad_attacker, float ad_take)
{
	QCPP_ENTERF(18092, 3);
	float t0;
	int t1;
	// if (self.deadflag > ad_DEAD_NO) return;
	if (E(G->self)->deadflag > G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// self.health = self.max_health;
	t1 = QCPP_ADDRESS(G->self, fld::health, 590739);
	QCPP_STOREP(t1, QI(E(G->self)->max_health));
	// self.ad_attack_elev = ad_targzone(self, ad_attacker);
	F(OFS_RETURN) = qc::ad_targzone(G->self, ad_attacker);
	QSETF(G->self, fld::ad_attack_elev, 590744, F(OFS_RETURN));
	// if (self.ad_inpain > 0 && self.ad_axhitme == 2) {
	t0 = E(G->self)->ad_inpain > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_axhitme == 2.0f);
	}
	if (t0 && QF(t1))
	{
		// self.ad_axhitme = 0;    // Reset axe
		QSETF(G->self, fld::ad_axhitme, 590753, 0.0f);
		// self.health = self.ad_gibhealth; // Reset Health
		QSETF(G->self, fld::health, 590756, E(G->self)->ad_gibhealth);
		// ad_Killed (self, ad_attacker);  // Gib time
		qc::ad_Killed(G->self, ad_attacker);
		// return;
		QCPP_LEAVE(); return;
	}
	// else self.ad_axhitme = 0; // Reset axe
	QSETF(G->self, fld::ad_axhitme, 590762, 0.0f);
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
		// ad_zombiek_knockdown();
		qc::ad_zombiek_knockdown();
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
		// ad_zombiek_knockdown();
		qc::ad_zombiek_knockdown();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_inpain) return; // Already in minor pain
	if (E(G->self)->ad_inpain != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_inpain = 1;   // Minor pain active
	QSETF(G->self, fld::ad_inpain, 590788, 1.0f);
	// self.lefty = time + 0.5; // Wait for second hit
	t1 = QCPP_ADDRESS(G->self, fld::lefty, 590791);
	QCPP_STOREP(t1, QI(G->time + 0.5f));
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 590794, F(OFS_RETURN));
	// if (self.lip < 0.25) ad_zombiek_paina1 ();   // 12 frames (drag foot)
	if (E(G->self)->lip < 0.25f)
	{
		qc::ad_zombiek_paina1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip < 0.5) ad_zombiek_knockdown(); // ON THE GROUND
	if (E(G->self)->lip < 0.5f)
	{
		qc::ad_zombiek_knockdown();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.lip <  0.75 && self.ad_attack_elev == ad_TARGET_FRONT)
	t0 = E(G->self)->lip < 0.75f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_attack_elev == G->VR_ATT_DAGGER_);
	}
	if (t0 && QF(t1))
	{
		// ad_zombiek_painb1 ();     // 25 frames (flail arms backwards)
		qc::ad_zombiek_painb1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_zombiek_painc1 ();     // 21 frames (fall to knees)
	qc::ad_zombiek_painc1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:600
void ad_zombiek_wakeup ()
{
	QCPP_ENTERF(18093, 5);
	float t0;
	// if (self.ad_gibbed || self.deadflag) return; // Do nothing dead (QVR: or killed whole, beheaded)
	t0 = E(G->self)->ad_gibbed;
	if (t0 || E(G->self)->deadflag)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;    // No more using at this point
	QSETI(G->self, fld::use, 590823, G->ad_SUB_Null);
	// if (!self.enemy) ad_FindTarget();  // If no enemy, look around?
	if (!E(G->self)->enemy)
	{
		qc::ad_FindTarget();
	}
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 590832, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (!ad_walkmove (0, 0))
	t0 = qc::ad_walkmove(0.0f, 0.0f);
	if (!QI(t0))
	{
		// self.ad_inpain = 2;    // On ground
		QSETF(G->self, fld::ad_inpain, 590839, 2.0f);
		// self.nextthink = time + 0.1; // Keep checking
		QSETF(G->self, fld::nextthink, 590842, G->time + 0.100000001f);
		// self.think = self.ad_th_wakeup; // Same function
		QSETI(G->self, fld::think, 590845, E(G->self)->ad_th_wakeup);
		// self.solid = ad_SOLID_NOT;   // No world interaction yet
		QSETF(G->self, fld::solid, 590847, 0.0f);
		// self.count = self.count + 1;
		QSETF(G->self, fld::count, 590851, E(G->self)->count + 1.0f);
		// if (self.count > ad_MONAI_ZOMBGRDBLOCK) {
		if (!(E(G->self)->count > G->VR_GRENSHOT_KNOCK_MIN_)) goto s590883;
		// self.health = self.ad_gibhealth; // Gib time
		QSETF(G->self, fld::health, 590857, E(G->self)->ad_gibhealth);
		// ad_Killed(self, self);    // Register death
		qc::ad_Killed(G->self, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_bodyonflr = ad_string_null; // Body is chop proof!
	QSETI(G->self, fld::ad_bodyonflr, 590864, G->ad_string_null);
	// self.ad_inpain = 2;    // Animation not finished
	QSETF(G->self, fld::ad_inpain, 590866, 2.0f);
	// ad_zombiek_sound(6);    // Wake up sound
	qc::ad_zombiek_sound(6.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 590871, G->time + 0.100000001f);
	// self.use = ad_monster_use;   // Just in case interruption
	QSETI(G->self, fld::use, 590873, G->ad_monster_use);
	// if (self.ad_zombieflr == ad_MONAI_ZOMBIEUPD) self.think = ad_zombiek_paind13;
	if (E(G->self)->ad_zombieflr == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETI(G->self, fld::think, 590878, G->ad_zombiek_paind13);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.think = ad_zombiek_paine13;
	QSETI(G->self, fld::think, 590881, G->ad_zombiek_paine13);
	// };
s590883:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:642
void ad_zombiek_onground (float ad_frameno)
{
	QCPP_ENTERF(18094, 13);
	float t0;
	int t1;
	// self.health = self.max_health; // reset health
	QSETF(G->self, fld::health, 590885, E(G->self)->max_health);
	// self.ad_inpain = 2;    // Lying on floor, no pain
	QSETF(G->self, fld::ad_inpain, 590887, 2.0f);
	// self.count = 0;     // Reset get up tries
	QSETF(G->self, fld::count, 590889, 0.0f);
	// self.solid = ad_SOLID_NOT;   // No world interaction
	QSETF(G->self, fld::solid, 590891, 0.0f);
	// self.ad_bodyonflr = ad_MON_ONFLR;  // mark body for the chop
	QSETI(G->self, fld::ad_bodyonflr, 590893, G->ad_MON_ONFLR);
	// if (ad_frameno == ad_MONAI_ZOMBIEFLR) {
	if (ad_frameno == G->TRUE_)
	{
		// self.nextthink = self.ad_pausetime;
		t1 = QCPP_ADDRESS(G->self, fld::nextthink, 590898);
		QCPP_STOREP(t1, QI(E(G->self)->ad_pausetime));
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 590900, G->ad_SUB_Null);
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
				QSETF(G->self, fld::aflag, 590912, 1.0f);
				// else self.aflag = 2;
			}
			else
			{
				QSETF(G->self, fld::aflag, 590915, 2.0f);
				// if (self.aflag == 1) {
			}
		}
		if (E(G->self)->aflag == 1.0f)
		{
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPD;
			QSETF(G->self, fld::ad_zombieflr, 590920, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.frame = $paind12;
			QSETF(G->self, fld::frame, 590922, 109.0f);
			// else {
			// self.ad_zombieflr = ad_MONAI_ZOMBIEUPE;
		}
		else
		{
			QSETF(G->self, fld::ad_zombieflr, 590925, G->FL_CLIENT_);
			// self.frame = $paine12;
			QSETF(G->self, fld::frame, 590927, 132.0f);
			// if (self.angles_y < 1) self.angles_y = rint(random()*359);
		}
		if (E(G->self)->angles.y < 1.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
			QSETF(G->self, fld::angles_y, 590935, F(OFS_RETURN));
		}
		// self.use = self.ad_th_wakeup;
		QSETI(G->self, fld::use, 590938, E(G->self)->ad_th_wakeup);
		// self.fixangle = ad_TRUE;
		QSETF(G->self, fld::fixangle, 590940, G->TRUE_);
		// self.aflag = 0;
		QSETF(G->self, fld::aflag, 590942, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_zombieflr = ad_frameno;
	QSETF(G->self, fld::ad_zombieflr, 590945, ad_frameno);
	// self.nextthink = self.nextthink + ad_MONAI_ZOMBGRDTIMER;
	QSETF(G->self, fld::nextthink, 590949, E(G->self)->nextthink + G->VR_ATT_DAGGER_);
	// self.think = self.ad_th_wakeup;
	QSETI(G->self, fld::think, 590952, E(G->self)->ad_th_wakeup);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:694
void ad_zombiek_knockdown ()
{
	QCPP_ENTERF(18095, 5);
	float ad_enemy_ang, ad_comp_ang;
	// ad_enemy_ang = ad_targangle(self, self.enemy, 0, ad_FALSE);
	ad_enemy_ang = qc::ad_targangle(G->self, QI(QF(E(G->self)->enemy)), 0.0f, G->cVR_OffHand);
	// ad_comp_ang = ad_anglemod(ad_enemy_ang + 45); // Shift clockwise (front cone)
	ad_comp_ang = qc::ad_anglemod(ad_enemy_ang + 45.0f);
	// if (ad_comp_ang > 315) {
	if (ad_comp_ang > 315.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang + 180);
		F(OFS_RETURN) = qc::ad_anglemod(ad_enemy_ang + 180.0f);
		QSETF(G->self, fld::ideal_yaw, 590968, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
		// ad_zombiek_paine1();
		qc::ad_zombiek_paine1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_comp_ang > 270) {
	if (ad_comp_ang > 270.0f)
	{
		// self.ideal_yaw = ad_comp_ang;
		QSETF(G->self, fld::ideal_yaw, 590975, ad_comp_ang);
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
		// ad_zombiek_paind1();
		qc::ad_zombiek_paind1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_comp_ang > 180) {
	if (ad_comp_ang > 180.0f)
	{
		// self.ideal_yaw = self.angles_y; // Fix for ai_painforward
		QSETF(G->self, fld::ideal_yaw, 590983, E(G->self)->angles.y);
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
		// ad_zombiek_paind1();
		qc::ad_zombiek_paind1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_comp_ang > 135) {
	if (ad_comp_ang > 135.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang+315);
		F(OFS_RETURN) = qc::ad_anglemod(ad_enemy_ang + 315.0f);
		QSETF(G->self, fld::ideal_yaw, 590992, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
		// ad_zombiek_paind1();
		qc::ad_zombiek_paind1();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_comp_ang > 90) {
	if (ad_comp_ang > 90.0f)
	{
		// self.ideal_yaw = ad_anglemod(ad_enemy_ang + 180);
		F(OFS_RETURN) = qc::ad_anglemod(ad_enemy_ang + 180.0f);
		QSETF(G->self, fld::ideal_yaw, 591001, F(OFS_RETURN));
		// ChangeYaw ();
		QBUILTIN(qb::ChangeYaw);
		// ad_zombiek_paine1();
		qc::ad_zombiek_paine1();
		// };
		QCPP_LEAVE(); return;
	}
	// ad_zombiek_paine1();
	qc::ad_zombiek_paine1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:760
void ad_zombiek_sound (float ad_type)
{
	QCPP_ENTERF(18096, 3);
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
	QSETF(G->self, fld::lip, 591020, F(OFS_RETURN));
	// if (ad_type == 2 && self.ad_idletimer < time) {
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
		QSETF(G->self, fld::ad_idletimer, 591032, t0);
		// if (self.lip < 0.2)
		if (!(E(G->self)->lip < 0.200000003f)) goto s591163;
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
		QSETF(G->self, fld::ad_idletimer, 591054, t0);
		// if (self.lip < 0.2) sound (self, ad_CHAN_VOICE, "zombie/z_idle.wav", 1, ad_ATTN_IDLE);
		if (E(G->self)->lip < 0.200000003f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
		}
		// if (self.lip > 0.8) sound (self, ad_CHAN_VOICE, "zombie/z_idle1.wav", 1, ad_ATTN_IDLE);
		if (!(E(G->self)->lip > 0.800000012f)) goto s591163;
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
			goto s591163;
		}
		if (!(E(G->self)->lip < 0.5f)) goto s591163;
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
			goto s591163;
		}
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_type == 7) {
	if (ad_type == 7.0f)
	{
		// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
		if (E(G->self)->lip < 0.25f)
		{
			qc::sound(G->self, G->TRUE_, QSTR(68693, "weapons/sword1a.wav"), 1.0f, G->TRUE_);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
		if (E(G->self)->lip < 0.5f)
		{
			qc::sound(G->self, G->TRUE_, QSTR(68716, "weapons/sword2a.wav"), 1.0f, G->TRUE_);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
		if (E(G->self)->lip < 0.75f)
		{
			qc::sound(G->self, G->TRUE_, QSTR(68694, "weapons/sword1b.wav"), 1.0f, G->TRUE_);
			// };
			QCPP_LEAVE(); return;
		}
		// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(68717, "weapons/sword2b.wav"), 1.0f, G->TRUE_);
	}
	// };
s591163:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:798
void ad_zombiek_die ()
{
	QCPP_ENTERF(18097, 4);
	// self.health = self.ad_gibhealth; // Force gib
	QSETF(G->self, fld::health, 591165, E(G->self)->ad_gibhealth);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_zombiek.qc:807
void ad_monster_zombiek ()
{
	QCPP_ENTERF(18098, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_zombiek.mdl";  // Zombie Knight
	QSETI(G->self, fld::mdl, 591173, QSTR(69696, "progs/mon_zombiek.mdl"));
	// self.ad_headmdl = "progs/h_zombiek.mdl";
	QSETI(G->self, fld::ad_headmdl, 591175, QSTR(58021, "progs/h_zombiek.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// self.ad_gib1mdl = "progs/w_zombiesword.mdl"; // Unique sword
	QSETI(G->self, fld::ad_gib1mdl, 591181, QSTR(69697, "progs/w_zombiesword.mdl"));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 591183, G->IID_ANTIGRAV_);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_sound ("zombie/z_idle.wav"); // Idle A
	QBUILTIN(qb::precache_sound, QSTR(53636, "zombie/z_idle.wav"));
	// precache_sound ("zombie/z_idle1.wav"); // Idle B
	QBUILTIN(qb::precache_sound, QSTR(55617, "zombie/z_idle1.wav"));
	// self.ad_pain_sound = "zombie/z_pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 591191, QSTR(55620, "zombie/z_pain.wav"));
	// self.ad_pain_sound2 = "zombie/z_pain1.wav";
	QSETI(G->self, fld::ad_pain_sound2, 591193, QSTR(55621, "zombie/z_pain1.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound ("zombie/z_fall.wav"); // Impact - floor
	QBUILTIN(qb::precache_sound, QSTR(55622, "zombie/z_fall.wav"));
	// precache_sound ("zombie/z_gib.wav"); // Death sound
	QBUILTIN(qb::precache_sound, QSTR(55619, "zombie/z_gib.wav"));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.ad_sight_sound = "zombie/zk_sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 591211, QSTR(69698, "zombie/zk_sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 591219, G->MOVETYPE_BOUNCE_);
		// self.skin = self.ad_exactskin = self.ad_gib1skin = 1;
		QSETF(G->self, fld::ad_gib1skin, 591221, 1.0f);
		QSETF(G->self, fld::ad_exactskin, 591223, 1.0f);
		QSETF(G->self, fld::skin, 591225, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 591227, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 591229, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 591234, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// self.health = 60;     // Basic health (cannot override)
	QSETF(G->self, fld::health, 591236, 60.0f);
	// self.ad_gibhealth = -60;    // Gib value, not used
	QSETF(G->self, fld::ad_gibhealth, 591238, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // In one piece
	QSETF(G->self, fld::ad_gibbed, 591240, 0.0f);
	// self.ad_pain_flinch = ad_MONAI_ZOMBIEHGH_DAM;
	QSETF(G->self, fld::ad_pain_flinch, 591242, G->SVC_FOUNDSECRET_);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Small leg
	QSETF(G->self, fld::ad_steptype, 591244, G->TRUE_);
	// self.ad_altsteptype = ad_FS_TYPEDRAG;  // Clubfoot
	QSETF(G->self, fld::ad_altsteptype, 591246, G->VR_ATT_DAGGER_);
	// self.ad_pain_timeout = -5;    // Always go into pain (health reset)
	QSETF(G->self, fld::ad_pain_timeout, 591248, -5.0f);
	// self.ad_inpain = 0;     // Zombie starts with no pain lock
	QSETF(G->self, fld::ad_inpain, 591250, 0.0f);
	// self.count = 0;      // Reset get up timer
	QSETF(G->self, fld::count, 591252, 0.0f);
	// self.ad_deathstring = " was cornered by a Zombie Knight\n";
	QSETI(G->self, fld::ad_deathstring, 591254, QSTR(69699, " was cornered by a Zombie Knight\n"));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '150 0 200';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_jumpdist, 591260, glm::vec3(150.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPZKNEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 591265, G->VR_SHOVE_MINSPEED_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPZKFAR;
	if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 591271, G->ad_SPEED_ROCSTEERDIS);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 591273, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 591275, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 591277, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 591279, 0.0f);
	// self.ad_th_checkattack = ad_ZombiekCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 591281, G->ad_ZombiekCheckAttack);
	// self.ad_th_stand = ad_zombiek_stand1;
	QSETI(G->self, fld::ad_th_stand, 591283, G->ad_zombiek_stand1);
	// self.ad_th_walk = ad_zombiek_walk1;
	QSETI(G->self, fld::ad_th_walk, 591285, G->ad_zombiek_walk1);
	// self.ad_th_run = ad_zombiek_run1;
	QSETI(G->self, fld::ad_th_run, 591287, G->ad_zombiek_run1);
	// self.ad_th_melee = ad_zombiek_melee;  // two melee attacks (stationary)
	QSETI(G->self, fld::ad_th_melee, 591289, G->ad_zombiek_melee);
	// self.ad_th_jump = ad_zombiek_jump1;  // Leap attack
	QSETI(G->self, fld::ad_th_jump, 591291, G->ad_zombiek_jump1);
	// self.ad_th_jumpexit = ad_zombiek_jump9; // Exit animation for jump
	QSETI(G->self, fld::ad_th_jumpexit, 591293, G->ad_zombiek_jump9);
	// self.ad_th_pain = ad_zombiek_pain;
	QSETI(G->self, fld::ad_th_pain, 591295, G->ad_zombiek_pain);
	// self.ad_th_die = ad_zombiek_die;
	QSETI(G->self, fld::ad_th_die, 591297, G->ad_zombiek_die);
	// self.ad_th_wakeup = ad_zombiek_wakeup; // Get off floor
	QSETI(G->self, fld::ad_th_wakeup, 591299, G->ad_zombiek_wakeup);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y < 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 591307, F(OFS_RETURN));
	}
	// if (self.angles_y > 360) self.angles_y = 360;
	if (E(G->self)->angles.y > 360.0f)
	{
		QSETF(G->self, fld::angles_y, 591312, 360.0f);
	}
	// self.ad_classtype = ad_CT_MONZOMBIEK;
	QSETF(G->self, fld::ad_classtype, 591314, G->ad_CT_MONZOMBIEK);
	// self.ad_classgroup = ad_CG_ZOMBIE;  // One big happy zombie family!
	QSETF(G->self, fld::ad_classgroup, 591316, G->ad_CG_ZOMBIE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 591318, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_zombiek_standB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB1 ();
	QCPP_DONEG();
}
void ad_zombiek_standB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB2 ();
	QCPP_DONEG();
}
void ad_zombiek_standB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB3 ();
	QCPP_DONEG();
}
void ad_zombiek_standB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB4 ();
	QCPP_DONEG();
}
void ad_zombiek_standB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB5 ();
	QCPP_DONEG();
}
void ad_zombiek_standB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB6 ();
	QCPP_DONEG();
}
void ad_zombiek_standB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB7 ();
	QCPP_DONEG();
}
void ad_zombiek_standB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB8 ();
	QCPP_DONEG();
}
void ad_zombiek_standB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB9 ();
	QCPP_DONEG();
}
void ad_zombiek_standB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB10 ();
	QCPP_DONEG();
}
void ad_zombiek_standB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB11 ();
	QCPP_DONEG();
}
void ad_zombiek_standB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB12 ();
	QCPP_DONEG();
}
void ad_zombiek_standB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB13 ();
	QCPP_DONEG();
}
void ad_zombiek_standB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB14 ();
	QCPP_DONEG();
}
void ad_zombiek_standB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB15 ();
	QCPP_DONEG();
}
void ad_zombiek_standB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB16 ();
	QCPP_DONEG();
}
void ad_zombiek_standB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB17 ();
	QCPP_DONEG();
}
void ad_zombiek_standB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB18 ();
	QCPP_DONEG();
}
void ad_zombiek_standB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB19 ();
	QCPP_DONEG();
}
void ad_zombiek_standB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standB20 ();
	QCPP_DONEG();
}
void ad_zombiek_standC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC1 ();
	QCPP_DONEG();
}
void ad_zombiek_standC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC2 ();
	QCPP_DONEG();
}
void ad_zombiek_standC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC3 ();
	QCPP_DONEG();
}
void ad_zombiek_standC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC4 ();
	QCPP_DONEG();
}
void ad_zombiek_standC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC5 ();
	QCPP_DONEG();
}
void ad_zombiek_standC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC6 ();
	QCPP_DONEG();
}
void ad_zombiek_standC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC7 ();
	QCPP_DONEG();
}
void ad_zombiek_standC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC8 ();
	QCPP_DONEG();
}
void ad_zombiek_standC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC9 ();
	QCPP_DONEG();
}
void ad_zombiek_standC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC10 ();
	QCPP_DONEG();
}
void ad_zombiek_standC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC11 ();
	QCPP_DONEG();
}
void ad_zombiek_standC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC12 ();
	QCPP_DONEG();
}
void ad_zombiek_standC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC13 ();
	QCPP_DONEG();
}
void ad_zombiek_standC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC14 ();
	QCPP_DONEG();
}
void ad_zombiek_standC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standC15 ();
	QCPP_DONEG();
}
void ad_zombiek_standD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD1 ();
	QCPP_DONEG();
}
void ad_zombiek_standD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD2 ();
	QCPP_DONEG();
}
void ad_zombiek_standD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD3 ();
	QCPP_DONEG();
}
void ad_zombiek_standD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD4 ();
	QCPP_DONEG();
}
void ad_zombiek_standD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD5 ();
	QCPP_DONEG();
}
void ad_zombiek_standD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD6 ();
	QCPP_DONEG();
}
void ad_zombiek_standD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD7 ();
	QCPP_DONEG();
}
void ad_zombiek_standD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD8 ();
	QCPP_DONEG();
}
void ad_zombiek_standD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD9 ();
	QCPP_DONEG();
}
void ad_zombiek_standD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD10 ();
	QCPP_DONEG();
}
void ad_zombiek_standD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD11 ();
	QCPP_DONEG();
}
void ad_zombiek_standD12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD12 ();
	QCPP_DONEG();
}
void ad_zombiek_standD13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD13 ();
	QCPP_DONEG();
}
void ad_zombiek_standD14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD14 ();
	QCPP_DONEG();
}
void ad_zombiek_standD15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standD15 ();
	QCPP_DONEG();
}
void ad_zombiek_standE1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE1 ();
	QCPP_DONEG();
}
void ad_zombiek_standE2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE2 ();
	QCPP_DONEG();
}
void ad_zombiek_standE3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE3 ();
	QCPP_DONEG();
}
void ad_zombiek_standE4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE4 ();
	QCPP_DONEG();
}
void ad_zombiek_standE5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE5 ();
	QCPP_DONEG();
}
void ad_zombiek_standE6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE6 ();
	QCPP_DONEG();
}
void ad_zombiek_standE7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE7 ();
	QCPP_DONEG();
}
void ad_zombiek_standE8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE8 ();
	QCPP_DONEG();
}
void ad_zombiek_standE9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE9 ();
	QCPP_DONEG();
}
void ad_zombiek_standE10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE10 ();
	QCPP_DONEG();
}
void ad_zombiek_standE11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE11 ();
	QCPP_DONEG();
}
void ad_zombiek_standE12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE12 ();
	QCPP_DONEG();
}
void ad_zombiek_standE13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE13 ();
	QCPP_DONEG();
}
void ad_zombiek_standE14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE14 ();
	QCPP_DONEG();
}
void ad_zombiek_standE15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE15 ();
	QCPP_DONEG();
}
void ad_zombiek_standE16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE16 ();
	QCPP_DONEG();
}
void ad_zombiek_standE17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE17 ();
	QCPP_DONEG();
}
void ad_zombiek_standE18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE18 ();
	QCPP_DONEG();
}
void ad_zombiek_standE19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE19 ();
	QCPP_DONEG();
}
void ad_zombiek_standE20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE20 ();
	QCPP_DONEG();
}
void ad_zombiek_standE21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE21 ();
	QCPP_DONEG();
}
void ad_zombiek_standE22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE22 ();
	QCPP_DONEG();
}
void ad_zombiek_standE23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE23 ();
	QCPP_DONEG();
}
void ad_zombiek_standE24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE24 ();
	QCPP_DONEG();
}
void ad_zombiek_standE25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE25 ();
	QCPP_DONEG();
}
void ad_zombiek_standE26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE26 ();
	QCPP_DONEG();
}
void ad_zombiek_standE27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE27 ();
	QCPP_DONEG();
}
void ad_zombiek_standE28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE28 ();
	QCPP_DONEG();
}
void ad_zombiek_standE29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE29 ();
	QCPP_DONEG();
}
void ad_zombiek_standE30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_standE30 ();
	QCPP_DONEG();
}
void ad_zombiek_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand1 ();
	QCPP_DONEG();
}
void ad_zombiek_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand2 ();
	QCPP_DONEG();
}
void ad_zombiek_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand3 ();
	QCPP_DONEG();
}
void ad_zombiek_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand4 ();
	QCPP_DONEG();
}
void ad_zombiek_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand5 ();
	QCPP_DONEG();
}
void ad_zombiek_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand6 ();
	QCPP_DONEG();
}
void ad_zombiek_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand7 ();
	QCPP_DONEG();
}
void ad_zombiek_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand8 ();
	QCPP_DONEG();
}
void ad_zombiek_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand9 ();
	QCPP_DONEG();
}
void ad_zombiek_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand10 ();
	QCPP_DONEG();
}
void ad_zombiek_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand11 ();
	QCPP_DONEG();
}
void ad_zombiek_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand12 ();
	QCPP_DONEG();
}
void ad_zombiek_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand13 ();
	QCPP_DONEG();
}
void ad_zombiek_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand14 ();
	QCPP_DONEG();
}
void ad_zombiek_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_stand15 ();
	QCPP_DONEG();
}
void ad_zombiek_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk1 ();
	QCPP_DONEG();
}
void ad_zombiek_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk2 ();
	QCPP_DONEG();
}
void ad_zombiek_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk3 ();
	QCPP_DONEG();
}
void ad_zombiek_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk4 ();
	QCPP_DONEG();
}
void ad_zombiek_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk5 ();
	QCPP_DONEG();
}
void ad_zombiek_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk6 ();
	QCPP_DONEG();
}
void ad_zombiek_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk7 ();
	QCPP_DONEG();
}
void ad_zombiek_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk8 ();
	QCPP_DONEG();
}
void ad_zombiek_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk9 ();
	QCPP_DONEG();
}
void ad_zombiek_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk10 ();
	QCPP_DONEG();
}
void ad_zombiek_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk11 ();
	QCPP_DONEG();
}
void ad_zombiek_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk12 ();
	QCPP_DONEG();
}
void ad_zombiek_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk13 ();
	QCPP_DONEG();
}
void ad_zombiek_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_walk14 ();
	QCPP_DONEG();
}
void ad_zombiek_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run1 ();
	QCPP_DONEG();
}
void ad_zombiek_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run2 ();
	QCPP_DONEG();
}
void ad_zombiek_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run3 ();
	QCPP_DONEG();
}
void ad_zombiek_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run4 ();
	QCPP_DONEG();
}
void ad_zombiek_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run5 ();
	QCPP_DONEG();
}
void ad_zombiek_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run6 ();
	QCPP_DONEG();
}
void ad_zombiek_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run7 ();
	QCPP_DONEG();
}
void ad_zombiek_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run8 ();
	QCPP_DONEG();
}
void ad_zombiek_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run9 ();
	QCPP_DONEG();
}
void ad_zombiek_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run10 ();
	QCPP_DONEG();
}
void ad_zombiek_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_run11 ();
	QCPP_DONEG();
}
void ad_zombiek_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb1 ();
	QCPP_DONEG();
}
void ad_zombiek_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb6 ();
	QCPP_DONEG();
}
void ad_zombiek_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb8 ();
	QCPP_DONEG();
}
void ad_zombiek_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb9 ();
	QCPP_DONEG();
}
void ad_zombiek_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb10 ();
	QCPP_DONEG();
}
void ad_zombiek_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb11 ();
	QCPP_DONEG();
}
void ad_zombiek_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb12 ();
	QCPP_DONEG();
}
void ad_zombiek_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb13 ();
	QCPP_DONEG();
}
void ad_zombiek_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb14 ();
	QCPP_DONEG();
}
void ad_zombiek_attb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb15 ();
	QCPP_DONEG();
}
void ad_zombiek_attb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb16 ();
	QCPP_DONEG();
}
void ad_zombiek_attb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attb17 ();
	QCPP_DONEG();
}
void ad_zombiek_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc1 ();
	QCPP_DONEG();
}
void ad_zombiek_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc4 ();
	QCPP_DONEG();
}
void ad_zombiek_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc5 ();
	QCPP_DONEG();
}
void ad_zombiek_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc6 ();
	QCPP_DONEG();
}
void ad_zombiek_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc7 ();
	QCPP_DONEG();
}
void ad_zombiek_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc8 ();
	QCPP_DONEG();
}
void ad_zombiek_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc9 ();
	QCPP_DONEG();
}
void ad_zombiek_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc10 ();
	QCPP_DONEG();
}
void ad_zombiek_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc11 ();
	QCPP_DONEG();
}
void ad_zombiek_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc12 ();
	QCPP_DONEG();
}
void ad_zombiek_attc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc13 ();
	QCPP_DONEG();
}
void ad_zombiek_attc14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_attc14 ();
	QCPP_DONEG();
}
void ad_zombiek_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_melee ();
	QCPP_DONEG();
}
void ad_zombiek_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_JumpTouch ();
	QCPP_DONEG();
}
void ad_zombiek_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump1 ();
	QCPP_DONEG();
}
void ad_zombiek_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump2 ();
	QCPP_DONEG();
}
void ad_zombiek_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump3 ();
	QCPP_DONEG();
}
void ad_zombiek_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump4 ();
	QCPP_DONEG();
}
void ad_zombiek_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump5 ();
	QCPP_DONEG();
}
void ad_zombiek_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump6 ();
	QCPP_DONEG();
}
void ad_zombiek_jump7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump7 ();
	QCPP_DONEG();
}
void ad_zombiek_jump8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump8 ();
	QCPP_DONEG();
}
void ad_zombiek_jump9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump9 ();
	QCPP_DONEG();
}
void ad_zombiek_jump10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump10 ();
	QCPP_DONEG();
}
void ad_zombiek_jump11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump11 ();
	QCPP_DONEG();
}
void ad_zombiek_jump12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump12 ();
	QCPP_DONEG();
}
void ad_zombiek_jump13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump13 ();
	QCPP_DONEG();
}
void ad_zombiek_jump14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump14 ();
	QCPP_DONEG();
}
void ad_zombiek_jump15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump15 ();
	QCPP_DONEG();
}
void ad_zombiek_jump16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump16 ();
	QCPP_DONEG();
}
void ad_zombiek_jump18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_jump18 ();
	QCPP_DONEG();
}
void ad_zombiek_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina1 ();
	QCPP_DONEG();
}
void ad_zombiek_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina2 ();
	QCPP_DONEG();
}
void ad_zombiek_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina3 ();
	QCPP_DONEG();
}
void ad_zombiek_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina4 ();
	QCPP_DONEG();
}
void ad_zombiek_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina5 ();
	QCPP_DONEG();
}
void ad_zombiek_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina6 ();
	QCPP_DONEG();
}
void ad_zombiek_paina7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina7 ();
	QCPP_DONEG();
}
void ad_zombiek_paina8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina8 ();
	QCPP_DONEG();
}
void ad_zombiek_paina9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina9 ();
	QCPP_DONEG();
}
void ad_zombiek_paina10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina10 ();
	QCPP_DONEG();
}
void ad_zombiek_paina11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina11 ();
	QCPP_DONEG();
}
void ad_zombiek_paina12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paina12 ();
	QCPP_DONEG();
}
void ad_zombiek_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb1 ();
	QCPP_DONEG();
}
void ad_zombiek_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb2 ();
	QCPP_DONEG();
}
void ad_zombiek_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb3 ();
	QCPP_DONEG();
}
void ad_zombiek_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb4 ();
	QCPP_DONEG();
}
void ad_zombiek_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb5 ();
	QCPP_DONEG();
}
void ad_zombiek_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb6 ();
	QCPP_DONEG();
}
void ad_zombiek_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb7 ();
	QCPP_DONEG();
}
void ad_zombiek_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb8 ();
	QCPP_DONEG();
}
void ad_zombiek_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb9 ();
	QCPP_DONEG();
}
void ad_zombiek_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb10 ();
	QCPP_DONEG();
}
void ad_zombiek_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb11 ();
	QCPP_DONEG();
}
void ad_zombiek_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb12 ();
	QCPP_DONEG();
}
void ad_zombiek_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb13 ();
	QCPP_DONEG();
}
void ad_zombiek_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb14 ();
	QCPP_DONEG();
}
void ad_zombiek_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb15 ();
	QCPP_DONEG();
}
void ad_zombiek_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb16 ();
	QCPP_DONEG();
}
void ad_zombiek_painb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb17 ();
	QCPP_DONEG();
}
void ad_zombiek_painb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb18 ();
	QCPP_DONEG();
}
void ad_zombiek_painb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb19 ();
	QCPP_DONEG();
}
void ad_zombiek_painb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb20 ();
	QCPP_DONEG();
}
void ad_zombiek_painb21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb21 ();
	QCPP_DONEG();
}
void ad_zombiek_painb22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb22 ();
	QCPP_DONEG();
}
void ad_zombiek_painb23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb23 ();
	QCPP_DONEG();
}
void ad_zombiek_painb24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb24 ();
	QCPP_DONEG();
}
void ad_zombiek_painb25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painb25 ();
	QCPP_DONEG();
}
void ad_zombiek_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc1 ();
	QCPP_DONEG();
}
void ad_zombiek_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc2 ();
	QCPP_DONEG();
}
void ad_zombiek_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc3 ();
	QCPP_DONEG();
}
void ad_zombiek_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc4 ();
	QCPP_DONEG();
}
void ad_zombiek_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc5 ();
	QCPP_DONEG();
}
void ad_zombiek_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc6 ();
	QCPP_DONEG();
}
void ad_zombiek_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc7 ();
	QCPP_DONEG();
}
void ad_zombiek_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc8 ();
	QCPP_DONEG();
}
void ad_zombiek_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc9 ();
	QCPP_DONEG();
}
void ad_zombiek_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc10 ();
	QCPP_DONEG();
}
void ad_zombiek_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc11 ();
	QCPP_DONEG();
}
void ad_zombiek_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc12 ();
	QCPP_DONEG();
}
void ad_zombiek_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc13 ();
	QCPP_DONEG();
}
void ad_zombiek_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc14 ();
	QCPP_DONEG();
}
void ad_zombiek_painc15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc15 ();
	QCPP_DONEG();
}
void ad_zombiek_painc16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc16 ();
	QCPP_DONEG();
}
void ad_zombiek_painc17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc17 ();
	QCPP_DONEG();
}
void ad_zombiek_painc18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc18 ();
	QCPP_DONEG();
}
void ad_zombiek_painc19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc19 ();
	QCPP_DONEG();
}
void ad_zombiek_painc20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc20 ();
	QCPP_DONEG();
}
void ad_zombiek_painc21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painc21 ();
	QCPP_DONEG();
}
void ad_zombiek_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind1 ();
	QCPP_DONEG();
}
void ad_zombiek_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind2 ();
	QCPP_DONEG();
}
void ad_zombiek_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind3 ();
	QCPP_DONEG();
}
void ad_zombiek_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind4 ();
	QCPP_DONEG();
}
void ad_zombiek_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind5 ();
	QCPP_DONEG();
}
void ad_zombiek_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind6 ();
	QCPP_DONEG();
}
void ad_zombiek_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind7 ();
	QCPP_DONEG();
}
void ad_zombiek_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind8 ();
	QCPP_DONEG();
}
void ad_zombiek_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind9 ();
	QCPP_DONEG();
}
void ad_zombiek_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind10 ();
	QCPP_DONEG();
}
void ad_zombiek_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind11 ();
	QCPP_DONEG();
}
void ad_zombiek_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind12 ();
	QCPP_DONEG();
}
void ad_zombiek_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind13 ();
	QCPP_DONEG();
}
void ad_zombiek_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind14 ();
	QCPP_DONEG();
}
void ad_zombiek_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind15 ();
	QCPP_DONEG();
}
void ad_zombiek_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind16 ();
	QCPP_DONEG();
}
void ad_zombiek_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind17 ();
	QCPP_DONEG();
}
void ad_zombiek_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind18 ();
	QCPP_DONEG();
}
void ad_zombiek_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind19 ();
	QCPP_DONEG();
}
void ad_zombiek_paind20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind20 ();
	QCPP_DONEG();
}
void ad_zombiek_paind21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind21 ();
	QCPP_DONEG();
}
void ad_zombiek_paind22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind22 ();
	QCPP_DONEG();
}
void ad_zombiek_paind23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paind23 ();
	QCPP_DONEG();
}
void ad_zombiek_painw10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw10 ();
	QCPP_DONEG();
}
void ad_zombiek_painw11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw11 ();
	QCPP_DONEG();
}
void ad_zombiek_painw12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw12 ();
	QCPP_DONEG();
}
void ad_zombiek_painw13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw13 ();
	QCPP_DONEG();
}
void ad_zombiek_painw14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw14 ();
	QCPP_DONEG();
}
void ad_zombiek_painw15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw15 ();
	QCPP_DONEG();
}
void ad_zombiek_painw16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw16 ();
	QCPP_DONEG();
}
void ad_zombiek_painw17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw17 ();
	QCPP_DONEG();
}
void ad_zombiek_painw18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw18 ();
	QCPP_DONEG();
}
void ad_zombiek_painw19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw19 ();
	QCPP_DONEG();
}
void ad_zombiek_painw20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw20 ();
	QCPP_DONEG();
}
void ad_zombiek_painw21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_painw21 ();
	QCPP_DONEG();
}
void ad_zombiek_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine1 ();
	QCPP_DONEG();
}
void ad_zombiek_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine2 ();
	QCPP_DONEG();
}
void ad_zombiek_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine3 ();
	QCPP_DONEG();
}
void ad_zombiek_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine4 ();
	QCPP_DONEG();
}
void ad_zombiek_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine5 ();
	QCPP_DONEG();
}
void ad_zombiek_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine6 ();
	QCPP_DONEG();
}
void ad_zombiek_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine7 ();
	QCPP_DONEG();
}
void ad_zombiek_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine8 ();
	QCPP_DONEG();
}
void ad_zombiek_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine9 ();
	QCPP_DONEG();
}
void ad_zombiek_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine10 ();
	QCPP_DONEG();
}
void ad_zombiek_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine11 ();
	QCPP_DONEG();
}
void ad_zombiek_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine12 ();
	QCPP_DONEG();
}
void ad_zombiek_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine13 ();
	QCPP_DONEG();
}
void ad_zombiek_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine14 ();
	QCPP_DONEG();
}
void ad_zombiek_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine15 ();
	QCPP_DONEG();
}
void ad_zombiek_paine16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine16 ();
	QCPP_DONEG();
}
void ad_zombiek_paine17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine17 ();
	QCPP_DONEG();
}
void ad_zombiek_paine18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine18 ();
	QCPP_DONEG();
}
void ad_zombiek_paine19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine19 ();
	QCPP_DONEG();
}
void ad_zombiek_paine20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine20 ();
	QCPP_DONEG();
}
void ad_zombiek_paine21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine21 ();
	QCPP_DONEG();
}
void ad_zombiek_paine22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine22 ();
	QCPP_DONEG();
}
void ad_zombiek_paine23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine23 ();
	QCPP_DONEG();
}
void ad_zombiek_paine24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine24 ();
	QCPP_DONEG();
}
void ad_zombiek_paine25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine25 ();
	QCPP_DONEG();
}
void ad_zombiek_paine26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine26 ();
	QCPP_DONEG();
}
void ad_zombiek_paine27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine27 ();
	QCPP_DONEG();
}
void ad_zombiek_paine28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine28 ();
	QCPP_DONEG();
}
void ad_zombiek_paine29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine29 ();
	QCPP_DONEG();
}
void ad_zombiek_paine30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine30 ();
	QCPP_DONEG();
}
void ad_zombiek_paine31 ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_paine31 ();
	QCPP_DONEG();
}
void ad_zombiek_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_zombiek_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_wakeup ();
	QCPP_DONEG();
}
void ad_zombiek_onground ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_onground (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombiek_knockdown ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_knockdown ();
	QCPP_DONEG();
}
void ad_zombiek_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_zombiek_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_zombiek_die ();
	QCPP_DONEG();
}
void ad_monster_zombiek ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_zombiek ();
	QCPP_DONEG();
}
} // namespace qct
