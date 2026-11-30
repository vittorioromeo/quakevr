// ad_mon_hogre.cpp -- the game code of QuakeC's ad/ad_mon_hogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogre.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_ogre.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogre.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hogre_stand1 = 16066;
constexpr int ad_hogre_stand2 = 16067;
constexpr int ad_hogre_stand3 = 16068;
constexpr int ad_hogre_stand4 = 16069;
constexpr int ad_hogre_stand5 = 16070;
constexpr int ad_hogre_stand6 = 16071;
constexpr int ad_hogre_stand7 = 16072;
constexpr int ad_hogre_stand8 = 16073;
constexpr int ad_hogre_walkB1 = 16074;
constexpr int ad_hogre_walkB2 = 16075;
constexpr int ad_hogre_walkB3 = 16076;
constexpr int ad_hogre_walkB4 = 16077;
constexpr int ad_hogre_walkB5 = 16078;
constexpr int ad_hogre_walkB6 = 16079;
constexpr int ad_hogre_walkB7 = 16080;
constexpr int ad_hogre_walkB8 = 16081;
constexpr int ad_hogre_walkB9 = 16082;
constexpr int ad_hogre_walkB10 = 16083;
constexpr int ad_hogre_walkB11 = 16084;
constexpr int ad_hogre_walkB12 = 16085;
constexpr int ad_hogre_walk1 = 16086;
constexpr int ad_hogre_walk2 = 16087;
constexpr int ad_hogre_walk3 = 16088;
constexpr int ad_hogre_walk4 = 16089;
constexpr int ad_hogre_walk5 = 16090;
constexpr int ad_hogre_walk6 = 16091;
constexpr int ad_hogre_walk7 = 16092;
constexpr int ad_hogre_walk8 = 16093;
constexpr int ad_hogre_walk9 = 16094;
constexpr int ad_hogre_walk10 = 16095;
constexpr int ad_hogre_walk11 = 16096;
constexpr int ad_hogre_walk12 = 16097;
constexpr int ad_hogre_run1 = 16098;
constexpr int ad_hogre_run2 = 16099;
constexpr int ad_hogre_run3 = 16100;
constexpr int ad_hogre_run4 = 16101;
constexpr int ad_hogre_run5 = 16102;
constexpr int ad_hogre_run6 = 16103;
constexpr int ad_hogre_run7 = 16104;
constexpr int ad_hogre_run8 = 16105;
constexpr int ad_hogre_swing1 = 16106;
constexpr int ad_hogre_swing2 = 16107;
constexpr int ad_hogre_swing3 = 16108;
constexpr int ad_hogre_swing4 = 16109;
constexpr int ad_hogre_swing5 = 16110;
constexpr int ad_hogre_swing6 = 16111;
constexpr int ad_hogre_swing7 = 16112;
constexpr int ad_hogre_swing8 = 16113;
constexpr int ad_hogre_swing9 = 16114;
constexpr int ad_hogre_swing10 = 16115;
constexpr int ad_hogre_swing11 = 16116;
constexpr int ad_hogre_swing12 = 16117;
constexpr int ad_hogre_swing13 = 16118;
constexpr int ad_hogre_swing14 = 16119;
constexpr int ad_hogre_smash1 = 16120;
constexpr int ad_hogre_smash2 = 16121;
constexpr int ad_hogre_smash3 = 16122;
constexpr int ad_hogre_smash4 = 16123;
constexpr int ad_hogre_smash5 = 16124;
constexpr int ad_hogre_smash6 = 16125;
constexpr int ad_hogre_smash7 = 16126;
constexpr int ad_hogre_smash8 = 16127;
constexpr int ad_hogre_smash9 = 16128;
constexpr int ad_hogre_smash10 = 16129;
constexpr int ad_hogre_smash11 = 16130;
constexpr int ad_hogre_smash12 = 16131;
constexpr int ad_hogre_smash13 = 16132;
constexpr int ad_hogre_smash14 = 16133;
constexpr int ad_hogre_thrust1 = 16134;
constexpr int ad_hogre_thrust2 = 16135;
constexpr int ad_hogre_thrust3 = 16136;
constexpr int ad_hogre_thrust4 = 16137;
constexpr int ad_hogre_thrust5 = 16138;
constexpr int ad_hogre_thrust6 = 16139;
constexpr int ad_hogre_thrust7 = 16140;
constexpr int ad_hogre_thrust8 = 16141;
constexpr int ad_hogre_thrust9 = 16142;
constexpr int ad_hogre_thrust10 = 16143;
constexpr int ad_hogre_thrust11 = 16144;
constexpr int ad_hogre_thrust12 = 16145;
constexpr int ad_hogre_thrust13 = 16146;
constexpr int ad_hogre_thrust14 = 16147;
constexpr int ad_hogre_melee = 16148;
constexpr int ad_hogre_shoot1 = 16149;
constexpr int ad_hogre_shoot2 = 16150;
constexpr int ad_hogre_shoot3 = 16151;
constexpr int ad_hogre_shoot4 = 16152;
constexpr int ad_hogre_shoot5 = 16153;
constexpr int ad_hogre_shoot6 = 16154;
constexpr int ad_hogre_shoot7 = 16155;
constexpr int ad_hogre_painA1 = 16156;
constexpr int ad_hogre_painA2 = 16157;
constexpr int ad_hogre_painA3 = 16158;
constexpr int ad_hogre_painA4 = 16159;
constexpr int ad_hogre_painA5 = 16160;
constexpr int ad_hogre_painB1 = 16161;
constexpr int ad_hogre_painB2 = 16162;
constexpr int ad_hogre_painB3 = 16163;
constexpr int ad_hogre_painB4 = 16164;
constexpr int ad_hogre_painB5 = 16165;
constexpr int ad_hogre_painB6 = 16166;
constexpr int ad_hogre_painB7 = 16167;
constexpr int ad_hogre_painB8 = 16168;
constexpr int ad_hogre_painB9 = 16169;
constexpr int ad_hogre_painB10 = 16170;
constexpr int ad_hogre_painB11 = 16171;
constexpr int ad_hogre_painB12 = 16172;
constexpr int ad_hogre_painB13 = 16173;
constexpr int ad_hogre_painC1 = 16174;
constexpr int ad_hogre_painC2 = 16175;
constexpr int ad_hogre_painC3 = 16176;
constexpr int ad_hogre_painC4 = 16177;
constexpr int ad_hogre_painC5 = 16178;
constexpr int ad_hogre_painC6 = 16179;
constexpr int ad_hogre_painC7 = 16180;
constexpr int ad_hogre_painC8 = 16181;
constexpr int ad_hogre_painC9 = 16182;
constexpr int ad_hogre_painC10 = 16183;
constexpr int ad_hogre_painC11 = 16184;
constexpr int ad_hogre_painC12 = 16185;
constexpr int ad_hogre_painC13 = 16186;
constexpr int ad_hogre_painC14 = 16187;
constexpr int ad_hogre_painC15 = 16188;
constexpr int ad_hogre_painC16 = 16189;
constexpr int ad_hogre_painC17 = 16190;
constexpr int ad_hogre_pain = 16191;
constexpr int ad_hogre_dieS1 = 16192;
constexpr int ad_hogre_dieS2 = 16193;
constexpr int ad_hogre_dieS3 = 16194;
constexpr int ad_hogre_dieS4 = 16195;
constexpr int ad_hogre_dieS5 = 16196;
constexpr int ad_hogre_dieS6 = 16197;
constexpr int ad_hogre_dieS7 = 16198;
constexpr int ad_hogre_dieS8 = 16199;
constexpr int ad_hogre_dieS9 = 16200;
constexpr int ad_hogre_dieS10 = 16201;
constexpr int ad_hogre_dieA1 = 16202;
constexpr int ad_hogre_dieA2 = 16203;
constexpr int ad_hogre_dieA3 = 16204;
constexpr int ad_hogre_dieA4 = 16205;
constexpr int ad_hogre_dieA5 = 16206;
constexpr int ad_hogre_dieA6 = 16207;
constexpr int ad_hogre_dieA7 = 16208;
constexpr int ad_hogre_dieA8 = 16209;
constexpr int ad_hogre_dieA9 = 16210;
constexpr int ad_hogre_dieA10 = 16211;
constexpr int ad_hogre_dieB1 = 16212;
constexpr int ad_hogre_dieB2 = 16213;
constexpr int ad_hogre_dieB3 = 16214;
constexpr int ad_hogre_dieB4 = 16215;
constexpr int ad_hogre_dieB5 = 16216;
constexpr int ad_hogre_dieB6 = 16217;
constexpr int ad_hogre_dieB7 = 16218;
constexpr int ad_hogre_dieB8 = 16219;
constexpr int ad_hogre_dieB9 = 16220;
constexpr int ad_hogre_dieB10 = 16221;
constexpr int ad_hogre_dieB11 = 16222;
constexpr int ad_hogre_dieB12 = 16223;
constexpr int ad_hogre_dieB13 = 16224;
constexpr int ad_hogre_dieB14 = 16225;
constexpr int ad_hogre_die = 16226;
constexpr int ad_hogre_sound = 16227;
constexpr int ad_hogre_wakeup1a = 16228;
constexpr int ad_hogre_wakeup2a = 16229;
constexpr int ad_hogre_wakeup3a = 16230;
constexpr int ad_hogre_wakeup4a = 16231;
constexpr int ad_hogre_wakeup5a = 16232;
constexpr int ad_hogre_wakeup6a = 16233;
constexpr int ad_hogre_wakeup7a = 16234;
constexpr int ad_hogre_wakeup8a = 16235;
constexpr int ad_hogre_wakeup9a = 16236;
constexpr int ad_hogre_wakeup1b = 16237;
constexpr int ad_hogre_wakeup2b = 16238;
constexpr int ad_hogre_wakeup3b = 16239;
constexpr int ad_hogre_wakeup4b = 16240;
constexpr int ad_hogre_wakeup5b = 16241;
constexpr int ad_hogre_wakeup6b = 16242;
constexpr int ad_hogre_wakeup7b = 16243;
constexpr int ad_hogre_wakeup8b = 16244;
constexpr int ad_hogre_wakeup9b = 16245;
constexpr int ad_hogre_wakeup1 = 16246;
constexpr int ad_monster_hogre = 16247;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_hogre.qc:84
void ad_hogre_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand1, 2);
	// void() ad_hogre_stand1 =[ $stand1, ad_hogre_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_hogre_stand2);
	QCPP_CALL(570865, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(570866, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:85
void ad_hogre_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand2, 2);
	// void() ad_hogre_stand2 =[ $stand2, ad_hogre_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_hogre_stand3);
	QCPP_CALL(570869, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:86
void ad_hogre_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand3, 2);
	// void() ad_hogre_stand3 =[ $stand3, ad_hogre_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_hogre_stand4);
	QCPP_CALL(570872, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:87
void ad_hogre_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand4, 2);
	// void() ad_hogre_stand4 =[ $stand4, ad_hogre_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_hogre_stand5);
	QCPP_CALL(570875, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:88
void ad_hogre_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand5, 2);
	// void() ad_hogre_stand5 =[ $stand5, ad_hogre_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_hogre_stand6);
	QCPP_CALL(570878, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:89
void ad_hogre_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand6, 2);
	// void() ad_hogre_stand6 =[ $stand6, ad_hogre_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_hogre_stand7);
	QCPP_CALL(570881, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:90
void ad_hogre_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand7, 2);
	// void() ad_hogre_stand7 =[ $stand7, ad_hogre_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_hogre_stand8);
	QCPP_CALL(570884, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:91
void ad_hogre_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_stand8, 2);
	// void() ad_hogre_stand8 =[ $stand8, ad_hogre_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_hogre_stand1);
	QCPP_CALL(570887, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogre.qc:94
void ad_hogre_walkB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB1, 3);
	// void() ad_hogre_walkB1 =[ $walkB1, ad_hogre_walkB2 ] {ad_ai_walk(4);};
	QCPP_STATE(20.0f, G->ad_hogre_walkB2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570891, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:95
void ad_hogre_walkB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB2, 3);
	// void() ad_hogre_walkB2 =[ $walkB2, ad_hogre_walkB3 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_hogre_walkB3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(570895, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:96
void ad_hogre_walkB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB3, 2);
	// void() ad_hogre_walkB3 =[ $walkB3, ad_hogre_walkB4 ] {ad_monster_idle_sound(); ad_ai_walk(6);};
	QCPP_STATE(22.0f, G->ad_hogre_walkB4);
	QCPP_CALL(570898, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(570900, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:97
void ad_hogre_walkB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB4, 3);
	// void() ad_hogre_walkB4 =[ $walkB4, ad_hogre_walkB5 ] {ad_ai_walk(4);};
	QCPP_STATE(23.0f, G->ad_hogre_walkB5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570904, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:98
void ad_hogre_walkB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB5, 3);
	// void() ad_hogre_walkB5 =[ $walkB5, ad_hogre_walkB6 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(0);};
	QCPP_STATE(24.0f, G->ad_hogre_walkB6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(570908, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(570910, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:99
void ad_hogre_walkB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB6, 3);
	// void() ad_hogre_walkB6 =[ $walkB6, ad_hogre_walkB7 ] {ad_ai_walk(0);};
	QCPP_STATE(25.0f, G->ad_hogre_walkB7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(570914, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:100
void ad_hogre_walkB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB7, 3);
	// void() ad_hogre_walkB7 =[ $walkB7, ad_hogre_walkB8 ] {ad_ai_walk(6);};
	QCPP_STATE(26.0f, G->ad_hogre_walkB8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(570918, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:101
void ad_hogre_walkB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB8, 3);
	// void() ad_hogre_walkB8 =[ $walkB8, ad_hogre_walkB9 ] {ad_ai_walk(7); ad_hogre_sound(1);};
	QCPP_STATE(27.0f, G->ad_hogre_walkB9);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(570922, 1, qct::ad_ai_walk);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(570924, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:102
void ad_hogre_walkB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB9, 3);
	// void() ad_hogre_walkB9 =[ $walkB9, ad_hogre_walkB10 ] {ad_ai_walk(6);};
	QCPP_STATE(28.0f, G->ad_hogre_walkB10);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(570928, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:103
void ad_hogre_walkB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB10, 3);
	// void() ad_hogre_walkB10=[ $walkB10, ad_hogre_walkB11 ] {ad_ai_walk(2);};
	QCPP_STATE(29.0f, G->ad_hogre_walkB11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(570932, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:104
void ad_hogre_walkB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB11, 3);
	// void() ad_hogre_walkB11=[ $walkB11, ad_hogre_walkB12 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(0);};
	QCPP_STATE(30.0f, G->ad_hogre_walkB12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(570936, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(570938, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:105
void ad_hogre_walkB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walkB12, 3);
	// void() ad_hogre_walkB12=[ $walkB12, ad_hogre_walk1 ] {ad_ai_walk(4);};
	QCPP_STATE(31.0f, G->ad_hogre_walk1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570942, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:108
void ad_hogre_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk1, 3);
	// void() ad_hogre_walk1 =[ $walk1,  ad_hogre_walk2 ] {ad_ai_walk(4);};
	QCPP_STATE(8.0f, G->ad_hogre_walk2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570946, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:109
void ad_hogre_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk2, 3);
	// void() ad_hogre_walk2 =[ $walk2,  ad_hogre_walk3 ] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_hogre_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570950, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:110
void ad_hogre_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk3, 2);
	// void() ad_hogre_walk3 =[ $walk3,  ad_hogre_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(4);};
	QCPP_STATE(10.0f, G->ad_hogre_walk4);
	QCPP_CALL(570953, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570955, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:111
void ad_hogre_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk4, 3);
	// void() ad_hogre_walk4 =[ $walk4,  ad_hogre_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(11.0f, G->ad_hogre_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570959, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:112
void ad_hogre_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk5, 3);
	// void() ad_hogre_walk5 =[ $walk5,  ad_hogre_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_hogre_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570963, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:113
void ad_hogre_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk6, 3);
	// void() ad_hogre_walk6 =[ $walk6,  ad_hogre_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(13.0f, G->ad_hogre_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(570967, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570969, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:114
void ad_hogre_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk7, 3);
	// void() ad_hogre_walk7 =[ $walk7,  ad_hogre_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(14.0f, G->ad_hogre_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570973, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:115
void ad_hogre_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk8, 3);
	// void() ad_hogre_walk8 =[ $walk8,  ad_hogre_walk9 ] {ad_ai_walk(4);};
	QCPP_STATE(15.0f, G->ad_hogre_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570977, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:116
void ad_hogre_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk9, 3);
	bool t0;
	// void() ad_hogre_walk9 =[ $walk9,  ad_hogre_walk10] {ad_ai_walk(4); if (random() < 0.1) ad_hogre_sound(1);};
	QCPP_STATE(16.0f, G->ad_hogre_walk10);
	qc::ad_ai_walk(4.0f);
	t0 = qbi::random() < 0.100000001f;
	if (t0)
	{
		qc::ad_hogre_sound(1.0f);
	}
}

// ad/ad_mon_hogre.qc:117
void ad_hogre_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk10, 3);
	// void() ad_hogre_walk10 =[ $walk10, ad_hogre_walk11] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_hogre_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(570990, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:118
void ad_hogre_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk11, 3);
	// void() ad_hogre_walk11 =[ $walk11, ad_hogre_walk12] {ad_ai_walk(3);};
	QCPP_STATE(18.0f, G->ad_hogre_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(570994, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogre.qc:119
void ad_hogre_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_walk12, 3);
	float t0;
	// void() ad_hogre_walk12 =[ $walk12, ad_hogre_walk1 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(19.0f, G->ad_hogre_walk1);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// if (random() < 0.05) self.think = ad_hogre_walkB1;   // Alternative walk
	t0 = qbi::random() < 0.0500000007f;
	if (QI(t0))
	{
		game::self ().set (&qfields::think, G->ad_hogre_walkB1);
	}
	// ad_ai_walk(4);};
	qc::ad_ai_walk(4.0f);
}

