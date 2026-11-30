// ad_mon_bossidshub.cpp -- the game code of QuakeC's ad/ad_mon_bossidshub.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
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
constexpr int cnt = 519;
constexpr int think = 44;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int enemy = 75;
constexpr int view_ofs = 62;
constexpr int v_angle = 70;
constexpr int angles = 19;
constexpr int fixangle = 69;
constexpr int map = 457;
constexpr int nextthink = 46;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int count = 527;
constexpr int view_ofs_y = 63;
constexpr int view_ofs_z = 64;
constexpr int oldorigin = 13;
constexpr int max_health = 79;
constexpr int ad_movelast = 3315;
constexpr int origin = 10;
constexpr int health = 48;
constexpr int lip = 528;
constexpr int frame = 30;
constexpr int deadflag = 61;
constexpr int effects = 32;
constexpr int mdl = 496;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_sound = 3512;
constexpr int ad_pain_sound = 3495;
constexpr int ad_death_sound = 3497;
constexpr int ad_death_sound2 = 3498;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bboxtype = 3202;
constexpr int flags = 76;
constexpr int ad_bossflag = 3374;
constexpr int ad_no_liquiddmg = 3115;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int ad_steptype = 3559;
constexpr int ad_poisonous = 3098;
constexpr int velocity = 16;
constexpr int ad_lastorigin = 3091;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_reflectlightning = 3407;
constexpr int ad_reflectplasma = 3408;
constexpr int ad_reflectnails = 3409;
constexpr int ad_reflectaxe = 3410;
constexpr int ad_th_run = 3025;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
} // namespace fld
namespace qb
{
constexpr int lightstyle = 31;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int nextent = 41;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_bossidshub.qc:25
void ad_idshub_idle1 ()
{
	QCPP_ENTERF(18648, 2);
	// void() ad_idshub_idle1 =[ $idle1, ad_idshub_idle2 ] {};
	QCPP_STATE(0.0f, G->ad_idshub_idle2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:26
void ad_idshub_idle2 ()
{
	QCPP_ENTERF(18649, 2);
	// void() ad_idshub_idle2 =[ $idle2, ad_idshub_idle3 ] {};
	QCPP_STATE(1.0f, G->ad_idshub_idle3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:27
void ad_idshub_idle3 ()
{
	QCPP_ENTERF(18650, 2);
	// void() ad_idshub_idle3 =[ $idle3, ad_idshub_idle4 ] {};
	QCPP_STATE(2.0f, G->ad_idshub_idle4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:28
void ad_idshub_idle4 ()
{
	QCPP_ENTERF(18651, 2);
	// void() ad_idshub_idle4 =[ $idle4, ad_idshub_idle5 ] {};
	QCPP_STATE(3.0f, G->ad_idshub_idle5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:29
void ad_idshub_idle5 ()
{
	QCPP_ENTERF(18652, 2);
	// void() ad_idshub_idle5 =[ $idle5, ad_idshub_idle6 ] {};
	QCPP_STATE(4.0f, G->ad_idshub_idle6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:30
void ad_idshub_idle6 ()
{
	QCPP_ENTERF(18653, 2);
	// void() ad_idshub_idle6 =[ $idle6, ad_idshub_idle7 ] {};
	QCPP_STATE(5.0f, G->ad_idshub_idle7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:31
void ad_idshub_idle7 ()
{
	QCPP_ENTERF(18654, 2);
	// void() ad_idshub_idle7 =[ $idle7, ad_idshub_idle8 ] {};
	QCPP_STATE(6.0f, G->ad_idshub_idle8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:32
void ad_idshub_idle8 ()
{
	QCPP_ENTERF(18655, 2);
	// void() ad_idshub_idle8 =[ $idle8, ad_idshub_idle9 ] {};
	QCPP_STATE(7.0f, G->ad_idshub_idle9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:33
void ad_idshub_idle9 ()
{
	QCPP_ENTERF(18656, 2);
	// void() ad_idshub_idle9 =[ $idle9, ad_idshub_idle10 ] {};
	QCPP_STATE(8.0f, G->ad_idshub_idle10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:34
void ad_idshub_idle10 ()
{
	QCPP_ENTERF(18657, 2);
	// void() ad_idshub_idle10 =[ $idle10, ad_idshub_idle11 ] {};
	QCPP_STATE(9.0f, G->ad_idshub_idle11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:35
void ad_idshub_idle11 ()
{
	QCPP_ENTERF(18658, 2);
	// void() ad_idshub_idle11 =[ $idle11, ad_idshub_idle12 ] {};
	QCPP_STATE(10.0f, G->ad_idshub_idle12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:36
void ad_idshub_idle12 ()
{
	QCPP_ENTERF(18659, 2);
	// void() ad_idshub_idle12 =[ $idle12, ad_idshub_idle13 ] {};
	QCPP_STATE(11.0f, G->ad_idshub_idle13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:37
void ad_idshub_idle13 ()
{
	QCPP_ENTERF(18660, 2);
	// void() ad_idshub_idle13 =[ $idle13, ad_idshub_idle14 ] {};
	QCPP_STATE(12.0f, G->ad_idshub_idle14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:38
void ad_idshub_idle14 ()
{
	QCPP_ENTERF(18661, 2);
	// void() ad_idshub_idle14 =[ $idle14, ad_idshub_idle15 ] {};
	QCPP_STATE(13.0f, G->ad_idshub_idle15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:39
void ad_idshub_idle15 ()
{
	QCPP_ENTERF(18662, 2);
	// void() ad_idshub_idle15 =[ $idle15, ad_idshub_idle16 ] {};
	QCPP_STATE(14.0f, G->ad_idshub_idle16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:40
void ad_idshub_idle16 ()
{
	QCPP_ENTERF(18663, 2);
	// void() ad_idshub_idle16 =[ $idle16, ad_idshub_idle17 ] {};
	QCPP_STATE(15.0f, G->ad_idshub_idle17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:41
void ad_idshub_idle17 ()
{
	QCPP_ENTERF(18664, 2);
	// void() ad_idshub_idle17 =[ $idle17, ad_idshub_idle18 ] {};
	QCPP_STATE(16.0f, G->ad_idshub_idle18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:42
void ad_idshub_idle18 ()
{
	QCPP_ENTERF(18665, 2);
	// void() ad_idshub_idle18 =[ $idle18, ad_idshub_idle19 ] {};
	QCPP_STATE(17.0f, G->ad_idshub_idle19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:43
void ad_idshub_idle19 ()
{
	QCPP_ENTERF(18666, 2);
	// void() ad_idshub_idle19 =[ $idle19, ad_idshub_idle20 ] {};
	QCPP_STATE(18.0f, G->ad_idshub_idle20);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:44
void ad_idshub_idle20 ()
{
	QCPP_ENTERF(18667, 2);
	// void() ad_idshub_idle20 =[ $idle20, ad_idshub_idle21 ] {};
	QCPP_STATE(19.0f, G->ad_idshub_idle21);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:45
void ad_idshub_idle21 ()
{
	QCPP_ENTERF(18668, 2);
	// void() ad_idshub_idle21 =[ $idle21, ad_idshub_idle22 ] {};
	QCPP_STATE(20.0f, G->ad_idshub_idle22);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:46
void ad_idshub_idle22 ()
{
	QCPP_ENTERF(18669, 2);
	// void() ad_idshub_idle22 =[ $idle22, ad_idshub_idle23 ] {};
	QCPP_STATE(21.0f, G->ad_idshub_idle23);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:47
void ad_idshub_idle23 ()
{
	QCPP_ENTERF(18670, 2);
	// void() ad_idshub_idle23 =[ $idle23, ad_idshub_idle24 ] {};
	QCPP_STATE(22.0f, G->ad_idshub_idle24);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:48
void ad_idshub_idle24 ()
{
	QCPP_ENTERF(18671, 2);
	// void() ad_idshub_idle24 =[ $idle24, ad_idshub_idle25 ] {};
	QCPP_STATE(23.0f, G->ad_idshub_idle25);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:49
void ad_idshub_idle25 ()
{
	QCPP_ENTERF(18672, 2);
	// void() ad_idshub_idle25 =[ $idle25, ad_idshub_idle26 ] {};
	QCPP_STATE(24.0f, G->ad_idshub_idle26);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:50
void ad_idshub_idle26 ()
{
	QCPP_ENTERF(18673, 2);
	// void() ad_idshub_idle26 =[ $idle26, ad_idshub_idle27 ] {};
	QCPP_STATE(25.0f, G->ad_idshub_idle27);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:51
void ad_idshub_idle27 ()
{
	QCPP_ENTERF(18674, 2);
	// void() ad_idshub_idle27 =[ $idle27, ad_idshub_idle28 ] {};
	QCPP_STATE(26.0f, G->ad_idshub_idle28);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:52
void ad_idshub_idle28 ()
{
	QCPP_ENTERF(18675, 2);
	// void() ad_idshub_idle28 =[ $idle28, ad_idshub_idle29 ] {};
	QCPP_STATE(27.0f, G->ad_idshub_idle29);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:53
void ad_idshub_idle29 ()
{
	QCPP_ENTERF(18676, 2);
	// void() ad_idshub_idle29 =[ $idle29, ad_idshub_idle30 ] {};
	QCPP_STATE(28.0f, G->ad_idshub_idle30);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:54
void ad_idshub_idle30 ()
{
	QCPP_ENTERF(18677, 2);
	// void() ad_idshub_idle30 =[ $idle30, ad_idshub_idle31 ] {};
	QCPP_STATE(29.0f, G->ad_idshub_idle31);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:55
void ad_idshub_idle31 ()
{
	QCPP_ENTERF(18678, 2);
	// void() ad_idshub_idle31 =[ $idle31, ad_idshub_idle32 ] {};
	QCPP_STATE(30.0f, G->ad_idshub_idle32);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:56
void ad_idshub_idle32 ()
{
	QCPP_ENTERF(18679, 2);
	// void() ad_idshub_idle32 =[ $idle32, ad_idshub_idle33 ] {};
	QCPP_STATE(31.0f, G->ad_idshub_idle33);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:57
void ad_idshub_idle33 ()
{
	QCPP_ENTERF(18680, 2);
	// void() ad_idshub_idle33 =[ $idle33, ad_idshub_idle34 ] {};
	QCPP_STATE(32.0f, G->ad_idshub_idle34);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:58
void ad_idshub_idle34 ()
{
	QCPP_ENTERF(18681, 2);
	// void() ad_idshub_idle34 =[ $idle34, ad_idshub_idle35 ] {};
	QCPP_STATE(33.0f, G->ad_idshub_idle35);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:59
void ad_idshub_idle35 ()
{
	QCPP_ENTERF(18682, 2);
	// void() ad_idshub_idle35 =[ $idle35, ad_idshub_idle36 ] {};
	QCPP_STATE(34.0f, G->ad_idshub_idle36);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:60
void ad_idshub_idle36 ()
{
	QCPP_ENTERF(18683, 2);
	// void() ad_idshub_idle36 =[ $idle36, ad_idshub_idle37 ] {};
	QCPP_STATE(35.0f, G->ad_idshub_idle37);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:61
void ad_idshub_idle37 ()
{
	QCPP_ENTERF(18684, 2);
	// void() ad_idshub_idle37 =[ $idle37, ad_idshub_idle38 ] {};
	QCPP_STATE(36.0f, G->ad_idshub_idle38);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:62
void ad_idshub_idle38 ()
{
	QCPP_ENTERF(18685, 2);
	// void() ad_idshub_idle38 =[ $idle38, ad_idshub_idle39 ] {};
	QCPP_STATE(37.0f, G->ad_idshub_idle39);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:63
void ad_idshub_idle39 ()
{
	QCPP_ENTERF(18686, 2);
	// void() ad_idshub_idle39 =[ $idle39, ad_idshub_idle40 ] {};
	QCPP_STATE(38.0f, G->ad_idshub_idle40);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:64
void ad_idshub_idle40 ()
{
	QCPP_ENTERF(18687, 2);
	// void() ad_idshub_idle40 =[ $idle40, ad_idshub_idle41 ] {};
	QCPP_STATE(39.0f, G->ad_idshub_idle41);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:65
void ad_idshub_idle41 ()
{
	QCPP_ENTERF(18688, 2);
	// void() ad_idshub_idle41 =[ $idle41, ad_idshub_idle42 ] {};
	QCPP_STATE(40.0f, G->ad_idshub_idle42);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:66
void ad_idshub_idle42 ()
{
	QCPP_ENTERF(18689, 2);
	// void() ad_idshub_idle42 =[ $idle42, ad_idshub_idle43 ] {};
	QCPP_STATE(41.0f, G->ad_idshub_idle43);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:67
void ad_idshub_idle43 ()
{
	QCPP_ENTERF(18690, 2);
	// void() ad_idshub_idle43 =[ $idle43, ad_idshub_idle44 ] {};
	QCPP_STATE(42.0f, G->ad_idshub_idle44);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:68
void ad_idshub_idle44 ()
{
	QCPP_ENTERF(18691, 2);
	// void() ad_idshub_idle44 =[ $idle44, ad_idshub_idle45 ] {};
	QCPP_STATE(43.0f, G->ad_idshub_idle45);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:69
void ad_idshub_idle45 ()
{
	QCPP_ENTERF(18692, 2);
	// void() ad_idshub_idle45 =[ $idle45, ad_idshub_idle46 ] {};
	QCPP_STATE(44.0f, G->ad_idshub_idle46);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:70
void ad_idshub_idle46 ()
{
	QCPP_ENTERF(18693, 2);
	// void() ad_idshub_idle46 =[ $idle46, ad_idshub_idle1 ] {};
	QCPP_STATE(45.0f, G->ad_idshub_idle1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:73
void ad_idshub_pain1 ()
{
	QCPP_ENTERF(18694, 4);
	// void() ad_idshub_pain1 = [ $shake1,  ad_idshub_pain2 ] { lightstyle(0, "m");};
	QCPP_STATE(46.0f, G->ad_idshub_pain2);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(601381, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:74
void ad_idshub_pain2 ()
{
	QCPP_ENTERF(18695, 4);
	// void() ad_idshub_pain2 = [ $shake2,  ad_idshub_pain3 ] { lightstyle(0, "k");};
	QCPP_STATE(47.0f, G->ad_idshub_pain3);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(601386, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:75
void ad_idshub_pain3 ()
{
	QCPP_ENTERF(18696, 4);
	// void() ad_idshub_pain3 = [ $shake3,  ad_idshub_pain4 ] { lightstyle(0, "k");};
	QCPP_STATE(48.0f, G->ad_idshub_pain4);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(601391, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:76
void ad_idshub_pain4 ()
{
	QCPP_ENTERF(18697, 4);
	// void() ad_idshub_pain4 = [ $shake4,  ad_idshub_pain5 ] { lightstyle(0, "i");};
	QCPP_STATE(49.0f, G->ad_idshub_pain5);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(601396, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:77
void ad_idshub_pain5 ()
{
	QCPP_ENTERF(18698, 4);
	// void() ad_idshub_pain5 = [ $shake5,  ad_idshub_pain6 ] { lightstyle(0, "g");};
	QCPP_STATE(50.0f, G->ad_idshub_pain6);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(601401, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:78
void ad_idshub_pain6 ()
{
	QCPP_ENTERF(18699, 4);
	// void() ad_idshub_pain6 = [ $shake6,  ad_idshub_pain7 ] { lightstyle(0, "e");};
	QCPP_STATE(51.0f, G->ad_idshub_pain7);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(601406, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:79
void ad_idshub_pain7 ()
{
	QCPP_ENTERF(18700, 4);
	// void() ad_idshub_pain7 = [ $shake7,  ad_idshub_pain8 ] { lightstyle(0, "c");};
	QCPP_STATE(52.0f, G->ad_idshub_pain8);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(601411, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:80
void ad_idshub_pain8 ()
{
	QCPP_ENTERF(18701, 4);
	// void() ad_idshub_pain8 = [ $shake8,  ad_idshub_pain9 ] { lightstyle(0, "a");};
	QCPP_STATE(53.0f, G->ad_idshub_pain9);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(601416, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:81
void ad_idshub_pain9 ()
{
	QCPP_ENTERF(18702, 4);
	// void() ad_idshub_pain9 = [ $shake9,  ad_idshub_pain10 ] {lightstyle(0, "c");};
	QCPP_STATE(54.0f, G->ad_idshub_pain10);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(601421, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:82
void ad_idshub_pain10 ()
{
	QCPP_ENTERF(18703, 4);
	// void() ad_idshub_pain10 =[ $shake10, ad_idshub_pain11 ] {lightstyle(0, "e");};
	QCPP_STATE(55.0f, G->ad_idshub_pain11);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(601426, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:84
void ad_idshub_pain11 ()
{
	QCPP_ENTERF(18704, 4);
	// void() ad_idshub_pain11 =[ $shake11, ad_idshub_pain12 ] {lightstyle(0, "g");};
	QCPP_STATE(56.0f, G->ad_idshub_pain12);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(601431, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:85
void ad_idshub_pain12 ()
{
	QCPP_ENTERF(18705, 4);
	// void() ad_idshub_pain12 =[ $shake12, ad_idshub_pain13 ] {lightstyle(0, "i");};
	QCPP_STATE(57.0f, G->ad_idshub_pain13);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(601436, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:86
void ad_idshub_pain13 ()
{
	QCPP_ENTERF(18706, 4);
	// void() ad_idshub_pain13 =[ $shake13, ad_idshub_pain14 ] {lightstyle(0, "k");};
	QCPP_STATE(58.0f, G->ad_idshub_pain14);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(601441, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:87
void ad_idshub_pain14 ()
{
	QCPP_ENTERF(18707, 4);
	// void() ad_idshub_pain14 =[ $shake14, ad_idshub_pain15 ] {lightstyle(0, "m");};
	QCPP_STATE(59.0f, G->ad_idshub_pain15);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(601446, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:88
void ad_idshub_pain15 ()
{
	QCPP_ENTERF(18708, 4);
	// void() ad_idshub_pain15 =[ $shake15, ad_idshub_pain16 ] {lightstyle(0, "m");
	QCPP_STATE(60.0f, G->ad_idshub_pain16);
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
	// self.cnt = self.cnt + 1; if (self.cnt < 3) self.think = ad_idshub_pain1; };
	QSETF(G->self, fld::cnt, 601454, E(G->self)->cnt + 1.0f);
	if (E(G->self)->cnt < 3.0f)
	{
		QSETI(G->self, fld::think, 601459, G->ad_idshub_pain1);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:91
void ad_idshub_pain16 ()
{
	QCPP_ENTERF(18709, 4);
	// void() ad_idshub_pain16 =[ $shake16, ad_idshub_pain17 ] {lightstyle(0, "g");};
	QCPP_STATE(61.0f, G->ad_idshub_pain17);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(601465, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:92
void ad_idshub_pain17 ()
{
	QCPP_ENTERF(18710, 4);
	// void() ad_idshub_pain17 =[ $shake17, ad_idshub_pain18 ] {lightstyle(0, "c");};
	QCPP_STATE(62.0f, G->ad_idshub_pain18);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(601470, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:93
void ad_idshub_pain18 ()
{
	QCPP_ENTERF(18711, 4);
	// void() ad_idshub_pain18 =[ $shake18, ad_idshub_pain19 ] {lightstyle(0, "b");};
	QCPP_STATE(63.0f, G->ad_idshub_pain19);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55408, "b");
	QCPP_BUILTIN(601475, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:94
void ad_idshub_pain19 ()
{
	QCPP_ENTERF(18712, 4);
	// void() ad_idshub_pain19 =[ $shake19, ad_idshub_pain20 ] {lightstyle(0, "a");};
	QCPP_STATE(64.0f, G->ad_idshub_pain20);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(601480, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:95
void ad_idshub_pain20 ()
{
	QCPP_ENTERF(18713, 2);
	// void() ad_idshub_pain20 =[ $shake20, ad_idshub_pain20 ] {ad_finale_4();};
	QCPP_STATE(65.0f, G->ad_idshub_pain20);
	QCPP_CALL(601483, 0, qct::ad_finale_4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:101
void ad_finale_1 ()
{
	QCPP_ENTERF(18714, 6);
	int t0;
	glm::vec3 v0;
	// ad_intermission_running = ad_INTERMISSION_ENDGAME; //End of the game!
	G->ad_intermission_running = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// ad_intermission_exittime = time + 100000;   // never allow exit
	G->ad_intermission_exittime = G->time + 100000.0f;
	// self.owner = find (world, classname, "info_intermission");
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(56502, "info_intermission"));
	QSETI(G->self, fld::owner, 601491, I(OFS_RETURN));
	// if (!self.owner) dprint("Cannot find info_intermission");
	if (!E(G->self)->owner)
	{
		QBUILTIN(qb::dprint, QSTR(70000, "Cannot find info_intermission"));
	}
	// self.enemy = find (world, classname, "misc_teleporttrain");
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(62003, "misc_teleporttrain"));
	QSETI(G->self, fld::enemy, 601501, I(OFS_RETURN));
	// if (!self.enemy) dprint("Cannot find teleporttrain");
	if (!E(G->self)->enemy)
	{
		QBUILTIN(qb::dprint, QSTR(70001, "Cannot find teleporttrain"));
		// else remove (self.enemy);
	}
	else
	{
		QBUILTIN(qb::remove, QF(E(G->self)->enemy));
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
	}
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (ad_MSG_ALL, "");
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(53425, ""));
	// self.enemy = find (world, classname, "player");
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	QSETI(G->self, fld::enemy, 601520, I(OFS_RETURN));
	// while (self.enemy != world) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->enemy != G->world)) break;
		// self.enemy.view_ofs = '0 0 0';
		QSETV3(E(G->self)->enemy, fld::view_ofs, 601526, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.enemy.angles = self.enemy.v_angle = self.owner.mangle;
		t0 = E(G->self)->enemy;
		v0 = E(E(G->self)->owner)->mangle;
		QSETV3(E(G->self)->enemy, fld::v_angle, 601532, v0);
		QSETV3(t0, fld::angles, 601534, v0);
		// self.enemy.fixangle = ad_TRUE;  // turn this way immediately
		QSETF(E(G->self)->enemy, fld::fixangle, 601537, G->TRUE_);
		// self.enemy.map = self.map;
		QSETI(E(G->self)->enemy, fld::map, 601541, E(G->self)->map);
		// self.enemy.nextthink = time + 0.5;
		QSETF(E(G->self)->enemy, fld::nextthink, 601545, G->time + 0.5f);
		// self.enemy.takedamage = ad_DAMAGE_NO;
		QSETF(E(G->self)->enemy, fld::takedamage, 601548, 0.0f);
		// self.enemy.solid = ad_SOLID_NOT;
		QSETF(E(G->self)->enemy, fld::solid, 601551, 0.0f);
		// self.enemy.movetype = ad_MOVETYPE_NONE;
		QSETF(E(G->self)->enemy, fld::movetype, 601554, 0.0f);
		// self.enemy.modelindex = 0;
		QSETF(E(G->self)->enemy, fld::modelindex, 601557, 0.0f);
		// setorigin (self.enemy, self.owner.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->enemy), E(E(G->self)->owner)->origin);
		// self.enemy = find (self.enemy, classname, "player");
		QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::classname, QSTR(53483, "player"));
		QSETI(G->self, fld::enemy, 601567, I(OFS_RETURN));
	}
	// }
	// self.nextthink = time + 0.3;
	QSETF(G->self, fld::nextthink, 601571, G->time + 0.300000012f);
	// self.think = ad_finale_2;
	QSETI(G->self, fld::think, 601573, G->ad_finale_2);
	// self.count = 10;
	QSETF(G->self, fld::count, 601575, 10.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:142
void ad_finale_2 ()
{
	QCPP_ENTERF(18715, 3);
	float t0;
	// if (self.count < 0) ad_finale_3();
	if (E(G->self)->count < 0.0f)
	{
		qc::ad_finale_3();
		// };
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_VOICE, "misc/r_tele1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56854, "misc/r_tele1.wav"), 1.0f, G->TRUE_);
	// self.view_ofs_x = ad_crandom()*50;
	t0 = qc::ad_crandom() * 50.0f;
	QSETF(G->self, fld::view_ofs, 601591, t0);
	// self.view_ofs_y = -100;
	QSETF(G->self, fld::view_ofs_y, 601593, -100.0f);
	// self.view_ofs_z = random()*100;
	t0 = qbi::random() * 100.0f;
	QSETF(G->self, fld::view_ofs_z, 601597, t0);
	// self.oldorigin = self.origin + self.view_ofs;
	QSETV3(G->self, fld::oldorigin, 601602, E(G->self)->origin + E(G->self)->view_ofs);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->oldorigin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->oldorigin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.oldorigin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->oldorigin.z);
	// self.count = self.count - 1;
	QSETF(G->self, fld::count, 601621, E(G->self)->count - 1.0f);
	// self.nextthink = time + random()*0.5;
	t0 = qbi::random() * 0.5f;
	QSETF(G->self, fld::nextthink, 601626, G->time + t0);
	// self.think = ad_finale_2;
	QSETI(G->self, fld::think, 601628, G->ad_finale_2);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:166
void ad_finale_3 ()
{
	QCPP_ENTERF(18716, 6);
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
	F(OFS_PARM2) = QF(E(G->self)->ad_death_sound);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(601636, 5, qct::sound);
	// lightstyle(0, "abcdefghijklmlkjihgfedcb");
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(62009, "abcdefghijklmlkjihgfedcb");
	QCPP_BUILTIN(601639, 2, 31); // lightstyle
	// ad_idshub_pain1();
	QCPP_CALL(601640, 0, qct::ad_idshub_pain1);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:177
void ad_finale_4 ()
{
	QCPP_ENTERF(18717, 6);
	float t1;
	int ad_entlist, t0;
	glm::vec3 v0;
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound2, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound2)), 1.0f, G->TRUE_);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 601649, E(G->self)->origin);
	// ad_entlist = nextent(world);
	ad_entlist = QBUILTINI(qb::nextent, G->world);
	// while (ad_entlist) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_entlist) break;
		// if (ad_entlist.flags & ad_FL_MONSTER && ad_entlist.health > 0) {
		t0 = QI((float)((int)E(ad_entlist)->flags & (int)G->FL_MONSTER_));
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			t1 = E(ad_entlist)->health > 0.0f;
		}
		if (QF(t0) && t1)
		{
			// self.view_ofs = self.origin + ad_vecrand(0,64,ad_TRUE);
			v0 = E(G->self)->origin;
			v0 = v0 + qc::ad_vecrand(0.0f, 64.0f, G->TRUE_);
			QSETV3(G->self, fld::view_ofs, 601669, v0);
			// self.view_ofs_z = 50 + random()*200;
			t0 = QI(qbi::random() * 200.0f);
			QSETF(G->self, fld::view_ofs_z, 601674, 50.0f + QF(t0));
			// setorigin(ad_entlist, self.view_ofs);
			QBUILTIN(qb::setorigin, ad_entlist, E(G->self)->view_ofs);
			// ad_entlist.max_health = ad_MON_GIBFOUNTAIN;
			QSETF(ad_entlist, fld::max_health, 601679, G->CONTENT_WATER_);
			// ad_monster_remove_kill(ad_entlist, ad_TRUE, ad_TRUE);
			qc::ad_monster_remove_kill(ad_entlist, G->TRUE_, G->TRUE_);
		}
		// ad_entlist = nextent(ad_entlist);
		ad_entlist = QBUILTINI(qb::nextent, ad_entlist);
	}
	// }
	// self.ad_movelast = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_movelast, 601690, I(OFS_RETURN));
	// self.ad_movelast.oldorigin = self.origin - '0 0 -300';
	QSETV3(E(G->self)->ad_movelast, fld::oldorigin, 601695, E(G->self)->origin - glm::vec3(0.0f, 0.0f, -300.0f));
	// setorigin (self.ad_movelast, self.ad_movelast.oldorigin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_movelast), E(E(G->self)->ad_movelast)->oldorigin);
	// setmodel (self.ad_movelast, ad_MODEL_BROKEN);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_movelast), G->ad_MODEL_BROKEN);
	// self.enemy = self.ad_movelast;
	QSETI(G->self, fld::enemy, 601705, E(G->self)->ad_movelast);
	// self.count = 16;
	QSETF(G->self, fld::count, 601707, 16.0f);
	// while (self.count > 0) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->count > 0.0f)) break;
		// self.view_ofs = ad_vecrand(0,64,ad_TRUE);    // random xyz volume loc
		QSETV(OFS_RETURN, qc::ad_vecrand(0.0f, 64.0f, G->TRUE_));
		QSETV3(G->self, fld::view_ofs, 601716, QV(OFS_RETURN));
		// self.view_ofs_z = 50 + random()*200;   // Extra lift up
		t0 = QI(qbi::random() * 200.0f);
		QSETF(G->self, fld::view_ofs_z, 601721, 50.0f + QF(t0));
		// self.origin = self.oldorigin + self.view_ofs; // Move origin around
		QSETV3(G->self, fld::origin, 601726, E(G->self)->oldorigin + E(G->self)->view_ofs);
		// self.health = 0 - random()*200;     // Velocity boast
		t0 = QI(qbi::random() * 200.0f);
		QSETF(G->self, fld::health, 601731, 0.0f - QF(t0));
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 601734, F(OFS_RETURN));
		// if (self.lip < 0.1) ad_ThrowGib(1, 1);
		if (E(G->self)->lip < 0.100000001f)
		{
			qc::ad_ThrowGib(1.0f, 1.0f);
			// else if (self.lip < 0.3) ad_ThrowGib(2, 1);
		}
		else if (E(G->self)->lip < 0.300000012f)
		{
			qc::ad_ThrowGib(2.0f, 1.0f);
			// else if (self.lip < 0.5) ad_ThrowGib(4, 1+random()*3);
		}
		else if (E(G->self)->lip < 0.5f)
		{
			t0 = QI(qbi::random() * 3.0f);
			qc::ad_ThrowGib(4.0f, 1.0f + QF(t0));
			// else ad_ThrowGib(5, 1+random()*3);
		}
		else
		{
			t0 = QI(qbi::random() * 3.0f);
			qc::ad_ThrowGib(5.0f, 1.0f + QF(t0));
			// self.count = self.count - 1;
		}
		QSETF(G->self, fld::count, 601768, E(G->self)->count - 1.0f);
	}
	// }
	// if (ad_Client_QueryEvilmode()) {
	t0 = QI(qc::ad_Client_QueryEvilmode() != 0.0f);
	if (t0)
	{
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
		// WriteString (ad_MSG_ALL, "Congratulations and well done! You have\nbeaten the hideous Shub-Niggurath, and\nher hundreds of ugly changelings and\nmonsters. You h
		qc::WriteString(G->VR_ATT_DAGGER_, QSTR(70005, "Congratulations and well done! You have\nbeaten the hideous S..."));
		// self.oldorigin = self.oldorigin - '32 235 0';
		QSETV3(G->self, fld::oldorigin, 601782, E(G->self)->oldorigin - glm::vec3(32.0f, 235.0f, 0.0f));
		// setorigin (self.ad_movelast, self.oldorigin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_movelast), E(G->self)->oldorigin);
		// setmodel (self.ad_movelast, ad_MODEL_PLAYER_DANCE);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_movelast), G->ad_MODEL_PLAYER_DANCE);
		// self.ad_movelast.angles = '0 330 0';
		QSETV3(E(G->self)->ad_movelast, fld::angles, 601791, glm::vec3(0.0f, 330.0f, 0.0f));
		// self.ad_movelast.frame = 0;
		QSETF(E(G->self)->ad_movelast, fld::frame, 601794, 0.0f);
		// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
		// WriteByte (ad_MSG_ALL, 35);
		qc::WriteByte(G->VR_ATT_DAGGER_, 35.0f);
		// WriteByte (ad_MSG_ALL, 35);
		qc::WriteByte(G->VR_ATT_DAGGER_, 35.0f);
		// lightstyle(0, "m");
		QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
		// else {
		// WriteByte (ad_MSG_ALL, ad_SVC_FINALE);
	}
	else
	{
		qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
		// WriteString (ad_MSG_ALL, "Congratulations and well done! You have\nbeaten the hideous Shub-Niggurath, and\nher hundreds of ugly changelings and\nmonsters. You h
		qc::WriteString(G->VR_ATT_DAGGER_, QSTR(70012, "Congratulations and well done! You have\nbeaten the hideous S..."));
		// self.oldorigin = self.oldorigin - '32 264 0';
		QSETV3(G->self, fld::oldorigin, 601817, E(G->self)->oldorigin - glm::vec3(32.0f, 264.0f, 0.0f));
		// setorigin (self.ad_movelast, self.oldorigin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_movelast), E(G->self)->oldorigin);
		// setmodel (self.ad_movelast, ad_MODEL_PLAYER);
		QBUILTIN(qb::setmodel, QF(E(G->self)->ad_movelast), G->ad_MODEL_PLAYER);
		// self.ad_movelast.angles = '0 290 0';
		QSETV3(E(G->self)->ad_movelast, fld::angles, 601826, glm::vec3(0.0f, 290.0f, 0.0f));
		// self.ad_movelast.frame = 1;
		QSETF(E(G->self)->ad_movelast, fld::frame, 601829, 1.0f);
		// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
		// WriteByte (ad_MSG_ALL, 3);
		qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
		// WriteByte (ad_MSG_ALL, 3);
		qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
		// lightstyle(0, "m");
		QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
		// ad_entity_hide(self);
	}
	qc::ad_entity_hide(G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:269
void ad_idshub_pain (int, int, float)
{
	QCPP_ENTERF(18718, 4);
	// self.health = self.max_health;  // reset health
	QSETF(G->self, fld::health, 601847, E(G->self)->max_health);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:275
void ad_idshub_die ()
{
	QCPP_ENTERF(18719, 7);
	// self.deadflag = ad_DEAD_DEAD; // Nour bites the dust
	QSETF(G->self, fld::deadflag, 601850, G->VR_ATT_DAGGER_);
	// self.effects = 0;   // Remove effects on death
	QSETF(G->self, fld::effects, 601852, 0.0f);
	// self.max_health = ad_MON_GIBEXPLOSION;
	QSETF(G->self, fld::max_health, 601854, G->CONTENT_SLIME_);
	// ad_finale_1();
	qc::ad_finale_1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_bossidshub.qc:286
void ad_monster_oldone ()
{
	QCPP_ENTERF(18720, 1);
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/oldone.mdl";
	QSETI(G->self, fld::mdl, 601862, QSTR(62020, "progs/oldone.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_idle_sound = "boss2/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 601866, QSTR(62021, "boss2/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_sound = "boss2/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 601870, QSTR(53662, "boss2/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.ad_pain_sound = ad_SOUND_EMPTY;
	QSETI(G->self, fld::ad_pain_sound, 601874, G->ad_SOUND_EMPTY);
	// self.ad_death_sound = "boss2/death.wav";
	QSETI(G->self, fld::ad_death_sound, 601876, QSTR(62008, "boss2/death.wav"));
	// self.ad_death_sound2 = "boss2/pop2.wav";
	QSETI(G->self, fld::ad_death_sound2, 601878, QSTR(62010, "boss2/pop2.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound (self.ad_death_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound2));
	// precache_model (ad_MODEL_PLAYER_DANCE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PLAYER_DANCE);
	// precache_sound ("boss2/funk_crush.wav");
	QBUILTIN(qb::precache_sound, QSTR(70013, "boss2/funk_crush.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	QSETF(G->self, fld::solid, 601888, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	QSETF(G->self, fld::movetype, 601890, 0.0f);
	// self.ad_bbmins = '-96 -96 -24'; // has own entity setup
	QSETV3(G->self, fld::ad_bbmins, 601892, glm::vec3(-96.0f, -96.0f, -24.0f));
	// self.ad_bbmaxs = '96 96 192';
	QSETV3(G->self, fld::ad_bbmaxs, 601894, glm::vec3(96.0f, 96.0f, 192.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM; // Custom BBox size
	QSETF(G->self, fld::ad_bboxtype, 601896, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	QSETF(G->self, fld::flags, 601898, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	QSETF(G->self, fld::ad_bossflag, 601900, G->TRUE_);
	// self.health = self.max_health = 40000; // kill ONLY by telefrag
	QSETF(G->self, fld::max_health, 601902, 40000.0f);
	QSETF(G->self, fld::health, 601904, 40000.0f);
	// self.ad_no_liquiddmg = ad_TRUE;  // no slime/lava damage
	QSETF(G->self, fld::ad_no_liquiddmg, 601906, G->TRUE_);
	// self.ad_gibbed = ad_FALSE;   // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 601908, 0.0f);
	// self.ad_pain_longanim = ad_FALSE;  // No special axe animation
	QSETF(G->self, fld::ad_pain_longanim, 601910, 0.0f);
	// self.ad_blockudeath = ad_TRUE;  // no humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 601912, G->TRUE_);
	// self.ad_steptype = ad_FS_FLYING;  // Stationary, no feet sound
	QSETF(G->self, fld::ad_steptype, 601914, G->MOVETYPE_BOUNCE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	QSETF(G->self, fld::ad_poisonous, 601916, 0.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	QSETV3(G->self, fld::velocity, 601918, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	QSETV3(G->self, fld::ad_lastorigin, 601921, E(G->self)->origin);
	// self.ad_deathstring = " became one with Shub-Niggurath\n";
	QSETI(G->self, fld::ad_deathstring, 601923, QSTR(56661, " became one with Shub-Niggurath\n"));
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self);
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	QSETF(G->self, fld::ad_resist_nails, 601927, 1.0f);
	QSETF(G->self, fld::ad_resist_shells, 601929, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	QSETF(G->self, fld::ad_resist_cells, 601931, 1.0f);
	QSETF(G->self, fld::ad_resist_rockets, 601933, 1.0f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	QSETF(G->self, fld::ad_reflectlightning, 601935, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	QSETF(G->self, fld::ad_reflectplasma, 601937, G->TRUE_);
	// self.ad_reflectnails = ad_TRUE;  // Reflect nail projectiles
	QSETF(G->self, fld::ad_reflectnails, 601939, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	QSETF(G->self, fld::ad_reflectaxe, 601941, G->TRUE_);
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_idshub_idle1;
	QSETI(G->self, fld::ad_th_run, 601943, G->ad_idshub_idle1);
	QSETI(G->self, fld::ad_th_walk, 601945, G->ad_idshub_idle1);
	QSETI(G->self, fld::ad_th_stand, 601947, G->ad_idshub_idle1);
	// self.ad_th_pain = ad_idshub_pain;
	QSETI(G->self, fld::ad_th_pain, 601949, G->ad_idshub_pain);
	// self.ad_th_die = ad_idshub_die;
	QSETI(G->self, fld::ad_th_die, 601951, G->ad_idshub_die);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.ad_classtype = ad_CT_MONIDSHUB;
	QSETF(G->self, fld::ad_classtype, 601954, G->ad_CT_MONIDSHUB);
	// self.ad_classgroup = ad_CG_BOSS;
	QSETF(G->self, fld::ad_classgroup, 601956, G->ad_CG_BOSS);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 601958, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 601960, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.takedamage = ad_DAMAGE_YES;    // Can be telefragged!
	QSETF(G->self, fld::takedamage, 601969, G->TRUE_);
	// self.think = ad_idshub_idle1;
	QSETI(G->self, fld::think, 601971, G->ad_idshub_idle1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 601974, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_idshub_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle1 ();
	QCPP_DONEG();
}
void ad_idshub_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle2 ();
	QCPP_DONEG();
}
void ad_idshub_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle3 ();
	QCPP_DONEG();
}
void ad_idshub_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle4 ();
	QCPP_DONEG();
}
void ad_idshub_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle5 ();
	QCPP_DONEG();
}
void ad_idshub_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle6 ();
	QCPP_DONEG();
}
void ad_idshub_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle7 ();
	QCPP_DONEG();
}
void ad_idshub_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle8 ();
	QCPP_DONEG();
}
void ad_idshub_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle9 ();
	QCPP_DONEG();
}
void ad_idshub_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle10 ();
	QCPP_DONEG();
}
void ad_idshub_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle11 ();
	QCPP_DONEG();
}
void ad_idshub_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle12 ();
	QCPP_DONEG();
}
void ad_idshub_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle13 ();
	QCPP_DONEG();
}
void ad_idshub_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle14 ();
	QCPP_DONEG();
}
void ad_idshub_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle15 ();
	QCPP_DONEG();
}
void ad_idshub_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle16 ();
	QCPP_DONEG();
}
void ad_idshub_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle17 ();
	QCPP_DONEG();
}
void ad_idshub_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle18 ();
	QCPP_DONEG();
}
void ad_idshub_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle19 ();
	QCPP_DONEG();
}
void ad_idshub_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle20 ();
	QCPP_DONEG();
}
void ad_idshub_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle21 ();
	QCPP_DONEG();
}
void ad_idshub_idle22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle22 ();
	QCPP_DONEG();
}
void ad_idshub_idle23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle23 ();
	QCPP_DONEG();
}
void ad_idshub_idle24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle24 ();
	QCPP_DONEG();
}
void ad_idshub_idle25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle25 ();
	QCPP_DONEG();
}
void ad_idshub_idle26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle26 ();
	QCPP_DONEG();
}
void ad_idshub_idle27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle27 ();
	QCPP_DONEG();
}
void ad_idshub_idle28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle28 ();
	QCPP_DONEG();
}
void ad_idshub_idle29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle29 ();
	QCPP_DONEG();
}
void ad_idshub_idle30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle30 ();
	QCPP_DONEG();
}
void ad_idshub_idle31 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle31 ();
	QCPP_DONEG();
}
void ad_idshub_idle32 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle32 ();
	QCPP_DONEG();
}
void ad_idshub_idle33 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle33 ();
	QCPP_DONEG();
}
void ad_idshub_idle34 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle34 ();
	QCPP_DONEG();
}
void ad_idshub_idle35 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle35 ();
	QCPP_DONEG();
}
void ad_idshub_idle36 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle36 ();
	QCPP_DONEG();
}
void ad_idshub_idle37 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle37 ();
	QCPP_DONEG();
}
void ad_idshub_idle38 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle38 ();
	QCPP_DONEG();
}
void ad_idshub_idle39 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle39 ();
	QCPP_DONEG();
}
void ad_idshub_idle40 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle40 ();
	QCPP_DONEG();
}
void ad_idshub_idle41 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle41 ();
	QCPP_DONEG();
}
void ad_idshub_idle42 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle42 ();
	QCPP_DONEG();
}
void ad_idshub_idle43 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle43 ();
	QCPP_DONEG();
}
void ad_idshub_idle44 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle44 ();
	QCPP_DONEG();
}
void ad_idshub_idle45 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle45 ();
	QCPP_DONEG();
}
void ad_idshub_idle46 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_idle46 ();
	QCPP_DONEG();
}
void ad_idshub_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain1 ();
	QCPP_DONEG();
}
void ad_idshub_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain2 ();
	QCPP_DONEG();
}
void ad_idshub_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain3 ();
	QCPP_DONEG();
}
void ad_idshub_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain4 ();
	QCPP_DONEG();
}
void ad_idshub_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain5 ();
	QCPP_DONEG();
}
void ad_idshub_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain6 ();
	QCPP_DONEG();
}
void ad_idshub_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain7 ();
	QCPP_DONEG();
}
void ad_idshub_pain8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain8 ();
	QCPP_DONEG();
}
void ad_idshub_pain9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain9 ();
	QCPP_DONEG();
}
void ad_idshub_pain10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain10 ();
	QCPP_DONEG();
}
void ad_idshub_pain11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain11 ();
	QCPP_DONEG();
}
void ad_idshub_pain12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain12 ();
	QCPP_DONEG();
}
void ad_idshub_pain13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain13 ();
	QCPP_DONEG();
}
void ad_idshub_pain14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain14 ();
	QCPP_DONEG();
}
void ad_idshub_pain15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain15 ();
	QCPP_DONEG();
}
void ad_idshub_pain16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain16 ();
	QCPP_DONEG();
}
void ad_idshub_pain17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain17 ();
	QCPP_DONEG();
}
void ad_idshub_pain18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain18 ();
	QCPP_DONEG();
}
void ad_idshub_pain19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain19 ();
	QCPP_DONEG();
}
void ad_idshub_pain20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain20 ();
	QCPP_DONEG();
}
void ad_finale_1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_finale_1 ();
	QCPP_DONEG();
}
void ad_finale_2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_finale_2 ();
	QCPP_DONEG();
}
void ad_finale_3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_finale_3 ();
	QCPP_DONEG();
}
void ad_finale_4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_finale_4 ();
	QCPP_DONEG();
}
void ad_idshub_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_idshub_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_idshub_die ();
	QCPP_DONEG();
}
void ad_monster_oldone ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_oldone ();
	QCPP_DONEG();
}
} // namespace qct