// ad/ad_mon_hogre.qc:124
void ad_hogre_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run1, 2);
	// void() ad_hogre_run1 =[ $run1,  ad_hogre_run2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	QCPP_STATE(32.0f, G->ad_hogre_run2);
	QCPP_CALL(571008, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(571010, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:125
void ad_hogre_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run2, 3);
	// void() ad_hogre_run2 =[ $run2,  ad_hogre_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(13);};
	QCPP_STATE(33.0f, G->ad_hogre_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571014, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(571016, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:126
void ad_hogre_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run3, 3);
	// void() ad_hogre_run3 =[ $run3,  ad_hogre_run4 ] {ad_ai_run(13);};
	QCPP_STATE(34.0f, G->ad_hogre_run4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(571020, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:127
void ad_hogre_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run4, 3);
	// void() ad_hogre_run4 =[ $run4,  ad_hogre_run5 ] {ad_ai_run(13);};
	QCPP_STATE(35.0f, G->ad_hogre_run5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(571024, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:128
void ad_hogre_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run5, 3);
	// void() ad_hogre_run5 =[ $run5,  ad_hogre_run6 ] {ad_ai_run(8);};
	QCPP_STATE(36.0f, G->ad_hogre_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(571028, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:129
void ad_hogre_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run6, 3);
	// void() ad_hogre_run6 =[ $run6,  ad_hogre_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	QCPP_STATE(37.0f, G->ad_hogre_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571032, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(571034, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:130
void ad_hogre_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run7, 3);
	// void() ad_hogre_run7 =[ $run7,  ad_hogre_run8 ] {ad_ai_run(18);};
	QCPP_STATE(38.0f, G->ad_hogre_run8);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(571038, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:131
void ad_hogre_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_run8, 3);
	// void() ad_hogre_run8 =[ $run8,  ad_hogre_run1 ] {ad_ai_run(13);};
	QCPP_STATE(39.0f, G->ad_hogre_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(571042, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogre.qc:136
void ad_hogre_swing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing1, 3);
	// void() ad_hogre_swing1 =[ $swing1, ad_hogre_swing2 ] {ad_ai_charge(10);ad_hogre_sound(2);};
	QCPP_STATE(40.0f, G->ad_hogre_swing2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(571046, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571048, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:137
void ad_hogre_swing2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing2, 3);
	// void() ad_hogre_swing2 =[ $swing2, ad_hogre_swing3 ] {ad_ai_charge(10);};
	QCPP_STATE(41.0f, G->ad_hogre_swing3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(571052, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:138
void ad_hogre_swing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing3, 3);
	// void() ad_hogre_swing3 =[ $swing3, ad_hogre_swing4 ] {ad_ai_charge(6);};
	QCPP_STATE(42.0f, G->ad_hogre_swing4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(571056, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:139
void ad_hogre_swing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing4, 3);
	// void() ad_hogre_swing4 =[ $swing4, ad_hogre_swing5 ] {ad_ai_charge(6);};
	QCPP_STATE(43.0f, G->ad_hogre_swing5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(571060, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:140
void ad_hogre_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing5, 3);
	float t0, t1;
	// void() ad_hogre_swing5 =[ $swing5, ad_hogre_swing6 ] {ad_ai_charge(7); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()*25;};
	QCPP_STATE(44.0f, G->ad_hogre_swing6);
	qc::ad_ai_charge(7.0f);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 571072, t0);
}

// ad/ad_mon_hogre.qc:141
void ad_hogre_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing6, 3);
	float t0, t1;
	// void() ad_hogre_swing6 =[ $swing6, ad_hogre_swing7 ] {ad_ai_forward(7); ad_chainsaw(200,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(45.0f, G->ad_hogre_swing7);
	qc::ad_ai_forward(7.0f);
	qc::ad_chainsaw(200.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 571085, t0);
}

// ad/ad_mon_hogre.qc:142
void ad_hogre_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing7, 3);
	float t0, t1;
	// void() ad_hogre_swing7 =[ $swing7, ad_hogre_swing8 ] {ad_ai_forward(4); ad_chainsaw(0,1);ad_monster_footstep(ad_FALSE); self.angles_y = self.angles_y + random()
	QCPP_STATE(46.0f, G->ad_hogre_swing8);
	qc::ad_ai_forward(4.0f);
	qc::ad_chainsaw(0.0f, 1.0f);
	qc::ad_monster_footstep(G->cVR_OffHand);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 571100, t0);
}

// ad/ad_mon_hogre.qc:143
void ad_hogre_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing8, 3);
	float t0, t1;
	// void() ad_hogre_swing8 =[ $swing8, ad_hogre_swing9 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(47.0f, G->ad_hogre_swing9);
	qc::ad_ai_forward(4.0f);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 571113, t0);
}

// ad/ad_mon_hogre.qc:144
void ad_hogre_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing9, 3);
	float t0, t1;
	// void() ad_hogre_swing9 =[ $swing9, ad_hogre_swing10 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(48.0f, G->ad_hogre_swing10);
	qc::ad_ai_forward(4.0f);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 571126, t0);
}

// ad/ad_mon_hogre.qc:145
void ad_hogre_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing10, 3);
	float t0, t1;
	// void() ad_hogre_swing10=[ $swing10, ad_hogre_swing11 ] {ad_ai_forward(4); ad_chainsaw(-200,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(49.0f, G->ad_hogre_swing11);
	qc::ad_ai_forward(4.0f);
	qc::ad_chainsaw(-200.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 571139, t0);
}

// ad/ad_mon_hogre.qc:146
void ad_hogre_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing11, 3);
	float t0, t1;
	// void() ad_hogre_swing11=[ $swing11, ad_hogre_swing12 ] {ad_ai_forward(4); ad_chainsaw(0,1);self.angles_y = self.angles_y + random()* 25;};
	QCPP_STATE(50.0f, G->ad_hogre_swing12);
	qc::ad_ai_forward(4.0f);
	qc::ad_chainsaw(0.0f, 1.0f);
	t0 = E(G->self)->angles.y;
	t1 = qbi::random() * 25.0f;
	t0 = t0 + t1;
	QSETF(G->self, fld::angles_y, 571152, t0);
}

// ad/ad_mon_hogre.qc:147
void ad_hogre_swing12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing12, 2);
	// void() ad_hogre_swing12=[ $swing12, ad_hogre_swing13 ] {ad_ai_face();};
	QCPP_STATE(51.0f, G->ad_hogre_swing13);
	QCPP_CALL(571156, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:148
void ad_hogre_swing13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing13, 2);
	// void() ad_hogre_swing13=[ $swing13, ad_hogre_swing14 ] {ad_ai_face();};
	QCPP_STATE(52.0f, G->ad_hogre_swing14);
	QCPP_CALL(571159, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:149
void ad_hogre_swing14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_swing14, 2);
	// void() ad_hogre_swing14=[ $swing14, ad_hogre_run1 ] {ad_ai_face();};
	QCPP_STATE(53.0f, G->ad_hogre_run1);
	QCPP_CALL(571162, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:152
void ad_hogre_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash1, 3);
	// void() ad_hogre_smash1 =[ $smash1, ad_hogre_smash2 ] {ad_ai_charge(9);ad_hogre_sound(2);};
	QCPP_STATE(54.0f, G->ad_hogre_smash2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(571166, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571168, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:153
void ad_hogre_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash2, 3);
	// void() ad_hogre_smash2 =[ $smash2, ad_hogre_smash3 ] {ad_ai_charge(9);};
	QCPP_STATE(55.0f, G->ad_hogre_smash3);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(571172, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:154
void ad_hogre_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash3, 3);
	// void() ad_hogre_smash3 =[ $smash3, ad_hogre_smash4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(9);};
	QCPP_STATE(56.0f, G->ad_hogre_smash4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571176, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(571178, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:155
void ad_hogre_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash4, 3);
	// void() ad_hogre_smash4 =[ $smash4, ad_hogre_smash5 ] {ad_ai_charge(12);};
	QCPP_STATE(57.0f, G->ad_hogre_smash5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(571182, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:156
void ad_hogre_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash5, 3);
	// void() ad_hogre_smash5 =[ $smash5, ad_hogre_smash6 ] {ad_ai_charge(12);};
	QCPP_STATE(58.0f, G->ad_hogre_smash6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(571186, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:157
void ad_hogre_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash6, 2);
	bool t0;
	// void() ad_hogre_smash6 =[ $smash6, ad_hogre_smash7 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(5); else ad_ai_charge(5); vr_melee_ahead = ad_TRUE; ad_chain
	QCPP_STATE(59.0f, G->ad_hogre_smash7);
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead(5.0f);
	}
	else
	{
		qc::ad_ai_charge(5.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	qc::ad_monster_footstep(G->cVR_OffHand);
}

// ad/ad_mon_hogre.qc:158
void ad_hogre_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash7, 2);
	bool t0;
	// void() ad_hogre_smash7 =[ $smash7, ad_hogre_smash8 ] {if (VR_MeleeArc_On()) VR_MeleeArc_ChargeAhead(5); else ad_ai_charge(5); vr_melee_ahead = ad_TRUE; ad_chain
	QCPP_STATE(60.0f, G->ad_hogre_smash8);
	t0 = qc::VR_MeleeArc_On() != 0.0f;
	if (t0)
	{
		qc::VR_MeleeArc_ChargeAhead(5.0f);
	}
	else
	{
		qc::ad_ai_charge(5.0f);
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:159
void ad_hogre_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash8, 2);
	float t0;
	// void() ad_hogre_smash8 =[ $smash8, ad_hogre_smash9 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FALSE
	QCPP_STATE(61.0f, G->ad_hogre_smash9);
	t0 = qc::VR_MeleeArc_On();
	if (!QI(t0))
	{
		qc::ad_ai_face();
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:160
void ad_hogre_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash9, 2);
	float t0;
	// void() ad_hogre_smash9 =[ $smash9, ad_hogre_smash10 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FALS
	QCPP_STATE(62.0f, G->ad_hogre_smash10);
	t0 = qc::VR_MeleeArc_On();
	if (!QI(t0))
	{
		qc::ad_ai_face();
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:161
void ad_hogre_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash10, 2);
	float t0;
	// void() ad_hogre_smash10=[ $smash10, ad_hogre_smash11 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FAL
	QCPP_STATE(63.0f, G->ad_hogre_smash11);
	t0 = qc::VR_MeleeArc_On();
	if (!QI(t0))
	{
		qc::ad_ai_face();
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
}

// ad/ad_mon_hogre.qc:162
void ad_hogre_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash11, 2);
	float t0, t1;
	// void() ad_hogre_smash11=[ $smash11, ad_hogre_smash12 ] {if (!VR_MeleeArc_On()) ad_ai_face(); vr_melee_ahead = ad_TRUE; ad_chainsaw(0,1); vr_melee_ahead = ad_FAL
	QCPP_STATE(64.0f, G->ad_hogre_smash12);
	t0 = qc::VR_MeleeArc_On();
	if (!QI(t0))
	{
		qc::ad_ai_face();
	}
	G->vr_melee_ahead = G->TRUE_;
	qc::ad_chainsaw(0.0f, 1.0f);
	G->vr_melee_ahead = G->cVR_OffHand;
	// self.nextthink = self.nextthink + random()*0.2;}; // slight variation
	t0 = E(G->self)->nextthink;
	t1 = qbi::random() * 0.200000003f;
	t0 = t0 + t1;
	game::self ().set (&qfields::nextthink, t0);
}

// ad/ad_mon_hogre.qc:164
void ad_hogre_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash12, 2);
	// void() ad_hogre_smash12=[ $smash12, ad_hogre_smash13 ] {ad_ai_face();};
	QCPP_STATE(65.0f, G->ad_hogre_smash13);
	QCPP_CALL(571271, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:165
void ad_hogre_smash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash13, 2);
	// void() ad_hogre_smash13=[ $smash13, ad_hogre_smash14 ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_hogre_smash14);
	QCPP_CALL(571274, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:166
void ad_hogre_smash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_smash14, 2);
	// void() ad_hogre_smash14=[ $smash14, ad_hogre_run1 ] {ad_ai_face();};
	QCPP_STATE(67.0f, G->ad_hogre_run1);
	QCPP_CALL(571277, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:169
void ad_hogre_thrust1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust1, 3);
	// void() ad_hogre_thrust1 =[ $thrust1, ad_hogre_thrust2 ] {ad_ai_charge(12);ad_hogre_sound(2);};
	QCPP_STATE(68.0f, G->ad_hogre_thrust2);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(571281, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571283, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:170
void ad_hogre_thrust2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust2, 3);
	// void() ad_hogre_thrust2 =[ $thrust2, ad_hogre_thrust3 ] {ad_ai_charge(12);};
	QCPP_STATE(69.0f, G->ad_hogre_thrust3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(571287, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:171
void ad_hogre_thrust3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust3, 3);
	// void() ad_hogre_thrust3 =[ $thrust3, ad_hogre_thrust4 ] {ad_ai_charge(15);};
	QCPP_STATE(70.0f, G->ad_hogre_thrust4);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(571291, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:172
void ad_hogre_thrust4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust4, 3);
	// void() ad_hogre_thrust4 =[ $thrust4, ad_hogre_thrust5 ] {ad_ai_charge(7);};
	QCPP_STATE(71.0f, G->ad_hogre_thrust5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(571295, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogre.qc:173
void ad_hogre_thrust5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust5, 3);
	// void() ad_hogre_thrust5 =[ $thrust5, ad_hogre_thrust6 ] {ad_ai_charge(14);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(72.0f, G->ad_hogre_thrust6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(571299, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571301, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogre.qc:174
void ad_hogre_thrust6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust6, 3);
	// void() ad_hogre_thrust6 =[ $thrust6, ad_hogre_thrust7 ] {ad_ai_charge(13);ad_chainsaw(0,2);};
	QCPP_STATE(73.0f, G->ad_hogre_thrust7);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(571305, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(571308, 2, qct::ad_chainsaw);
}

// ad/ad_mon_hogre.qc:175
void ad_hogre_thrust7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust7, 3);
	// void() ad_hogre_thrust7 =[ $thrust7, ad_hogre_thrust8 ] {ad_ai_charge(15);ad_chainsaw(0,1.75);};
	QCPP_STATE(74.0f, G->ad_hogre_thrust8);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(571312, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 1.75f;
	QCPP_CALL(571315, 2, qct::ad_chainsaw);
}

// ad/ad_mon_hogre.qc:176
void ad_hogre_thrust8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust8, 3);
	// void() ad_hogre_thrust8 =[ $thrust8, ad_hogre_thrust9 ] {ad_ai_charge(11);ad_chainsaw(0,1.5);};
	QCPP_STATE(75.0f, G->ad_hogre_thrust9);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(571319, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 1.5f;
	QCPP_CALL(571322, 2, qct::ad_chainsaw);
}

// ad/ad_mon_hogre.qc:177
void ad_hogre_thrust9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust9, 3);
	// void() ad_hogre_thrust9 =[ $thrust9, ad_hogre_thrust10 ] {ad_ai_charge(11);ad_chainsaw(0,1.25);};
	QCPP_STATE(76.0f, G->ad_hogre_thrust10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(571326, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 1.25f;
	QCPP_CALL(571329, 2, qct::ad_chainsaw);
}

// ad/ad_mon_hogre.qc:178
void ad_hogre_thrust10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust10, 2);
	// void() ad_hogre_thrust10 =[ $thrust10, ad_hogre_thrust11 ] {ad_ai_face();ad_chainsaw(0,1);};
	QCPP_STATE(77.0f, G->ad_hogre_thrust11);
	QCPP_CALL(571332, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(571335, 2, qct::ad_chainsaw);
}

// ad/ad_mon_hogre.qc:179
void ad_hogre_thrust11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust11, 2);
	// void() ad_hogre_thrust11 =[ $thrust11, ad_hogre_thrust12 ] {ad_ai_face();ad_chainsaw(0,1);};
	QCPP_STATE(78.0f, G->ad_hogre_thrust12);
	QCPP_CALL(571338, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 1.0f;
	QCPP_CALL(571341, 2, qct::ad_chainsaw);
}

// ad/ad_mon_hogre.qc:180
void ad_hogre_thrust12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust12, 2);
	// void() ad_hogre_thrust12 =[ $thrust12, ad_hogre_thrust13 ] {ad_ai_face();};
	QCPP_STATE(79.0f, G->ad_hogre_thrust13);
	QCPP_CALL(571344, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:181
void ad_hogre_thrust13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust13, 2);
	// void() ad_hogre_thrust13 =[ $thrust13, ad_hogre_thrust14 ] {ad_ai_face();};
	QCPP_STATE(80.0f, G->ad_hogre_thrust14);
	QCPP_CALL(571347, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:182
void ad_hogre_thrust14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_thrust14, 2);
	// void() ad_hogre_thrust14 =[ $thrust14, ad_hogre_run1 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_hogre_run1);
	QCPP_CALL(571350, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:186
void ad_hogre_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_melee, 1);
	const Ent self = game::self ();
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.2 && ad_skill > ad_SKILL_NORMAL) ad_hogre_thrust1();
	if ((self->lip < 0.200000003f) && (G->ad_skill > G->TRUE_))
	{
		qc::ad_hogre_thrust1();
		// };
		return;
	}
	// else if (self.lip < 0.4) ad_hogre_smash1();
	if (self->lip < 0.400000006f)
	{
		qc::ad_hogre_smash1();
		// };
		return;
	}
	// else ad_hogre_swing1();
	qc::ad_hogre_swing1();
	// };
}

// ad/ad_mon_hogre.qc:196
void ad_hogre_shoot1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot1, 2);
	const Ent self = game::self ();
	// void() ad_hogre_shoot1 =[ $shootB1,  ad_hogre_shoot2 ] {ad_ai_face();
	QCPP_STATE(103.0f, G->ad_hogre_shoot2);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	self.set (&qfields::ad_attack_speed, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_hogre.qc:199
void ad_hogre_shoot2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot2, 2);
	const Ent self = game::self ();
	// void() ad_hogre_shoot2 =[ $shootB2,  ad_hogre_shoot3 ] {ad_ai_face();
	QCPP_STATE(104.0f, G->ad_hogre_shoot3);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_hogre.qc:201
void ad_hogre_shoot3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot3, 2);
	const Ent self = game::self ();
	// void() ad_hogre_shoot3 =[ $shootB3,  ad_hogre_shoot4 ] {ad_ai_face();
	QCPP_STATE(105.0f, G->ad_hogre_shoot4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_hogre.qc:203
void ad_hogre_shoot4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot4, 2);
	const Ent self = game::self ();
	// void() ad_hogre_shoot4 =[ $shootB4,  ad_hogre_shoot5 ] {ad_ai_face();
	QCPP_STATE(106.0f, G->ad_hogre_shoot5);
	qc::ad_ai_face();
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);};
	qc::ad_MonsterFireGrenade(self->origin, E(self->enemy)->origin);
}

// ad/ad_mon_hogre.qc:205
void ad_hogre_shoot5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot5, 2);
	// void() ad_hogre_shoot5 =[ $shootB5,  ad_hogre_shoot6 ] {ad_ai_face();};
	QCPP_STATE(107.0f, G->ad_hogre_shoot6);
	QCPP_CALL(571414, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:206
void ad_hogre_shoot6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot6, 2);
	// void() ad_hogre_shoot6 =[ $shootB6,  ad_hogre_shoot7 ] {ad_ai_face();};
	QCPP_STATE(108.0f, G->ad_hogre_shoot7);
	QCPP_CALL(571417, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:207
void ad_hogre_shoot7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_shoot7, 2);
	// void() ad_hogre_shoot7 =[ $shootB7,  ad_hogre_run1 ] {ad_ai_face();};
	QCPP_STATE(109.0f, G->ad_hogre_run1);
	QCPP_CALL(571420, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogre.qc:212
void ad_hogre_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA1, 2);
	// void() ad_hogre_painA1 =[ $painA1, ad_hogre_painA2 ] {};
	QCPP_STATE(111.0f, G->ad_hogre_painA2);
}

// ad/ad_mon_hogre.qc:213
void ad_hogre_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA2, 2);
	// void() ad_hogre_painA2 =[ $painA2, ad_hogre_painA3 ] {};
	QCPP_STATE(112.0f, G->ad_hogre_painA3);
}

// ad/ad_mon_hogre.qc:214
void ad_hogre_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA3, 2);
	// void() ad_hogre_painA3 =[ $painA3, ad_hogre_painA4 ] {};
	QCPP_STATE(113.0f, G->ad_hogre_painA4);
}

// ad/ad_mon_hogre.qc:215
void ad_hogre_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA4, 2);
	// void() ad_hogre_painA4 =[ $painA4, ad_hogre_painA5 ] {};
	QCPP_STATE(114.0f, G->ad_hogre_painA5);
}

// ad/ad_mon_hogre.qc:216
void ad_hogre_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painA5, 2);
	// void() ad_hogre_painA5 =[ $painA5, ad_hogre_run1  ] {};
	QCPP_STATE(115.0f, G->ad_hogre_run1);
}

// ad/ad_mon_hogre.qc:221
void ad_hogre_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB1, 3);
	// void() ad_hogre_painB1 =[ $painB1, ad_hogre_painB2 ] {ad_ai_pain(7);};
	QCPP_STATE(116.0f, G->ad_hogre_painB2);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(571434, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogre.qc:222
void ad_hogre_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB2, 3);
	// void() ad_hogre_painB2 =[ $painB2, ad_hogre_painB3 ] {ad_ai_pain(5);};
	QCPP_STATE(117.0f, G->ad_hogre_painB3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(571438, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogre.qc:223
void ad_hogre_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB3, 2);
	// void() ad_hogre_painB3 =[ $painB3, ad_hogre_painB4 ] {};
	QCPP_STATE(118.0f, G->ad_hogre_painB4);
}

// ad/ad_mon_hogre.qc:224
void ad_hogre_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB4, 3);
	// void() ad_hogre_painB4 =[ $painB4, ad_hogre_painB5 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(119.0f, G->ad_hogre_painB5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571444, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogre.qc:225
void ad_hogre_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB5, 2);
	// void() ad_hogre_painB5 =[ $painB5, ad_hogre_painB6 ] {};
	QCPP_STATE(120.0f, G->ad_hogre_painB6);
}

// ad/ad_mon_hogre.qc:226
void ad_hogre_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB6, 3);
	// void() ad_hogre_painB6 =[ $painB6, ad_hogre_painB7 ] {ad_ai_forward(2);};
	QCPP_STATE(121.0f, G->ad_hogre_painB7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571450, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:227
void ad_hogre_painB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB7, 3);
	// void() ad_hogre_painB7 =[ $painB7, ad_hogre_painB8 ] {ad_ai_forward(2);};
	QCPP_STATE(122.0f, G->ad_hogre_painB8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571454, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:228
void ad_hogre_painB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB8, 3);
	// void() ad_hogre_painB8 =[ $painB8, ad_hogre_painB9 ] {ad_ai_forward(2);};
	QCPP_STATE(123.0f, G->ad_hogre_painB9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571458, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:229
void ad_hogre_painB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB9, 3);
	// void() ad_hogre_painB9 =[ $painB9, ad_hogre_painB10 ] {ad_ai_forward(2);};
	QCPP_STATE(124.0f, G->ad_hogre_painB10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571462, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:230
void ad_hogre_painB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB10, 3);
	// void() ad_hogre_painB10 =[ $painB10, ad_hogre_painB11 ] {ad_ai_forward(2);};
	QCPP_STATE(125.0f, G->ad_hogre_painB11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571466, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:231
void ad_hogre_painB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB11, 3);
	// void() ad_hogre_painB11 =[ $painB11, ad_hogre_painB12 ] {ad_ai_forward(2);};
	QCPP_STATE(126.0f, G->ad_hogre_painB12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571470, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:232
void ad_hogre_painB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB12, 3);
	// void() ad_hogre_painB12 =[ $painB12, ad_hogre_painB13 ] {ad_ai_forward(2);};
	QCPP_STATE(127.0f, G->ad_hogre_painB13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571474, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:233
void ad_hogre_painB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painB13, 3);
	// void() ad_hogre_painB13 =[ $painB13, ad_hogre_run1    ] {ad_monster_footstep(ad_FALSE); ad_ai_forward(2);};
	QCPP_STATE(128.0f, G->ad_hogre_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571478, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571480, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:238
void ad_hogre_painC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC1, 3);
	// void() ad_hogre_painC1 =[ $painC1, ad_hogre_painC2 ] {ad_ai_pain(5);};
	QCPP_STATE(129.0f, G->ad_hogre_painC2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(571484, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogre.qc:239
void ad_hogre_painC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC2, 3);
	// void() ad_hogre_painC2 =[ $painC2, ad_hogre_painC3 ] {ad_ai_pain(2);};
	QCPP_STATE(130.0f, G->ad_hogre_painC3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(571488, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogre.qc:240
void ad_hogre_painC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC3, 2);
	// void() ad_hogre_painC3 =[ $painC3, ad_hogre_painC4 ] {};
	QCPP_STATE(131.0f, G->ad_hogre_painC4);
}

// ad/ad_mon_hogre.qc:241
void ad_hogre_painC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC4, 2);
	// void() ad_hogre_painC4 =[ $painC4, ad_hogre_painC5 ] {};
	QCPP_STATE(132.0f, G->ad_hogre_painC5);
}

// ad/ad_mon_hogre.qc:242
void ad_hogre_painC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC5, 3);
	// void() ad_hogre_painC5 =[ $painC5, ad_hogre_painC6 ] {ad_hogre_sound(3);}; // Ogre hits floor
	QCPP_STATE(133.0f, G->ad_hogre_painC6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(571496, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:243
void ad_hogre_painC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC6, 2);
	// void() ad_hogre_painC6 =[ $painC6, ad_hogre_painC7 ] {};
	QCPP_STATE(134.0f, G->ad_hogre_painC7);
}

// ad/ad_mon_hogre.qc:244
void ad_hogre_painC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC7, 2);
	// void() ad_hogre_painC7 =[ $painC7, ad_hogre_painC8 ] {};
	QCPP_STATE(135.0f, G->ad_hogre_painC8);
}

// ad/ad_mon_hogre.qc:245
void ad_hogre_painC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC8, 2);
	// void() ad_hogre_painC8 =[ $painC8, ad_hogre_painC9 ] {};
	QCPP_STATE(136.0f, G->ad_hogre_painC9);
}

// ad/ad_mon_hogre.qc:246
void ad_hogre_painC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC9, 2);
	// void() ad_hogre_painC9 =[ $painC9, ad_hogre_painC10 ] {};
	QCPP_STATE(137.0f, G->ad_hogre_painC10);
}

// ad/ad_mon_hogre.qc:247
void ad_hogre_painC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC10, 3);
	// void() ad_hogre_painC10=[ $painC10, ad_hogre_painC11 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(138.0f, G->ad_hogre_painC11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571508, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogre.qc:248
void ad_hogre_painC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC11, 2);
	// void() ad_hogre_painC11=[ $painC11, ad_hogre_painC12 ] {};
	QCPP_STATE(139.0f, G->ad_hogre_painC12);
}

// ad/ad_mon_hogre.qc:249
void ad_hogre_painC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC12, 2);
	// void() ad_hogre_painC12=[ $painC12, ad_hogre_painC13 ] {};
	QCPP_STATE(140.0f, G->ad_hogre_painC13);
}

// ad/ad_mon_hogre.qc:250
void ad_hogre_painC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC13, 3);
	// void() ad_hogre_painC13=[ $painC13, ad_hogre_painC14 ] {ad_monster_footstep(ad_FALSE);ad_ai_forward(3);};
	QCPP_STATE(141.0f, G->ad_hogre_painC14);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(571516, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(571518, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:251
void ad_hogre_painC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC14, 3);
	// void() ad_hogre_painC14=[ $painC14, ad_hogre_painC15 ] {ad_ai_forward(4);};
	QCPP_STATE(142.0f, G->ad_hogre_painC15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(571522, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:252
void ad_hogre_painC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC15, 3);
	// void() ad_hogre_painC15=[ $painC15, ad_hogre_painC16 ] {ad_ai_forward(4);};
	QCPP_STATE(143.0f, G->ad_hogre_painC16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(571526, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:253
void ad_hogre_painC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC16, 3);
	// void() ad_hogre_painC16=[ $painC16, ad_hogre_painC17 ] {ad_ai_forward(5);};
	QCPP_STATE(144.0f, G->ad_hogre_painC17);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(571530, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:254
void ad_hogre_painC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_painC17, 3);
	// void() ad_hogre_painC17=[ $painC17, ad_hogre_run1 ] {ad_ai_forward(4);};
	QCPP_STATE(145.0f, G->ad_hogre_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(571534, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:258
void ad_hogre_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_pain, 3);
	const Ent self = game::self ();
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			F(OFS_RETURN) = qbi::random();
			self.set (&qfields::lip, F(OFS_RETURN));
			// if (self.lip < 0.65) ad_hogre_painA1 ();
			if (self->lip < 0.649999976f)
			{
				qc::ad_hogre_painA1();
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogre_painB1 ();
				qc::ad_hogre_painB1();
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogre_painC1 ();
				qc::ad_hogre_painC1();
				// if (self.ad_pain_check == 2) {
			}
		}
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// self.ad_pain_finished = time + 1.3;
				self.set (&qfields::ad_pain_finished, G->time + 1.29999995f);
				// ad_hogre_painC1 (); // Fall to ground
				qc::ad_hogre_painC1();
				// };
				return;
			}
			// self.ad_pain_finished = time + 1.7;
			self.set (&qfields::ad_pain_finished, G->time + 1.70000005f);
			// ad_hogre_painB1 (); // Stagger backwards
			qc::ad_hogre_painB1();
		}
		// };
	}
}

// ad/ad_mon_hogre.qc:299
void ad_hogre_dieS1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS1, 3);
	// void() ad_hogre_dieS1 =[ $deathS1, ad_hogre_dieS2 ] {ad_ai_forward(14);};
	QCPP_STATE(154.0f, G->ad_hogre_dieS2);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(571591, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:300
void ad_hogre_dieS2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS2, 2);
	// void() ad_hogre_dieS2 =[ $deathS2, ad_hogre_dieS3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	QCPP_STATE(155.0f, G->ad_hogre_dieS3);
	QCPP_CALL(571594, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(571596, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:301
void ad_hogre_dieS3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS3, 2);
	// void() ad_hogre_dieS3 =[ $deathS3, ad_hogre_dieS4 ] {ad_monster_check_gib();ad_ai_forward(3);
	QCPP_STATE(156.0f, G->ad_hogre_dieS4);
	qc::ad_monster_check_gib();
	qc::ad_ai_forward(3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_hogre.qc:303
void ad_hogre_dieS4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS4, 3);
	// void() ad_hogre_dieS4 =[ $deathS4, ad_hogre_dieS5 ] {ad_ai_forward(1);};
	QCPP_STATE(157.0f, G->ad_hogre_dieS5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571610, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:304
void ad_hogre_dieS5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS5, 3);
	// void() ad_hogre_dieS5 =[ $deathS5, ad_hogre_dieS6 ] {ad_ai_forward(1);};
	QCPP_STATE(158.0f, G->ad_hogre_dieS6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571614, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:305
void ad_hogre_dieS6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS6, 3);
	// void() ad_hogre_dieS6 =[ $deathS6, ad_hogre_dieS7 ] {ad_ai_forward(1);};
	QCPP_STATE(159.0f, G->ad_hogre_dieS7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571618, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:306
void ad_hogre_dieS7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS7, 2);
	// void() ad_hogre_dieS7 =[ $deathS7, ad_hogre_dieS8 ] {};
	QCPP_STATE(160.0f, G->ad_hogre_dieS8);
}

// ad/ad_mon_hogre.qc:307
void ad_hogre_dieS8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS8, 3);
	// void() ad_hogre_dieS8 =[ $deathS8, ad_hogre_dieS9 ] {ad_hogre_sound(3);}; // Chainsaw hits floor
	QCPP_STATE(161.0f, G->ad_hogre_dieS9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(571624, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:308
void ad_hogre_dieS9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS9, 2);
	// void() ad_hogre_dieS9 =[ $deathS9, ad_hogre_dieS10] {ad_monster_death_postcheck();};
	QCPP_STATE(162.0f, G->ad_hogre_dieS10);
	QCPP_CALL(571627, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_hogre.qc:309
void ad_hogre_dieS10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieS10, 2);
	// void() ad_hogre_dieS10=[ $deathS10, ad_hogre_dieS10] {ad_monster_deadbody_check();};
	QCPP_STATE(163.0f, G->ad_hogre_dieS10);
	QCPP_CALL(571630, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_hogre.qc:314
void ad_hogre_dieA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA1, 3);
	// void() ad_hogre_dieA1 =[ $deathA1, ad_hogre_dieA2 ] {ad_ai_forward(14);};
	QCPP_STATE(164.0f, G->ad_hogre_dieA2);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(571634, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:315
void ad_hogre_dieA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA2, 2);
	// void() ad_hogre_dieA2 =[ $deathA2, ad_hogre_dieA3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	QCPP_STATE(165.0f, G->ad_hogre_dieA3);
	QCPP_CALL(571637, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(571639, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:316
void ad_hogre_dieA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA3, 2);
	// void() ad_hogre_dieA3 =[ $deathA3, ad_hogre_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	QCPP_STATE(166.0f, G->ad_hogre_dieA4);
	qc::ad_monster_check_gib();
	qc::ad_ai_forward(3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_hogre.qc:318
void ad_hogre_dieA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA4, 3);
	// void() ad_hogre_dieA4 =[ $deathA4, ad_hogre_dieA5 ] {ad_ai_forward(1);};
	QCPP_STATE(167.0f, G->ad_hogre_dieA5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571653, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:319
void ad_hogre_dieA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA5, 3);
	// void() ad_hogre_dieA5 =[ $deathA5, ad_hogre_dieA6 ] {ad_ai_forward(1);};
	QCPP_STATE(168.0f, G->ad_hogre_dieA6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571657, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:320
void ad_hogre_dieA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA6, 3);
	// void() ad_hogre_dieA6 =[ $deathA6, ad_hogre_dieA7 ] {ad_ai_forward(1);};
	QCPP_STATE(169.0f, G->ad_hogre_dieA7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571661, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogre.qc:321
void ad_hogre_dieA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA7, 2);
	// void() ad_hogre_dieA7 =[ $deathA7, ad_hogre_dieA8 ] {};
	QCPP_STATE(170.0f, G->ad_hogre_dieA8);
}

// ad/ad_mon_hogre.qc:322
void ad_hogre_dieA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA8, 3);
	// void() ad_hogre_dieA8 =[ $deathA8, ad_hogre_dieA9 ] {ad_hogre_sound(3);}; // Chainsaw hits floor
	QCPP_STATE(171.0f, G->ad_hogre_dieA9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(571667, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:323
void ad_hogre_dieA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA9, 2);
	// void() ad_hogre_dieA9 =[ $deathA9, ad_hogre_dieA10] {ad_monster_death_postcheck();};
	QCPP_STATE(172.0f, G->ad_hogre_dieA10);
	QCPP_CALL(571670, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_hogre.qc:324
void ad_hogre_dieA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieA10, 2);
	// void() ad_hogre_dieA10=[ $deathA10, ad_hogre_dieA10] {ad_monster_deadbody_check();};
	QCPP_STATE(173.0f, G->ad_hogre_dieA10);
	QCPP_CALL(571673, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_hogre.qc:329
void ad_hogre_dieB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB1, 3);
	// void() ad_hogre_dieB1 =[ $deathB1, ad_hogre_dieB2 ] {ad_ai_back(4);};
	QCPP_STATE(174.0f, G->ad_hogre_dieB2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(571677, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogre.qc:330
void ad_hogre_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB2, 2);
	// void() ad_hogre_dieB2 =[ $deathB2, ad_hogre_dieB3 ] {ad_monster_check_gib();ad_ai_back(10);};
	QCPP_STATE(175.0f, G->ad_hogre_dieB3);
	QCPP_CALL(571680, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(571682, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogre.qc:331
void ad_hogre_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB3, 2);
	// void() ad_hogre_dieB3 =[ $deathB3, ad_hogre_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);
	QCPP_STATE(176.0f, G->ad_hogre_dieB4);
	qc::ad_monster_check_gib();
	qc::ad_ai_back(3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_hogre.qc:333
void ad_hogre_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB4, 3);
	// void() ad_hogre_dieB4 =[ $deathB4, ad_hogre_dieB5 ] {ad_ai_back(1);};
	QCPP_STATE(177.0f, G->ad_hogre_dieB5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571696, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogre.qc:334
void ad_hogre_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB5, 2);
	// void() ad_hogre_dieB5 =[ $deathB5, ad_hogre_dieB6 ] {};
	QCPP_STATE(178.0f, G->ad_hogre_dieB6);
}

// ad/ad_mon_hogre.qc:335
void ad_hogre_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB6, 2);
	// void() ad_hogre_dieB6 =[ $deathB6, ad_hogre_dieB7 ] {};
	QCPP_STATE(179.0f, G->ad_hogre_dieB7);
}

// ad/ad_mon_hogre.qc:336
void ad_hogre_dieB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB7, 3);
	// void() ad_hogre_dieB7 =[ $deathB7, ad_hogre_dieB8 ] {ad_ai_back(1);};
	QCPP_STATE(180.0f, G->ad_hogre_dieB8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571704, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogre.qc:337
void ad_hogre_dieB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB8, 3);
	// void() ad_hogre_dieB8 =[ $deathB8, ad_hogre_dieB9 ] {ad_ai_back(1);};
	QCPP_STATE(181.0f, G->ad_hogre_dieB9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(571708, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogre.qc:338
void ad_hogre_dieB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB9, 3);
	// void() ad_hogre_dieB9 =[ $deathB9, ad_hogre_dieB10] {ad_hogre_sound(3);}; // Chainsaw
	QCPP_STATE(182.0f, G->ad_hogre_dieB10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(571712, 1, qct::ad_hogre_sound);
}

// ad/ad_mon_hogre.qc:339
void ad_hogre_dieB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB10, 2);
	// void() ad_hogre_dieB10=[ $deathB10, ad_hogre_dieB11] {};
	QCPP_STATE(183.0f, G->ad_hogre_dieB11);
}

// ad/ad_mon_hogre.qc:340
void ad_hogre_dieB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB11, 2);
	// void() ad_hogre_dieB11=[ $deathB11, ad_hogre_dieB12] {};
	QCPP_STATE(184.0f, G->ad_hogre_dieB12);
}

// ad/ad_mon_hogre.qc:341
void ad_hogre_dieB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB12, 2);
	// void() ad_hogre_dieB12=[ $deathB12, ad_hogre_dieB13] {};
	QCPP_STATE(185.0f, G->ad_hogre_dieB13);
}

// ad/ad_mon_hogre.qc:342
void ad_hogre_dieB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB13, 2);
	// void() ad_hogre_dieB13=[ $deathB13, ad_hogre_dieB14] {ad_monster_death_postcheck();};
	QCPP_STATE(186.0f, G->ad_hogre_dieB14);
	QCPP_CALL(571721, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_hogre.qc:343
void ad_hogre_dieB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_dieB14, 2);
	// void() ad_hogre_dieB14=[ $deathB14, ad_hogre_dieB14] {ad_monster_deadbody_check();};
	QCPP_STATE(187.0f, G->ad_hogre_dieB14);
	QCPP_CALL(571724, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_hogre.qc:347
void ad_hogre_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_die, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		game::self ().set (&qfields::lip, F(OFS_RETURN));
		// if (self.lip < 0.05) ad_hogre_dieS1();
		if (E(G->self)->lip < 0.0500000007f)
		{
			qc::ad_hogre_dieS1();
			// };
			return;
		}
		// else if (self.lip < 0.5) ad_hogre_dieA1();
		if (E(G->self)->lip < 0.5f)
		{
			qc::ad_hogre_dieA1();
			// };
			return;
		}
		// else ad_hogre_dieB1();
		qc::ad_hogre_dieB1();
	}
	// };
}

// ad/ad_mon_hogre.qc:362
void ad_hogre_sound (float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_sound, 2);
	// if (ad_soundtype == 1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 1.0f)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53625, "ogre/ogdrag.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else if (ad_soundtype == 2) sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 2.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(55581, "ogre/ogsawatk.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 3) sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
	if (ad_soundtype == 3.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, G->ad_GIB_SOUND_WOOD, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_WEAPON, "ogre/ogleap.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 4.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69220, "ogre/ogleap.wav"), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_mon_hogre.qc:374
void ad_hogre_wakeup1a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup1a, 2);
	// void() ad_hogre_wakeup1a =[ $smash7, ad_hogre_wakeup2a ] {ad_monster_sightsound();};
	QCPP_STATE(60.0f, G->ad_hogre_wakeup2a);
	QCPP_CALL(571787, 0, qct::ad_monster_sightsound);
}

// ad/ad_mon_hogre.qc:375
void ad_hogre_wakeup2a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup2a, 2);
	// void() ad_hogre_wakeup2a =[ $smash6, ad_hogre_wakeup3a ] {};
	QCPP_STATE(59.0f, G->ad_hogre_wakeup3a);
}

// ad/ad_mon_hogre.qc:376
void ad_hogre_wakeup3a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup3a, 2);
	// void() ad_hogre_wakeup3a =[ $smash8, ad_hogre_wakeup4a ] {};
	QCPP_STATE(61.0f, G->ad_hogre_wakeup4a);
}

// ad/ad_mon_hogre.qc:377
void ad_hogre_wakeup4a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup4a, 2);
	// void() ad_hogre_wakeup4a =[ $smash9, ad_hogre_wakeup5a ] {};
	QCPP_STATE(62.0f, G->ad_hogre_wakeup5a);
}

// ad/ad_mon_hogre.qc:378
void ad_hogre_wakeup5a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup5a, 2);
	// void() ad_hogre_wakeup5a =[ $smash10, ad_hogre_wakeup6a ] {};
	QCPP_STATE(63.0f, G->ad_hogre_wakeup6a);
}

// ad/ad_mon_hogre.qc:379
void ad_hogre_wakeup6a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup6a, 2);
	// void() ad_hogre_wakeup6a =[ $smash11, ad_hogre_wakeup7a ] {};
	QCPP_STATE(64.0f, G->ad_hogre_wakeup7a);
}

// ad/ad_mon_hogre.qc:380
void ad_hogre_wakeup7a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup7a, 2);
	// void() ad_hogre_wakeup7a =[ $smash12, ad_hogre_wakeup8a ] {};
	QCPP_STATE(65.0f, G->ad_hogre_wakeup8a);
}

// ad/ad_mon_hogre.qc:381
void ad_hogre_wakeup8a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup8a, 2);
	// void() ad_hogre_wakeup8a =[ $smash13, ad_hogre_wakeup9a ] {};
	QCPP_STATE(66.0f, G->ad_hogre_wakeup9a);
}

// ad/ad_mon_hogre.qc:382
void ad_hogre_wakeup9a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup9a, 2);
	// void() ad_hogre_wakeup9a =[ $smash14, ad_hogre_run1 ] {};
	QCPP_STATE(67.0f, G->ad_hogre_run1);
}

// ad/ad_mon_hogre.qc:384
void ad_hogre_wakeup1b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup1b, 2);
	// void() ad_hogre_wakeup1b =[ $thrust7, ad_hogre_wakeup2b ] {ad_monster_sightsound();};
	QCPP_STATE(74.0f, G->ad_hogre_wakeup2b);
	QCPP_CALL(571806, 0, qct::ad_monster_sightsound);
}

// ad/ad_mon_hogre.qc:385
void ad_hogre_wakeup2b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup2b, 2);
	// void() ad_hogre_wakeup2b =[ $thrust6, ad_hogre_wakeup3b ] {};
	QCPP_STATE(73.0f, G->ad_hogre_wakeup3b);
}

// ad/ad_mon_hogre.qc:386
void ad_hogre_wakeup3b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup3b, 2);
	// void() ad_hogre_wakeup3b =[ $thrust8, ad_hogre_wakeup4b ] {};
	QCPP_STATE(75.0f, G->ad_hogre_wakeup4b);
}

// ad/ad_mon_hogre.qc:387
void ad_hogre_wakeup4b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup4b, 2);
	// void() ad_hogre_wakeup4b =[ $thrust9, ad_hogre_wakeup5b ] {};
	QCPP_STATE(76.0f, G->ad_hogre_wakeup5b);
}

// ad/ad_mon_hogre.qc:388
void ad_hogre_wakeup5b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup5b, 2);
	// void() ad_hogre_wakeup5b =[ $thrust10, ad_hogre_wakeup6b ] {};
	QCPP_STATE(77.0f, G->ad_hogre_wakeup6b);
}

// ad/ad_mon_hogre.qc:389
void ad_hogre_wakeup6b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup6b, 2);
	// void() ad_hogre_wakeup6b =[ $thrust11, ad_hogre_wakeup7b ] {};
	QCPP_STATE(78.0f, G->ad_hogre_wakeup7b);
}

// ad/ad_mon_hogre.qc:390
void ad_hogre_wakeup7b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup7b, 2);
	// void() ad_hogre_wakeup7b =[ $thrust12, ad_hogre_wakeup8b ] {};
	QCPP_STATE(79.0f, G->ad_hogre_wakeup8b);
}

// ad/ad_mon_hogre.qc:391
void ad_hogre_wakeup8b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup8b, 2);
	// void() ad_hogre_wakeup8b =[ $thrust13, ad_hogre_wakeup9b ] {};
	QCPP_STATE(80.0f, G->ad_hogre_wakeup9b);
}

// ad/ad_mon_hogre.qc:392
void ad_hogre_wakeup9b ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogre_wakeup9b, 2);
	// void() ad_hogre_wakeup9b =[ $thrust14, ad_hogre_run1 ] {};
	QCPP_STATE(81.0f, G->ad_hogre_run1);
}

// ad/ad_mon_hogre.qc:394
void ad_hogre_wakeup1 ()
{
	const FnFrame frame (fnum::ad_hogre_wakeup1, 1);
	bool t0;
	// if (random() < 0.7) ad_hogre_wakeup1a(); // More over head swing than thrust
	t0 = qbi::random() < 0.699999988f;
	if (t0)
	{
		qc::ad_hogre_wakeup1a();
		// };
		return;
	}
	// else ad_hogre_wakeup1b();
	qc::ad_hogre_wakeup1b();
	// };
}

// ad/ad_mon_hogre.qc:410
void ad_monster_hogre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogre, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_hogre.mdl";   // New Ogre Model
	self.set (&qfields::mdl, game::Str (QSTR(69221, "progs/mon_hogre.mdl")));
	// self.ad_headmdl = "progs/h_hogre.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69222, "progs/h_hogre.mdl")));
	// self.ad_gib1mdl = "progs/w_chainsaw.mdl";  // Chainsaw
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(68741, "progs/w_chainsaw.mdl")));
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(68742, "progs/gib_ogfoot1.mdl")));
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(68743, "progs/gib_ogfoot2.mdl")));
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, game::Str (QSTR(68744, "progs/w_ogregl.mdl")));
	// precache_model ("progs/ogre.mdl");   // Precache for upgrade
	QBUILTIN(qb::precache_model, QSTR(55360, "progs/ogre.mdl"));
	// precache_model ("progs/h_ogre.mdl");  // Load/Quickload need this
	QBUILTIN(qb::precache_model, QSTR(53709, "progs/h_ogre.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// precache_model (self.ad_gib4mdl);
	QBUILTIN(qb::precache_model, self->ad_gib4mdl.bits ());
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	self.set (&qfields::ad_gib4mdl, game::Str (QSTR(53425, "")));
	// self.ad_idle_sound = "ogre/ogidle.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(55578, "ogre/ogidle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(55579, "ogre/ogidle2.wav")));
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound ("ogre/ogdrag.wav");  // Chainsaw scrap on floor sound
	QBUILTIN(qb::precache_sound, QSTR(53625, "ogre/ogdrag.wav"));
	// self.ad_death_sound = "ogre/ogdth.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(55577, "ogre/ogdth.wav")));
	// precache_sound (self.ad_death_sound);  // Death sound
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(55580, "ogre/ogpain1.wav")));
	// precache_sound (self.ad_pain_sound);  // Pain
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound ("ogre/ogsawatk.wav"); // Attack
	QBUILTIN(qb::precache_sound, QSTR(55581, "ogre/ogsawatk.wav"));
	// precache_sound ("ogre/ogleap.wav");  // Leap Attack
	QBUILTIN(qb::precache_sound, QSTR(69220, "ogre/ogleap.wav"));
	// self.ad_sight_sound = "ogre/ogwake.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(53628, "ogre/ogwake.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_PLASMA_);
	}
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 30;
	self.set (&qfields::ad_pain_flinch, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPESLOW;
	self.set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleerange = ad_MONAI_MELEEOGRE; // Chainsaw range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_deathstring = " was blown up by an Ogre Hunter\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69223, " was blown up by an Ogre Hunter\n")));
	// if (self.health < 1) self.health = 200;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 200.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
	}
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_hogre_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogre_stand1);
	// self.ad_th_walk = ad_hogre_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogre_walk1);
	// self.ad_th_run = ad_hogre_run1;
	self.set (&qfields::ad_th_run, G->ad_hogre_run1);
	// self.ad_th_die = ad_hogre_die;
	self.set (&qfields::ad_th_die, G->ad_hogre_die);
	// self.ad_th_melee = ad_hogre_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogre_melee);
	// self.ad_th_missile = ad_hogre_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogre_shoot1);
	// self.ad_th_pain = ad_hogre_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogre_pain);
	// self.ad_th_wakeup = ad_hogre_wakeup1;
	self.set (&qfields::ad_th_wakeup, G->ad_hogre_wakeup1);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 2.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGRE;  // new style hunter ogre
	self.set (&qfields::ad_classtype, G->ad_CT_MONHOGRE);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	self.set (&qfields::ad_classgroup, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hogre_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand1 ();
	QCPP_DONEG();
}
void ad_hogre_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand2 ();
	QCPP_DONEG();
}
void ad_hogre_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand3 ();
	QCPP_DONEG();
}
void ad_hogre_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand4 ();
	QCPP_DONEG();
}
void ad_hogre_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand5 ();
	QCPP_DONEG();
}
void ad_hogre_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand6 ();
	QCPP_DONEG();
}
void ad_hogre_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand7 ();
	QCPP_DONEG();
}
void ad_hogre_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_stand8 ();
	QCPP_DONEG();
}
void ad_hogre_walkB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB1 ();
	QCPP_DONEG();
}
void ad_hogre_walkB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB2 ();
	QCPP_DONEG();
}
void ad_hogre_walkB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB3 ();
	QCPP_DONEG();
}
void ad_hogre_walkB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB4 ();
	QCPP_DONEG();
}
void ad_hogre_walkB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB5 ();
	QCPP_DONEG();
}
void ad_hogre_walkB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB6 ();
	QCPP_DONEG();
}
void ad_hogre_walkB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB7 ();
	QCPP_DONEG();
}
void ad_hogre_walkB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB8 ();
	QCPP_DONEG();
}
void ad_hogre_walkB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB9 ();
	QCPP_DONEG();
}
void ad_hogre_walkB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB10 ();
	QCPP_DONEG();
}
void ad_hogre_walkB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB11 ();
	QCPP_DONEG();
}
void ad_hogre_walkB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walkB12 ();
	QCPP_DONEG();
}
void ad_hogre_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk1 ();
	QCPP_DONEG();
}
void ad_hogre_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk2 ();
	QCPP_DONEG();
}
void ad_hogre_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk3 ();
	QCPP_DONEG();
}
void ad_hogre_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk4 ();
	QCPP_DONEG();
}
void ad_hogre_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk5 ();
	QCPP_DONEG();
}
void ad_hogre_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk6 ();
	QCPP_DONEG();
}
void ad_hogre_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk7 ();
	QCPP_DONEG();
}
void ad_hogre_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk8 ();
	QCPP_DONEG();
}
void ad_hogre_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk9 ();
	QCPP_DONEG();
}
void ad_hogre_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk10 ();
	QCPP_DONEG();
}
void ad_hogre_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk11 ();
	QCPP_DONEG();
}
void ad_hogre_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_walk12 ();
	QCPP_DONEG();
}
void ad_hogre_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run1 ();
	QCPP_DONEG();
}
void ad_hogre_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run2 ();
	QCPP_DONEG();
}
void ad_hogre_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run3 ();
	QCPP_DONEG();
}
void ad_hogre_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run4 ();
	QCPP_DONEG();
}
void ad_hogre_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run5 ();
	QCPP_DONEG();
}
void ad_hogre_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run6 ();
	QCPP_DONEG();
}
void ad_hogre_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run7 ();
	QCPP_DONEG();
}
void ad_hogre_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_run8 ();
	QCPP_DONEG();
}
void ad_hogre_swing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing1 ();
	QCPP_DONEG();
}
void ad_hogre_swing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing2 ();
	QCPP_DONEG();
}
void ad_hogre_swing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing3 ();
	QCPP_DONEG();
}
void ad_hogre_swing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing4 ();
	QCPP_DONEG();
}
void ad_hogre_swing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing5 ();
	QCPP_DONEG();
}
void ad_hogre_swing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing6 ();
	QCPP_DONEG();
}
void ad_hogre_swing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing7 ();
	QCPP_DONEG();
}
void ad_hogre_swing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing8 ();
	QCPP_DONEG();
}
void ad_hogre_swing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing9 ();
	QCPP_DONEG();
}
void ad_hogre_swing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing10 ();
	QCPP_DONEG();
}
void ad_hogre_swing11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing11 ();
	QCPP_DONEG();
}
void ad_hogre_swing12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing12 ();
	QCPP_DONEG();
}
void ad_hogre_swing13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing13 ();
	QCPP_DONEG();
}
void ad_hogre_swing14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_swing14 ();
	QCPP_DONEG();
}
void ad_hogre_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash1 ();
	QCPP_DONEG();
}
void ad_hogre_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash2 ();
	QCPP_DONEG();
}
void ad_hogre_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash3 ();
	QCPP_DONEG();
}
void ad_hogre_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash4 ();
	QCPP_DONEG();
}
void ad_hogre_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash5 ();
	QCPP_DONEG();
}
void ad_hogre_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash6 ();
	QCPP_DONEG();
}
void ad_hogre_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash7 ();
	QCPP_DONEG();
}
void ad_hogre_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash8 ();
	QCPP_DONEG();
}
void ad_hogre_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash9 ();
	QCPP_DONEG();
}
void ad_hogre_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash10 ();
	QCPP_DONEG();
}
void ad_hogre_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash11 ();
	QCPP_DONEG();
}
void ad_hogre_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash12 ();
	QCPP_DONEG();
}
void ad_hogre_smash13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash13 ();
	QCPP_DONEG();
}
void ad_hogre_smash14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_smash14 ();
	QCPP_DONEG();
}
void ad_hogre_thrust1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust1 ();
	QCPP_DONEG();
}
void ad_hogre_thrust2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust2 ();
	QCPP_DONEG();
}
void ad_hogre_thrust3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust3 ();
	QCPP_DONEG();
}
void ad_hogre_thrust4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust4 ();
	QCPP_DONEG();
}
void ad_hogre_thrust5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust5 ();
	QCPP_DONEG();
}
void ad_hogre_thrust6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust6 ();
	QCPP_DONEG();
}
void ad_hogre_thrust7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust7 ();
	QCPP_DONEG();
}
void ad_hogre_thrust8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust8 ();
	QCPP_DONEG();
}
void ad_hogre_thrust9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust9 ();
	QCPP_DONEG();
}
void ad_hogre_thrust10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust10 ();
	QCPP_DONEG();
}
void ad_hogre_thrust11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust11 ();
	QCPP_DONEG();
}
void ad_hogre_thrust12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust12 ();
	QCPP_DONEG();
}
void ad_hogre_thrust13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust13 ();
	QCPP_DONEG();
}
void ad_hogre_thrust14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_thrust14 ();
	QCPP_DONEG();
}
void ad_hogre_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_melee ();
	QCPP_DONEG();
}
void ad_hogre_shoot1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_shoot1 ();
	QCPP_DONEG();
}
void ad_hogre_shoot2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_shoot2 ();
	QCPP_DONEG();
}
void ad_hogre_shoot3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_shoot3 ();
	QCPP_DONEG();
}
void ad_hogre_shoot4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_shoot4 ();
	QCPP_DONEG();
}
void ad_hogre_shoot5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_shoot5 ();
	QCPP_DONEG();
}
void ad_hogre_shoot6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_shoot6 ();
	QCPP_DONEG();
}
void ad_hogre_shoot7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_shoot7 ();
	QCPP_DONEG();
}
void ad_hogre_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painA1 ();
	QCPP_DONEG();
}
void ad_hogre_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painA2 ();
	QCPP_DONEG();
}
void ad_hogre_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painA3 ();
	QCPP_DONEG();
}
void ad_hogre_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painA4 ();
	QCPP_DONEG();
}
void ad_hogre_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painA5 ();
	QCPP_DONEG();
}
void ad_hogre_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB1 ();
	QCPP_DONEG();
}
void ad_hogre_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB2 ();
	QCPP_DONEG();
}
void ad_hogre_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB3 ();
	QCPP_DONEG();
}
void ad_hogre_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB4 ();
	QCPP_DONEG();
}
void ad_hogre_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB5 ();
	QCPP_DONEG();
}
void ad_hogre_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB6 ();
	QCPP_DONEG();
}
void ad_hogre_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB7 ();
	QCPP_DONEG();
}
void ad_hogre_painB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB8 ();
	QCPP_DONEG();
}
void ad_hogre_painB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB9 ();
	QCPP_DONEG();
}
void ad_hogre_painB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB10 ();
	QCPP_DONEG();
}
void ad_hogre_painB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB11 ();
	QCPP_DONEG();
}
void ad_hogre_painB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB12 ();
	QCPP_DONEG();
}
void ad_hogre_painB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painB13 ();
	QCPP_DONEG();
}
void ad_hogre_painC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC1 ();
	QCPP_DONEG();
}
void ad_hogre_painC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC2 ();
	QCPP_DONEG();
}
void ad_hogre_painC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC3 ();
	QCPP_DONEG();
}
void ad_hogre_painC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC4 ();
	QCPP_DONEG();
}
void ad_hogre_painC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC5 ();
	QCPP_DONEG();
}
void ad_hogre_painC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC6 ();
	QCPP_DONEG();
}
void ad_hogre_painC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC7 ();
	QCPP_DONEG();
}
void ad_hogre_painC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC8 ();
	QCPP_DONEG();
}
void ad_hogre_painC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC9 ();
	QCPP_DONEG();
}
void ad_hogre_painC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC10 ();
	QCPP_DONEG();
}
void ad_hogre_painC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC11 ();
	QCPP_DONEG();
}
void ad_hogre_painC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC12 ();
	QCPP_DONEG();
}
void ad_hogre_painC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC13 ();
	QCPP_DONEG();
}
void ad_hogre_painC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC14 ();
	QCPP_DONEG();
}
void ad_hogre_painC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC15 ();
	QCPP_DONEG();
}
void ad_hogre_painC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC16 ();
	QCPP_DONEG();
}
void ad_hogre_painC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_painC17 ();
	QCPP_DONEG();
}
void ad_hogre_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_hogre_dieS1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS1 ();
	QCPP_DONEG();
}
void ad_hogre_dieS2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS2 ();
	QCPP_DONEG();
}
void ad_hogre_dieS3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS3 ();
	QCPP_DONEG();
}
void ad_hogre_dieS4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS4 ();
	QCPP_DONEG();
}
void ad_hogre_dieS5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS5 ();
	QCPP_DONEG();
}
void ad_hogre_dieS6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS6 ();
	QCPP_DONEG();
}
void ad_hogre_dieS7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS7 ();
	QCPP_DONEG();
}
void ad_hogre_dieS8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS8 ();
	QCPP_DONEG();
}
void ad_hogre_dieS9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS9 ();
	QCPP_DONEG();
}
void ad_hogre_dieS10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieS10 ();
	QCPP_DONEG();
}
void ad_hogre_dieA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA1 ();
	QCPP_DONEG();
}
void ad_hogre_dieA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA2 ();
	QCPP_DONEG();
}
void ad_hogre_dieA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA3 ();
	QCPP_DONEG();
}
void ad_hogre_dieA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA4 ();
	QCPP_DONEG();
}
void ad_hogre_dieA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA5 ();
	QCPP_DONEG();
}
void ad_hogre_dieA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA6 ();
	QCPP_DONEG();
}
void ad_hogre_dieA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA7 ();
	QCPP_DONEG();
}
void ad_hogre_dieA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA8 ();
	QCPP_DONEG();
}
void ad_hogre_dieA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA9 ();
	QCPP_DONEG();
}
void ad_hogre_dieA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieA10 ();
	QCPP_DONEG();
}
void ad_hogre_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB1 ();
	QCPP_DONEG();
}
void ad_hogre_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB2 ();
	QCPP_DONEG();
}
void ad_hogre_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB3 ();
	QCPP_DONEG();
}
void ad_hogre_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB4 ();
	QCPP_DONEG();
}
void ad_hogre_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB5 ();
	QCPP_DONEG();
}
void ad_hogre_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB6 ();
	QCPP_DONEG();
}
void ad_hogre_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB7 ();
	QCPP_DONEG();
}
void ad_hogre_dieB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB8 ();
	QCPP_DONEG();
}
void ad_hogre_dieB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB9 ();
	QCPP_DONEG();
}
void ad_hogre_dieB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB10 ();
	QCPP_DONEG();
}
void ad_hogre_dieB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB11 ();
	QCPP_DONEG();
}
void ad_hogre_dieB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB12 ();
	QCPP_DONEG();
}
void ad_hogre_dieB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB13 ();
	QCPP_DONEG();
}
void ad_hogre_dieB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_dieB14 ();
	QCPP_DONEG();
}
void ad_hogre_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_die ();
	QCPP_DONEG();
}
void ad_hogre_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_hogre_wakeup1a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup1a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup2a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup2a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup3a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup3a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup4a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup4a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup5a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup5a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup6a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup6a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup7a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup7a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup8a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup8a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup9a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup9a ();
	QCPP_DONEG();
}
void ad_hogre_wakeup1b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup1b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup2b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup2b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup3b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup3b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup4b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup4b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup5b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup5b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup6b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup6b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup7b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup7b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup8b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup8b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup9b ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup9b ();
	QCPP_DONEG();
}
void ad_hogre_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogre_wakeup1 ();
	QCPP_DONEG();
}
void ad_monster_hogre ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_hogre ();
	QCPP_DONEG();
}
} // namespace qct
